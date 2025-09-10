#include <stdio.h>
#include "data_frame.h"
#include "esp_flash.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdkconfig.h"
#include "uart.h"

void app_main(void)
{
    dataFrame_t data_frame = {852, 1.1, 1.2, 1.3, 1.4, 1.5, 1.6} ;
    if ( uart_init() != ESP_OK) {
        exit(-1) ;
    }
    const char *text = "Hello UART World!\r\n" ;
    uart_print_text(text) ;
    uart_print_data_frame(&data_frame) ;
}
