#ifndef VTASK_SPI_SEND_H
#define VTASK_SPI_SEND_H

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "data_frame.h"

typedef struct {
    spi_device_handle_t *handle ;
    dataFrame_t *frame ;
    SemaphoreHandle_t *mutex ;
} TaskSPISend_params ;

void vTask_spi_send(void *pvParameters) ;

#endif // VTASK_SPI_SEND_H
