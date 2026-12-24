// Functions of Havok/physics/physics/classes/reflections/hknpShapeTypeReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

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
