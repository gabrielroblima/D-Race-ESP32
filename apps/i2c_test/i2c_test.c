#include <stdio.h>
#include "i2c_slv.h"
#include "telemetry_frame.h"
#include "freertos/FreeRTOS.h"

void app_main(void)
{  
    i2c_slave_dev_handle_t slave_handle ;
    SemaphoreHandle_t p_telemetry_mutex;
    I2CSlave_cb_params_t params {
        
    } ;

    i2c_init(&slave_handle, &params) ;

    while (1) {
        printf("RX{x: %u , y: %u, z: %u}\r\n", params.telemetry_frame->accel_x, params.telemetry_frame->accel_y, params.telemetry_frame->accel_z) ;
        vTaskDelay(1) ;
    }
}