#include "IMU.h"

double ax = 0;
double ay = 0;
double az = 0;
double gx = 0;
double gy = 0;
double gz = 0;

uint8 imu_read(void){
	uint8 buf = {0};
	imu660ra_get_acc();
    imu660ra_get_gyro();
	return buf;
}

void get_imu_all_data(void){
		imu_read();
		ax = imu660ra_acc_x / 4096.0f;
		ay = imu660ra_acc_y / 4096.0f;
		az = imu660ra_acc_z / 4096.0f;
		gx = imu660ra_gyro_x / 16.4f;
		gy = imu660ra_gyro_y / 16.4f;
		gz = imu660ra_gyro_z / 16.4f;
}

void IMU_init(void){
	while(1)
    {
       if(imu660ra_init())
           printf("\r\n IMU660RA init error.");
       else
           break;
    }
}

float get_roll(void){
	return atan2f(ay, az) * (180.0f / PI);
}

float get_pitch(void){
	return atan2f(-ax, sqrtf(ay * ay + az * az)) * (180.0f / PI);
}

