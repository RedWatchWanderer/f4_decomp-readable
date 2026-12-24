// Functions of Havok/common/geometryutilities/classes/reflections/hkMemoryMeshBodyReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x141aab1e0
namespace ns_hkMemoryMeshBody_staticClass {
extern unsigned char hkMemoryMeshBodyClass[];

void* hkMemoryMeshBody_staticClass()
{
    return hkMemoryMeshBodyClass;
}
}   // namespace ns_hkMemoryMeshBody_staticClass

// @f4 0x141aab1f0
namespace ns_finishLoadedObjecthkMemoryMeshBody {
void hkMemoryMeshBody_ctor(void* object);

void finishLoadedObjecthkMemoryMeshBody(void* object)
{
    if (object != 0)
        hkMemoryMeshBody_ctor(object);
}
}   // namespace ns_finishLoadedObjecthkMemoryMeshBody

// @f4 0x141aab210
namespace ns_cleanupLoadedObjecthkMemoryMeshBody {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkMemoryMeshBody(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkMemoryMeshBody

// @f4 0x141aab220
namespace ns_getVtablehkMemoryMeshBody {
// src: REASONED 0x141aab220
//
// A generated vtable getter: it builds one default object of the type with the
// finish-loaded flag clear and reports the first word of it, which is the type's
// virtual table pointer.

class hkFinishLoadedObjectFlag
{
public:
	int m_flag;
};

class hkMemoryMeshBody
{
public:
	hkMemoryMeshBody(hkFinishLoadedObjectFlag flag);

	unsigned char m_state[0x78];
};

void* getVtablehkMemoryMeshBody()
{
	hkFinishLoadedObjectFlag flag;
	flag.m_flag = 0;
	hkMemoryMeshBody obj(flag);
	return *(void**)(&obj);
}
}   // namespace ns_getVtablehkMemoryMeshBody
