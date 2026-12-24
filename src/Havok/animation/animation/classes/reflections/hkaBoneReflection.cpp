// Functions of Havok/animation/animation/classes/reflections/hkaBoneReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141a6a440
namespace ns_finishLoadedObjecthkaBone {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkaBone(void* object)
{
    if (object != 0)
        hkStringPtr_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkaBone

// @f4 0x141a6a460
namespace ns_cleanupLoadedObjecthkaBone {
void hkStringPtr_dtor();

void cleanupLoadedObjecthkaBone(void)
{
    hkStringPtr_dtor();
    return;
}
}   // namespace ns_cleanupLoadedObjecthkaBone

// @f4 0x141a6a470
namespace ns_hkaBone_ctor_hkFinishLoadedObjectFlag {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkaBone_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}
}   // namespace ns_hkaBone_ctor_hkFinishLoadedObjectFlag
