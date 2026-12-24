// Functions of gamebryo/corelibs/nimain/NiPoint3 in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x142aee890
namespace ns_init_DEG_1_NiPoint3 {
extern float DEG_TO_RAD_NiPoint3;
extern float DEG_1_NiPoint3;

void init_DEG_1_NiPoint3()
{
    DEG_1_NiPoint3 = DEG_TO_RAD_NiPoint3;
}
}   // namespace ns_init_DEG_1_NiPoint3

// @f4 0x142aee8b0
namespace ns_init_DEG_360_NiPoint3 {
extern float DEG_1_NiPoint3;
extern float DEG_360_NiPoint3;

// Derives one global setting from another at startup.
void init_DEG_360_NiPoint3()
{
    DEG_360_NiPoint3 = DEG_1_NiPoint3 * 360.0f;
}
}   // namespace ns_init_DEG_360_NiPoint3

// @f4 0x142aee8d0
namespace ns_init_DEG_90_NiPoint3 {
extern float DEG_1_NiPoint3;
extern float DEG_90_NiPoint3;

// Derives one global setting from another at startup.
void init_DEG_90_NiPoint3()
{
    DEG_90_NiPoint3 = DEG_1_NiPoint3 * 90.0f;
}
}   // namespace ns_init_DEG_90_NiPoint3
