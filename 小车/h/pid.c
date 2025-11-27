#include "stm32f10x.h"                  // Device header

// PID参数结构体（可独立调整两个电机参数）
typedef struct
{
    float kp;
    float ki;
    float kd;
    float integral;
    float last_error;
    float output_max;  // 输出上限（对应PWM最大占空比）
} PID_HandleTypeDef;

// 初始化PID参数
void PID_Init(PID_HandleTypeDef *pid, float kp, float ki, float kd, float output_max)
{
    pid->kp = kp;
    pid->ki = ki;
    pid->kd = kd;
    pid->integral = 0;
    pid->last_error = 0;
    pid->output_max = output_max;
}

// PID计算（输入：目标值、当前值；输出：PID调节量）
float PID_Calculate(PID_HandleTypeDef *pid, float target, float current)
{
    float error = target - current;
    float derivative = error - pid->last_error;

    // 积分限幅（防止积分饱和）
    pid->integral += error;
    if (pid->integral > pid->output_max / pid->ki)
        pid->integral = pid->output_max / pid->ki;
    else if (pid->integral < -pid->output_max / pid->ki)
        pid->integral = -pid->output_max / pid->ki;

    // PID输出计算
    float output = pid->kp * error + pid->ki * pid->integral + pid->kd * derivative;

    // 输出限幅
    if (output > pid->output_max)
        output = pid->output_max;
    else if (output < -pid->output_max)
        output = -pid->output_max; 

    pid->last_error = error;
    return output;
}
