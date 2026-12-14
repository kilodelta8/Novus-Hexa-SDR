# NOVIS HEXA-SDR (v2.0) — ENGINEERING BASELINE & MASTER SPECIFICATION

**Author / Callsign:** John Steven Durham (`KD8UFZ`)  
**Hardware Revision:** `v2.0` (Unified Motherboard, 6-Band 80m–12m)  
**Target Audience:** Middle-school students, STEM clubs, beginner builders, and amateur radio homebrewers.

---

## 1. Repository File Inventory

Every file in this repository is maintained as a complete, self-contained, production-ready asset:

- `README.md` — Kid-friendly project overview, band chart, kit breakdown, and quick-start guide.
- `Doxyfile` — Doxygen configuration (`EXTENSION_MAPPING = ino=C++ sh=Python`) for generating HTML documentation across firmware, scripts, and manuals.
- `MASTER_PROMPT.md` — This engineering baseline and specification document.
- `docs/index.html` — GitHub Pages ready visual showcase embedding `assets/architecture.svg` and `assets/chassis_layout.svg`.
- `docs/BUILD_MANUAL.md` — Step-by-step educational build guide covering Kits A–E, toroid winding tables, enclosure drilling, and first power-on smoke test.
- `docs/BOM.md` — Complete sourced Bill of Materials with exact Mouser part numbers, Kits-and-Parts toroid links, and direct vendor URLs.
- `docs/assets/architecture.svg` — System architecture block diagram showing signal flow, power rails, and Kit A–E boundaries.
- `docs/assets/chassis_layout.svg` — Mechanical panel and internal motherboard layout for the `150 × 100 × 65 mm` enclosure.
- `firmware/User_Setup.h` — `TFT_eSPI` configuration for the Hoysond 4.0" `320×480` `ST7796S` SPI LCD (40 MHz SPI, `TFT_MISO -1`).
- `firmware/novis_hexa_sdr.ino` — Complete ESP32-S3 transceiver firmware with 6-band control, CW auto-detect keyer, SWR/Power telemetry, Class-E PA control, and waterfall UI.
- `scripts/setup_env.sh` — Executable macOS/Linux environment setup script using `arduino-cli`, Espressif ESP32-S3 GCC/Xtensa toolchain, and `doxygen`.

---

## 2. Locked Hardware & Engineering Specifications

### 2.1 RF Bands, Modes, and Power
- **6 HF Bands:**
  1. **80m:** `3.500 – 4.000 MHz` (Default: `3.573 MHz` / `3.850 MHz`, **LSB**)
  2. **40m:** `7.000 – 7.300 MHz` (Default: `7.074 MHz` / `7.200 MHz`, **LSB**)
  3. **20m:** `14.000 – 14.350 MHz` (Default: `14.074 MHz` / `14.250 MHz`, **USB**)
  4. **17m:** `18.068 – 18.168 MHz` (Default: `18.100 MHz` / `18.130 MHz`, **USB**)
  5. **15m:** `21.000 – 21.450 MHz` (Default: `21.074 MHz` / `21.300 MHz`, **USB**)
  6. **12m:** `24.890 – 24.990 MHz` (Default: `24.915 MHz` / `24.950 MHz`, **USB**)
  - *Design Note:* 10m was removed in v2.0 to accommodate 80m without increasing the 6-relay filter count.
- **Operating Modes:** **CW** (Continuous Wave Morse Code with break-in & sidetone) and **SSB** (**LSB** on 80m/40m, **USB** on 20m–12m).
- **Transmit Output Power:** **0.1 W to 10 W** adjustable via Class-E PA (`IRF510` MOSFET, `CD74ACT08E` gate driver, `330 pF` 100 V C0G shunt capacitor, `FT37-43` 1:4 bifilar drain transformer).

### 2.2 Unified Main PCB & Enclosure Architecture
- **Motherboard:** Single unified KiCad PCB mounted on **10 mm brass/nylon standoffs**.
- **Breakout Integration:** Commercial breakouts (`ESP32-S3-DevKitC-1-N8R2` and `Si5351A`) plug directly into soldered female pin-socket headers—**no loose Dupont jumper wires**.
- **Enclosure:** Extruded aluminum chassis, `6.0" × 4.0" × 2.5"` (`150 × 100 × 65 mm`).

### 2.3 Modular Kit Breakdown (Kits A–E)
- **Kit A (Control, Display & Audio):**
  - `ESP32-S3-DevKitC-1-N8R2` microcontroller module
  - Hoysond 4.0" `320×480` `ST7796S` SPI LCD (40 MHz SPI, `TFT_MISO -1`)
  - `Si5351A` 3-output programmable clock synthesizer
  - Bourns rotary encoder with push-switch
  - 6 tactile pushbuttons (`BAND+`, `BAND-`, `MODE`, `STEP`, `PWR`, `RIT/MENU`)
  - `A10K` audio-taper volume potentiometer
  - `LM386N-1` audio power amplifier + **built-in 50 mm 8 Ω 1 W speaker**
  - `GX16-4` 4-pin aviation microphone jack + 4-pin hand microphone
- **Kit B (SWR & RF Power Bridge):**
  - `FT37-43` (`623-5943000211`) directional coupler
  - `1N4148` detector diodes, `51 Ω` 1 W termination resistors, `10 nF` RF bypass caps, `10 kΩ` calibration trimpots
  - Analog outputs wired to `GPIO 34` (Forward) and `GPIO 35` (Reflected)
- **Kit C (6-Band Filter Bank):**
  - 6-band Chebyshev Low-Pass Filter (LPF) + 2-pole Band-Pass Filter (BPF)
  - Switched by 6 `Omron G5V-2-DC5` DPDT 5 V relays driven by `PN2222A` NPN transistors with flyback diodes
  - Kits-and-Parts toroids wound with **26 AWG enameled magnet wire** and **100 V C0G/NP0 capacitors**:
    - `3× T50-2` — 80m LPF (`26T`)
    - `7× T37-2` — 80m BPF (`32T`, 2 cores) + 40m LPF (`18T`, 3 cores) + 40m BPF (`23T`, 2 cores)
    - `20× T37-6` — 20m, 17m, 15m, and 12m LPFs (3 cores each = 12) + BPFs (2 cores each = 8)
- **Kit D (Quadrature SDR Front-End & Class-E PA):**
  - `CD74AC74E` dual D-type flip-flop quadrature clock splitter (4× LO ÷ 4)
  - `FST3253` dual 4:1 multiplexer Tayloe quadrature sampling detector
  - `10 nF` polypropylene sampling capacitors
  - `LM358AP` dual op-amp 40 dB I/Q pre-amplifier biased at a `1.65 V` virtual ground
  - 10 W `IRF510` Class-E Power Amplifier (`CD74ACT08E` driver, `330 pF` 100 V C0G shunt cap, `FT37-43` 1:4 bifilar drain transformer)
- **Kit E (Enclosure & Left/Right Wall Isolation):**
  - **Left Wall (Power Isolation):**
    - `12V Operate` DC barrel jack
    - `12.6V Charge Only` DC barrel jack wired directly to an internal **3S 11.1 V 3200 mAh Li-ion flat pack with built-in BMS**
    - Front-left **DPDT Center-Off toggle switch** (`BATT / OFF / EXT 12V`)
  - **Right Wall (RF & Audio Isolation):**
    - `BNC` 50 Ω antenna bulkhead jack
    - `3.5 mm TRS Keyer` jack (`Tip = GPIO 8`, `Ring = GPIO 9`) with boot-time auto-detection of mono TS Straight Key vs. stereo TRS Iambic Paddles
    - `3.5 mm TRS Switched Headphone` jack that mechanically disconnects the internal 50 mm 8 Ω speaker when headphones are inserted

---

## 3. Code & Documentation Standards

1. **Kid-Friendly Explanations:** All prose documentation (`README.md`, `docs/index.html`, `docs/BUILD_MANUAL.md`) explains *why* every stage exists using plain-English analogies.
2. **Humanized Code & Full Doxygen Coverage:** Every firmware, header, shell, and config file uses `====` section headers, plain-English comments, and complete Doxygen docblocks (`@file`, `@brief`, `@details`, `@param`, `@return`).
3. **Toolchain Purity:** Uses standard Espressif ESP32-S3 Arduino CLI / GCC toolchain and Doxygen only.
4. **GitHub Pages Ready:** `docs/index.html` uses clean relative asset paths (`assets/architecture.svg`, `assets/chassis_layout.svg`) so enabling GitHub Pages on `/docs` works immediately.
