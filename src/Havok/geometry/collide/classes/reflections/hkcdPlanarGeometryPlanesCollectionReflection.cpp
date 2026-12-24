// Functions of Havok/geometry/collide/classes/reflections/hkcdPlanarGeometryPlanesCollectionReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de97a0
namespace ns_finishLoadedObjecthkcdPlanarGeometryPlanesCollection {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkcdPlanarGeometryPlanesCollection_ctor(void* apThis);

void finishLoadedObjecthkcdPlanarGeometryPlanesCollection(void* apThis)
{
	if (apThis)
		hkcdPlanarGeometryPlanesCollection_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkcdPlanarGeometryPlanesCollection

// @f4 0x141de97c0
namespace ns_cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdPlanarGeometryPlanesCollection

// @f4 0x141de97d0
namespace ns_getVtablehkcdPlanarGeometryPlanesCollection {
// addr: 0x141de9030
// src: reasoned from disassembly of hkMemoryResourceContainer construction

struct hkFinishLoadedObjectFlag
{
    int m_finishing;
};

struct hkMemoryResourceContainer_141de9030
{
    void* vtable;
    long long m_field0;
    long long m_field1;
    long long m_field2;
    long long m_field3;
    long long m_field4;
    long long m_field5;
};

extern "C" {
void hkcdPlanarGeometryPlanesCollection_ctor(hkMemoryResourceContainer_141de9030* self, hkFinishLoadedObjectFlag flag);
}

void* getVtablehkcdPlanarGeometryPlanesCollection()
{
    hkFinishLoadedObjectFlag flag = {0};
    hkMemoryResourceContainer_141de9030 obj;
    hkcdPlanarGeometryPlanesCollection_ctor(&obj, flag);
    return obj.vtable;
}
}   // namespace ns_getVtablehkcdPlanarGeometryPlanesCollection
