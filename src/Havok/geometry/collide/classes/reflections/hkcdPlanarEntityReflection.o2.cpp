// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarEntityReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b014e0
namespace ns_init_hkcdPlanarEntityClass {
extern unsigned char hkcdPlanarEntity_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkcdPlanarEntityClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarEntityClass()
{
    hkClass_ctor(hkcdPlanarEntityClass, "hkcdPlanarEntity", hkReferencedObjectClass_2, 24, 0, 0, 0, 0, hkcdPlanarEntity_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarEntityClass

// @f4 0x142b01550
namespace ns_init_hkcdPlanarEntityTypeInfo {
extern const char* hkcdPlanarEntityTypeInfo;
extern const char* hkcdPlanarEntityTypeInfo_m_scopedName;
extern void* hkcdPlanarEntityTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdPlanarEntityTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdPlanarEntityTypeInfo_m_vtable;
extern unsigned __int64 hkcdPlanarEntityTypeInfo_m_size;
void* getVtablehkcdPlanarEntity();
void finishLoadedObjecthkcdPlanarEntity_hkcdPlanarEntityReflection(void* apObject);
void cleanupLoadedObjecthkcdPlanarEntity(void* apObject);

void init_hkcdPlanarEntityTypeInfo()
{
	void* pType = getVtablehkcdPlanarEntity();
	hkcdPlanarEntityTypeInfo = "hkcdPlanarEntity";
	hkcdPlanarEntityTypeInfo_m_scopedName = "!hkcdPlanarEntity";
	hkcdPlanarEntityTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarEntity_hkcdPlanarEntityReflection;
	hkcdPlanarEntityTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarEntity;
	hkcdPlanarEntityTypeInfo_m_vtable = pType;
	hkcdPlanarEntityTypeInfo_m_size = 0x18;
}
}   // namespace ns_init_hkcdPlanarEntityTypeInfo
