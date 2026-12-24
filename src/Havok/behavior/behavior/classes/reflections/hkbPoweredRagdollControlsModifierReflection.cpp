// Functions of Havok/behavior/behavior/classes/reflections/hkbPoweredRagdollControlsModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5ce0
namespace ns_hkbPoweredRagdollControlsModifier_staticClass {
extern unsigned char hkbPoweredRagdollControlsModifierClass[];

void* hkbPoweredRagdollControlsModifier_staticClass()
{
    return hkbPoweredRagdollControlsModifierClass;
}
}   // namespace ns_hkbPoweredRagdollControlsModifier_staticClass

// @f4 0x141de5cf0
namespace ns_finishLoadedObjecthkbPoweredRagdollControlsModifier {
void hkbPoweredRagdollControlsModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbPoweredRagdollControlsModifier(void* object)
{
    if (object != 0)
        hkbPoweredRagdollControlsModifier_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbPoweredRagdollControlsModifier

// @f4 0x141de5d10
namespace ns_cleanupLoadedObjecthkbPoweredRagdollControlsModifier {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbPoweredRagdollControlsModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbPoweredRagdollControlsModifier

// @f4 0x141de5d20
namespace ns_getVtablehkbPoweredRagdollControlsModifier {
class hkFinishLoadedObjectFlag
{
public:
    int m_flag;
};

struct hkbPoweredRagdollControlsModifier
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
    __int64 m_field13;
    __int64 m_field14;
    __int64 m_field15;
    __int64 m_field16;
    __int64 m_field17;
    __int64 m_field18;

    hkbPoweredRagdollControlsModifier(hkFinishLoadedObjectFlag f);
};

// src: PC_PDB_2019 0x141de5d20
void* getVtablehkbPoweredRagdollControlsModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbPoweredRagdollControlsModifier u(flag);
    return u.m_vtable;
}
}   // namespace ns_getVtablehkbPoweredRagdollControlsModifier

// @f4 0x142afe4b0
namespace ns_init_hkbPoweredRagdollControlsModifierClass {
extern unsigned char hkbPoweredRagdollControlsModifier_Default[];
extern unsigned char hkbPoweredRagdollControlsModifierClass_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbPoweredRagdollControlsModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbPoweredRagdollControlsModifierClass()
{
    hkClass_ctor(hkbPoweredRagdollControlsModifierClass, "hkbPoweredRagdollControlsModifier", hkbModifierClass, 160, 0, 0, 0, 0, hkbPoweredRagdollControlsModifierClass_Members, 5, hkbPoweredRagdollControlsModifier_Default, 0, 0, 6);
}
}   // namespace ns_init_hkbPoweredRagdollControlsModifierClass

// @f4 0x142afe520
namespace ns_init_hkbPoweredRagdollControlsModifierTypeInfo {
extern const void* hkbPoweredRagdollControlsModifierTypeInfo;
extern const void* hkbPoweredRagdollControlsModifierTypeInfo_m_scopedName;
extern void (*hkbPoweredRagdollControlsModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbPoweredRagdollControlsModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbPoweredRagdollControlsModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbPoweredRagdollControlsModifierTypeInfo_m_size;
extern char str_hkbPoweredRagdollControlsModifier[];
extern char str_hkbPoweredRagdollControlsModifier_2[];
void* getVtablehkbPoweredRagdollControlsModifier();
void finishLoadedObjecthkbPoweredRagdollControlsModifier();
void cleanupLoadedObjecthkbPoweredRagdollControlsModifier();

void init_hkbPoweredRagdollControlsModifierTypeInfo()
{
	void* pResult = getVtablehkbPoweredRagdollControlsModifier();
	hkbPoweredRagdollControlsModifierTypeInfo = str_hkbPoweredRagdollControlsModifier;
	hkbPoweredRagdollControlsModifierTypeInfo_m_scopedName = str_hkbPoweredRagdollControlsModifier_2;
	hkbPoweredRagdollControlsModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbPoweredRagdollControlsModifier;
	hkbPoweredRagdollControlsModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbPoweredRagdollControlsModifier;
	hkbPoweredRagdollControlsModifierTypeInfo_m_vtable = pResult;
	hkbPoweredRagdollControlsModifierTypeInfo_m_size = 0xa0;
}
}   // namespace ns_init_hkbPoweredRagdollControlsModifierTypeInfo
