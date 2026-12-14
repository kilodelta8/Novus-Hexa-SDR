# Novis Hexa-SDR (v2.0)

> **A Kid-Friendly, 6-Band, 10-Watt HF Software-Defined Radio Transceiver**  
> **Designed by:** John Durham (**KD8UFZ**)  
> **Bands:** 80m · 40m · 20m · 17m · 15m · 12m | **Modes:** CW & SSB (LSB / USB) | **Power:** 0.1 W – 10 W Adjustable

![Novis Hexa-SDR System Architecture](docs/assets/architecture.svg)

---

## What Is the Novis Hexa-SDR?

Imagine being able to talk to amateur radio operators across the country—or all the way across the ocean—using a compact metal box you built and programmed yourself, powered by a rechargeable battery pack!

The **Novis Hexa-SDR (v2.0)** is an open-source, 6-band High Frequency (HF) **Software-Defined Radio (SDR)** transceiver. Unlike old-school radios that require dozens of fragile, hard-to-tune analog filter stages, an SDR turns radio waves into numbers as early as possible and lets a tiny, fast computer—the **ESP32-S3**—do the heavy lifting of tuning, decoding, waterfall display, and Morse code keying.

We designed v2.0 from the ground up so that **middle-school students, STEM clubs, and first-time homebrewers** can understand *every single circuit block* and build it safely in five bite-sized kits (**Kit A through Kit E**) on a single unified motherboard.

---

## Why 6 Bands (80m to 12m)?

In version 2.0, we swapped out the 10-meter band so we could include the famous **80-meter band (3.5 MHz)** without needing extra relays or a bigger box. That gives you round-the-clock radio coverage:

| Band | Frequency | Default Sideband | What It's Great For |
| :--- | :---: | :---: | :--- |
| **80m** | 3.5 – 4.0 MHz | **LSB** | Nighttime regional chats and local emergency nets |
| **40m** | 7.0 – 7.3 MHz | **LSB** | The "workhorse" band — reliable day and night! |
| **20m** | 14.0 – 14.35 MHz | **USB** | Worldwide DX (long-distance) contacts during the day |
| **17m** | 18.068 – 18.168 MHz | **USB** | Quiet, relaxed worldwide contacts (no contests!) |
| **15m** | 21.0 – 21.45 MHz | **USB** | Exciting daytime DX when the Sun is active |
| **12m** | 24.89 – 24.99 MHz | **USB** | High-band daytime surprises and long-range propagation |

---

## How Does It Work? (The 5 Modular Kits)

Everything sits on a **single unified KiCad motherboard** mounted on 10 mm standoffs inside a rugged `6.0" × 4.0" × 2.5"` (`150 × 100 × 65 mm`) extruded aluminum enclosure. Commercial breakout boards (`ESP32-S3-DevKitC-1-N8R2` and `Si5351A`) plug cleanly into soldered female socket headers—**zero loose Dupont jumper wires** to rattle loose in your backpack!

1. **Kit A — The Brain, Screen & Voice (Control & Audio)**
   - **ESP32-S3-DevKitC-1-N8R2** dual-core microcontroller runs the live spectrum/waterfall display, tuning math, and CW keyer.
   - **Hoysond 4.0" `320×480` ST7796S SPI LCD** running at 40 MHz SPI (`TFT_MISO = -1`) for buttery-smooth graphics.
   - **Si5351A** programmable clock chip generates ultra-accurate local oscillator frequencies.
   - **Bourns Rotary Encoder**, **6 tactile pushbuttons**, **A10K audio-taper volume knob**, **LM386N-1** audio amplifier, **built-in 50 mm 8 Ω 1 W speaker**, and a rugged **GX16-4** aviation jack for the 4-pin hand microphone.
2. **Kit B — The Safety Gauge (SWR & Power Bridge)**
   - A tiny **FT37-43** ferrite binocular/toroid directional coupler (`623-5943000211`) with `1N4148` detector diodes, `51 Ω` 1 W load resistors, `10 nF` filter caps, and `10 kΩ` calibration trimpots feeding **GPIO 34 (Forward)** and **GPIO 35 (Reflected)**.
   - Tells you immediately if your antenna is tuned properly so you never overheat the transmitter!
3. **Kit C — The Traffic Cop (6-Band Filter Bank)**
   - Six **Omron G5V-2-DC5** relays driven by **PN2222A** transistors switch between six custom-wound **Chebyshev Low-Pass Filters (LPF)** and **2-pole Band-Pass Filters (BPF)**.
   - Hand-wound on color-coded powdered-iron toroids from Kits and Parts (`3× T50-2`, `7× T37-2`, `20× T37-6`) with 26 AWG enameled magnet wire and 100 V C0G/NP0 capacitors.
4. **Kit D — The Magic Ears & Muscle (Tayloe SDR + 10 W Class-E PA)**
   - **Receive:** A **CD74AC74E** flip-flop divides the 4× clock by 4 into four 90°-shifted phases, driving an **FST3253** Tayloe quadrature sampling mixer with `10 nF` polypropylene caps and an **LM358AP** 40 dB pre-amp biased at a 1.65 V virtual ground.
   - **Transmit:** A high-efficiency **0.1 W – 10 W Class-E Power Amplifier** built around a **CD74ACT08E** gate driver, an **IRF510** MOSFET, a `330 pF` 100 V C0G shunt capacitor, and an **FT37-43** 1:4 bifilar drain transformer.
5. **Kit E — The Armored Box & Smart Wiring (Left/Right Wall Isolation)**
   - **Left Wall (Power Only):** `12V Operate` barrel jack, `12.6V Charge Only` barrel jack wired directly to an internal **3S 11.1 V 3200 mAh Li-ion flat pack with built-in BMS**, and a front-left **DPDT Center-Off** power source switch (`BATT / OFF / EXT 12V`).
   - **Right Wall (RF & Audio Only):** `BNC` antenna connector, `3.5 mm TRS Keyer` jack (`Tip = GPIO 8`, `Ring = GPIO 9`) that **automatically detects a mono TS Straight Key vs. stereo TRS Iambic Paddles at boot**, and a `3.5 mm TRS Switched Headphone` jack that automatically mutes the internal 8 Ω speaker when headphones are plugged in.

![Novis Hexa-SDR Chassis Layout](docs/assets/chassis_layout.svg)

---

## Repository Map

| File / Folder | Purpose |
| :--- | :--- |
| [docs/index.html](docs/index.html) | Interactive GitHub Pages showcase & visual project portal |
| [docs/BUILD_MANUAL.md](docs/BUILD_MANUAL.md) | Step-by-step kid-friendly assembly, toroid winding, and bring-up manual |
| [docs/BOM.md](docs/BOM.md) | Complete sourced Bill of Materials with exact Mouser & Kits-and-Parts links |
| [docs/assets/architecture.svg](docs/assets/architecture.svg) | Color-coded block diagram of Kits A–E and signal/power flow |
| [docs/assets/chassis_layout.svg](docs/assets/chassis_layout.svg) | Mechanical layout of the `150×100×65 mm` enclosure (Front, Left, Right, Internal) |
| [firmware/novis_hexa_sdr.ino](firmware/novis_hexa_sdr.ino) | Complete ESP32-S3 transceiver firmware with Doxygen comments |
| [firmware/User_Setup.h](firmware/User_Setup.h) | Pre-configured `TFT_eSPI` driver setup for the 4.0" ST7796S SPI display |
| [scripts/setup_env.sh](scripts/setup_env.sh) | One-command environment setup for Arduino CLI, ESP32-S3 core, and Doxygen |
| [Doxyfile](Doxyfile) | Doxygen documentation generator config (includes `.ino` and `.sh` parsing) |
| [MASTER_PROMPT.md](MASTER_PROMPT.md) | Locked v2.0 architecture specification and engineering baseline |

---

## Quick Start (Build & Flash the Firmware)

### 1. Set Up Your Computer
Run our automated setup script (macOS / Linux) to install `arduino-cli`, the Espressif ESP32-S3 board core, required Arduino libraries (`TFT_eSPI`, `Etherkit Si5351`, `ESP32Encoder`), and `doxygen`:

```bash
chmod +x scripts/setup_env.sh
./scripts/setup_env.sh
```

### 2. Copy the Display Configuration
`scripts/setup_env.sh` automatically copies `firmware/User_Setup.h` into your `TFT_eSPI` library folder so the 4.0" `320×480` ST7796S display works at 40 MHz SPI right out of the box.

### 3. Compile & Upload to the ESP32-S3
Plug your **ESP32-S3-DevKitC-1-N8R2** into USB and run:

```bash
arduino-cli compile --fqbn esp32:esp32:esp32s3:FlashSize=8M,PSRAM=qspi firmware/novis_hexa_sdr.ino
arduino-cli upload  --fqbn esp32:esp32:esp32s3:FlashSize=8M,PSRAM=qspi -p /dev/cu.usbmodem* firmware/novis_hexa_sdr.ino
```

### 4. Generate API Documentation (Optional)
```bash
doxygen Doxyfile
```
Open `docs/api/html/index.html` in your browser to explore the complete auto-generated firmware and script documentation.

---

## Safety First!
- **Never transmit without an antenna or a 50 Ω dummy load** connected to the BNC jack—10 watts of RF energy with nowhere to go can damage the `IRF510` MOSFET!
- **Respect the Li-ion battery:** Only plug a proper **12.6 V 3S Li-ion charger** into the `12.6V Charge Only` jack. Never short-circuit the battery leads.
- **License required to transmit:** Anyone in the world can build and *listen* on the Novis Hexa-SDR without a license! To press the PTT or Morse key and transmit on the air, you need an Amateur Radio license (such as a US Technician/General/Extra class license).

---

*73 de John Steven Durham, KD8UFZ*
