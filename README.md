# 🚨 Arduino-Based Smart Safety Monitoring System

<p align="center">
  <img src="https://img.shields.io/badge/Platform-Arduino-00979D?style=for-the-badge&logo=arduino&logoColor=white" alt="Arduino">
  <img src="https://img.shields.io/badge/Language-C%2FC%2B%2B-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" alt="C/C++">
  <img src="https://img.shields.io/badge/Status-Completed-2EA44F?style=for-the-badge" alt="Completed">
</p>

<p align="center">
  <b>🔐 A smart Arduino-based safety, monitoring and automated cooling system</b>
</p>

---

## 🌟 About the Project

The **Arduino-Based Smart Safety Monitoring System** is an embedded system designed to monitor **temperature, humidity and smoke/gas conditions** while providing an automated cooling response and sensor fault indication.

The system combines environmental sensors, an LCD display, a servo-controlled cooling mechanism, LED and buzzer alerts to create a practical **smart room safety and climate-monitoring system**.

> 💡 **Our goal:** To create a compact system that can monitor environmental conditions, display important information, respond automatically to high temperature, and detect sensor faults.

---

## ✨ Key Features

| Feature                        | Description                                                                      |
| ------------------------------ | -------------------------------------------------------------------------------- |
| 🌡️ **Temperature Monitoring** | Continuously monitors room temperature using DHT22                               |
| 💧 **Humidity Monitoring**     | Measures the humidity level of the room                                          |
| 🔥 **Smoke/Gas Detection**     | MQ-2 monitors the environment for smoke/gas                                      |
| 🖥️ **LCD Display**            | Displays temperature, humidity and smoke/gas status                              |
| ❄️ **Automatic Cooling**       | Servo activates the cooling switch when temperature exceeds the programmed limit |
| 🔄 **Cooling Cycle**           | Cooling and resting periods are controlled automatically                         |
| 🚨 **Fault Detection**         | Detects abnormal DHT22 sensor readings                                           |
| 💡 **LED Alert**               | LED blinks when a DHT22 fault is detected                                        |
| 🔊 **Buzzer Alert**            | Buzzer provides an audible warning during sensor failure                         |

---

## 🔧 Components Used

### 🧠 Controller

* Arduino Uno

### 📡 Sensors

* DHT22 Temperature & Humidity Sensor
* MQ-2 Gas/Smoke Sensor

### 💡 Output & Control Devices

* LCD Display
* Servo Motor
* Push Button
* LED
* Buzzer

---

## ⚙️ How It Works

The system continuously monitors the room environment and responds according to the sensor readings and conditions defined in the program.

### 🌡️ 1. Temperature & Humidity Detection

The **DHT22 sensor** continuously measures:

* 🌡️ Temperature
* 💧 Humidity

The Arduino processes these values and displays them on the LCD.

### 🔥 2. Smoke/Gas Detection

At the same time, the **MQ-2 sensor** monitors the environment for smoke or gas.

The current smoke/gas detection status is also displayed on the LCD.

### 🖥️ 3. LCD Monitoring

The LCD provides the user with the current environmental information.

The system displays:

**Temperature → Humidity → Smoke/Gas Detection**

This allows the important environmental conditions to be monitored directly from the display.

### ❄️ 4. Automatic Cooling System

The Arduino continuously compares the measured temperature with the **temperature limit defined in the program**.

When the temperature rises above the specified limit:

1. The servo motor changes its position.
2. The servo presses the **cooling push button**.
3. The connected cooling mechanism, such as a fan or AC, is switched on.
4. The cooling mechanism remains active for the programmed cooling duration.
5. After the cooling period, the servo returns to its resting position.
6. The system remains in the resting state for the programmed interval before the next cooling cycle.

For **simulation/testing purposes**, the cooling cycle is configured to run for approximately **10 seconds**, followed by a **3-second resting period**. In a real-world implementation, the intended cycle could be approximately **1 hour of operation followed by a 5–10 minute rest period**, depending on the actual cooling requirements.

This creates an **automatic temperature-based cooling cycle** without requiring continuous manual operation.

### 🚨 5. DHT22 Fault Detection

The system also checks whether the **DHT22 temperature and humidity sensor is functioning correctly**.

If an abnormal or invalid DHT22 reading indicates a sensor fault:

* 💡 The LED starts blinking.
* 🔊 The buzzer starts beeping.

This provides both **visual and audible warnings** when the temperature and humidity sensor is disconnected or malfunctioning.

---

## 🔄 System Flow

```text
              ┌─────────────────────┐
              │      Arduino UNO     │
              │    🧠 Controller     │
              └──────────┬──────────┘
                         │
              ┌──────────┴──────────┐
              │                     │
              ▼                     ▼
        ┌───────────┐         ┌───────────┐
        │   DHT22   │         │   MQ-2    │
        │ 🌡️ Temp.  │         │ 🔥 Smoke  │
        │ 💧 Humid. │         │   / Gas   │
        └─────┬─────┘         └─────┬─────┘
              │                     │
              └──────────┬──────────┘
                         ▼
                ┌─────────────────┐
                │  Data Processing│
                │  & Fault Check  │
                └────────┬────────┘
                         │
          ┌──────────────┼───────────────┐
          ▼              ▼               ▼
     ┌──────────┐   ┌──────────┐   ┌──────────┐
     │   LCD    │   │  Servo   │   │ LED + 🔊 │
     │ 🖥️ Data  │   │ ❄️ Cool. │   │  Fault   │
     └──────────┘   └──────────┘   └──────────┘
```

---

## 🔌 Circuit Diagram

<p align="center">
  <img src="images/circuit.png" alt="Arduino Safety System Circuit" width="850">
</p>

The circuit integrates the Arduino with the DHT22, MQ-2, LCD, servo motor, push button, LED and buzzer to form the complete monitoring and control system.

---

## 🖥️ System Demonstration

### 🌡️ Normal Monitoring

<p align="center">
  <img src="images/simulation.png" alt="Normal System Simulation" width="850">
</p>

The system displays the environmental readings and smoke/gas status while operating normally.

### 🚨 Fault Detection

<p align="center">
  <img src="images/simulation_model.png" alt="DHT22 Fault Detection" width="850">
</p>

When a DHT22 fault is detected, the system provides a visual warning through the **blinking LED** and an audible warning through the **buzzer**.

---

## 🔗 Wokwi Project

The complete project can be explored through the interactive Wokwi simulation:

👉 **https://wokwi.com/projects/471726662144451585**

---

## 📂 Project Structure

```text
Arduino_Project/
│
├── ArduinoProject.ino
│       └── Main Arduino source code
│
├── diagram.json
│       └── Circuit configuration
│
├── libraries.txt
│       └── Required libraries
│
├── README.md
│       └── Project documentation
│
└── images/
        ├── circuit.png
        │       └── Circuit diagram
        │
        ├── simulation.png
        │       └── Normal working state
        │
        └── simulation_model.png
                └── Fault detection state
```

---

## 🧪 System Testing

The system was tested for:

* ✅ Temperature and humidity monitoring
* ✅ Smoke/gas detection
* ✅ LCD display operation
* ✅ Temperature-based cooling activation
* ✅ Servo-controlled cooling switch
* ✅ Automatic cooling and resting cycle
* ✅ DHT22 fault detection
* ✅ LED fault indication
* ✅ Buzzer fault indication

---

## 🎯 Learning Outcomes

This project provided practical experience in:

* 🔌 Arduino interfacing
* 📡 Sensor integration
* 🧠 Embedded-system programming
* 📊 Sensor data processing
* 🖥️ LCD interfacing
* ⚙️ Servo motor control
* ❄️ Automated control systems
* 🚨 Fault detection
* 🐛 Debugging and troubleshooting
* 🤝 Collaborative project development

---

## 🔮 Future Improvements

Possible future enhancements include:

* 📱 Mobile-based monitoring
* ☁️ IoT and cloud data logging
* 📈 Real-time monitoring graphs
* 🔊 Advanced emergency alerts
* 🤖 Improved fault-detection algorithms
* 🌐 Web-based monitoring dashboard
* 🔋 Battery-powered operation

---

## 👩‍💻 Project Contributors

### 🤝 Developed By

**Gauri Banka(https://github.com/settings/profile)**
**Haripriya(https://github.com/haripriya-droid)**

This project was collaboratively designed, programmed, tested and developed by both contributors.

---

## ❤️ Acknowledgement

This project was developed as a hands-on exploration of **Arduino, embedded systems, sensor interfacing, automated control and fault detection**.

<p align="center">
  <b>🚀 Built with curiosity, teamwork & lots of debugging! ❤️</b>
</p>

<p align="center">
  ⭐ If you found this project interesting, consider giving the repository a star! ⭐
</p>

