#include <stdio.h>
#include "data_frame.h"
#include "esp_flash.h"
#include "esp_system.h"
#include "global_defs.h"
#include "esp_log.h"
#include "nvs_flash.h"
#include "wifi.h"

void app_main(void)
{
    dataFrame_t data_frame ;
    ESP_ERROR_CHECK(wifi_init()) ;
    ESP_ERROR_CHECK(wifi_receive(&data_frame)) ;
}
