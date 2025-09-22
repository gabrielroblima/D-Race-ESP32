#ifndef I2C_SLV_H
#define I2C_SLV_H

#include "driver/i2c_slave.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "telemetry_frame.h"

#define SCL_IO_NUM  7
#define SDA_IO_NUM  6
#define SLV_ADDR    0x54
#define SEND_BUFFER 100
#define RECV_BUFFER 100

typedef struct {
    telemetryFrame_t *telemetry_frame ;
    SemaphoreHandle_t *mutex ;
    TaskHandle_t *task_handle ;
} I2CSlave_cb_params_t ;

esp_err_t i2c_init(i2c_slave_dev_handle_t *slave_handle, I2CSlave_cb_params_t *params) ;
bool i2c_slave_receive_cb (i2c_slave_dev_handle_t i2c_slave, const i2c_slave_rx_done_event_data_t *evt_data, void *arg) ;

#endif //I2C_SLV_H
