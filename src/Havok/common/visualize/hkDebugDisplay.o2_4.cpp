// Functions of Havok/common/visualize/hkDebugDisplay in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142ae30a0
namespace ns_init_hkSingletonRegisterhkDebugDisplay {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkDebugDisplay_m_next;
    extern float hkSingletonRegisterhkDebugDisplay;
}

void init_hkSingletonRegisterhkDebugDisplay() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkDebugDisplay_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkDebugDisplay;
}
}   // namespace ns_init_hkSingletonRegisterhkDebugDisplay
