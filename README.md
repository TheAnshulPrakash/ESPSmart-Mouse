# Gyroscopic Mouse Using ESP32 and MPU6050

## Overview

This project implements a **motion-controlled mouse** using an **MPU6050 gyroscopic/accelerometer sensor** and an **ESP32 microcontroller**.  
By tilting or moving the sensor, mouse cursor movement is generated in real time. A physical button is used to trigger mouse clicks.

Two communication methods are provided to demonstrate different system designs and flexibility:

1. **Bluetooth HID Mouse** – ESP32 behaves as a standard wireless mouse  
2. **Wi-Fi TCP Mouse** – ESP32 streams sensor data over Wi-Fi to a Python script that controls the mouse

At a conceptual level:

**MPU6050 → ESP32 → Motion Data → Mouse Movement**

![Sample Image](ESPSmartMouse/ESPImage.jpg)

---

## Features

- Gyroscope-based mouse movement
- Button-based mouse click
- Two independent implementations:
  - Bluetooth HID (no PC-side software required)
  - Wi-Fi TCP streaming (Python-based receiver)
- Smooth, high-frequency updates
- Fully compatible with **ESP32 core 3.x**

---

## Hardware Used

- ESP32 development board  
- MPU6050 accelerometer + gyroscope  
- Push button  
- Jumper wires  

### Pin Connections

| Component | ESP32 Pin |
|---------|-----------|
| MPU6050 SDA | GPIO 21 |
| MPU6050 SCL | GPIO 22 |
| Button | GPIO 25 |
| VCC | 3.3V |
| GND | GND |

---

## Communication Modes

### 1. Bluetooth HID Mouse Mode

In this mode, the ESP32 presents itself as a **Bluetooth Low Energy Human Interface Device (HID)**.

- Recognized as a normal mouse by the operating system
- No drivers or additional software required
- Cursor movement is derived from MPU6050 tilt
- Button performs left-click

#### 🔧 **Highlighted Library Modification (Important)**

To support **ESP32 core version 3.x**, a **minor but necessary change** was made in the  
`ESP32-BLE-Mouse` library.

**What was changed (as done by me):**

```cpp
// Before (causes build failure on ESP32 core 3.x)
std::string deviceName;

// After (ESP32 3.x compatible)
String deviceName;
```

### 2. Wi-Fi TCP Mouse Mode

In this mode, the ESP32 streams raw motion data using a TCP socket.

- ESP32 connects to a Wi-Fi hotspot  
- A TCP server runs on the ESP32  
- MPU6050 data is transmitted continuously  
- A Python script on the host system:
  - Reads the incoming data
  - Applies thresholds and smoothing
  - Converts motion into mouse movement

### Data Format

```
x, y, z, button
```

Where:
- `x`, `y`, `z` are normalized acceleration values  
- `button` represents the click state  

This approach allows fine-grained control, easier debugging, and experimentation on the PC side.

---

## Motion Processing

- Acceleration values are normalized using:
```
raw_value / 16384.0
```

- Thresholds reduce drift and unintended movement
- Short delays prevent packet flooding
- Python-side smoothing ensures stable and natural cursor motion

---

## Credits

This project builds on excellent open-source work:

- **MPU6050 Library** by **Electronic Cats**
- **ESP32-BLE-Mouse Library** (with a minor compatibility fix applied)

Full credit goes to the original authors.

---

## Collaboration

I actively **invite collaborators** to contribute, experiment, and improve this project.  
Enhancements such as better filtering, sensor fusion, gesture mapping, or cross-platform support are especially welcome.

---

## Final Note

This project demonstrates how **embedded sensing, wireless communication, and HID emulation** can be combined into a practical and extensible human-computer interface.  
Both implementations are intentionally included to explore different design philosophies and performance trade-offs.



