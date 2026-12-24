// Functions of Havok/common/base/system/error/hkError in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x142ae0c40
namespace ns_init_hkSingletonRegisterhkError {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkError_m_next;
    extern float hkSingletonRegisterhkError;
}

void init_hkSingletonRegisterhkError() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkError_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkError;
}
}   // namespace ns_init_hkSingletonRegisterhkError
