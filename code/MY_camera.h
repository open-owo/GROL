#ifndef MY_CAMERA_H
#define MY_CAMERA_H

#include "zf_device_mt9v03x.h"

/* 像素坐标从左上开始，x 是列，y 是行；范围均含端点。 */
#define MY_CAMERA_MAX_GATES      8
#define MY_CAMERA_MAX_OBSTACLES 12

typedef struct { uint8 x, y; } CameraPoint;
typedef struct {
    CameraPoint top_left, top_right, bottom_left, bottom_right;
    uint8 opening_center_x;    /* 两个柱脚之间的图像中点 */
    uint8 inner_gray;          /* 门洞内部均匀采样的平均原始灰度，0~255 */
    uint8 inner_white_pct;     /* 同一区域内白像素的百分比 */
    uint8 score;               /* 边框和门洞的匹配分，0~100，非概率 */
    uint8 ambiguous;           /* 另有得分接近的配柱方式 */
} CameraGate;

typedef struct {
    uint8 left, right, top, bottom;
    uint8 center_x, fill_pct;  /* 实心白柱候选的中心列和白色填充率 */
} CameraObstacle;

typedef struct {
    uint32 frame_number;
    uint8 gate_count, obstacle_count;
    uint8 capacity_limited;    /* 本帧候选超出容量，输出可能不完整 */
    CameraGate gates[MY_CAMERA_MAX_GATES];
    CameraObstacle obstacles[MY_CAMERA_MAX_OBSTACLES];
} CameraVision;

extern uint8 my_camera_threshold;   /* 灰度大于等于阈值为白，默认 150 */
extern uint8 my_camera_gray[MT9V03X_H][MT9V03X_W];
extern uint8 my_camera_binary[MT9V03X_H][MT9V03X_W]; /* 黑 0，白 255 */
extern CameraVision my_camera_result;

/* 单核主循环使用。初始化返回逐飞状态：0 成功，1 失败。 */
uint8 my_camera_init(void);
/* 非阻塞：发布一帧新结果返回 1，尚无完整新帧返回 0。 */
uint8 my_camera_poll(void);
/* 离线复现入口：先填好 my_camera_gray，再调用。 */
void my_camera_analyze(void);

#endif
