// Functions of gamebryo/corelibs/nianimation/NiInterpolator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include <math.h>
#include <float.h>
#include <cmath>

// @f4 0x141c2be10
namespace ns_NiInterpolator_GetActiveTimeRange {
struct RangeOwner {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void unkF0();
    virtual void unkF8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1A0();
    virtual void unk1A8();
    virtual void unk1B0();
    virtual void unk1B8();
    virtual void unk1C0();
    virtual void unk1C8();
    virtual void unk1D0();
    virtual bool unk1d8();
};

void NiInterpolator_GetActiveTimeRange(RangeOwner* owner, float* minValue, float* maxValue, bool clamp)
{
    owner->unk1d8();
    if (clamp)
    {
        if (*minValue < 0.0f || *minValue > *maxValue)
        {
            *minValue = 0.0f;
            *maxValue = 0.0f;
        }
    }
}
}   // namespace ns_NiInterpolator_GetActiveTimeRange

// @f4 0x142af1100
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiInterpolator {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiInterpolator;

void init_ISQRT_ADDITIVE_CONSTANT_NiInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiInterpolator = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiInterpolator

// @f4 0x142af1120
namespace ns_init_ISQRT_FACTOR_NiInterpolator {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiInterpolator;

void init_ISQRT_FACTOR_NiInterpolator()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiInterpolator = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiInterpolator
