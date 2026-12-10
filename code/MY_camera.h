#ifndef MY_CAMERA_H
#define MY_CAMERA_H
#include "zf_device_mt9v03x.h"

#define CAMERA_MAX_WHITE_RUNS   ((MT9V03X_W + 1) / 2)

extern uint8 my_camera_gray[MT9V03X_H][MT9V03X_W];
extern uint8 my_camera_binary[MT9V03X_H][MT9V03X_W];
extern uint8 img_threshold;

typedef struct
{
    uint8 left;   //白段起始列（包含）
    uint8 right;  //白段终点列（包含）
}WhiteRun;



uint8 my_camera_init(void);
uint8 Ostu(uint8 index[MT9V03X_H][MT9V03X_W]);
void set_image_binary(uint8 threshold);



#endif
