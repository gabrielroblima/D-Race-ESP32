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
    spi_device_handle_t spi_handle ;
    if ( init_interfaces(&spi_handle) != ESP_OK) {
        exit(-1) ;
    }
}

esp_err_t init_interfaces(spi_device_handle_t *spi_handle)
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
    status = wifi_init() ;
    if ( status != ESP_OK) {
        return status ;
    }
    uart_print_text("WIFI initialized.\r\n") ;

    uart_print_text("All interfaces initialized.\r\n") ;
    return ESP_OK ;
}
