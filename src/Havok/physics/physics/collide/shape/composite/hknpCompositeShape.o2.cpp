// Functions of Havok/physics/physics/collide/shape/composite/hknpCompositeShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <algorithm>
#include <intrin.h>

// @f4 0x1414e2d40
namespace ns_hknpCompositeShape_ctor_void {
struct Object;

struct Object
{
    void* m0;
    unsigned int m8;
    uint8_t padc[0x4];
    __int64 m10;
    void* m18;
    void* m20;
    uint8_t pad28[0x8];
    unsigned char m30;
    uint8_t pad31[0x27];
    unsigned int m58;
};

extern unsigned char hknpCompositeShape_vftable[];
void hknpSparseCompactMap_unsigned_short_ctor(void*);

void* hknpCompositeShape_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m20 = 0;
    apArg1->m18 = 0;
    apArg1->m10 = 0x2000000;
    apArg1->m0 = hknpCompositeShape_vftable;
    hknpSparseCompactMap_unsigned_short_ctor(&apArg1->m30);
    (&apArg1->m58)[0] = 0xffffffff;
    (*(unsigned short*)&apArg1->m10) |= 4;
    return apArg1;
}
}   // namespace ns_hknpCompositeShape_ctor_void

// @f4 0x1414e2d90
namespace ns_hknpCompositeShape_getClassType {
extern unsigned char hknpCompositeShapeClass[];

void* hknpCompositeShape_getClassType()
{
    return hknpCompositeShapeClass;
}
}   // namespace ns_hknpCompositeShape_getClassType
