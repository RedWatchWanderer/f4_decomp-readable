// Functions of Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afbf60
namespace ns_init_hkbEventsFromRangeModifierInternalStateClass {
extern unsigned char hkbEventsFromRangeModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbEventsFromRangeModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventsFromRangeModifierInternalStateClass()
{
    hkClass_ctor(hkbEventsFromRangeModifierInternalStateClass, "hkbEventsFromRangeModifierInternalState", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkbEventsFromRangeModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEventsFromRangeModifierInternalStateClass

// @f4 0x142afbfd0
namespace ns_init_hkbEventsFromRangeModifierInternalStateTypeInfo {
extern const char* hkbEventsFromRangeModifierInternalStateTypeInfo;
extern const char* hkbEventsFromRangeModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbEventsFromRangeModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbEventsFromRangeModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbEventsFromRangeModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbEventsFromRangeModifierInternalStateTypeInfo_m_size;
void* getVtablehkbEventsFromRangeModifierInternalState();
void finishLoadedObjecthkbEventsFromRangeModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbEventsFromRangeModifierInternalState(void* apObject);

void init_hkbEventsFromRangeModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbEventsFromRangeModifierInternalState();
	hkbEventsFromRangeModifierInternalStateTypeInfo = "hkbEventsFromRangeModifierInternalState";
	hkbEventsFromRangeModifierInternalStateTypeInfo_m_scopedName = "!hkbEventsFromRangeModifierInternalState";
	hkbEventsFromRangeModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbEventsFromRangeModifierInternalState;
	hkbEventsFromRangeModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbEventsFromRangeModifierInternalState;
	hkbEventsFromRangeModifierInternalStateTypeInfo_m_vtable = pType;
	hkbEventsFromRangeModifierInternalStateTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbEventsFromRangeModifierInternalStateTypeInfo
