# 💧 IoT-Based Real-Time Water Quality Monitoring System

This project presents a real-time water quality monitoring system using an **ESP32 microcontroller** and various sensors to measure **pH**, **turbidity**, and **temperature**. The data is displayed locally on an **LCD** and sent to the **Blynk IoT platform** for cloud monitoring and notifications. This helps in ensuring safe water usage in households, agriculture, and industry.

---

## 📌 Problem Statement

Water quality affects human health, agriculture, and industrial operations. Manual water testing is time-consuming and often not feasible for real-time monitoring. This project aims to automate water quality monitoring using low-cost IoT-based sensors and cloud connectivity.

---

## 🎯 Objectives

- Monitor water quality in real time using sensors
- Notify users instantly through mobile alerts when water becomes unsafe
- Display readings locally on LCD and remotely via Blynk
- Provide a scalable and cost-effective IoT solution for water safety

---

## 🔧 Components Used

| Component         | Description                             |
|------------------|-----------------------------------------|
| ESP32            | Wi-Fi-enabled microcontroller           |
| pH Sensor        | Measures acidity/alkalinity             |
| Turbidity Sensor | Detects suspended particles in water    |
| DS18B20          | Digital temperature sensor              |
| 16x2 LCD Display | Local display for sensor data           |
| Blynk App        | Cloud-based IoT dashboard and alerts    |

---

## 🛠️ Technologies

- Arduino IDE (C/C++)
- Blynk IoT Cloud Platform
- Digital & Analog Sensors
- Embedded C Programming

---

## 📂 File Structure

Water-Quality-Monitoring/
├── water_monitor.ino # Arduino source code
├── PROJECT REPORT.pdf # Complete documentation
├── README.md # You're reading it now!

---

## 📱 Mobile Integration – Blynk

The project integrates with the **Blynk IoT App**, where:
- Real-time values of pH, turbidity, and temperature are shown
- Thresholds are set for each parameter
- Notifications are sent when values exceed safe limits

---

## 👨‍💻 Working Principle

1. **Sensors** read values continuously
2. **ESP32** processes data and sends it to:
   - Local **LCD**
   - **Blynk Cloud**
3. **Blynk** triggers an alert when readings cross unsafe thresholds

---

## 📊 Results

- Real-time data successfully displayed on LCD and Blynk app
- Notifications triggered for abnormal sensor values
- Low power and low cost system

---

## 🏫 Institution

**Vasavi College of Engineering**  
CSE Department – IoT Specialization  
6th Semester Theme-Based Project (TBP A7)

---

## 📄 Documentation

See the full report in `PROJECT REPORT.pdf`

---

## 🧠 Future Improvements

- Add IoT-based control to shut off water supply during unsafe conditions
- Send email/SMS notifications in addition to Blynk alerts
- Integrate solar-powered version for rural deployment

---

## 👥 Team

**Project Leader:**  
👨‍💻 **Venkat Vivek Reddy** – 1602-22-737-057

**Team Members:**  
- Sathvik Rao – 1602-22-737-044  
- Shikara S – 1602-22-737-046  

---
