// Functions of Havok/behavior/behavior/classes/reflections/hkbGetUpModifierInternalStateReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afcba0
namespace ns_init_hkbGetUpModifierInternalStateClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hkbGetUpModifierInternalStateClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbGetUpModifierInternalStateClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hkbGetUpModifierInternalStateClass()
{
    hkClass_ctor(hkbGetUpModifierInternalStateClass, "hkbGetUpModifierInternalState", hkReferencedObjectClass_2, 32,
                  0, 0, 0, 0, hkbGetUpModifierInternalStateClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbGetUpModifierInternalStateClass

// @f4 0x142afcc10
namespace ns_init_hkbGetUpModifierInternalStateTypeInfo {
extern const char* hkbGetUpModifierInternalStateTypeInfo;
extern const char* hkbGetUpModifierInternalStateTypeInfo_m_scopedName;
extern void* hkbGetUpModifierInternalStateTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbGetUpModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbGetUpModifierInternalStateTypeInfo_m_vtable;
extern unsigned __int64 hkbGetUpModifierInternalStateTypeInfo_m_size;
void* getVtablehkbGetUpModifierInternalState();
void finishLoadedObjecthkbGetUpModifierInternalState(void* apObject);
void cleanupLoadedObjecthkbGetUpModifierInternalState(void* apObject);

void init_hkbGetUpModifierInternalStateTypeInfo()
{
	void* pType = getVtablehkbGetUpModifierInternalState();
	hkbGetUpModifierInternalStateTypeInfo = "hkbGetUpModifierInternalState";
	hkbGetUpModifierInternalStateTypeInfo_m_scopedName = "!hkbGetUpModifierInternalState";
	hkbGetUpModifierInternalStateTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbGetUpModifierInternalState;
	hkbGetUpModifierInternalStateTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbGetUpModifierInternalState;
	hkbGetUpModifierInternalStateTypeInfo_m_vtable = pType;
	hkbGetUpModifierInternalStateTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbGetUpModifierInternalStateTypeInfo
