// Functions of bnet/InternalBNet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <type_traits>
#include <vector>
#include <windows.h>
#include <intrin.h>
#include <utility>
#include <stdexcept>
#include <stdint.h>
#include <assert.h>
#include <atomic>

// @f4 0x1425f5b90
namespace ns_bnet_InternalBNet_SetSuspendTimePoint {
extern "C" {
    extern void* imp_Xtime_get_ticks[];
}

struct GlobalState {
    uint8_t unk00[0x1c7b8];
    uint64_t ticks;
};

void bnet_InternalBNet_SetSuspendTimePoint(GlobalState* self) {
    uint64_t ticks = ((uint64_t (*)(void))imp_Xtime_get_ticks[0])();
    self->ticks = ticks;
}
}   // namespace ns_bnet_InternalBNet_SetSuspendTimePoint

// @f4 0x1425fb030
namespace ns_bnet_InternalBNet_Pump {
class LoadQueue {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual bool IsDone();
};

struct WorldLoader {
    void bnet_Network_Pump();
    void bnet_Network_Terminate();
    void bnet_InternalBNet_State_TerminatingJobs();
    void bnet_InternalBNet_State_TerminatingUserProcessors();
    void bnet_InternalBNet_Pump();

    uint8_t unk00[0x1b260];
    uint32_t state;
    uint8_t unk1b264[0x138c];
    LoadQueue queue;
};

// Advances the loader state machine.
void WorldLoader::bnet_InternalBNet_Pump() {
    switch (state) {
    case 0:
    case 4:
        bnet_Network_Pump();
        break;
    case 1:
        bnet_InternalBNet_State_TerminatingUserProcessors();
        break;
    case 2:
        bnet_InternalBNet_State_TerminatingJobs();
        break;
    case 3:
        bnet_Network_Pump();
        if (queue.IsDone()) {
            state = 4;
            bnet_Network_Terminate();
        }
        break;
    }
}
}   // namespace ns_bnet_InternalBNet_Pump

// @f4 0x1425fb470
namespace ns_bnet_InternalBNet_SetUserBUID {
void bnet_impl_detail_FixedString_Append_2(void* __restrict apArg1) throw();
void bnet_InternalBNet_SetUserBUID(void* apArg1)
{
    if (*(void**)((char*)apArg1 + 0x1c7f0) != nullptr)
        return;

    auto t2 = (char*)apArg1;
    apArg1 = t2 + 0x1c7d8;
    *(void**)((char*)apArg1 + 24) = nullptr;
    auto t3 = (char*)apArg1;
    t3[0x20] = 0;
    auto t1 = (char*)apArg1;
    *(void**)((char*)apArg1 + 8) = (*(void**)(t1));
    bnet_impl_detail_FixedString_Append_2(apArg1);
}
}   // namespace ns_bnet_InternalBNet_SetUserBUID

// @f4 0x1425fb4b0
namespace ns_bnet_InternalBNet_ShutdownQueueThreads {
struct Object;

struct Object
{
    uint8_t pad0[0x1aac8];
    unsigned char m1aac8; // +0x1aac8
};

void bnet_Thread_Shutdown(void*);

void bnet_InternalBNet_ShutdownQueueThreads(Object* apArg1)
{
    bnet_Thread_Shutdown(&apArg1->m1aac8);
}
}   // namespace ns_bnet_InternalBNet_ShutdownQueueThreads

// @f4 0x1425fb4c0
namespace ns_bnet_InternalBNet_State_Running {
void bnet_Network_Pump();

void bnet_InternalBNet_State_Running(void)
{
    bnet_Network_Pump();
    return;
}
}   // namespace ns_bnet_InternalBNet_State_Running

// @f4 0x1425fb4d0
namespace ns_bnet_InternalBNet_State_TerminatingJobQueue {
uint64_t bnet_Network_Pump();
class DispatchInterface_18 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t bnet_Network_Terminate(uint64_t);

uint64_t bnet_InternalBNet_State_TerminatingJobQueue(uint64_t arg1)
{
    bnet_Network_Pump();
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_18*>(arg1 + 0x1c5f0)->Invoke();
    if (static_cast<uint8_t>(callResult2) == 0) {
        return callResult2;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x1b260) = 4;
    return bnet_Network_Terminate(arg1);
}
}   // namespace ns_bnet_InternalBNet_State_TerminatingJobQueue

// @f4 0x1425fb510
namespace ns_bnet_InternalBNet_State_TerminatingJobs {
extern "C" void bnet_Network_Pump(void* self);
extern "C" void bnet_Job_Abort(void* self);
extern "C" __declspec(dllimport) long long _Xtime_get_ticks();

struct Cls {
    uint8_t unk00[0x450];
    uint8_t unk450[0x1b260 - 0x450];
    uint32_t unk_1b260;
    uint8_t unk_1b264[0x1c5f0 - 0x1b264];
    uint8_t unk_1c5f0[0x1c628 - 0x1c5f0];
    long long unk_1c628;
    uint8_t unk_1c630[0x1c7c8 - 0x1c630];
    long long unk_1c7c8;
};

extern "C" void bnet_InternalBNet_State_TerminatingJobs(Cls* self)
{
    bnet_Network_Pump(self);

    void** vtbl = *reinterpret_cast<void***>(self->unk_1c5f0);
    void* obj = reinterpret_cast<void*(*)(void*)>(vtbl[7])(self->unk_1c5f0);

    long long base = self->unk_1c628;
    void** vtbl2 = *reinterpret_cast<void***>(obj);
    long long val = reinterpret_cast<long long(*)(void*)>(vtbl2[5])(obj);
    if (val + base != 0) {
        goto checkTime;
    }

    {
        void** vtbl3 = *reinterpret_cast<void***>(self->unk450);
        if (!reinterpret_cast<bool(*)(void*)>(vtbl3[4])(self->unk450)) {
            goto checkTime;
        }
        void** vtbl4 = *reinterpret_cast<void***>(self->unk450);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl4[2])(self->unk450);
        if (*reinterpret_cast<void**>(r) == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 8)) {
            goto doReset;
        }
    }

checkTime:
    if (self->unk_1c7c8 >= _Xtime_get_ticks()) {
        return;
    }

doReset:
    self->unk_1b260 = 3;
    bnet_Job_Abort(self->unk_1c5f0);
}
}   // namespace ns_bnet_InternalBNet_State_TerminatingJobs

// @f4 0x1425fb5d0
namespace ns_bnet_InternalBNet_State_TerminatingUserProcessors {
extern "C" __declspec(dllimport) int64_t __cdecl _Xtime_get_ticks();
extern int64_t bnet_InternalBNet_State_TerminatingUserProcessors_data;

class Peer {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual bool IsReady();     // 0x28
};

struct Client {
    char pad0[0x1a950];
    Peer peer;
    char pad1[0x1b260 - 0x1a950 - sizeof(Peer)];
    int state;
    char pad2[0x1c7c8 - 0x1b264];
    int64_t deadline;
};

void bnet_Network_Pump(Client* c);
void bnet_InternalBNet_LogTermination(Client* c);

void bnet_InternalBNet_State_TerminatingUserProcessors(Client* self) {
    bnet_Network_Pump(self);
    if (self->peer.IsReady()) {
        bnet_InternalBNet_LogTermination(self);
        self->state = 2;
        self->deadline = _Xtime_get_ticks() + bnet_InternalBNet_State_TerminatingUserProcessors_data * 10000;
    }
}
}   // namespace ns_bnet_InternalBNet_State_TerminatingUserProcessors

// @f4 0x1425fb630
namespace ns_bnet_InternalBNet_Terminate {
struct State { unsigned char unknown[0x910]; unsigned active; };
struct Owner { unsigned char unknown[0x1a950]; State state; };
void bnet_Job_Abort(State*);

void bnet_InternalBNet_Terminate(Owner* self)
{
    self->state.active = 1;
    bnet_Job_Abort(&self->state);
}
}   // namespace ns_bnet_InternalBNet_Terminate
