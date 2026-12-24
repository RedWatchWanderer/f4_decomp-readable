// Functions of gamebryo/corelibs/niparticle/NiPSysEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c63020
namespace ns_NiPSysEmitter_IsEqual {
// NiPSysEmitter::IsEqual (vtable slot 31): equal when the base class data matches and
// the speed, declination, planar angle, color, radius and life span values are the same.

struct NiColorA
{
	float r, g, b, a;
};

bool NiColorA_operator_ne(const NiColorA* left, const NiColorA* right);
struct NiPSysEmitter
{
	char pad00[0x34];
	float field34;  // +0x34
	float field38;  // +0x38
	float field3C;  // +0x3C
	float field40;  // +0x40
	float field44;  // +0x44
	float field48;  // +0x48
	NiColorA field4C;  // +0x4C
	float field5C;  // +0x5C
	float field60;  // +0x60
	float field64;  // +0x64
	float field68;  // +0x68
};

bool NiPSysModifier_IsEqual(NiPSysEmitter* self, NiPSysEmitter* other);

bool NiPSysEmitter_IsEqual(NiPSysEmitter* self, NiPSysEmitter* other)
{
	return NiPSysModifier_IsEqual(self, other) && other->field34 == self->field34
		&& other->field38 == self->field38
		&& other->field3C == self->field3C
		&& other->field40 == self->field40
		&& other->field44 == self->field44
		&& other->field48 == self->field48
		&& !NiColorA_operator_ne(&other->field4C, &self->field4C)
		&& other->field5C == self->field5C
		&& other->field60 == self->field60
		&& other->field64 == self->field64
		&& other->field68 == self->field68;
}
}   // namespace ns_NiPSysEmitter_IsEqual

// @f4 0x142af2820
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysEmitter {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysEmitter;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysEmitter()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysEmitter = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysEmitter

// @f4 0x142af2840
namespace ns_init_ISQRT_FACTOR_NiPSysEmitter {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysEmitter;

void init_ISQRT_FACTOR_NiPSysEmitter()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysEmitter = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysEmitter
