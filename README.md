# ESP32 Projects 🚀

> **Language:** C | **Framework:** ESP-IDF | **License:** [MIT](https://opensource.org)

Welcome to my repository dedicated to Embedded Systems programming! Here I collect my projects and firmware written in pure C using the official Espressif IoT Development Framework (ESP-IDF) for ESP32 microcontrollers.

## 📂 Repository Structure & Wiring Diagrams

### 🔴 Project 01: LED Basics & Terminal Inputs
* **Code:** `ESP32_01ST_CODE.c` — Controlling an external LED via terminal blocking inputs (`getchar`) with non-matching character verification.
* **Schematic Diagram:**
  
  ![LED Connection Diagram](ESP32_01ST_CODE.png)

### 🎛️ Project 02: Direct Button Tracking (Hold)
* **Code:** `ESP32_02ND_CODE.c` — Real-time tracking of the external button level to instantly switch the LED state.
* **Schematic:** 
  
  ![Diagram](ESP32_02ND_CODE.png)

---

### 🔄 Project 03: Button State Toggle (Latch)
* **Code:** `ESP32_03RD_CODE.c` — State toggle mechanism using soft edge tracking and internal pull-up configuration.
* **Schematic:** 
  
  ![Diagram](ESP32_02ND_CODE.png)

---

### 🛡️ Project 04: Advanced Software Debouncing
* **Code:** `ESP32_04TH_CODE.c` — Button trigger with software debouncing and an infinite hardware release wait-loop.
* **Schematic:** 


## 🛠️ Environment & Tools

* **Target Microcontroller:** ESP32
* **Core Framework:** ESP-IDF (v5.x)

* 
## 👤 Author

* **Mykhailo Drozdov**
* GitHub: [@Mykhailo-Drozdov](https://github.com/Mykhailo-Drozdov)
