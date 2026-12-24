// Functions of bsshader/shaders/BSParticleShaderCommon in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <string.h>
#include <stddef.h>
#include <stdint.h>
#include <algorithm>
#include <intrin.h>

// @f4 0x14291f520
namespace ns_SignedTetrahedronVolume {
// Target: SignedTetrahedronVolume (235 bytes)
// Signed volume (scalar triple product) of points a,b,c relative to d.
struct V { float x, y, z;
  V operator-(const V& o) const { V r; r.x = x - o.x; r.y = y - o.y; r.z = z - o.z; return r; }
};
float SignedTetrahedronVolume(const V& a, const V& b, const V& c, const V& d)
{
    V A = a - d, B = b - d, C = c - d;
    return A.x * (B.y * C.z - B.z * C.y) + B.x * (C.y * A.z - C.z * A.y) + C.x * (A.y * B.z - A.z * B.y);
}
}   // namespace ns_SignedTetrahedronVolume

// @f4 0x14291f610
namespace ns_GetBoxExtremesAlong {
// Reasoned layouts: three floats; a box as its min and max corners.
struct Vec3 {
    Vec3() : x(0.0f), y(0.0f), z(0.0f) {}
    Vec3(const Vec3& o) : x(o.x), y(o.y), z(o.z) {}

    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }

    float x, y, z;
};

struct Box {
    Vec3 kMin;  // 00
    Vec3 kMax;  // 0C
};

// The box corners nearest to and farthest along a direction.
struct BoxExtremes {
    BoxExtremes(const Vec3& arNear, const Vec3& arFar) : kNear(arNear), kFar(arFar) {}

    Vec3 kNear;  // 00
    Vec3 kFar;   // 0C
};

// src: PC_PDB_2019 0x14291f610 (no symbol): for each axis, the corner component the direction points away from
// (near) and towards (far); a negative direction component is detected from its sign bit.
BoxExtremes GetBoxExtremesAlong(const Box& arBox, const Vec3& arDir)
{
    Vec3 kNear;
    Vec3 kFar;
    for (int i = 0; i < 3; ++i) {
        float fComponent = arDir[i];
        if ((*reinterpret_cast<unsigned int*>(&fComponent) & 0x80000000) == 0) {
            kNear[i] = arBox.kMin[i];
            kFar[i] = arBox.kMax[i];
        } else {
            kFar[i] = arBox.kMin[i];
            kNear[i] = arBox.kMax[i];
        }
    }
    return BoxExtremes(kNear, kFar);
}
}   // namespace ns_GetBoxExtremesAlong

// @f4 0x14291f7f0
namespace ns_GetTileCoverageMask4x4 {
extern const __m128 Umbra_RasterizerImpl_processTileBlocks_data; // the listing's per-sample offset vector, bound by address

inline unsigned coveredRow(__m128 a, __m128 b, __m128 c, __m128 d) {
    return _mm_movemask_ps(_mm_and_ps(_mm_and_ps(_mm_and_ps(a, b), c), d));
}

// src: unnamed (no pdb.json); the 4x4 tile edge-sample block of the rasterizer family (submitted/0x142921bb0 inlines
// the same block): four edges, four rows, one 16-bit coverage mask
unsigned GetTileCoverageMask4x4(const __m128 &position, const __m128 &slopeX, const __m128 &slopeY) {
    const __m128 aBase = _mm_shuffle_ps(position, position, 0x00);
    const __m128 aX = _mm_shuffle_ps(slopeX, slopeX, 0x00);
    const __m128 aY = _mm_shuffle_ps(slopeY, slopeY, 0x00);
    const __m128 a = _mm_add_ps(_mm_mul_ps(aX, Umbra_RasterizerImpl_processTileBlocks_data), aBase);
    const __m128 a1 = _mm_add_ps(a, aY);
    const __m128 a2 = _mm_add_ps(a1, aY);
    const __m128 a3 = _mm_add_ps(a2, aY);
    const __m128 bBase = _mm_shuffle_ps(position, position, 0x55);
    const __m128 bX = _mm_shuffle_ps(slopeX, slopeX, 0x55);
    const __m128 bY = _mm_shuffle_ps(slopeY, slopeY, 0x55);
    const __m128 b = _mm_add_ps(_mm_mul_ps(bX, Umbra_RasterizerImpl_processTileBlocks_data), bBase);
    const __m128 b1 = _mm_add_ps(b, bY);
    const __m128 b2 = _mm_add_ps(b1, bY);
    const __m128 b3 = _mm_add_ps(b2, bY);
    const __m128 cBase = _mm_shuffle_ps(position, position, 0xaa);
    const __m128 cX = _mm_shuffle_ps(slopeX, slopeX, 0xaa);
    const __m128 cY = _mm_shuffle_ps(slopeY, slopeY, 0xaa);
    const __m128 c = _mm_add_ps(_mm_mul_ps(cX, Umbra_RasterizerImpl_processTileBlocks_data), cBase);
    const __m128 c1 = _mm_add_ps(c, cY);
    const __m128 c2 = _mm_add_ps(c1, cY);
    const __m128 c3 = _mm_add_ps(c2, cY);
    const __m128 dBase = _mm_shuffle_ps(position, position, 0xff);
    const __m128 dX = _mm_shuffle_ps(slopeX, slopeX, 0xff);
    const __m128 dY = _mm_shuffle_ps(slopeY, slopeY, 0xff);
    const __m128 d = _mm_add_ps(_mm_mul_ps(dX, Umbra_RasterizerImpl_processTileBlocks_data), dBase);
    const __m128 d1 = _mm_add_ps(d, dY);
    const __m128 d2 = _mm_add_ps(d1, dY);
    const __m128 d3 = _mm_add_ps(d2, dY);
    const unsigned row0 = coveredRow(a, b, c, d);
    const unsigned row1 = coveredRow(a1, b1, c1, d1);
    const unsigned row2 = coveredRow(a2, b2, c2, d2);
    const unsigned row3 = coveredRow(a3, b3, c3, d3);
    return ((((((row3 << 4) | row2) << 4) | row1) << 4) | row0);
}
}   // namespace ns_GetTileCoverageMask4x4

// @f4 0x1429202a0
namespace ns_ClearBitRangeRaster {
// Clears the bits in [first, last) of a packed bit array.
void ClearBitRangeRaster(uint32_t* bits, int first, int last)
{
    int remaining = last - first;
    uint32_t* word = bits + (first >> 5);
    int shift = first & 0x1f;
    uint32_t mask = ~((1u << shift) - 1);
    if (mask != 0xffffffffu && ((first ^ last) & 0xffffffe0) != 0)
    {
        *word++ &= ~mask;
        remaining += shift - 0x20;
        mask = 0xffffffffu;
    }
    if (remaining >= 0x20)
    {
        uint64_t count = (uint32_t)remaining >> 5;
        __stosd((unsigned long*)word, 0, count);
        word += count;
        remaining -= (int)count * 0x20;
    }
    if (remaining != 0)
        *word &= ~(((1u << (last & 0x1f)) - 1) & mask);
}
}   // namespace ns_ClearBitRangeRaster
