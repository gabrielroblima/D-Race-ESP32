#include "i2c_slv.h"

bool i2c_slave_receive_cb (i2c_slave_dev_handle_t i2c_slave, const i2c_slave_rx_done_event_data_t *evt_data, void *arg)
{
    telemetryFrame_t *rx = (telemetryFrame_t *) arg ;

    if (evt_data && evt_data->buffer && evt_data->length >= 6) {
        const uint8_t *b = evt_data->buffer ;

        rx->accel_x = (uint16_t)b[0] | ((uint16_t)b[1] << 8) ;
        rx->accel_y = (uint16_t)b[2] | ((uint16_t)b[3] << 8) ;
        rx->accel_z = (uint16_t)b[4] | ((uint16_t)b[5] << 8) ; 
    }
    
    return true ;
}

esp_err_t i2c_init(i2c_slave_dev_handle_t *slave_handle, telemetryFrame_t *rx)
{
    esp_err_t status ;
    i2c_slave_config_t i2c_slv_config = {
        .i2c_port = I2C_NUM_0,
        .clk_source = I2C_CLK_SRC_DEFAULT,
        .scl_io_num = SCL_IO_NUM,
        .sda_io_num = SDA_IO_NUM,
        .slave_addr = SLV_ADDR,
        .send_buf_depth = SEND_BUFFER,
        .receive_buf_depth = RECV_BUFFER,
    } ;

    status = i2c_new_slave_device(&i2c_slv_config, slave_handle) ;
    if ( status != ESP_OK) {
        return status ;
    }

    i2c_slave_event_callbacks_t cbs = {
        .on_receive = i2c_slave_receive_cb,
    } ;

    status = i2c_slave_register_event_callbacks(*slave_handle, &cbs, (void *) rx) ;
    if ( status != ESP_OK) {
        return status ;
    }

    return ESP_OK ;
}