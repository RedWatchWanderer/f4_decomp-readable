// CombatPathingGoalPolicyFindTargetLocation.inl: members of CombatPathingGoalPolicyFindTargetLocation that the game keeps in one source and inlines only there
#pragma once
#include "combat/CombatPathingGoalPolicyFindTargetLocation.h"

inline void CombatPathingGoalPolicyFindTargetLocation::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const
{
    CombatObject::Save(apSaveGameBuffer, spTargetLocationSearch);
}

inline void CombatPathingGoalPolicyFindTargetLocation::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer)
{
    spTargetLocationSearch = static_cast<CombatTargetLocationSearch *>(CombatObject::Load(apLoadGameBuffer));
}
