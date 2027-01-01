#pragma once
// The jobs of the bnet library and the collections that run them one after the other or side by side
// (src: PC_PDB_2019: class names, virtual functions in the order of the tables; the members' names are not known).
#include "shared/bnet_callback.h"

namespace bnet {
// A piece of work that the library does step by step.
class Job
{
public:
    Job();
    virtual ~Job();

    unsigned __int64 GetErrorCode() const { return m_errorCode; }
    void SetError(unsigned __int64 auiError) { DoSetError(auiError); }

protected:
    virtual void DoStart();
    virtual void DoPump();
    virtual void DoAbort();
    virtual void DoSetError(unsigned __int64 auiError);
    virtual bool DoIsCompleted() const;

private:
    std::atomic<unsigned __int64> m_errorCode;    // 0x8, name guessed
    std::atomic<int> m_launched;                  // 0x10, name guessed
    std::atomic<int> m_aborted;                   // 0x14, name guessed
};

class IJobCollection
{
protected:
    virtual void Push(UniquePtr<Job> aJob) = 0;
};

// Policies of the collections.
namespace ta {
struct ThreadSafe;
struct NonThreadSafe;
struct ErrorPropagation;
struct NoErrorPropagation;
}

namespace _impl {
class WinSRWMutex
{
public:
    WinSRWMutex();

private:
    SRWLOCK m_lock;
};
}

// Two queues: one is filled while the other one is worked off.
template <class T> class IProducerConsumerQueue
{
public:
    virtual void Swap() = 0;
    virtual _impl::Vector<T>& GetConsumerQueue() = 0;
    virtual const _impl::Vector<T>& GetConsumerQueue() const = 0;
    virtual void Enqueue(T&& aValue) = 0;
    virtual bool IsEmpty() const = 0;
    virtual size_t Size() const = 0;

protected:
    ~IProducerConsumerQueue() {}
};

template <class T, class Threading> class ProducerConsumerQueue : public IProducerConsumerQueue<T>
{
public:
    ProducerConsumerQueue();

    virtual void Swap();
    virtual _impl::Vector<T>& GetConsumerQueue();
    virtual const _impl::Vector<T>& GetConsumerQueue() const;
    virtual void Enqueue(T&& aValue);
    virtual bool IsEmpty() const;
    virtual size_t Size() const;

private:
    struct __QueueInternal
    {
        __QueueInternal();
        ~__QueueInternal();

        _impl::Vector<T> m_queue;    // name guessed
    };

    int m_producer;               // 0x8, name guessed
    __QueueInternal m_queues[2];    // 0x10, name guessed
};

// The queue for several threads: each half has a lock of its own.
template <class T> class ProducerConsumerQueue<T, ta::ThreadSafe> : public IProducerConsumerQueue<T>
{
public:
    ProducerConsumerQueue();

    virtual void Swap();
    virtual _impl::Vector<T>& GetConsumerQueue();
    virtual const _impl::Vector<T>& GetConsumerQueue() const;
    virtual void Enqueue(T&& aValue);
    virtual bool IsEmpty() const;
    virtual size_t Size() const;

private:
    struct __QueueInternal_ThreadSafe
    {
        __QueueInternal_ThreadSafe();
        ~__QueueInternal_ThreadSafe();

        void* unk00[8];
    };

    int m_producer;                          // 0x8, name guessed
    __QueueInternal_ThreadSafe m_queues[2];    // 0x10, name guessed
};

namespace _detail {
class Composite : public Job, public IJobCollection
{
protected:
    Composite();
    virtual ~Composite();

    virtual void DoPump();
    virtual void DoAbort();
    virtual bool DoIsCompleted() const;
    virtual void ClearCompletedJobs();
    virtual IProducerConsumerQueue<UniquePtr<Job> >& GetUnconsumed() = 0;
    virtual const IProducerConsumerQueue<UniquePtr<Job> >& GetUnconsumed() const = 0;
    virtual void Push(UniquePtr<Job> aJob);

private:
    unsigned char unk020[0xc0];
};

template <class Threading> class implComposite : public Composite
{
public:
    implComposite();
};

template <> class implComposite<ta::ThreadSafe> : public Composite
{
public:
    implComposite();

protected:
    virtual void DoPump();
    virtual void DoAbort();
    virtual bool DoIsCompleted() const;
    virtual void ClearCompletedJobs();

private:
    _impl::WinSRWMutex m_mutex;    // 0xe0, name guessed
};
}

template <class Threading> class Composite : public _detail::implComposite<Threading>
{
public:
    Composite();

protected:
    virtual IProducerConsumerQueue<UniquePtr<Job> >& GetUnconsumed();
    virtual const IProducerConsumerQueue<UniquePtr<Job> >& GetUnconsumed() const;

private:
    ProducerConsumerQueue<UniquePtr<Job>, Threading> m_unconsumed;    // name guessed
};

// Runs its jobs at the same time.
template <class Threading, class ErrorPolicy> class Parallel : public Composite<Threading>
{
public:
    Parallel() {}

protected:
    virtual void DoPump();
};

// Runs its jobs one after the other.
template <class Threading, class ErrorPolicy> class Sequence : public Composite<Threading>
{
public:
    Sequence() {}

protected:
    virtual void DoPump();
};

// Where the library puts a callback whose operation has ended.
class OnOperationCompleted
{
public:
    OnOperationCompleted() : m_queue(nullptr) {}

    // Without a queue the game hears of it at once; name guessed.
    void Complete(UniquePtr<BaseCallback>&& aCallback) const
    {
        if (m_queue)
            m_queue->Enqueue(std::move(aCallback));
        else
            aCallback->Call();
    }

private:
    ProducerConsumerQueue<UniquePtr<BaseCallback>, ta::ThreadSafe>* m_queue;    // name guessed
};
}   // namespace bnet
