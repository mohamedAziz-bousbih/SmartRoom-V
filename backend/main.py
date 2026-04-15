# backend/main.py

from fastapi import FastAPI, Request
from fastapi.middleware.cors import CORSMiddleware

app = FastAPI()

# Allow frontend or ESP32 to connect
app.add_middleware(
    CORSMiddleware,
    allow_origins=["*"],
    allow_methods=["*"],
    allow_headers=["*"],
)

@app.get("/")
def home():
    return {"status": "SmartRoom Backend is running"}

@app.post("/sensor-data")
async def receive_sensor_data(request: Request):
    data = await request.json()
    print("📡 Received sensor data:", data)

    # Example: Decide based on temperature
    response = {}
    if data.get("temperature", 0) > 26:
        response["fan"] = "on"
    if data.get("motion") == False:
        response["lights"] = "off"

    return {"status": "ok", "action": response}
