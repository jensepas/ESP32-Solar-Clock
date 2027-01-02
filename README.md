# ESP32-Solar-Clock

<img width="800" height="450" alt="solar-clock" src="docs/SolarClock.png" />

Firmware for **ESP32-C3 Super Mini** with a **1.28″ round GC9A01** display (240×240) and **CST816** capacitive touch. Displays a realistic horizontal **sundial** with dynamic shadow, true solar time, and local legal time.

## Features

- **Horizontal sundial**: hour lines computed from your latitude (North and South hemispheres), North marker (`N`), conical dynamic shadow, and daytime arc showing the current Sun position.
- **Dual time display**: local legal time (NTP + POSIX timezone with automatic DST) and true solar time.
- **Automatic night mode**: dims the backlight (`GPIO 3` PWM) and switches to a dark palette when the Sun is below the horizon.
- **Touchscreen Details view**: a simple tap on the screen toggles between the **Dial** view and the **Details** view (location, coordinates, azimuth, elevation, equation of time, sunrise/sunset, IP address).
- **Built-in captive portal & web configuration**: no recompilation needed — Wi-Fi credentials, location name, latitude, longitude, and POSIX timezone are saved in NVS flash memory (`Preferences`).

## Hardware Pinout (ESP32-C3)

| Signal | GPIO | Notes |
|--------|------|-------|
| **SCLK** | `6` | SPI Clock |
| **MOSI** | `7` | SPI Data |
| **CS** | `10` | Display Chip Select |
| **DC** | `2` | Data / Command |
| **RST** | `1` | Reset |
| **BL** | `3` | Backlight (LEDC PWM channel 0) |
| **Touch SDA** | `4` | CST816 I2C (`0x15`) |
| **Touch SCL** | `5` | CST816 I2C |

## Wi-Fi & Configuration Portal

**First-time setup** (when no Wi-Fi SSID is configured):

1. The device starts an open access point named **`Horloge-Setup`**.
2. Connect to **`Horloge-Setup`** — the captive portal opens automatically (otherwise open **`http://192.168.4.1`**).
3. Enter your **Wi-Fi SSID**, **password**, **location**, **latitude**, **longitude**, and **timezone (POSIX)** (default: `CET-1CEST,M3.5.0,M10.5.0/3` for `Europe/Paris`), then click **Save & Reboot**.

**Reconfigure anytime**:

- Open **`http://<device-ip>`** from any browser on your local network (the IP address is shown in the **Details** view).
- If the configured Wi-Fi is unreachable for more than 10 seconds, the fallback **`Horloge-Setup`** access point starts automatically.

## Dependencies

- [LovyanGFX](https://github.com/lovyan03/LovyanGFX) (`^1.2.7`)
- [SolarCalculator](https://github.com/jpb10/SolarCalculator) (`^2.0.1`)
- Built-in ESP32 Arduino libraries: `WiFi`, `WebServer`, `DNSServer`, `Preferences`, `Wire`
