// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPolygonCollectionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9810
namespace ns_finishLoadedObjecthkcdPlanarGeometryPolygonCollection {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkcdPlanarGeometryPolygonCollection_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthkcdPlanarGeometryPolygonCollection(void* apThis)
{
	if (apThis)
		hkcdPlanarGeometryPolygonCollection_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthkcdPlanarGeometryPolygonCollection

// @f4 0x141de9830
namespace ns_cleanupLoadedObjecthkcdPlanarGeometryPolygonCollection {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdPlanarGeometryPolygonCollection(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdPlanarGeometryPolygonCollection

// @f4 0x141de9840
namespace ns_getVtablehkcdPlanarGeometryPolygonCollection {
void hkcdPlanarGeometryPolygonCollection_ctor_hkFinishLoadedObjectFlag(void* buffer, uint32_t flags);

void* getVtablehkcdPlanarGeometryPolygonCollection()
{
    uint8_t buffer[0xd88];
    hkcdPlanarGeometryPolygonCollection_ctor_hkFinishLoadedObjectFlag(buffer, 0);
    return *(void**)buffer;
}
}   // namespace ns_getVtablehkcdPlanarGeometryPolygonCollection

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
