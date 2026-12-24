// Functions of gamebryo/corelibs/nimain/NiGeometryData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <xmmintrin.h>

// @f4 0x141bb03b0
namespace ns_NiBound_operator_ne {
// A four-float vector.  src: reasoned name
struct Vec4 {
    float m_fX, m_fY, m_fZ, m_fW;
};

// Tells whether the two vectors differ.  src: reasoned name
bool NiBound_operator_ne(const Vec4* a, const Vec4* b)
{
    int nEqual = a->m_fX == b->m_fX && a->m_fY == b->m_fY &&
                 a->m_fZ == b->m_fZ && a->m_fW == b->m_fW;

    return (uint8_t)nEqual == 0;
}
}   // namespace ns_NiBound_operator_ne

// @f4 0x141bb03f0
namespace ns_NiColorA_operator_ne {
struct Vector4 { float x; float y; float z; float w; };
static __forceinline bool Equal4(const Vector4& a, const Vector4& b)
{
    return a.x == b.x && a.y == b.y && a.z == b.z && a.w == b.w;
}
bool NiColorA_operator_ne(const Vector4* a, const Vector4* b)
{
    return !Equal4(*a, *b);
}
}   // namespace ns_NiColorA_operator_ne
