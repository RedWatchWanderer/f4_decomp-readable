#define _HAS_EXCEPTIONS 0
#include "f4_common.h"
#include <new>
#include "MemoryManager.h"

// The game routes the global operators to its own heap.
inline void* __cdecl operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

inline void __cdecl operator delete(void* apMemory)
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}

#include <vector>

// src: PC_PDB_2019 0x142933470
template void std::vector<short, std::allocator<short> >::_Reallocate(size_t _Count);
