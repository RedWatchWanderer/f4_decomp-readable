// Functions of bsmain/BSNoise1D in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141cd3650  bsmain/BSNoise1D.cpp:39
extern bool bready;
extern int ipermutation[514];
extern float fg1[514];
extern int BSRandom_UnsignedInt_uint(int limit);
extern float BSRandom_Float(float low, float high);

float BSNoise1D_Noise(float afX) {
    if (!bready) {
        int i;
        for (i = 0; i < 256; ++i) {
            ipermutation[i] = i;
            fg1[i] = BSRandom_Float(-1.0f, 1.0f);
        }
        while (--i) {
            int k = ipermutation[i];
            int j = BSRandom_UnsignedInt_uint(256);
            ipermutation[i] = ipermutation[j];
            ipermutation[j] = k;
        }
        for (i = 0; i < 258; ++i) {
            ipermutation[256 + i] = ipermutation[i];
            fg1[256 + i] = fg1[i];
        }
        bready = true;
    }
    float t = afX + 4096.0f;
    int lattice = static_cast<int>(t);
    int bx0 = lattice & 255;
    int bx1 = (bx0 + 1) & 255;
    t -= static_cast<float>(lattice);
    float u = t * fg1[ipermutation[bx0]];
    float v = (t - 1.0f) * fg1[ipermutation[bx1]];
    float cube = t*t*t;
    float fourth = cube*t;
    float blend = 6.0f*(fourth*t) - 15.0f*fourth + 10.0f*cube;
    return u + blend*(v-u);
}
