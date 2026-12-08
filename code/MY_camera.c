#include "MY_camera.h"

uint8 my_camera_threshold = 150;
uint8 my_camera_gray[MT9V03X_H][MT9V03X_W];
uint8 my_camera_binary[MT9V03X_H][MT9V03X_W];

uint8 my_camera_init(void)
{

    
    uint8 status = mt9v03x_init();
    return status;
}