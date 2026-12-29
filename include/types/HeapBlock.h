// HeapBlock: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"

class HeapBlock
{
public:
    void Init(unsigned __int64);
    void InitAsFree(unsigned __int64);
    unsigned __int64 GetSize() const;

    unsigned __int64 uiMemSize;   // 0x0
    HeapBlock *pPrevious;   // 0x8
    __declspec(align(8)) uint8_t FreeOrUsed[0x8];   // HeapBlock::<unnamed-type-FreeOrUsed>, 0x10
    HeapBlock *pNextFree;   // 0x18
};   // 0x20
