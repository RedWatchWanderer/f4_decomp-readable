// Functions of gamebryo/corelibs/niparticle/NiPSysData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>

// @f4 0x141c63fc0
namespace ns_NiPSysData_IsEqual {
// NiPSysData::IsEqual (vtable slot 31): equal when the base particles data
// matches, both have or lack rotation speeds, every particle info (and
// rotation speed) is equal, and the max-added and added counts are the same.

struct NiParticleInfo
{
	char data[0x20];
};

bool NiParticleInfo_IsEqual(NiParticleInfo* info, NiParticleInfo* other);

struct NiPSysData
{
	char pad00[0x14];
	uint16_t vertexCount;            // +0x14
	char pad16[0x90 - 0x16];
	NiParticleInfo* particleInfo;    // +0x90
	float* rotationSpeeds;           // +0x98
	uint16_t maxAdded;               // +0xA0
	uint16_t numAdded;               // +0xA2
};

bool NiParticlesData_IsEqual(NiPSysData* self, NiPSysData* other);

bool NiPSysData_IsEqual(NiPSysData* self, NiPSysData* other)
{
	if (!NiParticlesData_IsEqual(self, other))
		return false;
	if (self->rotationSpeeds && !other->rotationSpeeds || !self->rotationSpeeds && other->rotationSpeeds)
		return false;
	for (uint16_t i = 0; i < self->vertexCount; ++i) {
		if (!NiParticleInfo_IsEqual(&self->particleInfo[i], &other->particleInfo[i]))
			return false;
		if (self->rotationSpeeds && self->rotationSpeeds[i] != other->rotationSpeeds[i])
			return false;
	}
	if (self->maxAdded != other->maxAdded || self->numAdded != other->numAdded)
		return false;
	return true;
}
}   // namespace ns_NiPSysData_IsEqual

// @f4 0x142af2ad0
namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysData {
extern "C" float real_3f758559;
extern "C" float real_3f800a31;
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysData;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysData()
{
    float val1 = real_3f758559;
    float val2 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysData = result;
}
}   // namespace ns_init_ISQRT_ADDITIVE_CONSTANT_NiPSysData

// @f4 0x142af2af0
namespace ns_init_ISQRT_FACTOR_NiPSysData {
extern "C" float real_3f758559;
extern "C" float real_bf000000;
extern "C" float real_3f800a31;
extern "C" float ISQRT_FACTOR_NiPSysData;

void init_ISQRT_FACTOR_NiPSysData()
{
    float val1 = real_3f758559;
    float val2 = real_bf000000;
    float val3 = real_3f800a31;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysData = result;
}
}   // namespace ns_init_ISQRT_FACTOR_NiPSysData
