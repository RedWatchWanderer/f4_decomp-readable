// Functions of Havok/animation/animation/classes/reflections/hkaAnnotationTrackReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>

// @f4 0x141a68d70
namespace ns_cleanupLoadedObjecthkaAnnotationTrackAnnotation {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_dtor(void*);

void cleanupLoadedObjecthkaAnnotationTrackAnnotation(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m8);
}
}   // namespace ns_cleanupLoadedObjecthkaAnnotationTrackAnnotation

// @f4 0x141a68da0
namespace ns_cleanupLoadedObjecthkaAnnotationTrack {
void hkaAnnotationTrack_dtor();

void cleanupLoadedObjecthkaAnnotationTrack(void)
{
    hkaAnnotationTrack_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkaAnnotationTrack

// @f4 0x141a68db0
namespace ns_hkArray_hkaAnnotationTrack_Annotation_hkContainerHeapAllocator_ctor {
// src: PC_PDB_2019 0x141a68db0  hkArrayBase<hkaAnnotationTrack::Annotation>::hkArrayBase<hkaAnnotationTrack::Annotation>(hkFinishLoadedObjectFlag f)
struct hkArray_hkaAnnotationTrack_Annotation_hkContainerHeapAllocator_ctor
{
    hkArray_hkaAnnotationTrack_Annotation_hkContainerHeapAllocator_ctor();
};

hkArray_hkaAnnotationTrack_Annotation_hkContainerHeapAllocator_ctor::hkArray_hkaAnnotationTrack_Annotation_hkContainerHeapAllocator_ctor()
{
}
}   // namespace ns_hkArray_hkaAnnotationTrack_Annotation_hkContainerHeapAllocator_ctor

// @f4 0x141a68dc0
namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_ctor {
// src: PC_PDB_2019 0x141a68dc0  hkArrayBase<hkaAnnotationTrack::Annotation>::hkArrayBase<hkaAnnotationTrack::Annotation>(hkFinishLoadedObjectFlag f)
struct hkArrayBase_hkaAnnotationTrack_Annotation_ctor
{
    hkArrayBase_hkaAnnotationTrack_Annotation_ctor();
};

hkArrayBase_hkaAnnotationTrack_Annotation_ctor::hkArrayBase_hkaAnnotationTrack_Annotation_ctor()
{
}
}   // namespace ns_hkArrayBase_hkaAnnotationTrack_Annotation_ctor

// @f4 0x141a68dd0
namespace ns_hkaAnnotationTrack_Annotation_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkaAnnotationTrack_Annotation_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(&apArg1->m8);
    return apArg1;
}
}   // namespace ns_hkaAnnotationTrack_Annotation_ctor_hkFinishLoadedObjectFlag

// @f4 0x141a68df0
namespace ns_hkaAnnotationTrack_ctor_hkFinishLoadedObjectFlag {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkaAnnotationTrack_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}
}   // namespace ns_hkaAnnotationTrack_ctor_hkFinishLoadedObjectFlag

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
