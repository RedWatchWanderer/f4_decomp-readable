// MultiBoundMarkerData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class TESFile;

class MultiBoundMarkerData
{
public:
    bool Load(TESFile *);

    NiPoint3 HalfExtents;   // 0x0
};   // 0xc
