import cv2
import numpy as np

img = cv2.imread('testthr.jpg')
if img is None:
    print("错误：找不到图片！请检查 testthr.jpg 是否在 testthr_ws 根目录下。")
    exit()

# TASK2: 灰度图
gray = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY)
cv2.imwrite('task2_gray.jpg', gray)

# TASK3: 黑底
lower_white = np.array([240, 240, 240])
upper_white = np.array([255, 255, 255])
mask = cv2.inRange(img, lower_white, upper_white)
black_bg_color = img.copy()
black_bg_color[mask == 255] = [0, 0, 0]
cv2.imwrite('task3_black_bg.jpg', black_bg_color)


# TASK4: 单红色通道
r_channel = img.copy()
r_channel[:, :, 0] = 0 
r_channel[:, :, 1] = 0 
cv2.imwrite('task4_red_channel.jpg', r_channel)

# TASK 5: 将文字部分用红线圈出（边缘描边法）
# 流程：灰度图 -> 二值化 -> 膨胀 -> 描边

# 1. 二值化 (让字变成白色，背景变黑。150 是阈值，可以自己微调)
_, binary = cv2.threshold(gray, 150, 255, cv2.THRESH_BINARY_INV)

# 2. 膨胀 (为了让细碎的笔画连在一起，形成一个整体的轮廓)
kernel = np.ones((10, 10), np.uint8)
dilated = cv2.dilate(binary, kernel, iterations=2)

# 3. 找轮廓 (在膨胀后的黑白图里找)
contours, _ = cv2.findContours(dilated, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)

result_task5 = img.copy()
cv2.drawContours(result_task5, contours, -1, (0, 0, 255), 4)

# 5. 保存结果
cv2.imwrite('task5_red_box.jpg', result_task5)


# TASK 6: 将原图向左旋转45° (不裁剪版)
(h, w) = img.shape[:2]
center = (w // 2, h // 2)

M = cv2.getRotationMatrix2D(center, 45, 1.0)

# 计算旋转后新图像的外接矩形大小 
cos = np.abs(M[0, 0])
sin = np.abs(M[0, 1])
# 新的宽度和高度
nW = int((h * sin) + (w * cos))
nH = int((h * cos) + (w * sin))

M[0, 2] += (nW / 2) - center[0]
M[1, 2] += (nH / 2) - center[1]

rotated_full = cv2.warpAffine(img, M, (nW, nH))

cv2.imwrite('task6_rotated.jpg', rotated_full)

