#include "wifi.h"
#include <string.h>

/*******************udpserver*****************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

/* Server's port number, listen at 3333 */
#define SERVPORT 3333


/*******************esp32 stuff*****************/

#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_mac.h"
#include "esp_wifi.h"
#include "esp_event.h"
#include "esp_log.h"
#include "nvs_flash.h"

#include "lwip/err.h"
#include "lwip/sys.h"

#define DRACE_ESP_WIFI_SSID      CONFIG_ESP_WIFI_SSID
#define DRACE_ESP_WIFI_PASS      CONFIG_ESP_WIFI_PASSWORD
#define DRACE_ESP_WIFI_CHANNEL   CONFIG_ESP_WIFI_CHANNEL
#define DRACE_MAX_STA_CONN       CONFIG_ESP_MAX_STA_CONN

#if CONFIG_ESP_GTK_REKEYING_ENABLE
#define DRACE_GTK_REKEY_INTERVAL CONFIG_ESP_GTK_REKEY_INTERVAL
#else
#define DRACE_GTK_REKEY_INTERVAL 0
#endif

static void NVS_init(void) ;
static int data_formatting(dataFrame_t* const df, const char* const udp_data) ;
static void wifi_init_phase(void) ;
static void wifi_config_phase(void) ;
static void wifi_event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data) ;
static void udp_server(dataFrame_t* const df) ;

esp_err_t wifi_init(void)
{
    NVS_init() ;
    wifi_init_phase() ;
    wifi_config_phase() ;
    return ESP_OK ;
}

esp_err_t wifi_receive(dataFrame_t *const df)
{
    udp_server(df) ;
    return ESP_OK ;
}

esp_err_t wifi_send(const dataFrame_t *const df)
{
    return ESP_OK ;
}

static void NVS_init(void)
{
    esp_err_t ret = nvs_flash_init() ;
    if ( ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND ) {
      ESP_ERROR_CHECK(nvs_flash_erase()) ;
      ret = nvs_flash_init() ;
    }
    ESP_ERROR_CHECK(ret) ;
}

static int data_formatting(dataFrame_t* const df, const char* const udp_data)
{
  return sscanf(udp_data, "%lu %f %f %f %f %f %f",
                &df->buttons,
                &df->left_joystick_x_axis ,
                &df->left_joystick_y_axis ,
                &df->right_joystick_x_axis ,
                &df->right_joystick_y_axis ,
                &df->LT,
                &df->RT) ;
}

static void wifi_init_phase(void)
{
    ESP_LOGI(TAG, "ESP_WIFI_MODE_AP") ;

    ESP_ERROR_CHECK(esp_netif_init()) ;
    ESP_ERROR_CHECK(esp_event_loop_create_default()) ;
    esp_netif_create_default_wifi_ap() ;

    wifi_init_config_t cfg = WIFI_INIT_CONFIG_DEFAULT() ;
    ESP_ERROR_CHECK(esp_wifi_init(&cfg)) ;

    ESP_ERROR_CHECK(esp_event_handler_instance_register(WIFI_EVENT,
                                                        ESP_EVENT_ANY_ID,
                                                        &wifi_event_handler,
                                                        NULL,
                                                        NULL)) ;
}


static void wifi_config_phase(void)
{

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
    if (strlen(DRACE_ESP_WIFI_PASS) == 0) {
        wifi_config.ap.authmode = WIFI_AUTH_OPEN;
    }

    ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_AP)) ;
    ESP_ERROR_CHECK(esp_wifi_set_config(WIFI_IF_AP, &wifi_config)) ;
    ESP_ERROR_CHECK(esp_wifi_start()) ;

      ESP_LOGI(TAG, "wifi_init_softap finished. SSID:%s password:%s channel:%d",
              DRACE_ESP_WIFI_SSID, DRACE_ESP_WIFI_PASS, DRACE_ESP_WIFI_CHANNEL) ;
}

static void wifi_event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data)
{
    if (event_id == WIFI_EVENT_AP_STACONNECTED) {
        wifi_event_ap_staconnected_t* event = (wifi_event_ap_staconnected_t*) event_data;
        ESP_LOGI(TAG, "station "MACSTR" join, AID=%d",
                MAC2STR(event->mac), event->aid);
    } else if (event_id == WIFI_EVENT_AP_STADISCONNECTED) {
        wifi_event_ap_stadisconnected_t* event = (wifi_event_ap_stadisconnected_t*) event_data ;
    ESP_LOGI(TAG, "station "MACSTR" leave, AID=%d, reason=%d",
             MAC2STR(event->mac), event->aid, event->reason) ;
    }
}

/*
 * https://www.tenouk.com/Module41a.html
 */
static void udp_server(dataFrame_t* const df)
{
    /* Variable and structure definitions. */
    int socket_descriptor, rc ;
    struct sockaddr_in serveraddr, clientaddr ;
    int clientaddrlen = sizeof(clientaddr) ;
    int serveraddrlen = sizeof(serveraddr) ;
    char buffer[100] ;
    char *bufptr = buffer ;
    int buflen = sizeof(buffer) ;

    /* get a socket descriptor */
    if( (socket_descriptor = socket(AF_INET, SOCK_DGRAM, 0)) < 0 ) {
        perror("UDP server - socket() error") ;
        exit(-1) ;
    }
    else {
        printf("UDP server - socket() is OK\n") ;
    }
    printf("UDP server - try to bind...\n") ;

    /* bind to address */
    memset(&serveraddr, 0x00, serveraddrlen) ;
    serveraddr.sin_family = AF_INET ;
    serveraddr.sin_port = htons(SERVPORT) ;
    serveraddr.sin_addr.s_addr = htonl(INADDR_ANY) ;
    if( (rc = bind(socket_descriptor, (struct sockaddr *)&serveraddr, serveraddrlen)) < 0 )
    {
        perror("UDP server - bind() error") ;
        close(socket_descriptor) ;
        /* If something wrong with socket(), just exit lol */
        exit(-1) ;
    }

    else {
        printf("UDP server - bind() is OK\n") ;
    }
    printf("Using IP %s and port %d\n", inet_ntoa(serveraddr.sin_addr), SERVPORT) ;
    printf("UDP server - Listening...\n") ;

    while(1) {

      rc = recvfrom(socket_descriptor, buffer, buflen, 0, (struct sockaddr *)&clientaddr,(socklen_t *) &clientaddrlen) ;

      if( rc < 0 ) {
          perror("UDP Server - recvfrom() error") ;
          close(socket_descriptor) ;
          exit(-1) ;
      }
      else {
          printf("UDP Server - recvfrom() is OK...\n") ;
      }

      printf("UDP Server received the following:\n \"%s\" message\n", buffer) ;

      if( !(NUMBER_OF_DATAFRAME_FIELDS == data_formatting(df, buffer)) ) {
        printf("Data formatting failed ! ") ;
        /* exit(-1) ; */
      }


      printf("from port %d and address %s.\n", ntohs(clientaddr.sin_port),
      inet_ntoa(clientaddr.sin_addr)) ;

      printf("UDP Server replying to the stupid UDP client...\n") ;
      rc = sendto(socket_descriptor, bufptr, buflen, 0, (struct sockaddr *)&clientaddr, clientaddrlen) ;
      if( rc < 0 ) {
          perror("UDP server - sendto() error") ;
          close(socket_descriptor) ;
          exit(-1) ;
      }
      else {
        printf("UDP Server - sendto() is OK...\n") ;
      }

    }

    close(socket_descriptor) ;
    exit(0) ;
}
