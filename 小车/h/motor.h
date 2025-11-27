#ifndef __MOTOR_H
#define __MOTOR_H
#include "pid.h"

extern PID_HandleTypeDef pid2;
void motora_speed(int speed);
void motorb_speed(int speed);
void motor_Init(void);
void motor_sync_control(int16_t angle1,int16_t angle2);
void motor_s2(int16_t angle1, int16_t taget2);
void motor_s1(int16_t angle1, int16_t taget1);


#endif
