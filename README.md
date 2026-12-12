# Temperature and Humidity Data Logger

An Arduino UNO based data logger that measures temperature and humidity, shows them live on an LCD, signals their levels with LEDs, and saves every reading to a microSD card. The recorded CSV file is then analyzed with Python (NumPy + pandas + Matplotlib) to produce graphs and summary statistics.

This project was built for the **Wameedh Project Exhibition**, under the supervision of **Said El Fiad**.

**Presentation:** [View on Canva](https://canva.link/u5wzwrkp19mibcx)

---

## Group Members

- Mehdi FERHAT (me)
- AbdEssamed Tebbi
- Ouelaa Mohamed Said

## Overview

The project is split into two parts:

| Part | Level | Role |
|------|-------|------|
| **Part 1** | Arduino / circuit | Gathers the raw data: reads the sensor, displays it, signals it, logs it |
| **Part 2** | Computer | Processes the data: cleans, analyzes and plots the CSV file |

The Arduino reads the **DHT11** sensor every **2 seconds**, shows the values on a **16x2 I2C LCD**, signals their levels with **LEDs** (and a buzzer alert), and saves them to a **microSD card**. Once logging is done, the CSV file is copied manually from the card to a computer, where Python turns the raw data into graphs and statistics. Transferring by SD card was chosen on purpose, since Wi-Fi transfer would add unnecessary complexity (actually it's because we were short on time and the serial communication wouldn't work, so it's better to think that way when we have an ESP32).

---

## Functionalities

**Recording data**
- Reads temperature and humidity every 2 seconds
- Saves each reading to `dht11.csv` on the microSD card
- Stores the time, the values and their classes

**Real-time display**
- A 16x2 I2C LCD shows the latest readings
- Updates with every new sample
- No computer is needed to monitor the system

**Visuals and alerts**
- Temperature LEDs: blue (cold), yellow (warm), red (hot)
- Three blue LEDs for humidity: low, medium, high
- Buzzer alert when alert conditions hold

---

## Hardware

| Component | Quantity / Notes |
|-----------|------------------|
| Arduino UNO | 1 |
| DHT11 temperature and humidity sensor | 1 |
| microSD card module + 16 GB microSD card | 1 |
| 16x2 LCD with I2C adapter | 1 |
| LEDs | 6 (3 temperature, 3 humidity) |
| 220 Ω resistors | 6 (one per LED) |
| 3.3 kΩ and 1.7 kΩ resistors | 3 of each (voltage dividers for the SD card module) |
| Buzzer | 1 |
| Breadboard and jumper wires | as needed |
| Hoco J100 power bank | 10000 mAh, 5 V, 2.1 A max |

---

## Circuit and Wiring

The circuit diagram and simulation:

You can access the simulation with the circuit diagram on mokxi.com by uploading the <code>.json</code> file found in "/Simulation Files/"

Notes:
- The SD card module works at 3.3 V logic, so the Arduino's 5 V signal lines going to it pass through **voltage dividers** (3.3 kΩ + 1.7 kΩ).
- Each LED has its own 220 Ω current-limiting resistor.
- The LCD communicates over I2C (SDA / SCL).

---

## Powering the Project

The system is powered by a **Hoco J100 power bank** (10000 mAh, 5 V, 2.1 A max), which makes it fully portable for logging away from a computer. The Arduino distributes power to the SD card module, the DHT11 sensor and the LCD.

---

## Code Structure and Flow of Execution

The Arduino program follows a simple loop:

1. **`setup()`**: assigns pins and initializes the LCD, the sensor and the SD card.
2. **Read** temperature and humidity from the DHT11.
3. **Classify** the values (see the criteria below).
4. **Display** the values on the LCD and light the matching LEDs.
5. **Alert** (buzzer) if the alert conditions hold.
6. **Log** time, values and classes to the SD card.
7. **Wait** 2 seconds, then repeat.

---

## Classification Criteria

| Temperature | Class | LED |
|-------------|-------|-----|
| ≤ 18.0 °C | Cold | Blue |
| < 28.0 °C | Warm | Yellow |
| ≥ 28.0 °C | Hot | Red |

| Humidity | Class | LED |
|----------|-------|-----|
| ≤ 30.0 % | Low | 1st blue LED |
| < 60.0 % | Medium | 2nd blue LED |
| ≥ 60.0 % | High | 3rd blue LED |

---

## Part 2: Data Processing with Python

After logging, remove the microSD card and copy the CSV file to your computer. The script `analyze_data.py` then:

1. Loads the CSV with **pandas**
2. Cleans and analyzes the readings
3. Plots temperature and humidity over time with **Matplotlib**
4. Produces a summary chart (min / average / max)

I should refer that if you remove the SD Card after the Arduino starts working (aka setup), no warning will appear on the screen that the SD Card is removed.

### Requirements

```bash
pip install numpy pandas matplotlib
```

### Usage

```bash
python analyze_data.py
```

Outputs: `temperature.png`, `humidity.png`, `summary.png`. and as I said in the .py script, the names of the .csv file and the columns should match.

---

## Results and Examples

A sample run of about 10 minutes, with the sensor exposed to a heat source and then left to cool:

Please note that the <code>.csv</code> file attached only includes three columns: time, temperature, humidity. That's because I recorded these actual values before I had the idea to add classes and alerts, the graphs do not rely on these so the output images remain the same.

| | Min | Average | Max |
|---|-----|---------|-----|
| **Temperature (°C)** | 18.6 | 28.4 | 52.7 |
| **Humidity (%)** | 9 | 43 | 80 |

![Temperature](Python%20Script%20and%20Example%20Outputs/temperature.png)
![Humidity](Python%20Script%20and%20Example%20Outputs/humidity.png)
![Summary](Python%20Script%20and%20Example%20Outputs/summary.png)

---

## Project Pictures

<p align="center">
  <img src="Images/5832418142200730932.jpg" alt="Final project, front view" width="200">
  <img src="Images/5832418142200730930.jpg" alt="Final project, side view" width="200">
  <img src="Images/PXL_20261212_135013155.jpg" alt="Final project, photo 5" width="200">
  <br>
  <img src="Images/PXL_20261212_134954582.jpg" alt="Final project, photo 4" width="300">
  <img src="Images/5832418142200730931.jpg" alt="Final project, top view" width="300">
</p>

(to be added later with a group picture, when we win ahhm ahhm, if you're a jury member reading this I can pay you)

---

## Known Issue: HW-131 Power Module

During development we first powered the project through an **HW-131 breadboard power supply module**. It caused problems with the **serial communication** with the Arduino, especially on the **RX line**, which made uploading code and serial monitoring unreliable. (we basically put the Arduino in a long term coma yaaay, but now it's fixed)

We solved this by dropping the HW-131 and powering the board with a **power bank** instead. If you use an HW-131 or a similar breadboard power module and run into similar serial issues, try powering the Arduino separately (USB or power bank) and making sure all grounds are shared.

---

## Future Improvements

- **Automatic cooling fan:** add a fan driven through a transistor/MOSFET or relay module that turns on when the temperature reaches the "hot" threshold and turns off when it drops back, ideally with hysteresis (e.g. on at 28 °C, off at 26 °C) to avoid rapid switching. PWM could also vary the fan speed with temperature.
- **Wireless transfer:** send data through an ESP8266 / ESP32 so it can be viewed remotely without removing the SD card. (this was the idea of one of the mentors, also to link the Arduino IDE's Serial Monitor to a live Python Terminal for live feeding)
- **Enclosure and PCB:** replace the breadboard with a soldered board and a proper case for a more robust, permanent installation. (The idea of **Bali Alaa** for a well presented and less-messy setup/wiring, again time was our main issue)
- **Threshold configuration:** make the classification thresholds adjustable with buttons or through the serial interface.

---

## Appreciation and Acknowledgment

- Thanks to Amine for the 16 GB SD card, and to our supervisor for the guidance and the powerbank (and patience).
- Supervised by **Said El Fiad**.
- Built for the **Wameedh Project Exhibition**.
- A special thanks to the **Wameedh Scientific Club** for this opportunity and for their time, dedication and supervision.
