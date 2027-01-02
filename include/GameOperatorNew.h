// GameOperatorNew.h: the global operator new and operator delete of the game. Both go to the game's MemoryManager and are
// inline, so every original file that uses the standard library (std::function, std::string, std::vector) holds them
// inside the library's own functions, e.g. std::_Func_impl::_Delete_this or std::basic_string::_Copy.
#pragma once
#include <new>
#include "MemoryManager.h"

inline void* __cdecl operator new(size_t auiSize) _THROW1(std::bad_alloc)
{
    return MemoryManager::Instance().Allocate(auiSize, 0, false);
}

inline void __cdecl operator delete(void* apMemory) _THROW0()
{
    MemoryManager::Instance().Deallocate(apMemory, false);
}
