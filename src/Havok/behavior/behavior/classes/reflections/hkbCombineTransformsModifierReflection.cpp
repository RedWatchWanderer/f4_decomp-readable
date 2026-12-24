// Functions of Havok/behavior/behavior/classes/reflections/hkbCombineTransformsModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de0cd0
namespace ns_hkbCombineTransformsModifier_staticClass {
extern unsigned char hkbCombineTransformsModifierClass[];

void* hkbCombineTransformsModifier_staticClass()
{
    return hkbCombineTransformsModifierClass;
}
}   // namespace ns_hkbCombineTransformsModifier_staticClass

// @f4 0x141de0ce0
namespace ns_finishLoadedObjecthkbCombineTransformsModifier {
void hkbCombineTransformsModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbCombineTransformsModifier(void* object)
{
    if (object != 0)
        hkbCombineTransformsModifier_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbCombineTransformsModifier

// @f4 0x141de0d00
namespace ns_cleanupLoadedObjecthkbCombineTransformsModifier {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbCombineTransformsModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbCombineTransformsModifier

// @f4 0x141de0d10
namespace ns_getVtablehkbCombineTransformsModifier {
// src: REASONED 0x141de0d10
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkbCombineTransformsModifier
{
public:
	hkbCombineTransformsModifier(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0xc8];
};

void* getVtablehkbCombineTransformsModifier()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkbCombineTransformsModifier obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkbCombineTransformsModifier

// @f4 0x142afa5e0
namespace ns_init_hkbCombineTransformsModifierClass {
extern unsigned char hkbCombineTransformsModifierClass_Members[];
extern const char hkbCombineTransformsModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbCombineTransformsModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, int);

void init_hkbCombineTransformsModifierClass()
{
    hkClass_ctor(hkbCombineTransformsModifierClass, "hkbCombineTransformsModifier", hkbModifierClass, 208, 0, 0, 0, 0, hkbCombineTransformsModifierClass_Members, 9, hkbCombineTransformsModifier_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbCombineTransformsModifierClass

// @f4 0x142afa650
namespace ns_init_hkbCombineTransformsModifierTypeInfo {
extern const void* hkbCombineTransformsModifierTypeInfo;
extern const void* hkbCombineTransformsModifierTypeInfo_m_scopedName;
extern void (*hkbCombineTransformsModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbCombineTransformsModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbCombineTransformsModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbCombineTransformsModifierTypeInfo_m_size;
extern char str_hkbCombineTransformsModifier[];
extern char str_hkbCombineTransformsModifier_2[];
void* getVtablehkbCombineTransformsModifier();
void finishLoadedObjecthkbCombineTransformsModifier();
void cleanupLoadedObjecthkbCombineTransformsModifier();

void init_hkbCombineTransformsModifierTypeInfo()
{
	void* pResult = getVtablehkbCombineTransformsModifier();
	hkbCombineTransformsModifierTypeInfo = str_hkbCombineTransformsModifier;
	hkbCombineTransformsModifierTypeInfo_m_scopedName = str_hkbCombineTransformsModifier_2;
	hkbCombineTransformsModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbCombineTransformsModifier;
	hkbCombineTransformsModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbCombineTransformsModifier;
	hkbCombineTransformsModifierTypeInfo_m_vtable = pResult;
	hkbCombineTransformsModifierTypeInfo_m_size = 0xd0;
}
}   // namespace ns_init_hkbCombineTransformsModifierTypeInfo
