// BSPathSmootherPOV: struct
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/Sphere.h"

struct BSPathSmootherPOV
{
public:
    int eType;   // 0x0
    Sphere SphereData;   // 0x4
    BSFastNavmeshEdgeHandle EdgeHandle;   // 0x18
    float fCostFactor;   // 0x30
    BSPathSmootherPOV *pAvoidNode;   // 0x38
};   // 0x40
