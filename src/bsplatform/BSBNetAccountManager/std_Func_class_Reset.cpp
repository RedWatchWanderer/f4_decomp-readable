#include "f4_common.h"
#include "MemoryManager.h"
#include <memory>

extern char std_Func_impl_vftable_lambda_fb41d256;

struct Closure
{
    void* eresult;
    void* arEmailAddressOut;
    void* arCountryCodeOut;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* _Space[3];
    Implementation* _Impl;
};

inline void* operator new(size_t size)
{
    return MemoryManager::Instance().Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper.
void std_Func_class_Reset_lambda_fb41d256(Callback* callback, Closure& _Val)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &std_Func_impl_vftable_lambda_fb41d256;
    object->closure = _Val;
    callback->_Impl = object;
}
