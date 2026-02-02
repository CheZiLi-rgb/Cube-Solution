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

def get_cubedata(img0, img1, img2, img3):
        global solve, solve0
        global light, color_draw

        bool_draw = 0  # 决定是否画出选定的像素区域，若画出会影响像素值的读取

        rect0 = [(50, 20, 60, 30), (160, 20, 170, 30), (258, 20, 268, 30),
                 (50, 120, 60, 130), (160, 120, 170, 130), (253, 133, 258, 138),
                 (50, 230, 60, 240), (180, 205, 185, 210), (280, 235, 290, 245)]

        rect1 = [(155, 235, 165, 245), (80, 220, 90, 230), (30, 220, 40, 230),
                 (155, 130, 165, 140), (80, 135, 90, 145), (30, 135, 40, 145),
                 (155, 40, 165, 50), (80, 50, 90, 60), (30, 50, 40, 60),

                 (373, 220, 383, 230), (320, 220, 330, 230), (250, 240, 260, 250),
                 (373, 130, 383, 140), (320, 130, 330, 140), (250, 130, 260, 140),
                 (373, 55, 383, 65), (320, 30, 330, 40), (250, 30, 260, 40)]

        rect2 = [(35, 35, 45, 45), (141, 68, 146,72), (240, 50, 250, 60),
                 (35, 140, 45, 150), (145, 140, 160, 150), (230, 146, 235, 151),
                 (35, 240, 45, 250), (145, 240, 160, 250), (250, 240, 260, 250)]

        rect3 = [(25, 65, 35, 75), (90, 60, 100, 70), (170, 40, 180, 50),
                 (25, 160, 35, 170), (90, 155, 100, 165), (170, 165, 180, 175),
                 (25, 250, 35, 260), (90, 255, 100, 265), (170, 270, 180, 280),

                 (260, 25, 270, 35), (335, 55, 345, 65), (390, 72, 400, 82),
                 (260, 160, 270, 170), (335, 150, 345, 160), (390, 140, 400, 150),
                 (260, 275, 270, 285), (335, 245, 345, 255), (390, 240, 400, 250)]

        X1 = []
        Y1 = []
        X2 = []
        Y2 = []
        jihe = []
        num = 0
        sumx = sumy = sumz = 0

        """
            将左上角和右下角的坐标存入列表，
            便于后续求均值
        """

        for a in rect0:
            x1, y1, x2, y2 = a
            if bool_draw:
                cv2.rectangle(img0, (x1, y1), (x2, y2), (0, 0, 0), 3)
            X1.append(x1)
            Y1.append(y1)
            X2.append(x2)
            Y2.append(y2)

        for i in range(0, 9):
            if (num):
                r = int(sumx / num)
                g = int(sumy / num)
                b = int(sumz / num)
                average_color = [r, g, b]
                jihe.append(list(average_color))
            num = 0
            sumx = sumy = sumz = 0
            for a in range(Y1[i], Y2[i]):
                for b in range(X1[i], X2[i]):
                    [x, y, z] = img0[a, b]
                    sumx = sumx + x
                    sumy = sumy + y
                    sumz = sumz + z
                    num += 1
        r = int(sumx / num)
        g = int(sumy / num)
        b = int(sumz / num)
        average_color = [r, g, b]
        jihe.append(list(average_color))

        del X1[:]
        del Y1[:]
        del X2[:]
        del Y2[:]
        num = 0
        sumx = sumy = sumz = 0

        for a in rect1:
            x1, y1, x2, y2 = a
            if bool_draw:
                cv2.rectangle(img1, (x1, y1), (x2, y2), (0, 0, 0), 3)
            X1.append(x1)
            Y1.append(y1)
            X2.append(x2)
            Y2.append(y2)

        for i in range(0, 18):
            if (num):
                r = int(sumx / num)
                g = int(sumy / num)
                b = int(sumz / num)
                average_color = [r, g, b]
                jihe.append(list(average_color))
            num = 0
            sumx = sumy = sumz = 0
            for a in range(Y1[i], Y2[i]):
                for b in range(X1[i], X2[i]):
                    [x, y, z] = img1[a, b]
                    sumx = sumx + x
                    sumy = sumy + y
                    sumz = sumz + z
                    num += 1
        r = int(sumx / num)
        g = int(sumy / num)
        b = int(sumz / num)
        average_color = [r, g, b]
        jihe.append(list(average_color))

        del X1[:]
        del Y1[:]
        del X2[:]
        del Y2[:]
        num = 0
        sumx = sumy = sumz = 0

        for a in rect2:
            x1, y1, x2, y2 = a
            if bool_draw:
                cv2.rectangle(img2, (x1, y1), (x2, y2), (0, 0, 0), 3)
            X1.append(x1)
            Y1.append(y1)
            X2.append(x2)
            Y2.append(y2)

        for i in range(0, 9):
            if (num):
                r = int(sumx / num)
                g = int(sumy / num)
                b = int(sumz / num)
                average_color = [r, g, b]
                jihe.append(list(average_color))
            num = 0
            sumx = sumy = sumz = 0
            for a in range(Y1[i], Y2[i]):
                for b in range(X1[i], X2[i]):
                    [x, y, z] = img2[a, b]
                    sumx = sumx + x
                    sumy = sumy + y
                    sumz = sumz + z
                    num += 1
        r = int(sumx / num)
        g = int(sumy / num)
        b = int(sumz / num)
        average_color = [r, g, b]
        jihe.append(list(average_color))

        del X1[:]
        del Y1[:]
        del X2[:]
        del Y2[:]
        num = 0
        sumx = sumy = sumz = 0

        for a in rect3:
            x1, y1, x2, y2 = a
            if bool_draw:
                cv2.rectangle(img3, (x1, y1), (x2, y2), (0, 0, 0), 3)
            X1.append(x1)
            Y1.append(y1)
            X2.append(x2)
            Y2.append(y2)

        for i in range(0, 18):
            if (num):
                r = int(sumx / num)
                g = int(sumy / num)
                b = int(sumz / num)
                average_color = [r, g, b]
                jihe.append(list(average_color))
            num = 0
            sumx = sumy = sumz = 0
            for a in range(Y1[i], Y2[i]):
                for b in range(X1[i], X2[i]):
                    [x, y, z] = img3[a, b]
                    sumx = sumx + x
                    sumy = sumy + y
                    sumz = sumz + z
                    num += 1
        r = int(sumx / num)
        g = int(sumy / num)
        b = int(sumz / num)
        average_color = [r, g, b]
        jihe.append(list(average_color))
        del X1[:]
        del Y1[:]
        del X2[:]
        del Y2[:]

        """
            将每个面的中心块的RGB值存入crital数组
            作为k-means算法的初始聚类中心点    
        """

        crital = []
        crital.append(jihe[4])
        crital.append(jihe[13])
        crital.append(jihe[22])
        crital.append(jihe[31])
        crital.append(jihe[40])
        crital.append(jihe[49])

        """
            必须转换为矩阵才能进行聚类计算
        """
        jihe = np.array(jihe)
        crital = np.array(crital)
        jihe = np.float32(jihe)
        crital = np.float32(crital)

        """
        因为魔方肯定只有六种颜色，我们也只需要对魔方进行颜色分类
        故输出种类应为6种，即K=6，
        centers 为初始聚类中心
  
        label， 根据输入的data进行分类，标签值为0~5,共54个，对应54个色块
        center，代表k-means聚类计算后输出的最终聚类中心点
        """

        criteria = (cv2.TERM_CRITERIA_EPS + cv2.TERM_CRITERIA_MAX_ITER, 100, 1.0)
        # cv2.kmeans(data, K, bestLabels, criteria, attempts, flags, centers=None)
        ret, label, center = cv2.kmeans(jihe, 6, None, criteria, 10, cv2.KMEANS_PP_CENTERS, centers=crital)

        center = np.uint8(center)
        # print(ret)
        # print(label)
        # print(center)

        jiefa = 0

        """
        将得到的标签，转换成实际的魔方表达
        并对色块进行计数
  
        """

        for i in range(0, 54):
            if label[i] == label[4]:
                solve.append('U')

            if label[i] == label[13]:
                solve.append('L')

            if label[i] == label[22]:
                solve.append('B')

            if label[i] == label[31]:
                solve.append('D')

            if label[i] == label[40]:
                solve.append('F')

            if label[i] == label[49]:
                solve.append('R')

        solve[9:18], solve[18:27], solve[36:45], solve[45:54] = solve[45:54], solve[36:45], solve[9:18], solve[18:27]
        # print(str(solve))
        # print("".join(solve))

        '''
        将得到的6个聚类中心颜色在原图上画出来，
        并可以直观看出分类的正确的与否
        '''
        if color_draw:
            for a in rect0:
                x1, y1, x2, y2 = a
                X1.append(x1)
                Y1.append(y1)
                X2.append(x2)
                Y2.append(y2)

            for i in range(0, 9):
                for a in range(Y1[i], Y2[i]):
                    for b in range(X1[i], X2[i]):
                        img0[a, b] = center[label[i]]
            del X1[:]
            del Y1[:]
            del X2[:]
            del Y2[:]

            for a in rect1:
                x1, y1, x2, y2 = a
                X1.append(x1)
                Y1.append(y1)
                X2.append(x2)
                Y2.append(y2)

            for i in range(0, 18):
                for a in range(Y1[i], Y2[i]):
                    for b in range(X1[i], X2[i]):
                        img1[a, b] = center[label[i + 9]]
            del X1[:]
            del Y1[:]
            del X2[:]
            del Y2[:]

            for a in rect2:
                x1, y1, x2, y2 = a
                X1.append(x1)
                Y1.append(y1)
                X2.append(x2)
                Y2.append(y2)

            for i in range(0, 9):
                for a in range(Y1[i], Y2[i]):
                    for b in range(X1[i], X2[i]):
                        img2[a, b] = center[label[i + 27]]
            del X1[:]
            del Y1[:]
            del X2[:]
            del Y2[:]

            for a in rect3:
                x1, y1, x2, y2 = a
                X1.append(x1)
                Y1.append(y1)
                X2.append(x2)
                Y2.append(y2)

            for i in range(0, 18):
                for a in range(Y1[i], Y2[i]):
                    for b in range(X1[i], X2[i]):
                        img3[a, b] = center[label[i + 36]]
            del X1[:]
            del Y1[:]
            del X2[:]
            del Y2[:]




        file_handle = open('D:/final_bridge/solve.txt', mode='w')
        file_handle.write("".join(solve))
        file_handle.close()
        del solve[:]
        return


def cam():
        cv2.namedWindow("Vision")
        time_start = time.time()
        camera1 = cv2.VideoCapture(2)
        camera2 = cv2.VideoCapture(3)
        camera3 = cv2.VideoCapture(1)
        camera4 = cv2.VideoCapture(0)
        time_end = time.time()

        camera1.set(3, 640);
        camera1.set(4, 480);

        camera2.set(3, 640);
        camera2.set(4, 480);

        camera3.set(3, 640);
        camera3.set(4, 480);

        camera4.set(3, 640);
        camera4.set(4, 480);

        l= 0
        print('totally cost', time_end - time_start)
        while (True):
            # Capture frame-by-frame
            ret, frame1 = camera1.read()
            ret, frame2 = camera2.read()
            ret, frame3 = camera3.read()
            ret, frame4 = camera4.read()
            # 原图中的四个角点(左下、左上、右上、右下),与变换后矩阵位置
            pts1 = np.float32([(183, 254), (294, 135), (416, 243), (302, 363)])
            pts2 = np.float32([[0, 300], [0, 0], [300, 0], [300, 300]])
            M = cv2.getPerspectiveTransform(np.array(pts1), np.array(pts2))
            frame1 = cv2.warpPerspective(frame1, M, (300, 300))

            pts1 = np.float32([(190, 370), (190, 130), (475, 130), (475, 370)])
            pts2 = np.float32([[0, 300], [0, 0], [400, 0], [400, 300]])
            M = cv2.getPerspectiveTransform(np.array(pts1), np.array(pts2))
            frame2 = cv2.warpPerspective(frame2, M, (400, 300))

            # 原图中的四个角点(左下、左上、右上、右下),与变换后矩阵位置
            pts1 = np.float32([(326, 86), (431, 204), (316, 317), (199, 193)])
            pts2 = np.float32([[0, 300], [0, 0], [300, 0], [300, 300]])
            M = cv2.getPerspectiveTransform(np.array(pts1), np.array(pts2))
            frame3 = cv2.warpPerspective(frame3, M, (300, 300))

            pts1 = np.float32([(200, 335), (200, 150), (447, 150), (447, 335)])
            pts2 = np.float32([[0, 300], [0, 0], [400, 0], [400, 300]])
            M = cv2.getPerspectiveTransform(np.array(pts1), np.array(pts2))
            frame4 = cv2.warpPerspective(frame4, M, (400, 300))

            get_cubedata(frame1, frame2, frame3, frame4)

            hang1 = cv2.hconcat([frame1, frame2])
            hang2 = cv2.hconcat([frame3, frame4])
            final = cv2.vconcat([hang1, hang2])

            # Display the resulting frame
            cv2.imshow('Vision', final)

            key = cv2.waitKey(20)
            if key == 27:  # exit on ESC
                os.remove('D:/final_bridge/solve0.txt')
                with open('D:/final_bridge/solve0.txt', 'w+') as output, open('D:/final_bridge/solve.txt', 'r') as input:
                     output.write(input.read())
                f = open('D:/final_bridge/pass.txt', mode='w')
                f.close()



        # cv2.destroyWindow("Vision")

if __name__=="__main__":
    frame1 =0
    frame2 =0
    frame3 =0
    frame4 =0
    cam()



