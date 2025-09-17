# GENERAL:
- Follow ENSICAEN's coding style
- snake_case for variables and functions
- SCREAMING_SNAKE\_CASE for constants
- camelCase for typedefs
- Comments and names in English

---

# SPI:
* `spi_init`
    - INPUT: `spi_device_handle_t*`
    - OUTPUT: `esp_err_t`

* `spi_send`
<<<<<<< Updated upstream
    - INPUT: `dataFrame_t*`
=======
    - INPUT: `spi_device_handle_t*`, `const dataFrame_t*`
>>>>>>> Stashed changes
    - OUTPUT: `esp_err_t`

# UART:
* `uart_init`
    - INPUT: `void`
    - OUTPUT: `esp_err_t`

* `uart_print_text`
    - INPUT: `const char*`
    - OUTPUT: `esp_err_t`

* `uart_print_data_frame`
    - INPUT: `const dataFrame_t* const`
    - OUTPUT: `esp_err_t`

# WIFI:
* Function `wifi_init`
    - INPUT: `int*`, `struct sockaddr*`
    - OUTPUT: `esp_err_t`

* Function `wifi_receive`
    - INPUT: `dataFrame_t* const`, `int*`, `struct sockaddr*`
    - OUTPUT: `enum WifiDataReceived`

* Function `wifi_send`
    - INPUT: left to be defined
    - OUTPUT: `esp_err_t`

---

* Struct `dataFrame_t`
    - `buttons` : `uint32_t`
    - `WIFIleft_joystick_x_axis` : `float`
    - `left_joystick_y_axis` : `float`
    - `right_joystick_x_axis` : `float`
    - `right_joystick_y_axis` : `float`
    - `LT` : `float`
    - `RT` : `float`
