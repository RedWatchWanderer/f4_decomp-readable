// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPrimitivesCollectionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b01950
namespace ns_init_hkcdPlanarGeometryPrimitivesCollection28Class {
extern unsigned char hkcdPlanarGeometryPrimitives_Collection_28_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkcdPlanarGeometryPrimitivesCollection28Class[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarGeometryPrimitivesCollection28Class()
{
    hkClass_ctor(hkcdPlanarGeometryPrimitivesCollection28Class, "hkcdPlanarGeometryPrimitivesCollection28", hkReferencedObjectClass_2, 3472, 0, 0, 0, 0, hkcdPlanarGeometryPrimitives_Collection_28_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarGeometryPrimitivesCollection28Class

// @f4 0x142b019c0
namespace ns_init_hkcdPlanarGeometryPrimitivesCollection28TypeInfo {
extern const void* hkcdPlanarGeometryPrimitivesCollection28TypeInfo;
extern const void* hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_scopedName;
extern void (*hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_vtable;
extern unsigned __int64 hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_size;
extern char string_2067[];
extern char string_2068[];
void* getVtablehkcdPlanarGeometryPrimitivesCollection28();
void finishLoadedObjecthkcdPlanarGeometryPrimitivesCollection28();
void cleanupLoadedObjecthkcdPlanarGeometryPrimitivesCollection28();

void init_hkcdPlanarGeometryPrimitivesCollection28TypeInfo()
{
	void* pResult = getVtablehkcdPlanarGeometryPrimitivesCollection28();
	hkcdPlanarGeometryPrimitivesCollection28TypeInfo = string_2067;
	hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_scopedName = string_2068;
	hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarGeometryPrimitivesCollection28;
	hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarGeometryPrimitivesCollection28;
	hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_vtable = pResult;
	hkcdPlanarGeometryPrimitivesCollection28TypeInfo_m_size = 0xd90;
}
}   // namespace ns_init_hkcdPlanarGeometryPrimitivesCollection28TypeInfo
