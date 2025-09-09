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
    dataFrame_t data_frame ;
    if ( uart_init() != ESP_OK) {
        exit(-1) ;
    }
    const char *text = "Hello UART World!\r\n" ;
    uart_print_text(text) ;
}
