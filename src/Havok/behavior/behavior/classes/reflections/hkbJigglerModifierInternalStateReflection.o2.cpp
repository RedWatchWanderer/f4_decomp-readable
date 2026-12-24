// Functions of Havok/behavior/behavior/classes/reflections/hkbJigglerModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afd330
namespace ns_init_hkbJigglerModifierInternalStateClass {
extern unsigned char hkbJigglerModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbJigglerModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbJigglerModifierInternalStateClass()
{
    hkClass_ctor(hkbJigglerModifierInternalStateClass, "hkbJigglerModifierInternalState", hkReferencedObjectClass_2, 56, 0, 0, 0, 0, hkbJigglerModifierInternalStateClass_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbJigglerModifierInternalStateClass

// @f4 0x142afd3a0
namespace ns_init_hkbJigglerModifierInternalStateTypeInfo {
extern const void* hkbJigglerModifierInternalStateTypeInfo;
extern const void* hkbJigglerModifierInternalStateTypeInfo_m_scopedName;
extern void (*hkbJigglerModifierInternalStateTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbJigglerModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbJigglerModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbJigglerModifierInternalStateTypeInfo_m_size;
extern char string_2039[];
extern char string_2040[];
void* getVtablehkbJigglerModifierInternalState();
void finishLoadedObjecthkbJigglerModifierInternalState();
void cleanupLoadedObjecthkbJigglerModifierInternalState();

void init_hkbJigglerModifierInternalStateTypeInfo()
{
	void* pResult = getVtablehkbJigglerModifierInternalState();
	hkbJigglerModifierInternalStateTypeInfo = string_2039;
	hkbJigglerModifierInternalStateTypeInfo_m_scopedName = string_2040;
	hkbJigglerModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbJigglerModifierInternalState;
	hkbJigglerModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbJigglerModifierInternalState;
	hkbJigglerModifierInternalStateTypeInfo_m_vtable = pResult;
	hkbJigglerModifierInternalStateTypeInfo_m_size = 0x38;
}
}   // namespace ns_init_hkbJigglerModifierInternalStateTypeInfo
