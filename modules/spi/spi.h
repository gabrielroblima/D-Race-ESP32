#ifndef SPI_H
#define SPI_H

#include <string.h>
#include "command_frame.h"
#include "driver/spi_master.h"

#define MOSI         2
#define MISO         1
#define SCLK         0
#define CS           3
#define WPIO        -1
#define HDIO        -1
#define MAXZ        -1

#define CLK          20000000
#define DUTY         128
#define MODE         0
#define QUEUE_SIZE   1

esp_err_t spi_init(spi_device_handle_t *handle) ;
esp_err_t spi_send_command_frame(spi_device_handle_t *handle, const commandFrame_t *frame) ;

#endif // SPI_H
