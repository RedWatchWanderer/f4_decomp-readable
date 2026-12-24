// Functions of Havok/common/base/types/uuid/hkUuid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <xmmintrin.h>

// @f4 0x142b14e00
namespace ns_init_hkSingletonRegisterhkUuidPseudoRandomGenerator {
extern "C" {
    extern void* hkSingletonInitList_2;
    extern void* hkSingletonRegisterhkUuidPseudoRandomGenerator_m_next;
    extern float hkSingletonRegisterhkUuidPseudoRandomGenerator;
}

void init_hkSingletonRegisterhkUuidPseudoRandomGenerator() {
    void* temp = hkSingletonInitList_2;
    hkSingletonRegisterhkUuidPseudoRandomGenerator_m_next = temp;
    hkSingletonInitList_2 = (void*)&hkSingletonRegisterhkUuidPseudoRandomGenerator;
}
}   // namespace ns_init_hkSingletonRegisterhkUuidPseudoRandomGenerator

// @f4 0x142b14e20
namespace ns_init_s_nilUuid {
// Four 32-bit values stored together.  src: reasoned name
struct Quad {
    int32_t first;   // 0x00
    int32_t second;  // 0x04
    int32_t third;   // 0x08
    int32_t fourth;  // 0x0c
};

extern "C" Quad* hkUuid_ctor_u_int_u_int_u_int_u_int(Quad* self, int32_t first, int32_t second, int32_t third,
                               int32_t fourth);
extern "C" Quad s_nilUuid;

// Zeroes the shared quad.  src: reasoned name
void ResetQuad()
{
    hkUuid_ctor_u_int_u_int_u_int_u_int(&s_nilUuid, 0, 0, 0, 0);
}
}   // namespace ns_init_s_nilUuid
