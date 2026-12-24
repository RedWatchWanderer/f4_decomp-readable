// Functions of Havok/physics/physics/classes/reflections/hknpPhysicsSystemReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>

// @f4 0x1419b5f30
namespace ns_hknpPhysicsSystemData_staticClass {
extern unsigned char hknpPhysicsSystemDataClass[];

void* hknpPhysicsSystemData_staticClass()
{
    return hknpPhysicsSystemDataClass;
}
}   // namespace ns_hknpPhysicsSystemData_staticClass

// @f4 0x1419b5f40
namespace ns_finishLoadedObjecthknpPhysicsSystemData {
void hknpPhysicsSystemData_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthknpPhysicsSystemData(void* object)
{
    if (object != 0)
        hknpPhysicsSystemData_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthknpPhysicsSystemData

// @f4 0x1419b5f60
namespace ns_cleanupLoadedObjecthknpPhysicsSystemData {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpPhysicsSystemData(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpPhysicsSystemData

// @f4 0x1419b5f70
namespace ns_getVtablehknpPhysicsSystemData {
// src: REASONED 0x1419b5f70
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hknpPhysicsSystemData
{
public:
	hknpPhysicsSystemData(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehknpPhysicsSystemData()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hknpPhysicsSystemData obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehknpPhysicsSystemData
