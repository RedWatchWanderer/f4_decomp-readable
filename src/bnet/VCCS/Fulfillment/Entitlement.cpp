// Functions of bnet/VCCS/Fulfillment/Entitlement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <algorithm>
#include <cstring>
#include <memory>
#include <stdlib.h>

// @f4 0x142612150
namespace ns_bnet_VCCS_Fulfillment_Entitlement_dtor {
extern uint64_t (*bnet_impl_detail_ToValue_ctor_helper_address)(uint64_t);

void bnet_VCCS_Fulfillment_Entitlement_dtor(uint64_t arg1)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1e8);
    if (!(value131 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value131);
        *reinterpret_cast<uint64_t*>(arg1 + 0x1e8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x1f0) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x1f8) = static_cast<uint64_t>(0);
    }
    const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
    if (!(value541 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value541);
        *reinterpret_cast<uint64_t*>(arg1 + 0x68) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x70) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x78) = static_cast<uint64_t>(0);
    }
    const uint64_t value811 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value811 == 0)) {
        bnet_impl_detail_ToValue_ctor_helper_address(value811);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = static_cast<uint64_t>(0);
    }
}
}   // namespace ns_bnet_VCCS_Fulfillment_Entitlement_dtor

// @f4 0x1426e1a70
namespace ns_bnet_VCCS_Fulfillment_Entitlement_ctor_void {
struct Cursor
{
    void* volatile head;    // 0x00
    void* volatile tail;    // 0x08
    void* a;                // 0x10
    void* b;                // 0x18
    volatile char flag;              // 0x20

    void Reset()
    {
        head = 0;
        tail = 0;
        a = 0;
        b = 0;
        flag = 0;
        tail = head;
    }
};

struct Big
{
    char pad00[8];
    Cursor first;             // 0x08
    char pad30[0x68 - 0x30];
    Cursor second;            // 0x68
    char pad90[0xe0 - 0x90];
    void* extra;                        // 0xe0
    char extraFlag;                     // 0xe8
    char padE9[0x1e8 - 0xe9];
    Cursor third;             // 0x1e8
};

Big* bnet_VCCS_Fulfillment_Entitlement_ctor_void(Big* self)
{
    self->first.Reset();
    self->second.Reset();
    self->extra = 0;
    self->extraFlag = 0;
    self->third.Reset();
    return self;
}
}   // namespace ns_bnet_VCCS_Fulfillment_Entitlement_ctor_void
