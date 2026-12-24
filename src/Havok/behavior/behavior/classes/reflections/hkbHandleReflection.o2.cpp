// Functions of Havok/behavior/behavior/classes/reflections/hkbHandleReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142afd0a0
namespace ns_init_hkbHandleClass {
extern unsigned char hkbHandleClass_Members[];
extern unsigned char hkbHandle_Default[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbHandleClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, void*, int64_t, int, uint32_t);

void init_hkbHandleClass()
{
    hkClass_ctor(hkbHandleClass, "hkbHandle", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbHandleClass_Members, 4, hkbHandle_Default, 0, 0, 2);
}
}   // namespace ns_init_hkbHandleClass

// @f4 0x142afd110
namespace ns_init_hkbHandleTypeInfo {
extern const char* hkbHandleTypeInfo;
extern const char* hkbHandleTypeInfo_m_scopedName;
extern void* hkbHandleTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbHandleTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbHandleTypeInfo_m_vtable;
extern unsigned __int64 hkbHandleTypeInfo_m_size;
void* getVtablehkbHandle();
void finishLoadedObjecthkbHandle(void* apObject);
void cleanupLoadedObjecthkbHandle(void* apObject);

void init_hkbHandleTypeInfo()
{
	void* pType = getVtablehkbHandle();
	hkbHandleTypeInfo = "hkbHandle";
	hkbHandleTypeInfo_m_scopedName = "!hkbHandle";
	hkbHandleTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbHandle;
	hkbHandleTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbHandle;
	hkbHandleTypeInfo_m_vtable = pType;
	hkbHandleTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbHandleTypeInfo
