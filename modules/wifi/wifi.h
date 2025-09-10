#ifndef WIFI_H
#define WIFI_H

#include "data_frame.h"
#include "esp_err.h"

#define TAG "wifi station"

typedef const char* esp_event_base_t ;

esp_err_t wifi_init(void) ;
esp_err_t wifi_receive(dataFrame_t *const df) ;
esp_err_t wifi_send(const dataFrame_t *const df) ;

#endif // WIFI_H
