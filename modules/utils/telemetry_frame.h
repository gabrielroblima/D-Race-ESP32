#ifndef TELEMETRY_FRAME_H
#define TELEMETRY_FRAME_H

#include <stdint.h>

typedef struct telemetryFrame {
    uint16_t accel_x ;
    uint16_t accel_y ;
    uint16_t accel_z ;
} telemetryFrame_t ;

#endif // TELEMETRY_FRAME_H