// Functions of Havok/behavior/utilities/classes/reflections/hkbHoldFromBlendingTransitionEffectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b04b50
namespace ns_init_hkbHoldFromBlendingTransitionEffectClass {
extern unsigned char hkbHoldFromBlendingTransitionEffect_Members[];
extern unsigned char hkbHoldFromBlendingTransitionEffect_Default[];
extern unsigned char hkbBlendingTransitionEffectClass[];
extern unsigned char hkbHoldFromBlendingTransitionEffectClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, int);

void init_hkbHoldFromBlendingTransitionEffectClass()
{
    hkClass_ctor(hkbHoldFromBlendingTransitionEffectClass, "hkbHoldFromBlendingTransitionEffect", hkbBlendingTransitionEffectClass, 400, 0, 0, 0, 0, hkbHoldFromBlendingTransitionEffect_Members, 4, hkbHoldFromBlendingTransitionEffect_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbHoldFromBlendingTransitionEffectClass

// @f4 0x142b04bc0
namespace ns_init_hkbHoldFromBlendingTransitionEffectTypeInfo {
extern const void* hkbHoldFromBlendingTransitionEffectTypeInfo;
extern const void* hkbHoldFromBlendingTransitionEffectTypeInfo_m_scopedName;
extern void (*hkbHoldFromBlendingTransitionEffectTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbHoldFromBlendingTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbHoldFromBlendingTransitionEffectTypeInfo_m_vtable;
extern unsigned __int64 hkbHoldFromBlendingTransitionEffectTypeInfo_m_size;
extern char string_1575[];
extern char string_2091[];
void* getVtablehkbHoldFromBlendingTransitionEffect();
void finishLoadedObjecthkbHoldFromBlendingTransitionEffect();
void cleanupLoadedObjecthkbHoldFromBlendingTransitionEffect();

void init_hkbHoldFromBlendingTransitionEffectTypeInfo()
{
	void* pResult = getVtablehkbHoldFromBlendingTransitionEffect();
	hkbHoldFromBlendingTransitionEffectTypeInfo = string_1575;
	hkbHoldFromBlendingTransitionEffectTypeInfo_m_scopedName = string_2091;
	hkbHoldFromBlendingTransitionEffectTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbHoldFromBlendingTransitionEffect;
	hkbHoldFromBlendingTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbHoldFromBlendingTransitionEffect;
	hkbHoldFromBlendingTransitionEffectTypeInfo_m_vtable = pResult;
	hkbHoldFromBlendingTransitionEffectTypeInfo_m_size = 0x190;
}
}   // namespace ns_init_hkbHoldFromBlendingTransitionEffectTypeInfo
