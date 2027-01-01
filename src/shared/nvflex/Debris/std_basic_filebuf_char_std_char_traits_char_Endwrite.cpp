#include "f4_common.h"
#include "MemoryManager.h"

inline void operator delete(void* memory) {
    MemoryManager::Instance().Deallocate(memory, false);
}

#include <fstream>

// src: PC_PDB_2019 0x140261f30
template bool std::basic_filebuf<char, std::char_traits<char> >::_Endwrite();
