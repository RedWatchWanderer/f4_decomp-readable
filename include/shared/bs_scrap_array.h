#pragma once
// The game's array with memory from the thread's scrap heap: for data that is needed only for a short time
// (src: PC_PDB_2019: bases, members, constructors).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "shared/bs_containers.h"
#include "BSScrapArray.h"

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    BSScrapArray(unsigned int auiAllocSize, unsigned int auiSize) : BSTArray<T, BSScrapArrayAllocator>(auiAllocSize, auiSize) {}
};
