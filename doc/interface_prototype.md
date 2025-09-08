# GENERAL:
- Follow ENSICAEN's coding style
- snake_case for variables and functions
- SCREAMING_SNAKE\_CASE for constants
- camelCase for typedefs
- Comments and names in English

---

# SPI:
* `spi_init`
    - OUTPUT: `enum SPIStatus`

* `spi_receive`
    - INPUT: `dataFrame_t*`
    - OUTPUT: `enum SPIStatus`

* `spi_send`
    - INPUT: `dataFrame_t*`
    - OUTPUT: `enum SPIStatus`

# UART:
* `uart_init`
    - OUTPUT: `enum UARTStatus`

* `uart_receive`
    - OUTPUT: `enum UARTStatus`

* `uart_print_text`
    - OUTPUT: `enum UARTStatus`

* `uart_print_data_frame`
    - INPUT: `dataFrame_t*`
    - OUTPUT: `enum UARTStatus`

# WIFI:
* Function `wifi_init`
    - OUTPUT: `enum WIFIStatus`

* Function `wifi_receive`
    - OUTPUT: `enum WIFIStatus`

* Function `wifi_send`
    - INPUT: left to be defined
    - OUTPUT: `enum WIFIStatus`

---

* Struct `dataFrame_t`
    - `buttons` : `uint32_t`
    - `left_joystick_x_axis` : `float`
    - `left_joystick_y_axis` : `float`
    - `right_joystick_x_axis` : `float`
    - `right_joystick_y_axis` : `float`
    - `LT` : `float`
    - `RT` : `float`
