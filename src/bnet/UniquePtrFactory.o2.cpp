// Functions of bnet/UniquePtrFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <algorithm>
#include <memory>
#include <new>
#include <cstdarg>
#include <type_traits>
#include <xmmintrin.h>
#include <utility>
#include <vector>

// @f4 0x142608200
namespace ns_bnet_impl_UniquePtrFactory_Create_9 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_9(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_9(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_9);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_9

// @f4 0x142608370
namespace ns_bnet_impl_UniquePtrFactory_Create_10 {
// The callback handle stores a heap object and the routine that releases it.
// src: vtable names in the constructing caller (bnet::CallbackWrapper<>).
struct VolatileSlot {
    volatile int value;
    char unused[12];
};

struct CallbackHandle {
    void* object;
    void (*release)(CallbackHandle*);

    CallbackHandle(void* anObject);
};

void bnet_impl_Memory_Deleter_10(CallbackHandle*);

CallbackHandle::CallbackHandle(void* anObject)
{
    VolatileSlot slot;
    slot.value = 0;
    object = anObject;
    release = &bnet_impl_Memory_Deleter_10;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_10

// @f4 0x1426084e0
namespace ns_bnet_impl_UniquePtrFactory_Create_11 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_11(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_11(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_11);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_11

// @f4 0x142611870
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Fulfillment_UpdateFirstPartyEntitlementRequest
