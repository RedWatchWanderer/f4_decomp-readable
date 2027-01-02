// CombatNavmeshSearchNode: class, a node of the combat search over the navmesh
// src: PDB 1.10.155 type record; the inline bodies compile to the game's kept copies, whose addresses stand beside them
#pragma once
#include "f4_common.h"
#include "shared/CombatFlagsT.h"
#include "types/BSFastNavmeshTriLocation.h"

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    CombatNavmeshSearchNode() : fDistance(0.0f), usUserData(0), ucGoalIndex(0), Flags(0) {}   // 0x140860b60
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation &arLocation, float afDistance, unsigned short ausUserData, unsigned char aucGoalIndex, CombatFlagsT<char> aFlags)   // 0x140860b20
        : BSFastNavmeshTriLocation(arLocation), fDistance(afDistance), usUserData(ausUserData), ucGoalIndex(aucGoalIndex), Flags(aFlags)
    {
    }
    static CombatNavmeshSearchNode CreateNode(const BSFastNavmeshTriLocation &, float, unsigned short, unsigned char, CombatFlagsT<char>);   // 0x14086e530
    bool QFlag(char aFlag) const { return Flags.Check(aFlag); }   // 0x1408794a0
    unsigned char QFlags() const { return Flags.QFlags(); }   // 0x140879520
    bool QFlags(char) const;
    void SetFlag(char aFlag, bool abSet) { Flags.Set(aFlag, abSet); }   // 0x14087da50
    float QDistance() const { return fDistance; }   // 0x140879320
    void SetDistance(float afDistance) { fDistance = afDistance; }   // 0x14087d9d0
    unsigned short QUserData() const;   // 0x141020bd0
    void SetUserData(unsigned short);   // 0x1411b8db0
    unsigned char QGoalIndex() const { return ucGoalIndex; }   // 0x140879580
    void IncrementGoalIndex() { ++ucGoalIndex; }   // 0x140876790

    float fDistance;   // 0x20
    unsigned short usUserData;   // 0x24
    unsigned char ucGoalIndex;   // 0x26
    CombatFlagsT<char> Flags;   // 0x27
};   // 0x28
