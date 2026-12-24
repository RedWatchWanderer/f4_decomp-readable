// Functions of Havok/common/base/math/matrix/hkMatrixfNm in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>
#include <windows.h>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x1418c8ef0
namespace ns_hkMatrixfNm_setIdentity {
// (1, 1, 1, 1).
extern const __m128 g_vectorfConstants_3_m128_f32_0;

typedef float hkReal;

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void setZero() { m_quad = _mm_setzero_ps(); }

    void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    // Clears component i (0..3).
    void zeroComponent(const int i)
    {
        switch (i)
        {
        case 1:
            m_quad = _mm_shuffle_ps(_mm_unpacklo_ps(m_quad, _mm_setzero_ps()), m_quad, _MM_SHUFFLE(3, 2, 1, 0));
            break;
        case 2:
            m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, _mm_setzero_ps()), _MM_SHUFFLE(2, 3, 1, 0));
            break;
        case 3:
            m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_quad), 4), 4));
            break;
        default:
            m_quad = _mm_move_ss(m_quad, _mm_setzero_ps());
            break;
        }
    }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    void setIdentity();

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// Sets the matrix to identity (ones on the diagonal, zero elsewhere, padding included).
// src: PC_PDB_2019 0x1418c8ef0
void hkMatrixfNm::setIdentity()
{
    hkVector4f one;
    one.m_quad = g_vectorfConstants_3_m128_f32_0;
    const int numVecRows = (m_numRows + 3) >> 2;
    const int numCols = m_numCols;
    hkVector4f* dst = m_elements.begin();
    for (int i = 0; i < numCols; i++)
    {
        const int diagonalVec = i >> 2;
        for (int j = 0; j < numVecRows; j++)
        {
            if (j == diagonalVec)
            {
                hkVector4f v = one;
                v.zeroComponent(i & 3);
                dst->setSub(one, v);
            }
            else
            {
                dst->setZero();
            }
            dst++;
        }
    }
}
}   // namespace ns_hkMatrixfNm_setIdentity

// @f4 0x1418c8fd0
namespace ns_hkMatrixfNm_isIdentity {
// (1, 1, 1, 1).
extern const __m128 g_vectorfConstants_3_m128_f32_0;

typedef float hkReal;

class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    void setZero() { m_quad = _mm_setzero_ps(); }

    void setSub(const hkVector4f& a, const hkVector4f& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }

    // Clears component i (0..3).
    void zeroComponent(const int i)
    {
        switch (i)
        {
        case 1:
            m_quad = _mm_shuffle_ps(_mm_unpacklo_ps(m_quad, _mm_setzero_ps()), m_quad, _MM_SHUFFLE(3, 2, 1, 0));
            break;
        case 2:
            m_quad = _mm_shuffle_ps(m_quad, _mm_unpackhi_ps(m_quad, _mm_setzero_ps()), _MM_SHUFFLE(2, 3, 1, 0));
            break;
        case 3:
            m_quad = _mm_castsi128_ps(_mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_quad), 4), 4));
            break;
        default:
            m_quad = _mm_move_ss(m_quad, _mm_setzero_ps());
            break;
        }
    }

    __m128 m_quad;
};

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }

    T* begin() { return m_data; }

    const T* begin() const { return m_data; }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkMatrixfNm;

class hkVectorNf
{
    friend class hkMatrixfNm;

protected:
    void _setSize(int size);

public:
    hkVector4f* m_elements;
    int         m_size;
    int         m_flags;
};

// Column-major N x M matrix; each column is padded to a multiple of four reals.
class hkMatrixfNm
{
public:
    hkBool isIdentity(hkReal threshold) const;

    hkArray<hkVector4f, hkContainerHeapAllocator> m_elements;
    int m_numRows;
    int m_numCols;
};

// True when the matrix is square and every element is within threshold of the identity's.
// src: PC_PDB_2019 0x1418c8fd0
hkBool hkMatrixfNm::isIdentity(hkReal threshold) const
{
    const int numCols = m_numCols;
    if (numCols <= 0 || numCols != m_numRows)
    {
        return false;
    }
    __m128 eps = _mm_load_ss(&threshold);
    eps = _mm_shuffle_ps(eps, eps, 0);
    hkVector4f one;
    one.m_quad = g_vectorfConstants_3_m128_f32_0;
    hkVector4f zero;
    zero.setZero();
    const hkVector4f* elem = m_elements.begin();
    const int numVecRows = (m_numRows + 3) >> 2;
    for (int i = 0; i < numCols; i++)
    {
        const int diagonalVec = i >> 2;
        for (int j = 0; j < numVecRows; j++)
        {
            hkVector4f expected;
            if (j == diagonalVec)
            {
                hkVector4f v = one;
                v.zeroComponent(i & 3);
                expected.setSub(one, v);
            }
            else
            {
                expected = zero;
            }
            __m128 diff = _mm_sub_ps(expected.m_quad, elem->m_quad);
            diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
            if (_mm_movemask_ps(_mm_cmple_ps(diff, eps)) != 0xf)
            {
                return false;
            }
            elem++;
        }
    }
    return true;
}
}   // namespace ns_hkMatrixfNm_isIdentity
