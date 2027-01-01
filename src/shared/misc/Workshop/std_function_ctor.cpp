#include "f4_common.h"
#include "MemoryManager.h"
#include <memory>

extern char std_Func_impl_vftable_lambda_1e2e2f32;

struct Closure
{
    void* arRefr;
    void* __this;
    void* presult;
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

// Stores a heap copy of a three-pointer closure in a callback wrapper and returns the wrapper.
Callback* std_function_ctor_lambda_1e2e2f32(Callback* callback, Closure& _Func)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &std_Func_impl_vftable_lambda_1e2e2f32;
    object->closure = _Func;
    callback->_Impl = object;
    return callback;
}
