// BSTSmallArray.h: BSTSmallArray<T, N>, an array that holds its first N elements in itself and takes memory of the heap only for more.
// One definition for all its types.
// src: PC_PDB_2019 (the type records: members and methods)
#pragma once
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSTSmallArrayHeapAllocator.h"

template<class T, int N> class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
public:
    typedef BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > ArrayBase;

    BSTSmallArray() {}
    BSTSmallArray(unsigned int auiSize);
    BSTSmallArray(unsigned int auiSize, unsigned int auiAllocSize);
    BSTSmallArray(const BSTSmallArray& arOther);
};
