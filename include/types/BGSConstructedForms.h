// BGSConstructedForms: class
// src: PC_PDB_2019 (bases, members, virtual functions; of the methods, those that the source calls)
#pragma once
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"

struct ConstructFormData;

class BGSConstructedForms
{
public:
    void SetAllocSize(unsigned int);

    BSTArray<ConstructFormData,BSTArrayHeapAllocator> FormsArray[3];   // 0x0
};   // 0x48
