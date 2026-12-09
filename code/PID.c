#include "PID.h"

float positionPID(float error, float lastError, float sumError, float kp, float ki, float kd){
	return kp*error+ki*sumError+kd*(error - lastError);
}

float incrementalPID(float error, float lastError,float lastLastError, float kp, float ki, float kd){
	return kp*(error - lastError) + ki*error + kd*(error-2*lastError+lastLastError);
}

void setPID(arrPID* pid, float kp, float ki, float kd){
	pid->kp = kp;
	pid->ki = ki;
	pid->kd = kd;
}

void setKp(arrPID* pid, float kp){
	pid->kp = kp;
}

void setKi(arrPID* pid, float ki){
	pid->ki = ki;
}

void setKd(arrPID* pid, float kd){
	pid->kd = kd;
}
