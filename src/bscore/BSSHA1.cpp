// Functions of bscore/BSSHA1 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// @f4 0x14296e990
namespace ns_BSSHA1_Value_ctor_void_u_int64 {
void BSSHA1_Generate(void* apThis);

void* BSSHA1_Value_ctor_void_u_int64(void* apThis)
{
	BSSHA1_Generate(apThis);
	return apThis;
}
}   // namespace ns_BSSHA1_Value_ctor_void_u_int64

// @f4 0x14296e9b0
namespace ns_BSSHA1_Generate {
void BSSHA1_Generate(unsigned char *digest, const unsigned char *input, size_t length) {
    unsigned state[5] = {0x67452301, 0xefcdab89, 0x98badcfe, 0x10325476, 0xc3d2e1f0};
    unsigned __int64 bitLength = 0;
    unsigned padding = 0;
    unsigned writingLength = 0;
    while (padding || length) {
        unsigned schedule[80];
        for (unsigned i = 0; i < 64; ++i) {
            unsigned &word = schedule[size_t(i) / 4];
            unsigned octet = 0;
            if (length > i) {
                octet = *input++;
                bitLength += 8;
            } else if (!padding) {
                if (i == length) {
                    padding = 1;
                    octet = 0x80;
                }
            } else if (i < 56) {
                octet = 0;
            } else {
                if (i == 56)
                    writingLength = 1;
                if (writingLength) {
                    octet = (unsigned char)(bitLength >> ((8 - (i - 55)) * 8));
                    if (i == 63)
                        padding = 0;
                }
            }
            unsigned shift = (3 - (i & 3)) * 8;
            word = (word & ~(0xffu << shift)) | (octet << shift);
        }
        length -= length < 64 ? length : 64;
        for (unsigned i = 16; i < 80; ++i)
            schedule[i] =
                _rotl(schedule[i - 3] ^ schedule[i - 8] ^ schedule[i - 14] ^ schedule[i - 16], 1);
        unsigned work[5];
        memcpy(work, state, sizeof(work));
        for (unsigned i = 0; i < 80; ++i) {
            unsigned f, k;
            if (i < 20) {
                f = (work[1] & work[2]) | (~work[1] & work[3]);
                k = 0x5a827999;
            } else if (i < 40) {
                f = work[1] ^ work[2] ^ work[3];
                k = 0x6ed9eba1;
            } else if (i < 60) {
                f = (work[1] & work[3]) | ((work[1] | work[3]) & work[2]);
                k = 0x8f1bbcdc;
            } else {
                f = work[1] ^ work[2] ^ work[3];
                k = 0xca62c1d6;
            }
            unsigned next = _rotl(work[0], 5) + work[4] + f + k + schedule[i];
            work[4] = work[3];
            work[3] = work[2];
            work[2] = _rotr(work[1], 2);
            work[1] = work[0];
            work[0] = next;
        }
        for (unsigned j = 0; j < 5; ++j)
            state[j] += work[j];
    }
    for (unsigned j = 0; j < 5; ++j) {
        const unsigned &word = state[j];
        *digest++ = (unsigned char)(word >> 24);
        *digest++ = (unsigned char)(word >> 16);
        *digest++ = (unsigned char)(word >> 8);
        *digest++ = (unsigned char)word;
    }
}
}   // namespace ns_BSSHA1_Generate
