// Functions of Havok/behavior/utilities/classes/reflections/hkbGravityModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b04a80
namespace ns_init_hkbGravityModifierClass {
// hkClass constructor used by the Havok reflection registration.
extern void* hkClass_ctor(void* self, const char* className, const void* parentClass, int objectSize,
                           const void* arg5, int arg6, const void* arg7, int arg8,
                           const void* arg9, int arg10, const void* arg11, const void* arg12, int arg13,
                           int arg14);

extern const unsigned char hkbGravityModifier_Members[];
extern const unsigned char hkbGravityModifier_Default[];
extern const char string_2089[];  // "hkbGravityModifier"
extern unsigned char hkbModifierClass_2[];
extern unsigned char hkbGravityModifierClass_2[];

// Dynamic initializer for 'hkbGravityModifierClass'  // src: PDB 1.10.155
// Constructs the hkClass reflection descriptor for the hkbGravityModifier
// behavior node: class name, base class (hkbModifierClass), object size (160),
// member table with 4 members, and the default instance.
void init_hkbGravityModifierClass()
{
	hkClass_ctor(hkbGravityModifierClass_2, string_2089, hkbModifierClass_2, 160, nullptr, 0, nullptr, 0, hkbGravityModifier_Members, 4,
	              hkbGravityModifier_Default, nullptr, 0, 0);
}
}   // namespace ns_init_hkbGravityModifierClass

// @f4 0x142b04af0
namespace ns_init_hkbGravityModifierTypeInfo {
extern const void* hkbGravityModifierTypeInfo;
extern const void* hkbGravityModifierTypeInfo_m_scopedName;
extern void (*hkbGravityModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbGravityModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbGravityModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbGravityModifierTypeInfo_m_size;
extern char string_2089[];
extern char string_2090[];
void* getVtablehkbGravityModifier_hkbGravityModifierReflection();
void finishLoadedObjecthkbGravityModifier();
void cleanupLoadedObjecthkbGravityModifier();

void init_hkbGravityModifierTypeInfo()
{
	void* pResult = getVtablehkbGravityModifier_hkbGravityModifierReflection();
	hkbGravityModifierTypeInfo = string_2089;
	hkbGravityModifierTypeInfo_m_scopedName = string_2090;
	hkbGravityModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbGravityModifier;
	hkbGravityModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbGravityModifier;
	hkbGravityModifierTypeInfo_m_vtable = pResult;
	hkbGravityModifierTypeInfo_m_size = 0xa0;
}
}   // namespace ns_init_hkbGravityModifierTypeInfo
