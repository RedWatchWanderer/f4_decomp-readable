// Functions of Havok/common/serialize/version/hkVersionPatchManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1e50
namespace ns_init_hkSingletonRegisterhkVersionPatchManager {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkVersionPatchManager_m_next;
    extern float hkSingletonRegisterhkVersionPatchManager;
}

void init_hkSingletonRegisterhkVersionPatchManager() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkVersionPatchManager_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkVersionPatchManager;
}
}   // namespace ns_init_hkSingletonRegisterhkVersionPatchManager
