
# Table of Contents

1.  [Description](#org0fcfc06)
2.  [Dependencies](#orgc93142e)
3.  [Installation](#orgc716e36)
4.  [Usage](#org5e3369e)
5.  [Wi-Fi](#org3766f42)
    1.  [`esp_err_t wifi_init(int *socket_descriptor, struct sockaddr *clientaddr)`](#org2dc4892)
    2.  [`enum WifiDataReceived wifi_receive(dataFrame_t *const df, int *socket_descriptor, struct sockaddr *clientaddr)`](#org4d3eb1f)
    3.  [`enum WifiDataSent wifi_send(telemetryFrame_t *telemetry_frame, const int* const socket_descriptor, struct sockaddr* const clientaddr)`](#orgeac5f5b)
6.  [Authors and acknowledgment](#org86c2850)
7.  [Resources](#orge5484d6)



<a id="org0fcfc06"></a>

# Description

This repository aims to develop the ESP32  part of the D-RACE project, that is assuring the connection between the computer App and the car.

This involves the following tasks:

-   Creating the Wi-Fi based wireless local network (WLAN);
-   Embedding an UDP server into the ESP32 so it can receive the controller commands;
-   Ensuring the right data format for the communication with the STM32;
-   Transmitting the commands to the STM32 using the SPI protocol;
-   Receiving the telemetry data from the STM32 using the I2C protocol;
-   Sending telemetry data back to the computer via Wi-Fi in UDP packets.

This documentation refers to version 2.0 of our project and was made on the 21/09/25.
The ESP32 version used was ESP32-C3 DevKitC 02, and the idf.py utility version was ESP-IDF v6.0-dev-2039-g2044fba6e7.


<a id="orgc93142e"></a>

# Dependencies

1.  [![My Skills](https://skillicons.dev/icons?i=git)](https://skillicons.dev) Git;
2.  [![My Skills](https://skillicons.dev/icons?i=bash)](https://skillicons.dev) Bash;
3.  [![My Skills](https://skillicons.dev/icons?i=python)](https://skillicons.dev) Python;
4.  [![My Skills](https://skillicons.dev/icons?i=c)](https://skillicons.dev) A C compiler;
5.  [![My Skills](https://skillicons.dev/icons?i=emacs)](https://skillicons.dev) Emacs (optional);
6.  idf.py (see [[1](#org8b203e6)] for Linux/MacOS and [[2](#orgfbf6970)] for Windows);

**Note** this project was entirely developed in Linux machines, Windows/MacOS users might face some sharp edges!


<a id="orgc716e36"></a>

# Installation

1.  First you need to `git clone` this repository locally by either SSH or HTML;
    -   SSH: `git clone git@gitlab.ecole.ensicaen.fr:lima-de-medeiros/d-race-esp32.git`
    -   HTML: `git clone https://gitlab.ecole.ensicaen.fr/lima-de-medeiros/d-race-esp32.git`
2.  You also need to have *idf.py* installed (see [[1](#org8b203e6)], [[2](#orgfbf6970)]);
3.  The script **idfx.sh** was created to help with compilation/configuration;
    -   It exposes the main compilation options of idf.py, for a more detailed explanation see [[1](#org8b203e6)].
    -   **Note 1:** At least on Linux, you need to give permission to the script to be executed by doing `chmod +x idfx.sh`;
    -   **Note 2:** In this repository, there are many compilation targets, organized in the **apps/** directory;
    -   **Note 3:** The functions that actually implement the features are organized in the **modules/** folder;
    -   **Note 4:** It is also necessary to know the "label" of your ESP32 after it is connected to your PC, for us in Linux it normally was `/dev/ttyUSB0`;
4.  An example of the `idfx.sh` script usage would be `./idfx.sh $APP_NAME$ -p $ESP32_LABEL$ $COMMAND$` where
    -   `$APP_NAME$` is one of the folders contained in **apps/** provided that there is .c file with an `app_main` function inside;
    -   `$ESP32_LABEL$` is the device name your PC gives to the connected ESP32;
    -   `$COMMAND$` is one of the values `(build|menuconfig|flash|monitor|clean)`;
    -   *Do not forget to import idf.py into your environment, or else you will not be able to compile* (see [[1](#org8b203e6)]);
    -   If you are not still not sure how to use the script, just try `./idfx.py` and some examples will be given ;)
5.  After running the previous command with the `build` command, you can `flash` it to your ESP32 and see it being run into the ESP32 by using the `monitor` option;


<a id="org5e3369e"></a>

# Usage

-   After running it as explained in the previous section, you should see the **myssid** network created by the ESP32;
-   You can change the Wi-Fi network name by using the `menuconfig` in the *Wi-Fi configuration* menu;
-   After you `monitor`, the ESP32 shows its IP, normally *192.168.4.1*;
-   The configured port in wifi.c is set to *3333*;
-   The ESP32 monitor shows some data when a new user connects;
-   In case you run the main program, some confirmation messages will be shown after such as `wi-fi initialized`, `spi initializes`, etc;
-   In case the program works successfully hopefully no watch dogs or reboots will happen ;);
-   Finally, after connecting in the ESP32 network everything will be set to receive the controller commands and send the telemetry data.


<a id="org3766f42"></a>

# Wi-Fi

Three functions compose the Wi-Fi module:


<a id="org2dc4892"></a>

## `esp_err_t wifi_init(int *socket_descriptor, struct sockaddr *clientaddr)`

Initializes and configures the Wi-Fi and UDP server, which is done in 4 steps:

1.  `NVS_init()`
    Initialize the default non-volatile storage (NVS) partition.
2.  `wifi_init_phase()`
    -   Creates an LwIP core task and initialize LwIP-related work;
    -   Creates a system Event task and initialize an application event's callback function;
    -   Creates default network interface instance binding station or AP with TCP/IP stack;
    -   Creates the Wi-Fi driver task and initialize the Wi-Fi driver.
3.  `wifi_config_phase()`
    -   Configures the Wi-Fi mode as station or AP (WIFI<sub>MODE</sub><sub>STA</sub>/WIFI<sub>MODE</sub><sub>AP</sub>).
4.  `udp_server_init()`
    
    -   Configures socket and UDP server address.
    
    For more information of the ESP32 Wi-Fi implementation see [[4](#org38506dd)].
    **Parameters:**
5.  `int *socket_descriptor`
    Pointer to receive the bounded socket;
6.  `struct sockaddr *clientaddr`
    Pointer to receive the client address;

**Return:**

-   `ESP_OK`
    If the initialization occurs successfully.
-   `ESP_ERR_XXX`
    If initialization fails, for more information(see [[3](#orgc9b6d8d)]).


<a id="org4d3eb1f"></a>

## `enum WifiDataReceived wifi_receive(dataFrame_t *const df, int *socket_descriptor, struct sockaddr *clientaddr)`

Receives and formats the UDP data commands sent by the App.

Formatting is important since data is received as an array of bytes that later need to be transmitted as one 32 bits integer and 6 32 bits floats.
The received data is then formatted into the struct `dataFrame_t` and is afterwards sent to the STM32.

**Parameters:**

-   `dataFrame_t *const df` Constant pointer to receive the formatted commands;
-   `int *socket_descriptor` Bounded server socket.
-   `struct sockaddr *clientaddr` Pointer to save client address.

**Return:**

-   `DATA_RECEIVED` In case reception and formatting of data were successful.
-   `NO_DATA` In formatting or data reception failed.


<a id="orgeac5f5b"></a>

## `enum WifiDataSent wifi_send(telemetryFrame_t *telemetry_frame, const int* const socket_descriptor, struct sockaddr* const clientaddr)`

Sends telemetry data back to the App.

**Parameters:**

-   `telemetryFrame_t *telemetry_frame` Pointer with the telemetry data to be sent;
-   `const int* const socket_descriptor` Server socket;
-   `struct sockaddr* const clientaddr` Pointer to the client address.

**Return:**

-   `DATA_SENT` In case UDP package is successfully sent;
-   `DATA_NOT_SENT` In case of error.


<a id="org86c2850"></a>

# Authors and acknowledgment

I would like to thank each one of my comrades for their commitment to this project, it was really fun being able to get in contact with so many concepts and technologies.
If we were able to accomplish so much it was without a doubt because of their talents.

-   Francisco Italo GUEDES CARVALHO;
-   Gabriel Roberto LIMA;
-   Alan LIMA DE MEDEIROS;
-   Louis Antoine Quentin GODEY;
-   Adnan EL AYADI.


<a id="orge5484d6"></a>

# Resources

-   <a id="org8b203e6"></a> <https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/linux-macos-setup.html>
-   <a id="orgfbf6970"></a> <https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/windows-setup.html>
-   <a id="orgc9b6d8d"></a> <https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-reference/system/esp_err.html>
-   <a id="org38506dd"></a> <https://docs.espressif.com/projects/esp-idf/en/stable/esp32/api-guides/wifi.html>

