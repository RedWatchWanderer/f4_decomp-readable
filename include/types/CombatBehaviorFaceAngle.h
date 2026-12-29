// CombatBehaviorFaceAngle: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPointer.h"
#include "shared/CombatBehaviorAction.h"

class CombatAimController;

class CombatBehaviorFaceAngle : public CombatBehaviorAction
{
public:
    void Update();

    NiPointer<CombatAimController> spAimController;   // 0x0
    float fAngle;   // 0x8
};   // 0x10
