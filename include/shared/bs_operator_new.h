#pragma once
// The engine's operator new and delete in the form that the compiler can inline. The original files do not all see this form:
// BSBNetAccountManager.cpp and BSCreationClubManager.cpp do, BSUserContent.cpp and BSLegalDocument.cpp call the functions.
// src: PC_PDB_2019: names and the inlined calls
#include "f4_common.h"
#include "MemoryManager.h"

inline void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
inline void* operator new[](size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
inline void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
inline void operator delete[](void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
