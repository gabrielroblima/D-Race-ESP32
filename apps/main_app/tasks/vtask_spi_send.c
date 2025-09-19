#include "spi.h"
#include "vtask_spi_send.h"

void vTask_spi_send(void *pvParameters)
{
    TaskSPISend_params *parameters = (TaskSPISend_params*) pvParameters ;
    spi_device_handle_t *p_spi_handle = parameters -> handle ;
    dataFrame_t *p_frame = parameters -> frame ;
    SemaphoreHandle_t *p_command_mutex = parameters -> mutex ;
    for (;;) {
	    xTaskNotifyWait(0, 0, NULL, portMAX_DELAY) ;
	    xSemaphoreTake(*p_command_mutex, portMAX_DELAY) ;
	    spi_send(p_spi_handle, p_frame) ;
	    xSemaphoreGive(*p_command_mutex) ;
    }
}
