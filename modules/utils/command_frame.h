#ifndef COMMAND_FRAME_H
#define COMMAND_FRAME_H

#include <inttypes.h>

#define NUMBER_OF_DATAFRAME_FIELDS 7

typedef struct commandFrame {
    uint32_t buttons ;
    float left_joystick_x_axis ;
    float left_joystick_y_axis ;
    float right_joystick_x_axis ;
    float right_joystick_y_axis ;
    float LT ;
    float RT ;
} commandFrame_t ;

#endif // COMMAND_FRAME_H
