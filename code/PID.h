#ifndef PID_H
#define PID_H

#include "zf_common_headfile.h"

typedef struct{
	float    current;
	float    target;
	float    kp;
	float    ki;
	float    kd;
	float    error;
	float    lastError;
	float    lastLastError;
	float    sumError;
} arrPID;

float positionPID(float error, float lastError, float sumError, float kp, float ki, float kd);
float incrementalPID(float error, float lastError,float lastLastError, float kp, float ki, float kd);
void setPID(arrPID* pid, float kp, float ki, float kd);
void setKp(arrPID* pid, float kp);
void setKi(arrPID* pid, float ki);
void setKd(arrPID* pid, float kd);

#endif
