import streamlit as st
import pandas as pd
import time
import os

st.set_page_config(page_title="Smart Parking Dashboard", layout="wide")
st.title("🅿️ Smart Parking Real-Time Monitor")

# Path to simulated sensor logs
LOG_FILE = "../data/parking_logs.csv"

st.sidebar.header("Control Panel")
refresh_rate = st.sidebar.slider("Refresh Interval (s)", 1, 5, 2)

if os.path.exists(LOG_FILE):
    df = pd.read_csv(LOG_FILE)
    latest = df.iloc[-1]
    
    # Key Metrics
    col1, col2, col3, col4 = st.columns(4)
    col1.metric("Total Slots", "3")
    col2.metric("Occupied Slots", str(latest['Occupied_Slots']))
    col3.metric("Free Slots", str(latest['Free_Slots']))
    col4.metric("Gate Status", str(latest['Gate_State']))
    
    # Slot Indicators
    st.subheader("Parking Lot Grid Status")
    slot_cols = st.columns(3)
    for i in range(1, 4):
        status = latest[f'Slot_{i}']
        color = "🔴 OCCUPIED" if status == "OCCUPIED" else "🟢 FREE"
        slot_cols[i-1].info(f"**Slot {i}**\n\nStatus: {color}")
        
    st.subheader("Live Occupancy History")
    st.line_chart(df[['Occupied_Slots', 'Free_Slots']])
else:
    st.warning("Waiting for simulation data... Please run python_simulation/sensor_sim.py")

time.sleep(refresh_rate)
st.rerun()