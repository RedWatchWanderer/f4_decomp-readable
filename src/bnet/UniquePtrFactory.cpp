// Functions of bnet/UniquePtrFactory in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <bitset>
#include <new>
#include <memory>
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <type_traits>
#include <chrono>
#include <vector>
#include <stdarg.h>
#include <cstdint>
#include <string.h>
#include <utility>
#include <algorithm>
#include <cstring>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdarg>
#include <xmemory>
#include <stdexcept>
#include <xutility>
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include <xmemory0>
#include <stddef.h>

// @f4 0x1425aebb0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_EmptyTerminationCB {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_EmptyTerminationCB(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_EmptyTerminationCB(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_EmptyTerminationCB);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_EmptyTerminationCB

// @f4 0x1425aed20
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_Job {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_Job(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_Job(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_Job);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_Job

// @f4 0x1425af1b0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_EmptyTerminationCB {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_EmptyTerminationCB(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_BNetError_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_EmptyTerminationCB

// @f4 0x1425de200
namespace ns_bnet_impl_UniquePtrFactory_Create {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create

// @f4 0x1425de370
namespace ns_bnet_impl_UniquePtrFactory_Create_2 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_2(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_2(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_2);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_2

// @f4 0x1425de4e0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_LogoutFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_LogoutFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_LogoutFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_LogoutFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_LogoutFlow

// @f4 0x1425dea10
namespace ns_bnet_impl_UniquePtrFactory_StaticCast {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_2(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_2(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast

// @f4 0x1425dea70
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_2 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_3(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_2(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_3(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_2

// @f4 0x1425e0700
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_BaseHttpRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_BaseHttpRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_BaseHttpRequest

// @f4 0x1425ee1d0
namespace ns_bnet_impl_UniquePtrFactory_Create_3 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_3(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_3(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_3);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_3

// @f4 0x1425ee340
namespace ns_bnet_impl_UniquePtrFactory_Create_4 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_4(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_4(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_4);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_4

// @f4 0x1425eed20
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_3 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_4(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_3(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_3(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_4(this, name, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_3

// @f4 0x1425eed80
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_4 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_5(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_4(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_4(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_5(this, name, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_4

// @f4 0x1425eede0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Job(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_bnet_HttpTransport_StaticCast_bnet_Job_bnet_HttpTransport(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Job as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport(void* name, void* unused, void* context)
{
    bnet_UniquePtr_bnet_HttpTransport_StaticCast_bnet_Job_bnet_HttpTransport(this, name, bnet_impl_Memory_Deleter_bnet_Job, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_HttpTransport

// @f4 0x1425f8bd0
namespace ns_bnet_impl_UniquePtrFactory_Create_5 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_5(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_5(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_5);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_5

// @f4 0x1425f8d40
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UserProcessor {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_UserProcessor(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_UserProcessor(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_UserProcessor);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UserProcessor

// @f4 0x1425f9070
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_5 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_6(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_5(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_5(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_6(this, name, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_5

// @f4 0x1425fd260
namespace ns_bnet_impl_UniquePtrFactory_Create_6 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_6(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_6(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_6);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_6

// @f4 0x1425fd3f0
namespace ns_bnet_impl_UniquePtrFactory_Create_7 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_7(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_7(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_7);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_7

// @f4 0x1425fd580
namespace ns_bnet_impl_UniquePtrFactory_Create_8 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_8(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_8(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_8);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_8

// @f4 0x1425fdd40
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_7 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_address[];
void bnet_UniquePtr_StaticCast_8(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_7(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_8(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_address, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_7

// @f4 0x1425fdda0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_8 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_9(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_8(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_8(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_9(this, name, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_8

// @f4 0x1425fde00
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_9 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_address[];
void bnet_UniquePtr_StaticCast_10(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_9(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_10(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo_address, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_9

// @f4 0x142601620
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AnonymousAuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_AnonymousAuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_AnonymousAuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_AnonymousAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AnonymousAuthenticationFlow

// @f4 0x142601650
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_ExternalServiceRetrieveAccountRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_ExternalServiceRetrieveAccountRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_ExternalServiceRetrieveAccountRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_ExternalServiceRetrieveAccountRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_ExternalServiceRetrieveAccountRequest

// @f4 0x142601680
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameAccountExternalLinkConflictResolveFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_GameAccountExternalLinkConflictResolveFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_GameAccountExternalLinkConflictResolveFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_GameAccountExternalLinkConflictResolveFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameAccountExternalLinkConflictResolveFlow

// @f4 0x1426016b0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameAccountExternalLinkFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_GameAccountExternalLinkFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_GameAccountExternalLinkFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_GameAccountExternalLinkFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameAccountExternalLinkFlow

// @f4 0x1426016e0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameAccountGameCodeAuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_GameAccountGameCodeAuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_GameAccountGameCodeAuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_GameAccountGameCodeAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameAccountGameCodeAuthenticationFlow

// @f4 0x142601710
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameAccountLinkConflictResolveFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_GameAccountLinkConflictResolveFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_GameAccountLinkConflictResolveFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_GameAccountLinkConflictResolveFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameAccountLinkConflictResolveFlow

// @f4 0x142601740
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameAccountLinkFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_GameAccountLinkFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_GameAccountLinkFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_GameAccountLinkFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameAccountLinkFlow

// @f4 0x142601770
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameCodeAuthenticationFlow {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_GameCodeAuthenticationFlow(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_GameCodeAuthenticationFlow(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_GameCodeAuthenticationFlow);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_GameCodeAuthenticationFlow

// @f4 0x1426017a0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountJob {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_RetrieveExternalAccountJob(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountJob(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_RetrieveExternalAccountJob);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountJob

// @f4 0x1426017d0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_SessionValidateRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_SessionValidateRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_SessionValidateRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_SessionValidateRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_SessionValidateRequest

// @f4 0x142609260
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_10 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_address[];
void bnet_UniquePtr_StaticCast_11(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_10(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_11(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo_address, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_10

// @f4 0x1426092c0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_11 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_12(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_11(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_11(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_12(this, name, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_11

// @f4 0x142609320
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_12 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_13(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_12(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_12(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_13(this, name, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_12

// @f4 0x142610dc0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_BalanceRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_BalanceRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_BalanceRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_BalanceRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_BalanceRequest

// @f4 0x142610df0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseRequest

// @f4 0x142612c50
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_GetItemRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_GetItemRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_GetItemRequest

// @f4 0x142612c80
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_ListItemsRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_ListItemsRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_ListItemsRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_ListItemsRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_ListItemsRequest

// @f4 0x142613fc0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_Status_GetExtServerStatusRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_Status_GetExtServerStatusRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_Status_GetExtServerStatusRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_Status_GetExtServerStatusRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_Status_GetExtServerStatusRequest

// @f4 0x142614420
namespace ns_bnet_impl_UniquePtrFactory_Create_12 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_12(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_12(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_12);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_12

// @f4 0x142614840
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_13 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_14(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_13(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_14(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_13

// @f4 0x142615390
namespace ns_bnet_impl_UniquePtrFactory_Create_13 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_13(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_13(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_13);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_13

// @f4 0x1426154b0
namespace ns_bnet_impl_UniquePtrFactory_Create_14 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_14(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_14(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_14);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_14

// @f4 0x1426155d0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcChunkUploadResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_UgcChunkUploadResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_UgcChunkUploadResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_UgcChunkUploadResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcChunkUploadResult

// @f4 0x142615fb0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_14 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_15(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_14(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_14(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_15(this, name, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_14

// @f4 0x142616010
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_15 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_u_int64_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_16(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_15(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_16(self, input, bnet_impl_Memory_Deleter_bnet_Callback_u_int64_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_15

// @f4 0x142616070
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_16 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_17(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_16(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_17(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_16

// @f4 0x142618df0
namespace ns_bnet_impl_UniquePtrFactory_Create_15 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_17(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_15(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_17);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_15

// @f4 0x142618f10
namespace ns_bnet_impl_UniquePtrFactory_Create_16 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_18(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_16(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_18);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_16

// @f4 0x142618fa0
namespace ns_bnet_impl_UniquePtrFactory_Create_17 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_19(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_17(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_19);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_17

// @f4 0x142619030
namespace ns_bnet_impl_UniquePtrFactory_Create_18 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_20(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_18(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_20);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_18

// @f4 0x1426190c0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_FileChunk {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_FileChunk(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_FileChunk(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_FileChunk);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_FileChunk

// @f4 0x142619e60
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_17 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_18(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_17(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_18(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_17

// @f4 0x142619ec0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_18 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_15(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_19(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_18(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_15 as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_18(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_19(this, name, bnet_impl_Memory_Deleter_15, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_18

// @f4 0x142619f20
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_19 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_16(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_20(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_19(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_16 as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_19(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_20(this, name, bnet_impl_Memory_Deleter_16, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_19

// @f4 0x142619f80
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_20 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_BSModsManager_3(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_21(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_20(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_BSModsManager_3 as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_20(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_21(this, name, bnet_impl_Memory_Deleter_BSModsManager_3, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_20

// @f4 0x142619fe0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_21 {
void bnet_impl_Memory_Deleter_bnet_BaseCallback();

class Object
{
public:
    Object* bnet_impl_UniquePtrFactory_StaticCast_21(void* arg, void* unused, void* c);
    void bnet_UniquePtr_StaticCast_22(void* arg, void (*callback)(), void* c, int flags);
};

Object* Object::bnet_impl_UniquePtrFactory_StaticCast_21(void* arg, void* unused, void* c)
{
    bnet_UniquePtr_StaticCast_22(arg, bnet_impl_Memory_Deleter_bnet_BaseCallback, c, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_21

// @f4 0x142621030
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_22 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_23(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_22(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_23(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_22

// @f4 0x142624cb0
namespace ns_bnet_impl_UniquePtrFactory_Create_20 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_22(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_20(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_22);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_20

// @f4 0x1426250d0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_23 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_24(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_23(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_23(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_24(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_23

// @f4 0x142627b30
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_24 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_25(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_24(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_24(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_25(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_24

// @f4 0x142629170
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcContent {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_UgcContent(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_UgcContent(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_UgcContent);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcContent

// @f4 0x1426292e0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_25 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_26(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_25(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_25(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_26(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_25

// @f4 0x14262a2f0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcUploadDetails {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_UgcUploadDetails(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_UgcUploadDetails(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_UgcUploadDetails);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcUploadDetails

// @f4 0x14262a450
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_26 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_27(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_26(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_26(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_27(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_26

// @f4 0x14262b680
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcCreationResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_UgcCreationResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_UgcCreationResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_UgcCreationResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcCreationResult

// @f4 0x14262b9b0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_27 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_28(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_27(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_28(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_27

// @f4 0x14262e440
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_28 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_29(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_28(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_29(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_28

// @f4 0x14262ed70
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcListCategoriesResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_UgcListCategoriesResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_UgcListCategoriesResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_UgcListCategoriesResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UgcListCategoriesResult

// @f4 0x14262f1a0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_29 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_30(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_29(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_30(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_29

// @f4 0x142630fe0
namespace ns_bnet_impl_UniquePtrFactory_Create_21 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_23(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_21(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_23);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_21

// @f4 0x142631400
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_30 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_31(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_30(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_31(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_30

// @f4 0x142633310
namespace ns_bnet_impl_UniquePtrFactory_Create_22 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_24(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_22(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_24);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_22

// @f4 0x1426336e0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_31 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_32(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_31(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_31(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_32(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_31

// @f4 0x142634d50
namespace ns_bnet_impl_UniquePtrFactory_Create_23 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_25(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_23(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_25);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_23

// @f4 0x142634f60
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_32 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_33(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_32(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_33(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_32

// @f4 0x142636f60
namespace ns_bnet_impl_UniquePtrFactory_Create_24 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_26(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_24(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_26);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_24

// @f4 0x142637140
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_33 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_34(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_33(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_34(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_33

// @f4 0x142638220
namespace ns_bnet_impl_UniquePtrFactory_Create_25 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_27(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_25(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_27);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_25

// @f4 0x1426383a0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_34 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_35(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_34(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_35(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_34

// @f4 0x1426397a0
namespace ns_bnet_impl_UniquePtrFactory_Create_26 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_28(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_26(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_28);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_26

// @f4 0x142639a00
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_35 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_36(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_35(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_35(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_36(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_35

// @f4 0x14263e330
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_36 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_37(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_36(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_37(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_36

// @f4 0x142647be0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_WinHttpTransport {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_WinHttpTransport(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_WinHttpTransport(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_WinHttpTransport);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_WinHttpTransport

// @f4 0x14264c720
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_39(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_39(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_Callback_bool_bnet_HttpResponseInfo

// @f4 0x14264d020
namespace ns_bnet_impl_UniquePtrFactory_Create_28 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_30(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_28(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_30);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_28

// @f4 0x14264d140
namespace ns_bnet_impl_UniquePtrFactory_Create_29 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_31(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_29(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_31);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_29

// @f4 0x14264d1d0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_FileDownloader {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_FileDownloader(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_FileDownloader(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_FileDownloader);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_FileDownloader

// @f4 0x14264da10
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_38 {
struct OwnedObject;
typedef void (*ObjectDeleter)(OwnedObject* object);

struct ObjectOwner
{
    OwnedObject* object;
    ObjectDeleter deleter;

    ObjectOwner* bnet_impl_UniquePtrFactory_StaticCast_38(OwnedObject*& source, ObjectDeleter destinationDeleter, ObjectDeleter sourceDeleter);
};

void bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo(OwnedObject* object);
ObjectOwner* bnet_UniquePtr_StaticCast_40(ObjectOwner* owner, OwnedObject*& source,
    ObjectDeleter deleter, ObjectDeleter sourceDeleter, int32_t movePolicy);

ObjectOwner* ObjectOwner::bnet_impl_UniquePtrFactory_StaticCast_38(OwnedObject*& source, ObjectDeleter destinationDeleter, ObjectDeleter sourceDeleter)
{
    bnet_UniquePtr_StaticCast_40(this, source, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, sourceDeleter, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_38

// @f4 0x14264da70
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_39 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_BSBNetAccountManager(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_41(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_39(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_BSBNetAccountManager as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_39(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_41(this, name, bnet_impl_Memory_Deleter_BSBNetAccountManager, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_39

// @f4 0x14264dad0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_40 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_42(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_40(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_40(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_42(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_40

// @f4 0x14264db30
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_FileDownloader {
extern const char bnet_impl_Memory_Deleter_bnet_Job[];
void bnet_UniquePtr_StaticCast_bnet_UniquePtr_bnet_FileDownloader_void_bnet_Job(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_FileDownloader(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_bnet_UniquePtr_bnet_FileDownloader_void_bnet_Job(self, input, bnet_impl_Memory_Deleter_bnet_Job, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_Job_bnet_FileDownloader

// @f4 0x14264fbb0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AccountLinkingResult {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void bnet_impl_Memory_Deleter_bnet_AccountLinkingResult_address(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, bnet_impl_Memory_Deleter_bnet_AccountLinkingResult_address);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AccountLinkingResult

// @f4 0x14264fd70
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_41 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_43(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_41(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_43(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_41

// @f4 0x1426512a0
namespace ns_bnet_impl_UniquePtrFactory_Create_30 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_33(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_30(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_33);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_30

// @f4 0x142651330
namespace ns_bnet_impl_UniquePtrFactory_Create_31 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_34(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_31(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_34);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_31

// @f4 0x1426513c0
namespace ns_bnet_impl_UniquePtrFactory_Create_32 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_35(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_32(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_35);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_32

// @f4 0x1426513f0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_BeamAuthResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_BeamAuthResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_BeamAuthResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_BeamAuthResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_BeamAuthResult

// @f4 0x142651c10
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_42 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_BSBNetAccountManager(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_44(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_42(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_BSBNetAccountManager as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_42(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_44(this, name, bnet_impl_Memory_Deleter_BSBNetAccountManager, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_42

// @f4 0x142651c70
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_43 {
extern const char bnet_impl_Memory_Deleter_32_address[];
void bnet_UniquePtr_StaticCast_45(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_43(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_45(self, input, bnet_impl_Memory_Deleter_32_address, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_43

// @f4 0x142653c30
namespace ns_bnet_impl_UniquePtrFactory_Create_33 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_36(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_33(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_36);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_33

// @f4 0x142654010
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_44 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_46(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_44(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_44(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_46(this, name, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_44

// @f4 0x142654710
namespace ns_bnet_impl_UniquePtrFactory_Create_34 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_37(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_34(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_37);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_34

// @f4 0x142654a10
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_45 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_47(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_45(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_45(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_47(this, name, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_45

// @f4 0x142655100
namespace ns_bnet_impl_UniquePtrFactory_Create_35 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_38(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_35(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_38);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_35

// @f4 0x142655420
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_46 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_48(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_46(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_48(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_46

// @f4 0x142656510
namespace ns_bnet_impl_UniquePtrFactory_Create_36 {
struct ScriptObject;
void bnet_impl_Memory_Deleter_40(ScriptObject* object);

typedef std::unique_ptr<ScriptObject, void (*)(ScriptObject*)> ScriptObjectPtr;

ScriptObjectPtr bnet_impl_UniquePtrFactory_Create_36(ScriptObject* object)
{
    return ScriptObjectPtr(object, bnet_impl_Memory_Deleter_40);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_36

// @f4 0x1426565a0
namespace ns_bnet_impl_UniquePtrFactory_Create_37 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_41(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_37(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_41);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_37

// @f4 0x142656cc0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_47 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_39(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_49(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_47(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_39 as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_47(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_49(this, name, bnet_impl_Memory_Deleter_39, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_47

// @f4 0x142656d20
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_48 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_50(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_48(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_50(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_48

// @f4 0x142657e80
namespace ns_bnet_impl_UniquePtrFactory_Create_38 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_42(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_38(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_42);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_38

// @f4 0x142657fa0
namespace ns_bnet_impl_UniquePtrFactory_Create_39 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_43(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_39(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_43);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_39

// @f4 0x142658030
namespace ns_bnet_impl_UniquePtrFactory_Create_40 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_44(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_40(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_44);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_40

// @f4 0x142658960
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_49 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_51(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_49(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_51(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_49

// @f4 0x1426589c0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_50 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_39(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_52(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_50(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_39 as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_50(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_52(this, name, bnet_impl_Memory_Deleter_39, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_50

// @f4 0x142658a20
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_51 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_53(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_51(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_53(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_51

// @f4 0x14265a190
namespace ns_bnet_impl_UniquePtrFactory_Create_41 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_45(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_41(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_45);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_41

// @f4 0x14265a560
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_52 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_54(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_52(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_54(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_52

// @f4 0x14265ac70
namespace ns_bnet_impl_UniquePtrFactory_Create_42 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_47(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_42(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_47);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_42

// @f4 0x14265ad90
namespace ns_bnet_impl_UniquePtrFactory_Create_43 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_48(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_43(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_48);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_43

// @f4 0x14265b3d0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_53 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_55(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_53(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_55(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_53

// @f4 0x14265b430
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_54 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_46(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_56(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_54(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_46 as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_54(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_56(this, name, bnet_impl_Memory_Deleter_46, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_54

// @f4 0x14265d7b0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_TwitchAccountInfoResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_TwitchAccountInfoResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_TwitchAccountInfoResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_TwitchAccountInfoResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_TwitchAccountInfoResult

// @f4 0x14265d950
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_55 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_57(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_55(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_57(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_55

// @f4 0x14265f250
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_SessionValidateResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_SessionValidateResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_SessionValidateResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_SessionValidateResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_SessionValidateResult

// @f4 0x14265f3b0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_56 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_58(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_56(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_56(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_58(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_56

// @f4 0x1426601a0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AccountInfoResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_AccountInfoResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_AccountInfoResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_AccountInfoResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AccountInfoResult

// @f4 0x142660370
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_57 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_59(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_57(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_57(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_59(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_57

// @f4 0x142661010
namespace ns_bnet_impl_UniquePtrFactory_Create_44 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_50(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_44(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_50);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_44

// @f4 0x1426610a0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_RetrieveExternalAccountRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_RetrieveExternalAccountRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_RetrieveExternalAccountRequest

// @f4 0x142661560
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_58 {
extern const char bnet_impl_Memory_Deleter_49_address[];
void bnet_UniquePtr_StaticCast_60(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_58(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_60(self, input, bnet_impl_Memory_Deleter_49_address, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_58

// @f4 0x142662b30
namespace ns_bnet_impl_UniquePtrFactory_Create_45 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_51(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_45(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_51);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_45

// @f4 0x142662fe0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_59 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_61(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_59(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_61(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_59

// @f4 0x142667730
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_60 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_62(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_60(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_62(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_60

// @f4 0x1426686a0
namespace ns_bnet_impl_UniquePtrFactory_Create_46 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_52(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_46(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_52);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_46

// @f4 0x142668a80
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_61 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_63(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_61(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_61(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_63(this, name, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_61

// @f4 0x142669160
namespace ns_bnet_impl_UniquePtrFactory_Create_47 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_53(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_47(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_53);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_47

// @f4 0x142669530
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_62 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_64(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_62(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_64(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_62

// @f4 0x142669bd0
namespace ns_bnet_impl_UniquePtrFactory_Create_48 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_54(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_48(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_54);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_48

// @f4 0x142669fa0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_63 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_65(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_63(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_65(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_63

// @f4 0x14266a650
namespace ns_bnet_impl_UniquePtrFactory_Create_49 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_55(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_49(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_55);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_49

// @f4 0x14266a6e0
namespace ns_bnet_impl_UniquePtrFactory_Create_50 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_56(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_50(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_56);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_50

// @f4 0x14266ad30
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_64 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_39(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_66(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_64(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_39 as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_64(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_66(this, name, bnet_impl_Memory_Deleter_39, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_64

// @f4 0x14266ad90
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_65 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_67(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_65(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_67(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_65

// @f4 0x14266ba30
namespace ns_bnet_impl_UniquePtrFactory_Create_51 {
// The destroy hook stored into the wrapper. src: shared symbol map
void bnet_impl_Memory_Deleter_57();

typedef volatile uint32_t published_word;

struct HookedObject {
    void* context;
    void* destroy;
};

// Builds a hooked-object wrapper: the caller's context plus the destroy hook, returned in rax.
// src: name paired with the shared DestroyHookedObject symbol at 0x14266bd40 (HookedObject builder).
HookedObject* CreateHookedObject(HookedObject* self, void* arg) {
    uint32_t scratch[4];
    // Publish the initial zero word before the wrapper is filled in.
    ((published_word*)scratch)[0] = 0;
    self->context = arg;
    self->destroy = (void*)&bnet_impl_Memory_Deleter_57;
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_51

// @f4 0x14266bb50
namespace ns_bnet_impl_UniquePtrFactory_Create_52 {
class HookedObject
{
public:
    virtual void* Destroy(unsigned int flags) = 0;
};

void DestroyHookedObject(HookedObject* object);

typedef std::unique_ptr<HookedObject, void (*)(HookedObject*)> HookedObjectPtr;

// src: reasoned name (pointer wrapped with its delete function DestroyHookedObject)
HookedObjectPtr MakeHookedObjectUniquePtr(HookedObject* object)
{
    return HookedObjectPtr(object, DestroyHookedObject);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_52

// @f4 0x14266c210
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_66 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_68(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_66(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_66(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_68(this, name, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_66

// @f4 0x14266c270
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_67 {
// bnet_impl_UniquePtrFactory_StaticCast_67: initialises the object through the general initialiser, supplying the default
// handler bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo and a zero option. Returns the object.

typedef void (*DefaultHandler)();

void bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo();

struct HandlerObject
{
    HandlerObject* bnet_impl_UniquePtrFactory_StaticCast_67(void* a_source, void* a_unused, void* a_context);
    void bnet_UniquePtr_StaticCast_69(void* a_source, DefaultHandler a_handler, void* a_context, int a_option);
};

HandlerObject* HandlerObject::bnet_impl_UniquePtrFactory_StaticCast_67(void* a_source, void* a_unused, void* a_context)
{
    bnet_UniquePtr_StaticCast_69(a_source, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo, a_context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_67

// @f4 0x14266cfb0
namespace ns_bnet_impl_UniquePtrFactory_Create_53 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_58(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_53(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_58);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_53

// @f4 0x14266d3b0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_68 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_70(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_68(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_70(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_68

// @f4 0x14266daa0
namespace ns_bnet_impl_UniquePtrFactory_Create_54 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_59(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_54(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_59);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_54

// @f4 0x14266de70
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_69 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_71(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_69(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_71(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_69

// @f4 0x14266e530
namespace ns_bnet_impl_UniquePtrFactory_Create_55 {
extern "C" void bnet_impl_Memory_Deleter_60(void* object);

// A holder that owns one object together with the function that releases it.
// src: reasoned name
struct Holder {
    void* object;
    void (*release)(void*);
};

// The state word published while the holder is attached.  src: reasoned name
struct AttachState {
    volatile int32_t state;
    char pad[0x0c];
};

// Attaches an object to a holder and installs its release function.
// src: reasoned name
extern "C" Holder* bnet_impl_UniquePtrFactory_Create_55(Holder* out, void* object)
{
    AttachState state = { 0 };
    out->object = object;
    out->release = &bnet_impl_Memory_Deleter_60;
    return out;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_55

// @f4 0x14266e8f0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_70 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_72(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_70(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_70(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_72(this, name, bnet_impl_Memory_Deleter_bnet_Callback_bnet_SessionAuthResult_bnet_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_70

// @f4 0x14266efb0
namespace ns_bnet_impl_UniquePtrFactory_Create_56 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_61(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_56(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_61);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_56

// @f4 0x14266f3f0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_71 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_73(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_71(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_71(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_73(this, name, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_71

// @f4 0x14266fe10
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_impl_Vector_bnet_Entitlements_Item {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void bnet_impl_Memory_Deleter_bnet_impl_Vector_bnet_Entitlements_Item_address(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, bnet_impl_Memory_Deleter_bnet_impl_Vector_bnet_Entitlements_Item_address);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_impl_Vector_bnet_Entitlements_Item

// @f4 0x14266fff0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_72 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_74(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_72(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_72(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_74(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_72

// @f4 0x1426725a0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_73 {
struct Request1426725a0;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_75(Request1426725a0* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request1426725a0 {
    Request1426725a0* bnet_impl_UniquePtrFactory_StaticCast_73(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request1426725a0* Request1426725a0::bnet_impl_UniquePtrFactory_StaticCast_73(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_75(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_73

// @f4 0x142684bd0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_Balance {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_Balance(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_Balance(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_Balance);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_Balance

// @f4 0x142684d70
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_74 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_76(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_74(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_76(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_74

// @f4 0x142685b60
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_VCCS_Wallet_PurchaseResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Wallet_PurchaseResult

// @f4 0x142685d60
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_75 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_77(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_75(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_77(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_75

// @f4 0x142686ad0
namespace ns_bnet_impl_UniquePtrFactory_Create_57 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_62(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_57(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_62);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_57

// @f4 0x142686bf0
namespace ns_bnet_impl_UniquePtrFactory_Create_58 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_63(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_58(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_63);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_58

// @f4 0x142687270
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_76 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_78(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_76(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_78(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_76

// @f4 0x1426872d0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_77 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_BSCreationClubManager_3(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_79(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_77(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_BSCreationClubManager_3 as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_77(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_79(this, name, bnet_impl_Memory_Deleter_BSCreationClubManager_3, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_77

// @f4 0x14268acf0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_Item {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_Item(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_Item(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_VCCS_Catalog_Item);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_VCCS_Catalog_Item

// @f4 0x14268af30
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_78 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_80(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_78(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_80(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_78

// @f4 0x14268d510
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_impl_Vector_bnet_VCCS_Catalog_Item {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void bnet_impl_Memory_Deleter_bnet_impl_Vector_bnet_VCCS_Catalog_Item_address(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, bnet_impl_Memory_Deleter_bnet_impl_Vector_bnet_VCCS_Catalog_Item_address);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_impl_Vector_bnet_VCCS_Catalog_Item

// @f4 0x14268d910
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_79 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_81(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_79(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_81(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_79

// @f4 0x1426929d0
namespace ns_bnet_impl_UniquePtrFactory_Create_59 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_64(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_59(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_64);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_59

// @f4 0x142692d60
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_80 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_82(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_80(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_80(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_82(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_80

// @f4 0x142695000
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_Status_ExtServerStatusResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_Status_ExtServerStatusResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_Status_ExtServerStatusResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_Status_ExtServerStatusResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_Status_ExtServerStatusResult

// @f4 0x142695200
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_81 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_83(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_81(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_81(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_83(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_81

// @f4 0x1426979e0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_Callback_u_int64_bnet_HttpResponseInfo {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_84(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_Callback_u_int64_bnet_HttpResponseInfo(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_Callback_u_int64_bnet_HttpResponseInfo(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_84(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_bnet_UniquePtr_bnet_Callback_u_int64_bnet_HttpResponseInfo

// @f4 0x1426997d0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_CdpFileInfoResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_CdpFileInfoResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_CdpFileInfoResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_CdpFileInfoResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_CdpFileInfoResult

// @f4 0x142699bc0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_82 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_85(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_82(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_82(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_85(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_82

// @f4 0x14269cac0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_CdpKeyResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_CdpKeyResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_CdpKeyResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_CdpKeyResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_CdpKeyResult

// @f4 0x14269ce80
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_83 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_86(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_83(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_86(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_83

// @f4 0x1426b9a50
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_84 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_87(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_84(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_87(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_84

// @f4 0x1426ba560
namespace ns_bnet_impl_UniquePtrFactory_Create_60 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_65(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_60(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_65);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_60

// @f4 0x1426ba680
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_LegalDocumentContent {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_LegalDocumentContent(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_LegalDocumentContent(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_LegalDocumentContent);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_LegalDocumentContent

// @f4 0x1426ba9f0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_85 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_BSModsManager_3(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_88(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_85(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_BSModsManager_3 as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_85(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_88(this, name, bnet_impl_Memory_Deleter_BSModsManager_3, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_85

// @f4 0x1426bc9f0
namespace ns_bnet_impl_UniquePtrFactory_Create_61 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_68(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_61(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_68);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_61

// @f4 0x1426bcb00
namespace ns_bnet_impl_UniquePtrFactory_Create_62 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_69(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_62(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_69);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_62

// @f4 0x1426bcb90
namespace ns_bnet_impl_UniquePtrFactory_Create_63 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_70(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_63(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_70);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_63

// @f4 0x1426bcc20
namespace ns_bnet_impl_UniquePtrFactory_Create_64 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_71(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_64(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_71);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_64

// @f4 0x1426bcd90
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AccountResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_AccountResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_AccountResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_AccountResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_AccountResult

// @f4 0x1426bcdc0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_ListRequiredLegalDocumentsRequest {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_ListRequiredLegalDocumentsRequest(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_ListRequiredLegalDocumentsRequest(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_ListRequiredLegalDocumentsRequest);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_ListRequiredLegalDocumentsRequest

// @f4 0x1426bdba0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_86 {
extern const char bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo[];
void bnet_UniquePtr_StaticCast_89(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_86(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_89(self, input, bnet_impl_Memory_Deleter_bnet_Callback_bnet_std_void_t_bnet_HttpResponseInfo, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_86

// @f4 0x1426bdc00
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_87 {
extern const char bnet_impl_Memory_Deleter_66_address[];
void bnet_UniquePtr_StaticCast_90(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_87(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_90(self, input, bnet_impl_Memory_Deleter_66_address, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_87

// @f4 0x1426bdc60
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_88 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_BSBNetAccountManager(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_91(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_88(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_BSBNetAccountManager as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_88(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_91(this, name, bnet_impl_Memory_Deleter_BSBNetAccountManager, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_88

// @f4 0x1426bdcc0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_89 {
extern const char bnet_impl_Memory_Deleter_67_address[];
void bnet_UniquePtr_StaticCast_92(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_89(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_92(self, input, bnet_impl_Memory_Deleter_67_address, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_89

// @f4 0x1426bdd20
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_90 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_93(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_90(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_90(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_93(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_90

// @f4 0x1426c1a20
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_91 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_94(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_91(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_94(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_91

// @f4 0x1426c2f20
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_92 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_95(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_92(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_92(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_95(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_92

// @f4 0x1426c3bf0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UpgradeTokenResult {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_UpgradeTokenResult(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_UpgradeTokenResult(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_UpgradeTokenResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_UpgradeTokenResult

// @f4 0x1426c3db0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_93 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_96(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_93(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_96(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_93

// @f4 0x1426c5ef0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_BeamUserData {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_BeamUserData(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_BeamUserData(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_BeamUserData);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_BeamUserData

// @f4 0x1426c6890
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_ExternalAccountInfo {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_bnet_ExternalAccountInfo(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_bnet_ExternalAccountInfo(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_bnet_ExternalAccountInfo);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_ExternalAccountInfo

// @f4 0x1426c69a0
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_94 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_97(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_94(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_94(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_97(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_94

// @f4 0x1426ce500
namespace ns_bnet_impl_UniquePtrFactory_Create_65 {
// The owned object; its deleter calls the virtual destructor and frees the memory.
struct Object
{
    virtual ~Object();
};

void bnet_impl_Memory_Deleter_72(Object* object);

std::unique_ptr<Object, void (*)(Object*)> bnet_impl_UniquePtrFactory_Create_65(Object* object)
{
    return std::unique_ptr<Object, void (*)(Object*)>(object, bnet_impl_Memory_Deleter_72);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_65

// @f4 0x1426dbdf0
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_CdpAuthenticationResult {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void bnet_impl_Memory_Deleter_bnet_CdpAuthenticationResult(BNetOwnedObject* object);

typedef std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> BNetOwnedObjectPtr;

// src: reasoned name (bnet object pointer wrapped with its delete function)
BNetOwnedObjectPtr MakeBNetUniquePtr(BNetOwnedObject* object)
{
    return BNetOwnedObjectPtr(object, bnet_impl_Memory_Deleter_bnet_CdpAuthenticationResult);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_CdpAuthenticationResult

// @f4 0x1426dbf90
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_95 {
struct Request;
// The completion callback.
void bnet_impl_Memory_Deleter_bnet_BaseCallback(void* result);
// Base constructor: (request, name, callback, context, flags).
void bnet_UniquePtr_StaticCast_98(Request* request, void* name, void (*callback)(void*), void* context, uint32_t flags);

struct Request {
    Request* bnet_impl_UniquePtrFactory_StaticCast_95(void* name, void* unused, void* context);
};

// Constructor: the base request with bnet_impl_Memory_Deleter_bnet_BaseCallback as its callback.
Request* Request::bnet_impl_UniquePtrFactory_StaticCast_95(void* name, void* unused, void* context)
{
    bnet_UniquePtr_StaticCast_98(this, name, bnet_impl_Memory_Deleter_bnet_BaseCallback, context, 0);
    return this;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_95

// @f4 0x1426dcc90
namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_User {
struct BNetOwnedObject
{
    virtual void* Destroy(unsigned int flags) = 0;
};

void bnet_impl_Memory_Deleter_bnet_User(BNetOwnedObject* object);

// src: reasoned name (bnet object pointer wrapped with its delete function)
std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)> MakeBNetUniquePtr(BNetOwnedObject* object)
{
    return std::unique_ptr<BNetOwnedObject, void (*)(BNetOwnedObject*)>(object, bnet_impl_Memory_Deleter_bnet_User);
}
}   // namespace ns_bnet_impl_UniquePtrFactory_Create_bnet_User

// @f4 0x1426dd570
namespace ns_bnet_impl_UniquePtrFactory_StaticCast_96 {
extern const char bnet_impl_Memory_Deleter_bnet_BaseCallback[];
void bnet_UniquePtr_StaticCast_99(void* self, void* input, const void* data, uintptr_t key, uint32_t flags);

void* bnet_impl_UniquePtrFactory_StaticCast_96(void* self, void* input, const void*, uintptr_t key)
{
    bnet_UniquePtr_StaticCast_99(self, input, bnet_impl_Memory_Deleter_bnet_BaseCallback, key, 0);
    return self;
}
}   // namespace ns_bnet_impl_UniquePtrFactory_StaticCast_96
