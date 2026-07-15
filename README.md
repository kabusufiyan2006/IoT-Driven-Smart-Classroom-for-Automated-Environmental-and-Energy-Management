Here's the corresponding **README.md** section for your project **"IoT-Driven Smart Classroom for Automated Environmental and Energy Management"**, following the same professional style.

---

# 🚀 Getting Started

## Prerequisites

Before building the project, ensure you have the following installed:

* Visual Studio Code
* PlatformIO Extension *(or Arduino IDE)*
* ESP32 Development Board
* USB Cable
* DHT22 Temperature and Humidity Sensor
* HC-SR04 Ultrasonic Sensor
* IR Obstacle Sensor
* LDR (Light Dependent Resistor)
* SSD1306 OLED Display (128×64, I2C)
* 2-Channel Relay Module
* Breadboard and Jumper Wires
* Stable Wi-Fi Network
* ThingsBoard Cloud Account
* Telegram Account

> **Note:**
> The firmware is configured for **ThingsBoard MQTT integration** and **Telegram-based after-hours alert notifications**. Before uploading the firmware, update your Wi-Fi credentials, ThingsBoard device access token, Telegram Bot Token, and Telegram Group Chat ID in the source code.

---

# 📥 Installation

1. Clone the repository.

```bash
git clone https://github.com/yourusername/Connected-Classroom.git
```

> **Replace with your repository URL.**

2. Open the project using **Visual Studio Code** with **PlatformIO**, or use **Arduino IDE**.

3. Install the required libraries:

* Wire
* WiFi
* HTTPClient
* PubSubClient
* Adafruit GFX Library
* Adafruit SSD1306
* DHT Sensor Library

4. Configure your Wi-Fi credentials.

```cpp
#define WIFI_SSID "YOUR_WIFI"
#define WIFI_PASS "YOUR_PASSWORD"
```

5. Configure your ThingsBoard server and device access token.

```cpp
#define THINGSBOARD_SERVER "thingsboard.cloud"
#define THINGSBOARD_TOKEN "YOUR_DEVICE_ACCESS_TOKEN"
```

### ThingsBoard Configuration

1. Create an account on **ThingsBoard Cloud**.

2. Create a new device.

3. Copy the **Device Access Token**.

4. Replace `YOUR_DEVICE_ACCESS_TOKEN` in the firmware.

5. Create a dashboard and add widgets to visualize telemetry such as:

   * Occupancy Status
   * Temperature
   * Light Status
   * Fan Status
   * Power Consumption
   * Energy Consumption

6. Configure the Telegram Bot.

Create a Telegram bot using **BotFather** and obtain the Bot Token.

```cpp
#define BOT_TOKEN "YOUR_BOT_TOKEN"
```

7. Create a Telegram Group.

* Add your bot to the group.
* Obtain the Group Chat ID.
* Update the firmware.

```cpp
#define GROUP_CHAT_ID "-XXXXXXXXXX"
```

> **Note:** The firmware is designed to send Telegram alerts for after-hours occupancy detection. The implementation of `sendAlertAfterHours()` should be completed or customized based on your Telegram Bot API requirements.

8. Upload the firmware to the ESP32 using PlatformIO or Arduino IDE.

9. Restart the ESP32 and verify that it connects to Wi-Fi, synchronizes time via NTP, and publishes telemetry to ThingsBoard.

---

# ▶️ Usage

1. Power the ESP32-based Smart Classroom system.

2. The ESP32 connects to the configured Wi-Fi network.

3. The system synchronizes the current time using an NTP server.

4. During classroom hours, occupancy is detected using the ultrasonic sensor.

5. Outside classroom hours, both the IR sensor and ultrasonic sensor are used to detect unauthorized occupancy.

6. Ambient light intensity is measured using the LDR.

7. Classroom temperature is continuously monitored using the DHT22 sensor.

8. Based on occupancy, ambient light, and temperature:

   * Classroom lights are automatically controlled.
   * Classroom fan is automatically switched ON/OFF.

9. Capacitive touch inputs allow manual override of the lighting and fan controls.

10. The OLED display continuously shows:

    * Current Time
    * Occupancy Status
    * Light Status
    * Fan Status
    * Temperature
    * Ambient Light Reading
    * Instantaneous Power Consumption
    * Energy Consumption

11. Real-time telemetry is published to ThingsBoard using MQTT.

12. If occupancy is detected outside working hours, the system is configured to trigger a Telegram alert notification.

---

# 📁 Repository Structure

```text
Connected-Classroom/
│
├── platformio.ini          # PlatformIO project configuration
├── README.md               # Project documentation
└── src/
    └── main.cpp            # ESP32 Smart Classroom firmware
```

> **Note:** Only the files explicitly available in this conversation are included.

---

# ☁️ ThingsBoard Integration

The project uses **ThingsBoard Cloud** for real-time IoT monitoring.

The ESP32 publishes telemetry using MQTT to:

```
v1/devices/me/telemetry
```

Published telemetry includes:

* Occupancy Status
* Light Status
* Fan Status
* Power Consumption (W)
* Energy Consumption (Wh)

A custom dashboard can be created within ThingsBoard to visualize sensor readings and appliance status in real time.

---

# 🤖 Telegram Integration

The project supports Telegram-based notifications for enhanced classroom security.

Configuration requires:

* Telegram Bot Token
* Telegram Group Chat ID

When after-hours occupancy is detected, the firmware is intended to send an alert message to the configured Telegram group.

> **Note:** The Telegram configuration variables are included in the source code. The complete implementation of the `sendAlertAfterHours()` function was **not available in this conversation** and should be implemented using the Telegram Bot API.

---

# 🔗 Project Showcase

**https://www.linkedin.com/posts/abu-sufiyan-k-3419a1328_algotron2k26-tpgit-iot-activity-7433171586054094848-hhVe?utm_source=share&utm_medium=member_desktop&rcm=ACoAAFK6XqEB5FC1LAbWbZURtxTmLcfmIWD-DSo**

---

# 🔮 Future Improvements

### Already Discussed

* Complete Telegram Bot API implementation
* Extend ThingsBoard dashboard with additional widgets
* Improve MQTT RPC support for remote appliance control

### Suggestions

* Mobile application for remote monitoring
* Historical energy analytics
* Automatic attendance logging
* AI-based occupancy prediction
* Integration with smart HVAC systems
* Email and SMS notifications
* Multi-classroom monitoring dashboard
* Renewable energy integration
* Local SD card data logging

---

# 📄 License

This project is licensed under the **MIT License**.

The MIT License is recommended because it allows users to freely use, modify, distribute, and extend the project while ensuring appropriate credit is given to the original author.

---

# 👨‍💻 Author

**Abu Sufiyan K**

**Electronics and Communication Engineering (ECE) Student**

### Connect with Me

* **GitHub:** [https://github.com/kabusufiyan2006](https://github.com/kabusufiyan2006)
* **LinkedIn:** [https://www.linkedin.com/in/abu-sufiyan-k-3419a1328](https://www.linkedin.com/in/abu-sufiyan-k-3419a1328)

---

## ⭐ Support

If you found this project useful, consider giving this repository a **⭐ Star** on GitHub. Your support helps others discover the project and encourages further development.
