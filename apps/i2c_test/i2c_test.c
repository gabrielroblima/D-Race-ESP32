#include <stdio.h>
#include "i2c_slv.h"
#include "telemetry_frame.h"
#include "freertos/FreeRTOS.h"

void app_main(void)
{  
    i2c_slave_dev_handle_t slave_handle ;

    telemetryFrame_t rx = {0} ;

    i2c_init(&slave_handle, &rx) ;

    while (1) {
        printf("RX{x: %u , y: %u, z: %u}\r\n", rx.accel_x, rx.accel_y, rx.accel_z) ;
        vTaskDelay(1) ;
    }
}