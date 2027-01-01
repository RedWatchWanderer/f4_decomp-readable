// CombatNavmeshSearchNode: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods, enumerations)
#pragma once
#include "f4_common.h"
#include "CombatFlagsT.h"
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

    static CombatNavmeshSearchNode CreateNode(const BSFastNavmeshTriLocation &, float, unsigned short, unsigned char, CombatFlagsT<char>);
    bool QFlag(char) const;
    unsigned char QFlags() const;
    bool QFlags(char) const;
    void SetFlag(char, bool);
    float QDistance() const;
    void SetDistance(float);
    unsigned short QUserData() const;
    void SetUserData(unsigned short);
    unsigned char QGoalIndex() const;
    void IncrementGoalIndex();
    CombatNavmeshSearchNode(const BSFastNavmeshTriLocation &, float, unsigned short, unsigned char, CombatFlagsT<char>);
    CombatNavmeshSearchNode();

    float fDistance;   // 0x20
    unsigned short usUserData;   // 0x24
    unsigned char ucGoalIndex;   // 0x26
    CombatFlagsT<char> Flags;   // 0x27
};   // 0x28
