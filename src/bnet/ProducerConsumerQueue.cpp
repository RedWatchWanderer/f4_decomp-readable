// Functions of bnet/ProducerConsumerQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <atomic>
#include <vector>
#include <new>
#include <utility>
#include <memory>
#include <type_traits>
#include <stdexcept>
#include <stdint.h>
#include <assert.h>

// @f4 0x1425f0ce0
namespace ns_bnet_ProducerConsumerQueue_ctor {
// Constructs count elements of the given size in place, destroying the built ones if a constructor throws.
void eh_vector_constructor_iterator(void* apArray, size_t auiSize, int aiCount, void (*apConstructor)(void*), void (*apDestructor)(void*));

// Constructor and destructor of one 64-byte job slot.
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor(void* apSlot);
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_2(void* apSlot);

// Vtable of bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, bnet::ta::ThreadSafe>.
extern const void* bnet_ProducerConsumerQueue_vftable[];

struct JobSlot {
    uint64_t unk00[8];
};

struct JobQueueBase {
    const void* const* vtable;

    JobQueueBase() {}
    ~JobQueueBase();
};

namespace bnet_ProducerConsumerQueue_ctor {

struct JobQueue : JobQueueBase {
    uint32_t uiCount;
    JobSlot Slots[2];

    JobQueue();
};

// Thread-safe job queue constructor: empty, with both slots constructed.
JobQueue::JobQueue()
{
    vtable = bnet_ProducerConsumerQueue_vftable;
    uiCount = 0;
    eh_vector_constructor_iterator(Slots, sizeof(JobSlot), 2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_2);
}

}
}   // namespace ns_bnet_ProducerConsumerQueue_ctor

// @f4 0x1425f0d40
namespace ns_bnet_ProducerConsumerQueue_ctor_2 {
// Constructs count elements of the given size in place, destroying the built ones if a constructor throws.
void eh_vector_constructor_iterator(void* apArray, size_t auiSize, int aiCount, void (*apConstructor)(void*), void (*apDestructor)(void*));

// Constructor and destructor of one 64-byte job slot.
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_2(void* apSlot);
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor(void* apSlot);

// Vtable of bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, bnet::ta::ThreadSafe>.
extern const void* bnet_ProducerConsumerQueue_vftable_2[];

struct JobSlot {
    uint64_t unk00[8];
};

struct JobQueueBase {
    const void* const* vtable;

    JobQueueBase() {}
    ~JobQueueBase();
};

namespace bnet_ProducerConsumerQueue_ctor_2 {

struct JobQueue : JobQueueBase {
    uint32_t uiCount;
    JobSlot Slots[2];

    JobQueue();
};

// Thread-safe job queue constructor: empty, with both slots constructed.
JobQueue::JobQueue()
{
    vtable = bnet_ProducerConsumerQueue_vftable_2;
    uiCount = 0;
    eh_vector_constructor_iterator(Slots, sizeof(JobSlot), 2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_ctor_2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor);
}

}
}   // namespace ns_bnet_ProducerConsumerQueue_ctor_2

// @f4 0x1425f1fd0
namespace ns_bnet_ProducerConsumerQueue_dtor_2 {
extern char bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_BaseCallback_vftable[];
extern void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_2(void* element);
extern void eh_vector_destructor_iterator(void* array, unsigned __int64 elementSize, int count, void (*destroy)(void*));
struct QueueElement { unsigned __int64 fields[8]; };
struct QueueBase { void* vtable; unsigned __int64 field08; ~QueueBase() { vtable = bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_BaseCallback_vftable; } };
class bnet_ProducerConsumerQueue_dtor_2 : public QueueBase { public: QueueElement elements[2]; ~bnet_ProducerConsumerQueue_dtor_2(); };
bnet_ProducerConsumerQueue_dtor_2::~bnet_ProducerConsumerQueue_dtor_2() {
 eh_vector_destructor_iterator(elements, sizeof(QueueElement), 2, bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_dtor_2);
}
}   // namespace ns_bnet_ProducerConsumerQueue_dtor_2

// @f4 0x1425f4150
namespace ns_bnet_ProducerConsumerQueue_EnqueueInternal_bnet_UniquePtr_bnet_BaseCallback_integral_constant_bool_1 {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    unsigned char m50; // +0x50
};

void bnet_impl_Mutex_lock(void*);
void bnet_impl_Mutex_unlock(void*);
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_bnet_UniquePtr_bnet_BaseCallback(void*, void*);

void bnet_ProducerConsumerQueue_EnqueueInternal_bnet_UniquePtr_bnet_BaseCallback_integral_constant_bool_1(Object* apArg1, void* apArg2, Tag)
{
    bnet_impl_Mutex_lock(&apArg1->m10);
    bnet_impl_Mutex_lock(&apArg1->m50);
    bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_bnet_UniquePtr_bnet_BaseCallback((uint8_t*)&apArg1->m10 + ((__int64)apArg1->m8 << 6), apArg2);
    bnet_impl_Mutex_unlock(&apArg1->m50);
    bnet_impl_Mutex_unlock(&apArg1->m10);
}
}   // namespace ns_bnet_ProducerConsumerQueue_EnqueueInternal_bnet_UniquePtr_bnet_BaseCallback_integral_constant_bool_1

// @f4 0x1425f41c0
namespace ns_bnet_ProducerConsumerQueue_EnqueueInternal_bnet_UniquePtr_bnet_Job_integral_constant_bool_1 {
struct Tag {};

struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    unsigned char m50; // +0x50
};

void bnet_impl_Mutex_lock(void*);
void bnet_impl_Mutex_unlock(void*);
void bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_bnet_UniquePtr_bnet_Job(void*, void*);

void bnet_ProducerConsumerQueue_EnqueueInternal_bnet_UniquePtr_bnet_Job_integral_constant_bool_1(Object* apArg1, void* apArg2, Tag)
{
    bnet_impl_Mutex_lock(&apArg1->m10);
    bnet_impl_Mutex_lock(&apArg1->m50);
    bnet_ProducerConsumerQueue_QueueInternal_ThreadSafe_Enqueue_bnet_UniquePtr_bnet_Job((uint8_t*)&apArg1->m10 + ((__int64)apArg1->m8 << 6), apArg2);
    bnet_impl_Mutex_unlock(&apArg1->m50);
    bnet_impl_Mutex_unlock(&apArg1->m10);
}
}   // namespace ns_bnet_ProducerConsumerQueue_EnqueueInternal_bnet_UniquePtr_bnet_Job_integral_constant_bool_1

// @f4 0x1425f4390
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueue(bnet_ProducerConsumerQueue_GetConsumerQueue_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue

// @f4 0x1425f43b0
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_2 {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueue_2(bnet_ProducerConsumerQueue_GetConsumerQueue_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_2

// @f4 0x1425f43d0
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_3 {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueue_3(bnet_ProducerConsumerQueue_GetConsumerQueue_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_3

// @f4 0x1425f43f0
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_4 {
struct bnet_ProducerConsumerQueue_GetConsumerQueue_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueue_4(bnet_ProducerConsumerQueue_GetConsumerQueue_Context* self) {
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val ^ 1);
    result <<= 6;
    result += 0x38;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueue_4

// @f4 0x1425f4410
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex {
struct bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueueIndex(bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);

    rax <<= 6;
    rax += 0x10;
    rax += reinterpret_cast<uintptr_t>(self);

    return rax;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex

// @f4 0x1425f4430
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_2 {
struct bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueueIndex_2(bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);

    rax <<= 6;
    rax += 0x10;
    rax += reinterpret_cast<uintptr_t>(self);

    return rax;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_2

// @f4 0x1425f4450
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_3 {
struct bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetConsumerQueueIndex_3(bnet_ProducerConsumerQueue_GetConsumerQueueIndex_Context* self) {
    int32_t val = self->field_08;
    uint64_t rax = static_cast<uint64_t>(val ^ 1);

    rax <<= 6;
    rax += 0x10;
    rax += reinterpret_cast<uintptr_t>(self);

    return rax;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_3

// @f4 0x1425f4470
namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_4 {
struct BufferSlot
{
    uint8_t bytes[64];
};

struct DoubleBuffer
{
    uint64_t sequence;
    int32_t activeSlot;
    int32_t reserved;
    BufferSlot slots[2];

    BufferSlot* bnet_ProducerConsumerQueue_GetConsumerQueueIndex_4();
};

BufferSlot* DoubleBuffer::bnet_ProducerConsumerQueue_GetConsumerQueueIndex_4()
{
    const ptrdiff_t inactiveSlot = static_cast<ptrdiff_t>(activeSlot) ^ 1;
    return &slots[inactiveSlot];
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetConsumerQueueIndex_4

// @f4 0x1425f45b0
namespace ns_bnet_ProducerConsumerQueue_GetProducerQueue {
struct bnet_ProducerConsumerQueue_GetProducerQueue_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetProducerQueue(bnet_ProducerConsumerQueue_GetProducerQueue_Context* self)
{
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val);
    result <<= 6;
    result += 0x10;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetProducerQueue

// @f4 0x1425f45c0
namespace ns_bnet_ProducerConsumerQueue_GetProducerQueue_2 {
struct bnet_ProducerConsumerQueue_GetProducerQueue_Context {
    uint64_t field_00;
    int32_t field_08;
    uint64_t field_10;
};

extern "C" uint64_t bnet_ProducerConsumerQueue_GetProducerQueue_2(bnet_ProducerConsumerQueue_GetProducerQueue_Context* self)
{
    int32_t val = self->field_08;
    uint64_t result = static_cast<uint64_t>(val);
    result <<= 6;
    result += 0x10;
    result += reinterpret_cast<uintptr_t>(self);

    return result;
}
}   // namespace ns_bnet_ProducerConsumerQueue_GetProducerQueue_2

// @f4 0x1425f4860
namespace ns_bnet_ProducerConsumerQueue_IsEmpty {
extern "C" void bnet_impl_Mutex_lock(void* self);
extern "C" void bnet_impl_Mutex_unlock(void* self);

struct bnet_ProducerConsumerQueue_IsEmpty_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

extern "C" bool bnet_ProducerConsumerQueue_IsEmpty(bnet_ProducerConsumerQueue_IsEmpty_Struct* self)
{
    bnet_impl_Mutex_lock(reinterpret_cast<uint8_t*>(self) + 0x10);
    bool first = (self->unk38 == self->unk40);
    bnet_impl_Mutex_unlock(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (first) {
        bnet_impl_Mutex_lock(reinterpret_cast<uint8_t*>(self) + 0x50);
        bool second = (self->unk78 == self->unk80);
        bnet_impl_Mutex_unlock(reinterpret_cast<uint8_t*>(self) + 0x50);
        if (second) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_bnet_ProducerConsumerQueue_IsEmpty

// @f4 0x1425f48e0
namespace ns_bnet_ProducerConsumerQueue_IsEmpty_2 {
extern "C" void bnet_impl_Mutex_lock(void* self);
extern "C" void bnet_impl_Mutex_unlock(void* self);

struct bnet_ProducerConsumerQueue_IsEmpty_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
};

extern "C" bool bnet_ProducerConsumerQueue_IsEmpty_2(bnet_ProducerConsumerQueue_IsEmpty_Struct* self)
{
    bnet_impl_Mutex_lock(reinterpret_cast<uint8_t*>(self) + 0x10);
    bool first = (self->unk38 == self->unk40);
    bnet_impl_Mutex_unlock(reinterpret_cast<uint8_t*>(self) + 0x10);
    if (first) {
        bnet_impl_Mutex_lock(reinterpret_cast<uint8_t*>(self) + 0x50);
        bool second = (self->unk78 == self->unk80);
        bnet_impl_Mutex_unlock(reinterpret_cast<uint8_t*>(self) + 0x50);
        if (second) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_bnet_ProducerConsumerQueue_IsEmpty_2

// @f4 0x1425f5bd0
namespace ns_bnet_ProducerConsumerQueue_Size {
// src: RTTI (bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, bnet::ta::ThreadSafe>, vtable slot 5)
// Counts the queued items of both locked buffers.

namespace bnet
{
    class Job;

    // src: RTTI (class key); an owning pointer plus its deleter
    template <class T>
    class UniquePtr
    {
    public:
        T* pObject;       // 00
        void* pDeleter;   // 08
    };

    namespace ta
    {
        // the buffer lock (a CRITICAL_SECTION)
        struct Mutex
        {
            char m_section[0x28];
        };
    }
}

void bnet_impl_Mutex_lock(bnet::ta::Mutex* apMutex) throw();   // lock
void bnet_impl_Mutex_unlock(bnet::ta::Mutex* apMutex) throw();   // unlock

namespace bnet
{
    namespace ta
    {
        // src: RTTI (bnet::ta::ThreadSafe policy)
        struct ThreadSafe
        {
            template <class T>
            class Buffer
            {
            public:
                unsigned __int64 Size()
                {
                    bnet_impl_Mutex_lock(&m_lock);
                    unsigned __int64 uiSize = m_end - m_begin;
                    bnet_impl_Mutex_unlock(&m_lock);
                    return uiSize;
                }

                Mutex m_lock;      // 00
                T* m_begin;        // 28
                T* m_end;          // 30
                T* m_capacity;     // 38
            };
        };
    }

    // src: RTTI
    template <class T>
    class IProducerConsumerQueue
    {
    public:
        virtual ~IProducerConsumerQueue() {}
    };

    // src: RTTI
    template <class T, class Policy>
    class ProducerConsumerQueue : public IProducerConsumerQueue<T>
    {
    public:
        unsigned __int64 Size();

        int m_current;                                   // 08
        typename Policy::template Buffer<T> m_buffers[2];  // 10
    };

    template <class T, class Policy>
    unsigned __int64 ProducerConsumerQueue<T, Policy>::Size()
    {
        return m_buffers[0].Size() + m_buffers[1].Size();
    }

    template class ProducerConsumerQueue<UniquePtr<Job>, ta::ThreadSafe>;
}
}   // namespace ns_bnet_ProducerConsumerQueue_Size

// @f4 0x1425f5c40
namespace ns_bnet_ProducerConsumerQueue_Size_2 {
// src: RTTI (bnet::ProducerConsumerQueue<bnet::UniquePtr<bnet::Job>, bnet::ta::ThreadSafe>, vtable slot 5)
// Counts the queued items of both locked buffers.

namespace bnet
{
    class Job;

    // src: RTTI (class key); an owning pointer plus its deleter
    template <class T>
    class UniquePtr
    {
    public:
        T* pObject;       // 00
        void* pDeleter;   // 08
    };

    namespace ta
    {
        // the buffer lock (a CRITICAL_SECTION)
        struct Mutex
        {
            char m_section[0x28];
        };
    }
}

void bnet_impl_Mutex_lock(bnet::ta::Mutex* apMutex) throw();   // lock
void bnet_impl_Mutex_unlock(bnet::ta::Mutex* apMutex) throw();   // unlock

namespace bnet
{
    namespace ta
    {
        // src: RTTI (bnet::ta::ThreadSafe policy)
        struct ThreadSafe
        {
            template <class T>
            class Buffer
            {
            public:
                unsigned __int64 Size()
                {
                    bnet_impl_Mutex_lock(&m_lock);
                    unsigned __int64 uiSize = m_end - m_begin;
                    bnet_impl_Mutex_unlock(&m_lock);
                    return uiSize;
                }

                Mutex m_lock;      // 00
                T* m_begin;        // 28
                T* m_end;          // 30
                T* m_capacity;     // 38
            };
        };
    }

    // src: RTTI
    template <class T>
    class IProducerConsumerQueue
    {
    public:
        virtual ~IProducerConsumerQueue() {}
    };

    // src: RTTI
    template <class T, class Policy>
    class ProducerConsumerQueue : public IProducerConsumerQueue<T>
    {
    public:
        unsigned __int64 Size();

        int m_current;                                   // 08
        typename Policy::template Buffer<T> m_buffers[2];  // 10
    };

    template <class T, class Policy>
    unsigned __int64 ProducerConsumerQueue<T, Policy>::Size()
    {
        return m_buffers[0].Size() + m_buffers[1].Size();
    }

    template class ProducerConsumerQueue<UniquePtr<Job>, ta::ThreadSafe>;
}
}   // namespace ns_bnet_ProducerConsumerQueue_Size_2

// @f4 0x1425f5db0
namespace ns_bnet_ProducerConsumerQueue_Swap {
class Object;

struct Member10_Object
{
	char data[0x40];
};

struct Member50_Object
{
	char data[0x8];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
	Member50_Object k50;
};

void bnet_impl_Mutex_lock(void*);
void bnet_impl_Mutex_unlock(void*);

void bnet_ProducerConsumerQueue_Swap(Object* apThis)
{
	bnet_impl_Mutex_lock(&apThis->k10);
	bnet_impl_Mutex_lock(&apThis->k50);
	apThis->V2();
	apThis->u8 = apThis->u8 ^ 1;
	bnet_impl_Mutex_unlock(&apThis->k50);
	bnet_impl_Mutex_unlock(&apThis->k10);
}
}   // namespace ns_bnet_ProducerConsumerQueue_Swap

// @f4 0x1425f5e10
namespace ns_bnet_ProducerConsumerQueue_Swap_2 {
class Object;

struct Member10_Object
{
	char data[0x40];
};

struct Member50_Object
{
	char data[0x8];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	unsigned int u8;
	char pad0c[0x4];
	Member10_Object k10;
	Member50_Object k50;
};

void bnet_impl_Mutex_lock(void*);
void bnet_impl_Mutex_unlock(void*);

void bnet_ProducerConsumerQueue_Swap_2(Object* apThis)
{
	bnet_impl_Mutex_lock(&apThis->k10);
	bnet_impl_Mutex_lock(&apThis->k50);
	apThis->V2();
	apThis->u8 = apThis->u8 ^ 1;
	bnet_impl_Mutex_unlock(&apThis->k50);
	bnet_impl_Mutex_unlock(&apThis->k10);
}
}   // namespace ns_bnet_ProducerConsumerQueue_Swap_2

// @f4 0x1425f5e70
namespace ns_bnet_ProducerConsumerQueue_SwapInternal {
struct Tag {};

struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    unsigned char m50; // +0x50
};

void bnet_impl_Mutex_lock(void*);
void bnet_impl_Mutex_unlock(void*);

void bnet_ProducerConsumerQueue_SwapInternal(Object* apArg1, Tag)
{
    bnet_impl_Mutex_lock(&apArg1->m10);
    bnet_impl_Mutex_lock(&apArg1->m50);
    apArg1->vf2();
    apArg1->m8 ^= 1;
    bnet_impl_Mutex_unlock(&apArg1->m50);
    bnet_impl_Mutex_unlock(&apArg1->m10);
}
}   // namespace ns_bnet_ProducerConsumerQueue_SwapInternal

// @f4 0x1425f5ed0
namespace ns_bnet_ProducerConsumerQueue_SwapInternal_2 {
struct Tag {};

struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
    uint8_t pad11[0x3f];
    unsigned char m50; // +0x50
};

void bnet_impl_Mutex_lock(void*);
void bnet_impl_Mutex_unlock(void*);

void bnet_ProducerConsumerQueue_SwapInternal_2(Object* apArg1, Tag)
{
    bnet_impl_Mutex_lock(&apArg1->m10);
    bnet_impl_Mutex_lock(&apArg1->m50);
    apArg1->vf2();
    apArg1->m8 ^= 1;
    bnet_impl_Mutex_unlock(&apArg1->m50);
    bnet_impl_Mutex_unlock(&apArg1->m10);
}
}   // namespace ns_bnet_ProducerConsumerQueue_SwapInternal_2

// @f4 0x1425fbd20
namespace ns_bnet_ProducerConsumerQueue_ctor_3 {
extern uint8_t bnet_ProducerConsumerQueue_QueueInternal_dtor_address;
extern uint8_t bnet_ProducerConsumerQueue_QueueInternal_ctor_address;

void eh_vector_constructor_iterator(void* lanes, uint64_t itemSize, int count, const void* ctor, const void* dtor);


struct Lane
{
    void* m0;
    void* m8;
    void* m10;
};


struct QueueBase
{
    QueueBase() {}
    virtual ~QueueBase();
};


// src: RTTI (bnet::ProducerConsumerQueue<UniquePtr<Job>, NonThreadSafe>)
struct Queue :QueueBase
{
    Queue();
    virtual ~Queue();

    int m_count;
    Lane m_lanes[2];
};

Queue::Queue()
    : m_count(0)
{
    eh_vector_constructor_iterator(m_lanes, sizeof(Lane), 2, &bnet_ProducerConsumerQueue_QueueInternal_ctor_address, &bnet_ProducerConsumerQueue_QueueInternal_dtor_address);
}
}

// @f4 0x1425fbf80
namespace ns_bnet_ProducerConsumerQueue_dtor_3 {
extern char bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable[];
extern void bnet_ProducerConsumerQueue_QueueInternal_dtor(void* element);
extern void eh_vector_destructor_iterator(void* array, unsigned __int64 elementSize, int count, void (*destroy)(void*));
struct QueueElement { unsigned __int64 fields[3]; };
struct QueueBase { void* vtable; unsigned __int64 field08; ~QueueBase() { vtable = bnet_IProducerConsumerQueue_bnet_UniquePtr_bnet_Job_vftable; } };
class bnet_ProducerConsumerQueue_dtor_3 : public QueueBase { public: QueueElement elements[2]; ~bnet_ProducerConsumerQueue_dtor_3(); };
bnet_ProducerConsumerQueue_dtor_3::~bnet_ProducerConsumerQueue_dtor_3() {
 eh_vector_destructor_iterator(elements, sizeof(QueueElement), 2, bnet_ProducerConsumerQueue_QueueInternal_dtor);
}
}   // namespace ns_bnet_ProducerConsumerQueue_dtor_3
