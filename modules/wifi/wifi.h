#ifndef WIFI_H
#define WIFI_H

#include <netinet/in.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include "data_frame.h"
#include "telemetry_frame.h"
#include "esp_err.h"

#define TAG "wifi station"

#define DRACE_ESP_WIFI_SSID      CONFIG_ESP_WIFI_SSID
#define DRACE_ESP_WIFI_PASS      CONFIG_ESP_WIFI_PASSWORD
#define DRACE_ESP_WIFI_CHANNEL   CONFIG_ESP_WIFI_CHANNEL
#define DRACE_MAX_STA_CONN       CONFIG_ESP_MAX_STA_CONN

enum WifiDataReceived {DATA_RECEIVED, NO_DATA} ;
enum WifiDataSent {DATA_SENT, DATA_NOT_SENT} ;

typedef const char* esp_event_base_t ;

esp_err_t wifi_init(int *socket_descriptor, struct sockaddr *clientaddr) ;
enum WifiDataReceived wifi_receive(dataFrame_t *const df, int *socket_descriptor, struct sockaddr *clientaddr) ;
enum WifiDataSent wifi_send(const telemetryFrame_t *const telemetry_frame, const int* const socket_descriptor, struct sockaddr* const clientaddr) ;

#endif // WIFI_H
