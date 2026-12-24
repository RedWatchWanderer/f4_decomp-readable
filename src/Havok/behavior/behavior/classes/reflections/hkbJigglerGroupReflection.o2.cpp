// Functions of Havok/behavior/behavior/classes/reflections/hkbJigglerGroupReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afd170
namespace ns_init_hkbJigglerGroupClass {
extern unsigned char hkbJigglerGroupClass_Members[];
extern unsigned char hkbJigglerGroup_Default[];
extern unsigned char hkbBindableClass[];
extern unsigned char hkbJigglerGroupClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbJigglerGroupClass()
{
    hkClass_ctor(hkbJigglerGroupClass, "hkbJigglerGroup", hkbBindableClass, 88, 0, 0, 0, 0, hkbJigglerGroupClass_Members, 10, hkbJigglerGroup_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbJigglerGroupClass

// @f4 0x142afd1e0
namespace ns_init_hkbJigglerGroupTypeInfo {
extern const void* hkbJigglerGroupTypeInfo;
extern const void* hkbJigglerGroupTypeInfo_m_scopedName;
extern void (*hkbJigglerGroupTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbJigglerGroupTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbJigglerGroupTypeInfo_m_vtable;
extern unsigned __int64 hkbJigglerGroupTypeInfo_m_size;
extern char string_2037[];
extern char string_2038[];
void* getVtablehkbJigglerGroup();
void finishLoadedObjecthkbJigglerGroup();
void cleanupLoadedObjecthkbJigglerGroup();

void init_hkbJigglerGroupTypeInfo()
{
	void* pResult = getVtablehkbJigglerGroup();
	hkbJigglerGroupTypeInfo = string_2037;
	hkbJigglerGroupTypeInfo_m_scopedName = string_2038;
	hkbJigglerGroupTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbJigglerGroup;
	hkbJigglerGroupTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbJigglerGroup;
	hkbJigglerGroupTypeInfo_m_vtable = pResult;
	hkbJigglerGroupTypeInfo_m_size = 0x58;
}
}   // namespace ns_init_hkbJigglerGroupTypeInfo
