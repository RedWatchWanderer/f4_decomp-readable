// CombatFormObject: class
// src: PC_PDB_2019 (the complete type record: bases, members, methods)
#pragma once
#include "f4_common.h"
#include "CombatObjectT.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BGSSaveFormBuffer.h"
#include "types/CombatObjectSaveLoadManager.h"

class CombatFormObject : public CombatObjectT<CombatFormObject, CombatObjectSaveLoadManager, BGSSaveFormBuffer, BGSLoadFormBuffer>
{
public:

};   // 0x10
