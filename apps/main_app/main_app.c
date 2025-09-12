#include "data_frame.h"
#include "esp_log.h"
#include "esp_flash.h"
#include "esp_system.h"
#include "nvs_flash.h"
#include "spi.h"
#include "uart.h"
#include "wifi.h"

#include "main_app.h"

void app_main(void)
{
    dataFrame_t wifi_frame_rcv ;
    spi_device_handle_t spi_handle ;
    int socket_descriptor ;
    struct sockaddr clientaddr ;
    if ( init_interfaces(&spi_handle, &socket_descriptor, &clientaddr) != ESP_OK) {
        exit(-1) ;
    }
    while ( 1) {
        if ( wifi_receive(&wifi_frame_rcv, &socket_descriptor, &clientaddr) != ESP_OK) {
            exit(-1) ;
        }
        uart_print_data_frame(&wifi_frame_rcv) ;
        // Add checks on received values (?)
        if ( spi_send(&spi_handle, (dataFrame_t* const) &wifi_frame_rcv) != ESP_OK) {
            exit(-1) ;
        }
    }
}

esp_err_t init_interfaces(spi_device_handle_t *spi_handle, int *socket_descriptor, struct sockaddr *clientaddr)
{
    esp_err_t status ;

    /* UART init */
    status = uart_init() ;  
    if ( status != ESP_OK) {  
        return status ;  
    }  
    uart_print_text("UART initialized.\r\n") ;  
    
    /* SPI init */
    status = spi_init(spi_handle) ;  
    if ( status != ESP_OK) {  
        return status ;  
    }  
    uart_print_text("SPI initialized.\r\n") ;

    /* WIFI init */
    status = wifi_init(socket_descriptor, clientaddr) ;
    if ( status != ESP_OK) {
        return status ;
    }
    uart_print_text("WIFI initialized.\r\n") ;

    uart_print_text("All interfaces initialized.\r\n") ;
    return ESP_OK ;
}
