# Novis Hexa-SDR (v2.1)

> **A Kid-Friendly, 6-Band, 10-Watt HF Software-Defined Radio Transceiver with Built-In 500 Hz CW Decoder & Zero-Cost USB-C CAT (`aegis-hf` Ready)**  
> **Designed by:** John Durham (**KD8UFZ**)  
> **Bands:** 80m · 40m · 20m · 17m · 15m · 12m | **Modes:** CW, SSB (LSB / USB), & `EXT-DATA` | **Power:** 0.1 W – 10 W Adjustable

![Novis Hexa-SDR v2.1 System Architecture](./assets/architecture.svg)

---

## What Is the Novis Hexa-SDR (v2.1)?

Imagine building a pocket-sized metal radio that lets you talk to amateur radio operators across the country—or all the way across the ocean—using **voice (SSB)**, **Morse code (CW)**, or modern **computer digital modes like `aegis-hf`, WSJT-X, and JS8Call** over a single USB-C cable!

The **Novis Hexa-SDR (v2.1)** is an open-source, 6-band High Frequency (HF) **Software-Defined Radio (SDR)** transceiver designed by **John Durham (KD8UFZ)** so that **middle-school students, STEM clubs, and beginner ham operators** can understand *every single circuit block* and build it safely in five modular kits (**Kit A through Kit E**) on one unified KiCad motherboard.

### What's New in Version 2.1?
1. **Top-of-Screen 500 Hz Live CW Decoder Strip:** A real-time **Goertzel DSP tone detector** locked to `500.0 Hz` (`10 kHz` sample rate, `N = 100`) decodes incoming Morse code automatically and scrolls the text right-to-left across the top banner (`Y = 26..52`) of the 4.0" screen!
2. **Zero-Cost USB-C CAT, PTT & `aegis-hf` Support (\$0.00 Added Hardware):** Plug a standard USB-C cable into the ESP32-S3 and get instant `115200 baud` Kenwood/Elecraft-compatible ASCII CAT control (`FA`, `MD`, `TX`, `RX`, `IF`, `ID`), hardware `RTS`/`DTR` PTT & CW keying, and a dedicated **`EXT-DATA` (`[CAT: AEGIS-HF]`)** mode for `aegis-hf`, KiloCW, WSJT-X, JS8Call, and FLRIG—with **zero extra chips or jacks**!
3. **Visual Beginner Guides:** Five crisp SVG engineering diagrams in [`./assets/`](./assets/) covering architecture, enclosure stacking, the 4.0" screen map, toroid turn-counting, and single-cable USB-C digital wiring.

---

## 6-Band HF Coverage (80m to 12m)

We replaced 10m with the classic **80-meter band (3.5 MHz)** while keeping our clean 6-relay filter matrix—giving you reliable day-and-night worldwide radio coverage:

| Band | Frequency Range | Default Sideband | What It's Great For |
| :--- | :---: | :---: | :--- |
| **80m** | 3.500 – 4.000 MHz | **LSB** | Nighttime regional chats & local nets |
| **40m** | 7.000 – 7.300 MHz | **LSB** | The 24/7 workhorse band—great day and night |
| **20m** | 14.000 – 14.350 MHz | **USB** | Worldwide daytime DX & digital modes (`aegis-hf`, FT8) |
| **17m** | 18.068 – 18.168 MHz | **USB** | Quiet, contest-free international contacts |
| **15m** | 21.000 – 21.450 MHz | **USB** | Fast daytime DX when solar activity is up |
| **12m** | 24.890 – 24.990 MHz | **USB** | High-band daytime surprises & long-haul hops |

---

## How the Radio Works: Five Modular Kits (A–E)

Everything mounts on a **single unified KiCad motherboard** perched on 10 mm standoffs inside a `6.0" × 4.0" × 2.5"` (`150 × 100 × 65 mm`) extruded aluminum enclosure. Commercial breakout modules (`ESP32-S3-DevKitC-1-N8R2` and `Si5351A`) plug cleanly into soldered female socket headers—**no loose Dupont jumper wires**!

- **Kit A — The Brain, Screen & Voice:** `ESP32-S3-DevKitC-1-N8R2`, Hoysond 4.0" `320×480` `ST7796S` SPI LCD (`40 MHz` SPI, `TFT_MISO -1`), `Si5351A` clock synth, Bourns rotary encoder, 6 tactile buttons, `A10K` audio-taper volume pot, `LM386N-1` audio amp, **built-in 50 mm 8 Ω 1 W speaker**, `GX16-4` mic jack, and 4-pin hand mic.
- **Kit B — The Safety Gauge (SWR & Power Bridge):** `FT37-43` (`623-5943000211`) directional coupler with `1N4148` diodes, `51 Ω` 1 W resistors, `10 nF` bypass caps, and `10 kΩ` calibration trimpots wired to `GPIO 34` (Forward) and `GPIO 35` (Reflected).
- **Kit C — The Traffic Cop (6-Band Filter Bank):** 6-band Chebyshev LPF + 2-pole BPF switched by 6 `Omron G5V-2-DC5` relays + `PN2222A` drivers. Hand-wound with 26 AWG enameled wire and 100 V C0G/NP0 caps on Kits-and-Parts toroids (`3× T50-2`, `7× T37-2`, `20× T37-6`).
- **Kit D — Magic Ears & 10 W Muscle:** `CD74AC74E` quadrature splitter (4× LO ÷ 4), `FST3253` Tayloe mixer, `10 nF` polypropylene sampling caps, `LM358AP` 40 dB pre-amp (1.65 V virtual ground), and **0.1 W – 10 W Class-E PA** (`CD74ACT08E` gate driver, `IRF510` MOSFET + mica insulator + heatsink, `330 pF` 100 V C0G shunt cap, `FT37-43` 1:4 bifilar drain transformer).
- **Kit E — Armored Box & Left/Right Wall Isolation:**
  - **Left Wall (Power Only):** `12V Operate` barrel jack, `12.6V Charge Only` barrel jack wired directly to an internal **3S 11.1 V 3200 mAh Li-ion flat pack with built-in BMS**, and front-left **DPDT Center-Off toggle switch** (`BATT / OFF / EXT`).
  - **Right Wall (RF & Audio Only):** `BNC` antenna jack, `3.5 mm TRS Keyer` jack (`Tip = GPIO 8`, `Ring = GPIO 9`, auto-detects mono TS Straight Key vs. stereo TRS Iambic Paddles at boot), and `3.5 mm TRS Switched Headphone` jack (cuts internal 8 Ω speaker when headphones are plugged in).

![4.0 inch ST7796S Display UI Layout](./assets/display_ui_layout.svg)

---

## Repository Map

| File | Description |
| :--- | :--- |
| [index.html](./index.html) | GitHub Pages root landing page embedding all 5 SVG diagrams |
| [assets/BUILD_MANUAL.md](./assets/BUILD_MANUAL.md) | Kid-friendly step-by-step build, toroid winding, USB-CAT & bring-up guide |
| [assets/BOM.md](./assets/BOM.md) | Complete sourced Bill of Materials with exact Mouser & Kits-and-Parts links |
| [assets/architecture.svg](./assets/architecture.svg) | System RX / TX / DSP / USB-CAT signal-flow diagram |
| [assets/chassis_layout.svg](./assets/chassis_layout.svg) | Front panel, Left Power Wall, Right RF/Audio Wall & 3D stacking guide |
| [assets/display_ui_layout.svg](./assets/display_ui_layout.svg) | 4.0" ST7796S screen map (500 Hz CW decoder strip, VFO, S/SWR meter, badges) |
| [assets/filter_winding_guide.svg](./assets/filter_winding_guide.svg) | Visual beginner guide for counting turns, 270° wire spacing & enamel stripping |
| [assets/usb_cat_aegis_wiring.svg](./assets/usb_cat_aegis_wiring.svg) | Zero-cost single-cable USB-C CAT/PTT/audio hookup for `aegis-hf` & digital modes |
| [firmware/novis_hexa_sdr.ino](./firmware/novis_hexa_sdr.ino) | Complete ESP32-S3 v2.1 firmware (500 Hz Goertzel CW + USB-C CAT + 6-band SDR) |
| [firmware/User_Setup.h](./firmware/User_Setup.h) | Pre-configured `TFT_eSPI` header for the 4.0" ST7796S SPI LCD (40 MHz, `TFT_MISO -1`) |
| [scripts/setup_env.sh](./scripts/setup_env.sh) | One-command setup for `arduino-cli`, ESP32-S3 core, libraries, and `doxygen` |
| [Doxyfile](./Doxyfile) | Doxygen config (`EXTENSION_MAPPING = ino=C++ sh=Python`) |
| [MASTER_PROMPT.md](./MASTER_PROMPT.md) | Locked v2.1 engineering specification and repository baseline |

---

## Quick Start (Install, Compile & Flash)

```bash
# 1. Set up Arduino CLI, ESP32-S3 core, libraries, TFT User_Setup.h, and Doxygen
chmod +x scripts/setup_env.sh
./scripts/setup_env.sh

# 2. Compile and upload to your ESP32-S3-DevKitC-1-N8R2
arduino-cli compile --fqbn esp32:esp32:esp32s3:FlashSize=8M,PSRAM=qspi,CDCOnBoot=cdc firmware/novis_hexa_sdr.ino
arduino-cli upload  --fqbn esp32:esp32:esp32s3:FlashSize=8M,PSRAM=qspi,CDCOnBoot=cdc -p /dev/cu.usbmodem* firmware/novis_hexa_sdr.ino

# 3. Generate searchable HTML API documentation (optional)
doxygen Doxyfile
```

> **Note on `CDCOnBoot=cdc`:** Enabling USB-CDC on boot turns the ESP32-S3's native USB-C port into a zero-cost `115200 baud` CAT + hardware `RTS`/`DTR` PTT/Keyer interface for `aegis-hf`, WSJT-X, JS8Call, KiloCW, and FLRIG!

---

*73 de John Durham, KD8UFZ*
