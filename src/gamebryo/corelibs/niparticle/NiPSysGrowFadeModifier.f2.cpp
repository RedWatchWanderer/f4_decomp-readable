// Functions of gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include <xmmintrin.h>
#include <cmath>

// @f4 0x141c73bd0  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.cpp:158
// NiPSysGrowFadeModifier::IsEqual (vtable slot 31): equal when the base
// modifier data matches and the grow/fade times and generations are the same.

struct NiPSysGrowFadeModifier
{
	char pad00[0x30];
	float m_fGrowTime;           // +0x30
	uint16_t m_usGrowGeneration;  // +0x34
	char pad36[2];
	float m_fFadeTime;           // +0x38
	uint16_t m_usFadeGeneration;  // +0x3C
	char pad3E[2];
	float m_fBaseScale;          // +0x40
};

bool NiPSysModifier_IsEqual(NiPSysGrowFadeModifier* self, NiPSysGrowFadeModifier* other);

bool NiPSysGrowFadeModifier_IsEqual(NiPSysGrowFadeModifier* self, NiPSysGrowFadeModifier* pkObject)
{
	return NiPSysModifier_IsEqual(self, pkObject) && self->m_fGrowTime == pkObject->m_fGrowTime && self->m_usGrowGeneration == pkObject->m_usGrowGeneration && self->m_fFadeTime == pkObject->m_fFadeTime && self->m_fBaseScale == pkObject->m_fBaseScale && self->m_usFadeGeneration == pkObject->m_usFadeGeneration;
}

// @f4 0x141c73d90  gamebryo/corelibs/niparticle/NiPSysGrowFadeModifier.cpp:49
// Reference: FNV nipsysgrowfademodifier.cpp; target data layout and result adapted.
extern const float NiPSysModifier_ms_fEpsilon;
struct NiParticleInfo {float m_kVelocity_x,m_kVelocity_y,m_kVelocity_z,m_fAge,m_fLifeSpan,m_fLastUpdate;unsigned short m_usGeneration,m_usCode;unsigned int field1c;};
struct NiPSysData {
unsigned int field0;
unsigned int field4;
unsigned int m_uiRefCount;
unsigned int fieldc;
unsigned int field10;
unsigned short m_usActive,field16;
unsigned int field18;
unsigned int field1c;
unsigned int m_kBound_m_kCenter_x;
unsigned int m_kBound_m_kCenter_y;
unsigned int m_kBound_m_kCenter_z;
unsigned int m_kBound_m_fRadius;
unsigned int field30;
unsigned int field34;
unsigned int field38;
unsigned int field3c;
unsigned int field40;
unsigned int field44;
unsigned int field48;
unsigned int field4c;
float* m_pfSizes;
unsigned int field58;
unsigned int field5c;
unsigned int field60;
unsigned int field64;
unsigned int field68;
unsigned int field6c;
unsigned int field70;
unsigned int field74;
unsigned int m_uiSubTextureOffsetCount;
unsigned int fAspectRatio;
unsigned int fSpeedToAspectAspect2;
unsigned int fSpeedToAspectSpeed1;
unsigned int fSpeedToAspectSpeed2;
unsigned int field8c;
NiParticleInfo* m_pkParticleInfo;};
struct Modifier {
unsigned int field0;
unsigned int field4;
unsigned int field8;
unsigned int fieldc;
unsigned int m_numElementsToReadInOtherBlocks;
unsigned int m_numElementsToReadInThisBlock;
unsigned int field18;
unsigned int field1c;
unsigned int field20;
unsigned int field24;
unsigned int field28;
unsigned int field2c;
float m_fGrowthTime;unsigned short m_usGrowGenerationLimit,field36;float m_fFadeDuration;unsigned short m_usFadeGenerationLimit,field3e;float m_fInitialScale;bool NiPSysGrowFadeModifier_Update(unsigned int,NiPSysData*);};
bool Modifier::NiPSysGrowFadeModifier_Update(unsigned int, NiPSysData* pkData)

{

    float finvBaseScale = 1.0f - m_fInitialScale;

    for (unsigned short i = 0; i < pkData->m_usActive; ++i)

    {

        const NiParticleInfo& particle = pkData->m_pkParticleInfo[i];

        float fGrow = 1.0f;

        if (particle.m_usGeneration == m_usGrowGenerationLimit && particle.m_fAge < m_fGrowthTime && m_fGrowthTime != 0.0f)

        {

            fGrow = particle.m_fAge / m_fGrowthTime;

        }

        float fFade = 1.0f;

        float remaining = particle.m_fLifeSpan - particle.m_fAge;

        if (particle.m_usGeneration == m_usFadeGenerationLimit && remaining < m_fFadeDuration && m_fFadeDuration != 0.0f)

        {

            fFade = remaining / m_fFadeDuration;

        }

        float ratio = fFade > fGrow ? fGrow : fFade;

        float scale = ratio * finvBaseScale + m_fInitialScale;

        if (scale < NiPSysModifier_ms_fEpsilon)

        {

            scale = NiPSysModifier_ms_fEpsilon;

        }

        pkData->m_pfSizes[i] = scale;

    }

    return true;
}

// @f4 0x142af3810  gamebryo/corelibs/nimain/NiQuaternion.inl:220
extern float ISQRT_ADDITIVE_CONSTANT_NiPSysGrowFadeModifier;

// Stores the factor globals' ratio, scaled by the square root of the first.
void init_ISQRT_ADDITIVE_CONSTANT_NiPSysGrowFadeModifier()
{
    float divisor = 0.959066f;
    float factor = 1.000311f;
    ISQRT_ADDITIVE_CONSTANT_NiPSysGrowFadeModifier = factor / sqrtf(divisor);
}

// @f4 0x142af3830  gamebryo/corelibs/nimain/NiQuaternion.inl:222
extern "C" float ISQRT_FACTOR_NiPSysGrowFadeModifier;

void init_ISQRT_FACTOR_NiPSysGrowFadeModifier()
{
    float val1 = 0.959066f;
    float val2 = -0.5f;
    float val3 = 1.000311f;

    float sqrt_val = std::sqrt(val1);
    float product = sqrt_val * val1;
    float result = (val2 / product) * val3;

    ISQRT_FACTOR_NiPSysGrowFadeModifier = result;
}
