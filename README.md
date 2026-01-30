# 🤖 ESP32 Local AI Terminal (Ollama)

A fully interactive, touch-screen terminal built for the ESP32 (4.0" ST7796) that communicates with a local **Ollama** server via a Python Flask relay. Features a custom QWERTY-style virtual keyboard and high-sensitivity touch controls.

![License](https://img.shields.io/badge/license-MIT-green)
![Platform](https://img.shields.io/badge/platform-ESP32-blue)
![Python](https://img.shields.io/badge/python-3.11-blue)
![Ollama](https://img.shields.io/badge/AI-Ollama-orange)

## 🚀 Tech Stack & Libraries

### Hardware / Embedded (C++)
![Arduino](https://img.shields.io/badge/-Arduino-00979D?style=flat&logo=Arduino&logoColor=white)
![LovyanGFX](https://img.shields.io/badge/Library-LovyanGFX-ff69b4)
![SPI](https://img.shields.io/badge/Protocol-SPI-lightgrey)
![LVGL](https://img.shields.io/badge/Framework-LVGL-81292B?style=flat&logo=lvgl&logoColor=white)

* **LovyanGFX**: High-performance display driver for the ST7796.
* **XPT2046_Touchscreen**: For resistive touch handling.
* **WiFi & HTTPClient**: For network communication with the relay.

### Backend Relay (Python)
![Python](https://img.shields.io/badge/Python-3.11-3776AB?style=flat&logo=python&logoColor=white)
![Flask](https://img.shields.io/badge/Framework-Flask-000000?style=flat&logo=flask&logoColor=white)
![Requests](https://img.shields.io/badge/Library-Requests-002260)

* **Flask**: Handles the API endpoints between the ESP32 and Ollama.
* **Requests**: Manages the local POST/GET calls to the Ollama API.

---

## 🛠️ Setup Instructions

### 1. Python Relay (PC Side)
Ensure you have [Ollama](https://ollama.com/) installed and running.
```bash
# Install dependencies
pip install flask requests

# Run the relay
python cyd_relay.py

2. ESP32 Configuration
Open the .ino file in Arduino IDE.

Update your ssid and password.

Set the serverBase IP address to match your PC's local IP (e.g., 192.168.1.xxx).

Upload to your 4.0" ESP32 Display.

⌨️ FeaturesCustom Virtual Keyboard: Optimized for 480x320 resolution.High Sensitivity: Adjusted pressure thresholds ($Z > 5$) for responsive typing.Global Touch: Interactive interface across the entire screen surface.Clear & Send: Rapid prompt management buttons.

📸 Demo
https://vm.tiktok.com/ZS91mr8UaMMNX-4bZvk/ This post is shared via TikTok Lite. Download TikTok Lite to enjoy more posts:  https://www.tiktok.com/tiktoklite

