#!/usr/bin/env python3
import serial
import time

s = serial.Serial('/dev/ttyUSB0', 250000, timeout=0.1)

head = b'\x02'
for i in range(65536):
   pack = head + bytes(range(16)) + int.to_bytes(i, 2, 'little')
   s.write(pack)
   print(s.read(32).hex())
   time.sleep(0.1)
