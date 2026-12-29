// BGSFootstepSet: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"

class BGSFootstep;
class TESFile;

class BGSFootstepSet : public TESForm
{
public:
    virtual ~BGSFootstepSet();
    virtual bool Load(TESFile *);
    virtual void InitItemImpl();

    BSTArray<BGSFootstep *,BSTArrayHeapAllocator> EntriesA[5];   // 0x20
};   // 0x98
