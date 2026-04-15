# SmartRoom-V

AI-assisted IoT room monitoring and control system built with ESP32, FastAPI and a GPT-based command agent.

## Overview

The system connects an ESP32 microcontroller to a Python backend. The ESP32 reads temperature, humidity, motion and light sensors and posts the data over Wi-Fi every 5 seconds. The backend evaluates the readings and returns actuator commands (fan, lights). A separate AI agent translates natural-language room commands into structured control actions.

## Architecture

```
ESP32 (C++)
  └─ DHT22 / PIR / LDR sensors
  └─ HTTP POST → FastAPI backend (Python)
                   └─ returns actuator commands
                   └─ serves live data to web dashboard (JS)

AI Agent (Python)
  └─ interprets natural-language commands ("study mode", "sleep mode")
  └─ returns JSON control object consumed by the backend
```

## Hardware

| Component | Pin  | Notes                        |
|-----------|------|------------------------------|
| DHT22     | GPIO 4  | Temperature + humidity    |
| PIR       | GPIO 14 | Motion detection          |
| LDR       | GPIO 34 | Ambient light (ADC 12-bit)|

## Tech Stack

- **ESP32** — C++, PlatformIO, Arduino framework
- **Backend** — Python, FastAPI
- **Frontend** — plain JavaScript dashboard
- **AI Agent** — mocked GPT command interpreter (OpenAI API disabled by default)

## Project Structure

```
esp32-firmware/     ESP32 C++ firmware (PlatformIO)
backend/            FastAPI server — receives sensor data, sends commands
frontend/           Web dashboard — displays live sensor readings
ai-agent/           Natural-language command interpreter
```

## Setup

### ESP32 Firmware

1. Open `esp32-firmware/` in PlatformIO
2. Set your Wi-Fi credentials and backend IP in `src/main.cpp`:
   ```cpp
   #define WIFI_SSID    "YOUR_SSID"
   #define WIFI_PASSWORD "YOUR_PASSWORD"
   #define BACKEND_URL  "http://<host>:8000/sensor-data"
   ```
3. Flash: `pio run --target upload`

### Backend

```bash
pip install -r requirements.txt
uvicorn backend.main:app --reload
```

### AI Agent (standalone test)

```bash
python ai-agent/agent.py
```

The OpenAI integration is disabled by default. The agent runs in mock mode — no API key required.

## Environment Variables

Copy `.env.example` to `.env` and fill in your key if you want live OpenAI responses:

```
OPENAI_API_KEY=your_key_here
```

The `.env` file is listed in `.gitignore` and is never committed.

## API

`POST /sensor-data`

```json
{
  "temperature": 27.4,
  "humidity": 55.0,
  "motion": true,
  "light": 2048
}
```

Response:

```json
{
  "status": "ok",
  "action": { "fan": "on" }
}
```

## Status

Working prototype. ESP32 firmware reads sensors and communicates with the backend. AI agent runs in mock mode. Frontend displays live data from the backend.
