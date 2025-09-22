#include <stdlib.h>
#include <string.h>
#include "esp_event.h"
#include "esp_log.h"
#include "esp_mac.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lwip/err.h"
#include "lwip/sys.h"
#include "nvs_flash.h"
#include "wifi.h"

#define SERVPORT 3333

#if CONFIG_ESP_GTK_REKEYING_ENABLE
#define DRACE_GTK_REKEY_INTERVAL CONFIG_ESP_GTK_REKEY_INTERVAL
#else
#define DRACE_GTK_REKEY_INTERVAL 0
#endif

static esp_err_t NVS_init(void) ;
static void format_command(commandFrame_t *command_frame, const uint8_t *udp_data) ;
static esp_err_t wifi_init_phase(void) ;
static esp_err_t wifi_config_phase(void) ;
static void wifi_event_handler(void *arg, esp_event_base_t event_base, int32_t event_id, void *event_data) ;
static esp_err_t udp_server_init(int *socket_descriptor, struct sockaddr *clientaddr) ;

esp_err_t wifi_init(int *socket_descriptor, struct sockaddr *clientaddr)
{
    esp_err_t status ;
    status = NVS_init() ;
    if ( status != ESP_OK) {
        return status ;
    }
    status = wifi_init_phase() ;
    if ( status != ESP_OK) {
        return status ;
    }
    status = wifi_config_phase() ;
    if ( status != ESP_OK) {
        return status ;
    }
    status = udp_server_init(socket_descriptor, clientaddr) ;
    if ( status != ESP_OK) {
        return status ;
    }
    return ESP_OK ;
}

enum WifiDataReceived wifi_receive_command_frame(commandFrame_t *command_frame, const int *socket_descriptor, struct sockaddr *clientaddr)
{
    uint8_t buffer[28] ;
    int rcv_length ;
    int clientaddrlen = sizeof(*clientaddr) ;
    rcv_length = recvfrom(*socket_descriptor, (void*) buffer, sizeof(buffer), 0, clientaddr, (socklen_t *) &clientaddrlen) ;
    if( rcv_length > 0) {
        format_command(command_frame, (const uint8_t*) buffer) ;
        return DATA_RECEIVED ;
    }
    return NO_DATA ;
}

enum WifiDataSent wifi_send_telemetry_frame(const telemetryFrame_t *telemetry_frame, const int *socket_descriptor, struct sockaddr *clientaddr)
{
    int trs_length ;
    trs_length = sendto(*socket_descriptor, telemetry_frame, sizeof(*telemetry_frame), 0, clientaddr, sizeof(*clientaddr)) ;

    if( trs_length < 0) {
        return DATA_NOT_SENT ;
    }
    return DATA_SENT ;
}

static esp_err_t NVS_init(void)
{
    esp_err_t status = nvs_flash_init() ;
    if ( status == ESP_ERR_NVS_NO_FREE_PAGES || status == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        nvs_flash_erase() ;
        status = nvs_flash_init() ;
    }
    return status ;
}

static void format_command(commandFrame_t *command_frame, const uint8_t *udp_data)
{
    memcpy((void *) &(command_frame->buttons), udp_data, sizeof(uint32_t)) ;
    memcpy((void *) &(command_frame->left_joystick_x_axis), udp_data+4, sizeof(float)) ;
    memcpy((void *) &(command_frame->left_joystick_y_axis), udp_data+8, sizeof(float)) ;
    memcpy((void *) &(command_frame->right_joystick_x_axis), udp_data+12, sizeof(float)) ;
    memcpy((void *) &(command_frame->right_joystick_y_axis), udp_data+16, sizeof(float)) ;
    memcpy((void *) &(command_frame->LT), udp_data+20, sizeof(float)) ;
    memcpy((void *) &(command_frame->RT), udp_data+24, sizeof(float)) ;
}

static esp_err_t wifi_init_phase(void)
{
    esp_err_t status ;
    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT() ;
    ESP_LOGI(TAG, "ESP_WIFI_MODE_AP") ;

    status = esp_netif_init() ;
    if ( status != ESP_OK) {
        return status ;
    }

    status = esp_event_loop_create_default() ;        
    if ( status != ESP_OK) {
        return status ;
    }
    esp_netif_create_default_wifi_ap() ;
    status = esp_wifi_init(&cfg) ;
    if ( status != ESP_OK) {
        return status ;
    }
    status = esp_event_handler_instance_register(WIFI_EVENT, ESP_EVENT_ANY_ID, &wifi_event_handler, NULL, NULL) ;
    return status ;
}

static esp_err_t wifi_config_phase(void)
{
    esp_err_t status ;
    wifi_config_t wifi_config = {
        .ap = {
            .ssid = DRACE_ESP_WIFI_SSID,
            .ssid_len = strlen(DRACE_ESP_WIFI_SSID),
            .channel = DRACE_ESP_WIFI_CHANNEL,
            .password = DRACE_ESP_WIFI_PASS,
            .max_connection = DRACE_MAX_STA_CONN,
            .pmf_cfg = {
                    .required = true,
            },
#ifdef CONFIG_ESP_WIFI_BSS_MAX_IDLE_SUPPORT
            .bss_max_idle_cfg = {
                .period = WIFI_AP_DEFAULT_MAX_IDLE_PERIOD,
                .protected_keep_alive = 1,
            },
#endif
            .gtk_rekey_interval = DRACE_GTK_REKEY_INTERVAL,
        },
    } ;
    if ( strlen(DRACE_ESP_WIFI_PASS) == 0) {
        wifi_config.ap.authmode = WIFI_AUTH_OPEN ;
    }
    status = esp_wifi_set_mode(WIFI_MODE_AP) ;
    if ( status != ESP_OK) {
        return status ;
    }
    status = esp_wifi_set_config(WIFI_IF_AP, &wifi_config) ;
    if ( status != ESP_OK) {
        return status ;
    }
    status = esp_wifi_start() ;
    if ( status != ESP_OK) {
        return status ;
    }
    ESP_LOGI(TAG, "wifi_init_softap finished. SSID:%s password:%s channel:%d", DRACE_ESP_WIFI_SSID, DRACE_ESP_WIFI_PASS, DRACE_ESP_WIFI_CHANNEL) ;
    return ESP_OK ;
}

static void wifi_event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data)
{
    wifi_event_ap_staconnected_t *event_connected ;
    wifi_event_ap_stadisconnected_t *event_disconnected ;
    if ( event_id == WIFI_EVENT_AP_STACONNECTED) {
        event_connected = (wifi_event_ap_staconnected_t*) event_data ;
        ESP_LOGI(TAG, "station "MACSTR" join, AID=%d", MAC2STR(event_connected->mac), event_connected->aid) ;
    } else if ( event_id == WIFI_EVENT_AP_STADISCONNECTED) {
        event_disconnected = (wifi_event_ap_stadisconnected_t*) event_data ;
    ESP_LOGI(TAG, "station "MACSTR" leave, AID=%d, reason=%d", MAC2STR(event_disconnected->mac), event_disconnected->aid, event_disconnected->reason) ;
    }
}

static esp_err_t udp_server_init(int *socket_descriptor, struct sockaddr *clientaddr)
{
    struct sockaddr_in serveraddr ;
    int rcv_length ;
    int serveraddrlen = sizeof(serveraddr) ;
    int flags ;
    if( (*socket_descriptor = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("UDP server - socket() error") ;
        return ESP_FAIL ;
    }
    flags = fcntl(*socket_descriptor, F_GETFL, 0) ;
    fcntl(*socket_descriptor, F_SETFL, flags | O_NONBLOCK) ;
    memset(&serveraddr, 0x00, serveraddrlen) ;
    serveraddr.sin_family = AF_INET ;
    serveraddr.sin_port = htons(SERVPORT) ;
    serveraddr.sin_addr.s_addr = htonl(INADDR_ANY) ;
    if( (rcv_length = bind(*socket_descriptor, (struct sockaddr *)&serveraddr, serveraddrlen)) < 0) {
        perror("UDP server - bind() error") ;
        close(*socket_descriptor) ;
        return ESP_FAIL ;
    }
    return ESP_OK ;
}
