#ifndef WIFI_H
#define WIFI_H

#include "esp_err.h"

esp_err_t wifi_init(void);
esp_err_t wifi_receive(void);
esp_err_t wifi_send(void);

#endif // WIFI_H
