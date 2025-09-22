
# Table of Contents

1.  [Description](#org0fcfc06)
2.  [Dependencies](#orgc93142e)
3.  [Installation](#orgc716e36)
4.  [Usage](#org5e3369e)
5.  [Wi-Fi](#org3766f42)
6.  [Authors and acknowledgment](#org86c2850)
7.  [Resources](#orge5484d6)

# Description

**Updated: 21/09/2025**

**Version: 1.0**

This repository is dedicated to the development of the ESP32 part of the D-Race project, which is responsible for ensuring the connection between the computer application and the car.

This involves the following tasks:

- Creating a Wi-Fi–based Wireless Local Area Network (WLAN)  
- Embedding a UDP server into the ESP32 to receive controller commands 

- Ensuring the correct data format for communication with the STM32  
- Transmitting commands to the STM32 using the SPI protocol  
- Receiving telemetry data from the STM32 via the I²C protocol  
- Sending telemetry data back to the computer over Wi-Fi in UDP packets

The ESP32 board used was the **ESP32-C3 DevKitC-02**, and the ESP-IDF utility `idf.py` was run with **ESP-IDF v6.0-dev-2039-g2044fba6e7**.

# Authors

This project exists thanks to the dedication of the team members listed below. All that was accomplished is without a doubt the result of their talent and commitment.

![Team Photo](./doc/Group.png)

# Dependencies

[![My Skills](https://skillicons.dev/icons?i=git)](https://skillicons.dev)
[![My Skills](https://skillicons.dev/icons?i=bash)](https://skillicons.dev)
[![My Skills](https://skillicons.dev/icons?i=python)](https://skillicons.dev)
[![My Skills](https://skillicons.dev/icons?i=c)](https://skillicons.dev)

> **Note 1:** The ESP-IDF is also required (see [[1](#org8b203e6)] for Linux/MacOS and [[2](#orgfbf6970)] for Windows).

> **Note 2:** This project was developed entirely on Linux machines. Windows and MacOS users may encounter some limitations or compatibility issues.

# Installation

1.  First, clone this repository locally using either SSH or HTTPS:
    
    SSH: 
    ``` bash
    git clone git@gitlab.ecole.ensicaen.fr:lima-de-medeiros/d-race-esp32.git
    ```
    HTML: 
    ``` bash
    git clone https://gitlab.ecole.ensicaen.fr/lima-de-medeiros/d-race-esp32.git
    ```

2.  You also need to have *idf.py* installed (see [[1](#org8b203e6)], [[2](#orgfbf6970)]).

> **Note 1:** The script **idfx.sh** was created to simplify compilation and configuration. It exposes the main compilation options of *idf.py*. For more details, see [[1](#org8b203e6)]. On Linux, you must first give the script execution permission with `chmod +x idfx.sh`.

> **Note 2:** This repository contains multiple compilation targets, organized in the **apps/** directory. The functions that implement the actual features are organized in the **modules/** directory. It is also necessary to know the device label of your ESP32 once connected to the PC (on Linux, it is usually `/dev/ttyUSB0`).

# IDFX Helper Script

This bash script is designed to simplify the compilation, configuration, flashing, and monitoring of applications for the **ESP32-C3** platform using the **ESP-IDF** toolchain v6.0.0.


## Prerequisites

- **ESP-IDF** installed and configured on your system (follow [the official tutorial](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c3/get-started/index.html))
- **Python** installed (required for `idf.py`).
- A development environment set up for ESP32-C3.


## Usage

### Basic Syntax

```bash
./idfx.sh <app_name> <action> [options]
```

### Available Actions

| Action       | Description                                                                 |
|--------------|-----------------------------------------------------------------------------|
| `build`      | Compiles the specified application.                                         |
| `menuconfig` | Opens the configuration menu for the specified application.                |
| `flash`      | Flashes the application to the specified serial port.                       |
| `monitor`    | Opens the serial monitor for the specified port.                            |
| `clean`      | Cleans the build files for all applications.                                |

### Options

| Option       | Description                                      |
|--------------|--------------------------------------------------|
| `-p <port>`  | Specifies the serial port (e.g., `/dev/ttyUSB0`). |


## Examples

1. **Compile an application**
   ```bash
   ./script.sh my_app build
   ```

2. **Configure an application**
   ```bash
   ./script.sh my_app menuconfig
   ```

3. **Flash an application to a specific port**
   ```bash
   ./script.sh my_app -p /dev/ttyUSB0 flash
   ```

4. **Monitor an application on a specific port**
   ```bash
   ./script.sh my_app -p /dev/ttyUSB0 monitor
   ```

5. **Clean build files**
   ```bash
   ./script.sh clean
   ```

> **Note 1:** Ensure the serial port is correctly configured and accessible.
> The script should be run from the root directory of your ESP-IDF project.
> For more information on ESP-IDF, refer to the [official documentation](https://docs.espressif.com/projects/esp-idf/).

# Usage

- After running the project as explained in the previous section, you should see the **myssid** network created by the ESP32. The Wi-Fi network name can be changed via `menuconfig` under the *Wi-Fi configuration* menu.  
- Once you start the `monitor`, the ESP32 will display its IP address (by default: *192.168.4.1*). The ESP32 monitor outputs status messages whenever a new user connects.  
- When running the main program, confirmation messages will appear, such as `wi-fi initialized`, `spi initialized`, etc. If everything is working correctly, no watchdog resets or unexpected reboots should occur. 😉  
- Finally, after connecting to the ESP32 network, the system will be ready to receive controller commands and send telemetry data.

# General Architecture

![General Architecture](./doc/General_ESP32.png)

# Hardware Description

This project uses the `ESP32-C3 DevKitC 02`. The pins used in this project are shown in the figure below.

![ESP32 Hardware Description](./doc/HD.png)

Right below, you will find some details about the interfaces in use.

**`UART:`**
- Baud Rate: **115200**  
- Hardware Controller: **controller 0**

**`SPI:`**
- Clock: **20 MHz**  
- Duty Cycle: **50%**  
- Mode: **0**  

> **Note 1:** In SPI mode 0, the clock line remains low when idle, and data is sampled on the rising edge.

> **Note 2:** Pins 0, 1, 2 and 3 are not the default SPI pins. They were reassigned due to the custom board developed at ENSICAEN that integrates the STM32 and the ESP32.

**`I²C:`**
- Slave Address: **0x54**  
- Hardware Controller: **controller 0**  
- Clock Source: **default clock source**

> **Note 3:** Pins 6 and 7 are not the default I²C pins. They were reassigned due to the custom board developed at ENSICAEN that integrates the STM32 and the ESP32.

**`Wi-Fi:`**
- UDP Port: **3333**
-

# Software Architecture

This section outlines the FreeRTOS configuration changes for an ESP32-C3 project using ESP-IDF v6.0.0. The project involves WiFi communication with an STM32 via SPI and I2C. The goal is to ensure system stability and responsiveness while preventing unintended watchdog triggers.

---

![SA](./doc/rtos%20diagram.drawio.svg)

> **Note 1:** The choice has been made to have a local buffer in the `vTask_wifi_send_telemetry_frame` in order to keep a constant sending rate, even if no new data has been received from the sensors. This choice is debatable and may be adapted in the future depending on the system.

## Challenges
- **Idle Task**: FreeRTOS enters the idle task when no tasks are ready to run. Prolonged idle periods can trigger the watchdog, causing system resets.
- **Watchdog**: The ESP32-C3 includes a watchdog timer to detect and recover from system hangs, but it can be triggered during normal operation if the idle task runs too long.

## Configuration Changes

### 1. Disabling Watchdog in Idle Task for CPU0
- **Why?** Prevents false watchdog triggers during normal operation when tasks block on data.
- **How?** Configured via `menuconfig`:
  ```
  Component config → ESP System Settings → Watch CPU0 Idle Task → Disabled
  ```
- **Impact:** Ensures system stability even if the idle task runs for extended periods.

### 2. Increasing FreeRTOS Tick Rate to 1000Hz
- **Why?** Improves task scheduling precision and reduces latency in task switching.
- **How?** Configured via `menuconfig`:
  ```
  Component config → FreeRTOS → Kernel → configTICK_RATE_HZ → 1000
  ```
- **Impact:** Enhances system responsiveness, critical for real-time communication.

---

## I²C Module

The I²C Slave module is responsible for receiving telemetry data sent via I²C from the STM32 board. This data is stored in a structure with the following format:

``` C
typedef struct telemetryFrame {
    uint16_t accel_x ;
    uint16_t accel_y ;
    uint16_t accel_z ;
} telemetryFrame_t ;
```

> **Note 1:** This struct is flexible and can be adapted to your needs. If you add new sensors, you can easily extend the struct with new attributes. Keep in mind that you will also need to update the callback function (`i2c_slave_receive_cb`) to match the new data format.

This module provides two main functions. The first one, `i2c_init`, configures the I²C bus by setting the pins, the slave address, and the buffer size. It also creates the I²C slave instance and registers the callback functions (e.g., on receive, on send). The macros used to configure the I²C module are defined in `i2c_slv.h`.

> **Note 2:** The use of callback functions was not an arbitrary choice. Unfortunately, the ESP-IDF version used in this project only provides an interrupt-driven I²C implementation.

``` C
esp_err_t i2c_init(i2c_slave_dev_handle_t *slave_handle, I2CSlave_cb_params_t *params)
```

**Parameters:**

- **`slave_handle`** (`i2c_slave_dev_handle_t`): I²C slave device handle created by `i2c_new_slave_device`.

- **`params`** (`I2CSlave_cb_params_t`): Custom struct containing the following attributes:  
  - **`telemetry_frame`** (`telemetryFrame_t *`): Pointer to the structure that stores the incoming data from the STM32.  
  - **`mutex`** (`SemaphoreHandle_t *`): Pointer to a mutex used to protect the data structure while it is being updated.  
  - **`task_handle`** (`TaskHandle_t *`): Pointer to a task handle used to notify the Wi-Fi send task that new data is available.

**Return:**

- **`ESP_OK`** – Returned if the initialization completes successfully. For other possible return values, see the [ESP-IDF Error Codes and Helper Functions](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c3/api-reference/system/esp_err.html#_CPPv49esp_err_t).

The second function, `i2c_slave_receive_cb`, is a callback that is triggered whenever the I²C master sends new data.

``` C
bool i2c_slave_receive_cb (i2c_slave_dev_handle_t i2c_slave, const i2c_slave_rx_done_event_data_t *evt_data, void *arg)
```

**Parameters:**

- **`i2c_slave`** (`i2c_slave_dev_handle_t`): Handle to the I²C slave device.

- **`evt_data`** (`const i2c_slave_rx_done_event_data_t *`): Structure containing the received data from the I²C bus.

- **`arg`** (`void *`): User data pointer. In this project, it is used to pass the `params` structure.

**Return:**

- **`true`** – Indicates that the reception has completed.

> **Note 3:** While debugging, avoid using `printf` (or other logging functions) inside the `i2c_slave_receive_cb` callback. This may cause runtime errors and force the ESP32 to reboot. To debug safely, use the `i2c_test.c` application (`./apps/i2c_test/`). It can be tested with another ESP32 or with an STM32 configured as an I²C master. With an oscilloscope, you can verify whether the clock signal is being generated correctly. However, remember to **remove the oscilloscope probes after testing**, as they may cause interference in the circuit.

> **Note 4:** In the main application, there is no dedicated task for I²C, since it operates through interrupts. However, this module is closely tied to the Wi-Fi send task, as they share resources such as the mutex and the telemetry data pointer.

For more information about I²C, please, refer to [Inter-Integrated Circuit (I2C)](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c3/api-reference/peripherals/i2c.html).

## SPI Module

The data received from a computer or smartphone application is forwarded to the STM32 by the SPI master module. The data is wrapped in the following format:

``` C
typedef struct commandFrame {
    uint32_t buttons ;
    float left_joystick_x_axis ;
    float left_joystick_y_axis ;
    float right_joystick_x_axis ;
    float right_joystick_y_axis ;
    float LT ;
    float RT ;
} commandFrame_t ;
```

The SPI module provides two functions: `spi_init(...)` and `spi_send_command_frame(...)`:
- The `spi_init(...)` function is used to configure the pins, frequency, and other settings. All configuration macros for the SPI module are defined in `spi.h`.
- The `spi_send_command_frame(...)` function is responsible for performing the data transmission.

The descriptions of these functions are provided below.

``` C
esp_err_t spi_init(spi_device_handle_t *handle)
```

**Parameters:**

- **`handle`** (`spi_device_handle_t *`): Pointer to the SPI device handle.

**Return:**

- **`ESP_OK`**: Returned if the initialization completes successfully. For other possible return values, see the [ESP-IDF Error Codes and Helper Functions](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c3/api-reference/system/esp_err.html#_CPPv49esp_err_t).

``` C
esp_err_t spi_send_command_frame(spi_device_handle_t *handle, const commandFrame_t *frame)
```

**Parameters:**

- **`handle`** (`spi_device_handle_t *`): Pointer to the SPI device handle.

- **`frame`** (`commandFrame_t *`): Pointer to the data frame to be transmitted.

**Return:**

- **`ESP_OK`** – Returned when the transmission completes successfully. For other possible return values, see the [ESP-IDF Error Codes and Helper Functions](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c3/api-reference/system/esp_err.html#_CPPv49esp_err_t).

> **Note 1:** To test this module, you can use `spi_test.c` (`./apps/spi_test`) and perform a loopback on the ESP32 by connecting the MISO and MOSI pins. If the loopback works but issues persist, try testing with another ESP32 or an STM32. Make sure to verify that the clock signal is being generated on the `SCLK` pin and that the `CS` signal toggles during transmission. After validating these signals, remember to **remove the oscilloscope probes** from the circuit, as they may cause interference.

> **Note 2:** Although the general diagram shows SPI being used only to send data to the STM32, the SPI protocol is full-duplex, meaning it can receive data while transmitting. A possible improvement would be to add a pointer to a structure to store the data received from the STM32.

The SPI module runs a task with priority 1 that is closely tied to the Wi-Fi receive task. Since both tasks access the same buffer, a mutex and a task notification are required to coordinate their interaction.

For more details about SPI communication on the ESP32, refer to the [SPI Master Driver documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c3/api-reference/peripherals/spi_master.html).

## UART Module

The UART (Universal Asynchronous Receiver/Transmitter) module is used for debugging purpose. This module allows displaying data on a monitoring terminal.

## Main Functions

### `uart_init`

This function initializes the UART device by setting up the pins, baud rate, data bits, parity, and stop bits.

``` C
esp_err_t uart_init()
```

**Parameters:**


**Return:**

- **`ESP_OK`**: Returned if the initialization is successful. For other possible return values, see the [ESP-IDF Error Codes and Helper Functions](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c3/api-reference/system/esp_err.html#_CPPv49esp_err_t).

---

### `uart_print_text`

This function sends a string via the configured UART port.

``` C
esp_err_t uart_print_text(const char *string)
```

**Parameters:**

- **`string`** (`const char*`): Pointer to the string to be sent and displayed.

**Return:**

- **`ESP_OK`**: Returned if the transmission is successful. For other possible return values, see the [ESP-IDF Error Codes and Helper Functions](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c3/api-reference/system/esp_err.html#_CPPv49esp_err_t).

---

### `uart_print_data_frame`

This function sends a command frame via the configured UART port.

``` C
esp_err_t uart_print_data_frame(const commandFrame_t *command_frame)
```

**Parameters:**

- **`command_frame`** (`const commandFrame_t*`): Pointer to the frame to be sent and displayed.

**Return:**

- **`ESP_OK`**: Returned if the reception is successful. For other possible return values, see the [ESP-IDF Error Codes and Helper Functions](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c3/api-reference/system/esp_err.html#_CPPv49esp_err_t).

---

> **Note:** To test this module, you can use the IDF monitor tool to send and receive data. Ensure that the communication parameters (baud rate, data bits, parity, stop bits) match on both sides of the communication.

For more details on UART communication with the ESP32, refer to the [official ESP-IDF UART Driver documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32c3/api-reference/peripherals/uart.html).

## Wi-Fi Module

The Wi-Fi module is composed of three functions:

``` C
esp_err_t wifi_init(int *socket_descriptor, struct sockaddr *clientaddr)
```

Initializes and configures the Wi-Fi and UDP server in four steps:

1. **`NVS_init()`**  
   Initializes the default Non-Volatile Storage (NVS) partition.  

2. **`wifi_init_phase()`**  
   - Creates the LwIP core task and initializes LwIP-related components.
   - Creates the system Event task and sets up the application event callback function.  
   - Creates the default network interface instance (station or AP) bound to the TCP/IP stack.  
   - Creates the Wi-Fi driver task and initializes the Wi-Fi driver.  

3. **`wifi_config_phase()`**  
   - Configures the Wi-Fi mode as Station or Access Point (WIFI<sub>MODE</sub><sub>STA</sub>/WIFI<sub>MODE</sub><sub>AP</sub>).

4. **`udp_server_init()`**  
   - Configures the socket and the UDP server address. 

For more information about the ESP32 Wi-Fi implementation, see [[4](#org38506dd)].

**Parameters:**

- **`socket_descriptor`** (`int *`): Pointer to receive the bounded socket.

- **`clientaddr`** (`struct sockaddr *`): Pointer to receive the client address.

**Return:**

-   **`ESP_OK`**: If the initialization occurs successfully.
-   **`ESP_ERR_XXX`**: If initialization fails, for more information(see [[3](#orgc9b6d8d)]).

``` C
enum WifiDataReceived wifi_receive_command_frame(commandFrame_t *command_frame, const int *socket_descriptor, struct sockaddr *clientaddr)
```

Receives and formats the UDP command data sent by the application. Since the data is received as a byte array, it must be converted into the proper types: one 32-bit integer and six 32-bit floats. The formatted data is then stored in the `commandFrame_t` structure and forwarded to the STM32.

**Parameters:**

- **`command_frame`** (`commandFrame_t *`): Constant pointer to receive the formatted commands.
- **`socket_descriptor`** (`const int *`): Bounded server socket.
- **`clientaddr`** (`struct sockaddr *`): Pointer to save client address.

**Return:**

- **`DATA_RECEIVED`**: Returned when data reception and formatting succeed.  
- **`NO_DATA`**: Returned when data reception or formatting fails.

``` C
enum WifiDataSent wifi_send_telemetry_frame(const telemetryFrame_t *telemetry_frame, const int *socket_descriptor, struct sockaddr *clientaddr)
```

Sends telemetry data back to the App.

**Parameters:**

- **`telemetry_frame`** (`telemetryFrame_t *`): Pointer with the telemetry data to be sent.
- **`socket_descriptor`** (`const int *`): Server socket.
- **`clientaddr`** (`struct sockaddr *`): Pointer to the client address.

**Return:**

- **`DATA_SENT`**: In case UDP package is successfully sent.
- **`DATA_NOT_SENT`**: In case of error.

# Bugs & Improvements

- Rename the function `spi_send_command_frame()` and add a pointer parameter to receive data.
- Add stack and heap overflow hook functions.  
- Improve the I²C callback function to include error checks and return different values instead of always returning `true`.
- Simplify the logic inside the I²C callback function (interrupt handler).

-- Script
1. Due to the required IDF architecture, all components are included, disregarding the target application. A better version would only include the components required for the specified application.
2. Currently the script relies on hard coded project names (corresponding to the ones in apps/). An improvement would be to scan the directory in apps/ and accepts the scanned project names.

-- UART 
1. A function dedicated for printing telemetry frames would be useful for future evolutions of the project.
2. Implementing a receiver may be useful for injecting data into the middle of the communication chain and enabling more comprehensive debugging.

-- FreeRTOS
1. The `utils` module contains a function `check_command_integrity` designed to check if all the fields in the command frame received are in possible values. Implementing a check before transmitting the command to the STM32 would help in making the whole system more robust.

2. The `vTask_wifi_receive_command_frame` is currently regularly checking for incoming data. A better solution seems to implement an ISR in order to save some computation power.

3. No IDLE task have been properly implemented so far. It would be great to have a power saving behaviour.

4. No behaviour is defined in case of stack overflow or any other hard fault error. Defining some is required.

# Resources

-   <a id="org8b203e6"></a> <https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/linux-macos-setup.html>
-   <a id="orgfbf6970"></a> <https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/windows-setup.html>
-   <a id="orgc9b6d8d"></a> <https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/system/esp_err.html>
-   <a id="org38506dd"></a> <https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/wifi.html>

