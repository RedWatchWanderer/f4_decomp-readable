#include "f4_common.h"
#include "NewOverloads.h"
#include <memory>

extern char std_Func_impl_vftable_BSFlattenedBoneTree;

struct Closure
{
    void* first;
    void* second;
    void* third;
};

struct Implementation
{
    const void* vtable;
    Closure closure;
    char allocator;
};

struct Callback
{
    void* space[3];
    Implementation* implementation;
};

// Stores a heap copy of a three-pointer closure in a callback wrapper.
void std_Func_class_Reset_alloc_BSFlattenedBoneTree(Callback* callback, Closure& _Val)
{
    Implementation* object = std::allocator<Implementation>().allocate(1);
    object->vtable = &std_Func_impl_vftable_BSFlattenedBoneTree;
    object->closure = _Val;
    callback->implementation = object;
}
