// BGSEntryPoint: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class Actor;

class BGSEntryPoint
{
public:
    static bool HandleEntryPoint(int, Actor *, ...);
};   // 0x1
