// Functions of Havok/physics/physics/classes/reflections/hknpMinMaxQuadTreeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b13150
namespace ns_init_hknpMinMaxQuadTreeClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hknpMinMaxQuadTreeClass;
extern const hkClassMember hknpMinMaxQuadTreeClass_Members;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent,
    int objectSize, const hkClassInterface* interfaces, int interfaceCount,
    const hkClassEnum* enums, int enumCount, const hkClassMember* members,
    int memberCount, const void* defaults, const hkCustomAttributes* attributes,
    uint32_t flags, int version);

void init_hknpMinMaxQuadTreeClass()
{
    hkClass_ctor(&hknpMinMaxQuadTreeClass, "hknpMinMaxQuadTree", 0, 48,
        0, 0, 0, 0, &hknpMinMaxQuadTreeClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpMinMaxQuadTreeClass

// @f4 0x142b131b0
namespace ns_init_hknpMinMaxQuadTreeMinMaxLevelClass {
extern unsigned char hknpMinMaxQuadTree_MinMaxLevelClass_Members[];
extern unsigned char hknpMinMaxQuadTreeMinMaxLevelClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpMinMaxQuadTreeMinMaxLevelClass()
{
    hkClass_ctor(hknpMinMaxQuadTreeMinMaxLevelClass, "hknpMinMaxQuadTreeMinMaxLevel", 0, 24, 0, 0, 0, 0, hknpMinMaxQuadTree_MinMaxLevelClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpMinMaxQuadTreeMinMaxLevelClass
