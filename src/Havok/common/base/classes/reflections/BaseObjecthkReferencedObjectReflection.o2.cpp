// Functions of Havok/common/base/classes/reflections/BaseObjecthkReferencedObjectReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

// @f4 0x142ae1ae0
namespace ns_init_hkReferencedObjectClass {
extern unsigned char hkReferencedObject_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkBaseObjectClass_2[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkReferencedObjectClass()
{
    hkClass_ctor(hkReferencedObjectClass_2, "hkReferencedObject", hkBaseObjectClass_2, 16, 0, 0, 0, 0, hkReferencedObject_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkReferencedObjectClass

// @f4 0x142ae1b50
namespace ns_init_hkReferencedObjectTypeInfo {
extern const char* hkReferencedObjectTypeInfo;
extern const char* hkReferencedObjectTypeInfo_m_scopedName;
extern void* hkReferencedObjectTypeInfo_m_finishLoadedObjectFunction;
extern void* hkReferencedObjectTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkReferencedObjectTypeInfo_m_vtable;
extern unsigned __int64 hkReferencedObjectTypeInfo_m_size;
void* getVtablehkReferencedObject();
void finishLoadedObjecthkReferencedObject(void* apObject);
void cleanupLoadedObjecthkReferencedObject(void* apObject);

void init_hkReferencedObjectTypeInfo()
{
	void* pType = getVtablehkReferencedObject();
	hkReferencedObjectTypeInfo = "hkReferencedObject";
	hkReferencedObjectTypeInfo_m_scopedName = "!hkReferencedObject";
	hkReferencedObjectTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkReferencedObject;
	hkReferencedObjectTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkReferencedObject;
	hkReferencedObjectTypeInfo_m_vtable = pType;
	hkReferencedObjectTypeInfo_m_size = 0x10;
}
}   // namespace ns_init_hkReferencedObjectTypeInfo
