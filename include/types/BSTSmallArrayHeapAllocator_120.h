// BSTSmallArrayHeapAllocator<120>: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
// Not written, because a type in it has no shared header yet: 1 x member as padding: no header for a type by value.
#pragma once
#include "f4_common.h"



// An instance as the record shows it; the template itself has no header yet.
template<int V0> class BSTSmallArrayHeapAllocator;
template<>
class BSTSmallArrayHeapAllocator<120>
{
public:
    BSTSmallArrayHeapAllocator();
    unsigned int QAllocSize() const;
    bool Allocate(unsigned int, unsigned int);
    bool Reallocate(unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    void Deallocate();
    const void * QBuffer() const;
    void * QBuffer();
    __declspec(align(8)) uint8_t ExtendedBuffer[0x80];   // union {, 0x0
};   // size 0x80

typedef BSTSmallArrayHeapAllocator<120> inst_BSTSmallArrayHeapAllocator_120;
static_assert(sizeof(inst_BSTSmallArrayHeapAllocator_120) == 0x80, "sizeof(inst_BSTSmallArrayHeapAllocator_120)");
