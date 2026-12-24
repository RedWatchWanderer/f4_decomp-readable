// Functions of Umbra/Vector4 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include <float.h>
#include <new>
#include <stdint.h>
#include <emmintrin.h>
#include <math.h>

// @f4 0x1428a8850
namespace ns_Umbra_Vector4_ctor {
// Same code as 0x140185cb0 (matched). Original name unknown.

struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* Umbra_Vector4_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace ns_Umbra_Vector4_ctor

// @f4 0x1428fbd60
namespace ns_Umbra_Vector4_operator_mul_assign {
struct Vector4
{
    float x;
    float y;
    float z;
    float w;

    Vector4& Umbra_Vector4_operator_mul_assign(float factor);
};

Vector4& Vector4::Umbra_Vector4_operator_mul_assign(float factor)
{
    x *= factor;
    y *= factor;
    z *= factor;
    w *= factor;
    return *this;
}
}   // namespace ns_Umbra_Vector4_operator_mul_assign
