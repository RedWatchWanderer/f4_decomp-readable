// Functions of Havok/common/base/system/io/filesystem/hkFileSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae0c60
namespace ns_init_hkSingletonRegisterhkFileSystem {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkFileSystem_m_next;
    extern float hkSingletonRegisterhkFileSystem;
}

void init_hkSingletonRegisterhkFileSystem() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkFileSystem_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkFileSystem;
}
}   // namespace ns_init_hkSingletonRegisterhkFileSystem
