// Functions of game/script/eventhandlers/BGSGameScriptTimerEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include "BSSpinLock.h"
#include "BSTArray.h"

// @f4 0x14146d2a0
namespace ns_GameScript_TimerEventHandler_LoadGame {
extern __declspec(thread) unsigned int etMemContextS_2;

class BSIntrusiveRefCounted {
public:
    volatile uint32_t uiRefCount;
};

class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual int Seek(uint64_t aOffset, int aSeekMode) const;
    virtual int Read(uint64_t aNumBytes, void* apBytes) const;

    void* upStreamBuffer;
    bool UseStreamBuffer;
};

template <class T>
inline bool ReadValue(const BSStorage& aStorage, T& arValue)
{
    __declspec(align(8)) T value;
    int iError = aStorage.Read(sizeof(T), &value);
    if (iError == 0)
        arValue = value;
    return iError == 0;
}

namespace BSScript {
class IVMSaveLoadInterface;
class IVirtualMachine;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Manager>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class GreaterThanOperator {
};

class BSTDefaultBinaryHeap {
};

template <class T, class Compare, class Heap>
class BSTPriorityQueue {
public:
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint64_t unk10;
};

class GameVM {
public:
    unsigned int GetCurrentVMTime() const;
    unsigned int GetCurrentVMMenuModeTime() const;
    unsigned int GetCurrentVMGameTime() const;
};

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};

namespace GameScript {
namespace Internal {
class ScriptTimer;
}

// Q14: the timer lock is taken the way the game's code has it here, written out (the shared header's Lock is a call)
inline void LockTimers(BSSpinLock& lock)
{
    DWORD id = GetCurrentThreadId();
    if (lock.owningThread == id) {
        InterlockedIncrement(&lock.lockCount);
    } else {
        uint32_t spins = 0;
        while (InterlockedCompareExchange(&lock.lockCount, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        lock.owningThread = id;
        _mm_mfence();
    }
}

class TimerEventHandler {
public:
    struct WaitingTimer {
        uint64_t unk00;
        uint64_t unk08;
    };
    struct ScriptTimerCompare {
    };
    typedef BSTPriorityQueue<WaitingTimer, GreaterThanOperator<WaitingTimer>, BSTDefaultBinaryHeap> WaitQueue;
    typedef BSTPriorityQueue<BSTSmartPointer<Internal::ScriptTimer, BSTSmartPointerIntrusiveRefCount>, ScriptTimerCompare, BSTDefaultBinaryHeap> TimerQueueType;

    bool LoadGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arDataValid);

private:
    bool LoadWaitingTimer(const BSStorage& aStorage, unsigned int auiCurrentTime, unsigned int auiMaxTime, WaitQueue& arQueue);
    bool LoadTimer(const BSStorage& aStorage, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, unsigned int auiCurrentTime, unsigned int auiMaxTime, TimerQueueType& arQueue, bool& arDataValid);

public:
    void* unk00;
    uint64_t unk08;
    GameVM& rGameVM;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
    BSSpinLock WaitTimerLock;
    WaitQueue WaitingTimers;
    WaitQueue MenuModeWaitingTimers;
    WaitQueue GameTimeWaitingTimers;
    BSSpinLock TimerLock;
    TimerQueueType TimerQueue;
    TimerQueueType TimerGameTimeQueue;
};

// src: PC_PDB_2019 0x14146d2a0
bool TimerEventHandler::LoadGame(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSStorage& aStorage, bool& arDataValid)
{
    AutoMemContext kMemContext(0x12);
    unsigned int uiCurrentTime = rGameVM.GetCurrentVMTime();
    unsigned int uiMenuModeTime = rGameVM.GetCurrentVMMenuModeTime();
    unsigned int uiGameTime = rGameVM.GetCurrentVMGameTime();
    bool bResult;
    {
        BSAutoLock<BSSpinLock> kLock(WaitTimerLock);
        unsigned int uiCount = 0;
        bResult = ReadValue(aStorage, uiCount);
        for (unsigned int i = 0; i < uiCount && bResult; ++i)
            bResult = LoadWaitingTimer(aStorage, uiCurrentTime, 86400000, WaitingTimers);
        if (bResult) {
            bResult = ReadValue(aStorage, uiCount);
            for (unsigned int i = 0; i < uiCount && bResult; ++i)
                bResult = LoadWaitingTimer(aStorage, uiMenuModeTime, 86400000, MenuModeWaitingTimers);
        }
        if (bResult) {
            bResult = ReadValue(aStorage, uiCount);
            for (unsigned int i = 0; i < uiCount && bResult; ++i)
                bResult = LoadWaitingTimer(aStorage, uiGameTime, 0, GameTimeWaitingTimers);
        }
    }
    if (bResult) {
        LockTimers(TimerLock);
        unsigned int uiCount = 0;
        bResult = ReadValue(aStorage, uiCount);
        for (unsigned int i = 0; i < uiCount && bResult; ++i)
            bResult = LoadTimer(aStorage, aSaveLoadInterface, uiCurrentTime, 86400000, TimerQueue, arDataValid);
        TimerLock.Unlock();
    }
    if (bResult) {
        LockTimers(TimerLock);
        unsigned int uiCount = 0;
        bResult = ReadValue(aStorage, uiCount);
        for (unsigned int i = 0; i < uiCount && bResult; ++i)
            bResult = LoadTimer(aStorage, aSaveLoadInterface, uiGameTime, 0, TimerGameTimeQueue, arDataValid);
        TimerLock.Unlock();
    }
    return bResult;
}
}
}   // namespace ns_GameScript_TimerEventHandler_LoadGame

// @f4 0x14146df10
namespace ns_GameScript_TimerEventHandler_CancelAllTimers {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

namespace BSScript { class Object; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct RemoveTimerItemWithObjectFunctor
{
    BSScript::Object* object;
};

void BSTBinaryHeap_ConditionalRemoveImpl(void* queue, RemoveTimerItemWithObjectFunctor* functor);

namespace GameScript {

class TimerEventHandler
{
public:
    void CancelAllTimers(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject);

    char pad00[0x70];
    BSSpinLock TimerLock;                   // 0x70
    char TimerQueue[0x18];                  // 0x78
};

// src: PC_PDB_2019 0x14146df10
void TimerEventHandler::CancelAllTimers(const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>& apObject)
{
    if (apObject.pPtr) {
        ScopedMemoryContext memoryContext(0x12);
        BSAutoLock<BSSpinLock> guard(TimerLock);
        RemoveTimerItemWithObjectFunctor kfunctor = { apObject.pPtr };
        BSTBinaryHeap_ConditionalRemoveImpl(TimerQueue, &kfunctor);
    }
}

}
}   // namespace ns_GameScript_TimerEventHandler_CancelAllTimers
