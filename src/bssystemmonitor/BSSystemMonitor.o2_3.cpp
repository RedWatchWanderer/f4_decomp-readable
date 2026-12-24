// Functions of bssystemmonitor/BSSystemMonitor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include <new>

// @f4 0x1429268d0
namespace ns_BSSystemMonitor_Destroy {
uint64_t BSThread_Close(uint64_t);
uint64_t BSSocket_Disconnect_void(uint64_t);

uint64_t BSSystemMonitor_Destroy(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    static_cast<uint32_t>(SetEvent(reinterpret_cast<void*>(value1)));
    BSThread_Close(arg1 + 0x98);
    BSThread_Close(arg1 + 0x18);
    return BSSocket_Disconnect_void(arg1 + 0x70);
}
}   // namespace ns_BSSystemMonitor_Destroy

// @f4 0x142926af0
namespace ns_BSSystemMonitor_SetVersionString {
struct Object {
    char pad00[0x90];
    char name[1];  // 90
};
struct Name {
    void* data;
};
void* BSFixedString_ctor_char(Name* name);
void BSFixedString_operator_assign_BSFixedString_2(void* to, void* from);
void BSFixedString_dtor(Name* name);

// Assigns a freshly built name to the member at +0x90.
void BSSystemMonitor_SetVersionString(Object* object)
{
    Name name;
    BSFixedString_operator_assign_BSFixedString_2(object->name, BSFixedString_ctor_char(&name));
    BSFixedString_dtor(&name);
}
}   // namespace ns_BSSystemMonitor_SetVersionString

// @f4 0x142926bb0
namespace ns_BSSystemMonitor_SendClientMemOpMessage {
typedef bool* volatile SendPtr;

enum MEM_CONTEXT
{
    MC_INVALID = 0
};

namespace BSSystemMonitorMessageMemOps
{
    class MemOp
    {
    public:
        enum TYPE
        {
            TYPE_ALLOC = 0
        };
        MemOp(TYPE aeType, unsigned __int64 auiAddress, unsigned __int64 auiSize, MEM_CONTEXT aeContext) throw();
    };
}

namespace BSTLocklessQueue
{
    template <class T, int N, int Z>
    class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Next();

        unsigned int Count()
        {
            int iTail = uiTail & (N - 1);
            int iHead = uiHead & (N - 1);
            if (iTail >= iHead)
                return iTail - iHead;
            return iTail - iHead + N;
        }

    private:
        T* entries[N];
    public:
        volatile unsigned int uiHead;
        char padHead[0x100 - sizeof(unsigned int)];
        volatile unsigned int uiTail;
        char padTail[0x4200 - 0x4100 - sizeof(unsigned int)];
    };
}

class BSSystemMonitor
{
public:
    void SendClientMemOpMessage(BSSystemMonitorMessageMemOps::MemOp::TYPE aeType, const void* apAddressC, unsigned __int64 auiSize, MEM_CONTEXT aeContext);

private:
    char pad00[8];
    HANDLE ClientMemOpMessageEvent;
    HANDLE MessageAvailEvent;
    char pad18[0x880E8];
    BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0> ptrQueue;
    BSTLocklessQueue::PtrMultiProdCons<BSSystemMonitorMessageMemOps::MemOp, 2048, 0> popQueue;
    bool bSendMemOpMessages;
};

// src: PC_PDB_2019 0x142926bb0
void BSSystemMonitor::SendClientMemOpMessage(BSSystemMonitorMessageMemOps::MemOp::TYPE aeType, const void* apAddressC, unsigned __int64 auiSize, MEM_CONTEXT aeContext)
{
    const bool* pbsend = &bSendMemOpMessages;
    if (*pbsend)
    {
        BSSystemMonitorMessageMemOps::MemOp* pMemOp =
            popQueue.Next();
        SendPtr pbsendVolatile = const_cast<bool*>(pbsend);
        while (pMemOp == nullptr)
        {
            if (!*pbsendVolatile)
                break;
            SetEvent(ClientMemOpMessageEvent);
            WaitForSingleObjectEx(MessageAvailEvent, 100, FALSE);
            pMemOp =
                popQueue.Next();
        }

        if (pMemOp)
        {
            if (*pbsendVolatile)
            {
                ptrQueue.Add(new (pMemOp) BSSystemMonitorMessageMemOps::MemOp(aeType, (unsigned __int64)apAddressC, auiSize, aeContext));

                if (ptrQueue.Count() > 0x400)
                    SetEvent(ClientMemOpMessageEvent);
            }
            else
            {
                popQueue.Add(pMemOp);
                SetEvent(MessageAvailEvent);
            }
        }
    }
}
}   // namespace ns_BSSystemMonitor_SendClientMemOpMessage

// @f4 0x142926d80
namespace ns_BSSystemMonitor_StartTimer {
struct TimerSlot {
    void* unk00;
    int64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern TimerSlot TimerAS[];
extern float BSPrecisionTimer_fFrequencyMS;

void* BSPrecisionTimer_GetTimer();

void BSSystemMonitor_StartTimer(int index)
{
    TimerSlot* slot = &TimerAS[index];
    uint32_t previous = slot->unk10;
    slot->unk10 = 0;
    slot->unk14 = previous;
    slot->unk00 = BSPrecisionTimer_GetTimer();
    float scaled = BSPrecisionTimer_fFrequencyMS * 0.0f;
    slot->unk08 = (int64_t)scaled;
}
}   // namespace ns_BSSystemMonitor_StartTimer

// @f4 0x142926de0
namespace ns_BSSystemMonitor_StopTimer {
struct TimerSlot {
    void* unk00;
    int64_t unk08;
    float unk10;
    uint32_t unk14;
};

extern TimerSlot TimerAS[];
extern float BSPrecisionTimer_fFrequencyMSRecip;
extern uint8_t FrameCapturedEventSource;

void* BSPrecisionTimer_GetTimer();
void BSTEventSource_BSSysMonFrameCaptured_Notify(void* target, float* value);

void BSSystemMonitor_StopTimer(int index)
{
    TimerSlot* slot = &TimerAS[index];
    int64_t elapsed = (int64_t)BSPrecisionTimer_GetTimer() - (int64_t)slot->unk00;
    float delta = (float)elapsed * BSPrecisionTimer_fFrequencyMSRecip;
    float accumulated = delta + slot->unk10;
    slot->unk10 = accumulated;
    if (index == 0) {
        float local = accumulated;
        BSTEventSource_BSSysMonFrameCaptured_Notify(&FrameCapturedEventSource, &local);
    }
}
}   // namespace ns_BSSystemMonitor_StopTimer

// @f4 0x142926e60
namespace ns_BSSystemMonitor_PauseTimer {
struct Timer {
    int64_t start;   // 00
    char pad08[8];
    float total;     // 10
    char pad14[4];
};
extern Timer TimerAS[];
extern float BSPrecisionTimer_fFrequencyMSRecip;
int64_t BSPrecisionTimer_GetTimer();

// Adds the time since timer index started (in seconds, scale at 0x143845854) to its total.
void BSSystemMonitor_PauseTimer(int index)
{
    Timer* timers = TimerAS;
    timers[index].total += static_cast<float>(BSPrecisionTimer_GetTimer() - timers[index].start) * BSPrecisionTimer_fFrequencyMSRecip;
}
}   // namespace ns_BSSystemMonitor_PauseTimer

// @f4 0x142926eb0
namespace ns_BSSystemMonitor_ResumeTimer {
struct PerformanceTimerRecord {
    int64_t counterStart;
    int64_t elapsed;
    int64_t unknown10;
};

extern PerformanceTimerRecord TimerAS[];
extern float BSPrecisionTimer_fFrequencyMS;

int64_t BSPrecisionTimer_GetTimer();

// src: reasoned name from taking a performance-counter sample and resetting elapsed time.
void StartIndexedPerformanceTimer(int index)
{
    PerformanceTimerRecord& timer = TimerAS[index];
    timer.counterStart = BSPrecisionTimer_GetTimer();
    timer.elapsed = static_cast<int64_t>(BSPrecisionTimer_fFrequencyMS * 0.0f);
}
}   // namespace ns_BSSystemMonitor_ResumeTimer

// @f4 0x142926f70
namespace ns_BSSystemMonitor_CreateThreads {
extern uint8_t SocketThreadNameC[];
extern uint8_t MemOpsThreadNameC[];
extern void BSThread_Initialize(uint64_t, uint64_t, uint64_t);
extern void BSThread_SetThreadPriority(uint64_t, uint32_t);
extern uint64_t BSFixedString_QString(uint64_t);

void BSSystemMonitor_CreateThreads(int64_t argument1)
{
  uint64_t value1;

  value1 = BSFixedString_QString((uint64_t)(SocketThreadNameC));
  BSThread_Initialize((uint64_t)(argument1 + 0x18), (uint64_t)(0x10000), (uint64_t)(value1));
  BSThread_SetThreadPriority((uint64_t)(argument1 + 0x18), (uint32_t)(0xffffffff));
  value1 = BSFixedString_QString((uint64_t)(MemOpsThreadNameC));
  BSThread_Initialize((uint64_t)(argument1 + 0x98), (uint64_t)(0x10000), (uint64_t)(value1));
  BSThread_SetThreadPriority((uint64_t)(argument1 + 0x98), (uint32_t)(0xffffffff));
  return;
}
}   // namespace ns_BSSystemMonitor_CreateThreads

// @f4 0x142926ff0
namespace ns_BSSystemMonitor_TerminateThreads {
struct Worker {
    char pad00[8];
    HANDLE event;          // 08
    char pad10[8];
    char first[0x80];      // 18
    char second[1];        // 98
};
void BSThread_Close(void* member);

// Signals the worker's event, then runs BSThread_Close on its members at +0x98 and +0x18.
void BSSystemMonitor_TerminateThreads(Worker* worker)
{
    SetEvent(worker->event);
    BSThread_Close(worker->second);
    BSThread_Close(worker->first);
}
}   // namespace ns_BSSystemMonitor_TerminateThreads
