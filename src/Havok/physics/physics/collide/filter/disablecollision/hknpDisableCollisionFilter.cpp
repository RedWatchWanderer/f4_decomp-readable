// Functions of Havok/physics/physics/collide/filter/disablecollision/hknpDisableCollisionFilter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141f92890
namespace ns_hknpDisableCollisionFilter_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char hknpDisableCollisionFilter_vftable[];

Object* hknpDisableCollisionFilter_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    apArg1->m10 = 0;
    apArg1->m0 = hknpDisableCollisionFilter_vftable;
    return apArg1;
}
}   // namespace ns_hknpDisableCollisionFilter_ctor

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
namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_uchar {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled_uchar()
{
    return false;
}
}   // namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_uchar

// @f4 0x141f928d0
namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_hknpBodyId {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled_hknpBodyId()
{
    return false;
}
}   // namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_hknpBodyId

// @f4 0x141f928e0
namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_hknpQueryFilterData {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled_hknpQueryFilterData()
{
    return false;
}
}   // namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_hknpQueryFilterData

// @f4 0x141f928f0
namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_bool {
// BGSAIWorldLocation virtual slot 20: the base location always reports false.
bool hknpDisableCollisionFilter_isCollisionEnabled_bool()
{
    return false;
}
}   // namespace ns_hknpDisableCollisionFilter_isCollisionEnabled_bool

// @f4 0x141f92900
namespace ns_hknpDisableCollisionFilter_getInstancePtr {
extern unsigned char hknpDisableCollisionFilter_g_instance[];

void* hknpDisableCollisionFilter_getInstancePtr()
{
    return hknpDisableCollisionFilter_g_instance;
}
}   // namespace ns_hknpDisableCollisionFilter_getInstancePtr

// @f4 0x142b14e50
namespace ns_init_hknpDisableCollisionFilter_g_instance {
struct GlobalObject;
extern GlobalObject hknpDisableCollisionFilter_g_instance;
void hknpDisableCollisionFilter_ctor(GlobalObject* object);
void atexit_hknpDisableCollisionFilter_g_instance();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_hknpDisableCollisionFilter_g_instance()
{
    hknpDisableCollisionFilter_ctor(&hknpDisableCollisionFilter_g_instance);
    return atexit_atonexit(atexit_hknpDisableCollisionFilter_g_instance);
}
}   // namespace ns_init_hknpDisableCollisionFilter_g_instance

// @f4 0x142c00ab0
namespace ns_atexit_hknpDisableCollisionFilter_g_instance {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char hkBaseObject_vftable;
extern void* hknpDisableCollisionFilter_g_instance;

void atexit_hknpDisableCollisionFilter_g_instance()
{
    hknpDisableCollisionFilter_g_instance = &hkBaseObject_vftable;
}
}   // namespace ns_atexit_hknpDisableCollisionFilter_g_instance
