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

    //Initialize NVS
    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
      ESP_ERROR_CHECK(nvs_flash_erase());
      ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    ESP_LOGI(TAG, "ESP_WIFI_MODE_AP");

    ESP_ERROR_CHECK(wifi_init()) ;
}
