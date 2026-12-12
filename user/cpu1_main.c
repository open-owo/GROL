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
* 文件名称          cpu1_main
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          ADS v1.10.2
* 适用平台          TC377TP
* 店铺链接          https://seekfree.taobao.com/
*
* 修改记录
* 日期              作者                备注
* 2022-11-03       pudding            first version
********************************************************************************************************************/

#include "zf_common_headfile.h"
#pragma section all "cpu1_dsram"
// 将本语句与#pragma section all restore语句之间的全局变量都放在CPU1的RAM中

arrPID motor_forward_pid = {0};
motor motor_forward = {0};
ium_kalman kal_x = {0};
ium_kalman kal_y = {0};
// **************************** 代码区域 ****************************
void core1_main(void)
{
    disable_Watchdog();                     // 关闭看门狗
    interrupt_global_enable(0);             // 打开全局中断
    // 此处编写用户代码 例如外设初始化代码等
    motor_init(&motor_forward, &motor_forward_pid, ATOM0_CH2_P21_4, P21_5, TIM4_ENCODER, TIM4_ENCODER_CH1_P02_8, TIM4_ENCODER_CH2_P00_9, 5);
    motor_setPID(&motor_forward, 10, 0, 0);
    IMU_init();
    setMotorSpeed(&motor_forward, 500);
    // 此处编写用户代码 例如外设初始化代码等
    cpu_wait_event_ready();                 // 等待所有核心初始化完毕
    
    // get_imu_all_data();
    // kalman_init(&kal_x, get_roll(), 1, 4, 0.01, 0.001, 500);
    // kalman_init(&kal_y, get_pitch(), 1, 4, 0.01, 0.001, 500);

    pit_ms_init(CCU60_CH1, 1);
    interrupt_global_enable(0);
    tft180_show_string(5, 110, "string1");
    while (TRUE)
    {
        // 此处编写需要循环执行的代码
        if(cpu1tickms5 >= 5){
            // Encoder_Update(&motor_forward);
            // motorPID(&motor_forward);
            // updateMotorSpeed(&motor_forward);
            get_imu_all_data();
            kalman_updata(&kal_x, get_roll(), gx, 5/1000.0f);
            kalman_updata(&kal_y, get_pitch(), gy, 5/1000.0f);
            cpu1tickms5 = 0;
        }
        // if(cpu1tickms50>=50){
        //     char string1[20];
        //     char string2[20];
        //     sprintf(string1, "%.1f",get_pitch());
        //     tft180_show_string(5, 110, string1);
        //     sprintf(string2, "%.1f",kal_y.angle);
        //     tft180_show_string(5, 130, string2);
        //     cpu1tickms50=0;
        // }

        // 此处编写需要循环执行的代码
    }
}
#pragma section all restore
