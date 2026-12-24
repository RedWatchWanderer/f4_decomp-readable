// Functions of Havok/behavior/behavior/classes/reflections/hkbSetWorldFromModelModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x141de70f0
namespace ns_hkbSetWorldFromModelModifier_staticClass {
extern unsigned char hkbSetWorldFromModelModifierClass[];

void* hkbSetWorldFromModelModifier_staticClass()
{
    return hkbSetWorldFromModelModifierClass;
}
}   // namespace ns_hkbSetWorldFromModelModifier_staticClass

// @f4 0x141de7120
namespace ns_cleanupLoadedObjecthkbSetWorldFromModelModifier {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbSetWorldFromModelModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbSetWorldFromModelModifier

// @f4 0x141de7130
namespace ns_getVtablehkbSetWorldFromModelModifier {
// src: PC_PDB_2019 0x141de7130
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbSetWorldFromModelModifier
{
public:
	hkbSetWorldFromModelModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x88];
};

void* getVtablehkbSetWorldFromModelModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbSetWorldFromModelModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkbSetWorldFromModelModifier

// @f4 0x142aff330
namespace ns_init_hkbSetWorldFromModelModifierClass {
extern unsigned char hkbSetWorldFromModelModifierClass_Members[];
extern unsigned char hkbSetWorldFromModelModifier_Default[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbSetWorldFromModelModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbSetWorldFromModelModifierClass()
{
    hkClass_ctor(hkbSetWorldFromModelModifierClass, "hkbSetWorldFromModelModifier", hkbModifierClass_2, 144, 0, 0, 0, 0, hkbSetWorldFromModelModifierClass_Members, 4, hkbSetWorldFromModelModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbSetWorldFromModelModifierClass

// @f4 0x142aff3a0
namespace ns_init_hkbSetWorldFromModelModifierTypeInfo {
extern const void* hkbSetWorldFromModelModifierTypeInfo;
extern const void* hkbSetWorldFromModelModifierTypeInfo_m_scopedName;
extern void (*hkbSetWorldFromModelModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbSetWorldFromModelModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbSetWorldFromModelModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbSetWorldFromModelModifierTypeInfo_m_size;
extern char string_2056[];
extern char string_2057[];
void* getVtablehkbSetWorldFromModelModifier_hkbSetWorldFromModelModifierReflection();
void finishLoadedObjecthkbSetWorldFromModelModifier_hkbSetWorldFromModelModifierReflection();
void cleanupLoadedObjecthkbSetWorldFromModelModifier();

void init_hkbSetWorldFromModelModifierTypeInfo()
{
	void* pResult = getVtablehkbSetWorldFromModelModifier_hkbSetWorldFromModelModifierReflection();
	hkbSetWorldFromModelModifierTypeInfo = string_2056;
	hkbSetWorldFromModelModifierTypeInfo_m_scopedName = string_2057;
	hkbSetWorldFromModelModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbSetWorldFromModelModifier_hkbSetWorldFromModelModifierReflection;
	hkbSetWorldFromModelModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbSetWorldFromModelModifier;
	hkbSetWorldFromModelModifierTypeInfo_m_vtable = pResult;
	hkbSetWorldFromModelModifierTypeInfo_m_size = 0x90;
}
}   // namespace ns_init_hkbSetWorldFromModelModifierTypeInfo
