// Functions of gamebryo/corelibs/niparticle/NiPSysBoxEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <float.h>
#include <math.h>
#include <cmath>

// @f4 0x141c6cc00
namespace ns_NiPSysBoxEmitter_IsEqual {
// NiPSysBoxEmitter::IsEqual (vtable slot 31): equal when the base class data matches and
// the NiPSysBoxEmitter fields are the same.

struct NiPSysBoxEmitter
{
	char pad00[0x78];
	float field78;  // +0x78
	float field7C;  // +0x7C
	float field80;  // +0x80
};

bool NiPSysVolumeEmitter_IsEqual(NiPSysBoxEmitter* self, NiPSysBoxEmitter* other);

bool NiPSysBoxEmitter_IsEqual(NiPSysBoxEmitter* self, NiPSysBoxEmitter* other)
{
	return NiPSysVolumeEmitter_IsEqual(self, other) && self->field78 == other->field78 && self->field7C == other->field7C && self->field80 == other->field80;
}
}   // namespace ns_NiPSysBoxEmitter_IsEqual

// @f4 0x142af3080
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysBoxEmitter {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysBoxEmitter;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysBoxEmitter()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysBoxEmitter = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysBoxEmitter

// @f4 0x142af30a0
namespace ns_init_ISQRT_FACTOR_NiPSysBoxEmitter {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysBoxEmitter;

void init_ISQRT_FACTOR_NiPSysBoxEmitter()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysBoxEmitter = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysBoxEmitter
