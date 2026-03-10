#ifndef MANCHESTER_H
#define MANCHESTER_H

extern const uint8_t tab_enc[16];
extern const uint8_t tab_dec[256];

#define MANCHESTER_ENC_H(byte)  (tab_enc[(byte>>4)&0x0f])
#define MANCHESTER_ENC_L(byte)  (tab_enc[byte & 0x0f])

#define MANCHESTER_ISOK(lbyte, hbyte) ((((tab_dec[lbyte]) | (tab_dec[hbyte])) & 0x80) == 0)
#define MANCHESTER_DEC(lbyte, hbyte) ((tab_dec[lbyte]) | (tab_dec[hbyte]<<4))

uint16_t Manchester_encode_byte(uint8_t byte);
int Manchester_decode_byte(uint16_t indata);

#endif
