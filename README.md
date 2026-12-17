# Novis Hexa-SDR (v0.2.1-alpha)

> **⚠️ UNDER DEVELOPMENT — USE / INSTALL AT YOUR OWN RISK**
> This software is actively under development. Features may be incomplete, unstable, or subject to breaking changes. Use, build, or install at your own risk.

> **🔄 CHECK BACK SOON AND OFTEN**
> Updates, fixes, and new features are regularly being pushed to new versions and Git release tags. Check back frequently for the latest releases.

> **🧪 LOOKING FOR TESTERS**
> We are actively looking for community testers to help break, verify, and improve the Ordnance Ecosystem. If you'd like to contribute test reports, explore the projects here:
> - **OrdnanceOS:** [https://kilodelta8.github.io/OrdnanceOS/](https://kilodelta8.github.io/OrdnanceOS/) (Source: [github.com/kilodelta8/OrdnanceOS](https://github.com/kilodelta8/OrdnanceOS))
> - **KiloCW:** [https://kilodelta8.github.io/KiloCW/](https://kilodelta8.github.io/KiloCW/) (Source: [github.com/kilodelta8/KiloCW](https://github.com/kilodelta8/KiloCW))

> **A Kid-Friendly, 6-Band, 10-Watt HF Software-Defined Radio Transceiver with Dual-Core 500 Hz CW Decoder & Zero-Cost USB-C CAT (`aegis-hf` Ready)**  
> **Designed by:** John Durham (**KD8UFZ**)  
> **Bands:** 80m · 40m · 20m · 17m · 15m · 12m | **Modes:** CW & SSB (LSB / USB) | **Power:** 0.1 W – 10 W Adjustable

![Novis Hexa-SDR System Architecture](./assets/architecture.svg)

---

## What Is the Novis Hexa-SDR (v0.2.1-alpha)?

The **Novis Hexa-SDR (v0.2.1-alpha)** is an open-source, 6-band High Frequency (HF) **Software-Defined Radio (SDR)** transceiver designed by **John Durham (KD8UFZ)** so that **middle-school students, STEM clubs, and beginner ham radio operators** can understand *every single circuit block*, wind their own filter toroids, and build a real 10-watt worldwide radio on one unified motherboard.

### Highlights of `v0.2.1-alpha`
- **Dual-Core ESP32-S3 FreeRTOS Architecture:** Core 0 runs the real-time **500.0 Hz Goertzel CW Decoder** (`SAMPLING_FREQUENCY = 10000.0`, `N = 100`) and baseband spectrum sampler, while Core 1 drives the 40 MHz 4.0" display, USB-C CAT engine, rotary encoder, and CW keyer—keeping the UI silky-smooth with zero dropped Morse dots!
- **Top-of-Screen 500 Hz Live CW Decoder Strip:** Decoded Morse code scrolls right-to-left across the top banner (`Y = 26..54`, full 480 px width) right above the main VFO readout.
- **Zero-Cost USB-C CAT, PTT & `aegis-hf` Support (\$0.00 Added Hardware):** One standard USB-C cable into the ESP32-S3 provides `115200 baud` Kenwood/Elecraft-compatible ASCII CAT (`FA`, `MD`, `TX`, `RX`, `IF`, `ID020;`) plus hardware `RTS` (PTT) and `DTR` (CW) line polling for **`aegis-hf`**, **KiloCW**, **WSJT-X**, **JS8Call**, and **FLRIG**—with a live **`[CAT: AEGIS-HF]`** badge on the LCD!
- **Auto-Published GitHub Pages + Doxygen Portal:** Every push automatically builds searchable Doxygen API documentation and deploys [`index.html`](./index.html) and all 7 SVG diagrams in [`./assets/`](./assets/).

![Dual-Core Firmware Flow](./assets/firmware_v021_flow.svg)

---

## 6-Band Coverage (80m to 12m)

| Band | Frequency Range | Default Sideband | Filter Toroids (Kits and Parts) |
| :--- | :---: | :---: | :--- |
| **80m** | 3.500 – 4.000 MHz | **LSB** | LPF: `3× T50-2` (26T) · BPF: `2× T37-2` (32T) |
| **40m** | 7.000 – 7.300 MHz | **LSB** | LPF: `3× T37-2` (18T) · BPF: `2× T37-2` (23T) |
| **20m** | 14.000 – 14.350 MHz | **USB** | LPF: `3× T37-6` (15T) · BPF: `2× T37-6` (19T) |
| **17m** | 18.068 – 18.168 MHz | **USB** | LPF: `3× T37-6` (13T) · BPF: `2× T37-6` (16T) |
| **15m** | 21.000 – 21.450 MHz | **USB** | LPF: `3× T37-6` (12T) · BPF: `2× T37-6` (15T) |
| **12m** | 24.890 – 24.990 MHz | **USB** | LPF: `3× T37-6` (11T) · BPF: `2× T37-6` (13T) |

*(10m was removed so 80m fits cleanly onto our 6-relay matrix with zero extra relays.)*

---

## Modular Build Roadmap (Kits A–E)

Everything mounts on a **single unified KiCad motherboard** on 10 mm standoffs inside a `6.0" × 4.0" × 2.5"` (`150 × 100 × 65 mm`) extruded aluminum enclosure. Commercial breakouts (`ESP32-S3-DevKitC-1-N8R2` and `Si5351A`) plug into soldered female socket headers (**zero loose Dupont jumpers**):

1. **Kit A (Control, Display & Audio):** ESP32-S3, Hoysond 4.0" `320×480` `ST7796S` SPI LCD (40 MHz SPI, `TFT_MISO -1`), Si5351A, Bourns rotary encoder, 6 tactile buttons, `A10K` audio taper volume pot, `LM386N-1` amp, **built-in 50 mm 8 Ω 1 W speaker**, `GX16-4` mic jack, and 4-pin hand mic.
2. **Kit B (SWR & RF Power Bridge):** `FT37-43` (`623-5943000211`) directional coupler with `1N4148` diodes, `51 Ω` 1 W resistors, `10 nF` caps, and `10 kΩ` trimpots → `GPIO 34/35`.
3. **Kit C (6-Band Filter Bank):** 6-band Chebyshev LPF + 2-pole BPF switched by 6 `Omron G5V-2-DC5` relays + `PN2222A` drivers, wound with 26 AWG enameled wire and 100 V C0G/NP0 caps.
4. **Kit D (Tayloe SDR + 10 W Class-E PA):** `CD74AC74E` (4× LO ÷ 4), `FST3253` Tayloe mixer, `10 nF` polypropylene caps, `LM358AP` 40 dB pre-amp (1.65 V virtual ground), and 0.1 W–10 W `IRF510` Class-E PA (`CD74ACT08E` driver, `330 pF` 100 V C0G shunt cap, `FT37-43` 1:4 bifilar drain transformer).
5. **Kit E (Left/Right Wall Isolation):**
   - **Left Wall (Power):** `12V Operate` barrel jack, `12.6V Charge Only` barrel jack wired directly to an internal **3S 11.1 V 3200 mAh Li-ion flat pack with built-in BMS**, and front-left **DPDT Center-Off toggle switch**.
   - **Right Wall (RF & Audio):** `BNC` antenna jack, `3.5 mm TRS Keyer` jack (`Tip = GPIO 8`, `Ring = GPIO 9`, boot auto-detect TS Straight Key vs. TRS Iambic Paddles), and `3.5 mm TRS Switched Headphone` jack (mutes internal 8 Ω speaker when headphones are plugged in).

---

## Quick Start: Install, Compile & Run `aegis-hf`

```bash
# 1. Install arduino-cli, ESP32-S3 core, libraries, User_Setup.h, and doxygen
chmod +x scripts/setup_env.sh
./scripts/setup_env.sh

# 2. Compile & flash with native USB-CDC CAT enabled
arduino-cli compile --fqbn esp32:esp32:esp32s3:FlashSize=8M,PSRAM=qspi,CDCOnBoot=cdc firmware/novis_hexa_sdr.ino
arduino-cli upload  --fqbn esp32:esp32:esp32s3:FlashSize=8M,PSRAM=qspi,CDCOnBoot=cdc -p /dev/cu.usbmodem* firmware/novis_hexa_sdr.ino

# 3. Generate local Doxygen HTML documentation into assets/doxygen/html/
doxygen Doxyfile
```

### Zero-Cost USB-C CAT Settings (`aegis-hf`, WSJT-X, JS8Call, KiloCW, FLRIG)
- **Port:** Native ESP32-S3 USB-C port at **`115200 baud`**, `8-N-1`
- **Protocol:** Kenwood / Elecraft ASCII CAT (`FA`, `MD`, `TX`, `RX`, `IF`, `ID` → `ID020;`)
- **Hardware Lines:** `RTS` = instant PTT, `DTR` = instant CW keying
- **Live Feedback:** The `[CAT: AEGIS-HF]` badge lights up in the top bar whenever external software is controlling the rig!

![Live CAT and aegis-hf Screen Mockup](./assets/cat_aegis_screen_mockup.svg)

---

## Documentation Links
- **Project Website (GitHub Pages):** [`index.html`](./index.html)
- **Step-by-Step Build Manual:** [`assets/BUILD_MANUAL.md`](./assets/BUILD_MANUAL.md)
- **Sourced Bill of Materials:** [`assets/BOM.md`](./assets/BOM.md)
- **Complete Firmware Source:** [`firmware/novis_hexa_sdr.ino`](./firmware/novis_hexa_sdr.ino)

*73 de John Durham, KD8UFZ*
