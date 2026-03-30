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
#include "ringbuff.h"

void ringInit(RingBuff *rb)
{
  rb->i0 = 0;
  rb->i1 = 0;
}

int ringPut(RingBuff *rb, uint8_t x)
{
  //测试发现添加检查是否为满的代码会导致丢失数据
  rb->data[rb->i1] = x;
  rb->i1 = (rb->i1 + 1)%RINGBUFF_SIZE;
  return 0;
}

int ringGet(RingBuff *rb)
{
  if(rb->i0 == rb->i1){
    return -1;
  }
  uint8_t val = rb->data[rb->i0];
  rb->i0 = (rb->i0 + 1)%RINGBUFF_SIZE;
  return val;
}

int ringIsEmpty(RingBuff *rb)
{
  if(rb->i0 == rb->i1){
    return 1;
  }else{
    return 0;
  }
}
