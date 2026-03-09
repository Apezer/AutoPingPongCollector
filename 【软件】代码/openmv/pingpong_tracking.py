import sensor
import time
import pyb

# 设定串口，用于与 STM32 通信
uart = pyb.UART(3, 115200)  # 使用 UART3，波特率 115200

# 设定橙色乒乓球的颜色阈值 (L, A, B) - 需要根据实际环境微调
orange_threshold = [(30, 100, 5, 80, 19, 80)]   # 更精确的橙色阈值示例

sensor.reset()
sensor.set_pixformat(sensor.RGB565)
sensor.set_framesize(sensor.QVGA)  # 320x240 分辨率
sensor.skip_frames(time=2000)  # 等待摄像头稳定
sensor.set_auto_gain(False)  # 关闭自动增益，确保颜色稳定
sensor.set_auto_whitebal(False)  # 关闭自动白平衡，确保颜色准确
uart.init(115200, bits = 8, parity = None, stop = 1)
clock = time.clock()

while True:
    clock.tick()
    img = sensor.snapshot()
    blobs = img.find_blobs(orange_threshold, pixels_threshold=150, area_threshold=150)

    if blobs:
        largest_blob = max(blobs, key=lambda b: b.pixels())  # 找到最大的橙色区域
        x, y, w, h = largest_blob.rect()
        cx, cy = largest_blob.cx(), largest_blob.cy()
        r = (w + h) // 4  # 估算半径

        # 在图像上绘制检测结果
        img.draw_rectangle(x, y, w, h, color=(255, 0, 0))  # 画矩形框
        img.draw_cross(cx, cy, color=(0, 255, 0))  # 画中心点
        img.draw_circle(cx, cy, r, color=(0, 0, 255))  # 画圆形

        # 发送数据到 STM32
        # 计算与图像中心的水平偏移
        offset_x = cx - 160  # 图像宽为320，中心是160
        offset_y = cy - 120
        uart.write("DX:{},DY:{}\r\n".format(offset_x, offset_y))
        print("Center X: {}, Center Y: {}, Radius: {}".format(offset_x, offset_y, r))  # 终端显示

    else:
        # 没检测到球，发送偏移360（引导小车旋转）
        uart.write("DX:360,DY:360\r\n")
        print("DX:360,DY:360")  # 终端显示

    #print(clock.fps())  # 打印帧率

