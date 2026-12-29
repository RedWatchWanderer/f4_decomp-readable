// hkPrimaryCommandDispatcher: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class hkSecondaryCommandDispatcher;

class hkPrimaryCommandDispatcher
{
public:
    void registerDispatcher(int, hkSecondaryCommandDispatcher *);

    __declspec(align(8)) uint8_t m_commandDispatcher[0x38];   // hkRefPtr<hkSecondaryCommandDispatcher>[56], 0x0
};   // 0x38
