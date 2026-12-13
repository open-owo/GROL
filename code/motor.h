#ifndef MOTOR_H
#define MOTOR_H

#include "zf_common_headfile.h"
#include "PID.h"

#define DIR                 (P21_4)
#define PWM                 (ATOM0_CH3_P21_5)
#define DIR_PIN             gpio_pin_enum
#define PWM_CHANNEL         pwm_channel_enum
#define ENCODER             encoder_index_enum

#define MOTOR_PWM_LIMIT     ((int32)(PWM_DUTY_MAX * 0.9f))

typedef enum{
	FORWARD,   // 正转
	REVERSE,   // 反转
} wheelDirection;

typedef struct{
	DIR_PIN     pin;
    PWM_CHANNEL channel;
    ENCODER     encoder;
    arrPID*     pid;
	float       speed;		//直接由计数值变化量除以时间得到 单位：counts/s
	float       pwm;
	int16       last_cnt;
	int32       total_cnt;
} motor;

void motor_init(motor* m,arrPID* pid, DIR_PIN pin, PWM_CHANNEL channel, ENCODER encoder, encoder_channel1_enum ch1_pin, encoder_channel2_enum ch2_pin);
void setWheelDirection(motor* m, wheelDirection direction);
void updateMotorSpeed(motor* m);
void motorPID(motor* m);
int16 Encoder_Update(motor* m, float dt_s);
void motor_setPID(motor* m, float kp, float ki ,float kd);
void setMotorSpeed(motor* m, int32 pwm);
void setTargetSpeed(motor* m, float speed);

#endif
