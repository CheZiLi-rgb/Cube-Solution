#include "common.h"
#include "include.h"

uint16 maximum=0;
uint16 g_radio=10;
uint16 g_num=0;
uint16 *g_90;
uint8 multiple_flag=1;

#define DD90Num  532
#define DD90_deceleration_ratio 5

#define ND90Num  512
#define ND90_deceleration_ratio 5

#define KZ90Num  512
#define KZ90_deceleration_ratio 5

#define LED1_PWM_adjust FTM_PWM_Duty(FTM0, FTM_CH0,fill_num[1]*10);
#define LED2_PWM_adjust FTM_PWM_Duty(FTM0, FTM_CH1,fill_num[2]*10);
#define LED3_PWM_adjust FTM_PWM_Duty(FTM0, FTM_CH2,fill_num[3]*10);
#define LED4_PWM_adjust FTM_PWM_Duty(FTM0, FTM_CH3,fill_num[4]*10);
#define LED5_PWM_adjust FTM_PWM_Duty(FTM2, FTM_CH0,fill_num[5]*10);
#define LED6_PWM_adjust FTM_PWM_Duty(FTM2, FTM_CH1,fill_num[6]*10);
const int MotorSub = 8192;  //步进电机细分数
uint16 DD90[532]={
542,167,117,94,79,69,62,56,52,48,45,42,40,38,36,35,34,32,31,30,29,28,27,27,26,
25,25,24,23,23,22,22,22,21,21,20,20,20,19,19,19,18,18,18,18,17,17,17,17,16,
16,16,16,16,15,15,15,15,15,15,14,14,14,14,14,14,14,13,13,13,13,13,13,13,13,
13,12,12,12,12,12,12,12,12,12,12,11,11,11,11,11,11,11,11,11,11,11,11,11,10,
10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,10,9,9,9,9,9,9,9,9,
9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,8,8,8,8,8,8,8,8,8,8,
8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,7,7,7,7,
7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,
7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,6,6,6,6,6,6,6,6,
6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,
6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,
6,6,6,6,6,6,6,6,6,6,6,6,5,5,5,5,5,5,5,5,5,5,5,5,5,
5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,
5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,
5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,
5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,
5,5,5,5,5,5,5,5,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,
4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,
4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,
4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,
4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,
4,4,4,4,4,4,4
};
uint16 ND90[512]={
276,98,69,55,46,41,36,33,30,28,26,25,24,22,21,20,20,19,18,18,17,16,16,16,15,
15,14,14,14,13,13,13,13,12,12,12,12,11,11,11,11,11,11,10,10,10,10,10,10,10,
9,9,9,9,9,9,9,9,9,9,8,8,8,8,8,8,8,8,8,8,8,8,8,7,7,
7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,7,6,6,6,6,6,6,6,6,6,
6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,5,5,5,5,5,5,
5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,
5,5,5,5,5,5,5,5,5,5,5,5,5,5,5,4,4,4,4,4,4,4,4,4,4,
4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,
4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,
4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,
3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
3,3,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
2,2,2,2,2,2,2,2,2,2,2,2

};

uint16 KZ90[512]={
150,65,46,37,31,27,24,22,20,19,18,17,16,15,14,14,13,13,12,12,11,11,11,10,10,
10,10,9,9,9,9,9,8,8,8,8,8,8,8,7,7,7,7,7,7,7,7,7,6,6,
6,6,6,6,6,6,6,6,6,6,6,6,6,5,5,5,5,5,5,5,5,5,5,5,5,
5,5,5,5,5,5,5,5,5,5,5,4,4,4,4,4,4,4,4,4,4,4,4,4,4,
4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,4,
4,4,4,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,
3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,3,2,2,
2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,
2,2,2,2,2,2,2,2,2,2,2,2

};


uint16 fill_num[7]={0};
typedef struct 
{
  uint8 Left_Hand;
  uint8 Right_Hand;
  uint16 Left_Arm;
  uint16 Right_Arm;
}Hand;
Hand  Robot_Hand_Arm;

uint8 action_Hand_arm[150]={0};
uint8 action_direction[150]={0};
char rs[]={0};
uint16 len=0;

void Uart_Receive()
{uint16 ur_flag=1;
  while(ur_flag)  
  {while( !UART_RCFIFO_REG(UARTN[UART2]) );
      uart_getchar(UART2,&rs[0]);
    if(rs[0]=='p')
    { 
      
      while(rs[len-1]!='p')
        {
          uart_getchar(UART2,&rs[len]);
        //  uart_putchar   (UART2,rs[len]);
          len++;  
        } 
       ur_flag=0;
     
    }
    
  }
 // uart_putchar   (UART2,'0');
}

void MoveL1(uint16 AcDelay[],uint16 AcNum,uint16 ratio)
{
	  int i;
	  int totalPulse=MotorSub/4;		
                 L_MOTOR_DIR_S;
	  pit_delay_us(PIT0,10) ;
		for(i=0;i<AcNum;i++)                     //加速阶段
		{
			L_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,((int)(AcDelay[i]*ratio)));
			L_MOTOR_PULL_DOWN;
			pit_delay_us(PIT0,((int)(AcDelay[i]*ratio)));
		}
		
		for(i=AcNum;i<totalPulse-AcNum;i++)           //匀速阶段
		{
			L_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,AcDelay[AcNum-1]*ratio);
			L_MOTOR_PULL_DOWN;
			 pit_delay_us(PIT0,AcDelay[AcNum-1]*ratio);
		}

		for(i=totalPulse-AcNum;i<totalPulse;i++)  //减速阶段
		{
			L_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,(int)(AcDelay[totalPulse-i-1]*ratio));
			L_MOTOR_PULL_DOWN;
			 pit_delay_us(PIT0,(int)(AcDelay[totalPulse-i-1]*ratio));
		}             
		//g_RobotHand.LeftDir += 1;
}


void MoveL2(uint16 AcDelay[],uint16 AcNum,uint16 ratio)
{
	  int i;
	  int totalPulse=MotorSub/2;
	  L_MOTOR_DIR_N;
	  pit_delay_us(PIT0,10) ;
		for(i=0;i<AcNum;i++)                     //加速阶段
		{
			L_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,((int)(AcDelay[i]*ratio)));
			L_MOTOR_PULL_DOWN;
			pit_delay_us(PIT0,((int)(AcDelay[i]*ratio)));
		}
		
		for(i=AcNum;i<totalPulse-AcNum;i++)           //匀速阶段
		{
			L_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,AcDelay[AcNum-1]*ratio);
			L_MOTOR_PULL_DOWN;
			 pit_delay_us(PIT0,AcDelay[AcNum-1]*ratio);
		}

		for(i=totalPulse-AcNum;i<totalPulse;i++)  //减速阶段
		{
			L_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,(int)(AcDelay[totalPulse-i-1]*ratio));
			L_MOTOR_PULL_DOWN;
			 pit_delay_us(PIT0,(int)(AcDelay[totalPulse-i-1]*ratio));
		}             
		//g_RobotHand.LeftDir += 1;
}

void MoveL3(uint16 AcDelay[],uint16 AcNum,uint16 ratio)
{
	  int i;
	  int totalPulse=MotorSub/4;
		L_MOTOR_DIR_N;
	  pit_delay_us(PIT0,10) ;
		for(i=0;i<AcNum;i++)                     //加速阶段
		{
			L_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,((int)(AcDelay[i]*ratio)));
			L_MOTOR_PULL_DOWN;
			pit_delay_us(PIT0,((int)(AcDelay[i]*ratio)));
		}
		
		for(i=AcNum;i<totalPulse-AcNum;i++)           //匀速阶段
		{
			L_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,AcDelay[AcNum-1]*ratio);
			L_MOTOR_PULL_DOWN;
			 pit_delay_us(PIT0,AcDelay[AcNum-1]*ratio);
		}

		for(i=totalPulse-AcNum;i<totalPulse;i++)  //减速阶段
		{
			L_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,(int)(AcDelay[totalPulse-i-1]*ratio));
			L_MOTOR_PULL_DOWN;
			 pit_delay_us(PIT0,(int)(AcDelay[totalPulse-i-1]*ratio));
		}             
		//g_RobotHand.LeftDir += 1;
}

void MoveR1(uint16 AcDelay[],uint16 AcNum,uint16 ratio)
{
	  int i;
	  int totalPulse=MotorSub/4;		
          R_MOTOR_DIR_S;
	  pit_delay_us(PIT0,10) ;
		for(i=0;i<AcNum;i++)                     //加速阶段
		{
			R_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,((int)(AcDelay[i]*ratio)));
			R_MOTOR_PULL_DOWN;
			pit_delay_us(PIT0,((int)(AcDelay[i]*ratio)));
		}
		
		for(i=AcNum;i<totalPulse-AcNum;i++)           //匀速阶段
		{
			R_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,AcDelay[AcNum-1]*ratio);
			R_MOTOR_PULL_DOWN;
			 pit_delay_us(PIT0,AcDelay[AcNum-1]*ratio);
		}

		for(i=totalPulse-AcNum;i<totalPulse;i++)  //减速阶段
		{
			R_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,(int)(AcDelay[totalPulse-i-1]*ratio));
			R_MOTOR_PULL_DOWN;
			 pit_delay_us(PIT0,(int)(AcDelay[totalPulse-i-1]*ratio));
		}             
		//g_RobotHand.LeftDir += 1;
}

 
void MoveR2(uint16 AcDelay[],uint16 AcNum,uint16 ratio)
{
	  int i;
	  int totalPulse=MotorSub/2;
		R_MOTOR_DIR_N;
	  pit_delay_us(PIT0,10) ;
		for(i=0;i<AcNum;i++)                     //加速阶段
		{
			R_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,((int)(AcDelay[i]*ratio)));
			R_MOTOR_PULL_DOWN;
			pit_delay_us(PIT0,((int)(AcDelay[i]*ratio)));
		}
		
		for(i=AcNum;i<totalPulse-AcNum;i++)           //匀速阶段
		{
			R_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,AcDelay[AcNum-1]*ratio);
			R_MOTOR_PULL_DOWN;
			 pit_delay_us(PIT0,AcDelay[AcNum-1]*ratio);
		}

		for(i=totalPulse-AcNum;i<totalPulse;i++)  //减速阶段
		{
			R_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,(int)(AcDelay[totalPulse-i-1]*ratio));
			R_MOTOR_PULL_DOWN;
			 pit_delay_us(PIT0,(int)(AcDelay[totalPulse-i-1]*ratio));
		}             
		//g_RobotHand.LeftDir += 1;
}

void MoveR3(uint16 AcDelay[],uint16 AcNum,uint16 ratio)
{
	  int i;
	  int totalPulse=MotorSub/4;
		R_MOTOR_DIR_N;
	  pit_delay_us(PIT0,10) ;
		for(i=0;i<AcNum;i++)                     //加速阶段
		{
			R_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,((int)(AcDelay[i]*ratio)));
			R_MOTOR_PULL_DOWN;
			pit_delay_us(PIT0,((int)(AcDelay[i]*ratio)));
		}
		
		for(i=AcNum;i<totalPulse-AcNum;i++)           //匀速阶段
		{
			R_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,AcDelay[AcNum-1]*ratio);
			R_MOTOR_PULL_DOWN;
			 pit_delay_us(PIT0,AcDelay[AcNum-1]*ratio);
		}

		for(i=totalPulse-AcNum;i<totalPulse;i++)  //减速阶段
		{
			R_MOTOR_PULL_UP;
			 pit_delay_us(PIT0,(int)(AcDelay[totalPulse-i-1]*ratio));
			R_MOTOR_PULL_DOWN;
			 pit_delay_us(PIT0,(int)(AcDelay[totalPulse-i-1]*ratio));
		}             
		//g_RobotHand.LeftDir += 1;
}

  
void init_all()
{
  for(uint8 i=0;i<150;i++)
  {action_Hand_arm[i]=-1;
  action_direction[i]=-1;
    rs[i]=-1;
  }
  Robot_Hand_Arm.Left_Hand=1;
  Robot_Hand_Arm.Right_Hand=1;
  
   gpio_init (PTA7,GPI,1);//拨码开关1
  gpio_init (PTA6,GPI,1);//拨码开关4
    gpio_init (PTB6,GPI,1);//按键1
    gpio_init (PTB8,GPI,1);//按键2
   gpio_init (PTB9,GPI,1);//按键3
    gpio_init (PTB7,GPI,1);//按键4
//    
//    gpio_init (PTB8,GPI,1);
////    gpio_init (PTB9,GPI,1);
////    gpio_init (PTB7,GPI,1);
//       gpio_init (PTB9,GPO,1);
//    gpio_init (PTB7,GPO,1);
//    gpio_init (PTB17,GPO,1);
    
      gpio_init (PTB5,GPO,1);//L_MOTOR_PULL
    gpio_init (PTB3,GPO,1);//L_MOTOR_DIR
    gpio_init (PTB1,GPO,1);//R_MOTOR_PULL
     gpio_init (PTA29,GPO,1);//R_MOTOR_DIR
         gpio_init (PTA27,GPO,0);//L_AIR
     gpio_init (PTA25,GPO,0);//R_AIR
     
//        gpio_init (PTB1,GPO,1);
//    gpio_init (PTA7,GPO,1);
//    gpio_init (PTB19,GPO,1);
//    gpio_set (PTA18,1);
     
  FTM_PWM_init(FTM0, FTM_CH0,1000,0);
  FTM_PWM_init(FTM0, FTM_CH1,1000,0);
  FTM_PWM_init(FTM0, FTM_CH2,1000,0);
  FTM_PWM_init(FTM0, FTM_CH3,1000,0);
  FTM_PWM_init(FTM2, FTM_CH0,1000,0);
  FTM_PWM_init(FTM2, FTM_CH1,1000,0);
  fill_num[1] = flash_read(200,0,uint16);
  fill_num[2] = flash_read(201,0,uint16);
  fill_num[3] = flash_read(202,0,uint16);
  fill_num[4] = flash_read(203,0,uint16);
  fill_num[5] = flash_read(204,0,uint16);
  fill_num[6] = flash_read(205,0,uint16);
}


void classify(char classify[])
{
  //uart_putchar   (UART2,'1');
  uint16 i;
  for( i=0;classify[i]!='p';i++)
    {if(i%2==0)
      {
        action_direction[i/2]=classify[i];
        
      }
         if(i%2==1)
      {
        action_Hand_arm[i/2]=classify[i];
      }
    }
  
 
 //  uart_putchar   (UART2,'2');
 maximum=i/2; 
   // uart_putbuff(UART2,action_direction,maximum);
  // uart_putbuff(UART2,action_Hand_arm,maximum); 

}

void Move()
{       
  for(uint16 i=0;i<maximum;i++)
    {
          if(action_direction[i]=='L')
        {Robot_Hand_Arm.Left_Arm=1;
        Robot_Hand_Arm.Right_Arm=0;
   
       //   uart_putchar    (UART2,'l');
          
          if(action_Hand_arm[i]=='O')
          {    
        //    uart_putchar    (UART2,'o');
            
            Robot_Hand_Arm.Left_Hand=0;
          L_AIR_OPEN;
          delay_hand_open;
          }
          else if(action_Hand_arm[i]=='C')
          { 
         //   uart_putchar   (UART2,'c');
            
            Robot_Hand_Arm.Left_Hand=1;
          L_AIR_CLOSE;
          delay_hand_close;
          }
          else if(action_Hand_arm[i]=='1')
          { 
        //    uart_putchar    (UART2,'1');
            
            turn_judge_and_move_left();
            MoveL1(g_90,g_num,g_radio);
pit_delay_ms(PIT0,10);
          }
              else if(action_Hand_arm[i]=='2')
          { 
        //  uart_putchar    (UART2,'2');
            
            turn_judge_and_move_left();
           MoveL2(g_90,g_num,g_radio) ;
          if(Robot_Hand_Arm.Right_Hand==1&&Robot_Hand_Arm.Left_Hand==1)
            pit_delay_ms(PIT0,80);
pit_delay_ms(PIT0,10);
          }
              else if(action_Hand_arm[i]=='3')
          {  
         //  uart_putchar    (UART2,'3');
            
            turn_judge_and_move_left();
             MoveL3(g_90,g_num,g_radio) ;
pit_delay_ms(PIT0,10);
          }
        }
        
       else if(action_direction[i]=='R')
        { 
       //   uart_putchar    (UART2,'r');
          
          Robot_Hand_Arm.Left_Arm=0;
        Robot_Hand_Arm.Right_Arm=1;
          if(action_Hand_arm[i]=='O')
          { 
        //    uart_putchar    (UART2,'o');
            
            Robot_Hand_Arm.Right_Hand=0;
           R_AIR_OPEN;
          delay_hand_open;
          }
           else if(action_Hand_arm[i]=='C')
          { 
       //  uart_putchar    (UART2,'c');
            
            Robot_Hand_Arm.Right_Hand=1;
           R_AIR_CLOSE;
          delay_hand_close;
          }
              else if(action_Hand_arm[i]=='1')
          { 
       //     uart_putchar    (UART2,'1');
            
            turn_judge_and_move_left();
             MoveR1(g_90,g_num,g_radio) ;
           pit_delay_ms(PIT0,10);
          }
              else if(action_Hand_arm[i]=='2')
          { 
        //    uart_putchar    (UART2,'2');
            
            turn_judge_and_move_left();
            MoveR2(g_90,g_num,g_radio);
    if(Robot_Hand_Arm.Right_Hand==1&&Robot_Hand_Arm.Left_Hand==1)
            pit_delay_ms(PIT0,80);
pit_delay_ms(PIT0,10);
          }
              else if(action_Hand_arm[i]=='3')
          {  
       //     uart_putchar    (UART2,'3');
            
            turn_judge_and_move_left();
            MoveR3(g_90,g_num,g_radio);
pit_delay_ms(PIT0,10);
          }
        }
      
    }
  ;
}
void turn_judge_and_move_left()
{  if(Robot_Hand_Arm.Left_Arm==1&&Robot_Hand_Arm.Right_Arm==0)
      { if(Robot_Hand_Arm.Right_Hand==0)
              {g_radio=DD90_deceleration_ratio;
                g_num=DD90Num;
                g_90=DD90;
              }
        else if(Robot_Hand_Arm.Right_Hand==1)
              {
                if(Robot_Hand_Arm.Left_Hand==1)
                {
                g_radio=ND90_deceleration_ratio;
                g_num=ND90Num;
                g_90=ND90;
                }
                if(Robot_Hand_Arm.Left_Hand==0)
                {
                g_radio=KZ90_deceleration_ratio;
                g_num=KZ90Num;
                g_90=KZ90;
                }
              }
      }
   
   if(Robot_Hand_Arm.Left_Arm==0&&Robot_Hand_Arm.Right_Arm==1)
      { if(Robot_Hand_Arm.Left_Hand==0)
              {g_radio=DD90_deceleration_ratio;
                g_num=DD90Num;
                g_90=DD90;
              }
        else if(Robot_Hand_Arm.Left_Hand==1)
              {
                if(Robot_Hand_Arm.Right_Hand==1)
                {
                g_radio=ND90_deceleration_ratio;
                g_num=ND90Num;
                g_90=ND90;
                }
                if(Robot_Hand_Arm.Right_Hand==0)
                {
                g_radio=KZ90_deceleration_ratio;
                g_num=KZ90Num;
                g_90=KZ90;
                }
              }
      }
}


 
  
void test()
{  
  L_AIR_OPEN;
delay_hand_open;
pit_delay(PIT0,20000);
L_AIR_CLOSE;
 delay_hand_close;          
MoveR1(DD90,512,50);
MoveR2(DD90,512,50);
MoveR3(DD90,512,50);
 
 delay_hand_close;
  R_AIR_OPEN;
  delay_hand_open;
  pit_delay(PIT0,20000);
   R_AIR_CLOSE;
    delay_hand_close;         
MoveL1(DD90,512,50);
MoveL2(DD90,512,50);
MoveL3(DD90,512,50);
 
 
}
 
 


void Manually_fill_light()
{uint8 a,b;
 a=gpio_get(PTA7);
 b=gpio_get(PTA6);
 fill_num[0]=1;
 if(a==0)
 {OLED_P6x8Str(0,0,"Manually");
 OLED_P6x8Str(0,2,"LED1");
 OLED_P6x8Str(64,2,"LED2");
 OLED_P6x8Str(0,3,"LED3");
 OLED_P6x8Str(64,3,"LED4");
 OLED_P6x8Str(0,4,"LED5");
 OLED_P6x8Str(64,4,"LED6");
   while(b)
 { 
   Manually_show();
   adjust();
   b=gpio_get(PTA6);
 }
 OLED_Fill(0);
 OLED_P6x8Str(0,0,"start");
 }
       flash_erase_sector(200);
      flash_write(200,0,fill_num[1]);
      flash_erase_sector(201);
      flash_write(201,0,fill_num[2]);
      flash_erase_sector(202);
      flash_write(202,0,fill_num[3]);
      flash_erase_sector(203);
      flash_write(203,0,fill_num[4]);
      flash_erase_sector(204);
      flash_write(204,0,fill_num[5]);
      flash_erase_sector(205);
      flash_write(205,0,fill_num[6]);
      pit_delay_ms(PIT0,10);

}

 void Manually_show()
{ OLED_Print_Num(64,0,fill_num[0]); 
  OLED_Print_Num(30,2,fill_num[1]);
  OLED_Print_Num(90,2,fill_num[2]);
  OLED_Print_Num(30,3,fill_num[3]);
  OLED_Print_Num(90,3,fill_num[4]);
  OLED_Print_Num(30,4,fill_num[5]);
  OLED_Print_Num(90,4,fill_num[6]); 
  OLED_Print_Num(64,6,multiple_flag); 
  LED1_PWM_adjust;
  LED2_PWM_adjust;
  LED3_PWM_adjust;
  LED4_PWM_adjust;
  LED5_PWM_adjust;
  LED6_PWM_adjust;
  
}
void adjust()
{uint8 i,j,k,l;
  i=gpio_get(PTB6);    //转换模式
  j=gpio_get(PTB8);    //加8
  k=gpio_get(PTB9);     //减9
  l=gpio_get(PTB7);      //倍数 7
  if(i==0)
    {pit_delay_ms(PIT0,10);
     i=gpio_get(PTB6);
       if(i==0)
       {
         fill_num[0]++;
         if(fill_num[0]>=7)
           fill_num[0]=1;
         while(!i)
         {
           i=gpio_get(PTB6);
         }
       }
    }
  
  if(j==0)
    {pit_delay_ms(PIT0,10);
     j=gpio_get(PTB8);
       if(j==0)
       {
         fill_num[fill_num[0]]=fill_num[fill_num[0]]+multiple_flag;
         if(fill_num[fill_num[0]]>=101)
           fill_num[fill_num[0]]=100;
         while(!j)
         {
           j=gpio_get(PTB8);
         }
       }
    }
  
  if(k==0)
    {pit_delay_ms(PIT0,10);
     k=gpio_get(PTB9);
       if(k==0)
       {
         fill_num[fill_num[0]]=fill_num[fill_num[0]]-multiple_flag;;
         if(fill_num[fill_num[0]]>65000)
           fill_num[fill_num[0]]=0;
         while(!k)
         {
           k=gpio_get(PTB9);
         }
       }
    }
  
    if(l==0)
    {pit_delay_ms(PIT0,10);
     l=gpio_get(PTB7);
       if(l==0)
       {
         multiple_flag++;
         if(multiple_flag>=11)
           multiple_flag=1;
         while(!l)
         { 
           
           l=gpio_get(PTB7);
         }
       }
    }
}