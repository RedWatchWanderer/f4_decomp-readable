// Functions of bnet/Allocator in the original source (src: PDB 1.10.155).
#define _VARIADIC_MAX 10
#include "f4_common.h"
#include <algorithm>
#include <stdarg.h>
#include <string.h>

// @f4 0x1425a7e40
namespace ns_bnet_Allocator_ctor_bnet_Allocator {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* bnet_Allocator_ctor_bnet_Allocator(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace ns_bnet_Allocator_ctor_bnet_Allocator

// @f4 0x1425a7e60
namespace ns_bnet_Allocator_ctor_void_u_int64_void_void {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* bnet_Allocator_ctor_void_u_int64_void_void(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_bnet_Allocator_ctor_void_u_int64_void_void

// @f4 0x1425a7e70
namespace ns_bnet_Allocator_ctor_void {
// The no-op callback stored in the object's first slot.
extern int bnet_NullReturningAllocator();

// Small object whose first slot is a callback pointer and whose second slot is a zeroed qword.
struct CallbackHolder {
    int (*callback)();
    int64_t unk08;
};

// bnet_Allocator_ctor_void: initialise a CallbackHolder in place and return it.
CallbackHolder* bnet_Allocator_ctor_void(CallbackHolder* self) {
    self->callback = &bnet_NullReturningAllocator;
    self->unk08 = 0;
    return self;
}
}   // namespace ns_bnet_Allocator_ctor_void

// @f4 0x1425a7e90
namespace ns_bnet_Allocator_operator_assign {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
};

extern "C" TargetStruct* bnet_Allocator_operator_assign(TargetStruct* self, TargetStruct* source)
{
    self->unk00 = source->unk00;
    self->unk08 = source->unk08;

    return self;
}
}   // namespace ns_bnet_Allocator_operator_assign

// @f4 0x1425a7eb0
namespace ns_bnet_Allocator_operator_eq {
struct Value
{
    uint64_t component1;
    uint64_t component2;
};

bool bnet_Allocator_operator_eq(const Value& left, const Value& right)
{
    return (left.component1 == right.component1)
        && (left.component2 == right.component2);
}
}   // namespace ns_bnet_Allocator_operator_eq

// @f4 0x1425a7ee0
namespace ns_bnet_Allocator_Reset {
void bnet_NullReturningAllocator(void* context);

// A callback with its context.
struct Callback
{
    void (*function)(void* context);
    void* context;
};

// Sets the callback to the default handler with no context.
void bnet_Allocator_Reset(Callback* callback)
{
    callback->context = 0;
    callback->function = bnet_NullReturningAllocator;
}
}   // namespace ns_bnet_Allocator_Reset
