import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

# this should match the name you set on you .ino file, otherwise this with throw an error
file_name = "DHT11.csv"

data = pd.read_csv(file_name)

data["time_ms"] = pd.to_numeric(data["time_ms"], errors="coerce")
data["temperature_C"] = pd.to_numeric(data["temperature_C"], errors="coerce")
data["humidity_pct"] = pd.to_numeric(data["humidity_pct"], errors="coerce")

data = data.dropna(subset=["time_ms", "temperature_C", "humidity_pct"]) # removing rows/entries with missing and corrupted data
data = data.reset_index(drop=True) # the function speaks for itself

start = 0
for i in range(1, len(data)):
    if data["time_ms"][i] < data["time_ms"][i-1]:
        start = i
data = data[start:].copy()

data["time_min"] = (data["time_ms"] - data["time_ms"].iloc[0]) / 60000

summary = data[["temperature_C", "humidity_pct"]].agg(["min", "max", "mean"]).round(1)
print(summary)

average = data["temperature_C"].mean()
plt.figure(figsize=(10,5))
plt.plot(data["time_min"], data["temperature_C"], color="tab:red", linewidth=1.8)
plt.axhline(average, color="gray", linestyle="--", label=f"Average: {average:.1f}")
plt.title("Temperature (°C) over time")
plt.xlabel("Time (minutes)")
plt.ylabel("Temperature (°C)")
plt.grid(alpha=0.3)
plt.legend()
plt.tight_layout()
plt.savefig("temperature.png", dpi=200)
plt.close()

average = data["humidity_pct"].mean()
plt.figure(figsize=(10,5))
plt.plot(data["time_min"], data["humidity_pct"], color="tab:blue", linewidth=1.8)
plt.axhline(average, color="gray", linestyle="--", label=f"Average: {average:.1f}")
plt.title("Humidity (%) over time")
plt.xlabel("Time (minutes)")
plt.ylabel("Humidity (%)")
plt.grid(alpha=0.3)
plt.legend()
plt.tight_layout()
plt.savefig("humidity.png", dpi=200)
plt.close()

plt.figure(figsize=(10,5))

# plotting temp
plt.subplot(1, 2, 1)
values = summary.loc[["min", "mean", "max"], "temperature_C"]
bars = plt.bar(["Min", "Average", "Max"], values, color="tab:red")
plt.bar_label(bars)
plt.title("Temperature (°C)")
plt.margins(y=0.1)


# plotting humidity
plt.subplot(1, 2, 2)
values = summary.loc[["min", "mean", "max"], "humidity_pct"]
bars = plt.bar(["Min", "Average", "Max"], values, color="tab:blue")
plt.bar_label(bars)
plt.title("Humidity (%)")
plt.margins(y=0.1)


# summary
plt.suptitle("Summary")
plt.tight_layout()
plt.savefig("summary.png", dpi=200)
plt.close()


''' no comments, i was in a rush,
also i did some debugging with AI ngl cuz i havent used these libraries in a very long while, you can read the documentation of the used libraries on
https://pandas.pydata.org/docs/
https://numpy.org/doc/
https://matplotlib.org/stable/index.html this has a cheatsheet which is good if you're into summaries and visuals'''
