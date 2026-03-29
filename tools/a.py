#!/usr/bin/env python3
import serial
import time

s = serial.Serial('/dev/ttyUSB0', 250000, timeout=0.1)

head = b'\x02'
for i in range(65536):
    pack = head + bytes(range(80)) + int.to_bytes(i, 2, 'little')
    s.write(pack)
    pack_echo = s.read(4096)
    if pack_echo == pack[1:]:
        print('OK')
    else:
        print(pack_echo.hex())
    time.sleep(0.1)
