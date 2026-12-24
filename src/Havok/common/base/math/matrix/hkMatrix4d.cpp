// Functions of Havok/common/base/math/matrix/hkMatrix4d in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141a7e0a0
namespace ns_hkMatrix4d_setInverse {
void hkMatrix4UtilAlgo_setInverse_hkMatrix4d_hkMatrix4d_hkSimdDouble64(void*, void*, void*);

void* hkMatrix4d_setInverse(void* apArg1, void* apArg2, void* apArg3)
{
    hkMatrix4UtilAlgo_setInverse_hkMatrix4d_hkMatrix4d_hkSimdDouble64(apArg2, apArg3, apArg1);
    return apArg2;
}
}   // namespace ns_hkMatrix4d_setInverse

// @f4 0x141a7e160
namespace ns_hkMatrix4d_add {
struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class __declspec(align(32)) hkVector4d
{
public:
    void add(const hkVector4d& a)
    {
        m_quad.xy = _mm_add_pd(m_quad.xy, a.m_quad.xy);
        m_quad.zw = _mm_add_pd(m_quad.zw, a.m_quad.zw);
    }

    hkQuadDouble64 m_quad;
};

class hkMatrix4d
{
public:
    void add(const hkMatrix4d& a);

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
    hkVector4d m_col3;
};

// src: PC_PDB_2019 0x141a7e160
void hkMatrix4d::add(const hkMatrix4d& a)
{
    m_col0.add(a.m_col0);
    m_col1.add(a.m_col1);
    m_col2.add(a.m_col2);
    m_col3.add(a.m_col3);
}
}   // namespace ns_hkMatrix4d_add

// @f4 0x141a7e1e0
namespace ns_hkMatrix4d_sub {
struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class __declspec(align(32)) hkVector4d
{
public:
    void sub(const hkVector4d& a)
    {
        m_quad.xy = _mm_sub_pd(m_quad.xy, a.m_quad.xy);
        m_quad.zw = _mm_sub_pd(m_quad.zw, a.m_quad.zw);
    }

    hkQuadDouble64 m_quad;
};

class hkMatrix4d
{
public:
    void sub(const hkMatrix4d& a);

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
    hkVector4d m_col3;
};

// src: PC_PDB_2019 0x141a7e1e0
void hkMatrix4d::sub(const hkMatrix4d& a)
{
    m_col0.sub(a.m_col0);
    m_col1.sub(a.m_col1);
    m_col2.sub(a.m_col2);
    m_col3.sub(a.m_col3);
}
}   // namespace ns_hkMatrix4d_sub

// @f4 0x141a7e260
namespace ns_hkMatrix4d_isOk {
typedef uint32_t hkUint32;
typedef hkUint32 hkBool32;

struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class hkVector4d
{
public:
    // True when no component is NaN.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkBool32 isOk4() const
    {
        return (_mm_movemask_pd(_mm_cmpord_pd(m_quad.xy, m_quad.xy)) == 3) && (_mm_movemask_pd(_mm_cmpord_pd(m_quad.zw, m_quad.zw)) == 3);
    }

    hkQuadDouble64 m_quad;
};

class hkMatrix4d
{
public:
    bool isOk() const;

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
    hkVector4d m_col3;
};

// True when no element of the four columns is NaN.
// src: PC_PDB_2019 0x141a7e260
bool hkMatrix4d::isOk() const
{
    const bool col0Ok = m_col0.isOk4() != 0;
    const bool col1Ok = m_col1.isOk4() != 0;
    const bool col2Ok = m_col2.isOk4() != 0;
    const bool col3Ok = m_col3.isOk4() != 0;
    return col0Ok && col1Ok && col2Ok && col3Ok;
}
}   // namespace ns_hkMatrix4d_isOk

// @f4 0x141a7e900
namespace ns_hkTransformd_set {
struct hkQuadDouble64
{
    __m128d xy;
    __m128d zw;
};

class hkVector4d
{
public:
    hkQuadDouble64 m_quad;
};

class hkQuaterniond;

class hkRotationd
{
public:
    void set(const hkQuaterniond& quaternion);

    hkVector4d m_col0;
    hkVector4d m_col1;
    hkVector4d m_col2;
};

class hkTransformd
{
public:
    void set(const hkQuaterniond& q, const hkVector4d& t);

    hkRotationd m_rotation;
    hkVector4d m_translation;
};

// src: PC_PDB_2019 0x141a7e900
void hkTransformd::set(const hkQuaterniond& q, const hkVector4d& t)
{
    m_rotation.set(q);
    m_translation = t;
}
}   // namespace ns_hkTransformd_set

// @f4 0x141a7e980
namespace ns_hkMatrix4UtilImpl_double_setInverse {
void hkMatrix4UtilAlgo_setInverse_hkMatrix4d_hkMatrix4d_hkSimdDouble64(void*);

void* hkMatrix4UtilImpl_double_setInverse(void* apArg1)
{
    hkMatrix4UtilAlgo_setInverse_hkMatrix4d_hkMatrix4d_hkSimdDouble64(apArg1);
    return apArg1;
}
}   // namespace ns_hkMatrix4UtilImpl_double_setInverse
