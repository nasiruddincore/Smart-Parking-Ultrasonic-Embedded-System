import csv
import time
import random
from datetime import datetime
import os

os.makedirs("../data", exist_ok=True)
LOG_FILE = "../data/parking_logs.csv"

# Initialize CSV file with headers
with open(LOG_FILE, mode='w', newline='') as f:
    writer = csv.writer(f)
    writer.writerow(["Timestamp", "Slot_1", "Slot_2", "Slot_3", "Occupied_Slots", "Free_Slots", "Gate_State"])

print("🚀 Virtual Parking Sensor Simulator Running...")

slots = ["FREE", "FREE", "FREE"]

while True:
    # Randomly simulate vehicle arrivals and departures
    slot_idx = random.randint(0, 2)
    slots[slot_idx] = "OCCUPIED" if random.choice([True, False]) else "FREE"
    
    occupied = slots.count("OCCUPIED")
    free = slots.count("FREE")
    gate_state = "OPEN" if occupied < 3 and random.choice([True, False]) else "CLOSED"
    
    timestamp = datetime.now().strftime("%Y-%m-%d %H:%M:%S")
    
    with open(LOG_FILE, mode='a', newline='') as f:
        writer = csv.writer(f)
        writer.writerow([timestamp, slots[0], slots[1], slots[2], occupied, free, gate_state])
        
    print(f"[{timestamp}] Logged -> S1:{slots[0]} | S2:{slots[1]} | S3:{slots[2]} | Free:{free} | Gate:{gate_state}")
    time.sleep(2)