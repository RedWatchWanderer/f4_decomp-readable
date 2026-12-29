// BSPathingSearchAreaRestrictions: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BSPathingStreamRead;

struct BSPathingSearchAreaRestrictions
{
public:
    void Read(BSPathingStreamRead &);

    NiPoint3 Center;   // 0x0
    float fRadius;   // 0xc
};   // 0x10
