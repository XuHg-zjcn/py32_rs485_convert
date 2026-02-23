#ifndef MANCHESTER_H
#define MANCHESTER_H

uint16_t Manchester_encode_byte(uint8_t byte);
int Manchester_decode_byte(uint16_t indata);

#endif
