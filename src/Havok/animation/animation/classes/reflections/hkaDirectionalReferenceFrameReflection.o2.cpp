// Functions of Havok/animation/animation/classes/reflections/hkaDirectionalReferenceFrameReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b13eb0
namespace ns_init_hkaDirectionalReferenceFrameClass {
extern unsigned char hkaDirectionalReferenceFrameClass_Members[];
extern unsigned char hkaParameterizedReferenceFrameClass[];
extern unsigned char hkaDirectionalReferenceFrameClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkaDirectionalReferenceFrameClass()
{
    hkClass_ctor(hkaDirectionalReferenceFrameClass, "hkaDirectionalReferenceFrame", hkaParameterizedReferenceFrameClass, 112, 0, 0, 0, 0, hkaDirectionalReferenceFrameClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaDirectionalReferenceFrameClass

// @f4 0x142b13f20
namespace ns_init_hkaDirectionalReferenceFrameTypeInfo {
// Havok's per-class type information record.
struct hkTypeInfo
{
    const char* typeName;
    const char* scopedName;
    void (*finishLoadedObject)(void* object, int finishing);
    void (*cleanupLoadedObject)(void* object);
    const void* vtable;
    unsigned __int64 size;
};

extern hkTypeInfo hkaDirectionalReferenceFrameTypeInfo;
const void* getVtablehkaDirectionalReferenceFrame_hkaDirectionalReferenceFrameReflection();
void finishLoadedObjecthkaDirectionalReferenceFrame(void* object, int finishing);
void cleanupLoadedObjecthkaDirectionalReferenceFrame(void* object);

// src: string ("hkaDirectionalReferenceFrame" type info registration)
void InitTypeInfo_hkaDirectionalReferenceFrame()
{
    const void* vtable = getVtablehkaDirectionalReferenceFrame_hkaDirectionalReferenceFrameReflection();
    hkaDirectionalReferenceFrameTypeInfo.typeName = "hkaDirectionalReferenceFrame";
    hkaDirectionalReferenceFrameTypeInfo.scopedName = "!hkaDirectionalReferenceFrame";
    hkaDirectionalReferenceFrameTypeInfo.finishLoadedObject = finishLoadedObjecthkaDirectionalReferenceFrame;
    hkaDirectionalReferenceFrameTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkaDirectionalReferenceFrame;
    hkaDirectionalReferenceFrameTypeInfo.vtable = vtable;
    hkaDirectionalReferenceFrameTypeInfo.size = 0x70;
}
}   // namespace ns_init_hkaDirectionalReferenceFrameTypeInfo
