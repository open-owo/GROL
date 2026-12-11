#ifndef IMU_H
#define IMU_H

#include "zf_common_headfile.h"

extern double ax;
extern double ay;
extern double az;
extern double gx;
extern double gy;
extern double gz;

uint8 imu_read();
void get_imu_all_data(void);
void IMU_init(void);
float get_roll();
float get_pitch();

#endif
