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
