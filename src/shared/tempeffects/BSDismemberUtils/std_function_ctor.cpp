#include "f4_common.h"
#include <memory>
#include "MemoryManager.h"


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char std_Func_impl_vftable_BSFlattenedBoneTree;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

struct Closure
{
    void* processBone;
    void* segmentid;
    void* fn;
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
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

// Stores a heap copy of a three-pointer closure in a callback wrapper and returns the wrapper.
Callback* std_function_ctor_BSFlattenedBoneTree(Callback* callback, Closure& _Func)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &std_Func_impl_vftable_BSFlattenedBoneTree;
    object->closure = _Func;
    callback->_Impl = object;
    return callback;
}

