#include "f4_common.h"
#include <memory>
#include "MemoryManager.h"


extern char std_Func_impl_vftable_lambda_929d9fe2;

struct Closure
{
    void* bvalid;
    void* __this;
    void* arNode;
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
Callback* std_function_ctor_lambda_929d9fe2(Callback* callback, Closure& _Func)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &std_Func_impl_vftable_lambda_929d9fe2;
    object->closure = _Func;
    callback->_Impl = object;
    return callback;
}

