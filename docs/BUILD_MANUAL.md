# Novis Hexa-SDR (v2.0) — Step-by-Step Build Manual

**Author:** John Steven Durham (**KD8UFZ**)  
**Difficulty:** Beginner / Middle-School Friendly (with adult soldering supervision)  
**Estimated Build Time:** 1–2 Weekends (build one kit at a time!)

---

## Welcome, Builder!

Building your own radio might sound intimidating, so we broke the **Novis Hexa-SDR (v2.0)** down into **five small, friendly kits (Kit A through Kit E)** that all live on one **Unified Main PCB** inside a `6.0" × 4.0" × 2.5"` (`150 × 100 × 65 mm`) extruded aluminum enclosure.

Instead of wrestling with tangled Dupont jumper wires that fall out every time you bump the box, the `ESP32-S3-DevKitC-1-N8R2` and `Si5351A` modules plug straight into **soldered female socket headers** on the motherboard.

### Tools You Will Need
- Temperature-controlled soldering iron (set to ~350 °C / 660 °F) & rosin-core solder
- Flush wire cutters, needle-nose pliers, and wire strippers
- Digital multimeter (DMM) with continuity beep mode
- Fine sandpaper or a sharp hobby knife (for scraping enamel off magnet wire)
- **50 Ω Dummy Load** (at least 15 W rating) — *required before testing transmit!*
- Phillips screwdriver and step drill bit (for enclosure panel cutouts)

---

## Master Pinout Reference (ESP32-S3-DevKitC-1-N8R2)

Every connection below is routed in copper on the Unified Main PCB, but this table helps you probe and troubleshoot with a multimeter:

| Subsystem | Signal Name | ESP32-S3 GPIO | Connected Hardware |
| :--- | :--- | :---: | :--- |
| **Display (SPI 40 MHz)** | `TFT_MOSI` / `TFT_SCLK` | `GPIO 11` / `GPIO 12` | Hoysond 4.0" `320×480` `ST7796S` |
| **Display Control** | `TFT_CS` / `TFT_DC` / `TFT_RST` / `TFT_BL` | `10` / `13` / `14` / `21` | `TFT_MISO = -1` (write-only) |
| **Clock Synth (I2C)** | `I2C_SDA` / `I2C_SCL` | `GPIO 17` / `GPIO 18` | Socketed `Si5351A` breakout |
| **Tuning Encoder** | `ENC_A` / `ENC_B` / `ENC_SW` | `GPIO 4` / `5` / `6` | Bourns PEC11R rotary encoder |
| **6 Front Buttons** | `BND+`, `BND-`, `MODE`, `STEP`, `PWR`, `MENU` | `15`, `16`, `7`, `38`, `39`, `40` | Active-low tactile switches |
| **CW Keyer (Right Wall)** | `KEY_DOT_TIP` / `KEY_DASH_RING` | `GPIO 8` / `GPIO 9` | 3.5 mm TRS jack (auto TS/TRS at boot) |
| **PTT & PA Control** | `PTT_IN` / `TX_EN` / `PA_PWM` / `SIDETONE` | `41` / `42` / `45` / `46` | GX16-4 Mic, T/R relay, Class-E PA, LM386 |
| **6-Band Filter Relays** | `80m`, `40m`, `20m`, `17m`, `15m`, `12m` | `47`, `48`, `19`, `20`, `36`, `37` | 6× `PN2222A` → `Omron G5V-2-DC5` |
| **Baseband I/Q & Mic** | `ADC_I` / `ADC_Q` / `ADC_MIC` | `GPIO 1` / `2` / `3` | `LM358AP` pre-amp & Hand Mic |
| **SWR/Power Bridge** | `ADC_SWR_FWD` / `ADC_SWR_REV` | `GPIO 34` / `GPIO 35` | `FT37-43` directional coupler trimpots |

---

## Step 1: Kit A — The Brain, Screen & Voice

### What Kit A Does (In Plain English)
Think of Kit A as the radio's **brain, eyes, ears, and mouth**:
- The **ESP32-S3** is a tiny dual-core computer that draws the live radio waterfall on the 4.0" screen and listens to your knobs and buttons.
- The **Si5351A** is like a super-accurate musical metronome that creates the exact radio frequencies needed to tune stations.
- The **LM386N-1** amplifies tiny audio signals so you can hear voices and Morse code through the **built-in 50 mm 8 Ω 1 W speaker** (or headphones).

### Assembly Steps
1. **Solder the Female Socket Headers:** Place the two 22-pin female headers for the `ESP32-S3-DevKitC-1-N8R2` and the 7-pin female header for the `Si5351A` on the motherboard. Tape them flat, solder one corner pin, check alignment, then solder the rest. *Do not plug the modules in yet!*
2. **Solder the Voltage Regulators & Audio Amp:** Install the 5 V and 3.3 V regulators, the 8-pin DIP socket for the `LM386N-1`, its decoupling capacitors, and the `A10K` audio-taper volume potentiometer.
3. **Install Front-Panel Controls:** Mount the Bourns rotary encoder, the 6 tactile pushbuttons, the `GX16-4` microphone jack, and the ribbon cable header for the **Hoysond 4.0" `320×480` ST7796S SPI LCD**.
4. **Mount the Built-In Speaker:** Secure the **50 mm 8 Ω 1 W speaker** behind the perforated speaker grille on the top lid (or front-panel baffle) using small M3 screws or silicone adhesive, and route its twisted pair to the motherboard speaker header (which passes through the Right-Wall switched headphone jack).

> **Checkpoint 1:** Before inserting the ESP32-S3 or Si5351A, connect 12 V power and use your multimeter to confirm **5.0 V** and **3.3 V** on the socket power pins. Power off, then gently plug in both breakout boards!

---

## Step 2: Kit B — The Safety Gauge (SWR & Power Bridge)

### What Kit B Does (In Plain English)
When you transmit, radio energy travels down your coax cable to the antenna. If the antenna is the wrong length, some of that energy bounces backward like an ocean wave hitting a seawall! That ratio is called **SWR (Standing Wave Ratio)**. Kit B uses a magnetic donut (**FT37-43**) to sniff both the **Forward** wave going out and the **Reflected** wave coming back, turning them into tiny DC voltages that the ESP32-S3 reads on `GPIO 34` and `GPIO 35`.

### Winding the FT37-43 Directional Coupler (`623-5943000211`)
1. Cut two 25 cm pieces of **26 AWG enameled magnet wire**.
2. Wind **10 turns** evenly around the black `FT37-43` ferrite core for the voltage/current sense transformer (Tandem Match configuration—two `FT37-43` cores, 10 turns secondary + 1 turn primary pass-through coax center conductor on each).
3. Scrape 4 mm of enamel off the wire ends and tin them with solder until shiny.
4. Solder the two `1N4148` detector diodes (watch the black cathode stripe!), the two `51 Ω` 1 W termination resistors, the `10 nF` RF bypass capacitors, and the two `10 kΩ` calibration trimpots.
5. Verify with your multimeter that the wiper of the Forward trimpot connects to `GPIO 34` and the Reflected trimpot connects to `GPIO 35`.

---

## Step 3: Kit C — The Traffic Cop (6-Band Filter Bank)

### What Kit C Does (In Plain English)
Radio waves from AM broadcast stations, Wi-Fi, and other bands are constantly hitting your antenna. Also, our super-efficient Class-E transmitter creates extra "harmonics" (multiples of your frequency, like 14 MHz and 21 MHz when transmitting on 7 MHz).
- The **2-Pole Band-Pass Filter (BPF)** lets only your chosen band into the receiver.
- The **Chebyshev Low-Pass Filter (LPF)** blocks all high-frequency harmonics on transmit so your signal is clean and legal!
- Six **Omron G5V-2-DC5** relays (switched by **PN2222A** transistors) click on the exact band you choose.

### How to Count Toroid Turns (Don't Make This Common Mistake!)
**Every time the wire passes through the center hole of the donut counts as ONE turn!** Pulling the wire straight through the hole once is already Turn #1.

### Complete Toroid Winding Table (26 AWG Enameled Wire)

All toroids are sourced from **Kits and Parts**. Use **100 V C0G/NP0** capacitors for every filter stage so they never drift or overheat at 10 W!

| Band | Freq | Core Type (Color) | LPF Inductors (3× per band) | Core Type (Color) | BPF Inductors (2× per band) |
| :--- | :---: | :---: | :--- | :---: | :--- |
| **80m** | 3.5 MHz | `T50-2` (Red, Large) | **26 Turns** (`3× T50-2`) | `T37-2` (Red, Small) | **32 Turns** (`2× T37-2`) |
| **40m** | 7.0 MHz | `T37-2` (Red, Small) | **18 Turns** (`3× T37-2`) | `T37-2` (Red, Small) | **23 Turns** (`2× T37-2`) |
| **20m** | 14.0 MHz | `T37-6` (Yellow) | **15 Turns** (`3× T37-6`) | `T37-6` (Yellow) | **19 Turns** (`2× T37-6`) |
| **17m** | 18.1 MHz | `T37-6` (Yellow) | **13 Turns** (`3× T37-6`) | `T37-6` (Yellow) | **16 Turns** (`2× T37-6`) |
| **15m** | 21.0 MHz | `T37-6` (Yellow) | **12 Turns** (`3× T37-6`) | `T37-6` (Yellow) | **15 Turns** (`2× T37-6`) |
| **12m** | 24.9 MHz | `T37-6` (Yellow) | **11 Turns** (`3× T37-6`) | `T37-6` (Yellow) | **13 Turns** (`2× T37-6`) |

**Toroid Inventory Check:** `3× T50-2` + `7× T37-2` (2 for 80m BPF + 3 for 40m LPF + 2 for 40m BPF) + `20× T37-6` (5 each for 20m, 17m, 15m, 12m) = **30 toroids total**!

### Assembly Steps
1. Solder the 6 `Omron G5V-2-DC5` relays, 6 `PN2222A` NPN transistors, 6 base resistors (`1 kΩ`), and 6 `1N4148` flyback protection diodes.
2. Wind and label each band's toroids one band at a time (start with 80m `T50-2` so you get the hang of it!).
3. Scrape and tin the enamel wire leads thoroughly—if solder doesn't wet the copper completely, the filter will act like an open circuit!
4. Solder the `100 V C0G/NP0` capacitors and toroids into their labeled band lanes.

---

## Step 4: Kit D — Magic Ears (Tayloe SDR) & Muscle (10 W Class-E PA)

### What Kit D Does (In Plain English)
- **The Tayloe Receiver (Magic Ears):** The `Si5351A` sends a clock running at **4× your listening frequency** into the `CD74AC74E` flip-flop. The flip-flop divides it by 4 into four staggered signals (`0°`, `90°`, `180°`, `270°`). The `FST3253` high-speed switch uses those four steps to take snapshots of the incoming radio wave and store them on four `10 nF` polypropylene capacitors. Finally, the `LM358AP` boosts those tiny I (In-phase) and Q (Quadrature) signals by **40 dB** centered around a **1.65 V virtual ground** so the ESP32-S3 ADC can read them cleanly!
- **The 10 W Class-E PA (The Muscle):** Instead of acting like a hot analog dimmer switch, a **Class-E amplifier** flips an `IRF510` MOSFET completely ON and completely OFF like a lightning-fast light switch—achieving over 80% efficiency! The `CD74ACT08E` logic chip drives the MOSFET gate crisply, a `330 pF 100 V C0G` shunt capacitor shapes the switching wave, and an `FT37-43` **1:4 bifilar drain transformer** matches the MOSFET to your 50 Ω filter bank.

### Assembly Steps
1. Solder the `CD74AC74E`, `FST3253`, four matched `10 nF` polypropylene sampling capacitors, and the `LM358AP` with its `1.65 V` divider resistors.
2. Solder the `CD74ACT08E` gate driver and `330 pF 100 V C0G` shunt capacitor.
3. **Wind the PA Drain Transformer:** Twist two 20 cm strands of 26 AWG enameled wire together (about 3 twists per inch = *bifilar*). Wind **8 bifilar turns** on an `FT37-43` core. Connect the finish of Winding A to the start of Winding B to form the center tap (`1:4` impedance ratio).
4. **Mount the `IRF510` MOSFET:** Bend the leads gently so the metal tab of the `IRF510` bolts flat against the aluminum rear chassis wall using a **silicone/mica insulating pad** and an **insulating shoulder washer**.
   > **CRITICAL CHECK:** Use your multimeter in continuity mode to confirm the `IRF510` metal tab is **NOT** shorted to the aluminum enclosure! The tab is connected to the Drain (+12 V + RF).

---

## Step 5: Kit E — Armored Enclosure & Left/Right Wall Isolation

### Why Left/Right Wall Isolation Matters
Charging batteries and carrying 2–3 Amps of DC power creates electrical noise. Putting all power jacks on the **Left Wall** and all sensitive RF/Audio jacks on the **Right Wall** physically separates noise from your radio signals!

### Mechanical Assembly
1. **Mount the Unified Main PCB:** Install four **10 mm standoffs** on the bottom floor of the `150 × 100 × 65 mm` (`6.0" × 4.0" × 2.5"`) extruded aluminum enclosure and bolt the motherboard down securely.
2. **Left Wall (Power Only):**
   - Drill and mount the `12V Operate` DC barrel jack (center-positive).
   - Drill and mount the `12.6V Charge Only` DC barrel jack and wire it **directly** to the charging leads of the internal **3S 11.1 V 3200 mAh Li-ion flat pack (with built-in BMS)**. Secure the battery pack cleanly on the left side with a Velcro strap.
   - Mount the **DPDT Center-Off toggle switch** on the **front-left panel**:
     - **Up (`BATT`):** Connects internal 3S Li-ion battery to the radio.
     - **Center (`OFF`):** Disconnects all power from the radio (safe for charging!).
     - **Down (`EXT 12V`):** Connects the `12V Operate` external jack to the radio.
3. **Right Wall (RF & Audio Only):**
   - Mount the **BNC** 50 Ω antenna bulkhead jack and run a short coaxial pigtail straight to the Kit B SWR Bridge output.
   - Mount the **3.5 mm TRS Keyer** jack: wire `Tip → GPIO 8`, `Ring → GPIO 9`, `Sleeve → GND`.
   - Mount the **3.5 mm TRS Switched Headphone** jack: wire the `LM386N-1` output to the Tip/Ring contacts, and wire the normally-closed switch contact to the internal **50 mm 8 Ω 1 W speaker**. When you plug in headphones, the switch opens and mutes the speaker automatically!

---

## Step 6: First Power-On, Calibration & Testing

1. **Flash the Firmware:** Run `./scripts/setup_env.sh`, then compile and upload `firmware/novis_hexa_sdr.ino` to the `ESP32-S3-DevKitC-1-N8R2`.
2. **Receive Smoke Test:**
   - Flip the front-left DPDT switch to **BATT** (or **EXT 12V**).
   - The 4.0" ST7796S screen should light up with the **KD8UFZ Novis Hexa-SDR v2.0** splash screen and jump to **40m (7.074 MHz LSB)**.
   - Turn the `A10K` volume knob up—you should hear clean white noise from the built-in 50 mm speaker. Plug in headphones to confirm the speaker mutes!
   - Press `BND+` and `BND-` and listen for the crisp *click* of each `Omron G5V-2-DC5` relay across 80m, 40m, 20m, 17m, 15m, and 12m.
3. **Keyer Auto-Detect Test:**
   - Power off, plug a **mono TS Straight Key** into the right-wall Keyer jack, and power on. The screen should report **`KEY: STRAIGHT`** (because the mono sleeve grounds `Ring / GPIO 9` at boot!).
   - Power off, plug in **stereo TRS Iambic Paddles**, and power on. The screen should report **`KEY: IAMBIC`**.
4. **Transmit & SWR Calibration (DUMMY LOAD ONLY!):**
   - Connect a **50 Ω Dummy Load** to the BNC jack.
   - Press `PWR` to set output power to **1.0 W**, switch to **CW** mode, and tap the key.
   - Adjust the Forward `10 kΩ` trimpot so the on-screen wattmeter matches your external power meter (or 1.0 W baseline), and verify Reflected reads near `0.0 W` (`SWR 1.0:1`).
   - Slowly step power up to **5 W** and **10 W** while checking that the `IRF510` stays warm (not scorching hot).

**Congratulations! You just built a 6-band HF Software-Defined Radio from scratch. See you on the air — 73 de KD8UFZ!**
