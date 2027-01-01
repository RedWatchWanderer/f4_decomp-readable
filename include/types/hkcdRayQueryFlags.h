// hkcdRayQueryFlags: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkcdRayQueryFlags
{
public:
    // src: PC_PDB_2019
    enum Enum
    {
        NO_FLAGS,
        DISABLE_BACK_FACING_TRIANGLE_HITS,
        DISABLE_FRONT_FACING_TRIANGLE_HITS,
        ENABLE_INSIDE_HITS = 4,
        ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 8,
    };

};   // 0x1
