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
