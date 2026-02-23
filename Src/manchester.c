#include <stdint.h>

static const uint8_t tab_enc[16] = {
  0xaa, 0xa9, 0xa6, 0xa5,
  0x9a, 0x99, 0x96, 0x95,
  0x6a, 0x69, 0x66, 0x65,
  0x5a, 0x59, 0x56, 0x55
};

uint16_t Manchester_encode_byte(uint8_t byte)
{
 return tab_enc[byte&0x0f] | (tab_enc[(byte>>4)&0x0f] << 8);
}

int Manchester_decode_byte(uint16_t indata)
{
  uint8_t byte = 0;
  if((indata ^ (indata>>1))&0x5555 != 0x5555){
    return -1;
  }
  for(int i=0;i<8;i++){
    if(indata & 0x0001){
      byte |= (1U<<i);
    }
    indata >>= 2;
  }
  return byte;
}
