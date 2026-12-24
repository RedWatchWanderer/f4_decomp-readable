// Functions of Havok/behavior/behavior/classes/reflections/hkbDampingModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x141de16b0
namespace ns_finishLoadedObjecthkbDampingModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbDampingModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbDampingModifier(void* apThis)
{
	if (apThis)
		hkbDampingModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbDampingModifier

// @f4 0x141de16d0
namespace ns_cleanupLoadedObjecthkbDampingModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbDampingModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbDampingModifier

// @f4 0x141de16e0
namespace ns_getVtablehkbDampingModifier {
void hkbDampingModifier_ctor_hkFinishLoadedObjectFlag(void* out, int value);

void* getVtablehkbDampingModifier()
{
    uint8_t buffer[0xb8];
    hkbDampingModifier_ctor_hkFinishLoadedObjectFlag(buffer, 0);
    return *(void**)buffer;
}
}   // namespace ns_getVtablehkbDampingModifier

// @f4 0x142afafe0
namespace ns_init_hkbDampingModifierClass {
extern unsigned char hkbDampingModifier_Members[];
extern const char hkbDampingModifier_Default[];
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbDampingModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, const char*, int64_t, int, uint32_t);

void init_hkbDampingModifierClass()
{
    hkClass_ctor(hkbDampingModifierClass, "hkbDampingModifier", hkbModifierClass_2, 192, 0, 0, 0, 0, hkbDampingModifier_Members, 13, hkbDampingModifier_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbDampingModifierClass

// @f4 0x142afb050
namespace ns_init_hkbDampingModifierTypeInfo {
extern const char* hkbDampingModifierTypeInfo;
extern const char* hkbDampingModifierTypeInfo_m_scopedName;
extern void* hkbDampingModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbDampingModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbDampingModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbDampingModifierTypeInfo_m_size;
void* getVtablehkbDampingModifier();
void finishLoadedObjecthkbDampingModifier(void* apObject);
void cleanupLoadedObjecthkbDampingModifier(void* apObject);

void init_hkbDampingModifierTypeInfo()
{
	void* pType = getVtablehkbDampingModifier();
	hkbDampingModifierTypeInfo = "hkbDampingModifier";
	hkbDampingModifierTypeInfo_m_scopedName = "!hkbDampingModifier";
	hkbDampingModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbDampingModifier;
	hkbDampingModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbDampingModifier;
	hkbDampingModifierTypeInfo_m_vtable = pType;
	hkbDampingModifierTypeInfo_m_size = 0xc0;
}
}   // namespace ns_init_hkbDampingModifierTypeInfo
