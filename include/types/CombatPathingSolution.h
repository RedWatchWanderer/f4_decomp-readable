// CombatPathingSolution: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class BGSLoadGameBuffer;

class CombatPathingSolution
{
public:
    void Clear();
    void LoadGame(BGSLoadGameBuffer *);

    __declspec(align(8)) uint8_t spPath[0x8];   // BSTSmartPointer<BSPathingSolution,BSTSmartPointerIntrusiveRefCount>, 0x0
    float fPosition;   // 0x8
};   // 0x10
