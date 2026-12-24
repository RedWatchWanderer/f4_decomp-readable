// Functions of Havok/behavior/behavior/classes/reflections/hkbProjectDataReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1810
namespace ns_init_hkbProjectDataClass {
extern unsigned char hkbProjectDataClass_Members[];
extern unsigned char hkbProjectDataClass_2[];
extern unsigned char hkReferencedObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, uint32_t);

void init_hkbProjectDataClass()
{
    hkClass_ctor(hkbProjectDataClass_2, "hkbProjectData", hkReferencedObjectClass_2, 48, 0, 0, 0, 0, hkbProjectDataClass_Members, 3, 0, 0, 0, 2);
}
}   // namespace ns_init_hkbProjectDataClass

// @f4 0x142ae1880
namespace ns_init_hkbProjectDataClass_Members {
extern uint64_t hkbTransitionEffectEventModeEnum;
extern uint64_t hkbProjectDataClass_Members_2_m_enum;

void init_hkbProjectDataClass_Members()
{
    hkbProjectDataClass_Members_2_m_enum = hkbTransitionEffectEventModeEnum;
}
}   // namespace ns_init_hkbProjectDataClass_Members

// @f4 0x142ae1890
namespace ns_init_hkbProjectDataTypeInfo {
extern const char* hkbProjectDataTypeInfo;
extern const char* hkbProjectDataTypeInfo_m_scopedName;
extern void* hkbProjectDataTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbProjectDataTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbProjectDataTypeInfo_m_vtable;
extern unsigned __int64 hkbProjectDataTypeInfo_m_size;
void* getVtablehkbProjectData();
void finishLoadedObjecthkbProjectData(void* apObject);
void cleanupLoadedObjecthkbProjectData(void* apObject);

void init_hkbProjectDataTypeInfo()
{
	void* pType = getVtablehkbProjectData();
	hkbProjectDataTypeInfo = "hkbProjectData";
	hkbProjectDataTypeInfo_m_scopedName = "!hkbProjectData";
	hkbProjectDataTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbProjectData;
	hkbProjectDataTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbProjectData;
	hkbProjectDataTypeInfo_m_vtable = pType;
	hkbProjectDataTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkbProjectDataTypeInfo
