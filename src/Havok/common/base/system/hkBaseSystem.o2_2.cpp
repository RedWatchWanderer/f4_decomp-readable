// Functions of Havok/common/base/system/hkBaseSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae21b0
namespace ns_init_hkSingletonRegisterhkDummySingleton {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkDummySingleton_m_next;
    extern float hkSingletonRegisterhkDummySingleton;
}

void init_hkSingletonRegisterhkDummySingleton() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkDummySingleton_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkDummySingleton;
}
}   // namespace ns_init_hkSingletonRegisterhkDummySingleton
