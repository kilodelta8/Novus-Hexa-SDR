# NOVIS HEXA-SDR (v0.2.1-alpha) — ENGINEERING BASELINE & MASTER SPECIFICATION

> **⚠️ UNDER DEVELOPMENT — USE / INSTALL AT YOUR OWN RISK**
> This software is actively under development. Features may be incomplete, unstable, or subject to breaking changes. Use, build, or install at your own risk.

> **🔄 CHECK BACK SOON AND OFTEN**
> Updates, fixes, and new features are regularly being pushed to new versions and Git release tags. Check back frequently for the latest releases.

> **🧪 LOOKING FOR TESTERS**
> We are actively looking for community testers to help break, verify, and improve the Ordnance Ecosystem. If you'd like to contribute test reports, explore the projects here:
> - **OrdnanceOS:** [https://kilodelta8.github.io/OrdnanceOS/](https://kilodelta8.github.io/OrdnanceOS/) (Source: [github.com/kilodelta8/OrdnanceOS](https://github.com/kilodelta8/OrdnanceOS))
> - **KiloCW:** [https://kilodelta8.github.io/KiloCW/](https://kilodelta8.github.io/KiloCW/) (Source: [github.com/kilodelta8/KiloCW](https://github.com/kilodelta8/KiloCW))

**Author / Callsign:** John Durham (`KD8UFZ`)  
**Release Version:** `v0.2.1-alpha` (Dual-Core ESP32-S3 Firmware, 6-Band 80m–12m, Top-Banner 500 Hz Goertzel CW Decoder, Zero-Cost USB-C CAT & `aegis-hf` Support)  
**Target Audience:** Middle-school students, STEM clubs, and beginner amateur radio operators.

---

## 1. Repository File Inventory

All 7 SVG technical graphics live in `./assets/` (`architecture.svg`, `chassis_layout.svg`, `display_ui_layout.svg`, `filter_winding_guide.svg`, `usb_cat_aegis_wiring.svg`, `firmware_v021_flow.svg`, `cat_aegis_screen_mockup.svg`), linked via clean relative paths:

- `index.html` — Responsive GitHub Pages root landing page embedding all 7 SVGs from `./assets/`, linking to `./assets/BUILD_MANUAL.md`, `./assets/BOM.md`, and `./doxygen/index.html`, with an interactive 6-band filter lookup table and beginner quick-start steps.
- `README.md` — Kid-friendly project overview, installation steps, zero-cost USB-C CAT / `aegis-hf` guide, and build roadmap linking to `./assets/BUILD_MANUAL.md` and `./assets/BOM.md`.
- `assets/BUILD_MANUAL.md` — Step-by-step modular Kit A–E assembly guide embedding `./assets/*.svg`.
- `assets/BOM.md` — Complete sourced Bill of Materials with exact Mouser and Kits-and-Parts part numbers and direct URLs.
- `firmware/User_Setup.h` — `TFT_eSPI` configuration for Hoysond 4.0" `320×480` `ST7796S` SPI LCD at `40 MHz` SPI (`TFT_MISO -1`).
- `firmware/novis_hexa_sdr.ino` — Complete `v0.2.1-alpha` dual-core FreeRTOS ESP32-S3 firmware with top-banner 500 Hz CW decoder (`Y = 26..54`), USB-C CAT/PTT/`aegis-hf` engine (`ID020;`), boot-time TS/TRS keyer auto-detect, and 6-band relay switching.
- `scripts/setup_env.sh` — Executable (`chmod +x`) environment installer for `arduino-cli`, Espressif ESP32-S3 core, required libraries, `User_Setup.h` sync, and `doxygen` ONLY.
- `Doxyfile` — Doxygen configuration (`OUTPUT_DIRECTORY = assets/doxygen`, `EXTENSION_MAPPING = ino=C++ sh=Python yml=Python`, `PYTHON_DOCSTRING = NO`).
- `.github/workflows/pages-and-doxygen.yml` — GitHub Actions workflow building Doxygen HTML docs and deploying `index.html`, `./assets/`, and `./doxygen/` to GitHub Pages.
- `MASTER_PROMPT.md` — This locked `v0.2.1-alpha` engineering specification.

---

## 2. Locked Hardware, RF & Zero-Cost Expansion Specifications

### 2.1 Bands, Modes & 10-Watt Class-E PA
- **6 HF Bands:** 80m (`3.5 MHz`, LSB), 40m (`7.0 MHz`, LSB), 20m (`14.0 MHz`, USB), 17m (`18.1 MHz`, USB), 15m (`21.0 MHz`, USB), 12m (`24.9 MHz`, USB). *(10m removed to accommodate 80m without adding relays.)*
- **Modes & Power:** **CW** and **SSB** (LSB on 80m/40m, USB on 20m–12m), plus `EXT-DATA` digital pass-through. Selectable **0.1 W to 10 W** Class-E PA (`IRF510` MOSFET + mica insulator + heatsink, `CD74ACT08E` gate driver, `330 pF` 100 V C0G shunt cap, `FT37-43` 1:4 bifilar drain transformer).

### 2.2 Zero-Cost USB-C CAT, PTT & `aegis-hf` Control (\$0.00 Added Hardware)
- Native ESP32-S3 **USB-CDC Serial** at `115200 baud` (`CDCOnBoot=cdc`).
- **Kenwood/Elecraft ASCII CAT Commands:**
  - `FA;` / `FAxxxxxxxxxxx;` — Get / Set VFO frequency in 11-digit Hz (auto-switches band relay).
  - `MD;` / `MD1;` (`LSB`) / `MD2;` (`USB`) / `MD3;` (`CW`) — Get / Set operating mode.
  - `TX;` / `RX;` — Key / Unkey transmitter safely.
  - `IF;` — Standard 38-character transceiver status dump.
  - `ID;` — Radio identifier returning `ID020;`.
- **Hardware Line Polling:** Polls `Serial.rts()` (instant hardware PTT) and `Serial.dtr()` (instant hardware CW keying) for **`aegis-hf`**, **KiloCW**, **WSJT-X**, **JS8Call**, and **FLRIG**.
- **LCD Status Badge:** Displays live **`[CAT: AEGIS-HF]`** whenever external CAT or `RTS`/`DTR` traffic is active.

### 2.3 Top-of-Screen 500 Hz Goertzel CW Decoder Strip
- **Locked DSP Parameters:** `TARGET_FREQUENCY = 500.0f`, `SAMPLING_FREQUENCY = 10000.0f`, `N = 100` (exact integer bin `k = 5`, pinned to Core 0).
- **Display Geometry:** Full 480 px wide scrolling banner across the TOP of the 4.0" screen (`Y = 26` to `Y = 54`), right above the VFO dial, scrolling decoded Morse characters right-to-left.

### 2.4 Modular Kits (Kits A–E) on Unified KiCad Motherboard
- **Enclosure & PCB:** Unified KiCad motherboard on 10 mm standoffs inside a `6.0" × 4.0" × 2.5"` (`150 × 100 × 65 mm`) extruded aluminum box; `ESP32-S3-DevKitC-1-N8R2` and `Si5351A` plug into soldered female socket headers (zero loose Dupont jumpers).
- **Kit A:** ESP32-S3, Hoysond 4.0" `320×480` `ST7796S` SPI LCD (40 MHz SPI, `TFT_MISO -1`), Si5351A, Bourns rotary encoder, 6 tactile buttons, `A10K` audio taper volume pot, `LM386N-1` audio amp, **built-in 50 mm 8 Ω 1 W speaker**, `GX16-4` mic jack, and 4-pin hand mic.
- **Kit B:** `FT37-43` (`623-5943000211`) directional coupler SWR/Power bridge (`1N4148` diodes, `51 Ω` 1 W resistors, `10 nF` caps, `10 kΩ` trimpots → `GPIO 34/35`).
- **Kit C:** 6-band Chebyshev LPF + 2-pole BPF switched by 6 `Omron G5V-2-DC5` relays + `PN2222A` drivers. Kits-and-Parts toroids: `3× T50-2` (80m LPF, 26T), `7× T37-2` (80m BPF 32T + 40m LPF 18T / BPF 23T), `20× T37-6` (20m–12m), wound with 26 AWG enameled wire and 100 V C0G/NP0 capacitors.
- **Kit D:** `CD74AC74E` quadrature splitter (4× LO ÷ 4), `FST3253` Tayloe mixer, `10 nF` polypropylene sampling caps, `LM358AP` 40 dB pre-amp (1.65 V virtual ground), and 10 W `IRF510` Class-E PA.
- **Kit E (Left/Right Wall Isolation):**
  - **Left Wall (Power):** `12V Operate` barrel jack, `12.6V Charge Only` barrel jack wired directly to an internal **3S 11.1 V 3200 mAh Li-ion flat pack with built-in BMS**, and front-left **DPDT Center-Off toggle switch**.
  - **Right Wall (RF & Audio):** `BNC` antenna jack, `3.5 mm TRS Keyer` jack (`Tip = GPIO 8`, `Ring = GPIO 9`, boot auto-detect TS Straight Key vs. TRS Iambic Paddles), and `3.5 mm TRS Switched Headphone` jack (cuts internal 8 Ω speaker on plug-in).
