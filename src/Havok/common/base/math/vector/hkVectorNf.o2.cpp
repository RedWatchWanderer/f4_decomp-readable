// Functions of Havok/common/base/math/vector/hkVectorNf in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x1419b8b90
namespace ns_hkVectorNf_setSub {
typedef float hkReal;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

namespace hkMath
{
    // Clears the sign bit.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkReal fabs(const hkReal r)
    {
        __m128 v = _mm_load_ss(&r);
        v = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
        return _mm_cvtss_f32(v);
    }
}

class hkVector4f
{
public:
    void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkVectorNf
{
public:
    void setSub(const hkVectorNf& a, const hkVectorNf& b);

protected:
    void _setSizeAndZeroLast(int size);

public:

    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Sets this to a - b (both of the same size), resizing to match.
// src: PC_PDB_2019 0x1419b8b90
void hkVectorNf::setSub(const hkVectorNf& a, const hkVectorNf& b)
{
    if (a.m_size != m_size)
    {
        _setSizeAndZeroLast(a.m_size);
    }
    hkVector4f* dst = m_elements;
    const hkVector4f* srcA = a.m_elements;
    const hkVector4f* srcB = b.m_elements;
    const hkVector4f* end = m_elements + ((m_size + 3) >> 2);
    for (; dst < end; dst++, srcA++, srcB++)
    {
        dst->setSub(*srcA, *srcB);
    }
}
}   // namespace ns_hkVectorNf_setSub

// @f4 0x1419b8c20
namespace ns_hkVectorNf_setAdd {
typedef float hkReal;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

namespace hkMath
{
    // Clears the sign bit.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkReal fabs(const hkReal r)
    {
        __m128 v = _mm_load_ss(&r);
        v = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
        return _mm_cvtss_f32(v);
    }
}

class hkVector4f
{
public:
    void setAdd(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }

    __m128 m_quad;
};

class hkVectorNf
{
public:
    void setAdd(const hkVectorNf& a, const hkVectorNf& b);

protected:
    void _setSizeAndZeroLast(int size);

public:

    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Sets this to a + b (both of the same size), resizing to match.
// src: PC_PDB_2019 0x1419b8c20
void hkVectorNf::setAdd(const hkVectorNf& a, const hkVectorNf& b)
{
    if (a.m_size != m_size)
    {
        _setSizeAndZeroLast(a.m_size);
    }
    hkVector4f* dst = m_elements;
    const hkVector4f* srcA = a.m_elements;
    const hkVector4f* srcB = b.m_elements;
    const hkVector4f* end = m_elements + ((m_size + 3) >> 2);
    for (; dst < end; dst++, srcA++, srcB++)
    {
        dst->setAdd(*srcA, *srcB);
    }
}
}   // namespace ns_hkVectorNf_setAdd

// @f4 0x1419b8d00
namespace ns_hkVectorNf_sub {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct Float4
{
    float components[4];
};

struct hkVectorNf
{
    Float4* values;
    int32_t count;

    void sub(const hkVectorNf& other);
};

void hkVectorNf::sub(const hkVectorNf& other)
{
    Float4* current = values;
    const Float4* source = other.values;
    int32_t total = count + 3;
    Float4* end = current + ((int64_t)total >> 2);
    while (current < end)
    {
        __m128 value = _mm_load_ps(current->components);
        value = _mm_sub_ps(value, _mm_load_ps(source->components));
        _mm_store_ps(current->components, value);
        ++current;
        ++source;
    }
}
}   // namespace ns_hkVectorNf_sub

// @f4 0x1419b8d50
namespace ns_hkVectorNf_setMul {
typedef float hkReal;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

namespace hkMath
{
    // Clears the sign bit.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkReal fabs(const hkReal r)
    {
        __m128 v = _mm_load_ss(&r);
        v = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
        return _mm_cvtss_f32(v);
    }
}

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkVector4f
{
public:
    void setMul(const hkVector4f& a, const hkSimdFloat32& s) { m_quad = _mm_mul_ps(a.m_quad, s.m_real); }

    __m128 m_quad;
};

class hkVectorNf
{
public:
    void setMul(const hkSimdFloat32& s, const hkVectorNf& v);

protected:
    void _setSizeAndZeroLast(int size);

public:

    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Sets this to v scaled by s, resizing to match.
// src: PC_PDB_2019 0x1419b8d50
void hkVectorNf::setMul(const hkSimdFloat32& s, const hkVectorNf& v)
{
    if (v.m_size != m_size)
    {
        _setSizeAndZeroLast(v.m_size);
    }
    hkVector4f* dst = m_elements;
    const hkVector4f* end = m_elements + ((m_size + 3) >> 2);
    const hkVector4f* src = v.m_elements;
    for (; dst < end; dst++, src++)
    {
        dst->setMul(*src, s);
    }
}
}   // namespace ns_hkVectorNf_setMul

// @f4 0x1419b8dd0
namespace ns_hkVectorNf_mul {
// addr: 0x1419b8dd0
// src: reasoned name

struct Struct
{
    float* data;
    uint32_t count;
};

void hkVectorNf_mul(Struct* array, const float* factors)
{
    float* begin = array->data;
    float* end = begin + ((int64_t)(int32_t)(array->count + 3) >> 2) * 4;
    for (float* p = begin; p < end; p += 4)
    {
        _mm_store_ps(p, _mm_mul_ps(_mm_load_ps(p), _mm_load_ps(factors)));
    }
}
}   // namespace ns_hkVectorNf_mul

// @f4 0x1419b8e10
namespace ns_hkVectorNf_dot {
class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;
};

class __declspec(align(16)) hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkVectorNf
{
public:
    hkSimdFloat32 dot(const hkVectorNf& rhs) const;

    hkVector4f* m_elements;     // 0x00
    int m_size;                 // 0x08
    int m_flags;                // 0x0c
};

// src: PC_PDB_2019 0x1419b8e10
hkSimdFloat32 hkVectorNf::dot(const hkVectorNf& rhs) const
{
    const hkVector4f* a = m_elements;
    const hkVector4f* b = rhs.m_elements;
    const int numVec = (m_size + 3) >> 2;
    __m128 sum = _mm_mul_ps(b[0].m_quad, a[0].m_quad);
    for (int i = 1; i < numVec; i++)
    {
        sum = _mm_add_ps(sum, _mm_mul_ps(b[i].m_quad, a[i].m_quad));
    }
    __m128 t = _mm_add_ps(_mm_shuffle_ps(sum, sum, 0x4e), sum);
    hkSimdFloat32 r;
    r.m_real = _mm_add_ps(_mm_shuffle_ps(t, t, 0xb1), t);
    return r;
}
}   // namespace ns_hkVectorNf_dot

// @f4 0x1419b8e80
namespace ns_hkVectorNf_equals {
typedef float hkReal;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

namespace hkMath
{
    // Clears the sign bit.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkReal fabs(const hkReal r)
    {
        __m128 v = _mm_load_ss(&r);
        v = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
        return _mm_cvtss_f32(v);
    }
}

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkVectorNf
{
public:
    hkBool equals(const hkVectorNf& v, hkReal epsilon) const;

    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// True when v has the same (non-zero) size and every element lies within epsilon of this one.
// src: PC_PDB_2019 0x1419b8e80
hkBool hkVectorNf::equals(const hkVectorNf& v, hkReal epsilon) const
{
    if (m_size <= 0 || m_size != v.m_size)
    {
        return false;
    }
    const int numVecs = (m_size + 3) >> 2;
    const hkVector4f* a = m_elements;
    const hkVector4f* b = v.m_elements;
    __m128 eps = _mm_load_ss(&epsilon);
    eps = _mm_shuffle_ps(eps, eps, 0);
    for (int i = 0; i < numVecs; i++)
    {
        __m128 diff = _mm_sub_ps(a[i].m_quad, b[i].m_quad);
        diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
        if (_mm_movemask_ps(_mm_cmple_ps(diff, eps)) != 0xf)
        {
            return false;
        }
    }
    return true;
}
}   // namespace ns_hkVectorNf_equals

// @f4 0x1419b8f00
namespace ns_hkVectorNf_equalsStrided {
typedef float hkReal;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

namespace hkMath
{
    // Clears the sign bit.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline hkReal fabs(const hkReal r)
    {
        __m128 v = _mm_load_ss(&r);
        v = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v), 1), 1));
        return _mm_cvtss_f32(v);
    }
}

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkVectorNf
{
public:
    hkBool equalsStrided(const hkReal* ele, int size, int stride, hkReal epsilon) const;

    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// True when the vector has size elements and each lies within epsilon of the matching strided input value.
// src: PC_PDB_2019 0x1419b8f00
hkBool hkVectorNf::equalsStrided(const hkReal* ele, int size, int stride, hkReal epsilon) const
{
    if (size != m_size)
    {
        return false;
    }
    const hkReal* v = reinterpret_cast<const hkReal*>(m_elements);
    for (int i = 0; i < size; i++)
    {
        if (hkMath::fabs(v[i] - *ele) > epsilon)
        {
            return false;
        }
        ele += stride;
    }
    return true;
}
}   // namespace ns_hkVectorNf_equalsStrided

// @f4 0x1419b8f70
namespace ns_hkVectorNf_lengthSquared {
struct Vector4Array
{
    __m128* data;
    int32_t count;
};

__m128* hkVectorNf_lengthSquared(Vector4Array* array, __m128* out)
{
    __m128* begin = array->data;
    __m128* end = begin + ((array->count + 3) >> 2);

    __m128 sum = _mm_mul_ps(*begin, *begin);
    ++begin;

    while (begin != end)
    {
        __m128 v = *begin;
        ++begin;
        sum = _mm_add_ps(sum, _mm_mul_ps(v, v));
    }

    __m128 half = _mm_shuffle_ps(sum, sum, 0x4e);
    half = _mm_add_ps(half, sum);
    __m128 quarter = _mm_shuffle_ps(half, half, 0xb1);
    quarter = _mm_add_ps(quarter, half);

    *out = quarter;
    return out;
}
}   // namespace ns_hkVectorNf_lengthSquared
