// hknpCollisionDispatcher: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "hknpCollisionTypes.h"

class hknpCollisionDispatcher
{
public:
    hknpCollisionFlags m_keyframeCacheCreationMask;   // 0x0
    void *m_dispatchTable[5][5];   // function *, 0x8
};   // 0xd0
