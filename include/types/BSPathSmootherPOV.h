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

public:
    // src: PC_PDB_2019 (the methods that the source calls)
    bool QStart() const;
    bool QGoal() const;
    bool QLeftVert() const;
    bool QRightVert() const;
    bool QVert() const;
    bool QStartEdgeHelper() const;
    bool QGoalEdgeHelper() const;
    bool QAvoidActor() const;
    bool QStartAvoidHelper() const;
    bool QGoalAvoidHelper() const;
};   // 0x40
