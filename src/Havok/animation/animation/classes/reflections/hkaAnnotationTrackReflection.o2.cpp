// Functions of Havok/animation/animation/classes/reflections/hkaAnnotationTrackReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae7dd0
namespace ns_init_hkaAnnotationTrackAnnotationClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkaAnnotationTrackAnnotationClass;
extern hkClassMember const hkaAnnotationTrack_AnnotationClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaAnnotationTrackAnnotation"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaAnnotationTrackAnnotation()
{
    hkClass_ctor(&hkaAnnotationTrackAnnotationClass, "hkaAnnotationTrackAnnotation", 0, 0x10, 0, 0, 0, 0, hkaAnnotationTrack_AnnotationClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaAnnotationTrackAnnotationClass

// @f4 0x142ae7e30
namespace ns_init_hkaAnnotationTrackClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;

extern hkClass hkaAnnotationTrackClass;
extern hkClassMember const hkaAnnotationTrackClass_Members[];

// Constructs an hkClass in place (Havok reflection: name, parent, size, interfaces, enums, members, defaults,
// attributes, flags, version).
void hkClass_ctor(hkClass* cls, const char* className, const hkClass* parentClass, int objectSizeInBytes,
                   const hkClass* const* implementedInterfaces, int numImplementedInterfaces,
                   const hkClassEnum* declaredEnums, int numDeclaredEnums,
                   const hkClassMember* declaredMembers, int numDeclaredMembers,
                   const void* defaults, const hkCustomAttributes* attributes, uint32_t flags, uint32_t version);

// src: string in the exe ("hkaAnnotationTrack"); named like the bound hkClassInit_ siblings
void hkClassInit_hkaAnnotationTrack()
{
    hkClass_ctor(&hkaAnnotationTrackClass, "hkaAnnotationTrack", 0, 0x18, 0, 0, 0, 0, hkaAnnotationTrackClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaAnnotationTrackClass
