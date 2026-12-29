// TESFileCollection: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

class TESFile;

class TESFileCollection
{
public:
    bool IsInCollection(TESFile *) const;
    unsigned int AddNormalFile(TESFile *);
    unsigned int AddSmallFile(TESFile *);

    BSTArray<TESFile *,BSTArrayHeapAllocator> FileA;   // 0x0
    BSTArray<TESFile *,BSTArrayHeapAllocator> SmallFileA;   // 0x18
};   // 0x30
