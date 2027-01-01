// Functions of game/interface/hud/HUDActorValueMeterBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cmath>

// @f4 0x140a0da30  game/interface/hud/HUDActorValueMeterBase.cpp:30
class ActorValueInfo;

struct ActorValueOwner;

struct ActorValueVTable
{
    uint64_t slot00;
    float (*getActorValue)(ActorValueOwner* self, ActorValueInfo const& info);
    uint64_t slot10, slot18, slot20, slot28, slot30;
    float (*getAdjustedMaximum)(ActorValueOwner* self, int type, ActorValueInfo const& info);
};

struct ActorValueOwner
{
    ActorValueVTable* vtable;
};

struct GlobalState
{
    uint64_t pad00, pad08, pad10, pad18, pad20, pad28, pad30, pad38, pad40, pad48, pad50;
    ActorValueOwner actorValues;
};

extern "C" {
extern GlobalState* pPlayer_2;
}

namespace HUDMenuUtils
{
float CalculatePercentRelativeToAdjustedMaximumValue(ActorValueInfo const& arInfo);
}

// src: PC_PDB_2019 0x140a0da30
float HUDMenuUtils::CalculatePercentRelativeToAdjustedMaximumValue(ActorValueInfo const& arInfo)
{
    float fCurrentValue = pPlayer_2->actorValues.vtable->getActorValue(
        &pPlayer_2->actorValues, arInfo);
    if (fCurrentValue > 0.0f)
    {
    }
    else
    {
        fCurrentValue = 0.0f;
    }

    ActorValueOwner* owner = &pPlayer_2->actorValues;
    float maximum = owner->vtable->getActorValue(owner, arInfo);
    float adjusted = owner->vtable->getAdjustedMaximum(owner, 2, arInfo);
    float fAdjustedMaximumValue = maximum - adjusted;

    float result;
    if (fAdjustedMaximumValue > 0.0f)
    {
        float magnitude = fabsf(fAdjustedMaximumValue);
        if (magnitude > 0.0001f)
            result = fCurrentValue / fAdjustedMaximumValue * 100.0f;
        else
            result = 100.0f;
    }
    else
    {
        result = 100.0f;
    }
    return result;
}
