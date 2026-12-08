#ifndef IMU_H
#define IMU_H

#include "zf_common_headfile.h"

#define MPU_ADDRESS			0xD0

#define ACCEL_SCALE 		16384.0f
#define GYRO_SCALE 			65.5f
#define IMU_DATA_SIZE 		14U


extern uint8 IMU_DATA[IMU_DATA_SIZE];
extern double ax;
extern double ay;
extern double az;
extern double gx;
extern double gy;
extern double gz;

void imu_write(uint8 RegAddress, uint8 data);
void imu_reads(uint8 RegAddress, uint8 *buf, uint8 len);
uint8 imu_read(uint8 RegAddress);
void get_imu_all_data(void);
void IMU_init(void);

#endif
