// Functions of Havok/behavior/behavior/classes/reflections/hkbBehaviorGraphStringDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae8240
namespace ns_init_hkbBehaviorGraphStringDataClass {
extern unsigned char hkbBehaviorGraphStringDataClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbBehaviorGraphStringDataClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbBehaviorGraphStringDataClass()
{
    hkClass_ctor(hkbBehaviorGraphStringDataClass, "hkbBehaviorGraphStringData", hkReferencedObjectClass_2, 80, 0, 0, 0, 0, hkbBehaviorGraphStringDataClass_Members, 4, 0, 0, 0, 1);
}
}   // namespace ns_init_hkbBehaviorGraphStringDataClass

// @f4 0x142ae82b0
namespace ns_init_hkbBehaviorGraphStringDataTypeInfo {
extern const void* hkbBehaviorGraphStringDataTypeInfo;
extern const void* hkbBehaviorGraphStringDataTypeInfo_m_scopedName;
extern void (*hkbBehaviorGraphStringDataTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkbBehaviorGraphStringDataTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkbBehaviorGraphStringDataTypeInfo_m_vtable;
extern unsigned __int64 hkbBehaviorGraphStringDataTypeInfo_m_size;
extern char string_1595[];
extern char string_1870[];
void* getVtablehkbBehaviorGraphStringData();
void finishLoadedObjecthkbBehaviorGraphStringData();
void cleanupLoadedObjecthkbBehaviorGraphStringData();

void init_hkbBehaviorGraphStringDataTypeInfo()
{
	void* pResult = getVtablehkbBehaviorGraphStringData();
	hkbBehaviorGraphStringDataTypeInfo = string_1595;
	hkbBehaviorGraphStringDataTypeInfo_m_scopedName = string_1870;
	hkbBehaviorGraphStringDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbBehaviorGraphStringData;
	hkbBehaviorGraphStringDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbBehaviorGraphStringData;
	hkbBehaviorGraphStringDataTypeInfo_m_vtable = pResult;
	hkbBehaviorGraphStringDataTypeInfo_m_size = 0x50;
}
}   // namespace ns_init_hkbBehaviorGraphStringDataTypeInfo
