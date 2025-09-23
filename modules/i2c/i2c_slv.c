#include "i2c_slv.h"

bool i2c_slave_receive_cb(i2c_slave_dev_handle_t i2c_slave, const i2c_slave_rx_done_event_data_t *evt_data, void *arg)
{
    I2CSlave_cb_params_t *params = (I2CSlave_cb_params_t *) arg ;
    telemetryFrame_t *p_telemetry_frame = params -> telemetry_frame ;
    SemaphoreHandle_t *p_telemetry_mutex = params -> mutex ;
    TaskHandle_t *p_task_wifi_send_handle = params -> task_handle ;
    if ( evt_data && evt_data -> buffer && evt_data -> length >= 6) {
        const uint8_t *buffer_rcv = evt_data -> buffer ;
        if ( xSemaphoreTake(*p_telemetry_mutex, 0) == pdTRUE) {
            p_telemetry_frame -> accel_x = (uint16_t)buffer_rcv[0] | ((uint16_t)buffer_rcv[1] << 8) ;
            p_telemetry_frame -> accel_y = (uint16_t)buffer_rcv[2] | ((uint16_t)buffer_rcv[3] << 8) ;
            p_telemetry_frame -> accel_z = (uint16_t)buffer_rcv[4] | ((uint16_t)buffer_rcv[5] << 8) ;
            xSemaphoreGive(*p_telemetry_mutex) ;
            xTaskNotify(*p_task_wifi_send_handle, 1, eSetValueWithOverwrite) ;
        }
    }
    return true ;
}

esp_err_t i2c_init(i2c_slave_dev_handle_t *slave_handle, I2CSlave_cb_params_t *params)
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

    status = i2c_slave_register_event_callbacks(*slave_handle, &cbs, (void *) params) ;
    if ( status != ESP_OK) {
        return status ;
    }

    return ESP_OK ;
}
