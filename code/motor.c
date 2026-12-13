#include "motor.h"

void motor_init(motor* m,arrPID* pid, DIR_PIN pin, PWM_CHANNEL channel, ENCODER encoder, encoder_channel1_enum ch1_pin, encoder_channel2_enum ch2_pin)
{
    pid_init(pid);
    encoder_dir_init(encoder, ch1_pin, ch2_pin);
    m -> encoder = encoder;
    m -> pin = pin;
    m -> channel = channel;
    m -> pid = pid;
    m -> speed = 0;
    m -> pwm = 0;
    m -> last_cnt = 0;
    m -> total_cnt = 0;

    gpio_init(m->pin, GPO, 1, GPO_PUSH_PULL);
    pwm_init(m->channel, 30000, 0);
}

void motor_setPID(motor* m, float kp, float ki ,float kd){
    arrPID* pid = m->pid;
    setPID(pid, kp, ki, kd);
}

//仅在pid自动控制关闭时才生效
//否则设置的值会被pid刷新掉
void setMotorSpeed(motor* m, int32 pwm){
	if(pwm >= 0){
		if(pwm > MOTOR_PWM_LIMIT) pwm = MOTOR_PWM_LIMIT;
		setWheelDirection(m, FORWARD);
		pwm_set_duty(m->channel, (uint32)pwm);
	}else{
		if(pwm < -MOTOR_PWM_LIMIT) pwm = -MOTOR_PWM_LIMIT;
		setWheelDirection(m, REVERSE);
		pwm_set_duty(m->channel, (uint32)(-pwm));
	}
}

void setWheelDirection(motor* m, wheelDirection direction){
    DIR_PIN pin = m->pin;
	switch(direction){
		case FORWARD:{
            gpio_set_level(pin, GPIO_HIGH);
			break;
		}
		case REVERSE:{
			gpio_set_level(pin, GPIO_LOW);
			break;
		}
	}
}

void updateMotorSpeed(motor* m){
	float pwm = m->pwm;
	if(pwm >=0){
		if(pwm > MOTOR_PWM_LIMIT) pwm = MOTOR_PWM_LIMIT;
		setWheelDirection(m, FORWARD);
		pwm_set_duty(m->channel, (uint32)pwm);
	}else{
		if(pwm < -MOTOR_PWM_LIMIT) pwm = -MOTOR_PWM_LIMIT;
		setWheelDirection(m, REVERSE);
		pwm_set_duty(m->channel, (uint32)(-pwm));
	}
}

void motorPID(motor* m){
	arrPID* p = m->pid;
	p->lastLastError = p->lastError;
	p->lastError = p->error;
	p->error = p->target - p->current;
	if (p->ki == 0.0f || p->target == 0.0f) {
		p->sumError = 0.0f;
	}else{
		p->sumError += p->error;
	}
	m->pwm += incrementalPID(p->error, p->lastError, p->lastLastError, p->kp, p->ki, p->kd);
}

int16 Encoder_Update(motor* m, float dt_s)
{
    int16 now;
    int16 delta;

    if (m == 0) {
        return 0;
    }

    now   = (int16)encoder_get_count(m->encoder);
    delta = (int16)(now - m->last_cnt);

    m->last_cnt   = now;
    m->total_cnt += delta;

    if (0 != dt_s) {
        m->pid->current = m->speed = (float)delta / (float)dt_s;   // counts/s
    }

    return delta;
}

void setTargetSpeed(motor* m, float speed){
	m->pid->target = speed;
}
