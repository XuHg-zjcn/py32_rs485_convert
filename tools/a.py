#!/usr/bin/env python3
import serial
import time

s = serial.Serial('/dev/ttyUSB0', 250000)

for i in range(65536):
   s.write(i.to_bytes(2, 'little'))
   time.sleep(0.001)
