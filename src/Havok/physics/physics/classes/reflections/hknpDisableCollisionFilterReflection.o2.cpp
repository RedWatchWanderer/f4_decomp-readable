// Functions of Havok/physics/physics/classes/reflections/hknpDisableCollisionFilterReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x142b106a0
namespace ns_init_hknpDisableCollisionFilterClass {
extern unsigned char hknpDisableCollisionFilterClass[];
extern unsigned char hknpCollisionFilterClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, int64_t, int, int64_t, int64_t, int, int);

void init_hknpDisableCollisionFilterClass()
{
    hkClass_ctor(hknpDisableCollisionFilterClass, "hknpDisableCollisionFilter", hknpCollisionFilterClass, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpDisableCollisionFilterClass

// @f4 0x142b10700
namespace ns_init_hknpDisableCollisionFilterTypeInfo {
extern const char* hknpDisableCollisionFilterTypeInfo;
extern const char* hknpDisableCollisionFilterTypeInfo_m_scopedName;
extern void* hknpDisableCollisionFilterTypeInfo_m_finishLoadedObjectFunction;
extern void* hknpDisableCollisionFilterTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hknpDisableCollisionFilterTypeInfo_m_vtable;
extern unsigned __int64 hknpDisableCollisionFilterTypeInfo_m_size;
void* getVtablehknpDisableCollisionFilter();
void finishLoadedObjecthknpDisableCollisionFilter(void* apObject);
void cleanupLoadedObjecthknpDisableCollisionFilter(void* apObject);

void init_hknpDisableCollisionFilterTypeInfo()
{
	void* pType = getVtablehknpDisableCollisionFilter();
	hknpDisableCollisionFilterTypeInfo = "hknpDisableCollisionFilter";
	hknpDisableCollisionFilterTypeInfo_m_scopedName = "!hknpDisableCollisionFilter";
	hknpDisableCollisionFilterTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpDisableCollisionFilter;
	hknpDisableCollisionFilterTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpDisableCollisionFilter;
	hknpDisableCollisionFilterTypeInfo_m_vtable = pType;
	hknpDisableCollisionFilterTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hknpDisableCollisionFilterTypeInfo
