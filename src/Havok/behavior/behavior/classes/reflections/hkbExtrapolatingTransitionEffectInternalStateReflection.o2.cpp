// Functions of Havok/behavior/behavior/classes/reflections/hkbExtrapolatingTransitionEffectInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afc310
namespace ns_init_hkbExtrapolatingTransitionEffectInternalStateClass {
extern unsigned char hkbExtrapolatingTransitionEffectInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbExtrapolatingTransitionEffectInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbExtrapolatingTransitionEffectInternalStateClass()
{
    hkClass_ctor(hkbExtrapolatingTransitionEffectInternalStateClass, "hkbExtrapolatingTransitionEffectInternalState", hkReferencedObjectClass_2, 384, 0, 0, 0, 0, hkbExtrapolatingTransitionEffectInternalStateClass_Members, 11, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbExtrapolatingTransitionEffectInternalStateClass

// @f4 0x142afc380
namespace ns_init_hkbExtrapolatingTransitionEffectInternalStateTypeInfo {
extern const char* hkbExtrapolatingTransitionEffectInternalStateTypeInfo;
extern const char* hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_scopedName;
extern void* hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_size;
void* getVtablehkbExtrapolatingTransitionEffectInternalState();
void finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState(void* apObject);
void cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState(void* apObject);

void init_hkbExtrapolatingTransitionEffectInternalStateTypeInfo()
{
	void* pType = getVtablehkbExtrapolatingTransitionEffectInternalState();
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo = "hkbExtrapolatingTransitionEffectInternalState";
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_scopedName = "!hkbExtrapolatingTransitionEffectInternalState";
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbExtrapolatingTransitionEffectInternalState;
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbExtrapolatingTransitionEffectInternalState;
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_vtable = pType;
	hkbExtrapolatingTransitionEffectInternalStateTypeInfo_m_size = 0x180;
}
}   // namespace ns_init_hkbExtrapolatingTransitionEffectInternalStateTypeInfo
