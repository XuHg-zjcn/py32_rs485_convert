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
