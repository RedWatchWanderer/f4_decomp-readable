// NewOverloads.h: the engine's global operator new and operator delete (in the original: bscore/newoverloads.inl), inline
// calls of the memory manager. The game keeps one copy of each, at 0x1400030d0 and 0x140003110.
// Do not use it in a file that has a global operator new or operator delete of its own.
#pragma once
#include "f4_common.h"
#include "MemoryManager.h"

inline void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
inline void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }
