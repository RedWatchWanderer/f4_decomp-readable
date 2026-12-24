// Functions of Havok/geometry/collide/datastructures/planar/predicates/hkcdPlanarGeometryPredicates in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>

// @f4 0x141ff86b0
namespace ns_hkInt128Vector4_setUnsignedDiv_3 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

struct Object3
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned char m20; // +0x20
};

void hkSimdInt_128_setUnsignedDiv(void*, void*, void*);

void hkInt128Vector4_setUnsignedDiv_3(Object3* apArg1, Object2* apArg2, Object* apArg3)
{
    hkSimdInt_128_setUnsignedDiv(apArg1, apArg2, apArg3);
    hkSimdInt_128_setUnsignedDiv(&apArg1->m10, &apArg2->m10, &apArg3->m10);
    hkSimdInt_128_setUnsignedDiv(&apArg1->m20, &apArg2->m20, &apArg3->m20);
}
}   // namespace ns_hkInt128Vector4_setUnsignedDiv_3

// @f4 0x141ffb620
namespace ns_hkSimdInt_512_setSub {
extern "C" const __m128i xmm_ffffffffffffffffffffffffffffffff;
extern "C" void hkSimdInt_512_increment(void*);
extern "C" void hkSimdInt_512_setAdd(void*, const void*, const void*);

struct Simd { __m128i v[4]; void setSub(const Simd& a, const Simd& b); };

// src: PC_PDB_2019 0x141ffb620
void Simd::setSub(const Simd& a, const Simd& b)
{
    __m128i mask = _mm_load_si128(&xmm_ffffffffffffffffffffffffffffffff);
    Simd negB;
    negB.v[0] = _mm_andnot_si128(b.v[0], mask);
    negB.v[1] = _mm_andnot_si128(b.v[1], mask);
    negB.v[2] = _mm_andnot_si128(b.v[2], mask);
    negB.v[3] = _mm_andnot_si128(b.v[3], mask);
    hkSimdInt_512_increment(&negB);
    hkSimdInt_512_setAdd(this, &a, &negB);
}
}   // namespace ns_hkSimdInt_512_setSub
