#include "data_frame.h"
#include "esp_log.h"
#include "esp_flash.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "i2c_slv.h"
#include "nvs_flash.h"
#include "spi.h"
#include "uart.h"
#include "wifi.h"

#include "main_app.h"
#include "tasks/vtask_spi_send.h"
#include "tasks/vtask_wifi_receive.h"
#include "tasks/vtask_wifi_send.h"

void app_main(void)
{
    dataFrame_t command ;
    telemetryFrame_t telemetry ;
    spi_device_handle_t spi_handle ;
    i2c_slave_dev_handle_t i2c_slave_handle ;
    int socket_descriptor ;
    struct sockaddr clientaddr ;
    SemaphoreHandle_t command_mutex = xSemaphoreCreateMutex() ;
    SemaphoreHandle_t telemetry_mutex = xSemaphoreCreateMutex() ;

    TaskSPISend_params task_spi_send_params = { .handle = &spi_handle,
	    .frame = &command,
        .mutex = &command_mutex } ;
    TaskHandle_t task_spi_send_handle ;

    TaskWIFIReceive_params task_wifi_receive_params = { .socket_descriptor = &socket_descriptor,
	    .clientaddr = &clientaddr,
	    .frame = &command,
	    .mutex = &command_mutex,
	    .task_handle = &task_spi_send_handle } ;

    TaskWIFISend_params task_wifi_send_params = { .socket_descriptor = &socket_descriptor,
        .clientaddr = &clientaddr,
        .frame = &telemetry,
        .mutex = &telemetry_mutex} ;
    TaskHandle_t task_wifi_send_handle ;

    I2CSlave_cb_params_t i2c_slave_params = {
        .telemetry_frame = &telemetry,
        .mutex = &telemetry_mutex, 
        .task_handle = &task_wifi_send_handle} ;
     
    
    if ( app_init(&spi_handle, &socket_descriptor, &clientaddr, &i2c_slave_handle, &i2c_slave_params) != ESP_OK) {
        exit(-1) ;
    }

    xTaskCreate(vTask_wifi_receive,
		    "Task wifi receive",
		    2*configMINIMAL_STACK_SIZE,
		    &task_wifi_receive_params,
		    1,
		    NULL) ;
    xTaskCreate(vTask_wifi_send,
            "Task wifi send",
            2*configMINIMAL_STACK_SIZE,
            &task_wifi_send_params,
            1,
            &task_wifi_send_handle) ;
    xTaskCreate(vTask_spi_send,
		    "Task SPI send",
		    2*configMINIMAL_STACK_SIZE,
		    &task_spi_send_params,
		    1,
		    &task_spi_send_handle) ;

    for (;;) {
    }
}

esp_err_t app_init(spi_device_handle_t *spi_handle, int *socket_descriptor, struct sockaddr *clientaddr, i2c_slave_dev_handle_t *i2c_slave_handle, I2CSlave_cb_params_t *params)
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

    /* I2C init */
    status = i2c_init(i2c_slave_handle, params) ;
    if ( status != ESP_OK) {
        return status ;
    }
    uart_print_text("I2C Slave initialized.\r\n") ;

    uart_print_text("All interfaces initialized.\r\n") ;
    return ESP_OK ;
}
