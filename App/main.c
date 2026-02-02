/*!  
 *     COPYRIGHT NOTICE
 *     Copyright (c) 2013,山外科技
 *     All rights reserved.
 *     技术讨论：山外初学论坛 http://www.vcan123.com 
 *
 *     除注明出处外，以下所有内容版权均属山外科技所有，未经允许，不得用于商业用途，
 *     修改内容时必须保留山外科技的版权声明。 
 *
 * @file       main.c
 * @brief      山外K60 平台主程序
 * @author     山外科技
 * @version    v5.0
 * @date       2013-08-28
 */

#include "common.h"   
#include "include.h"  
extern char rs[];
/*
 *  @brief      main函数
 *  @since      v5.0
 *  @note       测试 LED 功能是否正常
                看到的效果是LED0和LED1同时亮灭闪烁
 */

void uart2_handler(void)
{
  char ch;
    UARTn_e uratn = UART2;
    
    if(UART_S1_REG(UARTN[uratn]) & UART_S1_RDRF_MASK)   //接收数据寄存器满
    {
        //用户需要处理接收数据
        uart_getchar   (UART2, &ch);                    //无限等待接受1个字节
        uart_putchar   (UART2 , ch);                    //发送字符串
    }
}
  
 

void main()
{ 
char ts[]={'R','O','L','1','R','C','L','O','L','1','R','3','L','C','R','1','L','1','L','O','L','1','R','1','L','C','R','O','R','1','L','3','R','C','L','1','R','1','L','O','R','3','L','C','L','2','L','O','R','2','L','C','L','1','R','O','L','1','R','1','R','C','L','O','R','3','L','C','L','1','R','O','L','1','R','C','R','3','L','O','R','1','L','1','L','C','L','3','R','3','R','O','R','1','L','1','R','C','L','O','L','1','L','C','R','3','R','O','R','1','L','1','R','C','L','1','R','1','R','O','R','1','L','2','R','C','L','2','R','3','L','O','R','3','L','C','L','2','L','O','R','1','L','C','R','O','R','1','R','C','L','2','R','1','L','O','R','1','L','C','R','O','L','2','R','1','R','C','R','1','L','2','p'};
OLED_Init();
uart_init(UART2,19200);     //初始化串口(UART3 是工程里配置为printf函数输出端口，故已经进行初始化)
set_vector_handler(UART2_RX_TX_VECTORn,uart2_handler);   // 设置中断复位函数到中断向量表里 uart_rx_irq_en (UART3);//开串口接收中断 
init_all();
L_AIR_CLOSE;
R_AIR_CLOSE;
Manually_fill_light();     
Uart_Receive(); 
classify(rs);
Move();
L_AIR_OPEN;
R_AIR_OPEN;
  
while(1)
{ 
   //test();

  ;
  }
}
 


