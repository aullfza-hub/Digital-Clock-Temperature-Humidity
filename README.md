# Digital Clock with Temperature & Humidity Monitoring

An Arduino-based digital clock with real-time clock functionality and environmental monitoring using a DHT22 sensor, DS1307 RTC module, and MAX7219 LED Matrix.

This project was developed and tested using the **Wokwi Simulator** as an embedded systems learning project.

## Project Overview

This project integrates a digital clock and an environmental monitoring system using Arduino Uno.

The system displays time, temperature, humidity, and date sequentially through an 8x32 MAX7219 LED Matrix.

## Project Objectives

- Develop an Arduino-based digital clock.
- Integrate a real-time clock module.
- Monitor temperature and humidity.
- Display sensor readings and clock information using an LED Matrix.
- Practice embedded system integration and Arduino programming.

## Components

| Component | Description |
|---|---|
| Arduino Uno | Main microcontroller |
| MAX7219 8x32 LED Matrix | Digital information display |
| DHT22 | Temperature and humidity sensor |
| DS1307 RTC | Real-time clock module |

## Wiring Configuration

| Module | Pin | Arduino Uno |
|---|---|---|
| MAX7219 | DIN | D11 |
| MAX7219 | CLK | D13 |
| MAX7219 | CS | D10 |
| DHT22 | DATA | D2 |
| DS1307 | SDA | A4 |
| DS1307 | SCL | A5 |
| All modules | VCC | 5V |
| All modules | GND | GND |

## Main Features

- Real-time clock display (HH:MM).
- Temperature monitoring in Celsius (°C).
- Relative humidity monitoring (%).
- Date display.
- Sequential information display using MAX7219 LED Matrix.
- Sensor data monitoring through Serial Monitor.

## Display Sequence

The LED Matrix cycles through four display pages:

1. Clock — displays current time.
2. Temperature — displays temperature in Celsius.
3. Humidity — displays relative humidity.
4. Date — displays current date.

After displaying the date, the system returns to the clock display.

## System Architecture

The system operates through the following process:

1. The DS1307 RTC provides time and date information.
2. The DHT22 measures temperature and humidity.
3. Arduino Uno processes the collected information.
4. The MAX7219 LED Matrix displays the information sequentially.
5. Sensor readings can also be monitored through the Serial Monitor.

## Software and Libraries

**Development Tools**
- Arduino IDE
- Wokwi Simulator

**Arduino Libraries**
- MD_Parola
- MD_MAX72XX
- DHT Sensor Library
- RTClib

**Built-in Libraries**
- SPI
- Wire

## Repository Structure

```text
Digital-Clock-Temperature-Humidity/
│
├── README.md
│
├── src/
│   └── sketch.ino
│
├── simulation/
│   ├── diagram.json
│   └── libraries.txt
│
└── docs/
    └── screenshots/
        ├── README.md
        ├── 01-circuit-diagram.png
        ├── 02-digital-clock.png
        ├── 03-temperature-celsius.png
        ├── 04-humidity.png
        ├── 05-date-display.png
        └── 06-serial-monitor.png
```

## Simulation Results

The following screenshots document the circuit configuration and simulated system outputs.

### 1. Circuit Diagram

![Circuit Diagram](docs/screenshots/01-circuit-diagram.png)

### 2. Digital Clock Display

![Digital Clock](docs/screenshots/02-digital-clock.png)

### 3. Temperature Monitoring (Celsius)

![Temperature Celsius](docs/screenshots/03-temperature-celsius.png)

### 4. Humidity Monitoring

![Humidity](docs/screenshots/04-humidity.png)

### 5. Date Display

![Date Display](docs/screenshots/05-date-display.png)

### 6. Serial Monitor

![Serial Monitor](docs/screenshots/06-serial-monitor.png)

## How to Run the Simulation

1. Open the project in Wokwi.
2. Check the Arduino Uno, DHT22, DS1307, and MAX7219 connections.
3. Make sure the required Arduino libraries are installed.
4. Start the simulation.
5. Observe the clock, temperature, humidity, and date on the LED Matrix.
6. Monitor sensor readings through the Serial Monitor.

## Project Limitations

- This project is a simulation-based implementation using Wokwi, not a physical hardware prototype.
- Sensor readings depend on the simulated DHT22 environment.
- RTC time initialization depends on the compiled program time when the RTC is not running.
- The project demonstrates basic embedded system integration rather than an industrial-grade monitoring system.

## Learning Outcomes

Through this project, I practiced:

- Arduino programming using C++.
- Interfacing multiple electronic modules.
- I2C communication with the DS1307 RTC.
- Temperature and humidity data acquisition using DHT22.
- LED Matrix control using MAX7219.
- Embedded system integration and simulation.
- Organizing and documenting an engineering project using GitHub.

## Author

**Faiza Aulia Supriatna**  
Electrical Engineering Graduate  
Interested in Embedded Systems, Internet of Things (IoT), and Electronics Engineering.
