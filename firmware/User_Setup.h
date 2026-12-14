/**
 * ============================================================================
 * @file        User_Setup.h
 * @brief       TFT_eSPI display driver configuration for the Novis Hexa-SDR v2.0.
 * @details     Configures Bodmer's TFT_eSPI library for the Hoysond 4.0-inch
 *              320x480 ST7796S SPI LCD wired to the ESP32-S3-DevKitC-1-N8R2
 *              on the Unified Main PCB. Runs the SPI bus at 40 MHz for smooth
 *              spectrum and waterfall animation, and disables MISO (-1) since
 *              the display is write-only.
 *
 *              Copy this file into your Arduino libraries/TFT_eSPI/ folder
 *              (scripts/setup_env.sh does this automatically!).
 *
 * @author      John Steven Durham (KD8UFZ)
 * @version     2.0
 * ============================================================================
 */

#ifndef NOVIS_HEXA_SDR_USER_SETUP_H
#define NOVIS_HEXA_SDR_USER_SETUP_H

// ============================================================================
// SECTION 1: DISPLAY CONTROLLER & GEOMETRY
// Tell TFT_eSPI we are using the 4.0-inch Hoysond ST7796S controller chip.
// Its native portrait dimensions are 320 wide by 480 tall; our firmware rotates
// it to landscape (480x320) so the waterfall has plenty of horizontal room!
// ============================================================================
#define USER_SETUP_INFO "Novis_Hexa_SDR_v2_ST7796S_40MHz"

#define ST7796_DRIVER          /**< Enable the ST7796S display controller driver */

#define TFT_WIDTH  320         /**< Native short-edge pixel width  */
#define TFT_HEIGHT 480         /**< Native long-edge pixel height  */

// ============================================================================
// SECTION 2: ESP32-S3 SPI PIN MAPPING (KIT A — UNIFIED MAIN PCB)
// Why is TFT_MISO set to -1?
// We only ever *send* pixels to the screen—we never read pixels back. Setting
// TFT_MISO to -1 frees up an extra GPIO pin on the ESP32-S3 and prevents bus
// contention on write-only SPI panels.
// ============================================================================
#define USE_FSPI_PORT          /**< Use ESP32-S3 high-speed FSPI hardware bus */

#define TFT_MISO   -1          /**< Not connected (display is write-only)     */
#define TFT_MOSI   11          /**< SPI Data Out (ESP32-S3 -> LCD SDI)        */
#define TFT_SCLK   12          /**< SPI Clock    (ESP32-S3 -> LCD SCK)        */
#define TFT_CS     10          /**< Chip Select  (Active-Low)                 */
#define TFT_DC     13          /**< Data / Command select line                */
#define TFT_RST    14          /**< Hardware Reset line                       */

#define TFT_BL     21          /**< LED Backlight control pin (PWM dimmable)  */
#define TFT_BACKLIGHT_ON HIGH  /**< Driving TFT_BL HIGH turns backlight ON    */

// ============================================================================
// SECTION 3: SPI BUS SPEED
// 40 MHz is the sweet spot for the ST7796S over short PCB traces: fast enough
// to repaint our live waterfall smoothly without causing RF hash or glitches.
// ============================================================================
#define SPI_FREQUENCY       40000000 /**< 40 MHz SPI write clock              */
#define SPI_READ_FREQUENCY  16000000 /**< Conservative fallback read clock    */
#define SPI_TOUCH_FREQUENCY  2500000 /**< Unused (no touch controller wired)  */

// ============================================================================
// SECTION 4: BUILT-IN FONTS
// Load crisp, readable fonts for the main VFO frequency display, S-meter,
// band/mode badges, and kid-friendly status banners.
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
