# ESP32 Dual Analog Clock (TFT)

This project implements a digital representation of two analog clocks on an ST7735 TFT display using an ESP32. It features automatic time synchronization via NTP and includes specific configuration for connecting to WPA2-Enterprise networks (like **eduroam**), making it ideal for university environments.

## 📸 Features

* **Dual Clock Faces:** Renders a primary clock and a smaller, scaled-down secondary clock simultaneously.
* **Accurate Timekeeping:** Syncs with `pool.ntp.org` to ensure precise time.
* **Eduroam Support:** Pre-configured logic to handle WPA2-Enterprise authentication (Identity/Username/Password).
* **Smooth Graphics:** Uses the optimized `TFT_eSPI` library for fast rendering.
* **Visual Elements:** Includes second, minute, and hour hands with distinct colors and centralized drawing logic.

## 🛠️ Hardware Requirements

* **Microcontroller:** ESP32 (specifically tested on ESP32 Nano/Dev modules).
* **Display:** ST7735 TFT Display (or compatible SPI display supported by TFT_eSPI).
* **Connections:** Standard SPI connections (MOSI, SCLK, CS, DC, RST).

## 🔌 Wiring

You must define your pins inside the `User_Setup.h` file within the `TFT_eSPI` library folder, not in the main sketch. A typical wiring setup for ESP32 to ST7735 looks like this:

| TFT Pin | ESP32 Pin |
| :--- | :--- |
| VCC | 3.3V |
| GND | GND |
| CS | GPIO 5 |
| RESET | GPIO 4 |
| A0 / DC | GPIO 2 |
| SDA / MOSI | GPIO 23 |
| SCK / CLK | GPIO 18 |
| LED | 3.3V |



## 💾 Software Dependencies

This project requires the following libraries installed via the Arduino IDE Library Manager:

1.  **[TFT_eSPI](https://github.com/Bodmer/TFT_eSPI)** by Bodmer
2.  **WiFi** (Built-in ESP32)
3.  **esp_eap_client** (If not included in your board definitions, usually built-in for newer ESP32 cores).

## ⚙️ Configuration

### 1. WiFi Setup
Open the main `.ino` file and edit the top configuration block. 

**Important:** Do not commit your real password to GitHub.

```cpp
// configure your connection here
#define USE_EDUROAM 1 // Set to 1 for Eduroam, 0 for Home WiFi

// For Eduroam (WPA2-Enterprise)
#define WIFI_USER "your_username@domain.edu"
#define WIFI_SSID "" // Usually empty for Eduroam or "eduroam"
#define WIFI_PASS "your_password"

// For Home WiFi (WPA2-Personal)
#define WIFI_SSID "Your_Home_SSID"
#define WIFI_PASS "Your_Home_Password"
