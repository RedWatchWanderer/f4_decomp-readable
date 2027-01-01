// Functions of game/misc/BGSImpactManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "ActorValueOwner.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <math.h>
#include "BSTSingletonImplicit.h"
#include "types/BGSAction.h"

// @f4 0x140d1b490  game/misc/BGSImpactManager.cpp:969
// BGSImpactManager::ApplyActorKnockEffect

class HitData;

struct __declspec(align(16)) NiPoint3A
{
	__forceinline NiPoint3A(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
	__forceinline __m128 GetSquaredDistance(const NiPoint3A& arPoint) const
	{
		__m128 kDelta = _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&arPoint.x));
		kDelta = _mm_mul_ps(kDelta, kDelta);
		__m128 kYZ = _mm_shuffle_ps(kDelta, kDelta, 0x99);
		kDelta = _mm_add_ss(kDelta, kYZ);
		kYZ = _mm_shuffle_ps(kYZ, kYZ, 0x55);
		return _mm_add_ss(kDelta, kYZ);
	}

	float x;
	float y;
	float z;
	float w;
};


enum STAGGER_MAGNITUDE
{
	STAGGER_NONE = 0
};


class Actor
{
public:
	void Stagger(STAGGER_MAGNITUDE aeMagnitude, BGSAction* apAction, const HitData* apHitData);

	char cPad00[0x58];
	ActorValueOwner kActorValueOwner;   // 0x58
	char cPad60[0xd0 - 0x60];
	NiPoint3A data_Location;   // 0xd0
};

class BGSDefaultObjectManager
{
public:
	char cPad[0x218];
	BGSAction* pStaggerAction;   // 0x218
};


class BGSImpactManager
{
public:
	void ApplyActorKnockEffect(Actor* apActor, const NiPoint3& arSourceLocation, float afMagnitude, float afRadiusSqr);
};


class CombatFormulas
{
public:
	static STAGGER_MAGNITUDE CalcStagger(ActorValueOwner* apAttacker, ActorValueOwner* apTarget, int aiStaggerAmount);
};

// src: PC_PDB_2019 0x140d1b490
// The squared distance stays a vector; the radius test reads its low lane with _mm_cvtss_f32, which keeps the stack argument load next to comiss.
void BGSImpactManager::ApplyActorKnockEffect(Actor* apActor, const NiPoint3& arSourceLocation, float afMagnitude, float afRadiusSqr)
{
	const __m128 kDist = apActor->data_Location.GetSquaredDistance(NiPoint3A(arSourceLocation));
	const float fDistSqr = _mm_cvtss_f32(kDist);
	if (_mm_cvtss_f32(kDist) > afRadiusSqr)
		return;
	const float fadjustedMagnitude = (afRadiusSqr - fDistSqr) / afRadiusSqr * afMagnitude;
	if (fadjustedMagnitude == 0.0f)
		return;
	ActorValueOwner* pTarget = apActor ? &apActor->kActorValueOwner : 0;
	BGSAction* pAction = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pStaggerAction;
	apActor->Stagger(CombatFormulas::CalcStagger(0, pTarget, (int)fadjustedMagnitude), pAction, 0);
}

// @f4 0x140d1bd20  game/misc/BGSImpactManager.cpp:178
// The object whose position is being tested.
struct BGSSoundDescriptorForm;

extern "C" {
bool  BGSSoundDescriptorForm_GetIsLoop(BGSSoundDescriptorForm* a1, float* target);
void* BSAudioManager_QInstance();
float* BSAudioManager_GetListenerPosition(void* a1);
float BGSSoundDescriptorForm_GetMaxAudibleDistance(BGSSoundDescriptorForm* a1);
}

// ImpactSoundDistanceTest: tests whether a 3-component position is within an object's tolerance of the current position.
bool ImpactSoundDistanceTest(BGSSoundDescriptorForm* arSound, NiPoint3* arLoc)
{
    bool passes = BGSSoundDescriptorForm_GetIsLoop(arSound, reinterpret_cast<float*>(arLoc));
    if (!passes) {
        float* rlistenLoc = BSAudioManager_GetListenerPosition(BSAudioManager_QInstance());
        float maxDist = BGSSoundDescriptorForm_GetMaxAudibleDistance(arSound);
        passes = (fabsf(arLoc->x - rlistenLoc[0]) < maxDist &&
                  fabsf(arLoc->y - rlistenLoc[1]) < maxDist &&
                  fabsf(arLoc->z - rlistenLoc[2]) < maxDist);
    }
    return passes;
}
