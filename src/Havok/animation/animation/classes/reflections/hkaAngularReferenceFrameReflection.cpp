// Functions of Havok/animation/animation/classes/reflections/hkaAngularReferenceFrameReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>
#include <intrin.h>
#include <cstdint>

// @f4 0x141e12690
namespace ns_hkaAngularReferenceFrame_staticClass {
extern unsigned char hkaAngularReferenceFrameClass[];

void* hkaAngularReferenceFrame_staticClass()
{
    return hkaAngularReferenceFrameClass;
}
}   // namespace ns_hkaAngularReferenceFrame_staticClass

// @f4 0x141e126a0
namespace ns_finishLoadedObjecthkaAngularReferenceFrame {
void hkaAngularReferenceFrame_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkaAngularReferenceFrame(void* object)
{
    if (object != 0)
        hkaAngularReferenceFrame_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkaAngularReferenceFrame

// @f4 0x141e126c0
namespace ns_cleanupLoadedObjecthkaAngularReferenceFrame {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkaAngularReferenceFrame(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkaAngularReferenceFrame

// @f4 0x141e126d0
namespace ns_getVtablehkaAngularReferenceFrame {
class hkFinishLoadedObjectFlag {
public:
    int m_finishing;
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
};

class hkaAngularReferenceFrame {
public:
    hkaAngularReferenceFrame(hkFinishLoadedObjectFlag flag);
    char m_pad[0x70];
};

// src: PC_PDB_2019 0x141e126d0
const void* getVtablehkaAngularReferenceFrame() {
    hkFinishLoadedObjectFlag flag;
    hkaAngularReferenceFrame u(flag);
    return *reinterpret_cast<void**>(&u);
}
}   // namespace ns_getVtablehkaAngularReferenceFrame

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
const void* getVtablehkaAngularReferenceFrame();
void finishLoadedObjecthkaAngularReferenceFrame(void* object, int finishing);
void cleanupLoadedObjecthkaAngularReferenceFrame(void* object);

// src: string ("hkaAngularReferenceFrame" type info registration)
void InitTypeInfo_hkaAngularReferenceFrame()
{
    const void* vtable = getVtablehkaAngularReferenceFrame();
    hkaAngularReferenceFrameTypeInfo.typeName = "hkaAngularReferenceFrame";
    hkaAngularReferenceFrameTypeInfo.scopedName = "!hkaAngularReferenceFrame";
    hkaAngularReferenceFrameTypeInfo.finishLoadedObject = finishLoadedObjecthkaAngularReferenceFrame;
    hkaAngularReferenceFrameTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkaAngularReferenceFrame;
    hkaAngularReferenceFrameTypeInfo.vtable = vtable;
    hkaAngularReferenceFrameTypeInfo.size = 0x70;
}
}   // namespace ns_init_hkaAngularReferenceFrameTypeInfo
