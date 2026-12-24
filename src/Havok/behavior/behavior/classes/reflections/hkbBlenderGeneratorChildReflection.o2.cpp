// Functions of Havok/behavior/behavior/classes/reflections/hkbBlenderGeneratorChildReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae8570
namespace ns_init_hkbBlenderGeneratorChildClass {
extern unsigned char hkbBlenderGeneratorChild_Default[];
extern unsigned char hkbBlenderGeneratorChildClass_Members[];
extern unsigned char hkbBlenderGeneratorChildClass[];
extern unsigned char hkbBindableClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbBlenderGeneratorChildClass()
{
    hkClass_ctor(hkbBlenderGeneratorChildClass, "hkbBlenderGeneratorChild", hkbBindableClass, 80, 0, 0, 0, 0, hkbBlenderGeneratorChildClass_Members, 4, hkbBlenderGeneratorChild_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbBlenderGeneratorChildClass

// @f4 0x142ae85e0
namespace ns_init_hkbBlenderGeneratorChildTypeInfo {
extern const void* hkbBlenderGeneratorChildTypeInfo;
extern const void* hkbBlenderGeneratorChildTypeInfo_m_scopedName;
extern void (*hkbBlenderGeneratorChildTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbBlenderGeneratorChildTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbBlenderGeneratorChildTypeInfo_m_vtable;
extern unsigned __int64 hkbBlenderGeneratorChildTypeInfo_m_size;
extern char string_1593[];
extern char string_1871[];
void* getVtablehkbBlenderGeneratorChild();
void finishLoadedObjecthkbBlenderGeneratorChild();
void cleanupLoadedObjecthkbBlenderGeneratorChild();

void init_hkbBlenderGeneratorChildTypeInfo()
{
	void* pResult = getVtablehkbBlenderGeneratorChild();
	hkbBlenderGeneratorChildTypeInfo = string_1593;
	hkbBlenderGeneratorChildTypeInfo_m_scopedName = string_1871;
	hkbBlenderGeneratorChildTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBlenderGeneratorChild;
	hkbBlenderGeneratorChildTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBlenderGeneratorChild;
	hkbBlenderGeneratorChildTypeInfo_m_vtable = pResult;
	hkbBlenderGeneratorChildTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hkbBlenderGeneratorChildTypeInfo
