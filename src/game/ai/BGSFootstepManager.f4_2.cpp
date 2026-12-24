// Functions of game/ai/BGSFootstepManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140e8f250
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSFootstepManager_ctor {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140e8f250
extern char BSTEventSink_MainStatus_StageEvent_vftable;
extern char BGSFootstepManager_vftable;
extern void* BSTSingletonSDMBase_pinstanceS_288;
void MainStatus_RegisterForStageEvents(void* self);

struct PublicAllocator : public BSTArrayHeapAllocator
{
    PublicAllocator() {}
    ~PublicAllocator() {}
};
struct PublicArrayBase : public BSTArrayBase
{
    PublicArrayBase() {}
    ~PublicArrayBase() {}
};
struct EventArray
{
    PublicAllocator allocator;
    PublicArrayBase base;
};
struct PublicSpinLock : public BSSpinLock
{
    PublicSpinLock() { owningThread = 0; lockCount = 0; }
};
struct EventSource
{
    PublicSpinLock mLock;
    EventArray pSinksA;
    EventArray pPendingRegistersA;
    EventArray pPendingUnregistersA;
    uint8_t cNotifying;
    uint8_t pad[7];

    __forceinline EventSource()
        : mLock(), pSinksA(), pPendingRegistersA(), pPendingUnregistersA()
    {
        *(void**)((char*)this - 8) = &BSTEventSink_MainStatus_StageEvent_vftable;
        cNotifying = 0;
    }
};
struct Sink
{
    void* vptr;
    Sink() {}
};
struct Singleton
{
    void* ptr;
    Singleton()
    {
        void* p = this;
        if (p)
            BSTSingletonSDMBase_pinstanceS_288 = (char*)p - 0x60;
        else
            BSTSingletonSDMBase_pinstanceS_288 = 0;
    }
};
class BGSFootstepManager : public Sink, public EventSource, public Singleton
{
public:
    BGSFootstepManager();
};

BGSFootstepManager::BGSFootstepManager()
{
    *(void**)this = &BGSFootstepManager_vftable;
    MainStatus_RegisterForStageEvents(this);
}
}   // namespace ns_BGSFootstepManager_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
