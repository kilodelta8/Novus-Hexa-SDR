/**
 * ============================================================================
 * @file        novis_hexa_sdr.ino
 * @brief       Complete ESP32-S3 transceiver firmware for Novis Hexa-SDR (v2.0).
 * @details     Controls the 6-band (80m, 40m, 20m, 17m, 15m, 12m) CW/SSB
 *              Software-Defined Radio transceiver designed by John Steven
 *              Durham (KD8UFZ).
 *
 *              Hardware architecture handled by this sketch:
 *              - Kit A: ESP32-S3-DevKitC-1-N8R2, Hoysond 4.0" 320x480 ST7796S
 *                       SPI LCD (40 MHz, TFT_MISO -1), Si5351A clock synth,
 *                       Bourns rotary encoder, 6 tactile buttons, LM386N-1
 *                       audio amp + 50mm 8-ohm speaker, GX16-4 hand mic.
 *              - Kit B: FT37-43 directional coupler SWR & RF Power bridge
 *                       feeding GPIO 34 (Forward) and GPIO 35 (Reflected).
 *              - Kit C: 6-band Chebyshev LPF + 2-pole BPF switched by 6x
 *                       Omron G5V-2-DC5 relays + PN2222A transistor drivers.
 *              - Kit D: CD74AC74E (4x LO / 4) + FST3253 Tayloe mixer + LM358AP
 *                       40 dB I/Q pre-amp + 0.1W-10W IRF510 Class-E PA.
 *              - Kit E: Right-wall 3.5mm TRS Keyer jack (GPIO 8 Tip, GPIO 9
 *                       Ring) with automatic boot-time Straight Key vs.
 *                       Iambic Paddle detection.
 *
 * @author      John Steven Durham (KD8UFZ)
 * @version     2.0
 * ============================================================================
 */

#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <TFT_eSPI.h>
#include <si5351.h>
#include <ESP32Encoder.h>

// ============================================================================
// SECTION 1: HARDWARE PIN DEFINITIONS (ESP32-S3-DevKitC-1-N8R2)
// Every pin below matches the copper traces on the Unified Main PCB.
// Display SPI pins live in firmware/User_Setup.h.
// ============================================================================

/** @name I2C Bus (Si5351A Clock Synthesizer) */
///@{
constexpr uint8_t PIN_I2C_SDA       = 17; /**< I2C Data line to Si5351A       */
constexpr uint8_t PIN_I2C_SCL       = 18; /**< I2C Clock line to Si5351A      */
///@}

/** @name Front-Panel Bourns Rotary Encoder */
///@{
constexpr uint8_t PIN_ENC_A         = 4;  /**< Encoder quadrature channel A   */
constexpr uint8_t PIN_ENC_B         = 5;  /**< Encoder quadrature channel B   */
constexpr uint8_t PIN_ENC_SW        = 6;  /**< Encoder shaft push-switch      */
///@}

/** @name Front-Panel 6 Tactile Pushbuttons (Active-Low w/ Internal Pull-Up) */
///@{
constexpr uint8_t PIN_BTN_BAND_UP   = 15; /**< Step up to next higher band    */
constexpr uint8_t PIN_BTN_BAND_DN   = 16; /**< Step down to next lower band   */
constexpr uint8_t PIN_BTN_MODE      = 7;  /**< Cycle CW -> LSB -> USB         */
constexpr uint8_t PIN_BTN_STEP      = 38; /**< Cycle tuning step (10Hz-10kHz) */
constexpr uint8_t PIN_BTN_PWR       = 39; /**< Cycle TX power (0.1W - 10.0W)  */
constexpr uint8_t PIN_BTN_MENU      = 40; /**< Toggle CW speed / RIT menu     */
///@}

/** @name Right-Wall 3.5mm TRS CW Keyer Jack (Boot Auto-Detect TS vs TRS) */
///@{
constexpr uint8_t PIN_KEY_DOT_TIP   = 8;  /**< TRS Tip: Straight Key or Dit   */
constexpr uint8_t PIN_KEY_DASH_RING = 9;  /**< TRS Ring: GND on TS, Dah on TRS*/
///@}

/** @name Transmit, Hand Mic PTT, Class-E PA & CW Sidetone */
///@{
constexpr uint8_t PIN_PTT_IN        = 41; /**< GX16-4 Hand Mic PTT (Low=TX)   */
constexpr uint8_t PIN_TX_EN         = 42; /**< HIGH activates T/R relay & PA  */
constexpr uint8_t PIN_PA_PWM        = 45; /**< PWM drive for 0.1W-10W PA bias */
constexpr uint8_t PIN_SIDETONE      = 46; /**< 700 Hz CW sidetone to LM386N-1 */
///@}

/** @name Kit C: 6-Band Filter Relays (Omron G5V-2-DC5 via PN2222A Drivers) */
///@{
constexpr uint8_t PIN_RELAY_80M     = 47; /**< 80m Band (3.5 MHz) relay pin   */
constexpr uint8_t PIN_RELAY_40M     = 48; /**< 40m Band (7.0 MHz) relay pin   */
constexpr uint8_t PIN_RELAY_20M     = 19; /**< 20m Band (14.0 MHz) relay pin  */
constexpr uint8_t PIN_RELAY_17M     = 20; /**< 17m Band (18.1 MHz) relay pin  */
constexpr uint8_t PIN_RELAY_15M     = 36; /**< 15m Band (21.0 MHz) relay pin  */
constexpr uint8_t PIN_RELAY_12M     = 37; /**< 12m Band (24.9 MHz) relay pin  */
///@}

/** @name Analog Inputs (Tayloe I/Q, Hand Mic & FT37-43 SWR/Power Bridge) */
///@{
constexpr uint8_t PIN_ADC_I         = 1;  /**< LM358AP I-channel (1.65V bias) */
constexpr uint8_t PIN_ADC_Q         = 2;  /**< LM358AP Q-channel (1.65V bias) */
constexpr uint8_t PIN_ADC_MIC       = 3;  /**< Hand mic audio envelope input  */
constexpr uint8_t PIN_ADC_SWR_FWD   = 34; /**< Kit B Forward RF voltage       */
constexpr uint8_t PIN_ADC_SWR_REV   = 35; /**< Kit B Reflected RF voltage     */
///@}

// ============================================================================
// SECTION 2: RADIO DATA TYPES, BAND PLAN & CONSTANTS
// ============================================================================

/**
 * @brief Supported operating modes for the Novis Hexa-SDR.
 */
enum RadioMode : uint8_t {
  MODE_CW  = 0, /**< Continuous Wave (Morse Code)                             */
  MODE_LSB = 1, /**< Lower Sideband (standard voice mode on 80m & 40m)        */
  MODE_USB = 2  /**< Upper Sideband (standard voice mode on 20m, 17m, 15m,12m)*/
};

/**
 * @brief Auto-detected CW key hardware type on the right-wall 3.5mm TRS jack.
 */
enum KeyerType : uint8_t {
  KEYER_STRAIGHT = 0, /**< Mono TS plug detected (Ring shorted to GND at boot)*/
  KEYER_IAMBIC   = 1  /**< Stereo TRS plug detected (Dual-lever paddles)      */
};

/**
 * @brief Configuration descriptor for one HF amateur radio band.
 */
struct BandConfig {
  const char* name;         /**< Human-readable band label (e.g. "40m")       */
  uint32_t    minFreqHz;    /**< Lower band edge in Hertz                     */
  uint32_t    maxFreqHz;    /**< Upper band edge in Hertz                     */
  uint32_t    defaultFreqHz;/**< Friendly startup frequency in Hertz          */
  RadioMode   defaultMode;  /**< Standard sideband (LSB < 10 MHz, USB >= 10)  */
  uint8_t     relayPin;     /**< GPIO driving this band's Omron G5V-2-DC5     */
};

/**
 * @brief Locked v2.0 6-Band HF table (80m replaces 10m with zero extra relays).
 */
constexpr uint8_t NUM_BANDS = 6;
const BandConfig BANDS[NUM_BANDS] = {
  { "80m",  3500000UL,  4000000UL,  3573000UL, MODE_LSB, PIN_RELAY_80M },
  { "40m",  7000000UL,  7300000UL,  7074000UL, MODE_LSB, PIN_RELAY_40M },
  { "20m", 14000000UL, 14350000UL, 14074000UL, MODE_USB, PIN_RELAY_20M },
  { "17m", 18068000UL, 18168000UL, 18100000UL, MODE_USB, PIN_RELAY_17M },
  { "15m", 21000000UL, 21450000UL, 21074000UL, MODE_USB, PIN_RELAY_15M },
  { "12m", 24890000UL, 24990000UL, 24915000UL, MODE_USB, PIN_RELAY_12M }
};

/** @brief Selectable VFO tuning steps in Hertz (cycled by the STEP button). */
constexpr uint32_t STEP_TABLE[] = { 10, 100, 500, 1000, 5000, 10000 };
constexpr uint8_t  NUM_STEPS    = sizeof(STEP_TABLE) / sizeof(STEP_TABLE[0]);

/** @brief Selectable Class-E PA transmit power presets in Watts (0.1W - 10W).*/
constexpr float    POWER_TABLE[] = { 0.1f, 0.5f, 1.0f, 2.5f, 5.0f, 10.0f };
constexpr uint8_t  NUM_POWERS    = sizeof(POWER_TABLE) / sizeof(POWER_TABLE[0]);

/** @brief Safety & CW timing constants. */
constexpr float    SWR_PROTECT_LIMIT = 3.0f;  /**< Fold back PA if SWR > 3:1  */
constexpr uint16_t CW_SIDETONE_HZ    = 700;   /**< Pleasant 700 Hz Morse tone */
constexpr uint16_t CW_BREAKIN_MS     = 450;   /**< Semi-break-in TX hang time */
constexpr uint16_t SPECTRUM_BINS     = 120;   /**< Horizontal spectrum bars   */

// ============================================================================
// SECTION 3: GLOBAL HARDWARE OBJECTS & LIVE TRANSCEIVER STATE
// ============================================================================
TFT_eSPI     tft;                       /**< 4.0" 320x480 ST7796S display     */
Si5351       si5351;                    /**< Socketed I2C clock synthesizer   */
ESP32Encoder vfoEncoder;                /**< Bourns quadrature VFO encoder    */

/**
 * @brief Holds the entire live operating state of the radio in one clean place.
 */
struct RadioState {
  uint8_t   bandIndex     = 1;          /**< Startup on 40m (index 1)         */
  uint32_t  freqHz        = 7074000UL;  /**< Current VFO frequency in Hz      */
  RadioMode mode          = MODE_LSB;   /**< Active operating mode            */
  uint8_t   stepIndex     = 3;          /**< Startup tuning step: 1000 Hz     */
  uint8_t   powerIndex    = 2;          /**< Startup TX power: 1.0 W (safe!)  */
  KeyerType keyerType     = KEYER_IAMBIC; /**< Auto-detected at power-on      */
  uint8_t   cwWpm         = 18;         /**< Iambic keyer speed in WPM        */
  bool      isTransmitting = false;     /**< True while actively keying TX    */
  bool      swrFoldback   = false;      /**< True if high-SWR alarm triggered */
  float     fwdWatts      = 0.0f;       /**< Measured forward RF power (W)    */
  float     refWatts      = 0.0f;       /**< Measured reflected RF power (W)  */
  float     swr           = 1.0f;       /**< Calculated Standing Wave Ratio   */
  uint8_t   sMeterLevel   = 0;          /**< Receive signal strength (0..9+)  */
  int64_t   lastEncCount  = 0;          /**< Previous encoder tick count      */
  uint32_t  lastCwKeyMs   = 0;          /**< Timestamp for CW break-in hang   */
  uint32_t  lastUiMs      = 0;          /**< Timestamp for throttled UI draw  */
  bool      uiDirty       = true;       /**< Forces full header redraw        */
} radio;

/** @brief Rolling spectrum buffer for the live waterfall display. */
uint8_t spectrumBins[SPECTRUM_BINS];
uint16_t waterfallRowY = 216;           /**< Current vertical waterfall line  */

// ============================================================================
// SECTION 4: HARDWARE CONTROL FUNCTIONS (RELAYS, SI5351A, CLASS-E PA)
// ============================================================================

/**
 * @brief   Energizes the Omron G5V-2-DC5 relay for the chosen band.
 * @details Uses break-before-make switching: turns ALL six PN2222A relay
 *          drivers OFF first, pauses 5 ms so mechanical contacts settle, and
 *          then turns ON only the selected band's relay. This prevents two
 *          filters from ever being shorted together!
 * @param   bandIdx Index into the BANDS[] array (0 = 80m .. 5 = 12m).
 * @return  void
 */
void selectBandRelay(uint8_t bandIdx) {
  if (bandIdx >= NUM_BANDS) {
    return;
  }

  // Step 1: De-energize all 6 relays (break-before-make safety)
  for (uint8_t i = 0; i < NUM_BANDS; ++i) {
    digitalWrite(BANDS[i].relayPin, LOW);
  }
  delay(5);

  // Step 2: Energize only the requested band's Omron G5V-2-DC5 relay
  digitalWrite(BANDS[bandIdx].relayPin, HIGH);
}

/**
 * @brief   Programs the Si5351A clock synthesizer for RX (4x LO) or TX (1x).
 * @details Why 4x on Receive?
 *          Our Kit D Tayloe quadrature mixer uses a CD74AC74E dual flip-flop
 *          to divide the clock by 4 into four exact 90-degree phase steps
 *          (0, 90, 180, 270 deg). So to listen at 7.074 MHz, CLK0 outputs
 *          28.296 MHz! On Transmit, CLK1 drives the CD74ACT08E + IRF510
 *          Class-E PA directly at 1x the operating frequency.
 * @param   freqHz Target operating frequency in Hertz.
 * @param   txMode True to enable TX clock (CLK1), false for RX 4x LO (CLK0).
 * @return  void
 */
void updateSi5351Frequency(uint32_t freqHz, bool txMode) {
  // Etherkit Si5351 library expects frequencies in hundredths of a Hertz (0.01 Hz)
  uint64_t rxClockCentiHz = static_cast<uint64_t>(freqHz) * 4ULL * 100ULL;
  uint64_t txClockCentiHz = static_cast<uint64_t>(freqHz) * 100ULL;

  if (txMode) {
    si5351.output_enable(SI5351_CLK0, 0);
    si5351.set_freq(txClockCentiHz, SI5351_CLK1);
    si5351.output_enable(SI5351_CLK1, 1);
  } else {
    si5351.output_enable(SI5351_CLK1, 0);
    si5351.set_freq(rxClockCentiHz, SI5351_CLK0);
    si5351.output_enable(SI5351_CLK0, 1);
  }
}

/**
 * @brief   Sets the Class-E PA output power level via PWM drain/envelope drive.
 * @details Maps the chosen power preset (0.1 W to 10.0 W) into an 8-bit PWM
 *          duty cycle on PIN_PA_PWM. If high-SWR protection has tripped, power
 *          is automatically capped to 0.5 W to protect the IRF510 MOSFET!
 * @param   watts Desired transmit power in Watts (0.1 to 10.0).
 * @return  void
 */
void setPaPowerWatts(float watts) {
  float safeWatts = radio.swrFoldback ? min(watts, 0.5f) : watts;
  safeWatts = constrain(safeWatts, 0.1f, 10.0f);

  // Class-E output power scales roughly with supply voltage squared (P ~ V^2),
  // so we take the square root to make the PWM control feel linear.
  float normalized = sqrtf(safeWatts / 10.0f);
  uint8_t duty = static_cast<uint8_t>(constrain(normalized * 255.0f, 20.0f, 255.0f));
  analogWrite(PIN_PA_PWM, duty);
}

/**
 * @brief   Safely switches the radio between Receive (RX) and Transmit (TX).
 * @details Sequence on TX entry:
 *          1. Switch T/R relay & mute RX front-end (PIN_TX_EN HIGH).
 *          2. Wait 4 ms for relay contacts to settle so we never hot-switch RF.
 *          3. Apply Class-E PA power level and enable Si5351A CLK1.
 *          Sequence on RX return reverses the order cleanly.
 * @param   enableTx True to enter Transmit mode, false to return to Receive.
 * @return  void
 */
void setTransmitState(bool enableTx) {
  if (enableTx == radio.isTransmitting) {
    return;
  }

  radio.isTransmitting = enableTx;

  if (enableTx) {
    digitalWrite(PIN_TX_EN, HIGH);
    delay(4);
    setPaPowerWatts(POWER_TABLE[radio.powerIndex]);
    updateSi5351Frequency(radio.freqHz, true);
    if (radio.mode == MODE_CW) {
      tone(PIN_SIDETONE, CW_SIDETONE_HZ);
    }
  } else {
    noTone(PIN_SIDETONE);
    analogWrite(PIN_PA_PWM, 0);
    updateSi5351Frequency(radio.freqHz, false);
    delay(4);
    digitalWrite(PIN_TX_EN, LOW);
    radio.fwdWatts = 0.0f;
    radio.refWatts = 0.0f;
  }

  radio.uiDirty = true;
}

/**
 * @brief   Changes the active HF band, updates relays, default mode, and VFO.
 * @param   newBandIdx Target band index (0 = 80m .. 5 = 12m).
 * @return  void
 */
void switchBand(uint8_t newBandIdx) {
  if (radio.isTransmitting) {
    setTransmitState(false);
  }
  radio.bandIndex   = newBandIdx % NUM_BANDS;
  radio.freqHz      = BANDS[radio.bandIndex].defaultFreqHz;
  radio.mode        = BANDS[radio.bandIndex].defaultMode;
  radio.swrFoldback = false;

  selectBandRelay(radio.bandIndex);
  updateSi5351Frequency(radio.freqHz, false);
  radio.uiDirty = true;
}

// ============================================================================
// SECTION 5: BOOT-TIME CW KEYER AUTO-DETECTION & KEYING ENGINE
// ============================================================================

/**
 * @brief   Detects whether a Straight Key (TS) or Iambic Paddles (TRS) is plugged in.
 * @details How does this clever trick work?
 *          On our right-wall 3.5mm TRS Keyer jack, Tip = GPIO 8 and Ring = GPIO 9
 *          (both configured with internal pull-up resistors).
 *          - When you plug in a **mono TS Straight Key**, its long ground sleeve
 *            physically shorts the jack's Ring contact (GPIO 9) straight to GND!
 *            Reading LOW on GPIO 9 at boot tells us: "Straight Key Mode!"
 *          - When you plug in **stereo TRS Iambic Paddles** (or nothing at all),
 *            GPIO 9 stays HIGH at boot, so we enable Iambic Paddle Mode!
 * @return  KeyerType Detected keyer hardware (KEYER_STRAIGHT or KEYER_IAMBIC).
 */
KeyerType detectKeyerAtBoot() {
  pinMode(PIN_KEY_DOT_TIP, INPUT_PULLUP);
  pinMode(PIN_KEY_DASH_RING, INPUT_PULLUP);
  delay(20); // Allow pull-up resistors to charge cable capacitance

  if (digitalRead(PIN_KEY_DASH_RING) == LOW) {
    return KEYER_STRAIGHT;
  }
  return KEYER_IAMBIC;
}

/**
 * @brief   Sends a single timed Morse code element (Dit or Dah) in Iambic mode.
 * @details Standard PARIS Morse timing defines one Dit duration as
 *          `1200 / WPM` milliseconds, a Dah as 3× Dit, and the inter-element
 *          space as 1× Dit.
 * @param   isDash True to transmit a Dah (3 units), false for a Dit (1 unit).
 * @return  void
 */
void sendIambicElement(bool isDash) {
  uint32_t ditMs = 1200UL / radio.cwWpm;
  uint32_t elementMs = isDash ? (ditMs * 3UL) : ditMs;

  setTransmitState(true);
  delay(elementMs);

  // Drop carrier between elements while keeping T/R hang timer alive
  noTone(PIN_SIDETONE);
  si5351.output_enable(SI5351_CLK1, 0);
  delay(ditMs);
  radio.lastCwKeyMs = millis();
}

/**
 * @brief   Polls the CW keyer jack and hand-mic PTT switch every main loop.
 * @return  void
 */
void handleKeyerAndPtt() {
  // 1. Hand Mic PTT (active-low on GX16-4) works in LSB / USB voice modes
  if (radio.mode == MODE_LSB || radio.mode == MODE_USB) {
    bool pttPressed = (digitalRead(PIN_PTT_IN) == LOW);
    setTransmitState(pttPressed);
    return;
  }

  // 2. CW Mode: Straight Key vs. Iambic Paddles
  bool dotPressed  = (digitalRead(PIN_KEY_DOT_TIP) == LOW);
  bool dashPressed = (digitalRead(PIN_KEY_DASH_RING) == LOW);

  if (radio.keyerType == KEYER_STRAIGHT) {
    if (dotPressed) {
      setTransmitState(true);
      si5351.output_enable(SI5351_CLK1, 1);
      tone(PIN_SIDETONE, CW_SIDETONE_HZ);
      radio.lastCwKeyMs = millis();
    } else if (radio.isTransmitting) {
      noTone(PIN_SIDETONE);
      si5351.output_enable(SI5351_CLK1, 0);
      if (millis() - radio.lastCwKeyMs > CW_BREAKIN_MS) {
        setTransmitState(false);
      }
    }
  } else {
    // Stereo TRS Iambic Paddles
    if (dotPressed) {
      sendIambicElement(false);
    } else if (dashPressed) {
      sendIambicElement(true);
    } else if (radio.isTransmitting && (millis() - radio.lastCwKeyMs > CW_BREAKIN_MS)) {
      setTransmitState(false);
    }
  }
}

// ============================================================================
// SECTION 6: KIT B SWR / RF POWER BRIDGE & BASEBAND I/Q SAMPLING
// ============================================================================

/**
 * @brief   Reads Forward and Reflected voltages from the FT37-43 SWR bridge.
 * @details Samples GPIO 34 (Forward) and GPIO 35 (Reflected), converts ADC
 *          millivolts into calibrated Watts (0–10 W), and computes the
 *          Standing Wave Ratio using:
 *          `SWR = (Vf + Vr) / (Vf - Vr)`
 *          Triggers protective PA foldback if SWR exceeds 3.0:1.
 * @return  void
 */
void updateSwrTelemetry() {
  if (!radio.isTransmitting) {
    return;
  }

  float vFwd = analogReadMilliVolts(PIN_ADC_SWR_FWD) / 1000.0f;
  float vRev = analogReadMilliVolts(PIN_ADC_SWR_REV) / 1000.0f;

  // Calibrated scaling: 3.0 V at the 10k trimpot wiper corresponds to 10.0 W
  constexpr float WATTS_PER_VOLT_SQ = 10.0f / (3.0f * 3.0f);
  radio.fwdWatts = vFwd * vFwd * WATTS_PER_VOLT_SQ;
  radio.refWatts = vRev * vRev * WATTS_PER_VOLT_SQ;

  if (vFwd > 0.15f) {
    float denom = max(vFwd - vRev, 0.05f);
    radio.swr = constrain((vFwd + vRev) / denom, 1.0f, 9.9f);

    if (radio.swr > SWR_PROTECT_LIMIT && !radio.swrFoldback) {
      radio.swrFoldback = true;
      setPaPowerWatts(0.5f);
      radio.uiDirty = true;
    }
  } else {
    radio.swr = 1.0f;
  }
}

/**
 * @brief   Samples the LM358AP I/Q baseband pre-amp to update the S-meter and spectrum.
 * @details The LM358AP biases both I and Q channels around a 1.65 V virtual
 *          ground (~2048 on a 12-bit ADC). Measuring the AC magnitude around
 *          that midpoint gives us a fast, responsive signal-strength meter and
 *          live spectrum trace!
 * @return  void
 */
void sampleBasebandSpectrum() {
  if (radio.isTransmitting) {
    return;
  }

  uint32_t energySum = 0;
  for (uint16_t i = 0; i < SPECTRUM_BINS; ++i) {
    int32_t iVal = analogRead(PIN_ADC_I) - 2048;
    int32_t qVal = analogRead(PIN_ADC_Q) - 2048;
    uint32_t mag = static_cast<uint32_t>(sqrtf(static_cast<float>(iVal * iVal + qVal * qVal)));
    uint8_t scaled = static_cast<uint8_t>(constrain(mag / 24U, 2U, 62U));

    // Smooth with previous bin so the display looks silky instead of jittery
    spectrumBins[i] = static_cast<uint8_t>((spectrumBins[i] * 3U + scaled) / 4U);
    energySum += mag;
  }

  uint32_t avgMag = energySum / SPECTRUM_BINS;
  radio.sMeterLevel = static_cast<uint8_t>(constrain(avgMag / 140U, 0U, 12U));
}

// ============================================================================
// SECTION 7: FRONT-PANEL CONTROLS (BOURNS ENCODER & 6 TACTILE BUTTONS)
// ============================================================================

/**
 * @brief   Reads the Bourns rotary encoder and updates the VFO frequency.
 * @details Clamps the tuned frequency cleanly inside the active amateur band's
 *          legal edges so beginners never accidentally wander out of band!
 * @return  void
 */
void handleRotaryEncoder() {
  int64_t currentCount = vfoEncoder.getCount() / 2; // 2 edges per physical detent
  int64_t delta = currentCount - radio.lastEncCount;
  if (delta == 0) {
    return;
  }
  radio.lastEncCount = currentCount;

  int64_t nextFreq = static_cast<int64_t>(radio.freqHz) +
                     (delta * static_cast<int64_t>(STEP_TABLE[radio.stepIndex]));

  const BandConfig& b = BANDS[radio.bandIndex];
  nextFreq = constrain(nextFreq, static_cast<int64_t>(b.minFreqHz),
                                 static_cast<int64_t>(b.maxFreqHz));

  if (static_cast<uint32_t>(nextFreq) != radio.freqHz) {
    radio.freqHz = static_cast<uint32_t>(nextFreq);
    updateSi5351Frequency(radio.freqHz, radio.isTransmitting);
    radio.uiDirty = true;
  }
}

/**
 * @brief   Simple debounced edge detector for the 6 front-panel buttons.
 * @param   pin GPIO number of the active-low tactile switch.
 * @return  bool True once per physical button press.
 */
bool buttonPressed(uint8_t pin) {
  if (digitalRead(pin) == LOW) {
    delay(25);
    if (digitalRead(pin) == LOW) {
      while (digitalRead(pin) == LOW) {
        delay(5);
      }
      return true;
    }
  }
  return false;
}

/**
 * @brief   Polls all 6 front tactile buttons plus the encoder push-switch.
 * @return  void
 */
void handleFrontButtons() {
  if (buttonPressed(PIN_BTN_BAND_UP)) {
    switchBand((radio.bandIndex + 1) % NUM_BANDS);
  } else if (buttonPressed(PIN_BTN_BAND_DN)) {
    switchBand((radio.bandIndex + NUM_BANDS - 1) % NUM_BANDS);
  } else if (buttonPressed(PIN_BTN_MODE)) {
    radio.mode = static_cast<RadioMode>((radio.mode + 1) % 3);
    radio.uiDirty = true;
  } else if (buttonPressed(PIN_BTN_STEP) || buttonPressed(PIN_ENC_SW)) {
    radio.stepIndex = (radio.stepIndex + 1) % NUM_STEPS;
    radio.uiDirty = true;
  } else if (buttonPressed(PIN_BTN_PWR)) {
    radio.powerIndex = (radio.powerIndex + 1) % NUM_POWERS;
    radio.swrFoldback = false;
    radio.uiDirty = true;
  } else if (buttonPressed(PIN_BTN_MENU)) {
    // Cycle friendly CW speed presets: 12 -> 15 -> 18 -> 22 -> 25 WPM
    radio.cwWpm = (radio.cwWpm >= 25) ? 12 : (radio.cwWpm + 3);
    radio.uiDirty = true;
  }
}

// ============================================================================
// SECTION 8: 4.0" ST7796S (480x320) GRAPHICAL USER INTERFACE
// ============================================================================

/**
 * @brief   Converts a mode enum into a short 3-letter badge string.
 * @param   m RadioMode enumeration value.
 * @return  const char* Human-readable mode label ("CW ", "LSB", or "USB").
 */
const char* modeToString(RadioMode m) {
  switch (m) {
    case MODE_CW:  return "CW ";
    case MODE_LSB: return "LSB";
    case MODE_USB: return "USB";
    default:       return "---";
  }
}

/**
 * @brief   Maps a signal bin amplitude (0..62) to a heat-map RGB565 color.
 * @param   amp Normalized amplitude (0 = quiet dark blue, 62 = bright yellow).
 * @return  uint16_t 16-bit RGB565 pixel color for the ST7796S waterfall.
 */
uint16_t amplitudeToWaterfallColor(uint8_t amp) {
  if (amp < 15) return tft.color565(8, 20, 60 + amp * 8);
  if (amp < 35) return tft.color565(0, (amp - 15) * 12, 180);
  if (amp < 50) return tft.color565((amp - 35) * 16, 230, 120 - (amp - 35) * 8);
  return tft.color565(255, 220, 40);
}

/**
 * @brief   Draws the top status header, VFO frequency dial, and telemetry bar.
 * @return  void
 */
void drawHeaderAndDial() {
  // Top banner bar
  tft.fillRect(0, 0, 480, 30, radio.isTransmitting ? TFT_RED : tft.color565(15, 23, 42));
  tft.setTextColor(TFT_WHITE, radio.isTransmitting ? TFT_RED : tft.color565(15, 23, 42));
  tft.setTextFont(2);
  tft.setCursor(10, 7);
  tft.print("NOVIS HEXA-SDR v2.0  |  KD8UFZ");

  tft.setCursor(325, 7);
  tft.printf("KEY:%s %uWPM",
             (radio.keyerType == KEYER_STRAIGHT) ? "STR" : "IAMB",
             radio.cwWpm);

  // Main VFO Frequency Readout (MM.KKK.HH)
  tft.fillRect(0, 31, 480, 76, TFT_BLACK);
  uint32_t mhz = radio.freqHz / 1000000UL;
  uint32_t khz = (radio.freqHz % 1000000UL) / 1000UL;
  uint32_t hz  = (radio.freqHz % 1000UL) / 10UL;

  char freqBuf[20];
  snprintf(freqBuf, sizeof(freqBuf), "%02lu.%03lu.%02lu", mhz, khz, hz);
  tft.setTextColor(radio.isTransmitting ? TFT_ORANGE : TFT_CYAN, TFT_BLACK);
  tft.setTextFont(7);
  tft.setCursor(14, 42);
  tft.print(freqBuf);

  // Band, Mode, Step & Power Badges on the right side
  tft.setTextFont(2);
  tft.fillRoundRect(306, 38, 76, 26, 4, tft.color565(30, 58, 138));
  tft.setTextColor(TFT_WHITE);
  tft.setCursor(316, 43);
  tft.printf("%s %s", BANDS[radio.bandIndex].name, modeToString(radio.mode));

  tft.fillRoundRect(390, 38, 80, 26, 4, tft.color565(20, 83, 45));
  tft.setCursor(398, 43);
  tft.printf("%.1fW", POWER_TABLE[radio.powerIndex]);

  tft.fillRoundRect(306, 70, 164, 26, 4, tft.color565(30, 41, 59));
  tft.setTextColor(TFT_LIGHTGREY);
  tft.setCursor(314, 75);
  tft.printf("STEP: %lu Hz", STEP_TABLE[radio.stepIndex]);

  // Meter Bar (S-Meter in RX, Power + SWR in TX)
  tft.fillRect(0, 108, 480, 28, tft.color565(15, 23, 42));
  tft.setTextFont(2);
  tft.setCursor(10, 114);
  if (radio.isTransmitting) {
    tft.setTextColor(radio.swrFoldback ? TFT_RED : TFT_YELLOW);
    tft.printf("TX: %.1fW  REF: %.1fW  SWR: %.1f:1 %s",
               radio.fwdWatts, radio.refWatts, radio.swr,
               radio.swrFoldback ? "[HIGH SWR!]" : "[OK]");
  } else {
    tft.setTextColor(TFT_GREEN);
    tft.print("S-METER: ");
    for (uint8_t s = 0; s < 12; ++s) {
      uint16_t col = (s < radio.sMeterLevel)
                         ? ((s < 9) ? TFT_GREEN : TFT_RED)
                         : tft.color565(51, 65, 85);
      tft.fillRect(92 + s * 22, 114, 18, 14, col);
    }
  }

  radio.uiDirty = false;
}

/**
 * @brief   Draws the live RF spectrum scope and scrolling waterfall rows.
 * @return  void
 */
void drawSpectrumAndWaterfall() {
  // 1. Live Spectrum Scope (Y = 140 .. 206)
  tft.fillRect(0, 140, 480, 68, TFT_BLACK);
  for (uint16_t i = 0; i < SPECTRUM_BINS; ++i) {
    uint16_t x = i * 4;
    uint8_t h = spectrumBins[i];
    tft.fillRect(x, 206 - h, 3, h, TFT_CYAN);
  }
  // Center tuning reticle
  tft.drawFastVLine(240, 140, 68, TFT_RED);

  // 2. Waterfall Row (Y = 212 .. 316, wraps cleanly)
  for (uint16_t i = 0; i < SPECTRUM_BINS; ++i) {
    uint16_t col = amplitudeToWaterfallColor(spectrumBins[i]);
    tft.fillRect(i * 4, waterfallRowY, 4, 2, col);
  }
  waterfallRowY += 2;
  if (waterfallRowY >= 316) {
    waterfallRowY = 212;
  }
}

// ============================================================================
// SECTION 9: ARDUINO SETUP & MAIN LOOP
// ============================================================================

/**
 * @brief   One-time hardware initialization at power-on.
 * @details Brings up the ST7796S display, detects Straight Key vs. Iambic
 *          Paddles, configures all 6 band relays, initializes the Si5351A
 *          clock synthesizer, and tunes to 40m (7.074 MHz LSB).
 * @return  void
 */
void setup() {
  Serial.begin(115200);

  // 1. Safe initial states for TX & all 6 band relays
  pinMode(PIN_TX_EN, OUTPUT);
  digitalWrite(PIN_TX_EN, LOW);
  pinMode(PIN_PA_PWM, OUTPUT);
  analogWrite(PIN_PA_PWM, 0);
  pinMode(PIN_SIDETONE, OUTPUT);

  for (uint8_t i = 0; i < NUM_BANDS; ++i) {
    pinMode(BANDS[i].relayPin, OUTPUT);
    digitalWrite(BANDS[i].relayPin, LOW);
  }

  // 2. Front-panel inputs & PTT
  pinMode(PIN_BTN_BAND_UP, INPUT_PULLUP);
  pinMode(PIN_BTN_BAND_DN, INPUT_PULLUP);
  pinMode(PIN_BTN_MODE,    INPUT_PULLUP);
  pinMode(PIN_BTN_STEP,    INPUT_PULLUP);
  pinMode(PIN_BTN_PWR,     INPUT_PULLUP);
  pinMode(PIN_BTN_MENU,    INPUT_PULLUP);
  pinMode(PIN_ENC_SW,      INPUT_PULLUP);
  pinMode(PIN_PTT_IN,      INPUT_PULLUP);

  // 3. Auto-detect Straight Key (mono TS) vs. Iambic Paddles (stereo TRS)
  radio.keyerType = detectKeyerAtBoot();

  // 4. Configure 12-bit ADC resolution for I/Q and SWR bridge
  analogReadResolution(12);

  // 5. Initialize Bourns quadrature rotary encoder
  ESP32Encoder::useInternalWeakPullResistors = puType::up;
  vfoEncoder.attachHalfQuad(PIN_ENC_A, PIN_ENC_B);
  vfoEncoder.setCount(0);

  // 6. Initialize 4.0" 320x480 ST7796S SPI LCD in landscape (480x320)
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  // Friendly startup splash banner
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextFont(4);
  tft.setCursor(70, 110);
  tft.println("NOVIS HEXA-SDR v2.0");
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextFont(2);
  tft.setCursor(110, 150);
  tft.println("Designed by John Steven Durham (KD8UFZ)");
  tft.setCursor(135, 178);
  tft.printf("Keyer Detected: %s",
             (radio.keyerType == KEYER_STRAIGHT) ? "STRAIGHT KEY (TS)" : "IAMBIC PADDLES (TRS)");
  delay(1200);
  tft.fillScreen(TFT_BLACK);

  // 7. Initialize I2C & socketed Si5351A clock synthesizer
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  si5351.init(SI5351_CRYSTAL_LOAD_8PF, 0, 0);
  si5351.drive_strength(SI5351_CLK0, SI5351_DRIVE_8MA);
  si5351.drive_strength(SI5351_CLK1, SI5351_DRIVE_8MA);

  // 8. Select startup band (40m — 7.074 MHz LSB)
  switchBand(1);
}

/**
 * @brief   Continuous main transceiver loop (~20 Hz UI refresh, instant keying).
 * @return  void
 */
void loop() {
  handleKeyerAndPtt();
  handleRotaryEncoder();
  handleFrontButtons();

  uint32_t now = millis();
  if (now - radio.lastUiMs >= 50UL) {
    radio.lastUiMs = now;
    if (radio.isTransmitting) {
      updateSwrTelemetry();
      radio.uiDirty = true;
    } else {
      sampleBasebandSpectrum();
      drawSpectrumAndWaterfall();
    }
    if (radio.uiDirty || !radio.isTransmitting) {
      drawHeaderAndDial();
    }
  }
}
