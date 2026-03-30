/************************************************************************
 * Copyright (C) 2026  Xu Ruijun
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 ************************************************************************/
#ifndef RINGBUFF_H
#define RINGBUFF_H

#include <stdint.h>

#define RINGBUFF_SIZE  (32)

typedef struct{
  int i0; //首,下一个待读取的位置
  int i1; //尾,待放数据位置
  uint8_t data[RINGBUFF_SIZE];
}RingBuff;

void ringInit(RingBuff *rb);
int ringPut(RingBuff *rb, uint8_t x);
int ringGet(RingBuff *rb);
int ringIsEmpty(RingBuff *rb);

#endif
