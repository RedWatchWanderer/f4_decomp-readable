// Functions of Havok/geometry/collide/classes/reflections/hkcdShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <new>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141de9f80
namespace ns_finishLoadedObjecthkcdShape {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hkcdShape_ctor(void* apThis);

void finishLoadedObjecthkcdShape(void* apThis)
{
	if (apThis)
		hkcdShape_ctor(apThis);
}
}   // namespace ns_finishLoadedObjecthkcdShape

// @f4 0x141de9fa0
namespace ns_cleanupLoadedObjecthkcdShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkcdShape(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkcdShape

// @f4 0x141de9fb0
namespace ns_getVtablehkcdShape {
// src: PC_PDB_2019 0x141de9fb0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hkcdShape
{
public:
    hkcdShape(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x20];
};

void* getVtablehkcdShape()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hkcdShape shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtablehkcdShape

// @f4 0x141de9fd0
namespace ns_cleanupLoadedObjecthkcdShapeDispatchType {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdShapeDispatchType() {
}
}   // namespace ns_cleanupLoadedObjecthkcdShapeDispatchType

// @f4 0x141de9fe0
namespace ns_cleanupLoadedObjecthkcdShapeInfoCodecType {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdShapeInfoCodecType() {
}
}   // namespace ns_cleanupLoadedObjecthkcdShapeInfoCodecType

// @f4 0x141de9ff0
namespace ns_cleanupLoadedObjecthkcdShapeType {
// Empty stub: returns immediately without touching any state.
void cleanupLoadedObjecthkcdShapeType() {
}
}   // namespace ns_cleanupLoadedObjecthkcdShapeType
