/**
 * ============================================================================
 * @file        User_Setup.h
 * @brief       TFT_eSPI display driver configuration for Novis Hexa-SDR (v2.1).
 * @details     Configures Bodmer's TFT_eSPI library for the Hoysond 4.0-inch
 *              320x480 ST7796S SPI LCD wired to the ESP32-S3-DevKitC-1-N8R2
 *              on the Unified Main PCB. Runs SPI at 40 MHz for flicker-free
 *              scrolling of the top-of-screen 500 Hz CW decoder strip and
 *              live waterfall, with TFT_MISO set to -1 (write-only panel).
 *
 *              Copy this file into your Arduino libraries/TFT_eSPI/ folder
 *              (scripts/setup_env.sh performs this copy automatically).
 *
 * @author      John Durham (KD8UFZ)
 * @version     2.1
 * ============================================================================
 */

#ifndef NOVIS_HEXA_SDR_USER_SETUP_H
#define NOVIS_HEXA_SDR_USER_SETUP_H

// ============================================================================
// SECTION 1: DISPLAY CONTROLLER & GEOMETRY
// Selects the Hoysond 4.0" ST7796S controller chip (320x480 portrait native,
// rotated to 480x320 landscape in firmware for a wide 500 Hz CW decoder strip
// and crisp spectrum/waterfall display).
// ============================================================================
#define USER_SETUP_INFO "Novis_Hexa_SDR_v2_1_ST7796S_40MHz"

#define ST7796_DRIVER          /**< Enable ST7796S display controller driver  */

#define TFT_WIDTH  320         /**< Native short-edge width in pixels         */
#define TFT_HEIGHT 480         /**< Native long-edge height in pixels         */

// ============================================================================
// SECTION 2: ESP32-S3 SPI PIN MAPPING (KIT A — UNIFIED MAIN PCB)
// Why is TFT_MISO set to -1?
// We only ever write graphics out to the display—never read pixels back.
// Setting TFT_MISO to -1 frees a valuable GPIO pin and avoids bus contention.
// ============================================================================
#define USE_FSPI_PORT          /**< Use ESP32-S3 high-speed FSPI hardware bus */

#define TFT_MISO   -1          /**< Not connected (display is write-only)     */
#define TFT_MOSI   11          /**< SPI Data Out (ESP32-S3 -> LCD SDI)        */
#define TFT_SCLK   12          /**< SPI Clock    (ESP32-S3 -> LCD SCK)        */
#define TFT_CS     10          /**< Chip Select  (Active-Low)                 */
#define TFT_DC     13          /**< Data / Command select line                */
#define TFT_RST    14          /**< Hardware Reset line                       */

#define TFT_BL     21          /**< LED Backlight control pin                 */
#define TFT_BACKLIGHT_ON HIGH  /**< Driving TFT_BL HIGH turns backlight ON    */

// ============================================================================
// SECTION 3: SPI BUS SPEED
// 40 MHz delivers snappy 20+ FPS waterfall & CW banner updates while staying
// clean and RF-quiet over the Unified Main PCB traces.
// ============================================================================
#define SPI_FREQUENCY       40000000 /**< 40 MHz SPI write clock              */
#define SPI_READ_FREQUENCY  16000000 /**< Conservative fallback read clock    */
#define SPI_TOUCH_FREQUENCY  2500000 /**< Unused (no touch controller wired)  */

// ============================================================================
// SECTION 4: BUILT-IN FONTS
// Enables crisp fonts for the 500 Hz CW decoder strip, 7-segment VFO dial,
// S/SWR meter bar, and [CAT: AEGIS-HF] status badges.
// ============================================================================
#define LOAD_GLCD              /**< Font 1: Original 8px Adafruit font        */
#define LOAD_FONT2             /**< Font 2: Small 16px high font              */
#define LOAD_FONT4             /**< Font 4: Medium 26px high font             */
#define LOAD_FONT6             /**< Font 6: Large 48px numeric font           */
#define LOAD_FONT7             /**< Font 7: 7-segment 48px VFO dial font      */
#define LOAD_FONT8             /**< Font 8: Large 75px numeric font           */
#define LOAD_GFXFF             /**< FreeFonts support                         */
#define SMOOTH_FONT            /**< Anti-aliased smooth font rendering        */

#endif // NOVIS_HEXA_SDR_USER_SETUP_H
