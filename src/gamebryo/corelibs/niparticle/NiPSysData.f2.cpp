// Functions of gamebryo/corelibs/niparticle/NiPSysData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>
#include <math.h>
#include "types/NiParticleInfo.h"

// @f4 0x141c63fc0  gamebryo/corelibs/niparticle/NiPSysData.cpp:354
// NiPSysData::IsEqual (vtable slot 31): equal when the base particles data
// matches, both have or lack rotation speeds, every particle info (and
// rotation speed) is equal, and the max-added and added counts are the same.


bool NiParticleInfo_IsEqual(NiParticleInfo* info, NiParticleInfo* other);

struct NiPSysData
{
	char pad00[0x14];
	uint16_t m_usActive;            // +0x14
	char pad16[0x90 - 0x16];
	NiParticleInfo* m_pkParticleInfo;    // +0x90
	float* m_pfRotationSpeeds;           // +0x98
	uint16_t m_usNumAddedParticles;               // +0xA0
	uint16_t m_usAddedParticlesBase;               // +0xA2
};

bool NiParticlesData_IsEqual(NiPSysData* self, NiPSysData* other);

bool NiPSysData_IsEqual(NiPSysData* self, NiPSysData* pkObject)
{
	if (!NiParticlesData_IsEqual(self, pkObject))
		return false;
	if (self->m_pfRotationSpeeds && !pkObject->m_pfRotationSpeeds || !self->m_pfRotationSpeeds && pkObject->m_pfRotationSpeeds)
		return false;
	for (uint16_t us = 0; us < self->m_usActive; ++us) {
		if (!NiParticleInfo_IsEqual(&self->m_pkParticleInfo[us], &pkObject->m_pkParticleInfo[us]))
			return false;
		if (self->m_pfRotationSpeeds && self->m_pfRotationSpeeds[us] != pkObject->m_pfRotationSpeeds[us])
			return false;
	}
	if (self->m_usNumAddedParticles != pkObject->m_usNumAddedParticles || self->m_usAddedParticlesBase != pkObject->m_usAddedParticlesBase)
		return false;
	return true;
}

// @f4 0x142af2ad0  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern "C" float ISQRT_ADDITIVE_CONSTANT_NiPSysData;

void init_ISQRT_ADDITIVE_CONSTANT_NiPSysData()
{
    float val1 = 0.959066f;
    float val2 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float result = val2 / sqrt_val;

    ISQRT_ADDITIVE_CONSTANT_NiPSysData = result;
}

// @f4 0x142af2af0  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_NiPSysData;

void init_ISQRT_FACTOR_NiPSysData()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysData = result;
}
