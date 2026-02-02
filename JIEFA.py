import cv2
import numpy as np
import time
import serial #导入模块
import time
import os
import kociemba

solve = []
solve0 = []



light = []
color_draw = 1

def usart():
    
    # 端口，GNU / Linux上的/ dev / ttyUSB0 等 或 Windows上的 COM3 等
    port = 'COM3'
    # 波特率，标准值之一：50,75,110,134,150,200,300,600,1200,1800,2400,4800,9600,19200,38400,57600,115200
    bps = 19200
    # 超时设置,None：永远等待操作，0为立即返回请求结果，其他值为等待超时时间(单位为秒）
    timex = 5
    # 打开串口，并得到串口对象
    ser = serial.Serial(port, bps, timeout=timex)

    while (True):
        try:
            f = open("D:/final_bridge\Theory2Mechancial\Bridge\ok.txt", mode='r')
            f.close()
            break
        except IOError:
            pass
    
          
        os.remove("D:/final_bridge\Theory2Mechancial\Bridge\ok.txt")

        f = open("D:/final_bridge\Theory2Mechancial\Bridge\Mechanical.txt", mode='r')
        final = "p"
        for line in f:
            final = final + line

        final = final.replace(' ', '')
        final = final + 'p'
        print(final)

        for dgsj in final:
            result = ser.write(dgsj.encode())  # 写数据

        while True:
            if ser.in_waiting:
                str = ser.read(ser.in_waiting).decode()
                if (str == '1'):  # 退出标志
                    print(str)
                else:
                    print("get:", str)

        ser.close()  # 关闭串口



def jiefa():
    while (True):
        try:
            f = open("D:/final_bridge\pass.txt", mode='r')
            f.close()
            break
        except IOError:
            pass
    os.remove("D:/final_bridge\pass.txt")

    size=os.path.getsize("D:/final_bridge/solve0.txt")
    if(size!=0):
        jieguo=open("D:/final_bridge/solve0.txt",'r+')
        f =jieguo.read()
        f = kociemba.solve(f)

        jieguo.seek(0)
        jieguo.truncate()
        print(f)
        f = f + ' '
        f=f.replace('\'','3')
        f=f.replace('U ','U1 ')
        f=f.replace('R ','R1 ')
        f=f.replace('F ','F1 ')
        f=f.replace('L ','L1 ')
        f=f.replace('D ','D1 ')
        f=f.replace('B ','B1 ')
        jieguo.write(f)
        
        file = open('D:/final_bridge/Theory2Mechancial/Bridge/Theory.txt',mode='w')
        file.write(f)
        file.close()
        file_generate=open('D:/final_bridge/Theory2Mechancial/Bridge/TheoryFlag.txt',mode='w')
        file_generate.close()
        jieguo.close()
            
if __name__=="__main__":
    frame1 =0
    frame2 =0
    frame3 =0
    frame4 =0
    jiefa()
    usart()
