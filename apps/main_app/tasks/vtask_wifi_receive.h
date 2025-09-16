#ifndef VTASK_WIFI_RECEIVE
#define VTASK_WIFI_RECEIVE

#include <netinet/in.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "data_frame.h"

typedef struct {
    int *socket_descriptor ;
    struct sockaddr *clientaddr ;
    dataFrame_t *frame ;
    SemaphoreHandle_t *mutex ;
    TaskHandle_t *task_handle ;
} TaskWIFIReceive_params ;

void vTask_wifi_receive(void *pvParameters) ;

#endif
