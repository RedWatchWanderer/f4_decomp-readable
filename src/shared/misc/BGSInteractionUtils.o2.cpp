// Functions of shared/misc/BGSInteractionUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <atomic>
#include <emmintrin.h>
#include "BSTArray.h"

// @f4 0x1401a30d0
namespace ns_hknpConvexShape_getType {
namespace hknpShapeType
{
enum Enum
{
    CONVEX_SHAPE = 0
};
}

class hknpShape
{
public:
    virtual ~hknpShape() {}
};

class hknpConvexShape : public hknpShape
{
public:
    virtual hknpShapeType::Enum getType() const;
};

// src: PC_PDB_2019 0x1401a30d0
hknpShapeType::Enum hknpConvexShape::getType() const
{
    return hknpShapeType::CONVEX_SHAPE;
}
}   // namespace ns_hknpConvexShape_getType

// @f4 0x1401a30e0
namespace ns_hknpSphereShape_getType {
struct Obj
{
    int hknpSphereShape_getType();
};

int Obj::hknpSphereShape_getType()
{
    return 2;
}
}   // namespace ns_hknpSphereShape_getType

// @f4 0x1401a30f0
namespace ns_hkSimdFloat32_greater {
// src: Havok hkVector4Comparison
struct hkVector4Comparison_1401a30f0
{
    __m128 mask;
};

// src: Havok hkVector4
struct hkVector4_1401a30f0
{
    hkVector4Comparison_1401a30f0 hkSimdFloat32_greater(const hkVector4_1401a30f0& other) const; // greater
    __m128 quad;
};

hkVector4Comparison_1401a30f0 hkVector4_1401a30f0::hkSimdFloat32_greater(const hkVector4_1401a30f0& other) const
{
    hkVector4Comparison_1401a30f0 result;
    result.mask = _mm_cmplt_ps(other.quad, quad);
    return result;
}
}   // namespace ns_hkSimdFloat32_greater

// @f4 0x1401a3100
namespace ns_hknpConvexShape_init {
uint32_t hknpConvexShape_init(uint64_t arg1, uint64_t arg2, float arg3, uint64_t arg4)
{
    *reinterpret_cast<uint16_t*>(arg1 + 0x10) = (*reinterpret_cast<const uint16_t*>(arg1 + 0x10) | 1);
    *reinterpret_cast<float*>(arg1 + 0x14) = arg3;
    *reinterpret_cast<uint16_t*>(arg1 + 0x30) = static_cast<uint16_t>(arg2);
    *reinterpret_cast<uint16_t*>(arg1 + 0x32) = (((static_cast<uint16_t>(arg4) + 15) & static_cast<uint16_t>(0xfff0)) - 0x30);
    return 0xfff0;
}
}   // namespace ns_hknpConvexShape_init

// @f4 0x1401a3130
namespace ns_hknpShape_init {
// src: REASONED initializes selected object fields from the argument and defaults.
void InitializeFieldsFromArgumentAt13And20And12And18And14And10(uint8_t* fields, uint8_t value) {
    fields[19] = value;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    fields[18] = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint32_t*>(fields + 20) = 0;
    *reinterpret_cast<uint16_t*>(fields + 16) = 0;
}
}   // namespace ns_hknpShape_init

// @f4 0x1401a3150
namespace ns_hknpSphereShape_init {
void hknpSphereShape_init(void* rcx, void* rdx)
{
    uint16_t* wordPtr = (uint16_t*)((uint8_t*)rcx + 0x10);
    *wordPtr = 0x111;

    uint8_t* basePtr = (uint8_t*)rcx + 0x30;
    __m128 xmm0 = *(__m128*)rdx;
    uint16_t offset = *((uint16_t*)(basePtr + 2));
    uint8_t* __restrict destPtr = basePtr + offset;

    *(__m128*)(destPtr) = xmm0;
    *(__m128*)(destPtr + 0x10) = xmm0;
    *(__m128*)(destPtr + 0x20) = xmm0;
    *(__m128*)(destPtr + 0x30) = xmm0;

    uint32_t* floatPtr = (uint32_t*)(destPtr + 0xc);
    *floatPtr = 0x3f000000;
    floatPtr = (uint32_t*)(destPtr + 0x1c);
    *floatPtr = 0x3f000000;
    floatPtr = (uint32_t*)(destPtr + 0x2c);
    *floatPtr = 0x3f000000;
    floatPtr = (uint32_t*)(destPtr + 0x3c);
    *floatPtr = 0x3f000000;
}
}   // namespace ns_hknpSphereShape_init

// @f4 0x1401a31a0
namespace ns_hkMxRealf_4_less {
// Four lane masks: the first is a float mask, the others are stored as integer masks.  src: reasoned name
struct LaneMasks {
    __m128 x;   // 0x00
    __m128i y;  // 0x10
    __m128i z;  // 0x20
    __m128i w;  // 0x30
};

// Produces the per-lane "first less than second" masks of the two four-float blocks.  src: reasoned name
void hkMxRealf_4_less(const LaneMasks* a, const LaneMasks* b, LaneMasks* result)
{
    __m128 ax = a->x;
    __m128 ay = _mm_castsi128_ps(a->y);
    __m128 aw = _mm_castsi128_ps(a->w);
    __m128 az = _mm_castsi128_ps(a->z);

    result->x = _mm_cmplt_ps(ax, b->x);
    result->y = _mm_castps_si128(_mm_cmplt_ps(ay, _mm_castsi128_ps(b->y)));
    result->z = _mm_castps_si128(_mm_cmplt_ps(az, _mm_castsi128_ps(b->z)));
    result->w = _mm_castps_si128(_mm_cmplt_ps(aw, _mm_castsi128_ps(b->w)));
}
}   // namespace ns_hkMxRealf_4_less

// @f4 0x1401a31e0
namespace ns_hkMxVectorf_4_moveLoad {
// addr: 0x1401a31e0
// src: reasoned name

struct __declspec(align(16)) Source {
    uint64_t data[8];
};

void hkMxVectorf_4_moveLoad(Source* __restrict a, Source* __restrict b)
{
    *a = *b;
}
}   // namespace ns_hkMxVectorf_4_moveLoad

// @f4 0x1401a3200
namespace ns_hkFlags_hknpShape_FlagsEnum_unsigned_short_orWith {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint16_t value;
};

// Updates the object's field in place.
void hkFlags_hknpShape_FlagsEnum_unsigned_short_orWith(Owner* p, uint16_t value) { p->value |= value; }
}   // namespace ns_hkFlags_hknpShape_FlagsEnum_unsigned_short_orWith

// @f4 0x1401a3210
namespace ns_hkMxVectorf_4_setBroadcast {
struct Matrix { __m128 a,b,c,d; void hkMxVectorf_4_setBroadcast(const Matrix& other); };
void Matrix::hkMxVectorf_4_setBroadcast(const Matrix& other) { a=other.a;b=other.b;c=other.c;d=other.d; }
}   // namespace ns_hkMxVectorf_4_setBroadcast

// @f4 0x1401a3230
namespace ns_hkMatrix3f_setIdentity {
extern "C" __m128 g_vectorfConstants_29_m128_f32_0;
extern "C" __m128 g_vectorfConstants_30_m128_f32_0;
extern "C" __m128 g_vectorfConstants_31_m128_f32_0;

extern "C" void hkMatrix3f_setIdentity(void* self)
{
    __m128 a = g_vectorfConstants_29_m128_f32_0;
    __m128 b = g_vectorfConstants_30_m128_f32_0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *reinterpret_cast<__m128*>(self) = a;
    a = g_vectorfConstants_31_m128_f32_0;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(self) + 0x10) = b;
    *reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(self) + 0x20) = a;
}
}   // namespace ns_hkMatrix3f_setIdentity

// @f4 0x1401a3260
namespace ns_hkReferencedObject_setMemorySizeAndFlags {
struct PackedFlags {
    uint8_t unk00[8];
    long bits;
};

// Atomically replaces the upper 16 bits of the packed word, keeping the lower 16.
void hkReferencedObject_setMemorySizeAndFlags(PackedFlags* flags, uint32_t high)
{
    high <<= 16;
    for (;;) {
        long old = flags->bits;
        long updated = (old & 0xffff) | high;
        if (_InterlockedCompareExchange(&flags->bits, updated, old) == old)
            break;
    }
}
}   // namespace ns_hkReferencedObject_setMemorySizeAndFlags

// @f4 0x1401a3290
namespace ns_hkMxRealf_4_setSelect {
struct hkMxRealf_4_setSelect_Struct {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
};

extern "C" void hkMxRealf_4_setSelect(hkMxRealf_4_setSelect_Struct* self, const hkMxRealf_4_setSelect_Struct* a2, const hkMxRealf_4_setSelect_Struct* a3, const hkMxRealf_4_setSelect_Struct* a4)
{
    __m128 v0 = a2->unk00;
    __m128 v1 = _mm_and_ps(a3->unk00, v0);
    __m128 v2 = _mm_andnot_ps(v0, a4->unk00);
    v1 = _mm_or_ps(v1, v2);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v1);

    __m128 v3 = a2->unk10;
    __m128 v4 = _mm_and_ps(a3->unk10, v3);
    v3 = _mm_andnot_ps(v3, a4->unk10);
    v3 = _mm_or_ps(v3, v4);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v3);

    __m128 v5 = a2->unk20;
    __m128 v6 = _mm_and_ps(a3->unk20, v5);
    v5 = _mm_andnot_ps(v5, a4->unk20);
    v5 = _mm_or_ps(v5, v6);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk20), v5);

    __m128 v7 = a2->unk30;
    __m128 v8 = _mm_and_ps(a3->unk30, v7);
    v7 = _mm_andnot_ps(v7, a4->unk30);
    v7 = _mm_or_ps(v7, v8);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk30), v7);
}
}   // namespace ns_hkMxRealf_4_setSelect

// @f4 0x1401a32f0
namespace ns_hkMxVectorf_4_setSelect {
struct hkMxRealf_4_setSelect_Struct {
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
    __m128 unk30;
};

extern "C" void hkMxVectorf_4_setSelect(hkMxRealf_4_setSelect_Struct* self, const hkMxRealf_4_setSelect_Struct* a2, const hkMxRealf_4_setSelect_Struct* a3, const hkMxRealf_4_setSelect_Struct* a4)
{
    __m128 v0 = a2->unk00;
    __m128 v1 = _mm_and_ps(a3->unk00, v0);
    __m128 v2 = _mm_andnot_ps(v0, a4->unk00);
    v1 = _mm_or_ps(v1, v2);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v1);

    __m128 v3 = a2->unk10;
    __m128 v4 = _mm_and_ps(a3->unk10, v3);
    v3 = _mm_andnot_ps(v3, a4->unk10);
    v3 = _mm_or_ps(v3, v4);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v3);

    __m128 v5 = a2->unk20;
    __m128 v6 = _mm_and_ps(a3->unk20, v5);
    v5 = _mm_andnot_ps(v5, a4->unk20);
    v5 = _mm_or_ps(v5, v6);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk20), v5);

    __m128 v7 = a2->unk30;
    __m128 v8 = _mm_and_ps(a3->unk30, v7);
    v7 = _mm_andnot_ps(v7, a4->unk30);
    v7 = _mm_or_ps(v7, v8);
    _mm_store_ps(reinterpret_cast<float*>(&self->unk30), v7);
}
}   // namespace ns_hkMxVectorf_4_setSelect

// @f4 0x1401a3350
namespace ns_hkSimdFloat32_setSelect {
// src: Havok hkVector4Comparison
struct hkVector4Comparison_1401a3350
{
    __m128 mask;
};

// src: Havok hkVector4
struct hkVector4_1401a3350
{
    void hkSimdFloat32_setSelect(const hkVector4Comparison_1401a3350& comp, const hkVector4_1401a3350& a, const hkVector4_1401a3350& b); // setSelect
    __m128 quad;
};

void hkVector4_1401a3350::hkSimdFloat32_setSelect(const hkVector4Comparison_1401a3350& comp, const hkVector4_1401a3350& a, const hkVector4_1401a3350& b)
{
    quad = _mm_or_ps(_mm_and_ps(comp.mask, a.quad), _mm_andnot_ps(comp.mask, b.quad));
}
}   // namespace ns_hkSimdFloat32_setSelect

// @f4 0x1401a3370
namespace ns_hkMxSinglef_4_setVector {
void hkMxSinglef_4_setVector(__m128* dst, const __m128* src) {
    *dst = *src;
}
}   // namespace ns_hkMxSinglef_4_setVector
