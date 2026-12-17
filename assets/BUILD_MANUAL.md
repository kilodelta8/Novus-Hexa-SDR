# Novis Hexa-SDR (v0.2.1-alpha) — Kid-Friendly Step-by-Step Build Manual

> **⚠️ UNDER DEVELOPMENT — USE / INSTALL AT YOUR OWN RISK**
> This software is actively under development. Features may be incomplete, unstable, or subject to breaking changes. Use, build, or install at your own risk.

> **🔄 CHECK BACK SOON AND OFTEN**
> Updates, fixes, and new features are regularly being pushed to new versions and Git release tags. Check back frequently for the latest releases.

> **🧪 LOOKING FOR TESTERS**
> We are actively looking for community testers to help break, verify, and improve the Ordnance Ecosystem. If you'd like to contribute test reports, explore the projects here:
> - **OrdnanceOS:** [https://kilodelta8.github.io/OrdnanceOS/](https://kilodelta8.github.io/OrdnanceOS/) (Source: [github.com/kilodelta8/OrdnanceOS](https://github.com/kilodelta8/OrdnanceOS))
> - **KiloCW:** [https://kilodelta8.github.io/KiloCW/](https://kilodelta8.github.io/KiloCW/) (Source: [github.com/kilodelta8/KiloCW](https://github.com/kilodelta8/KiloCW))

**Author:** John Durham (**KD8UFZ**)  
**Difficulty:** Middle-School / Beginner Friendly (with adult soldering supervision)  
**Estimated Build Time:** 1–2 Weekends (build one modular kit at a time!)

![Novis Hexa-SDR System Architecture](./architecture.svg)

---

## Welcome, Builder!

We organized the **Novis Hexa-SDR (v0.2.1-alpha)** into **five clear modular kits (Kit A through Kit E)** mounted on a single **Unified KiCad Motherboard** on 10 mm standoffs inside a rugged `6.0" × 4.0" × 2.5"` (`150 × 100 × 65 mm`) extruded aluminum enclosure.

Both commercial breakout modules (`ESP32-S3-DevKitC-1-N8R2` and `Si5351A`) plug directly into **soldered female socket headers**—meaning **zero loose Dupont jumper wires** to rattle loose in your backpack!

### Tools You Will Need
- Temperature-controlled soldering iron (~350 °C / 660 °F) & rosin-core solder
- Flush wire cutters, needle-nose pliers, and wire strippers
- Digital multimeter (DMM) with continuity beep mode
- Fine sandpaper or hobby knife (to scrape enamel off 26 AWG magnet wire)
- **50 Ω Dummy Load** (rated 15 W or higher) — *required before any transmit test!*
- Standard USB-C data cable (for flashing firmware and running `aegis-hf` / CAT control)

---

## Master ESP32-S3 Pinout Reference

| Subsystem | Signal Name | ESP32-S3 GPIO | Connected Hardware |
| :--- | :--- | :---: | :--- |
| **Display (SPI 40 MHz)** | `TFT_MOSI` / `TFT_SCLK` | `GPIO 11` / `GPIO 12` | Hoysond 4.0" `320×480` `ST7796S` |
| **Display Control** | `TFT_CS` / `TFT_DC` / `TFT_RST` / `TFT_BL` | `10` / `13` / `14` / `21` | `TFT_MISO = -1` (write-only) |
| **Clock Synth (I2C)** | `I2C_SDA` / `I2C_SCL` | `GPIO 17` / `GPIO 18` | Socketed `Si5351A` breakout |
| **Tuning Encoder** | `ENC_A` / `ENC_B` / `ENC_SW` | `GPIO 4` / `5` / `6` | Bourns `PEC11R` rotary encoder |
| **6 Front Buttons** | `BND+`, `BND-`, `MODE`, `STEP`, `PWR`, `DATA` | `15`, `16`, `7`, `38`, `39`, `40` | Active-low tactile switches |
| **CW Keyer (Right Wall)** | `KEY_DOT_TIP` / `KEY_DASH_RING` | `GPIO 8` / `GPIO 9` | 3.5 mm TRS jack (auto TS/TRS at boot) |
| **PTT & PA Control** | `PTT_IN` / `TX_EN` / `PA_PWM` / `SIDETONE` | `41` / `42` / `45` / `46` | GX16-4 Mic, T/R relay, Class-E PA, 500 Hz tone |
| **6-Band Filter Relays** | `80m`, `40m`, `20m`, `17m`, `15m`, `12m` | `47`, `48`, `19`, `20`, `36`, `37` | 6× `PN2222A` → `Omron G5V-2-DC5` |
| **Baseband I/Q & Mic** | `ADC_I` / `ADC_Q` / `ADC_MIC` | `GPIO 1` / `2` / `3` | `LM358AP` pre-amp (Core 0 DSP) & Mic |
| **SWR/Power Bridge** | `ADC_SWR_FWD` / `ADC_SWR_REV` | `GPIO 34` / `GPIO 35` | `FT37-43` directional coupler trimpots |
| **USB-C CAT / PTT / CW** | Native USB-CDC (`115200 8N1`) | Built-in USB-C | `aegis-hf`, KiloCW, WSJT-X, JS8Call, FLRIG |

---

## Step 1: Kit A — The Brain, Screen & Voice

### Plain-English Explanation
- The **ESP32-S3** is a dual-core computer: **Core 0** runs our **500 Hz Goertzel CW decoder** and spectrum sampler, while **Core 1** updates the 4.0" screen, reads knobs/buttons, and runs the **USB-C CAT (`ID020;`)** engine.
- The **Si5351A** is a super-accurate clock chip that generates radio frequencies for all 6 bands.
- The **LM386N-1** amplifies receive audio and our 500 Hz Morse sidetone so you can hear stations on the **built-in 50 mm 8 Ω 1 W speaker** (or headphones).

![Dual-Core Firmware Signal and Task Flow](./firmware_v021_flow.svg)

### Assembly Steps
1. Solder the female socket headers for `ESP32-S3-DevKitC-1-N8R2` and `Si5351A` flat onto the Unified Main PCB. *Leave both boards unplugged until after the voltage check!*
2. Install the 5 V and 3.3 V regulators, the `LM386N-1` audio amp (in an 8-pin DIP socket), the `A10K` audio-taper volume pot, the Bourns rotary encoder, the 6 tactile buttons, and the `GX16-4` hand mic jack.
3. Mount the **Hoysond 4.0" `320×480` ST7796S SPI LCD** on the front panel and plug its SPI ribbon into the motherboard.
4. Mount the **built-in 50 mm 8 Ω 1 W speaker** under the vented top lid and route its wires through the Right-Wall switched headphone jack.

> **Voltage Safety Check:** Apply 12 V power and verify **5.0 V** and **3.3 V** at the empty socket pins before inserting the ESP32-S3 and Si5351A.

---

## Step 2: Kit B — The Safety Gauge (SWR & RF Power Bridge)

### Plain-English Explanation
When an antenna isn't tuned, RF energy bounces backward into the radio. Kit B uses a black ferrite donut (**FT37-43**, Mouser `623-5943000211`) to sample **Forward** and **Reflected** RF waves, convert them into tiny DC voltages with `1N4148` diodes, and send them to `GPIO 34` and `GPIO 35`. If SWR climbs above **3.0:1**, the firmware folds back transmit power automatically to protect your `IRF510` MOSFET!

### Assembly Steps
1. Wind **10 turns** of 26 AWG enameled wire onto each `FT37-43` core (Tandem Match directional coupler) with a single pass-through primary coax center wire.
2. Scrape and tin the magnet wire ends, then solder the two `1N4148` diodes (watch the black cathode stripe!), two `51 Ω` 1 W resistors, `10 nF` bypass caps, and two `10 kΩ` calibration trimpots.

---

## Step 3: Kit C — The Traffic Cop (6-Band Filter Bank)

![Beginner Toroid Winding Guide](./filter_winding_guide.svg)

### Complete 30-Toroid Winding Table (26 AWG Enameled Wire + 100 V C0G/NP0 Caps)

Remember the golden rule: **every time the wire passes through the center hole = 1 turn!** Space turns evenly around **270°** of the core, leaving a **90° gap** between input and output leads.

| Band | Frequency | LPF Core (3× per band) | LPF Turns | BPF Core (2× per band) | BPF Turns |
| :--- | :---: | :---: | :-: | :---: | :-: |
| **80m** | 3.5 MHz (LSB) | `T50-2` (Large Red) | **26T** | `T37-2` (Small Red) | **32T** |
| **40m** | 7.0 MHz (LSB) | `T37-2` (Small Red) | **18T** | `T37-2` (Small Red) | **23T** |
| **20m** | 14.0 MHz (USB) | `T37-6` (Yellow) | **15T** | `T37-6` (Yellow) | **19T** |
| **17m** | 18.1 MHz (USB) | `T37-6` (Yellow) | **13T** | `T37-6` (Yellow) | **16T** |
| **15m** | 21.0 MHz (USB) | `T37-6` (Yellow) | **12T** | `T37-6` (Yellow) | **15T** |
| **12m** | 24.9 MHz (USB) | `T37-6` (Yellow) | **11T** | `T37-6` (Yellow) | **13T** |

**Inventory Check:** `3× T50-2` + `7× T37-2` + `20× T37-6` = **30 toroids total** from Kits and Parts, switched by 6 `Omron G5V-2-DC5` relays + `PN2222A` drivers.

---

## Step 4: Kit D — Magic Ears (Tayloe SDR) & 10 W Class-E PA

### Plain-English Explanation
- **Receive (Tayloe Quadrature Mixer):** `Si5351A` outputs a **4× LO** clock; `CD74AC74E` divides it by 4 into `0° / 90° / 180° / 270°` phases; `FST3253` samples the incoming RF onto four `10 nF` polypropylene caps; and `LM358AP` boosts the I/Q audio by **40 dB** around a `1.65 V` virtual ground.
- **Transmit (0.1 W – 10 W Class-E PA):** `CD74ACT08E` drives the `IRF510` MOSFET gate like a crisp high-speed switch (>80% efficiency!). A `330 pF 100 V C0G` shunt capacitor shapes the drain wave, and an `FT37-43` **1:4 bifilar drain transformer** (8 twisted bifilar turns) couples up to **10 Watts** into Kit C.

### Critical Heatsink Check
Bolt the `IRF510` MOSFET to the rear aluminum enclosure wall using a **mica/silicone insulator pad** and an **insulating shoulder washer**. Confirm with your multimeter that the `IRF510` metal tab has **no electrical continuity** to the aluminum box!

---

## Step 5: Kit E — Enclosure & Left/Right Wall Isolation

![Mechanical Chassis and 3D Stacking Guide](./chassis_layout.svg)

1. Mount the Unified Main PCB onto four **10 mm standoffs** inside the `150 × 100 × 65 mm` (`6.0" × 4.0" × 2.5"`) extruded aluminum box.
2. **Left Wall (Power Only):** Mount the `12V Operate` barrel jack, the `12.6V Charge Only` barrel jack (wired directly to the internal **3S 11.1 V 3200 mAh Li-ion flat pack with built-in BMS**), the ESP32-S3 USB-C cutout, and the front-left **DPDT Center-Off toggle switch** (`BATT / OFF / EXT 12V`).
3. **Right Wall (RF & Audio Only):** Mount the `BNC` antenna jack, the `3.5 mm TRS Keyer` jack (`Tip = GPIO 8`, `Ring = GPIO 9`), and the `3.5 mm TRS Switched Headphone` jack (cuts the internal 50 mm 8 Ω speaker automatically when headphones are plugged in).

---

## Step 6: Top-of-Screen 500 Hz CW Decoder & Zero-Cost USB-C CAT (`aegis-hf`)

![4.0 inch ST7796S Display UI Map](./display_ui_layout.svg)

### Top-of-Screen 500 Hz Live CW Decoder (`Y = 26..54`)
- Tune any incoming Morse station until its tone matches our **500 Hz** sidetone.
- Core 0 runs our real-time **Goertzel DSP detector** (`TARGET_FREQUENCY = 500.0`, `SAMPLING_FREQUENCY = 10000.0`, `N = 100`) and scrolls decoded text right-to-left across the full 480 px green banner at the top of the screen (`Y = 26..54`) right above the VFO dial!

### Zero-Cost Single-Cable USB-C CAT & `aegis-hf` Setup (\$0.00 Added Hardware)

![Zero-Cost USB-C CAT and aegis-hf Wiring](./usb_cat_aegis_wiring.svg)

![Live CAT and aegis-hf Screen Mockup](./cat_aegis_screen_mockup.svg)

1. Connect a single USB-C cable from your laptop or Raspberry Pi directly to the ESP32-S3.
2. In **`aegis-hf`**, **KiloCW**, **WSJT-X**, **JS8Call**, or **FLRIG**, configure:
   - **Serial Speed:** `115200 baud`, `8-N-1`
   - **Rig Model:** Kenwood TS-480 / Elecraft K3 (returns `ID020;`)
   - **PTT Method:** `CAT` (`TX;`/`RX;`) or hardware `RTS`
   - **CW Keying:** Hardware `DTR`
3. Whenever external CAT or `RTS`/`DTR` traffic is active, the **`[CAT: AEGIS-HF]`** status badge lights up automatically in the top header bar!

---

## Step 7: First Power-On & Dummy-Load Smoke Test

1. Flash `firmware/novis_hexa_sdr.ino` using `./scripts/setup_env.sh` and `arduino-cli` with `CDCOnBoot=cdc`.
2. Flip the front-left DPDT switch to **BATT** or **EXT 12V**. Confirm the 4.0" screen boots to **40m (7.074 MHz LSB)** and the built-in 50 mm speaker plays clean audio (and mutes when headphones are inserted).
3. Test **Keyer Auto-Detect:** Boot with a mono TS Straight Key plugged in → `KEY:STR`. Boot with stereo TRS Iambic Paddles → `KEY:IAM`.
4. **Dummy Load Transmit Test:** Attach a **50 Ω Dummy Load** to the BNC jack, select **1.0 W**, tap the CW key, and adjust the Forward `10 kΩ` trimpot so the wattmeter reads `1.0 W` and `SWR 1.0:1`. Step carefully up to **10.0 W**.

*73 de John Durham, KD8UFZ*
