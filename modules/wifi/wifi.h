#ifndef WIFI_H
#define WIFI_H

#include "data_frame.h"
#include "esp_err.h"

typedef const char* esp_event_base_t ;

esp_err_t wifi_init(void) ;
esp_err_t wifi_receive(dataFrame_t *const df) ;
esp_err_t wifi_send(const dataFrame_t *const df) ;

void _wifi_init_phase(void);
void _event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data) ;

#endif // WIFI_H
