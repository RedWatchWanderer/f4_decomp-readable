// Functions of gamebryo/corelibs/nimain/NiColor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>

// @f4 0x141ba98e0
namespace ns_NiColor_Clamp {
struct Color {
    float r;
    float g;
    float b;
};

// src: reasoned; clamps each channel to at most 1. Name unknown.
void NiColor_Clamp(Color* color)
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
}   // namespace ns_NiColor_Clamp
