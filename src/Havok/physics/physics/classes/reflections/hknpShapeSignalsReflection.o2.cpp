// Functions of Havok/physics/physics/classes/reflections/hknpShapeSignalsReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x142ae3c90
namespace ns_init_hknpShapeSignalsClass {
extern unsigned char hknpShapeSignalsEnums[];
extern unsigned char hknpShapeSignalsClass_Members[];
extern unsigned char hknpShapeSignalsClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpShapeSignalsClass()
{
    hkClass_ctor(hknpShapeSignalsClass, "hknpShapeSignals", 0, 16, 0, 0, hknpShapeSignalsEnums, 1, hknpShapeSignalsClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpShapeSignalsClass
