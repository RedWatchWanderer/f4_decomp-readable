// Functions of Havok/behavior/utilities/classes/reflections/hkbStateDependentModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b052b0
namespace ns_init_hkbStateDependentModifierClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkbStateDependentModifierClass;
extern const hkClass hkbModifierClass_2;
extern const hkClassMember hkbStateDependentModifier_Members[];

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkbStateDependentModifierClass()
{
    hkClass_ctor(&hkbStateDependentModifierClass, "hkbStateDependentModifier", &hkbModifierClass_2, 0x88,
        0, 0, 0, 0, hkbStateDependentModifier_Members, 5, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbStateDependentModifierClass

// @f4 0x142b05320
namespace ns_init_hkbStateDependentModifierTypeInfo {
extern const void* hkbStateDependentModifierTypeInfo;
extern const void* hkbStateDependentModifierTypeInfo_m_scopedName;
extern void (*hkbStateDependentModifierTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbStateDependentModifierTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbStateDependentModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbStateDependentModifierTypeInfo_m_size;
extern char string_2100[];
extern char string_2101[];
void* getVtablehkbStateDependentModifier_hkbStateDependentModifierReflection();
void finishLoadedObjecthkbStateDependentModifier();
void cleanupLoadedObjecthkbStateDependentModifier();

void init_hkbStateDependentModifierTypeInfo()
{
	void* pResult = getVtablehkbStateDependentModifier_hkbStateDependentModifierReflection();
	hkbStateDependentModifierTypeInfo = string_2100;
	hkbStateDependentModifierTypeInfo_m_scopedName = string_2101;
	hkbStateDependentModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbStateDependentModifier;
	hkbStateDependentModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbStateDependentModifier;
	hkbStateDependentModifierTypeInfo_m_vtable = pResult;
	hkbStateDependentModifierTypeInfo_m_size = 0x88;
}
}   // namespace ns_init_hkbStateDependentModifierTypeInfo
