// Functions of Havok/behavior/behavior/classes/reflections/hkbGetUpModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <windows.h>
#include <intrin.h>
#include <cstdint>
#include <stdint.h>

// @f4 0x141de4220
namespace ns_finishLoadedObjecthkbGetUpModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbGetUpModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbGetUpModifier(void* apThis)
{
	if (apThis)
		hkbGetUpModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbGetUpModifier

// @f4 0x141de4240
namespace ns_cleanupLoadedObjecthkbGetUpModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbGetUpModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbGetUpModifier

// @f4 0x141de4250
namespace ns_getVtablehkbGetUpModifier {
// src: PC_PDB_2019 0x141de4250
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbGetUpModifier
{
public:
	hkbGetUpModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x88];
};

void* getVtablehkbGetUpModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbGetUpModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkbGetUpModifier

// @f4 0x142afcad0
namespace ns_init_hkbGetUpModifierClass {
extern unsigned char hkbGetUpModifier_Members[];
extern const char hkbGetUpModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbGetUpModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbGetUpModifierClass()
{
    hkClass_ctor(hkbGetUpModifierClass, "hkbGetUpModifier", hkbModifierClass, 144, 0, 0, 0, 0, hkbGetUpModifier_Members, 9, hkbGetUpModifier_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbGetUpModifierClass

// @f4 0x142afcb40
namespace ns_init_hkbGetUpModifierTypeInfo {
extern const void* hkbGetUpModifierTypeInfo;
extern const void* hkbGetUpModifierTypeInfo_m_scopedName;
extern void (*hkbGetUpModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbGetUpModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbGetUpModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbGetUpModifierTypeInfo_m_size;
extern char str_hkbGetUpModifier[];
extern char str_hkbGetUpModifier_2[];
void* getVtablehkbGetUpModifier();
void finishLoadedObjecthkbGetUpModifier();
void cleanupLoadedObjecthkbGetUpModifier();

void init_hkbGetUpModifierTypeInfo()
{
	void* pResult = getVtablehkbGetUpModifier();
	hkbGetUpModifierTypeInfo = str_hkbGetUpModifier;
	hkbGetUpModifierTypeInfo_m_scopedName = str_hkbGetUpModifier_2;
	hkbGetUpModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbGetUpModifier;
	hkbGetUpModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbGetUpModifier;
	hkbGetUpModifierTypeInfo_m_vtable = pResult;
	hkbGetUpModifierTypeInfo_m_size = 0x90;
}
}   // namespace ns_init_hkbGetUpModifierTypeInfo
