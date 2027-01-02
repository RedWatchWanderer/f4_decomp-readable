// BSTSmallArray<T, N>: an array with place for N elements inside the object
// src: PDB 1.10.155 type records (the same base and constructors in every instance). Declarations only.
// The allocator BSTSmallArrayHeapAllocator<N * sizeof(T)> has one header per size; include the one that is used.
#pragma once
#include "f4_common.h"
#include "BSTArray_inst.h"

template<class T, int N> class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
public:
    BSTSmallArray(const BSTSmallArray &);
    BSTSmallArray(unsigned int, unsigned int);
    BSTSmallArray(unsigned int);
    BSTSmallArray();
};
