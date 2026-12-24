// Functions of gamebryo/corelibs/niparticle/NiPSysMeshEmitter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <cmath>
#include <math.h>

// @f4 0x141c58cc0
namespace ns_NiPSysMeshEmitter_IsEqual {
// NiPSysMeshEmitter::IsEqual (vtable slot 31): equal when the base emitter
// data matches, both hold equal emitter meshes, and the velocity type,
// emission type and emission axis are the same.
struct NiPSysMeshEmitter
{
	char pad00[0xB8];
	NiObject** meshes;        // +0xB8
	uint16_t meshCapacity;    // +0xC0
	uint16_t meshCount;       // +0xC2
	char padC4[0xE0 - 0xC4];
	uint32_t velocityType;    // +0xE0
	uint32_t emissionType;    // +0xE4
	char padE8[8];
	float axisX;              // +0xF0
	float axisY;              // +0xF4
	float axisZ;              // +0xF8
};

bool NiPSysEmitter_IsEqual(NiPSysMeshEmitter* self, NiPSysMeshEmitter* other);

bool NiPSysMeshEmitter_IsEqual(NiPSysMeshEmitter* self, NiPSysMeshEmitter* other)
{
	if (!NiPSysEmitter_IsEqual(self, other))
		return false;
	unsigned int count = self->meshCount;
	if (count != other->meshCount)
		return false;
	for (unsigned int i = 0; i < count; ++i) {
		NiObject* mine = self->meshes[i];
		NiObject* theirs = other->meshes[i];
		if (mine) {
			if (!theirs || !mine->IsEqual(theirs))
				return false;
		} else if (theirs)
			return false;
	}
	if (self->velocityType != other->velocityType)
		return false;
	if (self->emissionType != other->emissionType)
		return false;
	if (self->axisX != other->axisX || self->axisY != other->axisY || self->axisZ != other->axisZ)
		return false;
	return true;
}
}   // namespace ns_NiPSysMeshEmitter_IsEqual

// @f4 0x142af2420
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysMeshEmitter {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysMeshEmitter;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysMeshEmitter()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysMeshEmitter = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysMeshEmitter

// @f4 0x142af2440
namespace ns_init_ISQRT_FACTOR_NiPSysMeshEmitter {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysMeshEmitter;

void init_ISQRT_FACTOR_NiPSysMeshEmitter()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysMeshEmitter = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysMeshEmitter
