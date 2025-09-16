#include "vtask_wifi_receive.h"
#include "wifi.h"

void vTask_wifi_receive(void *pvParameters)
{
    TaskWIFIReceive_params *parameters = (TaskWIFIReceive_params*) pvParameters ;
    int *p_socket_descriptor = parameters -> socket_descriptor ;
    struct sockaddr *p_client_address = parameters -> clientaddr ;
    dataFrame_t *p_command = parameters -> frame ;
    SemaphoreHandle_t *p_command_mutex = parameters -> mutex ;
    TaskHandle_t *p_task_spi_send_handle = parameters -> task_handle ;
    dataFrame_t wifi_frame_rcv ;
    enum WifiDataReceived wifi_status ;
    for (;;) {
        wifi_status = wifi_receive(&wifi_frame_rcv, p_socket_descriptor, p_client_address) ;
        if ( wifi_status == DATA_RECEIVED) {
            xSemaphoreTake(*p_command_mutex, portMAX_DELAY) ;
            memcpy(p_command, (const void *) &wifi_frame_rcv, sizeof(dataFrame_t)) ;
	        xSemaphoreGive(*p_command_mutex) ;
	        xTaskNotify(*p_task_spi_send_handle, 1, eSetValueWithOverwrite) ;
	    }
    }
}
