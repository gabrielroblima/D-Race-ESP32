#include <string.h>
#include "global_defs.h"
#include "uart.h"
#include "driver/uart.h"

esp_err_t uart_init()
{
    esp_err_t status ;
    uart_config_t uart_config = {
        .baud_rate = UART_BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .rx_flow_ctrl_thresh = 122,
    } ;
    status = uart_driver_install(UART_PORT_NUM, BUF_SIZE*2, 0, 0, NULL, 0) ;
    if ( status != ESP_OK) {
        return status ;
    }
    status = uart_param_config(UART_PORT_NUM, &uart_config) ;
    if ( status != ESP_OK) {
        return status ;
    }
    status = uart_set_pin(UART_PORT_NUM, UART_TX_PIN, UART_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE) ;
    if ( status != ESP_OK) {
        return status ;
    }
    return ESP_OK ;
}

esp_err_t uart_print_text(const char* string)
{
    int status = uart_write_bytes(UART_PORT_NUM, string, strlen(string)) ;
    if ( status < 0) {
        return ESP_ERR_INVALID_ARG ;
    } else if ( status != strlen(string)) {
        return ESP_FAIL ;
    }
    return ESP_OK ;
}

esp_err_t uart_print_data_frame(const dataFrame_t* const frame)
{
    char text[MAX_STRING_LENGTH] ;
    int status = sprintf(text, "dataFrame_t:\r\n    -buttons: %ld\r\n    -left_joystick_x_axis: %f\r\n    -left_joystick_y_axis: %f\r\n    -right_joystick_x_axis: %f\r\n    -right_joystick_y_axis: %f\r\n    -LT: %f\r\n    -RT: %f\r\n",
		    frame -> buttons,
		    frame -> left_joystick_x_axis,
		    frame -> left_joystick_y_axis,
		    frame -> right_joystick_x_axis,
		    frame -> right_joystick_y_axis,
		    frame -> LT,
		    frame -> RT) ;
    if ( status < 0) {
        return ESP_FAIL ;
    }
    return uart_print_text((const char*) text) ;
}
