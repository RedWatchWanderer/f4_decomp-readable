// Functions of Havok/animation/animation/classes/reflections/hkaAnnotationTrackReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>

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
