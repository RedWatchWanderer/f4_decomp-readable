// Functions of Havok/physics/physics/classes/reflections/hknpScaledConvexShapeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <windows.h>

// @f4 0x141defc20
namespace ns_finishLoadedObjecthknpScaledConvexShape {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpScaledConvexShape_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpScaledConvexShape(void* apThis)
{
	if (apThis)
		hknpScaledConvexShape_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthknpScaledConvexShape

// @f4 0x141defc40
namespace ns_cleanupLoadedObjecthknpScaledConvexShape {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpScaledConvexShape(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpScaledConvexShape

// @f4 0x141defc50
namespace ns_getVtablehknpScaledConvexShape {
// src: PC_PDB_2019 0x141defc50
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hknpScaledConvexShape
{
public:
	hknpScaledConvexShape(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x68];
};

void* getVtablehknpScaledConvexShape()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hknpScaledConvexShape obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehknpScaledConvexShape

// @f4 0x141defc80
namespace ns_finishLoadedObjecthknpScaledConvexShapeBase {
// Same code as 0x1414d8440 (matched). Original name unknown.

void hknpScaledConvexShapeBase_ctor_hkFinishLoadedObjectFlag(void* apThis);

void finishLoadedObjecthknpScaledConvexShapeBase(void* apThis)
{
	if (apThis)
		hknpScaledConvexShapeBase_ctor_hkFinishLoadedObjectFlag(apThis);
}
}   // namespace ns_finishLoadedObjecthknpScaledConvexShapeBase

// @f4 0x141defca0
namespace ns_cleanupLoadedObjecthknpScaledConvexShapeBase {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthknpScaledConvexShapeBase(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpScaledConvexShapeBase

// @f4 0x141defcb0
namespace ns_getVtablehknpScaledConvexShapeBase {
// src: PC_PDB_2019 0x141defcb0

class hkFinishLoadedObjectFlag
{
public:
    int m_i;
};

class hknpScaledConvexShapeBase
{
public:
    hknpScaledConvexShapeBase(hkFinishLoadedObjectFlag flag);

private:
    unsigned char m_state[0x60];
};

void* getVtablehknpScaledConvexShapeBase()
{
    hkFinishLoadedObjectFlag flag = { 0 };
    hknpScaledConvexShapeBase shape(flag);
    return *(void**)&shape;
}
}   // namespace ns_getVtablehknpScaledConvexShapeBase
