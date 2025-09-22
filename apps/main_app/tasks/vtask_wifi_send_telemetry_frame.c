#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "vtask_wifi_send_telemetry_frame.h"
#include "wifi.h"

void vTask_wifi_send_telemetry_frame(void *pvParameters) {
    TaskWIFISendTelemetryFrame_params *parameters = (TaskWIFISendTelemetryFrame_params*) pvParameters ;
    int *p_socket_descriptor = parameters -> socket_descriptor ;
    struct sockaddr *p_client_address = parameters -> clientaddr ;
    telemetryFrame_t *p_telemetry = parameters -> frame ;
    SemaphoreHandle_t *p_telemetry_mutex = parameters -> mutex ;
    enum WifiDataSent wifi_status ;
    telemetryFrame_t wifi_frame ;
    for(;;) {
        if ( xTaskNotifyWait(0, 0, NULL, 0) == pdTRUE) {
            xSemaphoreTake(*p_telemetry_mutex, portMAX_DELAY) ;
            memcpy(&wifi_frame, (const void *) p_telemetry, sizeof(telemetryFrame_t)) ;
            xSemaphoreGive(*p_telemetry_mutex) ;
        }
        wifi_status = wifi_send_telemetry_frame(&wifi_frame, p_socket_descriptor, p_client_address) ; // wifi_status unchecked in this version. Needs to be improved
    }
}
