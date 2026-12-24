// Functions of Havok/common/base/classes/reflections/hkCustomAttributesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1419e8ce0
namespace ns_cleanupLoadedObjecthkCustomAttributesAttribute {
// Nothing to unload for a custom attributes block.
// src: PC_PDB_2019 0x1419e8ce0
void cleanupLoadedObjecthkCustomAttributes()
{
}
}   // namespace ns_cleanupLoadedObjecthkCustomAttributesAttribute

// @f4 0x1419e8cf0
namespace ns_cleanupLoadedObjecthkCustomAttributes {
class CustomAttributeCleanup {
public:
	virtual void cleanupLoadedObjecthkCustomAttributes();
};

// src: PC_PDB_2019 0x1419e8cf0
void CustomAttributeCleanup::cleanupLoadedObjecthkCustomAttributes() {}
}   // namespace ns_cleanupLoadedObjecthkCustomAttributes

// @f4 0x142ae68d0
namespace ns_init_hkCustomAttributesAttributeClass {
extern unsigned char hkCustomAttributes_AttributeClass_Members[];
extern unsigned char hkCustomAttributesAttributeClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkCustomAttributesAttributeClass()
{
    hkClass_ctor(hkCustomAttributesAttributeClass, "hkCustomAttributesAttribute", 0, 24, 0, 0, 0, 0, hkCustomAttributes_AttributeClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkCustomAttributesAttributeClass

// @f4 0x142ae6930
namespace ns_init_hkCustomAttributesClass {
extern unsigned char hkCustomAttributes_Members[];
extern unsigned char hkCustomAttributesClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkCustomAttributesClass()
{
    hkClass_ctor(hkCustomAttributesClass, "hkCustomAttributes", 0, 16, 0, 0, 0, 0, hkCustomAttributes_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkCustomAttributesClass
