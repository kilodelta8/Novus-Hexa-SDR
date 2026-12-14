#!/usr/bin/env bash
# ==============================================================================
# @file        setup_env.sh
# @brief       Automated toolchain & library installer for Novis Hexa-SDR (v2.1).
# @details     Installs and configures arduino-cli, the official Espressif
#              ESP32-S3 board package (standard Xtensa GCC toolchain), required
#              Arduino libraries (TFT_eSPI, Etherkit Si5351, ESP32Encoder), and
#              Doxygen. Automatically copies firmware/User_Setup.h into the
#              TFT_eSPI library folder so the Hoysond 4.0" 320x480 ST7796S LCD
#              works at 40 MHz SPI out of the box.
# @author      John Durham (KD8UFZ)
# @version     2.1
# ==============================================================================

set -euo pipefail

# ==============================================================================
# SECTION 1: RESOLVE REPOSITORY PATHS
# Locates the repository root regardless of which directory you run this from.
# ==============================================================================
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
USER_SETUP_SRC="${REPO_ROOT}/firmware/User_Setup.h"

# ==============================================================================
# @brief   Prints a clearly visible step banner in the terminal.
# @param   $1  Banner message text to display.
# @return  0   Always succeeds.
# ==============================================================================
print_banner() {
  echo ""
  echo "======================================================================"
  echo "  $1"
  echo "======================================================================"
}

# ==============================================================================
# @brief   Installs arduino-cli and doxygen using Homebrew (macOS) or apt/curl
#          (Linux), keeping the build toolchain lightweight and GCC-based.
# @return  0   On successful installation or if already present.
# ==============================================================================
install_cli_tools() {
  print_banner "Step 1: Checking arduino-cli & Doxygen"

  if ! command -v arduino-cli >/dev/null 2>&1; then
    echo "Installing arduino-cli..."
    if command -v brew >/dev/null 2>&1; then
      brew install arduino-cli
    else
      curl -fsSL https://raw.githubusercontent.com/arduino/arduino-cli/master/install.sh | sh
      export PATH="${HOME}/bin:${PATH}"
    fi
  else
    echo "Found arduino-cli: $(arduino-cli version)"
  fi

  if ! command -v doxygen >/dev/null 2>&1; then
    echo "Installing doxygen..."
    if command -v brew >/dev/null 2>&1; then
      brew install doxygen
    elif command -v apt-get >/dev/null 2>&1; then
      sudo apt-get update && sudo apt-get install -y doxygen
    else
      echo "Note: Please install doxygen via your package manager if you want HTML API docs."
    fi
  else
    echo "Found doxygen: $(doxygen --version)"
  fi
}

# ==============================================================================
# @brief   Adds Espressif's board index and installs the ESP32-S3 core.
# @details Required to compile and flash the ESP32-S3-DevKitC-1-N8R2 with
#          native USB-CDC CAT & RTS/DTR support (CDCOnBoot=cdc).
# @return  0   On successful core installation.
# ==============================================================================
install_esp32_core() {
  print_banner "Step 2: Installing Espressif ESP32-S3 Board Core"

  arduino-cli config init --overwrite >/dev/null 2>&1 || true
  arduino-cli config add board_manager.additional_urls \
    https://espressif.github.io/arduino-esp32/package_esp32_index.json
  arduino-cli core update-index
  arduino-cli core install esp32:esp32
}

# ==============================================================================
# @brief   Installs all Arduino libraries required by the Novis Hexa-SDR v2.1.
# @return  0   On successful library installation.
# ==============================================================================
install_arduino_libraries() {
  print_banner "Step 3: Installing Arduino Libraries (TFT_eSPI, Si5351, Encoder)"

  arduino-cli lib update-index
  arduino-cli lib install "TFT_eSPI"
  arduino-cli lib install "Etherkit Si5351"
  arduino-cli lib install "ESP32Encoder"
}

# ==============================================================================
# @brief   Copies firmware/User_Setup.h into the local TFT_eSPI library folder.
# @details Prevents the #1 beginner issue (blank white screen) by pre-wiring
#          the 40 MHz ST7796S SPI pins and TFT_MISO=-1 automatically.
# @return  0   When copied or after printing the manual copy path.
# ==============================================================================
sync_tft_user_setup() {
  print_banner "Step 4: Applying Novis Hexa-SDR v2.1 ST7796S Display Setup"

  local arduino_dir=""
  arduino_dir="$(arduino-cli config dump | awk '/user:/ {print $2; exit}')"
  local tft_dir="${arduino_dir}/libraries/TFT_eSPI"

  if [[ -d "${tft_dir}" && -f "${USER_SETUP_SRC}" ]]; then
    cp "${USER_SETUP_SRC}" "${tft_dir}/User_Setup.h"
    echo "Copied ${USER_SETUP_SRC} -> ${tft_dir}/User_Setup.h"
  else
    echo "Warning: Could not locate ${tft_dir}."
    echo "Please copy firmware/User_Setup.h into your Arduino libraries/TFT_eSPI/ folder."
  fi
}

# ==============================================================================
# @brief   Main script entry point.
# @return  0   When the v2.1 development environment is ready.
# ==============================================================================
main() {
  print_banner "Novis Hexa-SDR (v2.1) — Environment Setup by John Durham (KD8UFZ)"
  install_cli_tools
  install_esp32_core
  install_arduino_libraries
  sync_tft_user_setup

  print_banner "All Done! Ready to Compile & Flash (with USB-C CAT Enabled)"
  echo "Compile firmware:"
  echo "  arduino-cli compile --fqbn esp32:esp32:esp32s3:FlashSize=8M,PSRAM=qspi,CDCOnBoot=cdc firmware/novis_hexa_sdr.ino"
  echo ""
  echo "Generate HTML API docs:"
  echo "  doxygen Doxyfile"
}

main "$@"
