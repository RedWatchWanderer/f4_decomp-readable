// Functions of Havok/animation/animation/classes/reflections/hkaBoneReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141a6a440
namespace ns_finishLoadedObjecthkaBone {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkaBone(void* object)
{
    if (object != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkaBone

// @f4 0x141a6a460
namespace ns_cleanupLoadedObjecthkaBone {
void hkStringPtr_dtor();

void cleanupLoadedObjecthkaBone(void)
{
    hkStringPtr_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkaBone

// @f4 0x141a6a470
namespace ns_hkaBone_ctor_hkFinishLoadedObjectFlag {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkaBone_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}
}   // namespace ns_hkaBone_ctor_hkFinishLoadedObjectFlag

// @f4 0x142ae80a0
namespace ns_init_hkaBoneClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkaBoneClass;
extern hkClassMember const hkaBoneClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaBone"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaBone()
{
    hkClass_ctor(&hkaBoneClass, "hkaBone", 0, 0x10, 0, 0, 0, 0, hkaBoneClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaBoneClass
