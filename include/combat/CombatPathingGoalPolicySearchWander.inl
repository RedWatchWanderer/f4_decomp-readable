// CombatPathingGoalPolicySearchWander.inl: members of CombatPathingGoalPolicySearchWander that the game keeps in one source and inlines only there
#pragma once
#include "combat/CombatPathingGoalPolicySearchWander.h"

inline void CombatPathingGoalPolicySearchWander::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer)
{
    apLoadGameBuffer->LoadFormID(hActor);
    apLoadGameBuffer->LoadData(&WanderLocation, sizeof(WanderLocation));
}
