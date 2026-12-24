// Functions of gamebryo/corelibs/nimain/NiPoint3 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <xmmintrin.h>

// @f4 0x141b8f6d0
namespace ns_NiPoint3_IsOk {
extern float real_7f7fffff;
extern "C" __declspec(dllimport) int __cdecl _isnan(double);
extern "C" __declspec(dllimport) int __cdecl _finite(double);

class NiPoint3
{
public:
    float x;
    float y;
    float z;

    bool IsOk() const;
};

// src: PC_PDB_2019 0x141b8f6d0
bool NiPoint3::IsOk() const
{
    if (x != real_7f7fffff && !_isnan((double)x) && _finite((double)x) &&
        y != real_7f7fffff && !_isnan((double)y) && _finite((double)y) &&
        z != real_7f7fffff && !_isnan((double)z) && _finite((double)z))
        return true;
    return false;
}
}   // namespace ns_NiPoint3_IsOk

// @f4 0x141b8f780
namespace ns_NiPoint3_GetZAngleFromVector {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern float DEG_360_NiPoint3;

class NiPoint3
{
public:
    float unknown000;
    float unknown004;

    float GetUnclampedZAngleFromVector(void) const;
};

float NiPoint3_GetZAngleFromVector(NiPoint3* object)
{
    float angle = object->GetUnclampedZAngleFromVector();
    if (object->unknown000 != 0.0f || object->unknown004 != 0.0f) {
        angle = fmodf(angle, DEG_360_NiPoint3);
        if (angle < 0.0f)
            angle += DEG_360_NiPoint3;
    }
    return angle;
}
}   // namespace ns_NiPoint3_GetZAngleFromVector

// @f4 0x141b8f7d0
namespace ns_NiPoint3_GetUnclampedZAngleFromVector {
class NiPoint3;
class NiPoint3 {
public:
    float GetUnclampedZAngleFromVector() const;
};

extern float DEG_1_NiPoint3;
extern float DEG_90_NiPoint3;

// src: PC_PDB_2019 0x141b8f7d0
float NiPoint3::GetUnclampedZAngleFromVector() const
{
    uint8_t *self = (uint8_t *)this;
    float v1;
    float v2;

    v2 = *(float *)self;
    v1 = *(float *)(self + 4);
    if (v1 != 0.0f) {
        v2 = (float)atanf(v2 / v1);
        if (!(0.0f <= v1)) {
            return v2 + 3.1415927f;
        }
    }
    else {
        if (0.0f < v2) {
            return DEG_90_NiPoint3;
        }
        if (v2 != 0.0f) {
            return DEG_1_NiPoint3 * 270.0f;
        }
        v2 = 3.402823466e+38f;
    }
    return v2;
}
}   // namespace ns_NiPoint3_GetUnclampedZAngleFromVector

// @f4 0x141b8fa80
namespace ns_NiPoint3_InitSqrtTable {
extern void* NiMalloc_u_int64(size_t bytes);

unsigned* NiPoint3_InitSqrtTable()
{
    unsigned* table = static_cast<unsigned*>(NiMalloc_u_int64(256 * sizeof(unsigned)));
    float sample;
    unsigned* bits = reinterpret_cast<unsigned*>(&sample);
    for (unsigned index = 0; index < 128; ++index) {
        *bits = (index << 16) | 0x3f800000;
        sample = sqrtf(sample);
        table[index] = *bits & 0x007fffff;

        *bits = (index << 16) | 0x40000000;
        sample = sqrtf(sample);
        table[index + 128] = *bits & 0x007fffff;
    }
    return table;
}
}   // namespace ns_NiPoint3_InitSqrtTable
