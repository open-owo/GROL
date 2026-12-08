#include "complementary.h"

static float angle_roll = 0.0f;
static float angle_pitch = 0.0f;

static float K = 0.98f;

#ifndef PI                  ( 3.1415926535898 )
#define PI                  ( 3.1415926535898 )
#endif

void update_attitude() {
    float accel_roll  = atan2f(ay, az) * 180.0f / PI;
    float gyro_roll  = gx * (DT/1000);
    angle_roll  = K * (angle_roll  + gyro_roll)  + (1.0f - K) * accel_roll;

    float accel_pitch  = atan2f(ay, az) * 180.0f / PI;
    float gyro_pitch  = gx * (DT/1000);
    angle_pitch  = K * (angle_pitch  + gyro_pitch)  + (1.0f - K) * accel_pitch;
}

float get_angle_roll(){
    return angle_roll;
}

float get_angle_pitch(){
    return angle_pitch;
}
