// Functions of bscore/BSSmallBlockAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141b1c3a0
namespace ns_BSSmallBlockAllocator_RequestDecommit {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

void BSSmallBlockAllocator_PopUnusedBlockPages(void* heap);

// src: reasoned; holds a critical section for its scope
struct SectionLock {
    void* section;
    explicit SectionLock(void* section) : section(section) { EnterCriticalSection(section); }
    ~SectionLock()
    {
        if (section) {
            LeaveCriticalSection(section);
        }
    }
};

struct Heap {
    char unk0000[0x1208];
    char section[0x28];  // 1208
};

// src: Windows import (Enter/LeaveCriticalSection); runs BSSmallBlockAllocator_PopUnusedBlockPages under the heap lock. Name unknown.
void BSSmallBlockAllocator_RequestDecommit(Heap* heap)
{
    SectionLock lock(heap->section);
    BSSmallBlockAllocator_PopUnusedBlockPages(heap);
}
}   // namespace ns_BSSmallBlockAllocator_RequestDecommit
