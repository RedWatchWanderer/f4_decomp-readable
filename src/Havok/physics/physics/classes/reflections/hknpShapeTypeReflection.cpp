// Functions of Havok/physics/physics/classes/reflections/hknpShapeTypeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1417b9e90
namespace ns_hknpShapeType_staticClass {
extern unsigned char hknpShapeTypeClass[];

void* hknpShapeType_staticClass()
{
    return hknpShapeTypeClass;
}
}   // namespace ns_hknpShapeType_staticClass

// @f4 0x1417b9ea0
namespace ns_hknpCollisionDispatchType_staticClass {
extern unsigned char hknpCollisionDispatchTypeClass[];

void* hknpCollisionDispatchType_staticClass()
{
    return hknpCollisionDispatchTypeClass;
}
}   // namespace ns_hknpCollisionDispatchType_staticClass

// @f4 0x1417b9eb0
namespace ns_cleanupLoadedObjecthknpCollisionDispatchType {
// src: PC_PDB_2019 0x1417b9eb0
extern "C" void cleanupLoadedObjecthknpCollisionDispatchType(void* p)
{
}
}   // namespace ns_cleanupLoadedObjecthknpCollisionDispatchType

// @f4 0x1417b9ec0
namespace ns_cleanupLoadedObjecthknpShapeType {
// src: PC_PDB_2019 0x1417b9ec0
extern "C" void cleanupLoadedObjecthknpShapeType(void* p)
{
}
}   // namespace ns_cleanupLoadedObjecthknpShapeType

// @f4 0x142ae1c80
namespace ns_init_hknpCollisionDispatchTypeClass {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char hknpCollisionDispatchTypeEnums[];
extern unsigned char hknpCollisionDispatchTypeClass[];

void hkClass_ctor(void* registry, const char* name, void* typeInfo, int typeSize,
                   void* primary, int primaryFlags, void* secondary, int secondaryFlags,
                   void* tertiary, int tertiaryFlags, void* auxiliary, void* context,
                   int auxiliaryFlags, int contextFlags);

void init_hknpCollisionDispatchTypeClass()
{
    hkClass_ctor(hknpCollisionDispatchTypeClass, "hknpCollisionDispatchType", 0, 1,
                  0, 0, hknpCollisionDispatchTypeEnums, 1, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpCollisionDispatchTypeClass

// @f4 0x142ae1ce0
namespace ns_init_hknpShapeTypeClass {
extern char hknpShapeTypeClass;
extern char hknpShapeTypeEnums;
void hkClass_ctor(void *registry, const char *name, void *parent, int count, void *data,
                   int flags, void *items, int itemCount, void *attributes, int attributeCount,
                   void *defaults, void *interfaces, int version, int reserved);

void init_hknpShapeTypeClass()
{
    hkClass_ctor(&hknpShapeTypeClass, "hknpShapeType", 0, 1, 0, 0, &hknpShapeTypeEnums,
                  1, 0, 0, 0, 0, 0, 0);
}
}   // namespace ns_init_hknpShapeTypeClass
