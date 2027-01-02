// CombatPathingGoalPolicyFindCover.inl: members of CombatPathingGoalPolicyFindCover that the game keeps in one source and inlines only there
#pragma once
#include "combat/CombatPathingGoalPolicyFindCover.h"

inline void CombatPathingGoalPolicyFindCover::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const
{
    CombatObject::Save(apSaveGameBuffer, spCoverSearch);
}

inline void CombatPathingGoalPolicyFindCover::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer)
{
    spCoverSearch = static_cast<CombatCoverSearch *>(CombatObject::Load(apLoadGameBuffer));
}
