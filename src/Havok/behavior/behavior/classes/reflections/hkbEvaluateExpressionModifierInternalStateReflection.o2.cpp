// Functions of Havok/behavior/behavior/classes/reflections/hkbEvaluateExpressionModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afb910
namespace ns_init_hkbEvaluateExpressionModifierInternalStateClass {
extern unsigned char hkbEvaluateExpressionModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbEvaluateExpressionModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEvaluateExpressionModifierInternalStateClass()
{
    hkClass_ctor(hkbEvaluateExpressionModifierInternalStateClass, "hkbEvaluateExpressionModifierInternalState", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkbEvaluateExpressionModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEvaluateExpressionModifierInternalStateClass

// @f4 0x142afb980
namespace ns_init_hkbEvaluateExpressionModifierInternalStateTypeInfo {
extern const char* hkbEvaluateExpressionModifierInternalStateTypeInfo;
extern const char* hkbEvaluateExpressionModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbEvaluateExpressionModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbEvaluateExpressionModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbEvaluateExpressionModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbEvaluateExpressionModifierInternalStateTypeInfo_m_size;
void* getVtablehkbEvaluateExpressionModifierInternalState();
void finishLoadedObjecthkbEvaluateExpressionModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbEvaluateExpressionModifierInternalState(void* apObject);

void init_hkbEvaluateExpressionModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbEvaluateExpressionModifierInternalState();
	hkbEvaluateExpressionModifierInternalStateTypeInfo = "hkbEvaluateExpressionModifierInternalState";
	hkbEvaluateExpressionModifierInternalStateTypeInfo_m_scopedName = "!hkbEvaluateExpressionModifierInternalState";
	hkbEvaluateExpressionModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbEvaluateExpressionModifierInternalState;
	hkbEvaluateExpressionModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbEvaluateExpressionModifierInternalState;
	hkbEvaluateExpressionModifierInternalStateTypeInfo_m_vtable = pType;
	hkbEvaluateExpressionModifierInternalStateTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbEvaluateExpressionModifierInternalStateTypeInfo
