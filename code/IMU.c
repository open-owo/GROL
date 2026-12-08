#include "IMU.h"

uint8 IMU_DATA[IMU_DATA_SIZE]={0};
double ax = 0;
double ay = 0;
double az = 0;
double gx = 0;
double gy = 0;
double gz = 0;

void imu_write(uint8 RegAddress, uint8 data){
	i2c_write(MPU_ADDRESS,RegAddress,data);
}

void imu_reads(uint8 RegAddress, uint8 *buf, uint8 len){
	i2c_reads(MPU_ADDRESS, RegAddress, buf, len);
}

uint8 imu_read(uint8 RegAddress){
	uint8 buf;
	imu_reads(RegAddress,&buf,1);
	return buf;
}

void get_imu_all_data(void){
		mpu_reads(0x3B, IMU_DATA, 14);
		short int ax1 = ((IMU_DATA[0]<<8)|IMU_DATA[1]);		ax = (double)ax1/ACCEL_SCALE;
		short int ay1 = ((IMU_DATA[2]<<8)|IMU_DATA[3]);		ay = (double)ay1/ACCEL_SCALE;
		short int az1 = ((IMU_DATA[4]<<8)|IMU_DATA[5]);		az = (double)az1/ACCEL_SCALE;
		short int gx1 = ((IMU_DATA[8]<<8)|IMU_DATA[9]);		gx = (double)gx1/GYRO_SCALE;
		short int gy1 = ((IMU_DATA[10]<<8)|IMU_DATA[11]);	gy = (double)gy1/GYRO_SCALE;
		short int gz1 = ((IMU_DATA[12]<<8)|IMU_DATA[13]);	gz = (double)gz1/GYRO_SCALE;
}

void IMU_init(){

}
