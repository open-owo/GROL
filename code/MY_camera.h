#ifndef MY_CAMERA_H
#define MY_CAMERA_H

#include "zf_common_headfile.h"
#include "zf_device_mt9v03x.h"

#define CAMERA_MAX_WHITE_RUNS   ((MT9V03X_W + 1) / 2)
#define CAMERA_MAX_REGIONS      (((MT9V03X_W+1) / 2) * ((MT9V03X_H + 1) / 2))
#define CAMERA_MAX_GATES 3  // 按赛道场景，每帧最多保存 3 个门中心


typedef struct
{
    uint8 left;   //白段起始列（包含）
    uint8 right;  //白段终点列（包含）
}WhiteRun;
typedef struct
{
        uint16 area;
        uint8 left, right, top, bottom;
}WhiteRegion;
typedef struct
{
    uint16 x;  // 中心在原图的第几列
    uint16 y;  // 中心在原图的第几行
} GateCenter;

GateCenter camera_gate_center(const WhiteRegion *r);


extern uint8 my_camera_gray[MT9V03X_H][MT9V03X_W];
extern uint8 my_camera_binary[MT9V03X_H][MT9V03X_W];
extern uint8 img_threshold;
extern WhiteRegion camera_regions[CAMERA_MAX_REGIONS + 1];

uint8 my_camera_init(void);
uint8 Ostu(uint8 index[MT9V03X_H][MT9V03X_W]);
void set_image_binary(uint8 threshold);
uint16 camera_find_regions(void);
uint8 camera_is_gate_body(const WhiteRegion *r);
uint8 camera_has_gate_beam(const WhiteRegion *r);


#endif
