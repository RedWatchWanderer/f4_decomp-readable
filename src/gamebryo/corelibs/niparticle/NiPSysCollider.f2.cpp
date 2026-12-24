// Functions of gamebryo/corelibs/niparticle/NiPSysCollider in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <cmath>

// @f4 0x141c80f20
namespace ns_NiPSysCollider_IsEqual {
// NiPSysCollider::IsEqual (vtable slot 31): equal when the base class data matches and
// the bounce, spawn/die flags, spawn modifier, both colliders in the chain and the collider object match.

struct NiPSysCollider
{
	char pad00[0x10];
	float field10;  // +0x10
	bool field14;  // +0x14
	bool field15;  // +0x15
	char pad16[0x2];
	NiObject* field18;  // +0x18
	char pad20[0x10];
	NiObject* field30;  // +0x30
	NiObject* field38;  // +0x38
};

bool NiObject_IsEqual(NiPSysCollider* self, NiPSysCollider* other);

bool NiPSysCollider_IsEqual(NiPSysCollider* self, NiPSysCollider* other)
{
	return NiObject_IsEqual(self, other) && self->field10 == other->field10
		&& self->field14 == other->field14
		&& self->field15 == other->field15
		&& !(self->field18 && !other->field18 || !self->field18 && other->field18) && (!self->field18 || !other->field18 || self->field18->IsEqual(other->field18))
		&& !(self->field30 && !other->field30 || !self->field30 && other->field30)
		&& !(self->field38 && !other->field38 || !self->field38 && other->field38) && (!self->field38 || !other->field38 || self->field38->IsEqual(other->field38));
}
}   // namespace ns_NiPSysCollider_IsEqual

// @f4 0x142af41e0
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysCollider {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysCollider;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysCollider()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysCollider = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysCollider

// @f4 0x142af4200
namespace ns_init_ISQRT_FACTOR_NiPSysCollider {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysCollider;

void init_ISQRT_FACTOR_NiPSysCollider()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysCollider = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysCollider
