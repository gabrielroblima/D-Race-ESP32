#ifndef MAIN_APP_H
#define MAIN_APP_H

#include <netinet/in.h>

esp_err_t init_interfaces(spi_device_handle_t *spi_handle, int *socket_descriptor, struct sockaddr *clientaddr) ;

#endif
