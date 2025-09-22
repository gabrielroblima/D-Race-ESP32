#ifndef VTASK_SPI_SEND_COMMAND_FRAME_H
#define VTASK_SPI_SEND_COMMAND_FRAME_H

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "command_frame.h"

typedef struct {
    spi_device_handle_t *handle ;
    commandFrame_t *frame ;
    SemaphoreHandle_t *mutex ;
} TaskSPISendCommandFrame_params ;

void vTask_spi_send_command_frame(void *pvParameters) ;

#endif // VTASK_SPI_SEND_COMMAND_FRAME_H
