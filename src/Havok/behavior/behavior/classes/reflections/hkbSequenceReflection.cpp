// Functions of Havok/behavior/behavior/classes/reflections/hkbSequenceReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <intrin.h>

// @f4 0x1418e1e30
namespace ns_hkbSequence_staticClass {
extern unsigned char hkbSequenceClass[];

void* hkbSequence_staticClass()
{
    return hkbSequenceClass;
}
}   // namespace ns_hkbSequence_staticClass

// @f4 0x1418e1e40
namespace ns_finishLoadedObjecthkbSequence {
void hkbSequence_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbSequence(void* object)
{
    if (object != 0)
        hkbSequence_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbSequence

// @f4 0x1418e1e60
namespace ns_cleanupLoadedObjecthkbSequence {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbSequence(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbSequence

// @f4 0x1418e1e70
namespace ns_getVtablehkbSequence {
void hkbSequence_ctor_hkFinishLoadedObjectFlag(void* pObject, int flag);

void* getVtablehkbSequence()
{
    char object[0x100];
    hkbSequence_ctor_hkFinishLoadedObjectFlag(object, 0);
    return *(void**)object;
}
}   // namespace ns_getVtablehkbSequence
