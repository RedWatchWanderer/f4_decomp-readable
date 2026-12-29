// PatrolRefData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/PackageEventAction.h"

class TESForm;

class PatrolRefData
{
public:
    void InitItem(TESForm *);

    float fTimeAtRef;   // 0x0
    PackageEventAction OnPatrol;   // 0x8
};   // 0x20
