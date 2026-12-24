// Functions of bnet/UniquePtrFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>
#include <intrin.h>
#include <utility>
#include <winhttp.h>
#include <memory>

// @f4 0x1425fbba0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_6 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback_address[];
void bnet_UniquePtr_StaticCast_7(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_6(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_7(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback_address, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_6

// @f4 0x142620c40
namespace ns_bnet_impl_UniquePtrFactory_Create_19 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_21(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_19(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_21);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_19

// @f4 0x142620c70
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcPagedContentListResult {
struct CallbackRecord;
void bnet_impl_Memory_Deleter_bnet_UgcPagedContentListResult(CallbackRecord* record);

typedef std::unique_ptr<CallbackRecord, void (*)(CallbackRecord*)> CallbackRecordPtr;

CallbackRecordPtr bnet_impl_UniquePtrFactory_Create_bnet_UgcPagedContentListResult(CallbackRecord* record)
{
    return CallbackRecordPtr(record, bnet_impl_Memory_Deleter_bnet_UgcPagedContentListResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcPagedContentListResult
