import requests
import random
import time

API_URL = "http://localhost:8000/sensor-data"  # Backend endpoint

def simulate_sensor_data():
    return {
        "temperature": round(random.uniform(18.0, 30.0), 1),
        "motion": random.choice([True, False]),
        "light": random.randint(100, 800)
    }

while True:
    data = simulate_sensor_data()
    print(f"Sending data: {data}")

    try:
        response = requests.post(API_URL, json=data)
        print("Server response:", response.json())
    except Exception as e:
        print("Failed to send data:", e)

    time.sleep(5)
