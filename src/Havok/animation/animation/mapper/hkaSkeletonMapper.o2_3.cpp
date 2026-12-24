// Functions of Havok/animation/animation/mapper/hkaSkeletonMapper in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141873340
namespace ns_hkaSkeletonMapper_ctor_hkaSkeletonMapperData {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char hkaSkeletonMapper_vftable[];
void hkaSkeletonMapperData_operator_assign(void*, void*);
void hkaSkeletonMapperData_ctor_void(void*, void*);

void* hkaSkeletonMapper_ctor(Object* apArg1, void* apArg2)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m0 = hkaSkeletonMapper_vftable;
    hkaSkeletonMapperData_ctor_void(&apArg1->m10, apArg2);
    hkaSkeletonMapperData_operator_assign(&apArg1->m10, apArg2);
    return apArg1;
}
}   // namespace ns_hkaSkeletonMapper_ctor_hkaSkeletonMapperData
