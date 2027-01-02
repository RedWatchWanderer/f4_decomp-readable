// CombatPathDestination: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "combat/CombatPath.h"

class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

class CombatPathDestination
{
public:
    enum UPDATE_RESULT
    {
        NONE,
        FAILED,
        UPDATED,
    };

    UPDATE_RESULT Update(CombatPath *apPath)
    {
        if (apPath->QFollowing() && apPath->QFlag(CombatPath::DESTINATION_UPDATED))
            return UPDATED;
        return NONE;
    }
    void SaveGame(BGSSaveGameBuffer *) const {}
    void LoadGame(BGSLoadGameBuffer *) {}
};   // 0x1
