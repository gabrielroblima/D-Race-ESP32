#ifndef SPI_H
#define SPI_H

#include <string.h>
#include "driver/spi_master.h"
#include "uart.h"

#define MOSI         6
#define MISO         5
#define SCLK         4
#define CS           7

#define CLK          1000000
#define DUTY         128
#define MODE         0
#define QUEUE_SIZE   1

esp_err_t spi_init(spi_device_handle_t *handle) ;
esp_err_t spi_send(spi_device_handle_t *handle, const dataFrame_t *frame) ;

#endif //SPI_H