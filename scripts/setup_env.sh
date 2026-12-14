#!/usr/bin/env bash
# ==============================================================================
# @file        setup_env.sh
# @brief       Automated toolchain installer for Novis Hexa-SDR (v0.2.1-alpha).
# @details     Installs arduino-cli and doxygen ONLY, adds the official
#              Espressif ESP32-S3 board package, installs required Arduino
#              libraries (TFT_eSPI, Etherkit Si5351, ESP32Encoder), and copies
#              firmware/User_Setup.h into TFT_eSPI so the Hoysond 4.0" 320x480
#              ST7796S SPI LCD works at 40 MHz SPI out of the box.
# @author      John Durham (KD8UFZ)
# @version     0.2.1-alpha
# ==============================================================================

set -euo pipefail

# ==============================================================================
# SECTION 1: RESOLVE REPOSITORY PATHS
# Finds the repository root regardless of which directory you run this from.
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
# @brief   Installs arduino-cli and doxygen ONLY using Homebrew (macOS) or
#          apt-get / official install script (Linux).
# @return  0   On successful installation or if already installed.
# ==============================================================================
install_cli_tools() {
  print_banner "Step 1: Installing arduino-cli & Doxygen Only"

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
      sudo apt-get update && sudo apt-get install -y --no-install-recommends doxygen
    else
      echo "Note: Please install doxygen via your system package manager to build HTML API docs."
    fi
  else
    echo "Found doxygen: $(doxygen --version)"
  fi
}

# ==============================================================================
# @brief   Adds Espressif's board index and installs the ESP32-S3 core.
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
# @brief   Installs Arduino libraries needed by Novis Hexa-SDR v0.2.1-alpha.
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
# @details Prevents the #1 beginner mistake (blank white screen) by pre-wiring
#          the 40 MHz ST7796S SPI pins and TFT_MISO=-1 automatically.
# @return  0   When copied or after printing the manual copy path.
# ==============================================================================
sync_tft_user_setup() {
  print_banner "Step 4: Applying Novis Hexa-SDR v0.2.1-alpha ST7796S Display Setup"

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
# @return  0   When the v0.2.1-alpha environment is ready.
# ==============================================================================
main() {
  print_banner "Novis Hexa-SDR (v0.2.1-alpha) — Setup by John Durham (KD8UFZ)"
  install_cli_tools
  install_esp32_core
  install_arduino_libraries
  sync_tft_user_setup

  print_banner "All Done! Ready to Compile, Flash & Build Docs"
  echo "Compile firmware (with native USB-C CAT enabled):"
  echo "  arduino-cli compile --fqbn esp32:esp32:esp32s3:FlashSize=8M,PSRAM=qspi,CDCOnBoot=cdc firmware/novis_hexa_sdr.ino"
  echo ""
  echo "Generate HTML API docs into assets/doxygen/html/:"
  echo "  doxygen Doxyfile"
}

main "$@"
