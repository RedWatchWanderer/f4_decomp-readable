// Functions of Havok/animation/animation/animation/hkaAnnotationTrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>

// @f4 0x141a84410
namespace ns_hkaAnnotationTrack_ctor_void {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
};

void hkStringPtr_ctor_void(void*);

void* hkaAnnotationTrack_ctor_void(Object* apArg1)
{
    hkStringPtr_ctor_void(apArg1);
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m14 = 0x80000000;
    return apArg1;
}
}   // namespace ns_hkaAnnotationTrack_ctor_void
