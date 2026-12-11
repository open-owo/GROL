#ifndef KALMAN_H
#define KALMAN_H

#include "zf_common_headfile.h"

typedef struct 
{
    float angle,gyro,bias;
    //协方差矩阵
    float P11,P12,P21,P22;
    //调参部分
    //过程噪声
    float Q_angle,Q_bias;
    //测量噪声
    float R;
} kalman;

#define ium_kalman          kalman

void kalman_init(ium_kalman *kalman, float angle, float p11, float p22, float Q_angle, float Q_bias, float R);
void kalman_updata(ium_kalman *kalman, float acc_angle, float gyro, float dt);

#define ium_kalman_init     kalman_init
#define ium_kalman_updata   kalman_updata


#endif
