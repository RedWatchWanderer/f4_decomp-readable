// Functions of Havok/common/serialize/util/hkSerializeDeprecated in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1e80
namespace ns_init_hkSingletonRegisterhkSerializeDeprecated {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkSerializeDeprecated_m_next;
    extern float hkSingletonRegisterhkSerializeDeprecated;
}

void init_hkSingletonRegisterhkSerializeDeprecated() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkSerializeDeprecated_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkSerializeDeprecated;
}
}   // namespace ns_init_hkSingletonRegisterhkSerializeDeprecated
