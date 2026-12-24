// Functions of Havok/physics/physics/collide/narrowphase/hknpCollidePipeline in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1418f2370
namespace ns_hkMath_quadReciprocalSquareRoot_hknpCollidePipeline {
struct Vector4
{
    __m128 value;
};

// Reciprocal square root of four values with one Newton-Raphson refinement step.
__m128 hkMath_quadReciprocalSquareRoot_hknpCollidePipeline(const Vector4* vector)
{
    const __m128 estimate = _mm_rsqrt_ps(vector->value);
    const __m128 squared = _mm_mul_ps(_mm_mul_ps(vector->value, estimate), estimate);
    const __m128 residual = _mm_sub_ps(_mm_set1_ps(3.0f), squared);
    return _mm_mul_ps(residual, _mm_mul_ps(_mm_set1_ps(0.5f), estimate));
}
}   // namespace ns_hkMath_quadReciprocalSquareRoot_hknpCollidePipeline

// @f4 0x1418f23a0
namespace ns_hkMath_prefetch128_hknpCollidePipeline {
void hkMath_prefetch128_hknpCollidePipeline(const void* p)
{
    _mm_prefetch((const char*)p, _MM_HINT_NTA);
}
}   // namespace ns_hkMath_prefetch128_hknpCollidePipeline

// @f4 0x1418f23b0
namespace ns_hkMath_min2_int_int_hknpCollidePipeline {
int hkMath_min2_int_int_hknpCollidePipeline(int apArg1, int apArg2)
{
    return (apArg1 < apArg2 ? apArg1 : apArg2);
}
}   // namespace ns_hkMath_min2_int_int_hknpCollidePipeline

// @f4 0x1418f3330
namespace ns_hknpCvxCvxCdDetector_buildJacobians {
typedef void (*Callback6V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
typedef void (*Callback9V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpCvxCvxCdDetector_buildJacobians(int64_t argument1,int64_t argument2,uint64_t *argument3,uint64_t *argument4, int64_t argument5,int argument6,uint64_t argument7,uint64_t argument8)
{
  int64_t *value1;
  int64_t value2;
  int64_t value3;

  value1 = *(int64_t **)(*(int64_t *)(argument1 + 0x30) + 0x568);
  ((Callback6V)(*(uint64_t *)(*value1 + 0x58)))((uint64_t)(value1), (uint64_t)(argument8), (uint64_t)(argument3[2]), (uint64_t)(*argument3), (uint64_t)(argument4[2]), (uint64_t)(*argument4));
  value3 = 0;
  do {
    value2 = *value1;
    argument4[4] = *(uint64_t *)(argument5 + 0x98);
    ((Callback9V)(*(uint64_t *)(value2 + 0x68)))((uint64_t)(value1), (uint64_t)(argument8), (uint64_t)(0), (uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x18)), (uint64_t)(argument7), (uint64_t)(argument5), (uint64_t)(argument3), (uint64_t)(argument4));
    value3 = value3 + 1;
    argument5 = argument5 + 0x100;
  } while (value3 < argument6);
  return;
}
}   // namespace ns_hknpCvxCvxCdDetector_buildJacobians

// @f4 0x1418f3480
namespace ns_hkBlockStreamBase_RandomAccessConsumer_dtor {
struct PointerHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* pointer;
};

void hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(PointerHolder* holder);

void hkBlockStreamBase_RandomAccessConsumer_dtor(PointerHolder* holder)
{
    if (holder->pointer != 0) {
        hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(holder);
        holder->pointer = 0;
    } else {
        holder->pointer = 0;
    }
}
}   // namespace ns_hkBlockStreamBase_RandomAccessConsumer_dtor

// @f4 0x1418f34c0
namespace ns_hknpJacobianConsumer_dtor {
struct PointerHolder;

struct LocalPointerHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* pointer;
};
void hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock(PointerHolder*);

void hknpJacobianConsumer_dtor(LocalPointerHolder* holder)
{
    if (holder->pointer != 0) {
        hkBlockStreamBase_RandomAccessConsumer_consumeCurrentBlock((PointerHolder*)holder);
        holder->pointer = 0;
    } else {
        holder->pointer = 0;
    }
}
}   // namespace ns_hknpJacobianConsumer_dtor

// @f4 0x1418f3d10
namespace ns_hknpCollidePipeline_exportActivePair {
// src: PC_PDB_2019 0x1418f3d10 (declaration types; members are read and written at byte offsets)

uint8_t* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(uint8_t*);

void hknpCollidePipeline_exportActivePair(uint64_t a0, uint64_t a1, uint8_t* a2)
{
    uint8_t* v0;
    uint8_t t0;
    uint8_t t1;
    uint8_t* r2;
    uint32_t t3;
    t0 = *(uint8_t*)((uint8_t*)(uint8_t*)a0 + 0x3e);
    t1 = *(uint8_t*)((uint8_t*)(uint8_t*)a1 + 0x3e);
    if (((int32_t)((uint32_t)*(int32_t*)(a2 + 0x10) + 0xc) <= 0xfe0)) {
        v0 = (uint8_t*)((*(uint64_t*)(a2 + 0x8) + (uint64_t)0x20) + (uint64_t)(int64_t)*(int32_t*)(a2 + 0x10));
    } else {
        r2 = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(a2);
        v0 = r2;
    }
    t3 = *(uint32_t*)((uint8_t*)(uint8_t*)a0 + 0x2c);
    *(uint32_t*)(a2 + 0x10) = (*(uint32_t*)(a2 + 0x10) + 0xc);
    *(uint32_t*)(a2 + 0x14) = (*(uint32_t*)(a2 + 0x14) + 1);
    *(uint8_t*)(v0 + 0x8) = (uint8_t)t0;
    *(uint8_t*)(v0 + 0x9) = (uint8_t)t1;
    ((uint32_t*)(v0))[0] = t3;
    *(uint32_t*)(v0 + 0x4) = *(uint32_t*)((uint8_t*)(uint8_t*)a1 + 0x2c);
}
}   // namespace ns_hknpCollidePipeline_exportActivePair
