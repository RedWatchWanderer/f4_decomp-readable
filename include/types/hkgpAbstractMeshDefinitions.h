// hkgpAbstractMeshDefinitions: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

struct hkgpAbstractMeshDefinitions
{
public:
    // src: PC_PDB_2019
    enum Error
    {
        VALID,
        ORPHAN_VERTEX,
        ZOMBIE_VERTEX,
        ZOMBIE_TRIANGLE,
        VOID_TRIANGLE,
        INVALID_BIND,
        SELF_EDGE,
        NULL_EDGE,
    };

};   // 0x1
