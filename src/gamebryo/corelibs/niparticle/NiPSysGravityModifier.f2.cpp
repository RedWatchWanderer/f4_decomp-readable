// Functions of gamebryo/corelibs/niparticle/NiPSysGravityModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <cmath>
#include <math.h>

// @f4 0x141c5f270
namespace ns_NiPSysGravityModifier_IsEqual {
// NiPSysGravityModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the gravity object, axis, decay, strength, force type, turbulence and world-aligned flag are the same.

struct NiPSysGravityModifier
{
	char pad00[0x30];
	NiObject* field30;  // +0x30
	float field38;  // +0x38
	float field3C;  // +0x3C
	float field40;  // +0x40
	float field44;  // +0x44
	float field48;  // +0x48
	uint32_t field4C;  // +0x4C
	float field50;  // +0x50
	float field54;  // +0x54
	bool field58;  // +0x58
};

bool NiPSysModifier_IsEqual(NiPSysGravityModifier* self, NiPSysGravityModifier* other);

bool NiPSysGravityModifier_IsEqual(NiPSysGravityModifier* self, NiPSysGravityModifier* other)
{
	if (!(NiPSysModifier_IsEqual(self, other) && !(self->field30 && !other->field30 || !self->field30 && other->field30) && (!self->field30 || !other->field30 || self->field30->IsEqual(other->field30))
		&& other->field38 == self->field38
		&& other->field3C == self->field3C
		&& other->field40 == self->field40
		&& other->field44 == self->field44
		&& other->field48 == self->field48
		&& other->field4C == self->field4C
		&& other->field50 == self->field50
		&& other->field54 == self->field54))
		return false;
	if (other->field58 != self->field58)
		return false;
	return true;
}
}   // namespace ns_NiPSysGravityModifier_IsEqual

// @f4 0x142af2570
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysGravityModifier {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysGravityModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysGravityModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysGravityModifier = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysGravityModifier

// @f4 0x142af2590
namespace ns_init_ISQRT_FACTOR_NiPSysGravityModifier {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysGravityModifier;

void init_ISQRT_FACTOR_NiPSysGravityModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysGravityModifier = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysGravityModifier
