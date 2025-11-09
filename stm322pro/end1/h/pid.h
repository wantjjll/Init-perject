#ifndef __PID_H
#define __PID_H

typedef struct
{
    float kp;
    float ki;
    float kd;
    float integral;
    float last_error;
    float output_max;
} PID_HandleTypeDef;


void PID_Init(PID_HandleTypeDef *pid, float kp, float ki, float kd, float output_max);
float PID_Calculate(PID_HandleTypeDef *pid, float target, float current);

#endif
