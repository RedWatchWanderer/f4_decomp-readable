// Functions of bnet/ProducerConsumerQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stdint.h>
#include <algorithm>
#include <vector>
#include <xutility>
#include <intrin.h>
#include <atomic>
#include "BSSpinLock.h"

// @f4 0x1425af8b0
namespace ns_bnet_ProducerConsumerQueue_dtor {
extern char bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable[];
extern void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(void* element);
extern void eh_vector_destructor_iterator(void* array, unsigned __int64 elementSize, int count, void (*destroy)(void*));
struct QueueElement { unsigned __int64 fields[8]; };
struct QueueBase { void* vtable; unsigned __int64 field08; ~QueueBase() { vtable = bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable; } };
class bnet_ProducerConsumerQueue_dtor : public QueueBase { public: QueueElement elements[2]; ~bnet_ProducerConsumerQueue_dtor(); };
bnet_ProducerConsumerQueue_dtor::~bnet_ProducerConsumerQueue_dtor() {
 eh_vector_destructor_iterator(elements, sizeof(QueueElement), 2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor);
}
}   // namespace ns_bnet_ProducerConsumerQueue_dtor

// @f4 0x1425f3f30
namespace ns_bnet_ProducerConsumerQueue_Enqueue_bnet_UniquePtr_bnet_BaseCallback {
extern "C" void bnet_impl_Mutex_lock(void* self);
extern "C" void bnet_impl_Mutex_unlock(void* self);
extern "C" void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_bnet_UniquePtr_bnet_BaseCallback(void* self, void* arg);

extern "C" void bnet_ProducerConsumerQueue_Enqueue_bnet_UniquePtr_bnet_BaseCallback(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    bnet_impl_Mutex_lock(p + 0x10);
    bnet_impl_Mutex_lock(p + 0x50);
    int64_t index = *reinterpret_cast<int32_t*>(p + 8);
    bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_bnet_UniquePtr_bnet_BaseCallback(p + 0x10 + (index << 6), arg);
    bnet_impl_Mutex_unlock(p + 0x50);
    bnet_impl_Mutex_unlock(p + 0x10);
}
}   // namespace ns_bnet_ProducerConsumerQueue_Enqueue_bnet_UniquePtr_bnet_BaseCallback

// @f4 0x1425f3fa0
namespace ns_bnet_ProducerConsumerQueue_Enqueue {
// src: reasoned (a 64-byte lockable slot)
struct Slot
{
    uint8_t data[0x40];
};

void bnet_impl_Mutex_lock(Slot* slot);                // lock
void bnet_impl_Mutex_unlock(Slot* slot);                // unlock
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_bnet_UniquePtr_bnet_Job(Slot* slot, void* job);     // pushes the job

// src: RTTI (bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, ThreadSafe>)
struct ProducerConsumerQueue_1425f3fa0
{
    void bnet_ProducerConsumerQueue_Enqueue(void* job);

    void*          vtable;
    int32_t        current;  // 0x08
    uint32_t       unk0C;
    Slot slots[2]; // 0x10
};

// Virtual slot 3: pushes the job into the current slot with both slots locked.
void ProducerConsumerQueue_1425f3fa0::bnet_ProducerConsumerQueue_Enqueue(void* job)
{
    bnet_impl_Mutex_lock(&slots[0]);
    bnet_impl_Mutex_lock(&slots[1]);
    bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_bnet_UniquePtr_bnet_Job(&slots[current], job);
    bnet_impl_Mutex_unlock(&slots[1]);
    bnet_impl_Mutex_unlock(&slots[0]);
}
}   // namespace ns_bnet_ProducerConsumerQueue_Enqueue

// @f4 0x1425fc900
namespace ns_bnet_ProducerConsumerQueue_Enqueue_2 {
struct Slot {
    char bytes[0x18];
};

struct Queue {
    void* vtable;
    int current;
    int unusedC;
    Slot slots[1];
};

void bnet_ProducerConsumerQueue_QueueInternal_Enqueue(Slot* slot, void* argument);

// Hands the queue's current slot (0x18-byte slots from +0x10, index at +0x8) and the argument to bnet_ProducerConsumerQueue_QueueInternal_Enqueue.
void bnet_ProducerConsumerQueue_Enqueue_2(Queue* queue, void* argument)
{
    bnet_ProducerConsumerQueue_QueueInternal_Enqueue(&queue->slots[queue->current], argument);
}
}   // namespace ns_bnet_ProducerConsumerQueue_Enqueue_2

// @f4 0x1425fc9b0
namespace ns_bnet_ProducerConsumerQueue_EnqueueInternal_bnet_UniquePtr_bnet_Job_integral_constant_bool_0 {
struct EmptyTag {};

extern void bnet_ProducerConsumerQueue_QueueInternal_Enqueue(uint64_t, uint64_t);

void bnet_ProducerConsumerQueue_EnqueueInternal_bnet_UniquePtr_bnet_Job_integral_constant_bool_0(int64_t argument1, uint64_t job, EmptyTag tag)
{
  int64_t index = (int64_t)*(int *)(argument1 + 8);
  char *element = (char *)argument1 + index * 0x18;
  bnet_ProducerConsumerQueue_QueueInternal_Enqueue((uint64_t)(element + 0x10), job);
}
}   // namespace ns_bnet_ProducerConsumerQueue_EnqueueInternal_bnet_UniquePtr_bnet_Job_integral_constant_bool_0

// @f4 0x1425fc9e0
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_5 {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_5_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueue_5(bnet_ProducerConsumerQueue_GetConsumerQueue_5_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);


    rax = rax * 3;


    rax += 2;

    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_5

// @f4 0x1425fca00
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_6 {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_5_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueue_6(bnet_ProducerConsumerQueue_GetConsumerQueue_5_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);


    rax = rax * 3;


    rax += 2;

    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_6

// @f4 0x1425fca20
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_5 {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_5_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueueIndex_5(bnet_ProducerConsumerQueue_GetConsumerQueue_5_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);


    rax = rax * 3;


    rax += 2;

    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_5

// @f4 0x1425fca40
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_6 {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_5_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueueIndex_6(bnet_ProducerConsumerQueue_GetConsumerQueue_5_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);


    rax = rax * 3;


    rax += 2;

    uint64_t result = reinterpret_cast<uintptr_t>(self) + (rax << 3);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_6

// @f4 0x1425fca80
namespace ns_bnet_ProducerConsumerQueue_GetProducerQueue_3 {
struct bnet_ProducerConsumerQueue_GetProducerQueue_3_Entry
{
    uint8_t data[0x18];
};

// Reasoned: the current entry (index at 0x08, 24-byte entries from 0x10).
struct bnet_ProducerConsumerQueue_GetProducerQueue_3_List
{
    bnet_ProducerConsumerQueue_GetProducerQueue_3_Entry* bnet_ProducerConsumerQueue_GetProducerQueue_3();

    uint64_t            unk00;
    int32_t             current; // 0x08
    uint32_t            unk0C;
    bnet_ProducerConsumerQueue_GetProducerQueue_3_Entry entries[1]; // 0x10
};

bnet_ProducerConsumerQueue_GetProducerQueue_3_Entry* bnet_ProducerConsumerQueue_GetProducerQueue_3_List::bnet_ProducerConsumerQueue_GetProducerQueue_3()
{
    return &entries[current];
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetProducerQueue_3

// @f4 0x1425fcb90
namespace ns_bnet_ProducerConsumerQueue_IsEmpty_3 {
// Answers whether both of the queue's lists are empty (+0x10 equals +0x18 and +0x28 equals +0x30).
bool bnet_ProducerConsumerQueue_IsEmpty_3(const char* queue)
{
    const void* const* fields = reinterpret_cast<const void* const*>(queue);
    if (fields[2] == fields[3] && fields[5] == fields[6]) {
        return true;
    }
    return false;
}
}   // namespace ns_bnet_ProducerConsumerQueue_IsEmpty_3

// @f4 0x1425fcef0
namespace ns_bnet_ProducerConsumerQueue_Size_3 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned __int64 u18;
	char pad20[0x8];
	unsigned __int64 u28;
	unsigned __int64 u30;
};

unsigned __int64 bnet_ProducerConsumerQueue_Size_3(Object* apThis)
{

	return ((__int64)(apThis->u30 - apThis->u28) >> 4) + ((__int64)(apThis->u18 - apThis->u10) >> 4);
}
}   // namespace ns_bnet_ProducerConsumerQueue_Size_3

// @f4 0x1425fcf40
namespace ns_bnet_ProducerConsumerQueue_Swap_3 {
extern "C" {
    struct VTable {
        void* unk_0x00;
        void* unk_0x08;
        void (*func_0x10)(void*);
    };
}

void bnet_ProducerConsumerQueue_Swap_3(void* self) {
    VTable* vtable = *(VTable**)self;
    vtable->func_0x10(self);
    int32_t* field_ptr = (int32_t*)((uint8_t*)self + 8);
    *field_ptr ^= 1;
}
}   // namespace ns_bnet_ProducerConsumerQueue_Swap_3

// @f4 0x1425fcf60
namespace ns_bnet_ProducerConsumerQueue_SwapInternal_integral_constant_bool_0 {
extern "C" {
    struct VTable {
        void* unk_0x00;
        void* unk_0x08;
        void (*func_0x10)(void*);
    };
}

void bnet_ProducerConsumerQueue_SwapInternal_integral_constant_bool_0(void* self) {
    VTable* vtable = *(VTable**)self;
    vtable->func_0x10(self);
    int32_t* field_ptr = (int32_t*)((uint8_t*)self + 8);
    *field_ptr ^= 1;
}
}   // namespace ns_bnet_ProducerConsumerQueue_SwapInternal_integral_constant_bool_0
