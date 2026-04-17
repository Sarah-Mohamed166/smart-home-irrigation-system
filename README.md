<p align="center">
  <img src="images/logo.png" alt="Smart Home Irrigation System Logo" width="300"/>
</p>

<h1 align="center">🌱 Smart Home Irrigation System</h1>

<p align="center">
An embedded smart home project that automates garden irrigation using soil moisture sensing, rain detection, and relay-controlled water pumping.
</p>
<p align="center">
  <img src="images/logo.png" width="250"/>
</p>

<h1 align="center">🌱 Smart Home Irrigation System</h1>

<p align="center">
  <b>Embedded system for automated irrigation using sensors and Arduino</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Arduino-UNO-blue?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/ATmega32-Microcontroller-green?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/Project-Active-brightgreen?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/Domain-Embedded%20Systems-orange?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge"/>
</p>
---

## 📌 Project Overview

This system is designed to automatically water plants based on environmental conditions. It uses sensors to detect soil moisture and rainfall, ensuring efficient water usage and reducing manual effort.

---

## ⚙️ Features

- 🌧️ Rain detection system  
- 🌱 Soil moisture monitoring  
- 💧 Automatic water pump control  
- 📟 LCD display for system status  
- 🔢 Keypad for user input  
- 🔁 Continuous automation loop  
- 🧪 Proteus simulation  

---

## 🧩 Components

- ATmega32 / Arduino Uno  
- Soil Moisture Sensor  
- Raindrop Sensor  
- Relay Module  
- Water Pump  
- LCD Display (16x2)  
- Keypad (4x3)  

---

## 🔄 How It Works

1. The system initializes all components (LCD, sensors, keypad).  
2. It continuously reads:  
   - Soil moisture level  
   - Rain sensor status  
3. If:  
   - Soil is dry AND no rain detected → pump turns ON  
   - Otherwise → pump turns OFF  
4. The LCD displays system status.  
5. User can set thresholds using keypad.  

---

## 🔌 Connections Summary

- LCD connected via I2C (SDA → A4, SCL → A5)  
- Sensors connected to analog pins  
- Relay connected to digital output (pump control)  
- Keypad connected to ATmega I/O pins  

---

## 🧪 Simulation

The system was designed and tested using Proteus simulation software.  

📁 See: `simulation/proteus_info.md`  

---

## 🏗️ System Design

The project includes:  
- Embedded system logic  
- Sensor-based decision making  
- Real-time monitoring  
- Automation loop  

📁 See: `docs/architecture.md`  

---

## ⚠️ Challenges

- Interfacing multiple components with ATmega32  
- Managing I2C communication  
- Relay calibration  
- Time constraints during development  

---

## 📊 Conclusion

This project demonstrates how smart home technology can automate everyday tasks like irrigation, improving efficiency and sustainability.

---

## ✍️ Author

**Sara Walid**  
Artificial Intelligence Engineer  

---

## 📜 License

This project is licensed under the MIT License.
