// Functions of Havok/behavior/behavior/classes/reflections/hkbDelayedModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de1850
namespace ns_finishLoadedObjecthkbDelayedModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbDelayedModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbDelayedModifier(void* apThis)
{
	if (apThis)
		hkbDelayedModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbDelayedModifier

// @f4 0x141de1870
namespace ns_cleanupLoadedObjecthkbDelayedModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDelayedModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbDelayedModifier

// @f4 0x141de1880
namespace ns_getVtablehkbDelayedModifier {
// The flag a Havok object constructor is given for a plain construction.
class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag() : m_flag(0) {}

    int m_flag;   // 0x00
};

// A behavior graph modifier: the first member is its table pointer.
class hkbDelayedModifier
{
public:
    hkbDelayedModifier(hkFinishLoadedObjectFlag finishLoadedObjectFlag);

    void* m_first;            // 0x00
    uint8_t m_rest[0x60];     // 0x08
};

// src: PC_PDB_2019 0x141de1880
void* getVtablehkbDelayedModifier()
{
    hkbDelayedModifier obj((hkFinishLoadedObjectFlag()));
    return obj.m_first;
}
}   // namespace ns_getVtablehkbDelayedModifier

// @f4 0x142afb180
namespace ns_init_hkbDelayedModifierClass {
extern unsigned char hkbDelayedModifier_Members[];
extern unsigned char hkbDelayedModifier_Default[];
extern unsigned char hkbDelayedModifierClass[];
extern unsigned char hkbModifierWrapperClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbDelayedModifierClass()
{
    hkClass_ctor(hkbDelayedModifierClass, "hkbDelayedModifier", hkbModifierWrapperClass, 112, 0, 0, 0, 0, hkbDelayedModifier_Members, 4, hkbDelayedModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbDelayedModifierClass

// @f4 0x142afb1f0
namespace ns_init_hkbDelayedModifierTypeInfo {
struct HavokTypeInfo
{
    const char* name;
    const char* scopedName;
    void (*finishLoadedObject)(void*, int);
    void (*cleanupLoadedObject)(void*);
    const void* vtable;
    size_t size;
};

extern HavokTypeInfo hkbDelayedModifierTypeInfo;
const void* getVtablehkbDelayedModifier();
void finishLoadedObjecthkbDelayedModifier(void* object, int finishing);
void cleanupLoadedObjecthkbDelayedModifier(void* object);

void init_hkbDelayedModifierTypeInfo()
{
    const void* vtable = getVtablehkbDelayedModifier();
    hkbDelayedModifierTypeInfo.name = "hkbDelayedModifier";
    hkbDelayedModifierTypeInfo.scopedName = "!hkbDelayedModifier";
    hkbDelayedModifierTypeInfo.finishLoadedObject = finishLoadedObjecthkbDelayedModifier;
    hkbDelayedModifierTypeInfo.cleanupLoadedObject = cleanupLoadedObjecthkbDelayedModifier;
    hkbDelayedModifierTypeInfo.vtable = vtable;
    hkbDelayedModifierTypeInfo.size = 0x70;
}
}   // namespace ns_init_hkbDelayedModifierTypeInfo
