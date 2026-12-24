// Functions of gamebryo/corelibs/niparticle/NiPSysFieldModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <cmath>

// @f4 0x141c80520
namespace ns_NiPSysFieldModifier_IsEqual {
// NiPSysFieldModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the field object, magnitude, attenuation, max-distance flag and max distance are the same.

struct NiPSysFieldModifier
{
	char pad00[0x30];
	NiObject* field30;  // +0x30
	float field38;  // +0x38
	float field3C;  // +0x3C
	bool field40;  // +0x40
	char pad41[0x3];
	float field44;  // +0x44
};

bool NiPSysModifier_IsEqual(NiPSysFieldModifier* self, NiPSysFieldModifier* other);

bool NiPSysFieldModifier_IsEqual(NiPSysFieldModifier* self, NiPSysFieldModifier* other)
{
	return NiPSysModifier_IsEqual(self, other) && !(self->field30 && !other->field30 || !self->field30 && other->field30) && (!self->field30 || !other->field30 || self->field30->IsEqual(other->field30))
		&& other->field38 == self->field38
		&& other->field3C == self->field3C
		&& other->field40 == self->field40
		&& other->field44 == self->field44;
}
}   // namespace ns_NiPSysFieldModifier_IsEqual

// @f4 0x142af4100
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysFieldModifier {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysFieldModifier;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysFieldModifier = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysFieldModifier

// @f4 0x142af4120
namespace ns_init_ISQRT_FACTOR_NiPSysFieldModifier {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysFieldModifier;

void init_ISQRT_FACTOR_NiPSysFieldModifier()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysFieldModifier = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysFieldModifier
