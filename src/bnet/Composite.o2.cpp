// Functions of bnet/Composite in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <assert.h>
#include <atomic>
#include <new>

// @f4 0x1425fbc10
namespace ns_bnet_Composite_bnet_ta_NonThreadSafe_ctor {

struct Element {
    Element();
    ~Element();

    void* a;
    void* b;
    void* c;
};

struct QueueInterface {
    QueueInterface() {}
    virtual ~QueueInterface();
};

struct Queue : QueueInterface {
    __forceinline Queue() : state(0) {}
    virtual ~Queue();

    int state;           // +0x8
    Element elems[2];    // +0x10
};

struct Job {
    virtual ~Job();

    char pad08[0x10];
};

struct Collector {
    virtual ~Collector();

    char pad20[0xc0];
};

struct Worker : Job, Collector {
    Worker();
    virtual ~Worker();
};

struct Composite : Worker {
    __forceinline Composite() {}
    virtual ~Composite();

    Queue queue;         // +0xe0
};

// bnet_Composite_bnet_ta_NonThreadSafe_ctor: constructor of the non-thread-safe bnet job composite (src: RTTI vftables).
void* bnet_Composite_bnet_ta_NonThreadSafe_ctor(Composite* self)
{
    self->Composite::Composite();
    return self;
}

}   // namespace ns_bnet_Composite_bnet_ta_NonThreadSafe_ctor

// @f4 0x1425fbee0
namespace ns_bnet_Composite_bnet_ta_NonThreadSafe_dtor {
// Bethesda.net client: destructor body of a job holding a two-slot producer/consumer queue of owned jobs
// (queue vtable by RTTI: bnet::IProducerConsumerQueue<bnet::UniquePtr<bnet::Job>>). Real name unknown.

namespace bnet
{
    class Job;

    template <class T>
    class UniquePtr
    {
    public:
        ~UniquePtr();

        T* pObject;
        void (*pDeleter)(T*);
        void* pContext;
    };

    template <class T>
    class IProducerConsumerQueue
    {
    public:
        virtual ~IProducerConsumerQueue() {}
        virtual bool Push(T& arItem);
    };

    template <class T, class Slot, unsigned int N>
    class __declspec(novtable) FixedProducerConsumerQueue : public IProducerConsumerQueue<T>
    {
    public:
        unsigned int uiHead;
        unsigned int uiTail;
        Slot kItems[N];
    };

    class JobBase;
}

// One queue slot: an owned job (the slot destructor, at the address below, is not bound to a name yet).
namespace bnet_ProducerConsumerQueue_QueueInternal_dtor
{
    struct JobSlot
    {
        ~JobSlot();

        bnet::Job* pJob;
        void (*pDeleter)(bnet::Job*);
        void* pContext;
    };
}

void bnet_detail_Composite_dtor(bnet::JobBase* apThis);

namespace bnet
{
    class JobBase
    {
    public:
        ~JobBase() { bnet_detail_Composite_dtor(this); }

        char unk00[0xe0];
    };

    class QueuedJob : public JobBase
    {
    public:
        FixedProducerConsumerQueue<UniquePtr<Job>, bnet_ProducerConsumerQueue_QueueInternal_dtor::JobSlot, 2> kQueue;   // e0
    };
}

void bnet_Composite_bnet_ta_NonThreadSafe_dtor(bnet::QueuedJob* apThis)
{
    apThis->~QueuedJob();
}
}   // namespace ns_bnet_Composite_bnet_ta_NonThreadSafe_dtor
