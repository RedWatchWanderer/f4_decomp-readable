// Functions of Havok/physics/physics/classes/reflections/hknpDestructionShapePropertiesReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>

// @f4 0x141e05e80
namespace ns_hknpDestructionShapeProperties_staticClass {
extern unsigned char hknpDestructionShapePropertiesClass[];

void* hknpDestructionShapeProperties_staticClass()
{
    return hknpDestructionShapePropertiesClass;
}
}   // namespace ns_hknpDestructionShapeProperties_staticClass

// @f4 0x141e05e90
namespace ns_finishLoadedObjecthknpDestructionShapeProperties {
void hknpDestructionShapeProperties_ctor(void* object);

void finishLoadedObjecthknpDestructionShapeProperties(void* object)
{
    if (object != 0)
        hknpDestructionShapeProperties_ctor(object);
}
}   // namespace ns_finishLoadedObjecthknpDestructionShapeProperties

// @f4 0x141e05eb0
namespace ns_cleanupLoadedObjecthknpDestructionShapeProperties {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthknpDestructionShapeProperties(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthknpDestructionShapeProperties

// @f4 0x141e05ec0
namespace ns_getVtablehknpDestructionShapeProperties {
void hknpDestructionShapeProperties_ctor(void* pObject, int flag);

void* getVtablehknpDestructionShapeProperties()
{
    char object[0x60];
    hknpDestructionShapeProperties_ctor(object, 0);
    return *(void**)object;
}
}   // namespace ns_getVtablehknpDestructionShapeProperties
