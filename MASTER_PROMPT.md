# NOVIS HEXA-SDR (v2.1) — ENGINEERING BASELINE & MASTER SPECIFICATION

**Author / Callsign:** John Durham (`KD8UFZ`)  
**Hardware Revision:** `v2.1` (Unified Motherboard, 6-Band 80m–12m, 500 Hz Goertzel CW Decoder, Zero-Cost USB-C CAT & `aegis-hf` Support)  
**Target Audience:** Middle-school students, STEM clubs, and beginner amateur radio operators.

---

## 1. Repository File Inventory (14 Files)

- `README.md` — Kid-friendly project overview, 6-band chart, Kits A–E guide, and quick-start commands.
- `Doxyfile` — Doxygen configuration (`EXTENSION_MAPPING = ino=C++ sh=Python`) targeting firmware, scripts, and `./assets/` manuals.
- `MASTER_PROMPT.md` — This locked v2.1 engineering specification and baseline.
- `index.html` — GitHub Pages root portal linking to `./assets/BUILD_MANUAL.md`, `./assets/BOM.md`, and embedding all 5 SVG diagrams from `./assets/`.
- `assets/BUILD_MANUAL.md` — Step-by-step kid-friendly build, toroid winding, USB-C CAT (`aegis-hf`), and smoke-test manual.
- `assets/BOM.md` — Complete sourced Bill of Materials with exact Mouser part numbers, Kits-and-Parts toroid links, and direct vendor URLs.
- `assets/architecture.svg` — System RX / TX / DSP / USB-CAT signal-flow diagram.
- `assets/chassis_layout.svg` — Front Panel, Left Power Wall, Right RF/Audio Wall & 3D stacking guide for the `150 × 100 × 65 mm` enclosure.
- `assets/display_ui_layout.svg` — 4.0" `ST7796S` (`480×320` landscape) screen map showing the top `500 Hz` CW decoder strip (`Y = 26..52`), VFO, S/SWR meter, and `[CAT: AEGIS-HF]` status badges.
- `assets/filter_winding_guide.svg` — Beginner visual guide for counting toroid turns, 270° wire spacing, and enamel stripping.
- `assets/usb_cat_aegis_wiring.svg` — Zero-cost (\$0.00) single-cable USB-C CAT / `RTS` PTT / `DTR` CW / audio hookup diagram for `aegis-hf`, KiloCW, WSJT-X, JS8Call, and FLRIG.
- `firmware/User_Setup.h` — `TFT_eSPI` driver setup for the Hoysond 4.0" `320×480` `ST7796S` SPI LCD (`40 MHz` SPI, `TFT_MISO -1`).
- `firmware/novis_hexa_sdr.ino` — Complete ESP32-S3 v2.1 firmware with 6-band control, 500 Hz Goertzel CW decoder, USB-CDC CAT + `RTS`/`DTR` engine, `EXT-DATA` (`aegis-hf`) mode, boot-time keyer auto-detect, SWR/Power bridge, and Class-E PA control.
- `scripts/setup_env.sh` — Executable (`chmod +x`) macOS/Linux setup script for `arduino-cli`, Espressif ESP32-S3 core, libraries, `User_Setup.h` sync, and `doxygen`.

---

## 2. Locked v2.1 Hardware, RF & Zero-Cost Expansion Specifications

### 2.1 Bands, Modes & 10-Watt Class-E PA
- **6 HF Bands:** 80m (`3.5 MHz`, LSB), 40m (`7.0 MHz`, LSB), 20m (`14.0 MHz`, USB), 17m (`18.1 MHz`, USB), 15m (`21.0 MHz`, USB), 12m (`24.9 MHz`, USB). *(10m removed to accommodate 80m with the existing 6-relay matrix.)*
- **Modes:** `CW`, `LSB`, `USB`, plus **`EXT-DATA`** (Aegis-HF / external digital mode toggle that bypasses mic compression, flattens RX filtering, and shows `[CAT: AEGIS-HF]`).
- **Output Power:** Adjustable `0.1 W – 10.0 W` Class-E PA (`IRF510` MOSFET + mica insulator + heatsink, `CD74ACT08E` gate driver, `330 pF` 100 V C0G shunt capacitor, `FT37-43` 1:4 bifilar drain transformer).

### 2.2 Zero-Cost USB-C CAT, PTT & `aegis-hf` Control (\$0.00 Added Hardware)
- Native ESP32-S3 **USB-CDC Serial** at `115200 baud` (`CDCOnBoot=cdc`).
- **Kenwood/Elecraft-Compatible ASCII CAT Commands:**
  - `FA;` / `FA00007074000;` — Get / Set VFO frequency in Hz (auto-switches band relay when crossing bands).
  - `MD;` / `MD1;`..`MD6;` — Get / Set mode (`1=LSB`, `2=USB`, `3=CW`, `6=EXT-DATA`).
  - `TX;` / `RX;` — Key / Unkey transmitter safely.
  - `IF;` — Standard 38-character transceiver status frame.
  - `ID;` — Radio identifier response (`ID019;`).
  - `AE1;` / `AE0;` — Enable / Disable `EXT-DATA` (`aegis-hf`) mode directly.
- **Hardware Line Control (`RTS`/`DTR`):** Polls `Serial.rts()` (instant hardware PTT) and `Serial.dtr()` (instant hardware CW keying) for **`aegis-hf`**, **KiloCW**, **WSJT-X**, **JS8Call**, and **FLRIG**.

### 2.3 Top-of-Screen 500 Hz Goertzel CW Decoder Strip
- **Locked DSP Parameters:** Target tone `500.0 Hz`, `SAMPLING_FREQUENCY = 10000.0`, block size `N = 100` (`k = 5` exact bin, zero spectral leakage).
- **UI Placement:** Full 480 px wide scrolling banner across the TOP of the 4.0" display (`Y = 26` to `Y = 52`), directly above the VFO dial and S/SWR meter, scrolling decoded Morse characters smoothly right-to-left.

### 2.4 Modular Kits (Kits A–E) on Unified KiCad Motherboard
- **Enclosure & PCB:** Single unified KiCad motherboard on 10 mm standoffs inside a `6.0" × 4.0" × 2.5"` (`150 × 100 × 65 mm`) extruded aluminum enclosure. Commercial breakouts (`ESP32-S3-DevKitC-1-N8R2` and `Si5351A`) plug into soldered female socket headers (no loose Dupont jumpers).
- **Kit A:** ESP32-S3, Hoysond 4.0" `320×480` `ST7796S` SPI LCD (40 MHz SPI, `TFT_MISO -1`), Si5351A, Bourns rotary encoder, 6 tactile buttons, `A10K` audio taper volume pot, `LM386N-1` audio amp, **built-in 50 mm 8 Ω 1 W speaker**, `GX16-4` mic jack, and 4-pin hand mic.
- **Kit B:** `FT37-43` (`623-5943000211`) directional coupler SWR/Power bridge (`1N4148` diodes, `51 Ω` 1 W resistors, `10 nF` caps, `10 kΩ` trimpots → `GPIO 34/35`).
- **Kit C:** 6-band Chebyshev LPF + 2-pole BPF switched by 6 `Omron G5V-2-DC5` relays + `PN2222A` drivers. Kits-and-Parts toroids: `3× T50-2` (80m LPF, 26T), `7× T37-2` (80m BPF 32T + 40m LPF 18T / BPF 23T), `20× T37-6` (20m–12m), wound with 26 AWG enameled wire and 100 V C0G/NP0 capacitors.
- **Kit D:** `CD74AC74E` quadrature splitter (4× LO ÷ 4), `FST3253` Tayloe mixer, `10 nF` polypropylene sampling caps, `LM358AP` 40 dB pre-amp (1.65 V virtual ground), and 10 W `IRF510` Class-E PA.
- **Kit E (Left/Right Wall Isolation):**
  - **Left Wall (Power):** `12V Operate` barrel jack, `12.6V Charge Only` barrel jack wired directly to an internal **3S 11.1 V 3200 mAh Li-ion flat pack with built-in BMS**, and front-left **DPDT Center-Off toggle switch**.
  - **Right Wall (RF & Audio):** `BNC` antenna jack, `3.5 mm TRS Keyer` jack (`Tip = GPIO 8`, `Ring = GPIO 9`, boot auto-detect TS Straight Key vs. TRS Iambic Paddles), and `3.5 mm TRS Switched Headphone` jack (cuts internal 8 Ω speaker on plug-in).
