/*
 * SmartRoom-V — ESP32 Firmware
 * Reads temperature, motion and light sensors.
 * Sends JSON payload to FastAPI backend via HTTP POST over Wi-Fi.
 *
 * Hardware:
 *   - DHT22  → GPIO 4   (temperature / humidity)
 *   - PIR    → GPIO 14  (motion detection)
 *   - LDR    → GPIO 34  (ambient light, ADC1 channel 6)
 *
 * Dependencies (platformio.ini):
 *   - knolleary/PubSubClient  (optional MQTT)
 *   - adafruit/DHT sensor library
 *   - bblanchon/ArduinoJson
 */

#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <DHT.h>
#include <ArduinoJson.h>

/* ── Configuration ─────────────────────────────────────────── */
#define WIFI_SSID       "YOUR_SSID"
#define WIFI_PASSWORD   "YOUR_PASSWORD"
#define BACKEND_URL     "http://192.168.1.100:8000/sensor-data"

#define DHT_PIN         4
#define DHT_TYPE        DHT22
#define PIR_PIN         14
#define LDR_PIN         34

#define SEND_INTERVAL_MS  5000   /* publish every 5 s */

/* ── Globals ────────────────────────────────────────────────── */
DHT dht(DHT_PIN, DHT_TYPE);

/* ── Helpers ────────────────────────────────────────────────── */
void connectWiFi() {
    Serial.printf("[WiFi] Connecting to %s", WIFI_SSID);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.printf("\n[WiFi] Connected — IP: %s\n",
                  WiFi.localIP().toString().c_str());
}

bool readSensors(float &temp, float &humidity, bool &motion, int &light) {
    temp     = dht.readTemperature();
    humidity = dht.readHumidity();
    motion   = digitalRead(PIR_PIN);
    light    = analogRead(LDR_PIN);           /* 0–4095 (12-bit ADC) */

    if (isnan(temp) || isnan(humidity)) {
        Serial.println("[DHT] Read error — skipping cycle");
        return false;
    }
    return true;
}

void sendPayload(float temp, float humidity, bool motion, int light) {
    if (WiFi.status() != WL_CONNECTED) {
        Serial.println("[WiFi] Not connected — reconnecting");
        connectWiFi();
        return;
    }

    /* Build JSON */
    StaticJsonDocument<128> doc;
    doc["temperature"] = temp;
    doc["humidity"]    = humidity;
    doc["motion"]      = motion;
    doc["light"]       = light;

    char body[128];
    serializeJson(doc, body);

    /* HTTP POST */
    HTTPClient http;
    http.begin(BACKEND_URL);
    http.addHeader("Content-Type", "application/json");

    int code = http.POST(body);
    if (code > 0) {
        Serial.printf("[HTTP] POST %d — response: %s\n",
                      code, http.getString().c_str());
    } else {
        Serial.printf("[HTTP] POST failed: %s\n",
                      http.errorToString(code).c_str());
    }
    http.end();
}

/* ── Arduino entry points ───────────────────────────────────── */
void setup() {
    Serial.begin(115200);
    delay(200);

    pinMode(PIR_PIN, INPUT);
    dht.begin();

    connectWiFi();
    Serial.println("[SmartRoom] Firmware ready");
}

void loop() {
    static uint32_t lastSend = 0;

    if (millis() - lastSend >= SEND_INTERVAL_MS) {
        lastSend = millis();

        float temp, humidity;
        bool  motion;
        int   light;

        if (readSensors(temp, humidity, motion, light)) {
            Serial.printf("[Sensors] T=%.1f°C  H=%.1f%%  Motion=%d  Light=%d\n",
                          temp, humidity, (int)motion, light);
            sendPayload(temp, humidity, motion, light);
        }
    }
}
