#ifndef MOTOR_H
#define MOTOR_H

// 电机控制相关的头文件
#include "tim.h"
#include "math.h"

// 电机控制相关的定义
#define MOTOR_HTIM        htim1
#define MOTOR_1_CHANNEL1    TIM_CHANNEL_1
#define MOTOR_1_CHANNEL2    TIM_CHANNEL_2
#define MOTOR_2_CHANNEL1    TIM_CHANNEL_3
#define MOTOR_2_CHANNEL2    TIM_CHANNEL_4

#define MOTOR_1_ENCODER_HTIM      htim2
#define MOTOR_2_ENCODER_HTIM      htim3

// 电机控制相关的类型
typedef enum {
    MOTOR_1 = 1,
    MOTOR_2 = 2
} MotorID;

typedef struct {
    MotorID id;             // 电机ID
    float pwmSpeed;         // 当前设置PWM速度值，范围-100到100
    int32_t encoderCount;   // 编码器累计计数值
    float speed;            // 当前电机速度，单位为转每秒
} Motor_Handler_t;

// 电机控制相关的函数声明
void motor_init(void);
void motor_set_pwmSpeed(Motor_Handler_t *hmotor, float pwmSpeed);
void motor_stop(Motor_Handler_t *hmotor);
void motor_update_encoder(uint32_t deltaTime);

#endif // MOTOR_H
