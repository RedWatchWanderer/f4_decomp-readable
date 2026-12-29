// BSBoneLODExtraData: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiExtraData.h"

class BSBoneLODTuple;
class BSFixedString;

class BSBoneLODExtraData : public NiExtraData
{
public:
    virtual ~BSBoneLODExtraData();
    void AddBoneLODData(const unsigned int, const BSFixedString &);
    void AddBoneLODData(const BSBoneLODTuple &);

    BSTArray<BSBoneLODTuple,BSTArrayHeapAllocator> BoneLODA;   // 0x18
};   // 0x30
