# 🌿 Greenhouse Monitoring System (Wokwi Simulation)

A simulated embedded firmware system that monitors **temperature and humidity** inside a greenhouse using a **DHT22 sensor**.  
The system dynamically controls LED brightness based on temperature, simulating **fan/light control**, and displays real-time data on the **UART serial monitor**.

---

## 🧠 Project Overview
- **Objective:** Maintain healthy environmental conditions inside a greenhouse.
- **Sensor:** DHT22 (Temperature & Humidity)
- **Controller:** Arduino Uno
- **Actuator:** LED (represents fan or grow light)
- **Output:** UART Serial Monitor

---

## ⚙️ Features
✅ Reads real-time temperature and humidity values  
✅ Adjusts LED brightness based on temperature  
✅ Prints status messages over UART  
✅ Supports manual or automatic mode via firmware logic  
✅ Fully simulated on **Wokwi**  

---

## 🧰 Tech Stack
- Embedded C / Arduino
- UART / PWM / GPIO
- DHT22 Sensor (Wokwi)
- LED brightness control
- Serial communication

---

## 📸 Simulation Snapshots
### Wiring Setup
![wiring_diagram](wiring_diagram.png)

### Running Simulation
The LED brightness and serial logs vary automatically based on simulated temperature.

![simulation_running](simulation_running.png)

---

## 🚀 Next Steps
- Add automatic fan control via PWM signal  
- Add OLED display for live sensor readings  
- Integrate cloud logging using MQTT for IoT dashboard  

---

## 👨‍💻 Author
**Akash Adrashannavar**  
MS in IoT, Drexel University  
[LinkedIn](https://www.linkedin.com/in/akash-adrashannavar-a4b8a4271/)
