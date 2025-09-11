#include "spi.h"
#include "uart.h"

esp_err_t spi_init(spi_device_handle_t *handle)
{
    esp_err_t status ;

    spi_bus_config_t spi_config = {
        .mosi_io_num = MOSI,
        .miso_io_num = MISO,
        .sclk_io_num = SCLK,
        .quadwp_io_num = WPIO,
        .quadhd_io_num = HDIO,
        .max_transfer_sz = MAXZ
    } ;

    spi_device_interface_config_t spi_device_confg = {
        .clock_speed_hz = CLK,
        .duty_cycle_pos = DUTY,
        .mode           = MODE,
        .spics_io_num   = CS,
        .queue_size     = QUEUE_SIZE
    } ;

    status = spi_bus_initialize(SPI2_HOST, &spi_config, SPI_DMA_CH_AUTO) ;
    if ( status != ESP_OK) {
        return status ;
    }

    status = spi_bus_add_device(SPI2_HOST, &spi_device_confg, handle) ;
    if ( status != ESP_OK) {
        return status ;
    }
    
    return ESP_OK ;
}

esp_err_t spi_send(spi_device_handle_t *handle, const dataFrame_t *frame)
{
    esp_err_t status ;
    dataFrame_t rx = {0} ;

    spi_transaction_t t = {0} ;

    t.length = sizeof(dataFrame_t) * 8 ;
    t.tx_buffer = frame ;
    t.rx_buffer = &rx ;
    

    status = spi_device_transmit(*handle, &t) ;
    if ( status != ESP_OK) {
        return status ;
    }
    
    return ESP_OK ;
}