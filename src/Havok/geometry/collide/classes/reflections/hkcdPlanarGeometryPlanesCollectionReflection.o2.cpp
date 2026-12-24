// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPlanesCollectionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b01760
namespace ns_init_hkcdPlanarGeometryPlanesCollectionClass {
extern unsigned char hkcdPlanarGeometryPlanesCollectionEnums[];
extern unsigned char hkcdPlanarGeometryPlanesCollection_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkcdPlanarGeometryPlanesCollectionClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkcdPlanarGeometryPlanesCollectionClass()
{
    hkClass_ctor(hkcdPlanarGeometryPlanesCollectionClass, "hkcdPlanarGeometryPlanesCollection", hkReferencedObjectClass_2, 64, 0, 0, hkcdPlanarGeometryPlanesCollectionEnums, 1, hkcdPlanarGeometryPlanesCollection_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarGeometryPlanesCollectionClass

// @f4 0x142b017d0
namespace ns_init_hkcdPlanarGeometryPlanesCollectionTypeInfo {
extern const char* hkcdPlanarGeometryPlanesCollectionTypeInfo;
extern const char* hkcdPlanarGeometryPlanesCollectionTypeInfo_m_scopedName;
extern void* hkcdPlanarGeometryPlanesCollectionTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdPlanarGeometryPlanesCollectionTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdPlanarGeometryPlanesCollectionTypeInfo_m_vtable;
extern unsigned __int64 hkcdPlanarGeometryPlanesCollectionTypeInfo_m_size;
void* getVtablehkcdPlanarGeometryPlanesCollection();
void finishLoadedObjecthkcdPlanarGeometryPlanesCollection(void* apObject);
void cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection(void* apObject);

void init_hkcdPlanarGeometryPlanesCollectionTypeInfo()
{
	void* pType = getVtablehkcdPlanarGeometryPlanesCollection();
	hkcdPlanarGeometryPlanesCollectionTypeInfo = "hkcdPlanarGeometryPlanesCollection";
	hkcdPlanarGeometryPlanesCollectionTypeInfo_m_scopedName = "!hkcdPlanarGeometryPlanesCollection";
	hkcdPlanarGeometryPlanesCollectionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarGeometryPlanesCollection;
	hkcdPlanarGeometryPlanesCollectionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection;
	hkcdPlanarGeometryPlanesCollectionTypeInfo_m_vtable = pType;
	hkcdPlanarGeometryPlanesCollectionTypeInfo_m_size = 0x40;
}
}   // namespace ns_init_hkcdPlanarGeometryPlanesCollectionTypeInfo
