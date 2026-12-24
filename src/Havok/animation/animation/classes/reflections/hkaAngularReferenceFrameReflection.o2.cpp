// Functions of Havok/animation/animation/classes/reflections/hkaAngularReferenceFrameReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142b13c40
namespace ns_init_hkaAngularReferenceFrameClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkaAngularReferenceFrameClass;
extern const hkClass hkaParameterizedReferenceFrameClass;
extern const hkClassMember hkaAngularReferenceFrameClass_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkaAngularReferenceFrameClass()
{
    hkClass_ctor(&hkaAngularReferenceFrameClass, "hkaAngularReferenceFrame", &hkaParameterizedReferenceFrameClass, 0x70,
        0, 0, 0, 0, hkaAngularReferenceFrameClass_Members, 2, 0, 0, 0, 0);
}
}   // namespace ns_init_hkaAngularReferenceFrameClass

// @f4 0x142b13cb0
namespace ns_init_hkaAngularReferenceFrameTypeInfo {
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

extern hkTypeInfo hkaAngularReferenceFrameTypeInfo;
const void* getVtablehkaAngularReferenceFrame_hkaAngularReferenceFrameReflection();
void finishLoadedObjecthkaAngularReferenceFrame(void* object, int finishing);
void cleanupLoadedObjecthkaAngularReferenceFrame(void* object);

// src: string ("hkaAngularReferenceFrame" type info registration)
void InitTypeInfo_hkaAngularReferenceFrame()
{
    const void* vtable = getVtablehkaAngularReferenceFrame_hkaAngularReferenceFrameReflection();
    hkaAngularReferenceFrameTypeInfo.typeName = "hkaAngularReferenceFrame";
    hkaAngularReferenceFrameTypeInfo.scopedName = "!hkaAngularReferenceFrame";
    hkaAngularReferenceFrameTypeInfo.finishLoadedObject = finishLoadedObjecthkaAngularReferenceFrame;
    hkaAngularReferenceFrameTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkaAngularReferenceFrame;
    hkaAngularReferenceFrameTypeInfo.vtable = vtable;
    hkaAngularReferenceFrameTypeInfo.size = 0x70;
}
}   // namespace ns_init_hkaAngularReferenceFrameTypeInfo
