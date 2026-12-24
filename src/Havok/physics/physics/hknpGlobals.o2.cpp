// Functions of Havok/physics/physics/hknpGlobals in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1f10
namespace ns_init_hkSingletonRegisterhknpGlobals {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhknpGlobals_m_next;
    extern float hkSingletonRegisterhknpGlobals;
}

void init_hkSingletonRegisterhknpGlobals() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhknpGlobals_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhknpGlobals;
}
}   // namespace ns_init_hkSingletonRegisterhknpGlobals
