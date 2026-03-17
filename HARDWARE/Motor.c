#include "Motor.h"

Motor_Handler_t hmotor1 = {MOTOR_1, 0.0f, 0, 0.0f};
Motor_Handler_t hmotor2 = {MOTOR_2, 0.0f, 0, 0.0f};

void motor_init(void) {
    
    // 初始化电机驱动的TIM通道
    HAL_TIM_PWM_Start(&MOTOR_HTIM, MOTOR_1_CHANNEL1||MOTOR_1_CHANNEL2||MOTOR_2_CHANNEL1||MOTOR_2_CHANNEL2);
    // HAL_TIM_PWM_Start(&MOTOR_HTIM, MOTOR_1_CHANNEL2);
    // HAL_TIM_PWM_Start(&MOTOR_HTIM, MOTOR_2_CHANNEL1);
    // HAL_TIM_PWM_Start(&MOTOR_HTIM, MOTOR_2_CHANNEL2);

    // 初始化编码器相关的GPIO和定时器
    HAL_TIM_Encoder_Start(&MOTOR_1_ENCODER_HTIM, TIM_CHANNEL_ALL);
    HAL_TIM_Encoder_Start(&MOTOR_2_ENCODER_HTIM, TIM_CHANNEL_ALL);
}

// 电机pwm速度控制，pwmSpeed范围为-100到100，正数表示正转，负数表示反转，0表示停止
void motor_set_pwmSpeed(Motor_Handler_t *hmotor, float pwmSpeed) {
    uint16_t pwm_value;
    // 限制pwmSpeed范围在-100到100
    if (pwmSpeed > 100) pwmSpeed = 100;
    if (pwmSpeed < -100) pwmSpeed = -100;
    // 更新电机结构体中的pwmSpeed值
    hmotor->pwmSpeed = pwmSpeed;    
    // 将速度值转换为PWM占空比
    pwm_value = (uint16_t)(fabs(pwmSpeed) * __HAL_TIM_GET_AUTORELOAD(&MOTOR_HTIM) / 100);

    // 根据电机ID设置对应的PWM占空比
    if (hmotor->id == MOTOR_1) {
        if (pwmSpeed >= 0) {
            __HAL_TIM_SET_COMPARE(&MOTOR_HTIM, MOTOR_1_CHANNEL1, pwm_value);
            __HAL_TIM_SET_COMPARE(&MOTOR_HTIM, MOTOR_1_CHANNEL2, 0);
        } else {
            __HAL_TIM_SET_COMPARE(&MOTOR_HTIM, MOTOR_1_CHANNEL1, 0);
            __HAL_TIM_SET_COMPARE(&MOTOR_HTIM, MOTOR_1_CHANNEL2, pwm_value);
        }
    } else if (hmotor->id == MOTOR_2) {
        if (pwmSpeed >= 0) {
            __HAL_TIM_SET_COMPARE(&MOTOR_HTIM, MOTOR_2_CHANNEL1, pwm_value);
            __HAL_TIM_SET_COMPARE(&MOTOR_HTIM, MOTOR_2_CHANNEL2, 0);
        } else {
            __HAL_TIM_SET_COMPARE(&MOTOR_HTIM, MOTOR_2_CHANNEL1, 0);
            __HAL_TIM_SET_COMPARE(&MOTOR_HTIM, MOTOR_2_CHANNEL2, pwm_value);
        }
    }
}

// 电机停止，比设置pwm为0停止效果更好
void motor_stop(Motor_Handler_t *hmotor) {
    if (hmotor->id == MOTOR_1) {
        __HAL_TIM_SET_COMPARE(&MOTOR_HTIM, MOTOR_1_CHANNEL1, __HAL_TIM_GET_AUTORELOAD(&MOTOR_HTIM));
        __HAL_TIM_SET_COMPARE(&MOTOR_HTIM, MOTOR_1_CHANNEL2, __HAL_TIM_GET_AUTORELOAD(&MOTOR_HTIM));
    } else if (hmotor->id == MOTOR_2) {
        __HAL_TIM_SET_COMPARE(&MOTOR_HTIM, MOTOR_2_CHANNEL1, __HAL_TIM_GET_AUTORELOAD(&MOTOR_HTIM));
        __HAL_TIM_SET_COMPARE(&MOTOR_HTIM, MOTOR_2_CHANNEL2, __HAL_TIM_GET_AUTORELOAD(&MOTOR_HTIM));
    }
}

// 电机编码器更新，需要定时调用，获取当前编码器计数值并计算速度
// 传入值为间隔时间，通过此可保证不同定时器周期下的速度计算正确
void motor_update_encoder(uint32_t deltaTime)
{
    int16_t speed;      // 直接使用int16，单片机内保存负数整数使用补码保存，思考易知，编码器反转时，补码数值为负数
    speed = __HAL_TIM_GET_COUNTER(&MOTOR_1_ENCODER_HTIM);
    hmotor1.speed = speed / (float)deltaTime;
    hmotor1.encoderCount += speed;
    __HAL_TIM_SET_COUNTER(&MOTOR_1_ENCODER_HTIM, 0); // 更新后重置计数器

    speed = __HAL_TIM_GET_COUNTER(&MOTOR_2_ENCODER_HTIM);
    hmotor2.speed = speed / (float)deltaTime;
    hmotor2.encoderCount += speed;
    __HAL_TIM_SET_COUNTER(&MOTOR_2_ENCODER_HTIM, 0); // 更新后重置计数器
}


