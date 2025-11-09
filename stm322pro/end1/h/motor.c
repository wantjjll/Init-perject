#include "stm32f10x.h"                  // Device header
#include "pwm.h"
#include "pid.h"
#include "OLED.h"
PID_HandleTypeDef pid2; 
void motor_Init(void)
{

	pwm_Init();
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB,ENABLE);
	
	GPIO_InitTypeDef a_InitSstructure;
	a_InitSstructure.GPIO_Mode=GPIO_Mode_Out_PP;
	a_InitSstructure.GPIO_Pin=GPIO_Pin_12| GPIO_Pin_13|GPIO_Pin_14| GPIO_Pin_15;
	a_InitSstructure.GPIO_Speed=GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &a_InitSstructure);
	PID_Init(&pid2,1.0f,0.1f,0.0f,50.0f);
}

void motora_speed(int speed)
{
	if(speed>=0)
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_12);
		GPIO_ResetBits(GPIOB,GPIO_Pin_13);
		p_s1(speed);
	}
	else{
		GPIO_SetBits(GPIOB,GPIO_Pin_13);
		GPIO_ResetBits(GPIOB,GPIO_Pin_12);
		p_s1(-speed);
	}
}

void motorb_speed(int speed)
{
	if(speed>=0)
	{
		GPIO_SetBits(GPIOB,GPIO_Pin_14);
		GPIO_ResetBits(GPIOB,GPIO_Pin_15);
		p_s2(speed);
	}
	else{
		GPIO_SetBits(GPIOB,GPIO_Pin_15);
		GPIO_ResetBits(GPIOB,GPIO_Pin_14);
		p_s2(-speed);
	}
}



 // PID2 实例

void motor_sync_control(int16_t angle1, int16_t angle2)
{
    // 计算角度差
    int16_t angle_diff = angle1 - angle2;
	
    // PWM = 角度差 × 比例系数（可根据需要调整）
    int pwm2 = angle_diff * 10;  // 比例系数为 1，可改为 2、3 等
    
    // 限幅处理（防止PWM过大）
    if (pwm2 > 100) pwm2 = 100;
    if (pwm2 < -100) pwm2 = -100;
    
    // 方向控制
    if (pwm2 < -50)
    {
        GPIO_SetBits(GPIOB, GPIO_Pin_15);
        GPIO_ResetBits(GPIOB, GPIO_Pin_14);
        p_s2(-pwm2);}
		
    else if (pwm2>50)
    {
        GPIO_SetBits(GPIOB, GPIO_Pin_14);
        GPIO_ResetBits(GPIOB, GPIO_Pin_15);
        p_s2(pwm2);}
		
    else
    {
        GPIO_ResetBits(GPIOB, GPIO_Pin_14 | GPIO_Pin_15);
        p_s2(0);
    }
}

void motor_s1(int16_t angle1, int16_t taget1)
{
    // 计算角度差
    int16_t angle_dif = angle1 - taget1;
	
    // PWM = 角度差 × 比例系数（可根据需要调整）
    int pwm1 = angle_dif * 10;  // 比例系数为 1，可改为 2、3 等
    
    // 限幅处理（防止PWM过大）
    if (pwm1 > 100) pwm1 = 100;
    if (pwm1 < -100) pwm1 = -100;
    
    // 方向控制
    if (pwm1 < -30)
    {
        GPIO_SetBits(GPIOB, GPIO_Pin_12);
        GPIO_ResetBits(GPIOB, GPIO_Pin_13);
        p_s1(-pwm1);}
		
    else if (pwm1 > 30)
    {
        GPIO_SetBits(GPIOB, GPIO_Pin_13);
        GPIO_ResetBits(GPIOB, GPIO_Pin_12);
        p_s1(pwm1);}
		
    else
    {
        GPIO_ResetBits(GPIOB, GPIO_Pin_12 | GPIO_Pin_13);
        p_s1(0);
    }
}

void motor_s2(int16_t angle1, int16_t taget2)
{
    // 计算角度差
    int16_t angle_diff = angle1 - taget2;
	
    // PWM = 角度差 × 比例系数（可根据需要调整）
    int pwm2 = angle_diff * 10;  // 比例系数为 1，可改为 2、3 等
    
    // 限幅处理（防止PWM过大）
    if (pwm2 > 100) pwm2 = 100;
    if (pwm2 < -100) pwm2 = -100;
    
    // 方向控制
    if (pwm2 < -50)
    {
        GPIO_SetBits(GPIOB, GPIO_Pin_15);
        GPIO_ResetBits(GPIOB, GPIO_Pin_14);
        p_s2(-pwm2);}
		
    else if (pwm2>50)
    {
        GPIO_SetBits(GPIOB, GPIO_Pin_14);
        GPIO_ResetBits(GPIOB, GPIO_Pin_15);
        p_s2(pwm2);}
		
    else
    {
        GPIO_ResetBits(GPIOB, GPIO_Pin_14 | GPIO_Pin_15);
        p_s2(0);
    }
}
