#include <stdio.h>
#include "data_frame.h"
#include "spi.h"
#include "uart.h"

void app_main(void)
{
    if ( uart_init() != ESP_OK) {
        exit(-1) ;
    }

    dataFrame_t data_frame = {0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF} ;
    spi_device_handle_t handle ;

    if ( spi_init(&handle) != ESP_OK) {
        exit(-1) ;
    }

    while ( 1) {

        if ( spi_send(&handle, &data_frame) != ESP_OK) {
            exit(-1) ;
        }
        dataFrame_t rx = {0} ;
        vTaskDelay(1000 / portTICK_PERIOD_MS) ;
    }
}