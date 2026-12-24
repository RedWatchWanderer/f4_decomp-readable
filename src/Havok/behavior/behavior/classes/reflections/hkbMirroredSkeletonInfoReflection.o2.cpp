// Functions of Havok/behavior/behavior/classes/reflections/hkbMirroredSkeletonInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142ae5770
namespace ns_init_hkbMirroredSkeletonInfoClass {
// Havok type-info registration for hkbMirroredSkeletonInfo.  src: reasoned name (the
// binary has hkxSparselyAnimatedBool_Register; this fills the same kind of info record).
extern void* hkbMirroredSkeletonInfoClass;
extern void* hkReferencedObjectClass_2;
extern void* hkbMirroredSkeletonInfoClass_Members;
extern void* hkbMirroredSkeletonInfo_Default;

extern void* hkClass_ctor(void* info, const char* name, void* vtable, uint32_t size,
                           uint64_t a5, uint32_t a6, uint64_t a7, uint32_t a8,
                           void* a9, uint32_t a10, void* a11, uint64_t a12,
                           uint32_t a13, uint32_t a14);

void hkbMirroredSkeletonInfo_Register()
{
    hkClass_ctor(&hkbMirroredSkeletonInfoClass, "hkbMirroredSkeletonInfo", &hkReferencedObjectClass_2, 0x40,
                  0, 0, 0, 0, &hkbMirroredSkeletonInfoClass_Members, 3, &hkbMirroredSkeletonInfo_Default, 0, 0, 1);
}
}   // namespace ns_init_hkbMirroredSkeletonInfoClass

// @f4 0x142ae57e0
namespace ns_init_hkbMirroredSkeletonInfoTypeInfo {
extern const char* hkbMirroredSkeletonInfoTypeInfo;
extern const char* hkbMirroredSkeletonInfoTypeInfo_m_scopedName;
extern void* hkbMirroredSkeletonInfoTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbMirroredSkeletonInfoTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbMirroredSkeletonInfoTypeInfo_m_vtable;
extern unsigned __int64 hkbMirroredSkeletonInfoTypeInfo_m_size;
void* getVtablehkbMirroredSkeletonInfo();
void finishLoadedObjecthkbMirroredSkeletonInfo(void* apObject);
void cleanupLoadedObjecthkbMirroredSkeletonInfo(void* apObject);

void init_hkbMirroredSkeletonInfoTypeInfo()
{
	void* pType = getVtablehkbMirroredSkeletonInfo();
	hkbMirroredSkeletonInfoTypeInfo = "hkbMirroredSkeletonInfo";
	hkbMirroredSkeletonInfoTypeInfo_m_scopedName = "!hkbMirroredSkeletonInfo";
	hkbMirroredSkeletonInfoTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbMirroredSkeletonInfo;
	hkbMirroredSkeletonInfoTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbMirroredSkeletonInfo;
	hkbMirroredSkeletonInfoTypeInfo_m_vtable = pType;
	hkbMirroredSkeletonInfoTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkbMirroredSkeletonInfoTypeInfo
