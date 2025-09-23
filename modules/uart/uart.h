#ifndef UART_H
#define UART_H

#include "esp_err.h"
#include "command_frame.h"

#define UART_PORT_NUM      UART_NUM_0
#define UART_BAUD_RATE     115200
#define UART_TX_PIN        21
#define UART_RX_PIN        20
#define BUF_SIZE           1024

esp_err_t uart_init() ;
esp_err_t uart_print_text(const char *string) ;
esp_err_t uart_print_data_frame(const commandFrame_t* frame) ;

#endif // UART_H
