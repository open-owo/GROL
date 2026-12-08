#ifndef MY_CAMERA_H
#define MY_CAMERA_H

#include "zf_device_mt9v03x.h"
extern uint8 my_camera_gray[MT9V03X_H][MT9V03X_W];
extern uint8 my_camera_binary[MT9V03X_H][MT9V03X_W];
uint8 my_camera_init(void);

#endif
