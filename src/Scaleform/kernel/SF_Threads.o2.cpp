// Functions of Scaleform/kernel/SF_Threads in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>

// @f4 0x14203e0b0
namespace ns_Scaleform_AcquireInterface_TryAcquire {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_AcquireInterface_TryAcquire()
{
    return true;
}
}   // namespace ns_Scaleform_AcquireInterface_TryAcquire

// @f4 0x14203e0c0
namespace ns_Scaleform_Event_TryAcquire {
// Scaleform::Event::TryAcquire  // src: PC_PDB_2019 0x14203e0c0
// Event inherits from Waitable (offset 0) and AcquireInterface (offset 24).
// This function dispatches to the AcquireInterface base's TryAcquire virtual.
bool __fastcall Scaleform_Event_TryAcquire(void* thisPtr)
{
    void* vtbl = *(void**)((char*)thisPtr - 24);
    return ((bool(*)(void*))((void**)vtbl)[1])((char*)thisPtr - 24);
}
}   // namespace ns_Scaleform_Event_TryAcquire

// @f4 0x14203e1b0
namespace ns_Scaleform_AcquireInterface_TryAcquireCancel {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_AcquireInterface_TryAcquireCancel()
{
    return true;
}
}   // namespace ns_Scaleform_AcquireInterface_TryAcquireCancel

// @f4 0x14203e1c0
namespace ns_Scaleform_Event_TryAcquireCancel {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Event_TryAcquireCancel()
{
    return true;
}
}   // namespace ns_Scaleform_Event_TryAcquireCancel

// @f4 0x14203e290
namespace ns_Scaleform_SemaphoreWaitableIncrement_TryAcquireCancel {
// src: PC_PDB_2019 0x14203e290
// Scaleform::SemaphoreWaitableIncrement::TryAcquireCancel

namespace Scaleform {

class Semaphore
{
public:
    bool ReleaseSemaphore(int count);
};

class SemaphoreWaitableIncrement
{
public:
    virtual void reservedSlot();
    virtual bool TryAcquireCancel();

private:
    Semaphore* m_pSemaphore;    // 0x08
    int m_count;                // 0x10
};

bool SemaphoreWaitableIncrement::TryAcquireCancel()
{
    if (!m_pSemaphore)
        return false;
    return m_pSemaphore->ReleaseSemaphore(m_count);
}

} // namespace Scaleform
}   // namespace ns_Scaleform_SemaphoreWaitableIncrement_TryAcquireCancel

// @f4 0x14203e2b0
namespace ns_Scaleform_AcquireInterface_TryAcquireCommit {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_AcquireInterface_TryAcquireCommit()
{
    return true;
}
}   // namespace ns_Scaleform_AcquireInterface_TryAcquireCommit

// @f4 0x14203e2c0
namespace ns_Scaleform_Event_TryAcquireCommit {
namespace Scaleform
{

// Reference-counted base of the Scaleform waitable objects.
class RefCountBase
{
public:
    virtual ~RefCountBase();

protected:
    int RefCount;
};

class HandlerArray;

// Two-stage acquisition interface shared by the waitable objects.
class AcquireInterface
{
public:
    virtual ~AcquireInterface() { }

    // Test if an object can be acquired
    virtual bool CanAcquire();
    // Capture the resource; TryAcquireCommit confirms the ownership
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

class Waitable : public RefCountBase
{
public:
    typedef void (*WaitHandler)(void* pdata);

protected:
    // Handler array, only allocated if multiWait was requested
    HandlerArray* pHandlers;

public:
    Waitable(bool enable);
    virtual ~Waitable();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();
};

class MutexImpl;

class Mutex : public Waitable, public AcquireInterface
{
    MutexImpl* pImpl;

public:
    Mutex(bool recursive = 1, bool multiWait = 0);
    ~Mutex();

    void DoLock();
    bool TryLock();
    void Unlock();
    bool IsLockedByAnotherThread();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();

    // Locker class: used for automatic locking of a mutex
    class Locker
    {
    public:
        Mutex* pMutex;
        Locker(Mutex* pmutex)
            { pMutex = pmutex; pMutex->DoLock(); }
        ~Locker()
            { pMutex->Unlock(); }
    };
};

class WaitConditionImpl;

class WaitCondition
{
    WaitConditionImpl* pImpl;

public:
    WaitCondition();
    ~WaitCondition();

    bool Wait(Mutex* pmutex, unsigned delay);
    void Notify();
    void NotifyAll();
};

// An event is signaled once it is set; the wait condition is notified under
// the state mutex.
class Event : public Waitable, public AcquireInterface
{
    // Event state, its mutex and the wait condition
    volatile bool   State;
    volatile bool   Temporary;
    mutable Mutex   StateMutex;
    WaitCondition   StateWaitCondition;

public:
    Event(bool setInitially = 0, bool multiWait = 0);
    ~Event();

    bool Wait(unsigned delay);
    void SetEvent();
    void ResetEvent();
    void PulseEvent();

    virtual bool IsSignaled() const;
    virtual AcquireInterface* GetAcquireInterface();

    virtual bool CanAcquire();
    virtual bool TryAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};

// src: PC_PDB_2019 0x14203e2c0
bool Event::TryAcquireCommit()
{
    Mutex::Locker lock(&StateMutex);
    if (Temporary)
    {
        Temporary   = 0;
        State       = 0;
    }
    return 1;
}

}
}   // namespace ns_Scaleform_Event_TryAcquireCommit

// @f4 0x14203e300
namespace ns_Scaleform_Semaphore_TryAcquireCommit {
// Constant affirmative answer for the interior-cell world location query.
bool Scaleform_Semaphore_TryAcquireCommit()
{
    return true;
}
}   // namespace ns_Scaleform_Semaphore_TryAcquireCommit

// @f4 0x14203e310
namespace ns_Scaleform_SemaphoreWaitableIncrement_TryAcquireCommit {
namespace Scaleform
{
    class Semaphore;
    class HandlerArray;

    class RefCountImplCore
    {
    public:
        virtual ~RefCountImplCore();

        volatile int RefCount;
    };

    class Waitable : public RefCountImplCore
    {
    public:
        HandlerArray* pHandlers;
    };

    class AcquireInterface
    {
    public:
        virtual ~AcquireInterface();
        virtual bool CanAcquire();
        virtual bool TryAcquire();
        virtual bool TryAcquireCommit();
        virtual bool TryAcquireCancel();
    };

    class SemaphoreWaitableIncrement : public Waitable, public AcquireInterface
    {
    public:
        virtual bool TryAcquireCommit();

        Semaphore* pSemaphore;
        int        Count;
    };

    // src: PC_PDB_2019 0x14203e310
    bool SemaphoreWaitableIncrement::TryAcquireCommit()
    {
        return pSemaphore ? true : false;
    }
}
}   // namespace ns_Scaleform_SemaphoreWaitableIncrement_TryAcquireCommit

// @f4 0x14203e660
namespace ns_Scaleform_Waitable_SingleWaitHandler {
struct Inner
{
    virtual void unk00();
    virtual bool unk08();
};

struct Outer
{
    Inner* inner;
    void* other;
};

void Scaleform_Event_PulseEvent(void* other);

void Scaleform_Waitable_SingleWaitHandler(Outer* self)
{
    if (self->inner->unk08())
        Scaleform_Event_PulseEvent(self->other);
}
}   // namespace ns_Scaleform_Waitable_SingleWaitHandler
