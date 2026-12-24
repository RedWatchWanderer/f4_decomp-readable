// Functions of Havok/behavior/behavior/classes/reflections/hkbLookAtModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>

// @f4 0x141de5150
namespace ns_finishLoadedObjecthkbLookAtModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbLookAtModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbLookAtModifier(void* apThis)
{
	if (apThis)
		hkbLookAtModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbLookAtModifier

// @f4 0x141de5170
namespace ns_cleanupLoadedObjecthkbLookAtModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbLookAtModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbLookAtModifier

// @f4 0x141de5180
namespace ns_getVtablehkbLookAtModifier {
void hkbLookAtModifier_ctor_hkFinishLoadedObjectFlag(void* pObject, int flag);

void* getVtablehkbLookAtModifier()
{
    char object[0x100];
    hkbLookAtModifier_ctor_hkFinishLoadedObjectFlag(object, 0);
    return *(void**)object;
}
}   // namespace ns_getVtablehkbLookAtModifier

// @f4 0x142afd850
namespace ns_init_hkbLookAtModifierClass {
extern unsigned char hkbLookAtModifier_Members[];
extern const char hkbLookAtModifier_Default[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbLookAtModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbLookAtModifierClass()
{
    hkClass_ctor(hkbLookAtModifierClass, "hkbLookAtModifier", hkbModifierClass, 256, 0, 0, 0, 0, hkbLookAtModifier_Members, 20, hkbLookAtModifier_Default, 0, 0, 3);
}
}   // namespace ns_init_hkbLookAtModifierClass

// @f4 0x142afd8c0
namespace ns_init_hkbLookAtModifierTypeInfo {
extern const void* hkbLookAtModifierTypeInfo;
extern const void* hkbLookAtModifierTypeInfo_m_scopedName;
extern void (*hkbLookAtModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbLookAtModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbLookAtModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbLookAtModifierTypeInfo_m_size;
extern char str_hkbLookAtModifier[];
extern char str_hkbLookAtModifier_2[];
void* getVtablehkbLookAtModifier();
void finishLoadedObjecthkbLookAtModifier();
void cleanupLoadedObjecthkbLookAtModifier();

void init_hkbLookAtModifierTypeInfo()
{
	void* pResult = getVtablehkbLookAtModifier();
	hkbLookAtModifierTypeInfo = str_hkbLookAtModifier;
	hkbLookAtModifierTypeInfo_m_scopedName = str_hkbLookAtModifier_2;
	hkbLookAtModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbLookAtModifier;
	hkbLookAtModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbLookAtModifier;
	hkbLookAtModifierTypeInfo_m_vtable = pResult;
	hkbLookAtModifierTypeInfo_m_size = 0x100;
}
}   // namespace ns_init_hkbLookAtModifierTypeInfo
