// ActionPoints: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "shared/BGSObjectInstanceT.h"
#include "shared/TESObjectWEAP.h"

class ActionPoints
{
public:
    static float GetActionPoints(int, bool, bool);
    static float GetWeaponAttackActionPoints(BGSObjectInstanceT<TESObjectWEAP>, bool, bool);
    static float AdjustActionPoints(int, float, bool, bool);
    static bool IsAttackAction(int);

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    static float GetBaseActionPoints(int);
    static bool IsMeleeAttackAction(int);
};   // 0x1
