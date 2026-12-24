// Functions of Havok/behavior/behavior/classes/reflections/hkbGeneratorOutputListenerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x142af96f0
namespace ns_init_hkbGeneratorOutputListenerClass {
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbGeneratorOutputListenerClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hkbGeneratorOutputListenerClass()
{
    hkClass_ctor(hkbGeneratorOutputListenerClass, "hkbGeneratorOutputListener", hkReferencedObjectClass_2, 16, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbGeneratorOutputListenerClass
