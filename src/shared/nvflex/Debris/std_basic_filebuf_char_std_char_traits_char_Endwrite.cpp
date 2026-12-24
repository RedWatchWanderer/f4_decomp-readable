#include "f4_common.h"
class MemoryManager {
public:
    void Deallocate(void*, bool);
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned*);

inline void operator delete(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Instance_cbuffer.Deallocate(memory, false);
}

#include <fstream>

// src: PC_PDB_2019 0x140261f30
template bool std::basic_filebuf<char, std::char_traits<char> >::_Endwrite();
