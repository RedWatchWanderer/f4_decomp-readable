// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b01690
namespace ns_init_hkcdPlanarGeometryClass {
extern unsigned char hkcdPlanarGeometry_Members[];
extern unsigned char hkcdPlanarEntityClass[];
extern unsigned char hkcdPlanarGeometryClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarGeometryClass()
{
    hkClass_ctor(hkcdPlanarGeometryClass, "hkcdPlanarGeometry", hkcdPlanarEntityClass, 48, 0, 0, 0, 0, hkcdPlanarGeometry_Members, 3, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarGeometryClass

// @f4 0x142b01700
namespace ns_init_hkcdPlanarGeometryTypeInfo {
extern const char* hkcdPlanarGeometryTypeInfo;
extern const char* hkcdPlanarGeometryTypeInfo_m_scopedName;
extern void* hkcdPlanarGeometryTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdPlanarGeometryTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdPlanarGeometryTypeInfo_m_vtable;
extern unsigned __int64 hkcdPlanarGeometryTypeInfo_m_size;
void* getVtablehkcdPlanarGeometry();
void finishLoadedObjecthkcdPlanarGeometry(void* apObject);
void cleanupLoadedObjecthkcdPlanarGeometry(void* apObject);

void init_hkcdPlanarGeometryTypeInfo()
{
	void* pType = getVtablehkcdPlanarGeometry();
	hkcdPlanarGeometryTypeInfo = "hkcdPlanarGeometry";
	hkcdPlanarGeometryTypeInfo_m_scopedName = "!hkcdPlanarGeometry";
	hkcdPlanarGeometryTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarGeometry;
	hkcdPlanarGeometryTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarGeometry;
	hkcdPlanarGeometryTypeInfo_m_vtable = pType;
	hkcdPlanarGeometryTypeInfo_m_size = 0x30;
}
}   // namespace ns_init_hkcdPlanarGeometryTypeInfo
