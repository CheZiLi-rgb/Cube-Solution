#ifndef _MAIN_CONTORL_H_
#define _MAIN_CONTORL_H_

#define L_MOTOR_PULL_UP  gpio_set (PTB5,1)
#define L_MOTOR_PULL_DOWN  gpio_set (PTB5,0)
#define L_MOTOR_DIR_N gpio_set (PTB3,1)
#define L_MOTOR_DIR_S gpio_set (PTB3,0)
#define R_MOTOR_PULL_UP  gpio_set (PTB1,1)
#define R_MOTOR_PULL_DOWN  gpio_set (PTB1,0)
#define R_MOTOR_DIR_N gpio_set (PTA29,1)
#define R_MOTOR_DIR_S gpio_set (PTA29,0)
#define L_AIR_OPEN   gpio_set (PTA27,1)
#define L_AIR_CLOSE   gpio_set (PTA27,0)
#define R_AIR_OPEN   gpio_set (PTA25,1)
#define R_AIR_CLOSE   gpio_set (PTA25,0)
#define   interrupt_hand_open 50
#define   interrupt_hand_close 70
#define   delay_hand_open pit_delay_ms(PIT0,interrupt_hand_open)
#define   delay_hand_close pit_delay_ms(PIT0,interrupt_hand_close)
void MoveL1(uint16 AcDelay[],uint16 AcNum,uint16 ratio);
void MoveL2(uint16 AcDelay[],uint16 AcNum,uint16 ratio);
void MoveL3(uint16 AcDelay[],uint16 AcNum,uint16 ratio);
void MoveR1(uint16 AcDelay[],uint16 AcNum,uint16 ratio);
void MoveR2(uint16 AcDelay[],uint16 AcNum,uint16 ratio);
void MoveR3(uint16 AcDelay[],uint16 AcNum,uint16 ratio);
void init_all();
void Uart_Receive();
void classify(char classify[]);
void Move();
void turn_judge_and_move_left();
void test();
void Manually_fill_light();
void Manually_show();
void adjust();
#endif  //_MAIN_CONTORL_H_