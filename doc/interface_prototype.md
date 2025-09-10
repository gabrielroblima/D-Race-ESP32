# GENERAL:
- Follow ENSICAEN's coding style
- snake_case for variables and functions
- SCREAMING_SNAKE\_CASE for constants
- camelCase for typedefs
- Comments and names in English

---

# SPI:
* `spi_init`
    - OUTPUT: `esp_err_t`

* `spi_receive`
    - INPUT: `dataFrame_t*`
    - OUTPUT: `esp_err_t`

* `spi_send`
    - INPUT: `spi_device_handle_t*, const dataFrame_t*`
    - OUTPUT: `esp_err_t`

# UART:
* `uart_init`
    - OUTPUT: `esp_err_t`

* `uart_receive`
    - OUTPUT: `esp_err_t`

* `uart_print_text`
    - INPUT: `const char*`
    - OUTPUT: `esp_err_t`

* `uart_print_data_frame`
    - INPUT: `const dataFrame_t*`
    - OUTPUT: `esp_err_t`

# WIFI:
* Function `wifi_init`
    - OUTPUT: `esp_err_t`

* Function `wifi_receive`
    - OUTPUT: `esp_err_t`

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
