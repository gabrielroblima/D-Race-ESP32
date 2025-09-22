#ifndef VTASK_WIFI_RECEIVE_COMMAND_FRAME
#define VTASK_WIFI_RECEIVE_COMMAND_FRAME

#include <netinet/in.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "command_frame.h"

typedef struct {
    int *socket_descriptor ;
    struct sockaddr *clientaddr ;
    commandFrame_t *frame ;
    SemaphoreHandle_t *mutex ;
    TaskHandle_t *task_handle ;
} TaskWIFIReceiveCommandFrame_params ;

void vTask_wifi_receive_command_frame(void *pvParameters) ;

#endif // VTASK_WIFI_RECEIVE_COMMAND_FRAME
