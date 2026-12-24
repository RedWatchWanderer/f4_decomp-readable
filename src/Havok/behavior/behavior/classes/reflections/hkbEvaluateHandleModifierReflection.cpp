// Functions of Havok/behavior/behavior/classes/reflections/hkbEvaluateHandleModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x141de2670
namespace ns_finishLoadedObjecthkbEvaluateHandleModifier {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkbEvaluateHandleModifier_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkbEvaluateHandleModifier(void* apThis)
{
	if (apThis)
		hkbEvaluateHandleModifier_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkbEvaluateHandleModifier

// @f4 0x141de2690
namespace ns_cleanupLoadedObjecthkbEvaluateHandleModifier {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEvaluateHandleModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEvaluateHandleModifier

// @f4 0x141de26a0
namespace ns_getVtablehkbEvaluateHandleModifier {
void hkbEvaluateHandleModifier_ctor_hkFinishLoadedObjectFlag(void* buffer, uint32_t flags);

void* getVtablehkbEvaluateHandleModifier()
{
    uint8_t buffer[0xF0];
    hkbEvaluateHandleModifier_ctor_hkFinishLoadedObjectFlag(buffer, 0);
    return *(void**)buffer;
}
}   // namespace ns_getVtablehkbEvaluateHandleModifier

// @f4 0x142afb9e0
namespace ns_init_hkbEvaluateHandleModifier_Members {
extern uint64_t hkbEvaluateHandleModifierHandleChangeModeEnum;
extern uint64_t hkbEvaluateHandleModifier_Members_6_m_enum;

void init_hkbEvaluateHandleModifier_Members()
{
    hkbEvaluateHandleModifier_Members_6_m_enum = hkbEvaluateHandleModifierHandleChangeModeEnum;
}
}   // namespace ns_init_hkbEvaluateHandleModifier_Members

// @f4 0x142afb9f0
namespace ns_init_hkbEvaluateHandleModifierClass {
extern unsigned char hkbEvaluateHandleModifierEnums[];
extern unsigned char hkbEvaluateHandleModifier_Default[];
extern unsigned char hkbEvaluateHandleModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbEvaluateHandleModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbEvaluateHandleModifierClass()
{
    hkClass_ctor(hkbEvaluateHandleModifierClass, "hkbEvaluateHandleModifier", hkbModifierClass, 240, 0, 0, hkbEvaluateHandleModifierEnums, 1, hkbEvaluateHandleModifier_Members, 12, hkbEvaluateHandleModifier_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbEvaluateHandleModifierClass

// @f4 0x142afba70
namespace ns_init_hkbEvaluateHandleModifierTypeInfo {
extern const char* hkbEvaluateHandleModifierTypeInfo;
extern const char* hkbEvaluateHandleModifierTypeInfo_m_scopedName;
extern void* hkbEvaluateHandleModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbEvaluateHandleModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbEvaluateHandleModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbEvaluateHandleModifierTypeInfo_m_size;
void* getVtablehkbEvaluateHandleModifier();
void finishLoadedObjecthkbEvaluateHandleModifier(void* apObject);
void cleanupLoadedObjecthkbEvaluateHandleModifier(void* apObject);

void init_hkbEvaluateHandleModifierTypeInfo()
{
	void* pType = getVtablehkbEvaluateHandleModifier();
	hkbEvaluateHandleModifierTypeInfo = "hkbEvaluateHandleModifier";
	hkbEvaluateHandleModifierTypeInfo_m_scopedName = "!hkbEvaluateHandleModifier";
	hkbEvaluateHandleModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbEvaluateHandleModifier;
	hkbEvaluateHandleModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbEvaluateHandleModifier;
	hkbEvaluateHandleModifierTypeInfo_m_vtable = pType;
	hkbEvaluateHandleModifierTypeInfo_m_size = 0xf0;
}
}   // namespace ns_init_hkbEvaluateHandleModifierTypeInfo
