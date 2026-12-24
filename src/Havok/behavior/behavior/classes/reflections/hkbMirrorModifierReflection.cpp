// Functions of Havok/behavior/behavior/classes/reflections/hkbMirrorModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de56d0
namespace ns_finishLoadedObjecthkbMirrorModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbMirrorModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbMirrorModifier(void* apThis)
{
	if (apThis)
		hkbMirrorModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbMirrorModifier

// @f4 0x141de56f0
namespace ns_cleanupLoadedObjecthkbMirrorModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbMirrorModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbMirrorModifier

// @f4 0x141de5700
namespace ns_getVtablehkbMirrorModifier {
// src: REASONED - constructs an hkbMirrorModifier on the stack (zeroed finish flag) and returns the
// pointer-sized field at its start.

class hkFinishLoadedObjectFlag
{
public:
    unsigned char m_flag;   // 0x00
};

class hkbMirrorModifier
{
public:
    hkbMirrorModifier(hkFinishLoadedObjectFlag flag);

    void *m_first;          // 0x00
    __int64 m_rest[0xa];    // 0x08
};

void *getVtablehkbMirrorModifier()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkbMirrorModifier tmp(flag);
    return tmp.m_first;
}
}   // namespace ns_getVtablehkbMirrorModifier

// @f4 0x142afdd40
namespace ns_init_hkbMirrorModifierClass {
extern unsigned char hkbMirrorModifierClass_Members[];
extern unsigned char hkbMirrorModifier_Default[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbMirrorModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbMirrorModifierClass()
{
    hkClass_ctor(hkbMirrorModifierClass, "hkbMirrorModifier", hkbModifierClass_2, 96, 0, 0, 0, 0, hkbMirrorModifierClass_Members, 1, hkbMirrorModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbMirrorModifierClass

// @f4 0x142afddb0
namespace ns_init_hkbMirrorModifierTypeInfo {
extern const char* hkbMirrorModifierTypeInfo;
extern const char* hkbMirrorModifierTypeInfo_m_scopedName;
extern void* hkbMirrorModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbMirrorModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbMirrorModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbMirrorModifierTypeInfo_m_size;
void* getVtablehkbMirrorModifier();
void finishLoadedObjecthkbMirrorModifier(void* apObject);
void cleanupLoadedObjecthkbMirrorModifier(void* apObject);

void init_hkbMirrorModifierTypeInfo()
{
	void* pType = getVtablehkbMirrorModifier();
	hkbMirrorModifierTypeInfo = "hkbMirrorModifier";
	hkbMirrorModifierTypeInfo_m_scopedName = "!hkbMirrorModifier";
	hkbMirrorModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbMirrorModifier;
	hkbMirrorModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbMirrorModifier;
	hkbMirrorModifierTypeInfo_m_vtable = pType;
	hkbMirrorModifierTypeInfo_m_size = 0x60;
}
}   // namespace ns_init_hkbMirrorModifierTypeInfo
