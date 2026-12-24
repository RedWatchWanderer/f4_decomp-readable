// Functions of Havok/common/base/reflection/registry/hkDefaultClassNameRegistry in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1ed0
namespace ns_init_hkSingletonRegisterhkDefaultClassNameRegistry {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkDefaultClassNameRegistry_m_next;
    extern float hkSingletonRegisterhkDefaultClassNameRegistry;
}

void init_hkSingletonRegisterhkDefaultClassNameRegistry() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkDefaultClassNameRegistry_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkDefaultClassNameRegistry;
}
}   // namespace ns_init_hkSingletonRegisterhkDefaultClassNameRegistry
