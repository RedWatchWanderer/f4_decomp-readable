// Functions of Havok/common/base/classes/reflections/hkRefCountedPropertiesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1bb0
namespace ns_init_hkRefCountedPropertiesClass {
extern unsigned char hkRefCountedProperties_Members[];
extern unsigned char hkRefCountedPropertiesEnums[];
extern unsigned char hkRefCountedPropertiesClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkRefCountedPropertiesClass()
{
    hkClass_ctor(hkRefCountedPropertiesClass, "hkRefCountedProperties", 0, 16, 0, 0, hkRefCountedPropertiesEnums, 1, hkRefCountedProperties_Members, 1, 0, 0, 0, 1);
}
}   // namespace ns_init_hkRefCountedPropertiesClass

// @f4 0x142ae1c20
namespace ns_init_hkRefCountedPropertiesEntryClass {
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

class hkClass
{
public:
    hkClass* hkClass_ctor(const char* name, const hkClass* parent, int size, const hkClass** interfaces,
                           int interfaceCount, const hkClassEnum* enums, int enumCount,
                           const hkClassMember* members, int memberCount, const void* defaults,
                           const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);
};

extern hkClass hkRefCountedPropertiesEntryClass;
extern const hkClassMember hkRefCountedProperties_EntryClass_Members[];

// Builds the reflection class for hkRefCountedPropertiesEntry: 16 bytes, three members, no parent.
void init_hkRefCountedPropertiesEntryClass()
{
    hkRefCountedPropertiesEntryClass.hkClass_ctor("hkRefCountedPropertiesEntry", 0, 16, 0, 0, 0, 0, hkRefCountedProperties_EntryClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkRefCountedPropertiesEntryClass
