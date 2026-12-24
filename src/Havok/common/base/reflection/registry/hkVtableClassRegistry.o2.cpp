// Functions of Havok/common/base/reflection/registry/hkVtableClassRegistry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1eb0
namespace ns_init_hkSingletonRegisterhkVtableClassRegistry {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkVtableClassRegistry_m_next;
    extern float hkSingletonRegisterhkVtableClassRegistry;
}

void init_hkSingletonRegisterhkVtableClassRegistry() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkVtableClassRegistry_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkVtableClassRegistry;
}
}   // namespace ns_init_hkSingletonRegisterhkVtableClassRegistry
