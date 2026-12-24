// Functions of gamebryo/corelibs/niparticle/NiPSysDragModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <cmath>
#include <math.h>

// @f4 0x141c6f230
namespace ns_NiPSysDragModifier_IsEqual {
// NiPSysDragModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the drag object, drag axis, percentage, range and falloff are the same.

struct NiPSysDragModifier
{
	char pad00[0x30];
	NiObject* field30;  // +0x30
	float field38;  // +0x38
	float field3C;  // +0x3C
	float field40;  // +0x40
	float field44;  // +0x44
	float field48;  // +0x48
	float field4C;  // +0x4C
};

bool NiPSysModifier_IsEqual(NiPSysDragModifier* self, NiPSysDragModifier* other);

bool NiPSysDragModifier_IsEqual(NiPSysDragModifier* self, NiPSysDragModifier* other)
{
	return NiPSysModifier_IsEqual(self, other) && !(self->field30 && !other->field30 || !self->field30 && other->field30) && (!self->field30 || !other->field30 || self->field30->IsEqual(other->field30))
		&& other->field38 == self->field38
		&& other->field3C == self->field3C
		&& other->field40 == self->field40
		&& other->field44 == self->field44
		&& other->field48 == self->field48
		&& other->field4C == self->field4C;
}
}   // namespace ns_NiPSysDragModifier_IsEqual

// @f4 0x142af3240
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysDragModifier {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysDragModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysDragModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysDragModifier = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysDragModifier

// @f4 0x142af3260
namespace ns_init_ISQRT_FACTOR_NiPSysDragModifier {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysDragModifier;

void init_ISQRT_FACTOR_NiPSysDragModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysDragModifier = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysDragModifier
