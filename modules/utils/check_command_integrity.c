#include "check_command_integrity.h"

#define FULL_15_BITS 32767U

bool check_command_integrity(const commandFrame_t *command_frame)
{
    bool valid = (command_frame->buttons <= FULL_15_BITS)
	    && ((command_frame->left_joystick_x_axis >= -1.0f) && (command_frame->left_joystick_x_axis <= 1.0f))
	    && ((command_frame->left_joystick_y_axis >= -1.0f) && (command_frame->left_joystick_y_axis <= 1.0f))
	    && ((command_frame->right_joystick_x_axis >= -1.0f) && (command_frame->right_joystick_x_axis <= 1.0f))
	    && ((command_frame->right_joystick_y_axis >= -1.0f) && (command_frame->right_joystick_y_axis <= 1.0f))
	    && ((command_frame->LT >= -1.0f) && (command_frame->LT <= 1.0f))
	    && ((command_frame->RT >= -1.0f) && (command_frame->RT <= 1.0f)) ;
    return valid ;
}
