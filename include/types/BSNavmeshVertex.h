// BSNavmeshVertex: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"

class BSPathingStreamWrite;

struct BSNavmeshVertex
{
public:
    void Write(BSPathingStreamWrite &) const;

    NiPoint3 Location;   // 0x0
};   // 0xc
