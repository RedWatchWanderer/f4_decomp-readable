// Functions of gamebryo/corelibs/nianimation/NiLookAtInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cmath>
#include <math.h>

// @f4 0x141c3f3a0
namespace ns_NiLookAtInterpolator_GetActiveTimeRangeImpl {
struct BoundObject {
    virtual void unk00();
    virtual void DeleteThis();

    long refCount;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    BoundObject* bounds[3];
};

static inline float MinValue(float first, float second)
{
    return second < first ? second : first;
}

void NiInterpolator_GetActiveTimeRange(BoundObject* bound, float* minimum, float* maximum, uint32_t flags);

void NiLookAtInterpolator_GetActiveTimeRangeImpl(Owner* owner, float* minimum, float* maximum)
{
    *minimum = 3.402823466e38f;
    *maximum = -3.402823466e38f;

    BoundObject** current = owner->bounds;
    BoundObject** end = current + 3;

    while (current != end) {
        BoundObject* bound = *current;
        if (bound) {
            _InterlockedIncrement(&bound->refCount);

            float localMin = 0.0f;
            float localMax = 0.0f;
            NiInterpolator_GetActiveTimeRange(bound, &localMin, &localMax, 0);

            *minimum = MinValue(*minimum, localMin);
            *maximum = localMax > *maximum ? localMax : *maximum;

            long count0 = _InterlockedDecrement(&bound->refCount);
            if (count0 == 0)
                bound->DeleteThis();
        }
        ++current;
    }
}
}   // namespace ns_NiLookAtInterpolator_GetActiveTimeRangeImpl

// @f4 0x142af1a60
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiLookAtInterpolator {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiLookAtInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiLookAtInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiLookAtInterpolator = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiLookAtInterpolator

// @f4 0x142af1a80
namespace ns_init_ISQRT_FACTOR_NiLookAtInterpolator {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiLookAtInterpolator;

void init_ISQRT_FACTOR_NiLookAtInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiLookAtInterpolator = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiLookAtInterpolator
