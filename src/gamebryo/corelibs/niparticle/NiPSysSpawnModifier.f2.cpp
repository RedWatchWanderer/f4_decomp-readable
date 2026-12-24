// Functions of gamebryo/corelibs/niparticle/NiPSysSpawnModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiObject.h"
#include <xmmintrin.h>

// @f4 0x141c790b0
namespace ns_NiPSysSpawnModifier_IsEqual {
// NiPSysSpawnModifier::IsEqual (vtable slot 31): equal when the base class data matches and
// the spawn counts, ratios, speed and direction chaos values are the same.

struct NiPSysSpawnModifier
{
	char pad00[0x30];
	uint16_t field30;  // +0x30
	char pad32[0x2];
	float field34;  // +0x34
	uint16_t field38;  // +0x38
	uint16_t field3A;  // +0x3A
	float field3C;  // +0x3C
	float field40;  // +0x40
	float field44;  // +0x44
	float field48;  // +0x48
};

bool NiPSysModifier_IsEqual(NiPSysSpawnModifier* self, NiPSysSpawnModifier* other);

bool NiPSysSpawnModifier_IsEqual(NiPSysSpawnModifier* self, NiPSysSpawnModifier* other)
{
	return NiPSysModifier_IsEqual(self, other) && other->field30 == self->field30
		&& other->field34 == self->field34
		&& other->field38 == self->field38
		&& other->field3A == self->field3A
		&& other->field3C == self->field3C
		&& other->field40 == self->field40
		&& other->field44 == self->field44
		&& other->field48 == self->field48;
}
}   // namespace ns_NiPSysSpawnModifier_IsEqual

// @f4 0x141c792d0
namespace ns_NiPSysSpawnModifier_SpawnParticles {
extern "C" float NiParticles_fGlobalEmissionScaleS; // NiParticles::fGlobalEmissionScaleS  // src: PDB 1.10.155
extern "C" float BSRandom_Float0To1(); // BSRandom::Float0To1  // src: PDB 1.10.155

struct ModelData
{
    char pad[0x90];
    void* m_pObject;
};

struct OldPSystem
{
    char pad[0x160];
    ModelData* m_spModelData;
};

struct SpawnEntry
{
    char pad[0x18];
    unsigned short m_usGeneration;
    char pad2[0x6];
};

struct NiPSysSpawnModifier
{
    char pad[0x30];
    unsigned short m_usNumSpawnGenerations; // src: PDB 1.10.155
    float m_fPercentageSpawned;            // src: PDB 1.10.155

    void SpawnParticles(float fCurrentTime, float fSpawnTime, unsigned short usOldIndex, OldPSystem* pkOldPSystem);
};

// NiPSysSpawnModifier::SpawnParticles  // src: PDB 1.10.155
void NiPSysSpawnModifier::SpawnParticles(float fCurrentTime, float fSpawnTime, unsigned short usOldIndex, OldPSystem* pkOldPSystem)
{
    OldPSystem* system = pkOldPSystem;
    unsigned short index = usOldIndex;
    void* modelDataPtr = system->m_spModelData;
    unsigned short numGenerations = m_usNumSpawnGenerations;
    SpawnEntry* entries = (SpawnEntry*)((ModelData*)modelDataPtr)->m_pObject;

    if (entries[index].m_usGeneration < numGenerations)
    {
        float randomValue = BSRandom_Float0To1();
        if (randomValue <= NiParticles_fGlobalEmissionScaleS * m_fPercentageSpawned)
            BSRandom_Float0To1();
    }
}
}   // namespace ns_NiPSysSpawnModifier_SpawnParticles
