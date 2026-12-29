// ExtraDistantData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSExtraData.h"
#include "NiPoint3.h"

class ExtraDistantData : public BSExtraData
{
public:
    virtual ~ExtraDistantData();

    NiPoint3 LandNormal;   // 0x18
};   // 0x28
