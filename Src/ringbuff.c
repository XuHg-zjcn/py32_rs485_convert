#include "ringbuff.h"

void ringInit(RingBuff *rb)
{
  rb->i0 = 0;
  rb->i1 = 0;
}

int ringPut(RingBuff *rb, uint8_t x)
{
  if(((rb->i1+1)%RINGBUFF_SIZE) == rb->i0){
    return -1;
  }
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
