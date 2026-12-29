// BSMultiBoundCapsule: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "NiPoint3.h"
#include "types/BSMultiBoundShape.h"

class BSMultiBoundCapsule : public BSMultiBoundShape
{
public:
    virtual ~BSMultiBoundCapsule();

    NiPoint3 PointA;   // 0x18
    NiPoint3 PointB;   // 0x24
    float Radius;   // 0x30
};   // 0x38
