// hknpContactSolverType: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"


struct hknpContactSolverType
{
public:
    enum Enum
    {
        STREAM = 0,
        MX = 1,
        NUM_TYPES = 2,
    };
};   // size 0x1

static_assert(sizeof(hknpContactSolverType) == 0x1, "sizeof(hknpContactSolverType)");
