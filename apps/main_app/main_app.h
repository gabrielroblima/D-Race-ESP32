#ifndef MAIN_APP_H
#define MAIN_APP_H

#include <netinet/in.h>
#include "esp_check.h"

esp_err_t app_init(spi_device_handle_t *spi_handle, int *socket_descriptor, struct sockaddr *clientaddr, i2c_slave_dev_handle_t *i2c_slave_handle, I2CSlave_cb_params_t *params) ;

#endif // MAIN_APP_H
