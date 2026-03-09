#!/usr/bin/env python3
import serial
import time

s = serial.Serial('/dev/ttyUSB0', 250000, timeout=0.1)

head = b'\x02'
for i in range(65536):
   # 实验中，最后一个字节会被吞掉，暂时添加 b'\x00'，需修复
   pack = head + i.to_bytes(2, 'little') + b'\x00'
   s.write(pack)
   print(s.read(32).hex())
   time.sleep(0.1)
