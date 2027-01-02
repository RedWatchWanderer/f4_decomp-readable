// CombatNavmeshSearchNode: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "shared/CombatFlagsT.h"
#include "types/BSFastNavmeshTriLocation.h"

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    enum FLAGS
    {
        PROCESSED = 1,
        GOAL,
        PREFERRED = 4,
    };

    static CombatNavmeshSearchNode CreateNode(const BSFastNavmeshTriLocation &arLocation, float afDistance, unsigned short ausUserData, unsigned char aucGoalIndex, CombatFlagsT<char> aFlags) { return CombatNavmeshSearchNode(arLocation, afDistance, ausUserData, aucGoalIndex, aFlags); }
    bool QFlag(char acFlag) const { return Flags.Check(acFlag); }
    unsigned char QFlags() const { return Flags.Flags; }
    bool QFlags(char) const;
    void SetFlag(char acFlag, bool abSet) { Flags.Set(acFlag, abSet); }
    float QDistance() const { return fDistance; }
    void SetDistance(float afDistance) { fDistance = afDistance; }
    unsigned short QUserData() const { return usUserData; }
    void SetUserData(unsigned short);
    unsigned char QGoalIndex() const { return ucGoalIndex; }
    void IncrementGoalIndex() { ++ucGoalIndex; }
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation &arLocation, float afDistance, unsigned short ausUserData, unsigned char aucGoalIndex, CombatFlagsT<char> aFlags) : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData), ucGoalIndex(aucGoalIndex), Flags(aFlags) {}
    CombatNavmeshSearchNode() : fDistance(0.0f), usUserData(0), ucGoalIndex(0), Flags(0) {}

    float fDistance;   // 0x20
    unsigned short usUserData;   // 0x24
    unsigned char ucGoalIndex;   // 0x26
    CombatFlagsT<char> Flags;   // 0x27
};   // 0x28
