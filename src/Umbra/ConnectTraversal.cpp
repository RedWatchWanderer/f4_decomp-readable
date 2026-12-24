// Functions of Umbra/ConnectTraversal in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <float.h>
#include <intrin.h>
#include <math.h>

// @f4 0x14290b440
namespace ns_Umbra_ConnectTraversal_Umbra_ClusterPathNode_ctor {
struct StandInContext {
    uint8_t pad0[8];
    uint8_t allocator[0x2c];
    uint32_t status;
};

struct StandInSlot {
    int32_t key;
    int32_t value;
};

struct StandInTable {
    void* allocator;
    uint32_t* bits;
    uint32_t* bitsHalf;
    int32_t count;
    int32_t used;
    uint8_t pad[0x1f60 - 0x20];
    StandInSlot slots[2000];
};

uint32_t* Umbra_StackAlloc_allocate(void* allocator, size_t size, size_t align);

// src: reasoned
StandInTable* Umbra_ConnectTraversal_Umbra_ClusterPathNode_ctor(StandInTable* self, StandInContext* ctx, int32_t count) {
    self->count = count;
    self->allocator = ctx->allocator;
    self->used = 0;
    StandInSlot* p = self->slots;
    for (int32_t i = 1999; i >= 0; i--) {
        p->key = -1;
        p->value = 0;
        p++;
    }
    int32_t words = ((count + 31) >> 5) * 2;
    uint32_t* block = Umbra_StackAlloc_allocate(self->allocator, (size_t)words * 4 + 0x10, 0);
    block[0] = words;
    self->bits = block + 4;
    if (self->bits == 0) {
        ctx->status = 2;
    } else {
        self->bitsHalf = self->bits + ((count + 31) >> 5);
        memset(self->bits, 0, (size_t)((self->count + 31) >> 5) * 8);
    }
    return self;
}
}   // namespace ns_Umbra_ConnectTraversal_Umbra_ClusterPathNode_ctor

// @f4 0x14290ba80
namespace ns_Umbra_ConnectTraversal_Umbra_ClusterPathNode_dtor {
struct Object {
    void* owner;  // 00
    char* data;   // 08
};
void Umbra_StackAlloc_deallocate(void* owner, void* block);

// Frees the data's block (16 bytes before it) through the owner, if there is data.
void Umbra_ConnectTraversal_Umbra_ClusterPathNode_dtor(Object* object)
{
    char* data = object->data;
    if (data) {
        Umbra_StackAlloc_deallocate(object->owner, data - 0x10);
    }
}
}   // namespace ns_Umbra_ConnectTraversal_Umbra_ClusterPathNode_dtor
