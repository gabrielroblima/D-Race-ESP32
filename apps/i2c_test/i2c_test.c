#include <stdio.h>
#include "i2c_slv.h"
#include "accel_frame.h"
#include "freertos/FreeRTOS.h"

void app_main(void)
{  
    i2c_slave_dev_handle_t slave_handle ;

    accelData_t accel_data = {0} ;

    i2c_init(&slave_handle, &accel_data) ;

    while (1) {
        printf("RX{x: %u , y: %u, z: %u}\r\n", accel_data.x, accel_data.y, accel_data.z) ;
        vTaskDelay(1) ;
    }
}