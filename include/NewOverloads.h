// NewOverloads.h: the engine's global operator new and delete and its malloc family. All of them go to the memory
// manager. Inline, as in the game: each body compiles to the bytes of the kept copy whose address stands beside it.
#pragma once
#include "MemoryManager.h"

inline void* operator new(size_t size)                                                   // 0x1400030d0
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

inline void* operator new[](size_t size)                                                 // 0x140042ee0
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

inline void operator delete(void* memory)                                                // 0x140003110
{
    MemoryManager::Instance().Deallocate(memory, false);
}

inline void operator delete[](void* memory)                                              // 0x140021bd0
{
    MemoryManager::Instance().Deallocate(memory, false);
}

inline void* ourMalloc(size_t size)                                                      // 0x140027370
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

inline void ourFree(void* memory)                                                        // 0x140027330
{
    MemoryManager::Instance().Deallocate(memory, false);
}

inline void* ourMemalign(unsigned int alignment, size_t size)                            // 0x1400f40c0
{
    return MemoryManager::Instance().Allocate(size, alignment, true);
}

inline void ourMemalignFree(void* memory)                                                // 0x1400f4110
{
    if (memory)
        MemoryManager::Instance().Deallocate(memory, true);
}
