// Functions of Havok/geometry/collide/datastructures/planar/memory/hkcdPlanarGeometryPlanesCollection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141f23cc0
namespace ns_hkcdPlanarGeometryPlanesCollection_computeMaxNumUsedBits {
class hkcdPlanarGeometryPlanesCollection : public hkReferencedObject
{
public:
    void computeMaxNumUsedBits(int& normalBitsOut, int& offsetBitsOut) const;

private:
    enum { NUM_BOUNDARY_PLANES = 6 };
    hkVector4f m_offsetAndScale;
    hkArray<hkcdPlanarGeometryPrimitives::Plane> m_planes;
};

// src: PC_PDB_2019 0x141f23cc0
void hkcdPlanarGeometryPlanesCollection::computeMaxNumUsedBits(int& normalBitsOut, int& offsetBitsOut) const
{
    hkIntVector maxUsedBits;
    maxUsedBits.setZero();
    hkIntVector highestBitIndices;
    highestBitIndices.set(63, 63, 63, 127);

    for (hkLong planeIndex = m_planes.getSize() - 1; planeIndex >= NUM_BOUNDARY_PLANES; --planeIndex)
    {
        const hkcdPlanarGeometryPrimitives::Plane& plane = m_planes.begin()[planeIndex];
        hkInt64Vector4 normal;
        plane.getExactNormal(normal);
        hkInt64Vector4 absoluteNormal;
        absoluteNormal.setAbs(normal);

        hkSimdInt<128> offset;
        plane.getExactOffset(offset);
        hkSimdInt<128> absoluteOffset;
        absoluteOffset.setAbs(offset);

        hkIntVector usedBits;
        absoluteNormal.countLeadingZeros<3>(usedBits);
        usedBits.setComponent<3>(absoluteOffset.countLeadingZeros());
        usedBits.setSubS32(highestBitIndices, usedBits);
        maxUsedBits.setMaxS32(maxUsedBits, usedBits);
    }

    normalBitsOut = maxUsedBits.horizontalMaxS32<3>();
    offsetBitsOut = maxUsedBits.getComponent<3>();
}
}   // namespace ns_hkcdPlanarGeometryPlanesCollection_computeMaxNumUsedBits

// @f4 0x141f271f0
namespace ns_hkcdPlanarGeometryImpl_computeRotationMatrix {
namespace hkcdPlanarGeometryImpl
{
	int __cdecl computeRotationMatrix(hkIntVectorParameter qIn, hkIntVector& row0Out, hkIntVector& row1Out, hkIntVector& row2Out);
}

// Builds the (unnormalized) rotation matrix of an integer quaternion; returns its squared length.
// src: PC_PDB_2019 0x141f271f0
int __cdecl hkcdPlanarGeometryImpl::computeRotationMatrix(hkIntVectorParameter qIn, hkIntVector& row0Out, hkIntVector& row1Out, hkIntVector& row2Out)
{
	const int x = qIn.getComponent<0>();
	const int y = qIn.getComponent<1>();
	const int z = qIn.getComponent<2>();
	const int w = qIn.getComponent<3>();

	const int xx = x * x;
	const int yy = y * y;
	const int zz = z * z;
	const int ww = w * w;
	const int xy = x * y;
	const int xz = x * z;
	const int wx = w * x;
	const int yz = y * z;
	const int wy = w * y;
	const int wz = w * z;

	row0Out.set(ww + xx - yy - zz, 2 * (xy - wz), 2 * (xz + wy), 0);
	row1Out.set(2 * (xy + wz), ww - xx + yy - zz, 2 * (yz - wx), 0);
	row2Out.set(2 * (xz - wy), 2 * (yz + wx), ww - xx - yy + zz, 0);

	return ww + xx + yy + zz;
}
}   // namespace ns_hkcdPlanarGeometryImpl_computeRotationMatrix

// @f4 0x141f273f0
namespace ns_hkInt64Vector4_countLeadingZeros_1 {
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

// 0x55 / 0x33 / 0x0f in every byte (hkMath's popcount masks)
extern __declspec(align(16)) const hkUint32 xmm_55555555555555555555555555555555[4];
extern __declspec(align(16)) const hkUint32 xmm_33333333333333333333333333333333[4];
extern __declspec(align(16)) const hkUint32 xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f[4];

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline int countBitsSet(hkUint32 x)
    {
        const __m128i m1 = *reinterpret_cast<const __m128i*>(xmm_55555555555555555555555555555555);
        const __m128i m2 = *reinterpret_cast<const __m128i*>(xmm_33333333333333333333333333333333);
        __m128i x0 = _mm_cvtsi32_si128(int(x));
        __m128i y = _mm_srli_epi16(x0, 1);
        x0 = _mm_and_si128(x0, m1);
        y = _mm_and_si128(y, m1);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 2);
        x0 = _mm_and_si128(x0, m2);
        y = _mm_and_si128(y, m2);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 4);
        x0 = _mm_add_epi8(y, x0);
        x0 = _mm_and_si128(x0, *reinterpret_cast<const __m128i*>(xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f));
        x0 = _mm_sad_epu8(x0, _mm_setzero_si128());
        __m128i v = _mm_add_epi32(_mm_shuffle_epi32(x0, 0x4e), x0);
        return _mm_cvtsi128_si32(v);
    }

    template<typename T>
    int countLeadingZeros(T x);

    template<>
    __forceinline int countLeadingZeros<hkUint32>(hkUint32 x)
    {
        x |= x >> 1;
        x |= x >> 2;
        x |= x >> 4;
        x |= x >> 8;
        x |= x >> 16;
        return 32 - countBitsSet(x);
    }

    template<>
    __forceinline int countLeadingZeros<hkUint64>(hkUint64 x)
    {
        const int lo = countLeadingZeros<hkUint32>(hkUint32(x));
        const int hi = countLeadingZeros<hkUint32>(hkUint32(x >> 32));
        return (hi < 32) ? hi : 32 + lo;
    }
}

struct hkQuadUlong
{
    __m128i xy;
    __m128i zw;
};

class hkIntVector
{
public:
    __m128i m_quad;
};

class hkInt64Vector4
{
public:
    hkUint64 getComponent(int i) const { return reinterpret_cast<const hkUint64*>(&m_quad)[i]; }

    template<int N>
    void countLeadingZeros(hkIntVector& leadingZerosOut) const;

    hkQuadUlong m_quad;
};

// Leading zero counts of the first N 64-bit components, in the first N lanes of leadingZerosOut.
// src: PC_PDB_2019 0x141f273f0
template<>
void hkInt64Vector4::countLeadingZeros<1>(hkIntVector& leadingZerosOut) const
{
    leadingZerosOut.m_quad = _mm_cvtsi32_si128(hkMath::countLeadingZeros<hkUint64>(getComponent(0)));
}
}   // namespace ns_hkInt64Vector4_countLeadingZeros_1

// @f4 0x141f27530
namespace ns_hkInt64Vector4_countLeadingZeros_2 {
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

// 0x55 / 0x33 / 0x0f in every byte (hkMath's popcount masks)
extern __declspec(align(16)) const hkUint32 xmm_55555555555555555555555555555555[4];
extern __declspec(align(16)) const hkUint32 xmm_33333333333333333333333333333333[4];
extern __declspec(align(16)) const hkUint32 xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f[4];

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline int countBitsSet(hkUint32 x)
    {
        const __m128i m1 = *reinterpret_cast<const __m128i*>(xmm_55555555555555555555555555555555);
        const __m128i m2 = *reinterpret_cast<const __m128i*>(xmm_33333333333333333333333333333333);
        __m128i x0 = _mm_cvtsi32_si128(int(x));
        __m128i y = _mm_srli_epi16(x0, 1);
        x0 = _mm_and_si128(x0, m1);
        y = _mm_and_si128(y, m1);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 2);
        x0 = _mm_and_si128(x0, m2);
        y = _mm_and_si128(y, m2);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 4);
        x0 = _mm_add_epi8(y, x0);
        x0 = _mm_and_si128(x0, *reinterpret_cast<const __m128i*>(xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f));
        x0 = _mm_sad_epu8(x0, _mm_setzero_si128());
        __m128i v = _mm_add_epi32(_mm_shuffle_epi32(x0, 0x4e), x0);
        return _mm_cvtsi128_si32(v);
    }

    template<typename T>
    int countLeadingZeros(T x);

    template<>
    __forceinline int countLeadingZeros<hkUint32>(hkUint32 x)
    {
        x |= x >> 1;
        x |= x >> 2;
        x |= x >> 4;
        x |= x >> 8;
        x |= x >> 16;
        return 32 - countBitsSet(x);
    }

    template<>
    __forceinline int countLeadingZeros<hkUint64>(hkUint64 x)
    {
        const int lo = countLeadingZeros<hkUint32>(hkUint32(x));
        const int hi = countLeadingZeros<hkUint32>(hkUint32(x >> 32));
        return (hi < 32) ? hi : 32 + lo;
    }
}

struct hkQuadUlong
{
    __m128i xy;
    __m128i zw;
};

class hkIntVector
{
public:
    template<int I>
    void setComponent(int x)
    {
        m_quad = _mm_insert_epi16(_mm_insert_epi16(m_quad, x, 2 * I), x >> 16, 2 * I + 1);
    }

    __m128i m_quad;
};

class hkInt64Vector4
{
public:
    hkUint64 getComponent(int i) const { return reinterpret_cast<const hkUint64*>(&m_quad)[i]; }

    template<int N>
    void countLeadingZeros(hkIntVector& leadingZerosOut) const;

    hkQuadUlong m_quad;
};

// Leading zero counts of the first N 64-bit components, in the first N lanes of leadingZerosOut.
// src: PC_PDB_2019 0x141f27530
template<int N>
void hkInt64Vector4::countLeadingZeros(hkIntVector& leadingZerosOut) const
{
    countLeadingZeros<N - 1>(leadingZerosOut);
    leadingZerosOut.setComponent<N - 1>(hkMath::countLeadingZeros<hkUint64>(getComponent(N - 1)));
}

template<>
void hkInt64Vector4::countLeadingZeros<1>(hkIntVector& leadingZerosOut) const;

template void hkInt64Vector4::countLeadingZeros<2>(hkIntVector& leadingZerosOut) const;
}   // namespace ns_hkInt64Vector4_countLeadingZeros_2

// @f4 0x141f27690
namespace ns_hkInt64Vector4_countLeadingZeros_3 {
typedef uint32_t hkUint32;
typedef uint64_t hkUint64;

// 0x55 / 0x33 / 0x0f in every byte (hkMath's popcount masks)
extern __declspec(align(16)) const hkUint32 xmm_55555555555555555555555555555555[4];
extern __declspec(align(16)) const hkUint32 xmm_33333333333333333333333333333333[4];
extern __declspec(align(16)) const hkUint32 xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f[4];

namespace hkMath
{
    // (Havok declares these HK_FORCE_INLINE.)
    __forceinline int countBitsSet(hkUint32 x)
    {
        const __m128i m1 = *reinterpret_cast<const __m128i*>(xmm_55555555555555555555555555555555);
        const __m128i m2 = *reinterpret_cast<const __m128i*>(xmm_33333333333333333333333333333333);
        __m128i x0 = _mm_cvtsi32_si128(int(x));
        __m128i y = _mm_srli_epi16(x0, 1);
        x0 = _mm_and_si128(x0, m1);
        y = _mm_and_si128(y, m1);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 2);
        x0 = _mm_and_si128(x0, m2);
        y = _mm_and_si128(y, m2);
        x0 = _mm_add_epi8(y, x0);
        y = _mm_srli_epi16(x0, 4);
        x0 = _mm_add_epi8(y, x0);
        x0 = _mm_and_si128(x0, *reinterpret_cast<const __m128i*>(xmm_0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f0f));
        x0 = _mm_sad_epu8(x0, _mm_setzero_si128());
        __m128i v = _mm_add_epi32(_mm_shuffle_epi32(x0, 0x4e), x0);
        return _mm_cvtsi128_si32(v);
    }

    template<typename T>
    int countLeadingZeros(T x);

    template<>
    __forceinline int countLeadingZeros<hkUint32>(hkUint32 x)
    {
        x |= x >> 1;
        x |= x >> 2;
        x |= x >> 4;
        x |= x >> 8;
        x |= x >> 16;
        return 32 - countBitsSet(x);
    }

    template<>
    __forceinline int countLeadingZeros<hkUint64>(hkUint64 x)
    {
        const int lo = countLeadingZeros<hkUint32>(hkUint32(x));
        const int hi = countLeadingZeros<hkUint32>(hkUint32(x >> 32));
        return (hi < 32) ? hi : 32 + lo;
    }
}

struct hkQuadUlong
{
    __m128i xy;
    __m128i zw;
};

class hkIntVector
{
public:
    template<int I>
    void setComponent(int x)
    {
        m_quad = _mm_insert_epi16(_mm_insert_epi16(m_quad, x, 2 * I), x >> 16, 2 * I + 1);
    }

    __m128i m_quad;
};

class hkInt64Vector4
{
public:
    hkUint64 getComponent(int i) const { return reinterpret_cast<const hkUint64*>(&m_quad)[i]; }

    template<int N>
    void countLeadingZeros(hkIntVector& leadingZerosOut) const;

    hkQuadUlong m_quad;
};

// Leading zero counts of the first N 64-bit components, in the first N lanes of leadingZerosOut.
// src: PC_PDB_2019 0x141f27690
template<int N>
void hkInt64Vector4::countLeadingZeros(hkIntVector& leadingZerosOut) const
{
    countLeadingZeros<N - 1>(leadingZerosOut);
    leadingZerosOut.setComponent<N - 1>(hkMath::countLeadingZeros<hkUint64>(getComponent(N - 1)));
}

template<>
void hkInt64Vector4::countLeadingZeros<2>(hkIntVector& leadingZerosOut) const;

template void hkInt64Vector4::countLeadingZeros<3>(hkIntVector& leadingZerosOut) const;
}   // namespace ns_hkInt64Vector4_countLeadingZeros_3
