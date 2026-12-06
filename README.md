<div align="center">

![banner](assets/banner2.svg)

<img src="https://img.shields.io/badge/Framework-ESP--IDF-5ad1ff?style=flat-square&labelColor=0b1a2a" width="170">&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;

</div>

Welcome to my repository dedicated to Embedded Systems programming! Here I collect my projects and firmware written in pure C using the official Espressif IoT Development Framework (ESP-IDF) for ESP32 microcontrollers

![Repository Structure](assets/h2-structure.svg)

### 🔴 Project 01: LED Basics & Terminal Inputs
* **Code:** `ESP32_01ST_CODE.c` — Controlling an external LED via terminal blocking inputs (`getchar`)
* **Schematic:**

  ![Diagram](ESP32_01ST_CODE.png)

---

### 🎛️ Project 02: Direct Button Tracking (Hold)
* **Code:** `ESP32_02ND_CODE.c` — Real-time tracking of the external button level to instantly switch the LED state
* **Schematic:**

  ![Diagram](ESP32_02ND_CODE.png)

---

### 🔄 Project 03: Button State Toggle (Latch)
* **Code:** `ESP32_03RD_CODE.c` — State toggle mechanism using soft edge tracking and internal pull-up configuration
* **Schematic:**

  ![Diagram](ESP32_02ND_CODE.png)

---

### 🛡️ Project 04: Advanced Software Debouncing
* **Code:** `ESP32_04TH_CODE.c` — Button trigger with software debouncing and an infinite hardware release wait-loop
* **Schematic:**

  ![Diagram](ESP32_02ND_CODE.png)

---

### 🚦 Project 05: Two-LED Alternator
* **Code:** `ESP32_05TH_CODE.c` — Switching between Green (`GPIO 4`) and Red (`GPIO 5`) LEDs on each button press with software debouncing
* **Schematic:**

  ![Diagram](ESP32_05TH_CODE.png)

---

### 🌈 Project 06: RGB Sequence & Mode Selector
* **Code:** `ESP32_06TH_CODE.c` — Startup running-light animation across Red (`GPIO 4`), Green (`GPIO 5`), and Blue (`GPIO 22`) LEDs, followed by cyclic color switching
* **Schematic:**

  ![Diagram](ESP32_06TH_CODE.png)

---

### ⚡ Project 07: Hardware Interrupts & FreeRTOS Queues
* **Code:** `ESP32_07TH_CODE.c` — Hardware edge interrupts (`GPIO_INTR_NEGEDGE`) sending events from ISR to a FreeRTOS queue with non-blocking `esp_timer` debounce
* **Schematic:**

  ![Diagram](ESP32_06TH_CODE.png)

---

### 🎵 Project 08: Multitasking Music Box & Light Show
* **Code:** `ESP32_08TH_CODE.c` — Parallel FreeRTOS tasks playing a melody via PWM (`LEDC` on `GPIO 23`) synchronized with 6 lighting patterns across three LEDs
* **Schematic:**

  ![Diagram](ESP32_08TH_CODE.png)

---

![Environment and Tools](assets/h2-tools.svg)

* **Target Microcontroller:** ESP32
* **Core Framework:** ESP-IDF (v5.x)

![Author](assets/h2-author.svg)

**Mykhailo Drozdov** · [@Mykhailo-Drozdov](https://github.com/Mykhailo-Drozdov)

![footer](assets/footer2.svg)
