// Functions of Havok/cloth/cloth/classes/reflections/hclTransformSetUsageReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b13280
namespace ns_init_hclTransformSetUsageClass {
extern unsigned char hclTransformSetUsageEnums[];
extern unsigned char hclTransformSetUsageClass_Members[];
extern unsigned char hclTransformSetUsageClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hclTransformSetUsageClass()
{
    hkClass_ctor(hclTransformSetUsageClass, "hclTransformSetUsage", 0, 24, 0, 0, hclTransformSetUsageEnums, 2, hclTransformSetUsageClass_Members, 2, 0, 0, 0, 1);
}
}   // namespace ns_init_hclTransformSetUsageClass

// @f4 0x142b132f0
namespace ns_init_hclTransformSetUsageTransformTrackerClass {
extern unsigned char hclTransformSetUsage_TransformTrackerClass_Members[];
extern unsigned char hclTransformSetUsageTransformTrackerClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hclTransformSetUsageTransformTrackerClass()
{
    hkClass_ctor(hclTransformSetUsageTransformTrackerClass, "hclTransformSetUsageTransformTracker", 0, 72, 0, 0, 0, 0, hclTransformSetUsage_TransformTrackerClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hclTransformSetUsageTransformTrackerClass
