// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPolygonCollectionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x142b01830
namespace ns_init_hkcdPlanarGeometryPolygonCollectionClass {
class hkClass;
class hkClassEnum;
class hkClassMember;
class hkCustomAttributes;
struct hkClassInterface;

extern hkClass hkcdPlanarGeometryPolygonCollectionClass;
extern const hkClass hkcdPlanarGeometryPrimitivesCollection28Class;

hkClass* hkClass_ctor(hkClass* type, const char* name, const hkClass* parent, int32_t objectSize,
    const hkClassInterface* interfaces, int32_t interfaceCount, const hkClassEnum* enums, int32_t enumCount,
    const hkClassMember* members, int32_t memberCount, const void* defaults,
    const hkCustomAttributes* attributes, uint32_t flags, int32_t version);

void init_hkcdPlanarGeometryPolygonCollectionClass()
{
    hkClass_ctor(&hkcdPlanarGeometryPolygonCollectionClass, "hkcdPlanarGeometryPolygonCollection", &hkcdPlanarGeometryPrimitivesCollection28Class, 0xd90,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hkcdPlanarGeometryPolygonCollectionClass

// @f4 0x142b01890
namespace ns_init_hkcdPlanarGeometryPolygonCollectionTypeInfo {
extern const char* hkcdPlanarGeometryPolygonCollectionTypeInfo;
extern const char* hkcdPlanarGeometryPolygonCollectionTypeInfo_m_scopedName;
extern void* hkcdPlanarGeometryPolygonCollectionTypeInfo_m_finishLoadedObjectFunction;
extern void* hkcdPlanarGeometryPolygonCollectionTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkcdPlanarGeometryPolygonCollectionTypeInfo_m_vtable;
extern unsigned __int64 hkcdPlanarGeometryPolygonCollectionTypeInfo_m_size;
void* getVtablehkcdPlanarGeometryPolygonCollection();
void finishLoadedObjecthkcdPlanarGeometryPolygonCollection(void* apObject);
void cleanupLoadedObjecthkcdPlanarGeometryPolygonCollection(void* apObject);

void init_hkcdPlanarGeometryPolygonCollectionTypeInfo()
{
	void* pType = getVtablehkcdPlanarGeometryPolygonCollection();
	hkcdPlanarGeometryPolygonCollectionTypeInfo = "hkcdPlanarGeometryPolygonCollection";
	hkcdPlanarGeometryPolygonCollectionTypeInfo_m_scopedName = "!hkcdPlanarGeometryPolygonCollection";
	hkcdPlanarGeometryPolygonCollectionTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkcdPlanarGeometryPolygonCollection;
	hkcdPlanarGeometryPolygonCollectionTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkcdPlanarGeometryPolygonCollection;
	hkcdPlanarGeometryPolygonCollectionTypeInfo_m_vtable = pType;
	hkcdPlanarGeometryPolygonCollectionTypeInfo_m_size = 0xd90;
}
}   // namespace ns_init_hkcdPlanarGeometryPolygonCollectionTypeInfo
