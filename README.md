# DHT11 Sensor with ESP32 (ESP-IDF)

This project reads temperature and humidity data from a DHT11 sensor using an ESP32 and the ESP-IDF framework.

## Requirements

- ESP32 development board
- DHT11 temperature and humidity sensor
- USB cable capable of data transfer
- Visual Studio Code
- Espressif IDF extension for Visual Studio Code
- ESP-IDF installed and configured through the extension

## Install ESP-IDF (if it is not already installed)

If ESP-IDF is already installed and configured in VS Code, you can skip this section and continue to **Open the project in Visual Studio Code**.

### 1. Install Visual Studio Code

1. Download Visual Studio Code from [https://code.visualstudio.com/](https://code.visualstudio.com/).
2. Install and launch it.

### 2. Install the Espressif ESP-IDF extension

1. In VS Code, open **Extensions** using `Ctrl+Shift+X` (Windows/Linux) or `Shift+Cmd+X` (macOS).
2. Search for **ESP-IDF**.
3. Install the extension published by **Espressif**.
4. After installation, the Espressif icon should appear in the VS Code Activity Bar.

### 3. Install the ESP-IDF framework and required tools

1. Open the Command Palette using `Ctrl+Shift+P` (Windows/Linux) or `Shift+Cmd+P` (macOS).
2. Search for and run **ESP-IDF: Open ESP-IDF Installation Manager**.
3. Follow the ESP-IDF Installation Manager wizard.
4. Select an ESP-IDF version and install the framework and the tools offered by the installer. Allow the installation to finish.
5. When installation is complete, return to VS Code.

You can also download the installer directly from the [ESP-IDF Installation Manager page](https://dl.espressif.com/dl/eim/index.html).

### 4. Select the installed ESP-IDF version

1. Open the Command Palette.
2. Run **ESP-IDF: Select Current ESP-IDF Version**.
3. Select the ESP-IDF installation you just installed.
4. To verify the setup, run **ESP-IDF: Doctor Command** from the Command Palette. Review any reported errors and resolve them before building.

For operating-system-specific prerequisites and detailed installation guidance, refer to Espressif's [official VS Code ESP-IDF installation documentation](https://docs.espressif.com/projects/vscode-esp-idf-extension/en/latest/installation.html).

## Open the project in Visual Studio Code

1. Download or clone this Git repository to your computer.
2. Open **Visual Studio Code**.
3. Open the project folder using **File → Open Folder**.
4. Make sure the **Espressif IDF** extension is installed and configured.
5. Open the ESP-IDF extension from the VS Code Activity Bar.

## Important: ESP-IDF project files

The repository currently contains the source files `main.c`, `dht11.c`, and `dht11.h`. It does not include the CMake build files required for a complete ESP-IDF project.

Arrange the files in this structure before building:

```text
EmbeddedC-DHT11-ESP32/
├── CMakeLists.txt
└── main/
    ├── CMakeLists.txt
    ├── main.c
    ├── dht11.c
    └── dht11.h
```

Create the root-level `CMakeLists.txt` with:

```cmake
cmake_minimum_required(VERSION 3.16)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(EmbeddedC_DHT11_ESP32)
```

Create `main/CMakeLists.txt` with:

```cmake
idf_component_register(
    SRCS "main.c" "dht11.c"
    INCLUDE_DIRS "."
)
```

Move the three source files into the `main` folder as shown above. These files are needed by the ESP-IDF build system.

## Select the ESP32 target and COM port

1. Connect the ESP32 board to your computer using USB.
2. In VS Code, open the **ESP-IDF** panel.
3. Select the correct ESP-IDF target/chip for your board (for example, `esp32` for the original ESP32).
4. Select the serial port assigned to your ESP32:
   - Open **ESP-IDF: Select Port** from the Command Palette (`Ctrl+Shift+P`).
   - Choose the COM port shown for your board (for example, `COM3` on Windows).
   - On Linux, the port is commonly named `/dev/ttyUSB0` or `/dev/ttyACM0`.
5. If you are unsure which port belongs to the board, disconnect it, check the available ports, reconnect it, and select the newly appearing port.

**Make sure you select the port belonging to the ESP32, not another connected device.**

## Build the project

1. Save all files.
2. In the ESP-IDF panel, choose **Build Project** (the build/hammer icon).
   - Alternatively, open the Command Palette (`Ctrl+Shift+P`) and run **ESP-IDF: Build your project**.
3. Wait for the build to finish.
4. Check the terminal output. Continue only if the build completes successfully.

## Flash the firmware to the ESP32

1. Keep the ESP32 connected over USB.
2. Confirm that the correct COM port is selected.
3. In the ESP-IDF panel, choose **Flash**.
   - Alternatively, use the Command Palette and run **ESP-IDF: Flash your project**.
4. If prompted, select the flashing method/port and proceed.
5. Wait until flashing completes successfully.

If the board does not enter flashing mode automatically, hold the **BOOT** button while flashing starts, then release it when the flashing process begins. The exact procedure can vary by ESP32 board.

## View the sensor output

1. After flashing, open the ESP-IDF monitor using **Monitor Device** in the ESP-IDF panel, or run **ESP-IDF: Monitor** from the Command Palette.
2. Select the same serial port used for flashing if prompted.
3. The program prints its DHT11 communication messages and readings to the serial monitor.
4. The code waits approximately two seconds between readings.

To exit the serial monitor, use `Ctrl+]` in the monitor terminal.

## DHT11 connection used by this source code

The current source code uses **GPIO 4** for the DHT11 data signal.

| DHT11 pin | ESP32 connection |
|---|---|
| VCC | 3.3V |
| DATA | GPIO 4 |
| GND | GND |

Use a pull-up resistor (typically 4.7 kΩ–10 kΩ) between DATA and VCC if your DHT11 module does not already include one. Check your sensor/module pin labels before connecting power.

## Troubleshooting

- **No COM port appears:** Try a known data-capable USB cable, another USB port, and the appropriate USB-to-serial driver for your board.
- **Build fails:** Confirm that the project has the folder structure and both `CMakeLists.txt` files shown above, and that ESP-IDF is configured in VS Code.
- **Flashing fails:** Check the selected COM port, close other programs using the serial port, and try the board's BOOT-button procedure.
- **No sensor readings or communication errors:** Check the GPIO 4 data connection, VCC and GND, and the DATA pull-up. Also verify that the sensor is powered correctly.

---

**Workflow summary:** Open the project in VS Code with the ESP-IDF extension → select the ESP32 target → select the ESP32 COM/serial port → Build → Flash → Monitor the serial output.
