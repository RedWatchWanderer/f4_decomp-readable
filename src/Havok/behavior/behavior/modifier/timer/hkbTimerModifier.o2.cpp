// Functions of Havok/behavior/behavior/modifier/timer/hkbTimerModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141ef5fb0
namespace ns_hkbTimerModifier_ctor_void {
struct Object;

struct Object
{
    void* __restrict m0;
    uint8_t pad8[0x48];
    unsigned char m50;
    uint8_t pad51[0x7];
    int m58;
    uint8_t pad5c[0x4];
    unsigned int m60;
    uint8_t pad64[0x4];
    void* m68;
    int32_t m70;
};

extern unsigned char hkbTimerModifier_vftable[];
void hkbNode_ctor_hkbNodeType(void*, int) throw();
void* hkbTimerModifier_ctor_void(Object* apArg1)
{
    hkbNode_ctor_hkbNodeType(apArg1, 0x59);
    apArg1->m50 = 1;
    (&apArg1->m0)[0] = hkbTimerModifier_vftable;
    (&apArg1->m58)[0] = 0;
    apArg1->m68 = 0;
    (&apArg1->m60)[0] = 0xffffffff;
    apArg1->m70 = 0;
    return apArg1;
}
}   // namespace ns_hkbTimerModifier_ctor_void
