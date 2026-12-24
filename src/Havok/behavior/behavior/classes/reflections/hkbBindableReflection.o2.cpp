// Functions of Havok/behavior/behavior/classes/reflections/hkbBindableReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae8640
namespace ns_init_hkbBindableClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkbBindableClass;
extern const hkClass hkReferencedObjectClass_2;
extern hkClassMember const hkbBindable_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkbBindable"); named like the bound hkClassInit_ siblings
void hkClassInit_hkbBindable()
{
    hkClass_ctor(&hkbBindableClass, "hkbBindable", &hkReferencedObjectClass_2, 0x30, 0, 0, 0, 0, hkbBindable_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbBindableClass
