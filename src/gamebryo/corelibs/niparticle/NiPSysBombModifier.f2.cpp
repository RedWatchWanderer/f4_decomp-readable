// Functions of gamebryo/corelibs/niparticle/NiPSysBombModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <cmath>
#include <math.h>

// @f4 0x141c6a9c0
namespace ns_NiPSysBombModifier_IsEqual {
// NiPSysBombModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the bomb object, axis, decay, strength and decay/symmetry types are the same.

struct NiPSysBombModifier
{
	char pad00[0x30];
	NiObject* field30;  // +0x30
	float field38;  // +0x38
	float field3C;  // +0x3C
	float field40;  // +0x40
	float field44;  // +0x44
	float field48;  // +0x48
	uint32_t field4C;  // +0x4C
	uint32_t field50;  // +0x50
};

bool NiPSysModifier_IsEqual(NiPSysBombModifier* self, NiPSysBombModifier* other);

bool NiPSysBombModifier_IsEqual(NiPSysBombModifier* self, NiPSysBombModifier* other)
{
	return NiPSysModifier_IsEqual(self, other) && !(self->field30 && !other->field30 || !self->field30 && other->field30) && (!self->field30 || !other->field30 || self->field30->IsEqual(other->field30))
		&& self->field38 == other->field38
		&& self->field3C == other->field3C
		&& self->field40 == other->field40
		&& self->field44 == other->field44
		&& self->field48 == other->field48
		&& self->field4C == other->field4C
		&& self->field50 == other->field50;
}
}   // namespace ns_NiPSysBombModifier_IsEqual

// @f4 0x142af2fa0
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysBombModifier {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysBombModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysBombModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysBombModifier = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysBombModifier

// @f4 0x142af2fc0
namespace ns_init_ISQRT_FACTOR_NiPSysBombModifier {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysBombModifier;

void init_ISQRT_FACTOR_NiPSysBombModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysBombModifier = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysBombModifier
