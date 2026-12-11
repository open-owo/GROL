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
#include <math.h>
#include <stdio.h>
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
    tft180_set_font(TFT180_6X8_FONT);
    tft180_show_string(6, 10, "Pacc deg");
    tft180_show_string(6, 28, "Pkf  deg");
    tft180_show_string(6, 46, "Gx   d/s");
    tft180_show_string(6, 64, "Gy   d/s");
    tft180_show_string(6, 82, "Gz   d/s");
    tft180_show_string(6, 100, "|A|  g");

    pit_ms_init(CCU60_CH0, 1);
    interrupt_global_enable(0);
    while (TRUE)
    {
        // 此处编写需要循环执行的代码

        // memcpy(my_camera_gray, mt9v03x_image, sizeof(my_camera_gray));  //复制图像数组
        // img_threshold = Ostu(my_camera_gray);
        // set_image_binary(img_threshold);
        // tft180_show_int(5, 90, img_threshold, 3);
        // tft180_show_gray_image(0,0,my_camera_binary[0],MT9V03X_W,MT9V03X_H,128,81,0);      //显示二值化图像
        if(tickms1){
            get_imu_all_data();
            kalman_updata(&kal_x, get_roll(), gx, 1/1000.0f);
            kalman_updata(&kal_y, get_pitch(), gy, 1/1000.0f);
            tickms1 = 0;
        }
        if(tickms50>=50){
            char value[8];
            const float acc_magnitude = sqrtf((float)(ax * ax + ay * ay + az * az));

            snprintf(value, sizeof(value), "%7.1f", get_pitch());
            tft180_show_string(68, 10, value);
            snprintf(value, sizeof(value), "%7.1f", kal_y.angle);
            tft180_show_string(68, 28, value);
            snprintf(value, sizeof(value), "%+7.1f", gx);
            tft180_show_string(68, 46, value);
            snprintf(value, sizeof(value), "%+7.1f", gy);
            tft180_show_string(68, 64, value);
            snprintf(value, sizeof(value), "%+7.1f", gz);
            tft180_show_string(68, 82, value);
            snprintf(value, sizeof(value), "%7.3f", acc_magnitude);
            tft180_show_string(68, 100, value);
            tickms50=0;
        }
        // 此处编写需要循环执行的代码
    }
}

#pragma section all restore
// **************************** 代码区域 ****************************

