// Functions of Havok/behavior/behavior/classes/reflections/hkbEventDrivenModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afbba0
namespace ns_init_hkbEventDrivenModifierInternalStateClass {
extern unsigned char hkbEventDrivenModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbEventDrivenModifierInternalStateClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventDrivenModifierInternalStateClass()
{
    hkClass_ctor(hkbEventDrivenModifierInternalStateClass, "hkbEventDrivenModifierInternalState", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkbEventDrivenModifierInternalStateClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEventDrivenModifierInternalStateClass

// @f4 0x142afbc10
namespace ns_init_hkbEventDrivenModifierInternalStateTypeInfo {
extern const char* hkbEventDrivenModifierInternalStateTypeInfo;
extern const char* hkbEventDrivenModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbEventDrivenModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbEventDrivenModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbEventDrivenModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbEventDrivenModifierInternalStateTypeInfo_m_size;
void* getVtablehkbEventDrivenModifierInternalState();
void finishLoadedObjecthkbEventDrivenModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbEventDrivenModifierInternalState(void* apObject);

void init_hkbEventDrivenModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbEventDrivenModifierInternalState();
	hkbEventDrivenModifierInternalStateTypeInfo = "hkbEventDrivenModifierInternalState";
	hkbEventDrivenModifierInternalStateTypeInfo_m_scopedName = "!hkbEventDrivenModifierInternalState";
	hkbEventDrivenModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbEventDrivenModifierInternalState;
	hkbEventDrivenModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbEventDrivenModifierInternalState;
	hkbEventDrivenModifierInternalStateTypeInfo_m_vtable = pType;
	hkbEventDrivenModifierInternalStateTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkbEventDrivenModifierInternalStateTypeInfo
