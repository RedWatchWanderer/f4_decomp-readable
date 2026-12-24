// Functions of Havok/cloth/cloth/classes/reflections/hclBufferUsageReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141e07150
namespace ns_hclBufferUsage_staticClass {
extern unsigned char hclBufferUsageClass[];

void* hclBufferUsage_staticClass()
{
    return hclBufferUsageClass;
}
}   // namespace ns_hclBufferUsage_staticClass

// @f4 0x141e07160
namespace ns_cleanupLoadedObjecthclBufferUsage {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthclBufferUsage() {
}
}   // namespace ns_cleanupLoadedObjecthclBufferUsage

// @f4 0x142b11af0
namespace ns_init_hclBufferUsageClass {
extern unsigned char hclBufferUsageEnums[];
extern unsigned char hclBufferUsageClass_Members[];
extern unsigned char hclBufferUsageClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclBufferUsageClass()
{
    hkClass_ctor(hclBufferUsageClass, "hclBufferUsage", 0, 5, 0, 0, hclBufferUsageEnums, 2, hclBufferUsageClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hclBufferUsageClass
