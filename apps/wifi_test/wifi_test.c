#include <stdio.h>
#include <freertos/FreeRTOS.h>
#include "telemetry_frame.h"
#include "esp_flash.h"
#include "esp_system.h"
#include "global_defs.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "wifi.h"

void app_main(void)
{
    dataFrame_t df = {0};
    telemetryFrame_t tf = {0, 1, 2};
    int socket_descriptor ;
    struct sockaddr clientaddr ;

    wifi_init(&socket_descriptor, &clientaddr) ;
    /* ESP_ERROR_CHECK(wifi_receive(&data_frame)) ; */
    printf("Hello\n") ;
    /* wifi_receive(&df, &socket_descriptor, &clientaddr) ; */
    while(1) {
        wifi_receive(&df, &socket_descriptor, &clientaddr) ;
        wifi_send(&tf, &socket_descriptor, &clientaddr) ;
        vTaskDelay(1) ;
    }
}
