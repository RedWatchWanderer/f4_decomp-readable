// Functions of gamebryo/corelibs/niparticle/NiPSysCylinderEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c623b0
namespace ns_NiPSysCylinderEmitter_IsEqual {
// NiPSysCylinderEmitter::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysCylinderEmitter fields are the same.

struct NiPSysCylinderEmitter
{
	char pad00[0x78];
	float field78;  // +0x78
	float field7C;  // +0x7C
};

bool NiPSysVolumeEmitter_IsEqual(NiPSysCylinderEmitter* self, NiPSysCylinderEmitter* other);

bool NiPSysCylinderEmitter_IsEqual(NiPSysCylinderEmitter* self, NiPSysCylinderEmitter* other)
{
	return NiPSysVolumeEmitter_IsEqual(self, other) && self->field78 == other->field78 && self->field7C == other->field7C;
}
}   // namespace ns_NiPSysCylinderEmitter_IsEqual

// @f4 0x142af2740
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysCylinderEmitter {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysCylinderEmitter;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysCylinderEmitter()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysCylinderEmitter = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysCylinderEmitter

// @f4 0x142af2760
namespace ns_init_ISQRT_FACTOR_NiPSysCylinderEmitter {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysCylinderEmitter;

void init_ISQRT_FACTOR_NiPSysCylinderEmitter()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysCylinderEmitter = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysCylinderEmitter
