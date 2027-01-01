// TESObjectACTI: class
// src: PC_PDB_2019 (the first base and the new virtual functions; the members and the other methods are not declared here)
#pragma once
#include "f4_common.h"
#include "types/TESBoundAnimObject.h"

class TESObjectACTI : public TESBoundAnimObject
{
public:
    // src: PC_PDB_2019
    enum ActiFlags
    {
        AF_NO_DISPLACEMENT = 1,
        AF_NO_SANDBOX,
        AF_IS_PROCEDURAL_WATER = 4,
        AF_IS_LOD_WATER = 8,
        AF_IS_A_RADIO = 16,
    };

    virtual ~TESObjectACTI();
};
