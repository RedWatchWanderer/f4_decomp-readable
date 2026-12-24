// Functions of gamebryo/corelibs/niparticle/NiPSysTurbulenceFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c7ae20
namespace ns_NiPSysTurbulenceFieldModifier_CopyMembers {
extern "C" void NiPSysFieldModifier_CopyMembers(void* self);

struct Cls {
    uint8_t unk00[0x50];
    float f50;
    float f54;
};

extern "C" void NiPSysTurbulenceFieldModifier_CopyMembers(Cls* self, Cls* dst)
{
    NiPSysFieldModifier_CopyMembers(self);
    float v = self->f50;
    if (v < 0.0001f) {
        dst->f50 = v;
        dst->f54 = 10000.0f;
        return;
    }
    dst->f50 = v;
    dst->f54 = 1.0f / v;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_CopyMembers

// @f4 0x141c7af80
namespace ns_NiPSysTurbulenceFieldModifier_IsEqual {
// NiPSysTurbulenceFieldModifier::IsEqual (vtable slot 31): equal when the base
// field-modifier data matches and both have the same frequency.

struct NiPSysTurbulenceFieldModifier
{
    char pad00[0x50];
    float frequency;  // +0x50
};

bool NiPSysFieldModifier_IsEqual(NiPSysTurbulenceFieldModifier* self, NiPSysTurbulenceFieldModifier* other);

bool NiPSysTurbulenceFieldModifier_IsEqual(NiPSysTurbulenceFieldModifier* self, NiPSysTurbulenceFieldModifier* other)
{
    if (!NiPSysFieldModifier_IsEqual(self, other))
        return false;
    if (other->frequency != self->frequency)
        return false;
    return true;
}
}   // namespace ns_NiPSysTurbulenceFieldModifier_IsEqual

// @f4 0x142af3e30
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysTurbulenceFieldModifier {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysTurbulenceFieldModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysTurbulenceFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysTurbulenceFieldModifier = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysTurbulenceFieldModifier

// @f4 0x142af3e50
namespace ns_init_ISQRT_FACTOR_NiPSysTurbulenceFieldModifier {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysTurbulenceFieldModifier;

void init_ISQRT_FACTOR_NiPSysTurbulenceFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysTurbulenceFieldModifier = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysTurbulenceFieldModifier
