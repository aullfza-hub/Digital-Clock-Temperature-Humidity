# Digital Clock with Temperature & Humidity Monitoring

An Arduino-based digital clock with real-time clock functionality and environmental monitoring. This project uses a MAX7219 LED Matrix to display time, temperature, humidity, and date.

The project is developed and tested through **Wokwi simulation**.

## Project Overview

This project combines a digital clock and a basic environmental monitoring system using Arduino Uno.

The system displays:
- Real-time clock (HH:MM)
- Temperature in Celsius (°C)
- Relative humidity (%)
- Current date

## Components

| Component | Function |
|---|---|
| Arduino Uno | Main microcontroller |
| MAX7219 8x32 LED Matrix | Information display |
| DHT22 | Temperature and humidity sensor |
| DS1307 RTC | Real-time clock module |

## Wiring Configuration

| Component | Arduino Pin |
|---|---|
| MAX7219 DIN | D11 |
| MAX7219 CLK | D13 |
| MAX7219 CS | D10 |
| DHT22 DATA | D2 |
| DS1307 SDA | A4 |
| DS1307 SCL | A5 |
| VCC | 5V |
| GND | GND |

## Features

1. Displays real-time clock information using the DS1307 RTC.
2. Measures temperature using the DHT22 sensor.
3. Measures relative humidity using the DHT22 sensor.
4. Displays temperature exclusively in Celsius.
5. Uses a MAX7219 LED Matrix for sequential information display.

## Software and Libraries

- Arduino IDE
- Wokwi Simulator
- MD_Parola
- MD_MAX72XX
- DHT Sensor Library
- RTClib
- SPI
- Wire

## Display Sequence

The LED Matrix cycles through four display pages:

1. Clock
2. Temperature (°C)
3. Humidity (%)
4. Date

## Simulation

This project is implemented and tested in the Wokwi online simulator. The simulation demonstrates the integration of an RTC module, a temperature and humidity sensor, and an LED Matrix display.

## Project Limitations

- This project is a simulation-based implementation, not a physical hardware prototype.
- Sensor readings depend on the simulated DHT22 input.
- The RTC time is initialized from the compiled program time when the RTC is not running.

## Learning Outcomes

Through this project, I practiced:

- Arduino programming with C++.
- Interfacing multiple electronic modules.
- I2C communication using the DS1307 RTC.
- Sensor data acquisition using DHT22.
- LED Matrix control using MAX7219.
- Embedded system integration and simulation.

## Author

**Faiza Aulia Supriatna**  
Electrical Engineering Graduate
