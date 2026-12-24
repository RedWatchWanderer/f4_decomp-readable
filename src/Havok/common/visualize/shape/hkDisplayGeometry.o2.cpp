// Functions of Havok/common/visualize/shape/hkDisplayGeometry in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141927fd0
namespace ns_hkDisplayGeometry_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
};

extern unsigned char hkBaseObject_vftable[];
extern unsigned char hkDisplayGeometry_vftable[];

void* hkDisplayGeometry_dtor(Object* apArg1)
{
    apArg1->m0 = hkDisplayGeometry_vftable;
    if (apArg1->m10 != 0)
    {
        apArg1->m10->vf0(1);
        apArg1->m10 = 0;
    }
    apArg1->m0 = hkBaseObject_vftable;
    return hkBaseObject_vftable;
}
}   // namespace ns_hkDisplayGeometry_dtor
