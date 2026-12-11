#include "kalman.h"

void kalman_init(ium_kalman *kalman, float angle, float p11, float p22, float Q_angle, float Q_bias, float R){
    kalman->angle = angle;
    kalman->bias = 0;
    kalman->gyro = 0;
    kalman->P11 = p11;
    kalman->P21 = kalman->P12 = 0;
    kalman->P22 = p22;
    kalman->Q_angle = Q_angle;
    kalman->Q_bias = Q_bias;
    kalman->R = R;
}

void kalman_updata(ium_kalman *kalman, float acc_angle, float gyro, float dt){
    //Ô¤²â
    kalman->angle += ((gyro - kalman->bias)*dt);
    kalman->P11 = kalman->P11 + (dt*dt*kalman->P22) - (dt*(kalman->P12 + kalman ->P21)) + kalman->Q_angle;
    kalman->P12 = kalman->P21 = (kalman->P12 - dt*kalman->P22);
    kalman->P22 += + kalman->Q_bias;

    //¸üĞÂ
    float s = kalman->P11 + kalman->R;
    float K_angle = kalman->P11/s;
    float K_bias = kalman->P12/s;

    

    const float residual = acc_angle - kalman->angle;
    kalman->angle = (kalman->angle) + K_angle * residual;
    kalman->bias = (kalman->bias) + K_bias * residual;

    const float p11 = kalman->P11;
    const float p12 = kalman->P12;
    
    kalman->P11 -= (K_angle*p11);
    kalman->P12 -= (K_angle*p12);
    kalman->P21 -= (K_bias*p11);
    kalman->P22 -= (K_bias*p12);
}
