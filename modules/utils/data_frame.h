#ifndef DATA_FRAME_H
#define DATA_FRAME_H

#include <inttypes.h>

#define NUMBER_OF_DATAFRAME_FIELDS 7

typedef struct dataFrame {
    uint32_t buttons ;
    float left_joystick_x_axis ;
    float left_joystick_y_axis ;
    float right_joystick_x_axis ;
    float right_joystick_y_axis ;
    float LT ;
    float RT ;
} dataFrame_t ;

#endif // DATA_FRAME_H
