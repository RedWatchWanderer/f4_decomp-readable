// Functions of Havok/behavior/behavior/classes/reflections/hkbEventDrivenModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141de26e0
namespace ns_finishLoadedObjecthkbEventDrivenModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbEventDrivenModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbEventDrivenModifier(void* apThis)
{
	if (apThis)
		hkbEventDrivenModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbEventDrivenModifier

// @f4 0x141de2700
namespace ns_cleanupLoadedObjecthkbEventDrivenModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEventDrivenModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEventDrivenModifier

// @f4 0x141de2710
namespace ns_getVtablehkbEventDrivenModifier {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbEventDrivenModifier
{
    void* m_vtable;
    __int64 m_field1;
    __int64 m_field2;
    __int64 m_field3;
    __int64 m_field4;
    __int64 m_field5;
    __int64 m_field6;
    __int64 m_field7;
    __int64 m_field8;
    __int64 m_field9;
    __int64 m_field10;
    __int64 m_field11;
    __int64 m_field12;

    hkbEventDrivenModifier(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de2710
void* getVtablehkbEventDrivenModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbEventDrivenModifier u(flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkbEventDrivenModifier

// @f4 0x142afbad0
namespace ns_init_hkbEventDrivenModifierClass {
extern unsigned char hkbEventDrivenModifier_Members[];
extern unsigned char hkbEventDrivenModifier_Default[];
extern unsigned char hkbEventDrivenModifierClass[];
extern unsigned char hkbModifierWrapperClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbEventDrivenModifierClass()
{
    hkClass_ctor(hkbEventDrivenModifierClass, "hkbEventDrivenModifier", hkbModifierWrapperClass, 112, 0, 0, 0, 0, hkbEventDrivenModifier_Members, 4, hkbEventDrivenModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbEventDrivenModifierClass

// @f4 0x142afbb40
namespace ns_init_hkbEventDrivenModifierTypeInfo {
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

extern hkTypeInfo hkbEventDrivenModifierTypeInfo;
const void* getVtablehkbEventDrivenModifier();
void finishLoadedObjecthkbEventDrivenModifier(void* object, int finishing);
void cleanupLoadedObjecthkbEventDrivenModifier(void* object);

// src: string ("hkbEventDrivenModifier" type info registration)
void InitTypeInfo_hkbEventDrivenModifier()
{
    const void* vtable = getVtablehkbEventDrivenModifier();
    hkbEventDrivenModifierTypeInfo.typeName = "hkbEventDrivenModifier";
    hkbEventDrivenModifierTypeInfo.scopedName = "!hkbEventDrivenModifier";
    hkbEventDrivenModifierTypeInfo.finishLoadedObject = finishLoadedObjecthkbEventDrivenModifier;
    hkbEventDrivenModifierTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbEventDrivenModifier;
    hkbEventDrivenModifierTypeInfo.vtable = vtable;
    hkbEventDrivenModifierTypeInfo.size = 0x70;
}
}   // namespace ns_init_hkbEventDrivenModifierTypeInfo
