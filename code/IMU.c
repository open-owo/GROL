#include "IMU.h"

double ax = 0;
double ay = 0;
double az = 0;
double gx = 0;
double gy = 0;
double gz = 0;

uint8 imu_read(){
	uint8 buf = {0};
	imu660ra_get_acc();
    imu660ra_get_gyro();
	return buf;
}

void get_imu_all_data(void){
		imu_read();
		ax = imu660ra_acc_x;
		ay = imu660ra_acc_y;
		az = imu660ra_acc_z;
		gx = imu660ra_gyro_x;
		gy = imu660ra_gyro_y;
		gz = imu660ra_gyro_z;
}

void IMU_init(){
	while(1)
    {
       if(imu660ra_init())
           printf("\r\n IMU660RA init error.");
       else
           break;
    }
}
