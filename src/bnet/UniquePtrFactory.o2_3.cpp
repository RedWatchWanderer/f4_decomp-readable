// Functions of bnet/UniquePtrFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <vector>
#include <string.h>
#include <windows.h>
#include <Windows.h>
#include <memory>
#include <new>
#include <intrin.h>

// @f4 0x142649bb0
namespace ns_bnet_impl_UniquePtrFactory_Create_27 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_29(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_27(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_29);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_27

// @f4 0x142649ee0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_37 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_38(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_37(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_37(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_38(this, name, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_37
