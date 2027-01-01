// Functions of game/interface/hud/HUDDirectionalHitIndicatorDataModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"
#include "Actor.h"

// @f4 0x140a27820  game/interface/hud/HUDDirectionalHitIndicatorDataModel.cpp:87
// addr: 0x140a27820
// src: reasoned name (PC_PDB_2019 0x140a27820, hit indicator lambda)



struct HUDDirectionalHitIndicatorData
{
    uint64_t TimeHitOccurred;
    float AngleToPlayer;
    float CalculatedAlpha;
};

struct ActorPtr
{
    Actor* m_pObject;
};

struct HitIndicatorLambda
{
    const NiPoint3* playerLocation;
    const float* playerTheta;
};

const NiPoint3& Actor_GetLocationOnActor(const Actor* actor);

extern uint64_t appTimer_uiLastTime;
extern unsigned int uDirectionalHitIndicatorLifespan_uValue_str;

void HUDDirectionalHitIndicatorDataModel_lambda_932a4241_operator_call(HitIndicatorLambda* self, HUDDirectionalHitIndicatorData* arHit, ActorPtr* arspActor)
{
    float ratio = (float)(appTimer_uiLastTime - arHit->TimeHitOccurred) / (float)uDirectionalHitIndicatorLifespan_uValue_str;
    float alpha;
    if (!(ratio >= 0.5f)) {
        alpha = 100.0f;
    } else {
        float t = ratio - 0.5f;
        alpha = (1.0f - t * t * 4.0f) * 100.0f;
    }
    arHit->CalculatedAlpha = alpha;

    const NiPoint3* origin = self->playerLocation;
    const NiPoint3& loc = Actor_GetLocationOnActor(arspActor->m_pObject);
    float dx = loc.x - origin->x;
    float dy = loc.y - origin->y;
    float dz = loc.z - origin->z;
    float distSquared = dx * dx + dy * dy + dz * dz;
    float angle = distSquared == 0.0f ? 0.0f : -atan2f(dy, dx) - *self->playerTheta;
    arHit->AngleToPlayer = angle;
}

// @f4 0x140a27b70  bscore/bstarrayalg.inl:495
struct WeightedEntry {
    void* TimeHitOccurred;
    float AngleToPlayer, CalculatedAlpha;
    unsigned hWhoHitMe;
    unsigned char IsNew;

    bool operator==(const WeightedEntry& other) const {
        return TimeHitOccurred == other.TimeHitOccurred && AngleToPlayer == other.AngleToPlayer && CalculatedAlpha == other.CalculatedAlpha &&
               hWhoHitMe == other.hWhoHitMe && IsNew == other.IsNew;
    }
};

struct WeightedEntries {
    WeightedEntry* entries;
    unsigned capacity;
    unsigned allocatorState;
    unsigned count;
};

bool CompareArrays_HUDDirectionalHitIndicatorData(const WeightedEntries& arArray, const WeightedEntries& arOtherArray) {
    bool bsame = false;
    if (arOtherArray.count == arArray.count) {
        bsame = true;
        for (unsigned i = 0; i < arArray.count && bsame; ++i)
            bsame = arArray.entries[i] == arOtherArray.entries[i];
    }
    return bsame;
}
