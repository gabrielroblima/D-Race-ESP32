#include "wifi.h"
#include "global_defs.h"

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

static void wifi_init_phase(void) ;
static void wifi_config_phase(void) ;
static void wifi_event_handler(void* arg, esp_event_base_t event_base, int32_t event_id, void* event_data) ;

esp_err_t wifi_init(void)
{
    wifi_init_phase() ;
    wifi_config_phase() ;
    return ESP_OK ;
}

static void wifi_init_phase(void)
{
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
