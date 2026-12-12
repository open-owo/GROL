/*********************************************************************************************************************
* TC377 Opensourec Library 即（TC377 开源库）是一个基于官方 SDK 接口的第三方开源库
* Copyright (c) 2022 SEEKFREE 逐飞科技
*
* 本文件是 TC377 开源库的一部分
*
* TC377 开源库 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
*
* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
* 甚至没有隐含的适销性或适合特定用途的保证
* 更多细节请参见 GPL
*
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参阅<https://www.gnu.org/licenses/>
*
* 额外注明：
* 本开源库使用 GPL3.0 开源许可证协议 以上许可申明为译文版本
* 许可申明英文版在 libraries/doc 文件夹下的 GPL3_permission_statement.txt 文件中
* 许可证副本在 libraries 文件夹下 即该文件夹下的 LICENSE 文件
* 欢迎各位使用并传播本程序 但修改内容时必须保留逐飞科技的版权声明（即本声明）
*
* 文件名称          cpu0_main
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          ADS v1.10.2
* 适用平台          TC377TP
* 店铺链接          https://seekfree.taobao.com/
*
* 修改记录
* 日期              作者                备注
* 2022-11-03       pudding            first version
************************************************=********************************************************************/
#include "zf_common_headfile.h"
#pragma section all "cpu0_dsram"
// 将本语句与#pragma section all restore语句之间的全局变量都放在CPU0的RAM中

ium_kalman kal_x = {0};
ium_kalman kal_y = {0};

// **************************** 代码区域 ****************************
int core0_main(void)
{
    clock_init();                   // 获取时钟频率<务必保留>
    debug_init();                   // 初始化默认调试串口
    // 此处编写用户代码 例如外设初始化代码等

    my_camera_init();//摄像头初始化
    my_screen_init();//屏幕初始化
    IMU_init();
    
    // 此处编写用户代码 例如外设初始化代码等
    cpu_wait_event_ready();         // 等待所有核心初始化完毕
    get_imu_all_data();
    kalman_init(&kal_x, get_roll(), 1, 4, 0.01, 0.001, 1000000);
    kalman_init(&kal_y, get_pitch(), 1, 4, 0.01, 0.001, 500);
    pit_ms_init(CCU60_CH0, 1);
    interrupt_global_enable(0);
    while (TRUE)
    {
        // 此处编写需要循环执行的代码
        memcpy(my_camera_gray, mt9v03x_image, sizeof(my_camera_gray));  //复制图像数组

        img_threshold = Ostu(my_camera_gray);
        set_image_binary(img_threshold);
        tft180_show_int(5, 90, img_threshold, 3);           //p
        tft180_show_gray_image(0,0,my_camera_binary[0],MT9V03X_W,MT9V03X_H,128,81,0);      //显示二值化图像
        
        if(tickms1){
            get_imu_all_data();
            kalman_updata(&kal_x, get_roll(), gx, 1/1000.0f);
            kalman_updata(&kal_y, get_pitch(), gy, 1/1000.0f);
            tickms1 = 0;
        }
        if(tickms50>=50){
            char string1[20];
            char string2[20];
            sprintf(string1, "%.1f",get_pitch());
            tft180_show_string(5, 110, string1);
            sprintf(string2, "%.1f",kal_y.angle);
            tft180_show_string(5, 130, string2);
            tickms50=0;
        }

        uint16 region_count = camera_find_regions();
        uint16 gate_count = 0;
        GateCenter gate_centers[CAMERA_MAX_GATES];  // 下标 0、1、2 各存一扇门

        for (uint16 i = 0; i < region_count; ++i)
        {
            const WhiteRegion *r = &camera_regions[i];
            if (!camera_is_gate_body(r)) continue;
           uint16 color = RGB565_CYAN;
            if (camera_has_gate_beam(r))
            {
               color = RGB565_GREEN;

                // 第一扇门进来时 gate_count 为 0，所以写到数组下标 0。
                // 先存后加，才能按 0、1、2 的顺序写入。
                if (gate_count < CAMERA_MAX_GATES)
                {
                    gate_centers[gate_count] = camera_gate_center(r);
                }

                // 统计全部通过验证的门。误检到第 4 扇时，计数仍会显示 4。
                ++gate_count;
            }
            uint16 x0 = r->left * 128 / MT9V03X_W;
            uint16 x1 = r->right * 128 / MT9V03X_W;
            uint16 y0 = r->top * 81 / MT9V03X_H;
            uint16 y1 = r->bottom * 81 / MT9V03X_H;

            tft180_draw_line(x0, y0, x1, y0, color);
            tft180_draw_line(x1, y0, x1, y1, color);
            tft180_draw_line(x1, y1, x0, y1, color);
            tft180_draw_line(x0, y1, x0, y0, color);
        }
        // 只读本帧实际存进去的中心，最多读取数组里的 3 个位置。
            for (uint16 i = 0; i < gate_count && i < CAMERA_MAX_GATES; ++i)
            {
                // 数组里存的是 188×120 原图坐标，画十字时才换算到 128×81。
                uint16 sx = gate_centers[i].x * 128 / MT9V03X_W;
                uint16 sy = gate_centers[i].y * 81 / MT9V03X_H;

                tft180_draw_line(sx - 1, sy, sx + 1, sy, RGB565_GREEN);
                tft180_draw_line(sx, sy - 1, sx, sy + 1, RGB565_GREEN);
            }
        tft180_show_int(65, 90, gate_count, 2);

        // 此处编写需要循环执行的代码
    }
}

#pragma section all restore
// **************************** 代码区域 ****************************

