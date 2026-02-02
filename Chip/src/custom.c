#include "include.h"
#include "math.h"
//#include "oled.h"
extern char rs[];
extern char rs2[];
char turn_start;
//char get[]="";
char *str_1="1",*str_2;
int16 len=0;
void delay_turn(void)
{
  pit_delay_ms(PIT1,220);
}

void delay_touch(void)
{
  pit_delay_ms(PIT1,80);
}

void hand_right_close(void)
{
  gpio_set(PTB9,0);
}

void hand_right_open(void)
{
  gpio_set(PTB9,1);
}

void hand_left_close(void)
{
  gpio_set(PTB17,0);
}

void hand_left_open(void)
{
  gpio_set(PTB17,1);
}

void arm_right_0(void)
{
  gpio_set(PTB7,0);
}

void arm_right_90(void)
{
  gpio_set(PTB7,1);
}

void arm_left_0(void)
{
  gpio_set(PTB19,0);
}

void arm_left_90(void)
{
  gpio_set(PTB19,1);
}


void L_to_R(void)
{
  hand_right_close();  
  delay_touch();
  hand_left_open();
  delay_touch();
}

void R_to_L(void)
{
  hand_left_close();
  delay_touch();
  hand_right_open();
  delay_touch();
}
/*x R U' R D2 R' U R D2 R2*/
/*R U' R U R U R U' R' U' R2*/
void Uart_Receive()
{
  while( !UART_RCFIFO_REG(UARTN[UART3]) );
//  while(len<20)
//  {    
//    uart_getchar(UART3,&rs[len]);
//    len++;      
//  }    
  while(rs[len-1]!='p')
  {
    uart_getchar(UART3,&rs[len]);
    len++;  
  } 
}

void  get_img(void)
{
  char i;
  for(i=3;i>0;i--)                         /***先读取侧边四个面**/
  {   
    
    uart_getchar(UART3,&turn_start);    
    gpio_init (PTA17, GPO, 0);
    str_2=&turn_start;
    if(strcmp(str_2,str_1)==0)
    {
      hand_right_open();
      delay_touch();
      arm_left_90();
      delay_turn();
      L_to_R();
      arm_left_0();
      delay_turn();
      R_to_L();
      pit_delay_ms(PIT1,120);
      uart_putchar(UART3,turn_start); 
      turn_start=0;     
    }
  }
  hand_right_close();
  delay_touch();
  hand_left_open();  
  uart_getchar(UART3,&turn_start);
  str_2=&turn_start;
  if(strcmp(str_2,str_1)==0)      /***读取顶面**/
  {
    arm_right_90();
    delay_turn();
    R_to_L();
    arm_right_0();
    delay_turn();
    arm_left_90();
    delay_turn();
    L_to_R();
    pit_delay_ms(PIT1,130);
    uart_putchar(UART3,turn_start); 
    turn_start=0;  
  }
  uart_getchar(UART3,&turn_start);
  str_2=&turn_start;
  if(strcmp(str_2,str_1)==0)
  {
    R_to_L();
    arm_left_0();
    delay_turn();
    L_to_R();
    arm_left_90();
    delay_turn();
    R_to_L();
    arm_left_0();
    delay_turn();
    hand_right_close();
    pit_delay_ms(PIT1,200);
    uart_putchar(UART3,turn_start); 
    turn_start=0;   
  }

  Uart_Receive();
//  for(i=0;i<len;i++)
//    uart_putchar(UART3,rs[i]); 
}



