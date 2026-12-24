// Functions of Havok/common/base/system/hardware/hkHardwareInfo in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae2190
namespace ns_init_hkSingletonRegisterhkHardwareInfo {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkHardwareInfo_m_next;
    extern float hkSingletonRegisterhkHardwareInfo;
}

void init_hkSingletonRegisterhkHardwareInfo() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkHardwareInfo_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkHardwareInfo;
}
}   // namespace ns_init_hkSingletonRegisterhkHardwareInfo
