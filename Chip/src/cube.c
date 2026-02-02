#include "common.h"
#include "include.h"
unsigned char lenth;
char mian[]={'U','L','F','R','B','D'};
uint16 zhuanxiang[30];
uint16 fangxiang[30];
uint16 delet[300];
uint16 num=0;
unsigned char i,n,mus;

void ni_90_right()
{ delet[num]='7';num++;
    
  delet[num]='5';num++;
   
  delet[num]='8';num++;
   
  delet[num]='6';num++;
   
}

void shun_180_right()
{ delet[num]='7';num++;
    
  delet[num]='5';num++;
   
  delet[num]='8';num++;
   
  delet[num]='6';num++;
   
  delet[num]='7';num++;
   
  delet[num]='5';num++;
   
  delet[num]='8';num++;
   
  delet[num]='6';num++;
    
}

void shun_90_right()     //右爪子结尾闭合
{  
  delet[num]='5';num++;
   
  delet[num]='7';num++;
   
  delet[num]='6';num++;
   
  delet[num]='8';num++;
    
}

void ni_90_left()
{delet[num]='3';num++;
    
  delet[num]='1';num++;
   
  delet[num]='4';num++;
   
  delet[num]='2';num++;
    
}

void shun_180_left()
{delet[num]='3';num++;
     
  delet[num]='1';num++;
   
  delet[num]='4';num++;
   
  delet[num]='2';num++;
   
  delet[num]='3';num++;
   
  delet[num]='1';num++;
   
  delet[num]='4';num++;
   
  delet[num]='2';num++;
   
}

void shun_90_left()     //左爪子结尾闭合
{    
  delet[num]='1';num++;
  
  delet[num]='3';num++;
   
  delet[num]='2';num++;
   
  delet[num]='4';num++;
   
 
}

void ni_90_left_kong()   //右爪子结尾闭合
{delet[num]='3';num++;
     
 delet[num]='1';num++;
  
 delet[num]='4';num++;
  
 delet[num]='7';num++;
  
 delet[num]='2';num++;
  
 delet[num]='8';num++;
    
}

void shun_180_left_kong() //左爪子结尾闭合
{delet[num]='7';num++;
    
 delet[num]='1';num++;
  
 delet[num]='8';num++;
  
 delet[num]='3';num++;
 
 delet[num]='2';num++;
  
 delet[num]='4';num++;
 
 delet[num]='7';num++;
  
 delet[num]='1';num++;
  
 delet[num]='8';num++;
 
 delet[num]='3';num++;
  
 delet[num]='2';num++;
  
 delet[num]='4';num++;
    
}

void shun_90_left_kong()//左爪子结尾闭合
{
  delet[num]='7';num++;
     
 delet[num]='1';num++;
  
 delet[num]='8';num++;
 
 delet[num]='3';num++;
  
 delet[num]='2';num++;
  
 delet[num]='4';num++;
 
 
}

void ni_90_right_kong()//左爪子结尾闭合
{delet[num]='7';num++;
     
 delet[num]='5';num++;
  
 delet[num]='8';num++;
  
 delet[num]='3';num++;
  
 delet[num]='6';num++;
  
 delet[num]='4';num++;
  
}

void shun_180_right_kong()//左爪子结尾闭合
{delet[num]='7';num++;
     
 delet[num]='5';num++;
  
 delet[num]='8';num++;
  
 delet[num]='3';num++;
  
 delet[num]='6';num++;
  
 delet[num]='4';num++;
  
 delet[num]='7';num++;
  
 delet[num]='5';num++;
  
 delet[num]='8';num++;
  
 delet[num]='3';num++;
  
 delet[num]='6';num++;
  
 delet[num]='4';num++;
  
}

void shun_90_right_kong()//右爪子结尾闭合
{delet[num]='3';num++;
     
 delet[num]='5';num++;
  
 delet[num]='4';num++;
  
 delet[num]='7';num++;
  
 delet[num]='6';num++;
  
 delet[num]='8';num++;
     
}


unsigned char action(char *mian)
{  unsigned char j,flag;//定位下一个步骤的面在哪个位置
  for(j=0;j<6;j++)
     {if(zhuanxiang[i]==mian[j])//找到面后退出
      break;
     }
   if(j==0)
     {
       shun_180_left_kong();
      xunji(j,mian);   
      flag=1;
//        uart_putstr    (UART3,"s_180_l_k"); 
//        uart_putchar   (UART3 , '\n');  
     }
    if(j==1)
     {
//       uart_putchar   (UART3 ,'1');
       if(fangxiang[i]=='0')
         { 
//           uart_putstr    (UART3,"s_90_l"); 
//          uart_putchar   (UART3 , '\n');  
          shun_90_left() ;
         }
       if(fangxiang[i]=='1')
         { 
//           uart_putstr    (UART3,"s_180_l"); 
//          uart_putchar   (UART3 , '\n');  
           shun_180_left();
         }
       if(fangxiang[i]=='2')
         { 
//           uart_putstr    (UART3,"n_90_l"); 
//          uart_putchar   (UART3 , '\n');  
           ni_90_left();
         }
      flag=0;
     }
    if(j==2)
     {
//       uart_putchar   (UART3 ,'2');
//      uart_putstr    (UART3,"n_90_r_k"); 
//          uart_putchar   (UART3 , '\n');  
       ni_90_right_kong();
       xunji(j,mian);
       flag=1;
     }
    if(j==3)
     {
//       uart_putchar   (UART3 ,'3');
       shun_180_right_kong();
       xunji(j,mian);  
       flag=1;
//       uart_putstr    (UART3,"s_180_r_k"); 
//          uart_putchar   (UART3 , '\n');  
     }
    if(j==4)
     {
//       uart_putchar   (UART3 ,'4');
       shun_90_right_kong();
       xunji(j,mian);
       flag=1;
//      uart_putstr    (UART3,"s_90_r_k"); 
//          uart_putchar   (UART3 , '\n');  
     }
    if(j==5)
     {
//       uart_putchar   (UART3 ,'5');
       if(fangxiang[i]=='0')
         { 
//           uart_putstr    (UART3,"s_90_r"); 
//          uart_putchar   (UART3 , '\n');  
           shun_90_right();
         }
       if(fangxiang[i]=='1')
         { 
//           uart_putstr    (UART3,"s_180_r"); 
//          uart_putchar   (UART3 , '\n');  
           shun_180_right();
         }
       if(fangxiang[i]=='2')
         { 
//           uart_putstr    (UART3,"n_90_r"); 
//          uart_putchar   (UART3 , '\n');  
           ni_90_right();
         }
      flag=0;
     }
  return flag;
}  

void xunji(unsigned char x,char *y)
{ unsigned char gjr1,gjr2,gjr3,gjr4;
   if(x==0)
   {gjr1=y[0];
    gjr2=y[2];
    gjr3=y[5];
    gjr4=y[4];
    y[5]=gjr1;
    y[4]=gjr2;
    y[0]=gjr3;
    y[2]=gjr4;
   }
   if(x==3)
   {gjr1=y[1];
    gjr2=y[2];
    gjr3=y[3];
    gjr4=y[4];
    y[3]=gjr1;
    y[4]=gjr2;
    y[1]=gjr3;
    y[2]=gjr4;
   }
   if(x==2)
   {gjr1=y[1];
    gjr2=y[2];
    gjr3=y[3];
    gjr4=y[4];
    y[4]=gjr1;
    y[1]=gjr2;
    y[2]=gjr3;
    y[3]=gjr4;
   }
   if(x==4)
   {gjr1=y[1];
    gjr2=y[2];
    gjr3=y[3];
    gjr4=y[4];
    y[2]=gjr1;
    y[3]=gjr2;
    y[4]=gjr3;
    y[1]=gjr4;
   }
}

void cube()
{
  unsigned char flag_fan_zhuan;
  for(i=0;i<lenth;)
  { 
    flag_fan_zhuan=action(mian);
    if(flag_fan_zhuan==0)
      i++;  
  }
 // uart_putbuff(UART3,delet,num);
 // uart_putchar(UART3,'\n');
// uart_putbuff(UART3,zhuanxiang,lenth);
//  uart_putbuff(UART3,fangxiang,lenth);
  chaijie();
  //uart_putbuff(UART3,delet,num);
  last();
}

void receive(char *recieve)
{unsigned char m=0,p=0;
  while(recieve[m]!='p')
  { zhuanxiang[p]=recieve[m];         
      if(recieve[m+1]=='1')
        {
          fangxiang[p]='1';
          m++;
        }
      else if(recieve[m+1]=='2')
      {
          fangxiang[p]='2';
          m++;
      }
        else
        {fangxiang[p]='0';
        }  
      p++;
      m++; 
      
  }
  lenth=p;
//   uart_putbuff(UART3,zhuanxiang,lenth);
//  uart_putbuff(UART3,fangxiang,lenth);
//  OLED_Print_Num(0,0,lenth);
//  OLED_Print_Num(0,1,p);
//  OLED_Print_Num(0,2,m);
}

void chaijie()
{unsigned int rem,js;
  for(js=0;js<num;js++)
  {if((delet[js]=='2'&&delet[js+1]=='1')||(delet[js]=='4'&&delet[js+1]=='3')||(delet[js]=='6'&&delet[js+1]=='5')||(delet[js]=='8'&&delet[js+1]=='7')||(delet[js]=='1'&&delet[js+1]=='2')||(delet[js]=='3'&&delet[js+1]=='4')||(delet[js]=='5'&&delet[js+1]=='6')||(delet[js]=='7'&&delet[js+1]=='8'))
      {
        for(rem=js;rem<num-2;rem++)
           delet[rem]=delet[rem+2];  
           js=js-2;
//           delet[num-1]='0';
//           delet[num-2]='0';
           mus++;
      }
   
  }
}

void last()
{int16 aa;
  for(aa=0;aa<num-mus*2;aa++)
  {
     if(delet[aa]=='1')
     {
       xuanzhuan_left_open;
//     uart_putstr(UART3,"xuanzhuan_left_open"); 
      delay_xuanzhuan;
     }
     if(delet[aa]=='2')
     {
       xuanzhuan_left_close;
//     uart_putstr(UART3,"xuanzhuan_left_close"); 
      delay_xuanzhuan;
     }
     if(delet[aa]=='3')
     {
       zhuazi_left_open;
//     uart_putstr(UART3,"zhuazi_left_open"); 
      delay_zhuazi;
     }
     if(delet[aa]=='4')
     {
       zhuazi_left_close;
//     uart_putstr(UART3,"zhuazi_left_close"); 
      delay_zhuazi;
     }
     if(delet[aa]=='5')
     {
       xuanzhuan_right_open;
//     uart_putstr(UART3,"xuanzhuan_right_open");
      delay_xuanzhuan;
     }
     if(delet[aa]=='6')
     {
       xuanzhuan_right_close;
//     uart_putstr(UART3,"xuanzhuan_right_close");
      delay_xuanzhuan;
     }
     if(delet[aa]=='7')
     {
       zhuazi_right_open;
//     uart_putstr(UART3,"zhuazi_right_open");
      delay_zhuazi;
     }
     if(delet[aa]=='8')
     {
       zhuazi_right_close;
//     uart_putstr(UART3,"zhuazi_right_close");
      delay_zhuazi;
     }
  }
}
