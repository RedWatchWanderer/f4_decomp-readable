// Functions of Havok/physics/physics/collide/filter/disablecollision/hknpDisableCollisionFilter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f92890
namespace ns_hknpDisableCollisionFilter_ctor_void {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char hknpDisableCollisionFilter_vftable[];

Object* hknpDisableCollisionFilter_ctor_void(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = hknpDisableCollisionFilter_vftable;
    return apArg1;
}
}   // namespace ns_hknpDisableCollisionFilter_ctor_void

// @f4 0x141f928b0
namespace ns_hknpDisableCollisionFilter_filterBodyPairs {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hknpDisableCollisionFilter_filterBodyPairs();
};

int BGSActionData::hknpDisableCollisionFilter_filterBodyPairs() {
    return 0;
}
}   // namespace ns_hknpDisableCollisionFilter_filterBodyPairs

// @f4 0x141f928c0
namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_u_char {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_u_char()
{
    return false;
}
}   // namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_u_char

// @f4 0x141f928d0
namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_hknpBodyId_hknpBodyId {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_hknpBodyId_hknpBodyId()
{
    return false;
}
}   // namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_hknpBodyId_hknpBodyId

// @f4 0x141f928e0
namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_hknpQueryFilterData_hknpBody {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_hknpQueryFilterData_hknpBody()
{
    return false;
}
}   // namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_hknpCollisionQueryType_Enum_hknpQueryFilterData_hknpBody

// @f4 0x141f928f0
namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_hknpDisableCollisionFilter {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled_hknpDisableCollisionFilter()
{
    return false;
}
}   // namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_hknpDisableCollisionFilter

// @f4 0x141f92900
namespace ns_hknpDisableCollisionFilter_getInstancePtr {
extern unsigned char hknpDisableCollisionFilter_g_instance[];

void* hknpDisableCollisionFilter_getInstancePtr()
{
    return hknpDisableCollisionFilter_g_instance;
}
}   // namespace ns_hknpDisableCollisionFilter_getInstancePtr
