// Functions of Havok/behavior/behavior/classes/reflections/hkbBlendingTransitionEffectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x141de0550
namespace ns_hkbBlendingTransitionEffect_staticClass {
extern unsigned char hkbBlendingTransitionEffectClass[];

void* hkbBlendingTransitionEffect_staticClass()
{
    return hkbBlendingTransitionEffectClass;
}
}   // namespace ns_hkbBlendingTransitionEffect_staticClass

// @f4 0x141de0560
namespace ns_finishLoadedObjecthkbBlendingTransitionEffect {
void hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbBlendingTransitionEffect(void* object)
{
    if (object != 0)
        hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbBlendingTransitionEffect

// @f4 0x141de0580
namespace ns_cleanupLoadedObjecthkbBlendingTransitionEffect {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbBlendingTransitionEffect(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbBlendingTransitionEffect

// @f4 0x141de0590
namespace ns_getVtablehkbBlendingTransitionEffect {
void hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(void* pObject, int flag);

void* getVtablehkbBlendingTransitionEffect()
{
    char object[0x140];
    hkbBlendingTransitionEffect_ctor_hkFinishLoadedObjectFlag(object, 0);
    return *(void**)object;
}
}   // namespace ns_getVtablehkbBlendingTransitionEffect

// @f4 0x142af9e60
namespace ns_init_hkbBlendingTransitionEffect_Members {
extern void* hkbBlendCurveUtilsBlendCurveEnum;
extern void* hkbBlendingTransitionEffectEndModeEnum;
extern void* hkbBlendingTransitionEffectFlagBitsEnum;
extern void* hkbBlendingTransitionEffect_Members_2_m_enum;
extern void* hkbBlendingTransitionEffect_Members_3_m_enum;
extern void* hkbBlendingTransitionEffect_Members_4_m_enum;

void* init_hkbBlendingTransitionEffect_Members()
{
    hkbBlendingTransitionEffect_Members_2_m_enum = hkbBlendingTransitionEffectFlagBitsEnum;
    hkbBlendingTransitionEffect_Members_3_m_enum = hkbBlendingTransitionEffectEndModeEnum;
    hkbBlendingTransitionEffect_Members_4_m_enum = hkbBlendCurveUtilsBlendCurveEnum;
    return hkbBlendCurveUtilsBlendCurveEnum;
}
}   // namespace ns_init_hkbBlendingTransitionEffect_Members

// @f4 0x142af9e90
namespace ns_init_hkbBlendingTransitionEffectClass {
extern unsigned char hkbBlendingTransitionEffectEnums[];
extern unsigned char hkbBlendingTransitionEffect_Default[];
extern unsigned char hkbBlendingTransitionEffect_Members[];
extern unsigned char hkbTransitionEffectClass[];
extern unsigned char hkbBlendingTransitionEffectClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbBlendingTransitionEffectClass()
{
    hkClass_ctor(hkbBlendingTransitionEffectClass, "hkbBlendingTransitionEffect", hkbTransitionEffectClass, 320, 0, 0, hkbBlendingTransitionEffectEnums, 2, hkbBlendingTransitionEffect_Members, 19, hkbBlendingTransitionEffect_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbBlendingTransitionEffectClass

// @f4 0x142af9f10
namespace ns_init_hkbBlendingTransitionEffectTypeInfo {
extern const char* hkbBlendingTransitionEffectTypeInfo;
extern const char* hkbBlendingTransitionEffectTypeInfo_m_scopedName;
extern void* hkbBlendingTransitionEffectTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbBlendingTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbBlendingTransitionEffectTypeInfo_m_vtable;
extern unsigned __int64 hkbBlendingTransitionEffectTypeInfo_m_size;
void* getVtablehkbBlendingTransitionEffect();
void finishLoadedObjecthkbBlendingTransitionEffect(void* apObject);
void cleanupLoadedObjecthkbBlendingTransitionEffect(void* apObject);

void init_hkbBlendingTransitionEffectTypeInfo()
{
	void* pType = getVtablehkbBlendingTransitionEffect();
	hkbBlendingTransitionEffectTypeInfo = "hkbBlendingTransitionEffect";
	hkbBlendingTransitionEffectTypeInfo_m_scopedName = "!hkbBlendingTransitionEffect";
	hkbBlendingTransitionEffectTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBlendingTransitionEffect;
	hkbBlendingTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBlendingTransitionEffect;
	hkbBlendingTransitionEffectTypeInfo_m_vtable = pType;
	hkbBlendingTransitionEffectTypeInfo_m_size = 0x140;
}
}   // namespace ns_init_hkbBlendingTransitionEffectTypeInfo
