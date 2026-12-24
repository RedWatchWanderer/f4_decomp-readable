// Functions of Havok/physics/physics/collide/shape/composite/compound/hknpCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141659f80
namespace ns_hknpCompoundShapeCinfo_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    void* m20; // +0x20
};


Object* hknpCompoundShapeCinfo_ctor_void(Object* apArg1)
{
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    return apArg1;
}
}   // namespace ns_hknpCompoundShapeCinfo_ctor_void

// @f4 0x141659fa0
namespace ns_hknpCompoundShapeCinfo_ctor_hknpShapeInstance_int_hknpShape_MassConfig {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
    void* m20; // +0x20
};


Object* hknpCompoundShapeCinfo_ctor_hknpShapeInstance_int_hknpShape_MassConfig(Object* apArg1, void* apArg2, int apArg3, void* apArg4)
{
    apArg1->m0 = apArg2;
    apArg1->m8 = apArg3;
    apArg1->mc = 0;
    apArg1->m10 = 0;
    apArg1->m20 = 0;
    apArg1->m18 = apArg4;
    return apArg1;
}
}   // namespace ns_hknpCompoundShapeCinfo_ctor_hknpShapeInstance_int_hknpShape_MassConfig

// @f4 0x141659fd0
namespace ns_hknpCompoundShape_setInstanceEnabled {
typedef uint64_t vfunc_t(...);

void hkSignal1_unsigned_char_fire(uint8_t *, uint8_t);

void hknpCompoundShape_setInstanceEnabled(uint8_t *self,short a2,uint8_t a3)
{
    char v1;
    struct { uint8_t v; } w_v2;
    uint32_t v3;
    int64_t v4;

    v4 = (int64_t)a2 * 0x80 + *(int64_t *)(self + 0x60);
    v3 = *(uint32_t *)(v4 + 0xc);
    if (((uint8_t)(v3 >> 6) & 1) != a3) {
        if (a3 != 0) {
            v3 = v3 & 0xc0ffffff | 0x40;
        }
        else {
            v3 = v3 & 0xc0ffffbf;
        }
        *(uint32_t *)(v4 + 0xc) = v3 | 0x3f000000;
        v1 = (char)((*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0xf0)))(self));
        w_v2.v = '\x02';
        if (v1 != '\0') {
            w_v2.v = '\x03';
        }
        hkSignal1_unsigned_char_fire((uint8_t *)(self + 0xa8),w_v2.v);
    }
    return;
}
}   // namespace ns_hknpCompoundShape_setInstanceEnabled
