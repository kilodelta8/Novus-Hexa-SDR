/**
 * ============================================================================
 * @file        novis_hexa_sdr.ino
 * @brief       Complete ESP32-S3 transceiver firmware for Novis Hexa-SDR (v2.1).
 * @details     Controls the 6-band (80m, 40m, 20m, 17m, 15m, 12m) CW, SSB, and
 *              EXT-DATA Software-Defined Radio transceiver designed by
 *              John Durham (KD8UFZ).
 *
 *              Key v2.1 Features:
 *              - Top-of-Screen 500 Hz Goertzel CW Decoder Strip (Y = 26..52,
 *                full 480 px width) locked to 500.0 Hz (fs = 10000.0 Hz, N = 100).
 *              - Zero-Cost ($0.00) USB-CDC Serial CAT Engine (115200 baud)
 *                supporting Kenwood/Elecraft ASCII commands (FA, MD, TX, RX,
 *                IF, ID, AE) plus hardware RTS (PTT) & DTR (CW) line polling
 *                for aegis-hf, KiloCW, WSJT-X, JS8Call, and FLRIG.
 *              - Dedicated Aegis-HF / External Data Mode (EXT-DATA) that
 *                bypasses mic compression, flattens RX filtering, and lights
 *                up the live [CAT: AEGIS-HF] status badge on the 4.0" LCD.
 *              - Boot-time auto-detection of mono TS Straight Key vs. stereo
 *                TRS Iambic Paddles on GPIO 8 (Tip) and GPIO 9 (Ring).
 *              - 0.1 W - 10.0 W IRF510 Class-E PA with FT37-43 SWR/Power
 *                telemetry (GPIO 34/35) and automatic SWR > 3.0:1 foldback.
 *
 * @author      John Durham (KD8UFZ)
 * @version     2.1
 * ============================================================================
 */

#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include <math.h>
#include <TFT_eSPI.h>
#include <si5351.h>
#include <ESP32Encoder.h>

// ============================================================================
// SECTION 1: HARDWARE PIN DEFINITIONS (ESP32-S3-DevKitC-1-N8R2)
// Every pin below matches the copper traces on the Unified Main PCB.
// Display SPI pins live in firmware/User_Setup.h.
// ============================================================================

/** @name I2C Bus (Socketed Si5351A Clock Synthesizer) */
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
constexpr uint8_t PIN_BTN_DATA      = 40; /**< Toggle Aegis-HF EXT-DATA mode  */
///@}

/** @name Right-Wall 3.5mm TRS CW Keyer Jack (Boot Auto-Detect TS vs TRS) */
///@{
constexpr uint8_t PIN_KEY_DOT_TIP   = 8;  /**< TRS Tip: Straight Key or Dit   */
constexpr uint8_t PIN_KEY_DASH_RING = 9;  /**< TRS Ring: GND on TS, Dah on TRS*/
///@}

/** @name Transmit, Hand Mic PTT, Class-E PA & 500 Hz CW Sidetone */
///@{
constexpr uint8_t PIN_PTT_IN        = 41; /**< GX16-4 Hand Mic PTT (Low=TX)   */
constexpr uint8_t PIN_TX_EN         = 42; /**< HIGH activates T/R relay & PA  */
constexpr uint8_t PIN_PA_PWM        = 45; /**< PWM drive for 0.1W-10W PA bias */
constexpr uint8_t PIN_SIDETONE      = 46; /**< 500 Hz CW sidetone to LM386N-1 */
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
constexpr uint8_t PIN_ADC_MIC       = 3;  /**< Hand mic audio input           */
constexpr uint8_t PIN_ADC_SWR_FWD   = 34; /**< Kit B Forward RF voltage       */
constexpr uint8_t PIN_ADC_SWR_REV   = 35; /**< Kit B Reflected RF voltage     */
///@}

// ============================================================================
// SECTION 2: GOERTZEL 500 Hz CW DECODER, BAND PLAN & RADIO CONSTANTS
// ============================================================================

/**
 * @name Locked 500 Hz Goertzel DSP Parameters
 * Why 500.0 Hz with fs = 10000.0 Hz and N = 100?
 * k = (N * f_target) / fs = (100 * 500) / 10000 = 5.000 (an exact integer!).
 * That means our 10 ms Goertzel window lands dead-center on a single frequency
 * bin with zero spectral leakage and crisp rejection of nearby stations!
 */
///@{
constexpr float    TARGET_FREQUENCY   = 500.0f;   /**< Locked CW tone (500 Hz) */
constexpr float    SAMPLING_FREQUENCY = 10000.0f; /**< 10 kHz ADC sample rate  */
constexpr uint16_t GOERTZEL_N         = 100;      /**< 10 ms block (100 samps) */
constexpr uint16_t CW_BANNER_MAX_COLS = 36;       /**< Visible chars on banner */
///@}

/** @brief Operating modes supported by the Novis Hexa-SDR v2.1. */
enum RadioMode : uint8_t {
  MODE_CW  = 0, /**< Continuous Wave (Morse Code, 500 Hz pitch)               */
  MODE_LSB = 1, /**< Lower Sideband (80m & 40m default)                       */
  MODE_USB = 2  /**< Upper Sideband (20m, 17m, 15m, 12m default)              */
};

/** @brief Boot-time auto-detected CW key hardware on the 3.5mm TRS jack. */
enum KeyerType : uint8_t {
  KEYER_STRAIGHT = 0, /**< Mono TS plug (Ring GPIO 9 shorted to GND at boot)  */
  KEYER_IAMBIC   = 1  /**< Stereo TRS dual-lever paddles                      */
};

/** @brief Configuration descriptor for one HF amateur radio band. */
struct BandConfig {
  const char* name;          /**< Band label ("80m" .. "12m")                 */
  uint32_t    minFreqHz;     /**< Lower legal band edge in Hz                 */
  uint32_t    maxFreqHz;     /**< Upper legal band edge in Hz                 */
  uint32_t    defaultFreqHz; /**< Friendly startup frequency in Hz            */
  RadioMode   defaultMode;   /**< Standard sideband (LSB < 10 MHz, USB >= 10) */
  uint8_t     relayPin;      /**< GPIO driving this band's Omron G5V-2-DC5    */
};

/** @brief Locked v2.1 6-Band HF table (80m replaces 10m on 6 relays). */
constexpr uint8_t NUM_BANDS = 6;
const BandConfig BANDS[NUM_BANDS] = {
  { "80m",  3500000UL,  4000000UL,  3573000UL, MODE_LSB, PIN_RELAY_80M },
  { "40m",  7000000UL,  7300000UL,  7074000UL, MODE_LSB, PIN_RELAY_40M },
  { "20m", 14000000UL, 14350000UL, 14074000UL, MODE_USB, PIN_RELAY_20M },
  { "17m", 18068000UL, 18168000UL, 18100000UL, MODE_USB, PIN_RELAY_17M },
  { "15m", 21000000UL, 21450000UL, 21074000UL, MODE_USB, PIN_RELAY_15M },
  { "12m", 24890000UL, 24990000UL, 24915000UL, MODE_USB, PIN_RELAY_12M }
};

/** @brief Selectable VFO tuning steps in Hz. */
constexpr uint32_t STEP_TABLE[]  = { 10, 100, 500, 1000, 5000, 10000 };
constexpr uint8_t  NUM_STEPS     = sizeof(STEP_TABLE) / sizeof(STEP_TABLE[0]);

/** @brief Selectable Class-E PA transmit power presets in Watts (0.1W-10W). */
constexpr float    POWER_TABLE[] = { 0.1f, 0.5f, 1.0f, 2.5f, 5.0f, 10.0f };
constexpr uint8_t  NUM_POWERS    = sizeof(POWER_TABLE) / sizeof(POWER_TABLE[0]);

/** @brief Safety, CW sidetone, CAT timeout, and spectrum constants. */
constexpr float    SWR_PROTECT_LIMIT = 3.0f;    /**< Fold back PA if SWR>3:1  */
constexpr uint16_t CW_SIDETONE_HZ    = 500;     /**< Matches 500 Hz Goertzel! */
constexpr uint16_t CW_BREAKIN_MS     = 450;     /**< Semi-break-in hang (ms)  */
constexpr uint32_t CAT_ACTIVE_MS     = 8000UL;  /**< Show CAT badge timeout   */
constexpr uint16_t SPECTRUM_BINS     = 120;     /**< Horizontal scope bars    */

// ============================================================================
// SECTION 3: GLOBAL HARDWARE OBJECTS & LIVE TRANSCEIVER STATE
// ============================================================================
TFT_eSPI     tft;                       /**< 4.0" 320x480 ST7796S SPI LCD     */
Si5351       si5351;                    /**< Socketed I2C clock synthesizer   */
ESP32Encoder vfoEncoder;                /**< Bourns quadrature VFO encoder    */

/** @brief Complete live operating state of the Novis Hexa-SDR v2.1. */
struct RadioState {
  uint8_t   bandIndex      = 1;           /**< Startup on 40m                 */
  uint32_t  freqHz         = 7074000UL;   /**< Current VFO frequency in Hz    */
  RadioMode mode           = MODE_LSB;    /**< Active operating mode          */
  uint8_t   stepIndex      = 3;           /**< Startup step: 1000 Hz          */
  uint8_t   powerIndex     = 2;           /**< Startup power: 1.0 W (safe)    */
  KeyerType keyerType      = KEYER_IAMBIC;/**< Auto-detected at boot          */
  uint8_t   cwWpm          = 18;          /**< Iambic keyer speed (WPM)       */
  bool      extDataMode    = false;       /**< Aegis-HF EXT-DATA bypass mode  */
  bool      catActive      = false;       /**< True when USB CAT is active    */
  bool      catTxRequest   = false;       /**< TX requested by CAT TX; cmd    */
  bool      isTransmitting = false;       /**< True while PA is actively TX   */
  bool      swrFoldback    = false;       /**< True if SWR > 3.0:1 triggered  */
  float     fwdWatts       = 0.0f;        /**< Measured Forward RF power (W)  */
  float     refWatts       = 0.0f;        /**< Measured Reflected RF power(W) */
  float     swr            = 1.0f;        /**< Standing Wave Ratio            */
  uint8_t   sMeterLevel    = 0;           /**< RX S-meter bars (0..12)        */
  int64_t   lastEncCount   = 0;           /**< Previous encoder detent count  */
  uint32_t  lastCwKeyMs    = 0;           /**< Timestamp for CW break-in hang */
  uint32_t  lastCatCmdMs   = 0;           /**< Timestamp of last USB CAT cmd  */
  uint32_t  lastUiMs       = 0;           /**< Throttled UI repaint timer     */
  bool      uiDirty        = true;        /**< Forces header & dial repaint   */
  bool      cwBannerDirty  = true;        /**< Forces top CW strip repaint    */
} radio;

/** @brief Live state for the 500 Hz Goertzel CW decoder & scrolling strip. */
struct CwDecoderState {
  float    coeff          = 0.0f;         /**< Precomputed 2*cos(2*pi*k/N)    */
  float    noiseFloor     = 2000.0f;      /**< Adaptive threshold baseline    */
  bool     toneLocked     = false;        /**< True when 500 Hz tone present  */
  bool     lastToneState  = false;        /**< Previous block tone state      */
  uint32_t stateChangeMs  = 0;            /**< Edge timestamp (ms)            */
  float    avgDitMs       = 70.0f;        /**< Adaptive dit length (~17 WPM)  */
  char     morseBuf[8]    = {0};          /**< Current symbol ('.' and '-')   */
  uint8_t  morseLen       = 0;            /**< Length of current symbol       */
  bool     spaceEmitted   = true;         /**< Prevents duplicate spaces      */
  char     scrollLine[CW_BANNER_MAX_COLS + 1] = "READY - TUNE CW TO 500 HZ           ";
} cwDec;

/** @brief USB-CDC CAT command accumulator buffer. */
char    catBuf[48];
uint8_t catBufLen = 0;

/** @brief Live spectrum & waterfall state. */
uint8_t  spectrumBins[SPECTRUM_BINS];
uint16_t waterfallRowY = 226;

// ============================================================================
// SECTION 4: HARDWARE CONTROL (RELAYS, SI5351A, CLASS-E PA, EXT-DATA)
// ============================================================================

/**
 * @brief   Energizes the Omron G5V-2-DC5 relay for the chosen HF band.
 * @details Uses break-before-make switching so two filter lanes are never
 *          connected in parallel.
 * @param   bandIdx Band index (0 = 80m .. 5 = 12m).
 * @return  void
 */
void selectBandRelay(uint8_t bandIdx) {
  if (bandIdx >= NUM_BANDS) {
    return;
  }
  for (uint8_t i = 0; i < NUM_BANDS; ++i) {
    digitalWrite(BANDS[i].relayPin, LOW);
  }
  delay(5);
  digitalWrite(BANDS[bandIdx].relayPin, HIGH);
}

/**
 * @brief   Programs the Si5351A clock synthesizer for RX (4x LO) or TX (1x).
 * @details CLK0 runs at 4x the tuned frequency to feed the CD74AC74E quadrature
 *          divider (0/90/180/270 deg) for the FST3253 Tayloe mixer. CLK1 runs
 *          at 1x on transmit to drive the CD74ACT08E + IRF510 Class-E PA.
 * @param   freqHz Target operating frequency in Hertz.
 * @param   txMode True for TX carrier (CLK1), false for RX 4x LO (CLK0).
 * @return  void
 */
void updateSi5351Frequency(uint32_t freqHz, bool txMode) {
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
 * @brief   Sets the Class-E PA output power (0.1 W to 10.0 W) via PWM drive.
 * @details Automatically caps power to 0.5 W if high-SWR (> 3.0:1) foldback
 *          is active so the IRF510 MOSFET stays safe.
 * @param   watts Desired transmit output power in Watts.
 * @return  void
 */
void setPaPowerWatts(float watts) {
  float safeWatts = radio.swrFoldback ? min(watts, 0.5f) : watts;
  safeWatts = constrain(safeWatts, 0.1f, 10.0f);
  float normalized = sqrtf(safeWatts / 10.0f);
  uint8_t duty = static_cast<uint8_t>(constrain(normalized * 255.0f, 20.0f, 255.0f));
  analogWrite(PIN_PA_PWM, duty);
}

/**
 * @brief   Safely transitions the transceiver between Receive and Transmit.
 * @param   enableTx True to key the transmitter, false to return to receive.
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
    if (radio.mode == MODE_CW && !radio.extDataMode) {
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
 * @brief   Switches to a new HF band and updates relays, default mode, and VFO.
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

/**
 * @brief   Tunes to an exact frequency (used by USB CAT FA commands),
 *          automatically clicking the matching band relay if needed!
 * @param   targetHz Requested frequency in Hertz.
 * @return  bool True if frequency fell inside one of the 6 legal HF bands.
 */
bool tuneToFrequencyHz(uint32_t targetHz) {
  for (uint8_t i = 0; i < NUM_BANDS; ++i) {
    if (targetHz >= BANDS[i].minFreqHz && targetHz <= BANDS[i].maxFreqHz) {
      if (i != radio.bandIndex) {
        radio.bandIndex = i;
        selectBandRelay(i);
      }
      radio.freqHz = targetHz;
      updateSi5351Frequency(radio.freqHz, radio.isTransmitting);
      radio.uiDirty = true;
      return true;
    }
  }
  return false;
}

/**
 * @brief   Toggles Aegis-HF / External Data Mode (EXT-DATA).
 * @details When enabled, bypasses voice mic compression, flattens RX audio
 *          filtering for clean digital waterfall decoding (aegis-hf, WSJT-X,
 *          JS8Call), and activates the [CAT: AEGIS-HF] display badge.
 * @param   enable True to enable EXT-DATA mode, false for standard voice/CW.
 * @return  void
 */
void setExtDataMode(bool enable) {
  radio.extDataMode = enable;
  if (enable) {
    radio.catActive    = true;
    radio.lastCatCmdMs = millis();
  }
  radio.uiDirty = true;
}

// ============================================================================
// SECTION 5: TOP-OF-SCREEN 500 Hz GOERTZEL CW DECODER ENGINE
// ============================================================================

/**
 * @brief   Initializes the 500.0 Hz Goertzel DSP filter coefficient.
 * @details Computes k = round(N * 500.0 / 10000.0) = 5 and coeff = 2*cos(w).
 * @return  void
 */
void initGoertzelCwDecoder() {
  float k     = roundf((GOERTZEL_N * TARGET_FREQUENCY) / SAMPLING_FREQUENCY);
  float omega = (2.0f * static_cast<float>(M_PI) * k) / static_cast<float>(GOERTZEL_N);
  cwDec.coeff = 2.0f * cosf(omega);
  cwDec.stateChangeMs = millis();
}

/**
 * @brief   Appends one decoded ASCII character to the right-to-left scrolling
 *          top-of-screen CW banner buffer.
 * @param   ch Decoded ASCII character ('A'-'Z', '0'-'9', punctuation, or ' ').
 * @return  void
 */
void appendDecodedCwChar(char ch) {
  // Shift the 36-character line left by 1 column so new text enters on the right
  memmove(cwDec.scrollLine, cwDec.scrollLine + 1, CW_BANNER_MAX_COLS - 1);
  cwDec.scrollLine[CW_BANNER_MAX_COLS - 1] = ch;
  cwDec.scrollLine[CW_BANNER_MAX_COLS]     = '\0';
  radio.cwBannerDirty = true;
}

/**
 * @brief   Translates a dot/dash Morse string (e.g. "-.-.") into an ASCII char.
 * @param   code Null-terminated string of '.' and '-' characters.
 * @return  char Decoded character, or '?' if unrecognized.
 */
char lookupMorseChar(const char* code) {
  struct MorseEntry { const char* pattern; char ch; };
  static const MorseEntry TABLE[] = {
    {".-",   'A'}, {"-...", 'B'}, {"-.-.", 'C'}, {"-..",  'D'}, {".",    'E'},
    {"..-.", 'F'}, {"--.",  'G'}, {"....", 'H'}, {"..",   'I'}, {".---", 'J'},
    {"-.-",  'K'}, {".-..", 'L'}, {"--",   'M'}, {"-.",   'N'}, {"---",  'O'},
    {".--.", 'P'}, {"--.-", 'Q'}, {".-.",  'R'}, {"...",  'S'}, {"-",    'T'},
    {"..-",  'U'}, {"...-", 'V'}, {".--",  'W'}, {"-..-", 'X'}, {"-.--", 'Y'},
    {"--..", 'Z'}, {"-----",'0'}, {".----",'1'}, {"..---",'2'}, {"...--",'3'},
    {"....-",'4'}, {".....",'5'}, {"-....",'6'}, {"--...",'7'}, {"---..",'8'},
    {"----.",'9'}, {"-..-.",'/'}, {"..--..",'?'},{".-.-.-",'.'},{"--..--",','},
    {"-...-",'='}, {".-.-.",'+'}
  };

  for (size_t i = 0; i < sizeof(TABLE) / sizeof(TABLE[0]); ++i) {
    if (strcmp(code, TABLE[i].pattern) == 0) {
      return TABLE[i].ch;
    }
  }
  return '?';
}

/**
 * @brief   Runs one 10 ms (N = 100 @ 10 kHz) Goertzel 500 Hz tone detection
 *          block and updates the Morse state machine.
 * @details Samples the LM358AP I-channel baseband audio around its 1.65 V
 *          midpoint (2048), measures exact energy at 500.0 Hz, adapts the
 *          detection threshold to band noise, and decodes dits, dahs, letter
 *          gaps, and word spaces automatically!
 * @return  void
 */
void runGoertzelCwBlock() {
  if (radio.isTransmitting) {
    return;
  }

  float q0 = 0.0f, q1 = 0.0f, q2 = 0.0f;
  const uint32_t samplePeriodUs = static_cast<uint32_t>(1000000.0f / SAMPLING_FREQUENCY);

  for (uint16_t n = 0; n < GOERTZEL_N; ++n) {
    uint32_t t0 = micros();
    float sample = static_cast<float>(analogRead(PIN_ADC_I) - 2048);
    q0 = cwDec.coeff * q1 - q2 + sample;
    q2 = q1;
    q1 = q0;
    while (micros() - t0 < samplePeriodUs) {
      // Pace precisely at 10,000 samples/sec (100 us per sample)
    }
  }

  float magnitudeSq = q1 * q1 + q2 * q2 - q1 * q2 * cwDec.coeff;
  float magnitude   = sqrtf(max(magnitudeSq, 0.0f));

  // Slowly track ambient band noise so weak and strong CW stations both decode
  cwDec.noiseFloor = (cwDec.noiseFloor * 0.96f) + (magnitude * 0.04f);
  float threshold  = max(cwDec.noiseFloor * 2.4f, 4500.0f);
  bool  toneNow    = (magnitude > threshold);

  if (toneNow != cwDec.toneLocked) {
    cwDec.toneLocked = toneNow;
    radio.cwBannerDirty = true;
  }

  uint32_t nowMs   = millis();
  uint32_t durMs   = nowMs - cwDec.stateChangeMs;

  // Detect rising/falling edges of the 500 Hz tone
  if (toneNow != cwDec.lastToneState) {
    if (cwDec.lastToneState && !toneNow) {
      // Tone just ENDED -> classify as Dit ('.') or Dah ('-')
      if (durMs >= 20UL && cwDec.morseLen < 7) {
        bool isDash = (durMs > static_cast<uint32_t>(cwDec.avgDitMs * 2.1f));
        cwDec.morseBuf[cwDec.morseLen++] = isDash ? '-' : '.';
        cwDec.morseBuf[cwDec.morseLen]   = '\0';

        // Gently adapt dit speed to match the sender's WPM
        float estDit = isDash ? (durMs / 3.0f) : static_cast<float>(durMs);
        cwDec.avgDitMs = constrain(cwDec.avgDitMs * 0.85f + estDit * 0.15f, 35.0f, 150.0f);
      }
    }
    cwDec.lastToneState = toneNow;
    cwDec.stateChangeMs = nowMs;
  } else if (!toneNow) {
    // Silence gap -> check for end-of-character or end-of-word space
    if (cwDec.morseLen > 0 && durMs > static_cast<uint32_t>(cwDec.avgDitMs * 2.4f)) {
      appendDecodedCwChar(lookupMorseChar(cwDec.morseBuf));
      cwDec.morseLen     = 0;
      cwDec.morseBuf[0]  = '\0';
      cwDec.spaceEmitted = false;
    } else if (!cwDec.spaceEmitted && durMs > static_cast<uint32_t>(cwDec.avgDitMs * 5.8f)) {
      appendDecodedCwChar(' ');
      cwDec.spaceEmitted = true;
    }
  }
}

// ============================================================================
// SECTION 6: ZERO-COST USB-CDC CAT & HARDWARE RTS/DTR ENGINE (AEGIS-HF)
// ============================================================================

/**
 * @brief   Processes one complete ';' terminated Kenwood/Elecraft CAT command.
 * @details Supports FA (VFO Hz), MD (mode), TX/RX (key/unkey), IF (38-char
 *          status frame), ID (radio ID), and AE (Aegis-HF EXT-DATA toggle).
 * @param   cmd Null-terminated ASCII command string without trailing ';'.
 * @return  void
 */
void executeCatCommand(const char* cmd) {
  if (cmd[0] == '\0') {
    return;
  }

  radio.catActive    = true;
  radio.lastCatCmdMs = millis();
  radio.uiDirty      = true;

  // FA: Get or Set VFO-A Frequency in Hertz (11 digits, e.g., FA00007074000;)
  if (strncmp(cmd, "FA", 2) == 0) {
    if (cmd[2] == '\0') {
      Serial.printf("FA%011lu;", radio.freqHz);
    } else {
      uint32_t reqHz = static_cast<uint32_t>(strtoul(cmd + 2, nullptr, 10));
      tuneToFrequencyHz(reqHz);
    }
    return;
  }

  // MD: Get or Set Operating Mode (1=LSB, 2=USB, 3=CW, 6=EXT-DATA)
  if (strncmp(cmd, "MD", 2) == 0) {
    if (cmd[2] == '\0') {
      uint8_t mCode = radio.extDataMode ? 6 :
                      (radio.mode == MODE_LSB ? 1 : (radio.mode == MODE_USB ? 2 : 3));
      Serial.printf("MD%u;", mCode);
    } else {
      char m = cmd[2];
      if (m == '1') { radio.mode = MODE_LSB; radio.extDataMode = false; }
      else if (m == '2') { radio.mode = MODE_USB; radio.extDataMode = false; }
      else if (m == '3') { radio.mode = MODE_CW;  radio.extDataMode = false; }
      else if (m == '6' || m == '9') { radio.mode = MODE_USB; setExtDataMode(true); }
      radio.uiDirty = true;
    }
    return;
  }

  // TX / RX: Key or Unkey Transmitter
  if (strncmp(cmd, "TX", 2) == 0) {
    radio.catTxRequest = true;
    setTransmitState(true);
    return;
  }
  if (strncmp(cmd, "RX", 2) == 0) {
    radio.catTxRequest = false;
    setTransmitState(false);
    return;
  }

  // ID: Radio Identifier (Elecraft K3 / Kenwood TS-480 compatible)
  if (strncmp(cmd, "ID", 2) == 0) {
    Serial.print("ID019;");
    return;
  }

  // IF: Standard 38-character Transceiver Status Frame
  if (strncmp(cmd, "IF", 2) == 0) {
    uint8_t mCode = radio.extDataMode ? 6 :
                    (radio.mode == MODE_LSB ? 1 : (radio.mode == MODE_USB ? 2 : 3));
    Serial.printf("IF%011lu     +0000000000%u%u0000000;",
                  radio.freqHz,
                  radio.isTransmitting ? 1 : 0,
                  mCode);
    return;
  }

  // AE: Dedicated Aegis-HF EXT-DATA Toggle (AE; query, AE1; ON, AE0; OFF)
  if (strncmp(cmd, "AE", 2) == 0) {
    if (cmd[2] == '\0') {
      Serial.printf("AE%u;", radio.extDataMode ? 1 : 0);
    } else {
      setExtDataMode(cmd[2] == '1');
    }
    return;
  }
}

/**
 * @brief   Polls incoming USB-CDC serial bytes and hardware RTS/DTR lines.
 * @details Hardware line control gives zero-latency PTT (RTS) and CW keying
 *          (DTR) for aegis-hf, KiloCW, WSJT-X, JS8Call, and FLRIG with $0.00
 *          extra hardware!
 * @return  void
 */
void pollUsbCatAndHardwareLines() {
  // 1. Read incoming ASCII CAT characters over native USB-C Serial
  while (Serial.available() > 0) {
    char c = static_cast<char>(Serial.read());
    if (c == ';') {
      catBuf[catBufLen] = '\0';
      executeCatCommand(catBuf);
      catBufLen = 0;
    } else if (c >= 32 && c <= 126 && catBufLen < sizeof(catBuf) - 1) {
      catBuf[catBufLen++] = toupper(c);
    }
  }

  // 2. Expire [CAT: AEGIS-HF] badge if idle and EXT-DATA is off
  if (radio.catActive && !radio.extDataMode &&
      (millis() - radio.lastCatCmdMs > CAT_ACTIVE_MS)) {
    radio.catActive = false;
    radio.uiDirty   = true;
  }
}

// ============================================================================
// SECTION 7: CW KEYER AUTO-DETECT, HAND MIC PTT & USB RTS/DTR KEYING
// ============================================================================

/**
 * @brief   Auto-detects mono TS Straight Key vs. stereo TRS Iambic Paddles.
 * @details On the right-wall 3.5mm TRS jack (Tip=GPIO 8, Ring=GPIO 9), a mono
 *          TS plug shorts Ring (GPIO 9) directly to ground at boot!
 * @return  KeyerType KEYER_STRAIGHT if GPIO 9 reads LOW, else KEYER_IAMBIC.
 */
KeyerType detectKeyerAtBoot() {
  pinMode(PIN_KEY_DOT_TIP, INPUT_PULLUP);
  pinMode(PIN_KEY_DASH_RING, INPUT_PULLUP);
  delay(20);
  return (digitalRead(PIN_KEY_DASH_RING) == LOW) ? KEYER_STRAIGHT : KEYER_IAMBIC;
}

/**
 * @brief   Sends one timed Morse Dit or Dah in Iambic Paddle mode.
 * @param   isDash True for Dah (3 units), false for Dit (1 unit).
 * @return  void
 */
void sendIambicElement(bool isDash) {
  uint32_t ditMs = 1200UL / radio.cwWpm;
  setTransmitState(true);
  delay(isDash ? (ditMs * 3UL) : ditMs);
  noTone(PIN_SIDETONE);
  si5351.output_enable(SI5351_CLK1, 0);
  delay(ditMs);
  radio.lastCwKeyMs = millis();
}

/**
 * @brief   Arbitrates TX keying from Hand Mic PTT, CW Keyer, CAT TX;, and
 *          hardware USB-CDC RTS (PTT) / DTR (CW) lines.
 * @return  void
 */
void handleKeyingAndPtt() {
  // Check hardware USB-CDC RTS (PTT) and DTR (CW) lines when host is connected
  bool usbConnected = static_cast<bool>(Serial);
  bool usbRtsPtt    = usbConnected && radio.extDataMode && Serial.rts();
  bool usbDtrCw     = usbConnected && (radio.mode == MODE_CW) && Serial.dtr();

  if (radio.catTxRequest || usbRtsPtt) {
    setTransmitState(true);
    return;
  }

  // Voice / EXT-DATA modes: Hand Mic PTT (GX16-4 active-low)
  if (radio.mode == MODE_LSB || radio.mode == MODE_USB) {
    setTransmitState(digitalRead(PIN_PTT_IN) == LOW);
    return;
  }

  // CW Mode: Straight Key, Iambic Paddles, or USB DTR CW Keying
  bool dotPressed  = (digitalRead(PIN_KEY_DOT_TIP) == LOW) || usbDtrCw;
  bool dashPressed = (digitalRead(PIN_KEY_DASH_RING) == LOW);

  if (radio.keyerType == KEYER_STRAIGHT || usbDtrCw) {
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
// SECTION 8: KIT B SWR BRIDGE, SPECTRUM SAMPLING & FRONT-PANEL INPUTS
// ============================================================================

/**
 * @brief   Reads Forward/Reflected voltages from GPIO 34/35 and computes SWR.
 * @return  void
 */
void updateSwrTelemetry() {
  if (!radio.isTransmitting) {
    return;
  }

  float vFwd = analogReadMilliVolts(PIN_ADC_SWR_FWD) / 1000.0f;
  float vRev = analogReadMilliVolts(PIN_ADC_SWR_REV) / 1000.0f;
  constexpr float WATTS_PER_VOLT_SQ = 10.0f / (3.0f * 3.0f);

  radio.fwdWatts = vFwd * vFwd * WATTS_PER_VOLT_SQ;
  radio.refWatts = vRev * vRev * WATTS_PER_VOLT_SQ;

  if (vFwd > 0.15f) {
    float denom = max(vFwd - vRev, 0.05f);
    radio.swr   = constrain((vFwd + vRev) / denom, 1.0f, 9.9f);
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
 * @brief   Samples LM358AP I/Q baseband audio for the S-meter & spectrum scope.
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
    uint8_t  bar = static_cast<uint8_t>(constrain(mag / 26U, 2U, 62U));
    spectrumBins[i] = static_cast<uint8_t>((spectrumBins[i] * 3U + bar) / 4U);
    energySum += mag;
  }
  radio.sMeterLevel = static_cast<uint8_t>(constrain((energySum / SPECTRUM_BINS) / 140U, 0U, 12U));
}

/**
 * @brief   Reads the Bourns rotary encoder and updates the VFO within band edges.
 * @return  void
 */
void handleRotaryEncoder() {
  int64_t currentCount = vfoEncoder.getCount() / 2;
  int64_t delta = currentCount - radio.lastEncCount;
  if (delta == 0) {
    return;
  }
  radio.lastEncCount = currentCount;

  const BandConfig& b = BANDS[radio.bandIndex];
  int64_t nextFreq = static_cast<int64_t>(radio.freqHz) +
                     (delta * static_cast<int64_t>(STEP_TABLE[radio.stepIndex]));
  nextFreq = constrain(nextFreq, static_cast<int64_t>(b.minFreqHz),
                                 static_cast<int64_t>(b.maxFreqHz));

  if (static_cast<uint32_t>(nextFreq) != radio.freqHz) {
    radio.freqHz = static_cast<uint32_t>(nextFreq);
    updateSi5351Frequency(radio.freqHz, radio.isTransmitting);
    radio.uiDirty = true;
  }
}

/**
 * @brief   Debounced edge detector for front-panel tactile buttons.
 * @param   pin GPIO number of the active-low button.
 * @return  bool True once per button click.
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
 * @brief   Polls all 6 front tactile buttons and the encoder push-switch.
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
    radio.powerIndex  = (radio.powerIndex + 1) % NUM_POWERS;
    radio.swrFoldback = false;
    radio.uiDirty     = true;
  } else if (buttonPressed(PIN_BTN_DATA)) {
    setExtDataMode(!radio.extDataMode);
  }
}

// ============================================================================
// SECTION 9: 4.0" ST7796S (480x320) DISPLAY & TOP 500 Hz CW STRIP RENDERER
// ============================================================================

/**
 * @brief   Converts a RadioMode enum into a 3-letter badge label.
 * @param   m RadioMode enum value.
 * @return  const char* Mode string ("CW ", "LSB", or "USB").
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
 * @brief   Maps a spectrum bin amplitude (0..62) to an RGB565 waterfall color.
 * @param   amp Normalized amplitude (0..62).
 * @return  uint16_t 16-bit RGB565 pixel color.
 */
uint16_t amplitudeToWaterfallColor(uint8_t amp) {
  if (amp < 15) return tft.color565(8, 20, 60 + amp * 8);
  if (amp < 35) return tft.color565(0, (amp - 15) * 12, 180);
  if (amp < 50) return tft.color565((amp - 35) * 16, 230, 120 - (amp - 35) * 8);
  return tft.color565(255, 220, 40);
}

/**
 * @brief   Renders the dedicated Top-of-Screen 500 Hz CW Decoder Strip
 *          at Y = 26 .. 52 across the full 480 px width of the 4.0" LCD.
 * @return  void
 */
void drawTopCwDecoderStrip() {
  // Full-width green/dark decoder banner: Y = 26 to Y = 52 (height = 26 px)
  uint16_t bgCol = tft.color565(5, 46, 22);
  tft.fillRect(0, 26, 480, 26, bgCol);
  tft.drawFastHLine(0, 26, 480, TFT_GREEN);
  tft.drawFastHLine(0, 51, 480, TFT_GREEN);

  // Left pitch badge + live Goertzel 500 Hz tone-lock indicator LED
  tft.fillRect(2, 28, 72, 22, tft.color565(20, 83, 45));
  tft.setTextFont(2);
  tft.setTextColor(TFT_GREEN, tft.color565(20, 83, 45));
  tft.setCursor(6, 31);
  tft.print("CW 500Hz");

  tft.fillCircle(84, 39, 5, cwDec.toneLocked ? TFT_GREEN : tft.color565(30, 41, 59));

  // Scrolling decoded Morse text (right-to-left)
  tft.setTextFont(2);
  tft.setTextColor(TFT_WHITE, bgCol);
  tft.setCursor(96, 31);
  tft.print(cwDec.scrollLine);

  radio.cwBannerDirty = false;
}

/**
 * @brief   Renders the top status bar (Y = 0..25), VFO dial (Y = 53..127),
 *          and S-Meter / SWR bar (Y = 128..156).
 * @return  void
 */
void drawHeaderAndDial() {
  // 1. System Header Bar (Y = 0..25)
  uint16_t hdrBg = radio.isTransmitting ? TFT_RED : tft.color565(15, 23, 42);
  tft.fillRect(0, 0, 480, 26, hdrBg);
  tft.setTextFont(2);
  tft.setTextColor(TFT_WHITE, hdrBg);
  tft.setCursor(8, 5);
  tft.print("NOVIS HEXA-SDR v2.1 | KD8UFZ");

  // Live [CAT: AEGIS-HF] status badge when USB CAT or EXT-DATA is active
  if (radio.catActive || radio.extDataMode) {
    uint16_t badgeBg = tft.color565(131, 24, 67);
    tft.fillRoundRect(244, 3, 124, 20, 4, badgeBg);
    tft.setTextColor(TFT_WHITE, badgeBg);
    tft.setCursor(250, 5);
    tft.print("[CAT: AEGIS-HF]");
  }

  tft.setTextColor(TFT_CYAN, hdrBg);
  tft.setCursor(378, 5);
  tft.printf("KEY:%s %uW", (radio.keyerType == KEYER_STRAIGHT) ? "STR" : "IAM", radio.cwWpm);

  // 2. Main VFO Dial & Right Badges (Y = 53..127)
  tft.fillRect(0, 53, 480, 75, TFT_BLACK);
  uint32_t mhz = radio.freqHz / 1000000UL;
  uint32_t khz = (radio.freqHz % 1000000UL) / 1000UL;
  uint32_t hz  = (radio.freqHz % 1000UL) / 10UL;

  char freqBuf[20];
  snprintf(freqBuf, sizeof(freqBuf), "%02lu.%03lu.%02lu", mhz, khz, hz);
  tft.setTextColor(radio.isTransmitting ? TFT_ORANGE : TFT_CYAN, TFT_BLACK);
  tft.setTextFont(7);
  tft.setCursor(10, 65);
  tft.print(freqBuf);

  // Badges: Band/Mode, Power, Step, EXT-DATA
  tft.setTextFont(2);
  tft.fillRoundRect(304, 58, 82, 28, 4, tft.color565(30, 58, 138));
  tft.setTextColor(TFT_WHITE);
  tft.setCursor(312, 64);
  tft.printf("%s %s", BANDS[radio.bandIndex].name, modeToString(radio.mode));

  tft.fillRoundRect(392, 58, 82, 28, 4, tft.color565(20, 83, 45));
  tft.setCursor(400, 64);
  tft.printf("%.1fW", POWER_TABLE[radio.powerIndex]);

  tft.fillRoundRect(304, 92, 82, 28, 4, tft.color565(30, 41, 59));
  tft.setTextColor(TFT_LIGHTGREY);
  tft.setCursor(310, 98);
  tft.printf("%luHz", STEP_TABLE[radio.stepIndex]);

  uint16_t dataBg = radio.extDataMode ? tft.color565(76, 29, 149) : tft.color565(30, 41, 59);
  tft.fillRoundRect(392, 92, 82, 28, 4, dataBg);
  tft.setTextColor(radio.extDataMode ? TFT_WHITE : TFT_DARKGREY);
  tft.setCursor(398, 98);
  tft.print(radio.extDataMode ? "EXT-DATA" : "VOICE/CW");

  // 3. S-Meter / TX Power & SWR Bar (Y = 128..156)
  tft.fillRect(0, 128, 480, 29, tft.color565(15, 23, 42));
  tft.setTextFont(2);
  tft.setCursor(8, 134);
  if (radio.isTransmitting) {
    tft.setTextColor(radio.swrFoldback ? TFT_RED : TFT_YELLOW);
    tft.printf("TX: %.1fW  REF: %.1fW  SWR: %.1f:1 %s",
               radio.fwdWatts, radio.refWatts, radio.swr,
               radio.swrFoldback ? "[HIGH SWR!]" : "[OK]");
  } else {
    tft.setTextColor(TFT_GREEN);
    tft.print("S-METER:");
    for (uint8_t s = 0; s < 12; ++s) {
      uint16_t col = (s < radio.sMeterLevel)
                         ? ((s < 9) ? TFT_GREEN : TFT_RED)
                         : tft.color565(51, 65, 85);
      tft.fillRect(86 + s * 22, 135, 18, 14, col);
    }
  }

  radio.uiDirty = false;
}

/**
 * @brief   Draws the live RF spectrum scope (Y = 158..224) and waterfall
 *          (Y = 226..320).
 * @return  void
 */
void drawSpectrumAndWaterfall() {
  tft.fillRect(0, 158, 480, 67, TFT_BLACK);
  for (uint16_t i = 0; i < SPECTRUM_BINS; ++i) {
    uint8_t h = spectrumBins[i];
    tft.fillRect(i * 4, 224 - h, 3, h, TFT_CYAN);
  }
  tft.drawFastVLine(240, 158, 67, TFT_RED);

  for (uint16_t i = 0; i < SPECTRUM_BINS; ++i) {
    tft.fillRect(i * 4, waterfallRowY, 4, 2, amplitudeToWaterfallColor(spectrumBins[i]));
  }
  waterfallRowY += 2;
  if (waterfallRowY >= 320) {
    waterfallRowY = 226;
  }
}

// ============================================================================
// SECTION 10: ARDUINO SETUP & MAIN LOOP
// ============================================================================

/**
 * @brief   One-time hardware initialization at power-on.
 * @return  void
 */
void setup() {
  // Native ESP32-S3 USB-CDC Serial for zero-cost CAT & hardware RTS/DTR
  Serial.begin(115200);

  // Safe initial TX & 6-band relay states
  pinMode(PIN_TX_EN, OUTPUT);
  digitalWrite(PIN_TX_EN, LOW);
  pinMode(PIN_PA_PWM, OUTPUT);
  analogWrite(PIN_PA_PWM, 0);
  pinMode(PIN_SIDETONE, OUTPUT);

  for (uint8_t i = 0; i < NUM_BANDS; ++i) {
    pinMode(BANDS[i].relayPin, OUTPUT);
    digitalWrite(BANDS[i].relayPin, LOW);
  }

  // Front-panel controls & GX16-4 Hand Mic PTT
  pinMode(PIN_BTN_BAND_UP, INPUT_PULLUP);
  pinMode(PIN_BTN_BAND_DN, INPUT_PULLUP);
  pinMode(PIN_BTN_MODE,    INPUT_PULLUP);
  pinMode(PIN_BTN_STEP,    INPUT_PULLUP);
  pinMode(PIN_BTN_PWR,     INPUT_PULLUP);
  pinMode(PIN_BTN_DATA,    INPUT_PULLUP);
  pinMode(PIN_ENC_SW,      INPUT_PULLUP);
  pinMode(PIN_PTT_IN,      INPUT_PULLUP);

  // Boot-time keyer auto-detect & 500 Hz Goertzel DSP init
  radio.keyerType = detectKeyerAtBoot();
  analogReadResolution(12);
  initGoertzelCwDecoder();

  // Bourns quadrature rotary encoder
  ESP32Encoder::useInternalWeakPullResistors = puType::up;
  vfoEncoder.attachHalfQuad(PIN_ENC_A, PIN_ENC_B);
  vfoEncoder.setCount(0);

  // Hoysond 4.0" 320x480 ST7796S SPI LCD (480x320 landscape)
  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);
  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  // Startup splash screen
  tft.setTextColor(TFT_CYAN, TFT_BLACK);
  tft.setTextFont(4);
  tft.setCursor(78, 102);
  tft.println("NOVIS HEXA-SDR v2.1");
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setTextFont(2);
  tft.setCursor(124, 144);
  tft.println("Designed by John Durham (KD8UFZ)");
  tft.setCursor(102, 172);
  tft.println("500 Hz CW Decoder  |  USB-C CAT (aegis-hf)");
  tft.setCursor(132, 200);
  tft.printf("Keyer: %s",
             (radio.keyerType == KEYER_STRAIGHT) ? "STRAIGHT KEY (TS)" : "IAMBIC PADDLES (TRS)");
  delay(1200);
  tft.fillScreen(TFT_BLACK);

  // Socketed Si5351A clock synthesizer
  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  si5351.init(SI5351_CRYSTAL_LOAD_8PF, 0, 0);
  si5351.drive_strength(SI5351_CLK0, SI5351_DRIVE_8MA);
  si5351.drive_strength(SI5351_CLK1, SI5351_DRIVE_8MA);

  // Startup on 40m (7.074 MHz LSB)
  switchBand(1);
  drawTopCwDecoderStrip();
}

/**
 * @brief   Continuous transceiver main loop.
 * @details Services USB-C CAT & RTS/DTR lines, CW/PTT keying, rotary encoder,
 *          front buttons, 500 Hz Goertzel CW decoding, and 20 Hz UI updates.
 * @return  void
 */
void loop() {
  pollUsbCatAndHardwareLines();
  handleKeyingAndPtt();
  handleRotaryEncoder();
  handleFrontButtons();

  // Run one 10 ms Goertzel 500 Hz CW block on receive
  if (!radio.isTransmitting) {
    runGoertzelCwBlock();
  }

  if (radio.cwBannerDirty) {
    drawTopCwDecoderStrip();
  }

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
