// Functions of gamebryo/corelibs/nimain/NiColor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141ba98e0
struct NiColor {
    float r;
    float g;
    float b;
};

// src: reasoned; clamps each channel to at most 1. Name unknown.
void NiColor_Clamp(NiColor* color)
{
    if (color->r > 1.0f) {
        color->r = 1.0f;
    }
    if (color->g > 1.0f) {
        color->g = 1.0f;
    }
    if (color->b > 1.0f) {
        color->b = 1.0f;
    }
}
