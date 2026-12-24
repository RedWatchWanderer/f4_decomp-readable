// Functions of Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afc240
namespace ns_init_hkbExtrapolatingTransitionEffectClass {
extern unsigned char hkbExtrapolatingTransitionEffect_Members[];
extern unsigned char hkbBlendingTransitionEffectClass[];
extern unsigned char hkbExtrapolatingTransitionEffectClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbExtrapolatingTransitionEffectClass()
{
    hkClass_ctor(hkbExtrapolatingTransitionEffectClass, "hkbExtrapolatingTransitionEffect", hkbBlendingTransitionEffectClass, 688, 0, 0, 0, 0, hkbExtrapolatingTransitionEffect_Members, 11, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbExtrapolatingTransitionEffectClass

// @f4 0x142afc2b0
namespace ns_init_hkbExtrapolatingTransitionEffectTypeInfo {
extern const char* hkbExtrapolatingTransitionEffectTypeInfo;
extern const char* hkbExtrapolatingTransitionEffectTypeInfo_m_scopedName;
extern void* hkbExtrapolatingTransitionEffectTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbExtrapolatingTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbExtrapolatingTransitionEffectTypeInfo_m_vtable;
extern unsigned __int64 hkbExtrapolatingTransitionEffectTypeInfo_m_size;
void* getVtablehkbExtrapolatingTransitionEffect();
void finishLoadedObjecthkbExtrapolatingTransitionEffect(void* apObject);
void cleanupLoadedObjecthkbExtrapolatingTransitionEffect(void* apObject);

void init_hkbExtrapolatingTransitionEffectTypeInfo()
{
	void* pType = getVtablehkbExtrapolatingTransitionEffect();
	hkbExtrapolatingTransitionEffectTypeInfo = "hkbExtrapolatingTransitionEffect";
	hkbExtrapolatingTransitionEffectTypeInfo_m_scopedName = "!hkbExtrapolatingTransitionEffect";
	hkbExtrapolatingTransitionEffectTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbExtrapolatingTransitionEffect;
	hkbExtrapolatingTransitionEffectTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbExtrapolatingTransitionEffect;
	hkbExtrapolatingTransitionEffectTypeInfo_m_vtable = pType;
	hkbExtrapolatingTransitionEffectTypeInfo_m_size = 0x2b0;
}
}   // namespace ns_init_hkbExtrapolatingTransitionEffectTypeInfo
