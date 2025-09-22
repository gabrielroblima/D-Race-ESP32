#ifndef VTASK_WIFI_SEND_TELEMETRY_FRAME_H
#define VTASK_WIFI_SEND_TELEMETRY_FRAME_H

#include <netinet/in.h>
#include "telemetry_frame.h"

typedef struct {
    int *socket_descriptor ;
    struct sockaddr *clientaddr ;
    telemetryFrame_t *frame ;
    SemaphoreHandle_t *mutex ;
} TaskWIFISendTelemetryFrame_params ;

void vTask_wifi_send_telemetry_frame(void *pvParameters) ;

#endif //VTASK_WIFI_SEND_TELEMETRY_FRAME_H
