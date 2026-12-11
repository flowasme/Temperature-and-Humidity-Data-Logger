# Temperature and Humidity Data Logger

An Arduino UNO based data logger that measures temperature and humidity, shows them live on an LCD, signals their levels with LEDs, and saves every reading to a microSD card. The recorded CSV file is then analyzed with Python (pandas + Matplotlib) to produce graphs and summary statistics.

This project was built for the **Wameedh Project Exhibition**, under the supervision of **<!-- SUPERVISOR NAME -->**.

📊 **Presentation:** [View on Canva](https://canva.link/u5wzwrkp19mibcx)

---

## Group Members

- Mehdi FERHAT (me)
- AbdEssamed Tebbi
- Ouelaa Mohamed Said

---

## Table of Contents

1. [Overview](#overview)
2. [Functionalities](#functionalities)
3. [Hardware](#hardware)
4. [Circuit and Wiring](#circuit-and-wiring)
5. [Powering the Project](#powering-the-project)
6. [Code Structure and Flow of Execution](#code-structure-and-flow-of-execution)
7. [Classification Criteria](#classification-criteria)
8. [Part 2: Data Processing with Python](#part-2-data-processing-with-python)
9. [Repository Files](#repository-files)
10. [Results and Examples](#results-and-examples)
11. [Project Pictures](#project-pictures)
12. [Known Issue: HW-131 Power Module](#known-issue-hw-131-power-module)
13. [Future Improvements](#future-improvements)
14. [Acknowledgments](#acknowledgments)

---

## Overview

The project is split into two parts:

| Part | Level | Role |
|------|-------|------|
| **Part 1** | Arduino / circuit | Gathers the raw data: reads the sensor, displays it, signals it, logs it |
| **Part 2** | Computer | Processes the data: cleans, analyzes and plots the CSV file |

The Arduino reads the **DHT11** sensor every **2 seconds**, shows the values on a **16x2 I2C LCD**, signals their levels with **LEDs** (and a buzzer alert), and saves them to a **microSD card**. Once logging is done, the CSV file is copied manually from the card to a computer, where Python turns the raw data into graphs and statistics. Transferring by SD card was chosen on purpose, since Wi-Fi transfer would add unnecessary complexity.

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

<!-- Insert the circuit diagram image here -->
<!-- ![Circuit diagram](images/circuit_diagram.png) -->

Notes:
- The SD card module works at 3.3 V logic, so the Arduino's 5 V signal lines going to it pass through **voltage dividers** (3.3 kΩ + 1.7 kΩ).
- Each LED has its own 220 Ω current-limiting resistor.
- The LCD communicates over I2C (SDA / SCL).

<!-- Add a pin mapping table here if you want, e.g.:
| Component | Arduino Pin |
|-----------|-------------|
| DHT11 data | |
| ... | |
-->

---

## Powering the Project

The system is powered by a **Hoco J100 power bank** (10000 mAh, 5 V, 2.1 A max), which makes it fully portable for logging away from a computer. The Arduino distributes power to the SD card module, the DHT11 sensor and the LCD.

See also the [known issue with the HW-131 module](#known-issue-hw-131-power-module).

---

## Code Structure and Flow of Execution

The Arduino program follows a simple loop:

```
setup()  ->  Read DHT sensor  ->  Classify values  ->  Display (LCD + LEDs)
   ^                                                          |
   |                                                          v
Delay 2 s  <-  Log data to SD card  <-  Alert if conditions hold
```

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

### Requirements

```bash
pip install pandas matplotlib
```

### Usage

```bash
python analyze_data.py
```

Outputs: `temperature.png`, `humidity.png`, `summary.png`.

---

## Repository Files

<!-- Describe each file here. Suggested structure: -->

```
Temperature-and-Humidity-Data-Logger/
├── <!-- arduino sketch folder / .ino file -->
├── analyze_data.py
├── DHT11.CSV
├── temperature.png
├── humidity.png
├── summary.png
├── images/
└── README.md
```

| File | Description |
|------|-------------|
| | |
| | |

---

## Results and Examples

A sample run of about 10 minutes, with the sensor exposed to a heat source and then left to cool:

| | Min | Average | Max |
|---|-----|---------|-----|
| **Temperature (°C)** | 18.6 | 28.4 | 52.7 |
| **Humidity (%)** | 9 | 43 | 80 |

<!-- Insert example outputs here -->
<!-- ![Temperature over time](temperature.png) -->
<!-- ![Humidity over time](humidity.png) -->
<!-- ![Summary](summary.png) -->

<!-- Add a snippet of the CSV file here -->

---

## Project Pictures

<!-- Insert pictures of the final project here -->
<!-- ![Final project](images/final_project_1.jpg) -->

---

## Known Issue: HW-131 Power Module

During development we first powered the project through an **HW-131 breadboard power supply module**. It caused problems with the **serial communication** with the Arduino, especially on the **RX line**, which made uploading code and serial monitoring unreliable.

We solved this by dropping the HW-131 and powering the board with a **power bank** instead. If you use an HW-131 or a similar breadboard power module and run into similar serial issues, try powering the Arduino separately (USB or power bank) and making sure all grounds are shared.

---

## Future Improvements

- **Automatic cooling fan:** add a fan driven through a transistor/MOSFET or relay module that turns on when the temperature reaches the "hot" threshold and turns off when it drops back, ideally with hysteresis (e.g. on at 28 °C, off at 26 °C) to avoid rapid switching. PWM could also vary the fan speed with temperature.
- **Humidity stabilizer:** add an ultrasonic mist maker (a vibrating piezo disc that breaks water droplets into a fine mist) that starts when humidity falls to the "low" class, so the droplets evaporate into the air and raise the humidity, and stops once it returns to the medium range.
- **Real-time clock (RTC):** add a DS3231 module so each record carries a real date and time instead of relying on time since startup.
- **More accurate sensor:** replace the DHT11 (about ±2 °C, ±5 % RH) with a DHT22 or SHT31 for better precision and resolution.
- **Wireless transfer:** send data through an ESP8266 / ESP32 so it can be viewed remotely without removing the SD card.
- **Enclosure and PCB:** replace the breadboard with a soldered board and a proper case for a more robust, permanent installation.
- **Threshold configuration:** make the classification thresholds adjustable with buttons or through the serial interface.

---

## Acknowledgments

- Thanks to Amine for the 16 GB SD card.
- Supervised by **<!-- SUPERVISOR NAME -->**.
- Built for the **Wameedh Project Exhibition**.

<!-- Add license information here if needed -->
