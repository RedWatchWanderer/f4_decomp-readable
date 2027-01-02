// BSTArrayAllocatorFunctor.inl: BSTArrayAllocatorFunctor<Allocator>, through which BSTArrayBase reaches the allocator of an array: every call
// goes on to it
// src: PC_PDB_2019 (names and parameters)
#pragma once
#include "BSTArray.h"

template<class Allocator> bool BSTArrayAllocatorFunctor<Allocator>::Allocate(unsigned int auiMinNewSizeInItems, unsigned int auiElemSize) const BSTARRAY_NOTHROW
{
    return allocator->Allocate(auiMinNewSizeInItems, auiElemSize);
}

template<class Allocator> bool BSTArrayAllocatorFunctor<Allocator>::Reallocate(unsigned int auiMinNewSizeInItems, unsigned int auiFrontCopyCount, unsigned int auiShiftCount, unsigned int auiBackCopyCount, unsigned int auiElemSize) const BSTARRAY_NOTHROW
{
    return allocator->Reallocate(auiMinNewSizeInItems, auiFrontCopyCount, auiShiftCount, auiBackCopyCount, auiElemSize);
}

template<class Allocator> void BSTArrayAllocatorFunctor<Allocator>::Deallocate() const BSTARRAY_NOTHROW
{
    allocator->Deallocate();
}
