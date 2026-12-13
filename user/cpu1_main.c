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

void send(void)
{
	static uint8 div = 0;
    static uint8 t = 2;
	float ch[8];

	if (++div < t) {
		return;
	}
	div = 0;

    ch[0] = motor_forward.pid->target;   	  /* CH0 目标 counts/us   */
    ch[1] = motor_forward.speed;         	  /* CH1 实测 counts/us   */
	ch[2] = motor_forward.pwm;         		  /* CH2 占空比           */
	ch[3] = motor_forward.pid->kp;            /* CH3 kp              */
	ch[4] = motor_forward.pid->ki;            /* CH4 ki              */
	ch[5] = motor_forward.pid->kd;            /* CH5 kd              */
    ch[6] = (float)motor_forward.total_cnt;   /* CH6 总计数           */
	ch[7] = motor_forward.pid->error;         /* CHt error           */

	vofa_send(ch, 8U);
}

#define CMD_BUF_SIZE    32
static uint8 cmd_buf[CMD_BUF_SIZE];
static uint8 cmd_len = 0;
static uint8 cmd_ready = 0;

static float str_to_float(char *s)
{
    float v    = 0.0f;
    float frac = 0.1f;
    int   sign = 1;

    while (*s == ' ') {
        s++;
    }
		
    if (*s == '-') {
        sign = -1;
        s++;
    }
    
    while ((*s >= '0') && (*s <= '9')) {
        v = v * 10.0f + (float)(*s - '0');
        s++;
    }

    if (*s == '.') {
        s++;
        while ((*s >= '0') && (*s <= '9')) {
            v    += (float)(*s - '0') * frac;
            frac *= 0.1f;
            s++;
        }
    }

    return (sign < 0) ? -v : v;
}

static void cmd_process(){
	if (cmd_ready == 0) {
     return;
  }
	
	uint8 len = cmd_len;
	char line[len + 1];
	for(int i = 0; i < len; i++){
		line[i] = cmd_buf[i];
	}
	line[len] = '\0';
	cmd_len   = 0;
	cmd_ready = 0;
	
	if (len < 2U || line[0] != '#') {
        return;
    }

    switch (line[1]) {
        case 'K':
        case 'k':
            motor_forward.pid->kp = str_to_float(&line[2]);
            break;
        case 'I':
        case 'i':
            motor_forward.pid->ki = str_to_float(&line[2]);
            break;
        case 'D':
        case 'd':
            motor_forward.pid->kd = str_to_float(&line[2]);
            break;
        case 'T':
        case 't':
            motor_forward.pid->target = str_to_float(&line[2]);
                if (motor_forward.pid->target >  500.0f) motor_forward.pid->target =  500.0f;
                if (motor_forward.pid->target < -500.0f) motor_forward.pid->target = -500.0f;
            break;
        case 'S':
        case 's':
            motor_forward.pid->target = 0.0f;
            motor_forward.pwm         = 0.0f;
            break;
        default:
            break;
    }
}

static void byte_process(uint8 rx){
		if(rx == '#'){
			cmd_len = 0;
			cmd_buf[cmd_len] = rx;
			cmd_len++;
			return;
		}
		
		if(cmd_len == 0){
			cmd_ready = 0;
			return;
		}
		
		if(rx == '\n' || rx == '\r' || rx == ';'){
			cmd_ready = 1;
			return;
		}else if((cmd_len < (CMD_BUF_SIZE - 1))){
			cmd_buf[cmd_len] = rx;
			cmd_len++;
			return;
		}else{
			cmd_len = 0;
			return;
		}
}


// **************************** 代码区域 ****************************
void core1_main(void)
{
    disable_Watchdog();                     // 关闭看门狗
    interrupt_global_enable(0);             // 打开全局中断
    // 此处编写用户代码 例如外设初始化代码等
    motor_init(&motor_forward, &motor_forward_pid, P21_5, ATOM0_CH2_P21_4, TIM4_ENCODER, TIM4_ENCODER_CH1_P02_8, TIM4_ENCODER_CH2_P00_9);
    motor_setPID(&motor_forward, 1, 0, 0);
    IMU_init();
    vofa_init(UART_2, 460800, UART2_TX_P10_5, UART2_RX_P10_6);
    // setTargetSpeed(&motor_forward, 1000);
    setMotorSpeed(&motor_forward, 10000);
    setMotorSpeed(&motor_forward, 800);
    // 此处编写用户代码 例如外设初始化代码等
    cpu_wait_event_ready();                 // 等待所有核心初始化完毕
    
    // get_imu_all_data();
    // kalman_init(&kal_x, get_roll(), 1, 4, 0.01, 0.001, 500);
    // kalman_init(&kal_y, get_pitch(), 1, 4, 0.01, 0.001, 500);

    pit_ms_init(CCU60_CH1, 1);
    interrupt_global_enable(0);
    system_start();
    uint32 last_ms = 0;
    uint32 last_us = system_getval_us();

    static int8 rx_result = 0;
	static uint8 rx;
    while (TRUE)
    {
        // 此处编写需要循环执行的代码
        while ((rx_result = vofa_rx_read(&rx)) == 1)
        {
            byte_process(rx);
        }
            
        cmd_process();

        if (rx_result == -1)
        {
            cmd_len = 0U;
            cmd_ready = 0U;
        }

        if((uint32)(cpu1_ms - last_ms) >= 5){
            uint32 now_us;
            uint32 dt_us;
            last_ms = cpu1_ms;
            now_us  = system_getval_us();
            dt_us   = now_us - last_us;
            last_us = now_us;

            float time_s = dt_us / 1000000.0f;
            Encoder_Update(&motor_forward, time_s);
            motorPID(&motor_forward);
            // updateMotorSpeed(&motor_forward);
            get_imu_all_data();
            kalman_updata(&kal_x, get_roll(), gx, (float)time_s);
            kalman_updata(&kal_y, get_pitch(), gy, (float)time_s);
            send();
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
