// Functions of Havok/behavior/utilities/classes/reflections/hkbTestIdSelectorReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b05380
namespace ns_init_hkbTestIdSelectorClass {
extern unsigned char hkbTestIdSelectorClass_Members[];
extern unsigned char hkbCustomIdSelectorClass[];
extern unsigned char hkbTestIdSelectorClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbTestIdSelectorClass()
{
    hkClass_ctor(hkbTestIdSelectorClass, "hkbTestIdSelector", hkbCustomIdSelectorClass, 32, 0, 0, 0, 0, hkbTestIdSelectorClass_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbTestIdSelectorClass

// @f4 0x142b053f0
namespace ns_init_hkbTestIdSelectorTypeInfo {
extern const char* hkbTestIdSelectorTypeInfo;
extern const char* hkbTestIdSelectorTypeInfo_m_scopedName;
extern void* hkbTestIdSelectorTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbTestIdSelectorTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbTestIdSelectorTypeInfo_m_vtable;
extern unsigned __int64 hkbTestIdSelectorTypeInfo_m_size;
void* getVtablehkbTestIdSelector();
void finishLoadedObjecthkbTestIdSelector(void* apObject);
void cleanupLoadedObjecthkbTestIdSelector(void* apObject);

void init_hkbTestIdSelectorTypeInfo()
{
	void* pType = getVtablehkbTestIdSelector();
	hkbTestIdSelectorTypeInfo = "hkbTestIdSelector";
	hkbTestIdSelectorTypeInfo_m_scopedName = "!hkbTestIdSelector";
	hkbTestIdSelectorTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbTestIdSelector;
	hkbTestIdSelectorTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbTestIdSelector;
	hkbTestIdSelectorTypeInfo_m_vtable = pType;
	hkbTestIdSelectorTypeInfo_m_size = 0x20;
}
}   // namespace ns_init_hkbTestIdSelectorTypeInfo
