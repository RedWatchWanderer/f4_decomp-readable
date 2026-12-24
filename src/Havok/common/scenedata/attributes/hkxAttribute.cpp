// Functions of Havok/common/scenedata/attributes/hkxAttribute in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>

// @f4 0x141ab8490
namespace ns_hkxAttribute_ctor_void {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

void hkStringPtr_ctor_void(void*);

void* hkxAttribute_ctor_void(Object* apArg1)
{
    hkStringPtr_ctor_void(apArg1);
    apArg1->m8 = 0;
    return apArg1;
}
}   // namespace ns_hkxAttribute_ctor_void

// @f4 0x141ab84c0
namespace ns_hkxAttribute_ctor_hkFinishLoadedObjectFlag {
void hkStringPtr_ctor_hkFinishLoadedObjectFlag(void*);

void* hkxAttribute_ctor_hkFinishLoadedObjectFlag(void* apArg1)
{
    hkStringPtr_ctor_hkFinishLoadedObjectFlag(apArg1);
    return apArg1;
}
}   // namespace ns_hkxAttribute_ctor_hkFinishLoadedObjectFlag
