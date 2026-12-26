**Lingua / Language / Язык:** [🇮🇹 Italiano](README.md) | 🇬🇧 English | [🇷🇺 Русский](README_ru.md)

# GMV-esp32 — Psychrometric Garage Ventilation Controller

Standalone **ESP32-based** system for smart humidity management in garages, basements, or cellars using a relay-controlled exhaust fan.

<p align="center">
  <img src="Doc/Pictures/photo_2026-12-17_15-39-19.jpg" alt="GMV-esp32 dual OLED displays" width="48%">
  <img src="Doc/Pictures/photo_2026-12-17_15-39-37.jpg" alt="GMV-esp32 complete assembly" width="48%">
</p>

---

## Purpose & How It Works

In a garage or basement, measuring **relative humidity (RH%)** alone is not enough to decide when to ventilate: bringing warm, humid outside air into a cooler room can actually increase condensation instead of drying it out.

**GMV-esp32** continuously measures temperature, relative humidity, and barometric pressure both **indoors** and **outdoors** (using two **AHT20 + BMP280** sensor modules), computes the true **absolute humidity ($AH$, in $\text{kg/kg}$ of dry air)** for both environments, and switches the exhaust fan **ON only when**:
1. indoor absolute humidity exceeds the safety threshold (`Ua_INT_TRIGGER`, default $10.0\text{ g/kg}$);
2. outdoor air is genuinely drier than indoor air by at least a minimum margin (`INTEXT_Ua_AHT20`, default $1.4\text{ g/kg}$).

Shutoff uses **hysteresis** (`Ua_INT_HYSTERESIS`, default $0.5\text{ g/kg}$) to prevent rapid relay cycling.

### Key Features
- **Dual 128×64 OLED displays** (SSD1306) via a **PCA9548A** I2C multiplexer: one dedicated to indoor readings and one to outdoor readings.
- **MicroSD CSV data logging** every 10 minutes (and immediately on every fan state change), timestamped via a **DS3231** hardware RTC.
- **On-demand offline Wi-Fi Access Point (`GMV-esp32`)** toggled via push button:
  - responsive web dashboard accessible from phone or PC (default `http://192.168.4.1`);
  - **24-hour historical chart** (indoor/outdoor absolute humidity and fan ON intervals);
  - browser-based **DS3231 RTC** date/time synchronization;
  - wireless **OTA firmware update** by uploading `firmware.bin`.
- **Fully documented hardware**: single-sided CNC-millable PCB and 3D-printable enclosure + sensor shields.

---

## Push Button Usage (OLED Display & Access Point)

The physical push button connected to `TRIGGER_PIN` (`GPIO 2`) controls both the OLED displays (to prevent burn-in) and the Wi-Fi Access Point:

| Press Duration | Condition | Action |
| :--- | :--- | :--- |
| **Short** (`50 ms` – `1 s`) | OLEDs are OFF | Temporarily turns the OLEDs ON for **8 seconds** (`DT_OLED`), then turns them off automatically. |
| **Medium** (`1 s` – `5 s`) | Not in AP mode | Permanently toggles the OLEDs between **always ON** (`OLEDON`) and **always OFF** (`OLEDOFF`). |
| **Long** (`> 5 s`) | Any state | **Enables or disables** the **Wi-Fi Access Point mode (`APMODE`)** to access the web dashboard, sync the RTC clock, and perform OTA updates. |

*(Button timing thresholds `VERY_SHORT_PRESS_TIME`, `SHORT_PRESS_TIME`, `LONG_PRESS_TIME` are defined in `include/config/hw_settings.h`; `DT_OLED` is defined in `include/config/parametri_funzionamento.h`.)*

---

## Project Structure & Where to Find Everything

### Firmware & Configuration (PlatformIO)
- **Operating parameters, psychrometric thresholds & Access Point settings**: [`include/config/parametri_funzionamento.h`](include/config/parametri_funzionamento.h)
  - Sampling interval (`DT_SAMPLINGS`), temporary OLED timeout (`DT_OLED`), SD logging interval (`MINUTITRAWRITESD`).
  - Fan control thresholds (`Ua_INT_TRIGGER`, `INTEXT_Ua_AHT20`, `Ua_INT_HYSTERESIS`).
  - Access Point credentials (`AP_SSID` and `AP_PASSWORD`).
- **Hardware pinout, I2C addresses, multiplexer channels & button timings**: [`include/config/hw_settings.h`](include/config/hw_settings.h)
- **Build flags** (e.g. `#define DEBUG`): [`include/config/define.h`](include/config/define.h)
- **PlatformIO configuration**: [`platformio.ini`](platformio.ini) and CLI notes in [`Comandi_Pio.txt`](Comandi_Pio.txt)
- **Vendored local libraries**: [`lib/`](lib/) *(kept locally in the repository to ensure offline builds and long-term reproducibility)*.

### Hardware Documentation, PCB & 3D Models
- **Wiring summary and electrical notes** (including HIGH/LOW trigger relay wiring): [`Doc/pinout.txt`](Doc/pinout.txt)
- **Schematics, PCB layout & CNC files**: [`Doc/Drawings/Schematics/`](Doc/Drawings/Schematics/)
  - Fritzing schematic (`schema_con_spinotti.fzz`) and PDFs (`schema_schem.pdf`, `basetta-esp32-nodemcu.pdf`).
  - DXF files for CNC isolation milling (`basetta-esp32-nodemcu_path_cnc.dxf`) and acid etching (`basetta-esp32-nodemcu_path_acido.dxf`).
  - Separate CNC G-code files for drilling and trace milling (`*-FORI.nc`, `*-PISTE.nc`).
- **3D models for enclosure & sensor housings**: [`Doc/Drawings/3dModels/UmiditaGarage/`](Doc/Drawings/3dModels/UmiditaGarage/)
  - FreeCAD source (`UmiditaGarage.FCStd`).
  - Exported `.step` files in `stp/`.
  - Print-ready `.3mf` files in `BambulabP1S/`.
- **Build photos**: [`Doc/Pictures/`](Doc/Pictures/)

---

## Build & Upload

This project uses **PlatformIO** (`esp32dev` board, Arduino framework):

```bash
# Build firmware
pio run

# Flash over USB
pio run -t upload

# Serial monitor (115200 baud)
pio device monitor
```

For **OTA updates**, build with `pio run`, long-press the button to start the AP, connect to `GMV-esp32`, open `http://192.168.4.1`, and upload `.pio/build/esp32dev/firmware.bin`.

---

## License

This project is released under the **GNU General Public License v3.0 (GPLv3)**.  
See the full license text in the [`LICENSE`](LICENSE) file.
