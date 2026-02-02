#ifndef __CUBE_H__
#define __CUBE_H__ 
   
#define   xuanzhuan_left_open  gpio_set (PTB7,1)    //1
#define   xuanzhuan_left_close  gpio_set (PTB7,0)   //2
#define   zhuazi_left_open  gpio_set (PTB9,1)       //3
#define   zhuazi_left_close  gpio_set (PTB9,0)      //4
#define   xuanzhuan_right_open  gpio_set (PTB19,1)   //5
#define   xuanzhuan_right_close  gpio_set (PTB19,0)  //6
#define   zhuazi_right_open  gpio_set (PTB17,1)     //7
#define   zhuazi_right_close  gpio_set (PTB17,0)   //8
#define   interrupt_zhuazi 50
#define   interrupt_xuanzhuan 220
#define   delay_zhuazi pit_delay_ms(PIT0,interrupt_zhuazi);
#define   delay_xuanzhuan pit_delay_ms(PIT0,interrupt_xuanzhuan);
void chaijie();
void cube();
void xunji(unsigned char x,char *y);
void shun_90_right();
void shun_180_right();
void ni_90_right();
void shun_180_left();
void shun_90_left();
void shun_180_left();
void ni_90_left();
void shun_90_left_kong();
void shun_180_left_kong();
void ni_90_left_kong();
void ni_90_right_kong();
void shun_180_right_kong();
void shun_90_right_kong();
void receive(char *recieve);
void chaijie();
void last();
#endif