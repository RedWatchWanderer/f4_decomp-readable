// Functions of Havok/common/visualize/hkProcessFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae68b0
namespace ns_init_hkSingletonRegisterhkProcessFactory {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkProcessFactory_m_next;
    extern float hkSingletonRegisterhkProcessFactory;
}

void init_hkSingletonRegisterhkProcessFactory() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkProcessFactory_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkProcessFactory;
}
}   // namespace ns_init_hkSingletonRegisterhkProcessFactory
