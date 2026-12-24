// Functions of Havok/physics/physics/classes/reflections/hknpConstraintCollisionFilterReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>

// @f4 0x142b10360
namespace ns_init_hknpConstraintCollisionFilterClass {
extern unsigned char hknpConstraintCollisionFilter_Members[];
extern unsigned char hknpPairCollisionFilterClass[];
extern unsigned char hknpConstraintCollisionFilterClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hknpConstraintCollisionFilterClass()
{
    hkClass_ctor(hknpConstraintCollisionFilterClass, "hknpConstraintCollisionFilter", hknpPairCollisionFilterClass, 56, 0, 0, 0, 0, hknpConstraintCollisionFilter_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpConstraintCollisionFilterClass

// @f4 0x142b103d0
namespace ns_init_hknpConstraintCollisionFilterTypeInfo {
extern const void* hknpConstraintCollisionFilterTypeInfo;
extern const void* hknpConstraintCollisionFilterTypeInfo_m_scopedName;
extern void (*hknpConstraintCollisionFilterTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hknpConstraintCollisionFilterTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hknpConstraintCollisionFilterTypeInfo_m_vtable;
extern unsigned __int64 hknpConstraintCollisionFilterTypeInfo_m_size;
extern char string_1455[];
extern char string_2251[];
void* getVtablehknpConstraintCollisionFilter();
void finishLoadedObjecthknpConstraintCollisionFilter();
void cleanupLoadedObjecthknpConstraintCollisionFilter();

void init_hknpConstraintCollisionFilterTypeInfo()
{
	void* pResult = getVtablehknpConstraintCollisionFilter();
	hknpConstraintCollisionFilterTypeInfo = string_1455;
	hknpConstraintCollisionFilterTypeInfo_m_scopedName = string_2251;
	hknpConstraintCollisionFilterTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthknpConstraintCollisionFilter;
	hknpConstraintCollisionFilterTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthknpConstraintCollisionFilter;
	hknpConstraintCollisionFilterTypeInfo_m_vtable = pResult;
	hknpConstraintCollisionFilterTypeInfo_m_size = 0x38;
}
}   // namespace ns_init_hknpConstraintCollisionFilterTypeInfo
