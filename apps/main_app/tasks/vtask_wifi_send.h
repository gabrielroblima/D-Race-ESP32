#ifndef VTASK_WIFI_SEND_H
#define VTASK_WIFI_SEND_H

#include "telemetry_frame.h"
#include <netinet/in.h>

typedef struct {
    int *socket_descriptor ;
    struct sockaddr *clientaddr ;
    telemetryFrame_t *frame ;
    SemaphoreHandle_t *mutex ;
} TaskWIFISend_params ;

void vTask_wifi_send(void *pvParameters) ;

#endif //VTASK_WIFI_SEND_H