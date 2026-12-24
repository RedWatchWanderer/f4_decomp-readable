// Functions of Havok/physics/physics/classes/reflections/hknpMotionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141e0a350
namespace ns_cleanupLoadedObjecthknpMotion {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthknpMotion() {
}
}   // namespace ns_cleanupLoadedObjecthknpMotion

// @f4 0x142b13210
namespace ns_init_hknpMotionClass {
extern unsigned char hknpMotion_Members[];
extern unsigned char hknpMotionClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hknpMotionClass()
{
    hkClass_ctor(hknpMotionClass, "hknpMotion", 0, 128, 0, 0, 0, 0, hknpMotion_Members, 16, 0, 0, 0, 2);
}
}   // namespace ns_init_hknpMotionClass
