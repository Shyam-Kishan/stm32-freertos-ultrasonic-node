import csv
import time
from collections import deque
import serial
import matplotlib.pyplot as plt
import matplotlib.animation as animation

PORT = "COM3"
BAUD = 115200
MAX_POINTS = 100  # ~10 seconds at 10 Hz

timestamps = deque(maxlen=MAX_POINTS)
raw_vals = deque(maxlen=MAX_POINTS)
filt_vals = deque(maxlen=MAX_POINTS)

ser = serial.Serial(PORT, BAUD, timeout=0.1)
csv_file = open("ultrasonic_log.csv", "w", newline="")
writer = csv.writer(csv_file)
writer.writerow(["timestamp_ms", "raw_cm", "filtered_cm"])

fig, ax = plt.subplots()
line_raw, = ax.plot([], [], label="Raw (in)", alpha=0.5, linestyle="--")
line_filt, = ax.plot([], [], label="Moving Avg (in)", linewidth=2)
ax.set_xlabel("Time (s)")
ax.set_ylabel("Distance (in)")
ax.set_title("STM32 FreeRTOS HC-SR04 Live Telemetry")
ax.legend(loc="upper right")
ax.grid(True)

def update(_frame):
    while ser.in_waiting:
        try:
            line = ser.readline().decode("utf-8", errors="ignore").strip()
            parts = line.split(",")
            if len(parts) != 3:
                continue
            ts_ms = int(parts[0])
            raw_cm = float(parts[1])
            filt_cm = float(parts[2])

            writer.writerow([ts_ms, raw_cm, filt_cm])

            # Skip plotting out-of-range sentinel values so the y-axis stays clean
            if raw_cm < 0:
                continue

            timestamps.append(ts_ms / 1000.0)
            raw_vals.append(raw_cm)
            filt_vals.append(filt_cm)
        except ValueError:
            continue

    if timestamps:
        line_raw.set_data(timestamps, raw_vals)
        line_filt.set_data(timestamps, filt_vals)
        ax.set_xlim(timestamps[0], timestamps[-1] + 0.2)
        y_min = max(0, min(raw_vals) - 5)
        y_max = max(raw_vals) + 5
        ax.set_ylim(y_min, y_max)

    return line_raw, line_filt

ani = animation.FuncAnimation(fig, update, interval=100, blit=False)

try:
    plt.show()
finally:
    ser.close()
    csv_file.close()
    print("Closed COM port and saved ultrasonic_log.csv")
