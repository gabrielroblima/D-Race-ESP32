#include "spi.h"
#include "vtask_spi_send_command_frame.h"

void vTask_spi_send_command_frame(void *pvParameters)
{
    TaskSPISendCommandFrame_params *parameters = (TaskSPISendCommandFrame_params*) pvParameters ;
    spi_device_handle_t *p_spi_handle = parameters -> handle ;
    commandFrame_t *p_frame = parameters -> frame ;
    SemaphoreHandle_t *p_command_mutex = parameters -> mutex ;
    for (;;) {
	xTaskNotifyWait(0, 0, NULL, portMAX_DELAY) ;
	xSemaphoreTake(*p_command_mutex, portMAX_DELAY) ;
	spi_send_command_frame(p_spi_handle, p_frame) ;
	xSemaphoreGive(*p_command_mutex) ;
    }
}
