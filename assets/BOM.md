# Novis Hexa-SDR (v0.2.1-alpha) — Sourced Bill of Materials (BOM)

> **⚠️ UNDER DEVELOPMENT — USE / INSTALL AT YOUR OWN RISK**
> This software is actively under development. Features may be incomplete, unstable, or subject to breaking changes. Use, build, or install at your own risk.

> **🔄 CHECK BACK SOON AND OFTEN**
> Updates, fixes, and new features are regularly being pushed to new versions and Git release tags. Check back frequently for the latest releases.

> **🧪 LOOKING FOR TESTERS**
> We are actively looking for community testers to help break, verify, and improve the Ordnance Ecosystem. If you'd like to contribute test reports, explore the projects here:
> - **OrdnanceOS:** [https://kilodelta8.github.io/OrdnanceOS/](https://kilodelta8.github.io/OrdnanceOS/) (Source: [github.com/kilodelta8/OrdnanceOS](https://github.com/kilodelta8/OrdnanceOS))
> - **KiloCW:** [https://kilodelta8.github.io/KiloCW/](https://kilodelta8.github.io/KiloCW/) (Source: [github.com/kilodelta8/KiloCW](https://github.com/kilodelta8/KiloCW))

**Author:** John Durham (**KD8UFZ**)  
**Release Version:** `v0.2.1-alpha` (Unified KiCad Motherboard, 6-Band 80m–12m, \$0.00 USB-C CAT & `aegis-hf` Ready)

> **Zero-Cost Expansion Note:** Full USB-C CAT (`115200 baud`, `ID020;`), hardware `RTS`/`DTR` PTT & CW keying, and the dual-core `500 Hz` Goertzel CW decoder all run natively on the `ESP32-S3-DevKitC-1-N8R2` at **\$0.00 added hardware cost**!

---

## Kit A — Control, Display, Clock & Audio

| Qty | Reference / Part | Exact Part Number / Spec | Vendor | Direct Link |
| :-: | :--- | :--- | :--- | :--- |
| 1 | ESP32-S3 Dev Board | `ESP32-S3-DevKitC-1-N8R2` (8 MB Flash, 2 MB PSRAM, Native USB-C) | Mouser (`356-ESP32S3DEVKITC1N`) | [Mouser](https://www.mouser.com/ProductDetail/Espressif-Systems/ESP32-S3-DevKitC-1-N8R2?qs=sGAEpiMZZMve4%2FbfQkoj%252BFOq4R7X4l1R) |
| 1 | 4.0" SPI TFT LCD | Hoysond 4.0" `320×480` `ST7796S` SPI LCD (40 MHz SPI) | Amazon / Hoysond | [Amazon Search](https://www.amazon.com/s?k=Hoysond+4.0+inch+ST7796S+320x480+SPI+LCD) |
| 1 | Clock Synthesizer | Adafruit `Si5351A` Clock Generator Breakout (3-output I2C) | Mouser (`485-2045`) | [Mouser](https://www.mouser.com/ProductDetail/Adafruit/2045) |
| 1 | Main Tuning Encoder | Bourns `PEC11R-4220F-S0024` (24 PPR, w/ Push Switch) | Mouser (`652-PEC11R-4220FS024`) | [Mouser](https://www.mouser.com/ProductDetail/Bourns/PEC11R-4220F-S0024) |
| 6 | Front Tactile Buttons | Omron `B3F-1000` 6×6 mm Tactile Pushbutton Switch | Mouser (`653-B3F-1000`) | [Mouser](https://www.mouser.com/ProductDetail/Omron-Electronics/B3F-1000) |
| 1 | Volume Potentiometer | Alpha `A10K` 10 kΩ Audio-Taper Rotary Pot (`RV16AF-10-15R1-A10K`) | Mouser (`313-1000F-10K`) | [Mouser](https://www.mouser.com/ProductDetail/Alpha-Taiwan/RV16AF-10-15R1-A10K) |
| 1 | Audio Power Amplifier | Texas Instruments `LM386N-1/NOPB` (8-DIP) | Mouser (`926-LM386N-1/NOPB`) | [Mouser](https://www.mouser.com/ProductDetail/Texas-Instruments/LM386N-1-NOPB) |
| 1 | Built-In Speaker | CUI Devices / Same Sky `GF0508M` 50 mm 8 Ω 1 W Round Speaker | Mouser (`490-GF0508M`) | [Mouser](https://www.mouser.com/ProductDetail/Same-Sky/GF0508M) |
| 1 | Microphone Jack | `GX16-4` 4-Pin 16 mm Panel-Mount Aviation Connector | Amazon | [Amazon Search](https://www.amazon.com/s?k=GX16-4+4+pin+aviation+connector+panel+mount) |
| 1 | Hand Microphone | 4-Pin Hand Mic (wired for `GX16-4`) | Amazon | [Amazon Search](https://www.amazon.com/s?k=4+pin+hand+microphone+CB+ham+radio) |
| 3 | Female Socket Headers | 2.54 mm Female Pin Headers (for socketed ESP32-S3 & Si5351A) | Mouser (`649-78511-122HLF`) | [Mouser](https://www.mouser.com/c/connectors/headers-wire-housings/?pitch=2.54%20mm&gender=Female) |

---

## Kit B — Directional Coupler SWR & RF Power Bridge

| Qty | Reference / Part | Exact Part Number / Spec | Vendor | Direct Link |
| :-: | :--- | :--- | :--- | :--- |
| 2 | SWR Bridge Toroids | Fair-Rite `FT37-43` Ferrite Toroid (`5943000211`) | Mouser (`623-5943000211`) | [Mouser](https://www.mouser.com/ProductDetail/Fair-Rite/5943000211) |
| 2 | RF Detector Diodes | onsemi `1N4148` Fast Switching Diode (DO-35) | Mouser (`512-1N4148`) | [Mouser](https://www.mouser.com/ProductDetail/onsemi-Fairchild/1N4148) |
| 2 | Bridge Load Resistors | YAGEO `51 Ω` 1 W 1% Metal Film Resistor (Non-Inductive) | Mouser (`603-MFR100FRF52-51R`) | [Mouser](https://www.mouser.com/ProductDetail/YAGEO/MFR100FRF52-51R) |
| 2 | RF Bypass Capacitors | KEMET `10 nF` (0.01 µF) 100 V Ceramic Cap | Mouser (`80-C317C103K1R5TA`) | [Mouser](https://www.mouser.com/ProductDetail/KEMET/C317C103K1R5TA) |
| 2 | Calibration Trimpots | Bourns `3362P-1-103LF` `10 kΩ` Single-Turn Trimmer Pot | Mouser (`652-3362P-1-103LF`) | [Mouser](https://www.mouser.com/ProductDetail/Bourns/3362P-1-103LF) |

---

## Kit C — 6-Band Chebyshev LPF + 2-Pole BPF Filter Bank

| Qty | Reference / Part | Exact Part Number / Spec | Vendor | Direct Link |
| :-: | :--- | :--- | :--- | :--- |
| 6 | Band-Switch Relays | Omron `G5V-2-DC5` 5 V DPDT Signal Relay (Through-Hole) | Mouser (`653-G5V-2-DC5`) | [Mouser](https://www.mouser.com/ProductDetail/Omron-Electronics/G5V-2-DC5) |
| 6 | Relay Driver Transistors | onsemi `PN2222A` NPN Transistor (TO-92) | Mouser (`512-PN2222A`) | [Mouser](https://www.mouser.com/ProductDetail/onsemi-Fairchild/PN2222A) |
| 6 | Relay Flyback Diodes | onsemi `1N4148` Switching Diode (DO-35) | Mouser (`512-1N4148`) | [Mouser](https://www.mouser.com/ProductDetail/onsemi-Fairchild/1N4148) |
| 3 | 80m LPF Toroids | Micrometals `T50-2` Red Powdered-Iron Toroid (26T) | Kits and Parts | [Kits and Parts — T50-2](https://www.kitsandparts.com/toroids.php) |
| 7 | 80m BPF + 40m Toroids | Micrometals `T37-2` Red Powdered-Iron Toroid (80m BPF 32T, 40m 18T/23T) | Kits and Parts | [Kits and Parts — T37-2](https://www.kitsandparts.com/toroids.php) |
| 20 | 20m–12m Toroids | Micrometals `T37-6` Yellow Powdered-Iron Toroid (20m, 17m, 15m, 12m) | Kits and Parts | [Kits and Parts — T37-6](https://www.kitsandparts.com/toroids.php) |
| 1 | Magnet Wire Spool | `26 AWG` Enameled Copper Magnet Wire (100 ft / 4 oz spool) | Kits and Parts | [Kits and Parts — Magnet Wire](https://www.kitsandparts.com/wire.php) |
| 1 Lot | Filter Capacitors | KEMET `C315` / `C320` **100 V C0G/NP0** Radial Ceramic Caps | Mouser (`80-C315C...G1G`) | [Mouser — 100V C0G Radial](https://www.mouser.com/c/passive-components/capacitors/ceramic-capacitors/mlccs-multilayer-ceramic-capacitors/multilayer-ceramic-capacitors-mlcc-leaded/?dielectric=C0G%20%28NP0%29&voltage%20rating%20dc=100%20VDC) |

---

## Kit D — Quadrature Tayloe SDR Front-End & 10 W Class-E PA

| Qty | Reference / Part | Exact Part Number / Spec | Vendor | Direct Link |
| :-: | :--- | :--- | :--- | :--- |
| 1 | Quadrature Divider | Texas Instruments `CD74AC74E` Dual D-Type Flip-Flop (4× LO ÷ 4) | Mouser (`595-CD74AC74E`) | [Mouser](https://www.mouser.com/ProductDetail/Texas-Instruments/CD74AC74E) |
| 1 | Tayloe Quadrature Mixer | onsemi `FST3253MX` Dual 4:1 Bus Switch | Mouser (`512-FST3253MX`) | [Mouser](https://www.mouser.com/ProductDetail/onsemi-Fairchild/FST3253MX) |
| 4 | Sampling Capacitors | WIMA `FKP2` `10 nF` (0.01 µF) Polypropylene Film Cap | Mouser (`505-FKP2D021001D00JI`) | [Mouser](https://www.mouser.com/ProductDetail/WIMA/FKP2D021001D00JSSD) |
| 1 | 40 dB I/Q Pre-Amp | Texas Instruments `LM358AP` Dual Op-Amp (1.65 V Virtual GND) | Mouser (`595-LM358AP`) | [Mouser](https://www.mouser.com/ProductDetail/Texas-Instruments/LM358AP) |
| 1 | PA Gate Driver | Texas Instruments `CD74ACT08E` Quad 2-Input AND Gate (14-DIP) | Mouser (`595-CD74ACT08E`) | [Mouser](https://www.mouser.com/ProductDetail/Texas-Instruments/CD74ACT08E) |
| 1 | Class-E Power MOSFET | Vishay `IRF510PBF` N-Channel Power MOSFET (100 V, 5.6 A, TO-220) | Mouser (`844-IRF510PBF`) | [Mouser](https://www.mouser.com/ProductDetail/Vishay-Siliconix/IRF510PBF) |
| 1 | Class-E Shunt Capacitor | KEMET `330 pF` **100 V C0G/NP0** 5% Radial Ceramic Capacitor | Mouser (`80-C315C331J1G5TA`) | [Mouser](https://www.mouser.com/ProductDetail/KEMET/C315C331J1G5TA) |
| 1 | PA Drain Transformer | Fair-Rite `FT37-43` Ferrite Toroid (`5943000211`, 1:4 Bifilar) | Mouser (`623-5943000211`) | [Mouser](https://www.mouser.com/ProductDetail/Fair-Rite/5943000211) |
| 1 | TO-220 Insulator Kit | Aavid Mica/Silicone Thermal Pad + Shoulder Washer + M3 Screw | Mouser (`532-4880G`) | [Mouser](https://www.mouser.com/ProductDetail/Aavid/4880G) |

---

## Kit E — Enclosure, Power System & Left/Right Wall Isolation Hardware

| Qty | Reference / Part | Exact Part Number / Spec | Vendor | Direct Link |
| :-: | :--- | :--- | :--- | :--- |
| 1 | Aluminum Enclosure | `6.0" × 4.0" × 2.5"` (`150 × 100 × 65 mm`) Extruded Aluminum Box | Hammond / Amazon | [Amazon Search](https://www.amazon.com/s?k=150x100x65mm+extruded+aluminum+enclosure) |
| 4 | PCB Mounting Standoffs | `10 mm` M3 Brass/Nylon Hex Standoffs + Screws | Mouser (`761-2106-3-00-01`) | [Mouser](https://www.mouser.com/c/hardware/standoffs-spacers/?length=10%20mm&thread%20size=M3) |
| 2 | Power Barrel Jacks | Switchcraft `L722A` 5.5×2.1 mm Panel-Mount DC Jacks (`12V Operate` & `12.6V Charge Only`) | Mouser (`502-L722A`) | [Mouser](https://www.mouser.com/ProductDetail/Switchcraft/L722A) |
| 1 | Internal Battery Pack | **3S 11.1 V 3200 mAh Li-ion Flat Pack** with Built-In BMS | Amazon / Bioenno | [Amazon Search](https://www.amazon.com/s?k=3S+11.1V+3200mAh+Li-ion+flat+battery+pack+BMS) |
| 1 | Li-ion Wall Charger | `12.6 V` 1A–2A 3S Li-ion Smart Charger (5.5×2.1 mm Barrel) | Amazon | [Amazon Search](https://www.amazon.com/s?k=12.6V+3S+Li-ion+battery+charger+5.5x2.1mm) |
| 1 | Front-Left Power Switch | NKK `M2023SS1W01` **DPDT Center-Off** Toggle Switch (`BATT / OFF / EXT`) | Mouser (`633-M2023SS1W01`) | [Mouser](https://www.mouser.com/ProductDetail/NKK-Switches/M2023SS1W01) |
| 1 | Antenna Jack (Right Wall) | Amphenol RF `31-221-RFX` 50 Ω Panel-Mount `BNC` Bulkhead Jack | Mouser (`523-31-221-RFX`) | [Mouser](https://www.mouser.com/ProductDetail/Amphenol-RF/31-221-RFX) |
| 1 | Keyer Jack (Right Wall) | CUI Devices `SJ1-3523N` `3.5 mm TRS` Panel-Mount Stereo Jack | Mouser (`490-SJ1-3523N`) | [Mouser](https://www.mouser.com/ProductDetail/Same-Sky/SJ1-3523N) |
| 1 | Headphone Jack (Right Wall) | CUI Devices `SJ1-3525N` `3.5 mm TRS` **Switched** Stereo Jack (Cuts Speaker) | Mouser (`490-SJ1-3525N`) | [Mouser](https://www.mouser.com/ProductDetail/Same-Sky/SJ1-3525N) |
| 1 | Unified Main PCB | Custom 2-Layer FR-4 KiCad Motherboard (1.6 mm, 1 oz Cu) | JLCPCB / PCBWay | [JLCPCB](https://jlcpcb.com/) |
