// Functions of bnet/BNet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdlib.h>

// @f4 0x1425b03d0
namespace ns_bnet_BNet_Initialize_ServerInfo_Allocator_Callback {
// src: reasoned from construction and forwarding of a request.
struct RequestContext
{
    ~RequestContext() { requestStorage[0] = '\0'; }

    uintptr_t requestKind;
    const void* requestData;
    const void* requestOptions;
    void* callback;
    void* callbackContext;
    uint64_t userData;
    char requestStorage[0x330];
};

RequestContext bnet_BNetOption_ctor_Allocator(const void* request, const void* options, unsigned int flags, bool asynchronous);

// src: reasoned from the one-byte dispatch status.
struct RequestStatus
{
    bool completed;
};

// src: reasoned from dispatching the request.
class RequestDispatcher
{
public:
    void bnet_BNet_Initialize_Allocator(int operation, void* result, const void* request, void* destination, void* completion,
                      const void* options, uint64_t userData, unsigned int flags, bool asynchronous);

private:
    void bnet_BNet_DoInitialize(int operation, void* result, void* destination, void* completion, RequestContext* context,
                      bool* completed);
};

void RequestDispatcher::bnet_BNet_Initialize_Allocator(int operation, void* result, const void* request, void* destination,
                                    void* completion, const void* options, uint64_t userData, unsigned int flags,
                                    bool asynchronous)
{
    RequestContext context = bnet_BNetOption_ctor_Allocator(request, options, flags, asynchronous);
    context.userData = userData;
    RequestStatus status = RequestStatus();
    bnet_BNet_DoInitialize(operation, result, destination, completion, &context, &status.completed);
}
}   // namespace ns_bnet_BNet_Initialize_ServerInfo_Allocator_Callback

// @f4 0x1425b04a0
namespace ns_bnet_BNet_Initialize_ServerInfo_Allocator_Callback_2 {
// src: reasoned from construction and forwarding of a request.
struct RequestContext
{
    ~RequestContext() { requestStorage[0] = '\0'; }

    uintptr_t requestKind;
    const void* requestData;
    const void* requestOptions;
    void* callback;
    void* callbackContext;
    uint64_t userData;
    char requestStorage[0x330];
};

RequestContext bnet_BNetOption_ctor_Allocator(const void* request, const void* options, unsigned int flags, bool asynchronous);

// src: reasoned from the one-byte dispatch status.
struct RequestStatus
{
    bool completed;
};

// src: reasoned from dispatching the request.
class RequestDispatcher
{
public:
    void bnet_BNet_Initialize_Allocator(int operation, void* result, const void* request, void* destination, void* completion,
                      const void* options, uint64_t userData, unsigned int flags, bool asynchronous);

private:
    void bnet_BNet_DoInitialize(int operation, void* result, void* destination, void* completion, RequestContext* context,
                      bool* completed);
};

void RequestDispatcher::bnet_BNet_Initialize_Allocator(int operation, void* result, const void* request, void* destination,
                                    void* completion, const void* options, uint64_t userData, unsigned int flags,
                                    bool asynchronous)
{
    RequestContext context = bnet_BNetOption_ctor_Allocator(request, options, flags, asynchronous);
    context.userData = userData;
    RequestStatus status = RequestStatus();
    bnet_BNet_DoInitialize(operation, result, destination, completion, &context, &status.completed);
}
}   // namespace ns_bnet_BNet_Initialize_ServerInfo_Allocator_Callback_2
