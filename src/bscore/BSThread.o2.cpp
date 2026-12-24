// Functions of bscore/BSThread in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include "BSSpinLock.h"
#include <Windows.h>
#include <stdint.h>
#include "MemoryManager.h"

// @f4 0x141b1cfa0
namespace ns_BSThread_ThreadProc {
class BSThread;

int BSThread_ThreadProc(const BSThread*)
{
    return 0;
}
}   // namespace ns_BSThread_ThreadProc

// @f4 0x141b1cfb0
namespace ns_BSThread_CallThreadProc {
struct Operation;

enum OperationPhase
{
    kStarting,
    kFinished
};

struct OperationEvent
{
    Operation* operation;
    OperationPhase phase;
};

struct OperationEventSource
{
    void BSTEventSource_BSThreadEvent_ThreadEvent_Notify(const OperationEvent& event);
};

struct OperationObserver
{
    void* vtable;
    OperationEventSource events;
};

extern OperationObserver* BSTSingletonSDMBase_pinstanceS_334;

inline void NotifyOperation(Operation* operation, OperationPhase phase)
{
    OperationObserver* observer = BSTSingletonSDMBase_pinstanceS_334;
    if (observer)
    {
        OperationEvent event = { operation, phase };
        observer->events.BSTEventSource_BSThreadEvent_ThreadEvent_Notify(event);
    }
}

struct Operation
{
    virtual ~Operation();
    virtual uint32_t Execute();

    uint32_t BSThread_CallThreadProc();
};

uint32_t Operation::BSThread_CallThreadProc()
{
    NotifyOperation(this, kStarting);
    uint32_t result = Execute();
    NotifyOperation(this, kFinished);
    return result;
}
}   // namespace ns_BSThread_CallThreadProc
