// MovementAvoidBoxResultSignal: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class MovementAvoidBoxResultSignal
{
public:
    __declspec(align(8)) uint8_t Value[0x10];   // MovementAvoidBoxResultSignal::Result, 0x0
    unsigned int eState;   // 0x10
};   // 0x18
