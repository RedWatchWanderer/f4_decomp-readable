// Functions of bsmain/BSNoise1D in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141cd3650
namespace ns_BSNoise1D_Noise {
extern bool bready_BSNoise1D;
extern int ipermutation[514];
extern float fg1_BSNoise1D[514];
extern int BSRandom_UnsignedInt_u_int(int limit);
extern float BSRandom_Float(float low, float high);

float BSNoise1D_Noise(float coordinate) {
    if (!bready_BSNoise1D) {
        int i;
        for (i = 0; i < 256; ++i) {
            ipermutation[i] = i;
            fg1_BSNoise1D[i] = BSRandom_Float(-1.0f, 1.0f);
        }
        while (--i) {
            int value = ipermutation[i];
            int j = BSRandom_UnsignedInt_u_int(256);
            ipermutation[i] = ipermutation[j];
            ipermutation[j] = value;
        }
        for (i = 0; i < 258; ++i) {
            ipermutation[256 + i] = ipermutation[i];
            fg1_BSNoise1D[256 + i] = fg1_BSNoise1D[i];
        }
        bready_BSNoise1D = true;
    }
    float t = coordinate + 4096.0f;
    int lattice = static_cast<int>(t);
    int left = lattice & 255;
    int right = (left + 1) & 255;
    t -= static_cast<float>(lattice);
    float a = t * fg1_BSNoise1D[ipermutation[left]];
    float b = (t - 1.0f) * fg1_BSNoise1D[ipermutation[right]];
    float cube = t*t*t;
    float fourth = cube*t;
    float blend = 6.0f*(fourth*t) - 15.0f*fourth + 10.0f*cube;
    return a + blend*(b-a);
}
}   // namespace ns_BSNoise1D_Noise
