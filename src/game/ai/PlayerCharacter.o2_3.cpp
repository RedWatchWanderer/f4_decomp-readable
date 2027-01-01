// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint2.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSScrapArray.h"
#include <string.h>
#include <xmmintrin.h>
#include "shared/HashMap.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/RemovedEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/SourceStruct.h"
#include "shared/TableEntry.h"
#include "NiPointer.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "Setting.h"
#include "types/BGSQuestObjective.h"
#include "types/EaseOutInterpolator.h"
#include "types/StolenItemValueStruct.h"
#include "types/BGSInstancedQuestObjective.h"
#include "types/hkbFootIkDriver.h"
#include "layout/BSPointerHandle_Actor.h"
#include "layout/PlayerCharacter.h"
#include "layout/hkRefPtr_hkbFootIkDriver.h"

// @f4 0x140eee710  bscore/bstevent.h:131
namespace ns_BSTEventSource_DaysJailed_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_DaysJailed_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_DaysJailed_Event_RegisterSink(BSTEventSource_DaysJailed_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_DaysJailed_Event_RegisterSink

// @f4 0x140eee8c0  bscore/bstevent.h:131
namespace ns_BSTEventSource_FatmanDeaths_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_FatmanDeaths_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_FatmanDeaths_Event_RegisterSink(BSTEventSource_FatmanDeaths_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_FatmanDeaths_Event_RegisterSink

// @f4 0x140eeea70  bscore/bstevent.h:131
namespace ns_BSTEventSource_FinePaid_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_FinePaid_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_FinePaid_Event_RegisterSink(BSTEventSource_FinePaid_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_FinePaid_Event_RegisterSink

// @f4 0x140eeec20  bscore/bstevent.h:131
namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_FirstThirdPersonSwitch_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_FirstThirdPersonSwitch_Event_RegisterSink(BSTEventSource_FirstThirdPersonSwitch_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_RegisterSink

// @f4 0x140eeedd0  bscore/bstevent.h:131
namespace ns_BSTEventSource_FusionCoreConsumed_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_FusionCoreConsumed_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_FusionCoreConsumed_Event_RegisterSink(BSTEventSource_FusionCoreConsumed_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_FusionCoreConsumed_Event_RegisterSink

// @f4 0x140eeef80  bscore/bstevent.h:131
namespace ns_BSTEventSource_FusionCoreEjected_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_FusionCoreEjected_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_FusionCoreEjected_Event_RegisterSink(BSTEventSource_FusionCoreEjected_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_FusionCoreEjected_Event_RegisterSink

// @f4 0x140eef130  bscore/bstevent.h:131
namespace ns_BSTEventSource_HolotapeStateChanged_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_HolotapeStateChanged_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_HolotapeStateChanged_Event_RegisterSink(BSTEventSource_HolotapeStateChanged_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_HolotapeStateChanged_Event_RegisterSink

// @f4 0x140eef2e0  bscore/bstevent.h:131
namespace ns_BSTEventSource_InvestmentMade_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_InvestmentMade_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_InvestmentMade_Event_RegisterSink(BSTEventSource_InvestmentMade_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_InvestmentMade_Event_RegisterSink

// @f4 0x140eef490  bscore/bstevent.h:131
namespace ns_BSTEventSource_ItemCrafted_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_ItemCrafted_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ItemCrafted_Event_RegisterSink(BSTEventSource_ItemCrafted_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_ItemCrafted_Event_RegisterSink

// @f4 0x140eef640  bscore/bstevent.h:131
namespace ns_BSTEventSource_ItemPickpocketed_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_ItemPickpocketed_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ItemPickpocketed_Event_RegisterSink(BSTEventSource_ItemPickpocketed_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_ItemPickpocketed_Event_RegisterSink

// @f4 0x140eef7f0  bscore/bstevent.h:131
namespace ns_BSTEventSource_ItemSteal_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_ItemSteal_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ItemSteal_Event_RegisterSink(BSTEventSource_ItemSteal_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_ItemSteal_Event_RegisterSink

// @f4 0x140eef9a0  bscore/bstevent.h:131
namespace ns_BSTEventSource_JailEscape_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_JailEscape_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_JailEscape_Event_RegisterSink(BSTEventSource_JailEscape_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_JailEscape_Event_RegisterSink

// @f4 0x140eefb50  bscore/bstevent.h:131
namespace ns_BSTEventSource_Jailing_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_Jailing_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_Jailing_Event_RegisterSink(BSTEventSource_Jailing_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_Jailing_Event_RegisterSink

// @f4 0x140eefd00  bscore/bstevent.h:131
namespace ns_BSTEventSource_JunkItemFound_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_JunkItemFound_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_JunkItemFound_Event_RegisterSink(BSTEventSource_JunkItemFound_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_JunkItemFound_Event_RegisterSink

// @f4 0x140eefeb0  bscore/bstevent.h:131
namespace ns_BSTEventSource_LevelIncrease_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_LevelIncrease_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_LevelIncrease_Event_RegisterSink(BSTEventSource_LevelIncrease_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_LevelIncrease_Event_RegisterSink

// @f4 0x140ef0060  bscore/bstevent.h:131
namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_LocationMarkerArrayUpdate_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_LocationMarkerArrayUpdate_Event_RegisterSink(BSTEventSource_LocationMarkerArrayUpdate_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_RegisterSink

// @f4 0x140ef0210  bscore/bstevent.h:131
namespace ns_BSTEventSource_MineDisarmed_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_MineDisarmed_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_MineDisarmed_Event_RegisterSink(BSTEventSource_MineDisarmed_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_MineDisarmed_Event_RegisterSink

// @f4 0x140ef03c0  bscore/bstevent.h:131
namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_MysteriousStrangerVisits_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_MysteriousStrangerVisits_Event_RegisterSink(BSTEventSource_MysteriousStrangerVisits_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_RegisterSink

// @f4 0x140ef0570  bscore/bstevent.h:131
namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_PlayerActiveEffectChanged_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_PlayerActiveEffectChanged_Event_RegisterSink(BSTEventSource_PlayerActiveEffectChanged_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_RegisterSink

// @f4 0x140ef0720  bscore/bstevent.h:131
namespace ns_BSTEventSource_PlayerAddicted_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_PlayerAddicted_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_PlayerAddicted_Event_RegisterSink(BSTEventSource_PlayerAddicted_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerAddicted_Event_RegisterSink

// @f4 0x140ef08d0  bscore/bstevent.h:131
namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_PlayerCharacterQuestEvent_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_PlayerCharacterQuestEvent_Event_RegisterSink(BSTEventSource_PlayerCharacterQuestEvent_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_RegisterSink

// @f4 0x140ef0a80  bscore/bstevent.h:131
namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_PlayerDifficultySettingChanged_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_PlayerDifficultySettingChanged_Event_RegisterSink(BSTEventSource_PlayerDifficultySettingChanged_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_RegisterSink

// @f4 0x140ef0c30  bscore/bstevent.h:131
namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_PlayerInDialogueChanged_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_PlayerInDialogueChanged_Event_RegisterSink(BSTEventSource_PlayerInDialogueChanged_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_RegisterSink

// @f4 0x140ef0de0  bscore/bstevent.h:131
namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_PlayerLifeStateChanged_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_PlayerLifeStateChanged_Event_RegisterSink(BSTEventSource_PlayerLifeStateChanged_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_RegisterSink

// @f4 0x140ef0f90  bscore/bstevent.h:131
namespace ns_BSTEventSource_PoisonedWeapon_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_PoisonedWeapon_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_PoisonedWeapon_Event_RegisterSink(BSTEventSource_PoisonedWeapon_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_PoisonedWeapon_Event_RegisterSink

// @f4 0x140ef1140  bscore/bstevent.h:131
namespace ns_BSTEventSource_RelationshipChange_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_RelationshipChange_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RelationshipChange_Event_RegisterSink(BSTEventSource_RelationshipChange_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_RelationshipChange_Event_RegisterSink

// @f4 0x140ef12f0  bscore/bstevent.h:131
namespace ns_BSTEventSource_RicochetHit_Event_RegisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_RicochetHit_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_RicochetHit_Event_RegisterSink(BSTEventSource_RicochetHit_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    uint32_t index = source->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingUnregistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_RicochetHit_Event_RegisterSink

// @f4 0x140ef14a0  bscore/bstevent.h:131
namespace ns_BSTEventSource_SandmanKill_Event_RegisterSink {
// One registration list: an allocator, a size and the item block itself.
struct PointerArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    __forceinline uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(allocator.data)[i] == item)
                index = i;
        }
        return index;
    }

    __forceinline void PushBack(void* item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF)
            new (&static_cast<void**>(allocator.data)[index]) void*(item);
    }

    __forceinline void AddUnique(void* item)
    {
        if (Find(item) == 0xFFFFFFFF)
            PushBack(item);
    }

    __forceinline void RemoveAt(uint32_t index)
    {
        uint32_t size = base.size;
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
        --base.size;
    }
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

// The three item lists guarded by one lock; useActive picks which of the first two is live.
struct BSTEventSource_SandmanKill_Event
{
    BSSpinLock mLock;
    PointerArray pSinksA;
    PointerArray pPendingRegistersA;
    PointerArray pPendingUnregistersA;
    uint8_t cNotifying;
};

// Files the item into the live list and takes it out of the pending list.
void BSTEventSource_SandmanKill_Event_RegisterSink(BSTEventSource_SandmanKill_Event* lists, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&lists->mLock, 0);
    if (lists->cNotifying > 0)
        lists->pPendingRegistersA.AddUnique(pSink);
    else
        lists->pSinksA.AddUnique(pSink);
    uint32_t index = lists->pPendingUnregistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        lists->pPendingUnregistersA.RemoveAt(index);
    lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_SandmanKill_Event_RegisterSink

// @f4 0x140ef1650  bscore/bstevent.h:131
namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingRegistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingRegistersA.Push(pSink);
        }
    } else {
        if (pSinksA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pSinksA.Push(pSink);
        }
    }

    uint32_t unregIdx = pPendingUnregistersA.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingUnregistersA.RemoveFast(unregIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_RegisterSink

// @f4 0x140ef1800  bscore/bstevent.h:131
namespace ns_BSTEventSource_TerminalHacked_Event_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_TerminalHacked_Event
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_TerminalHacked_Event_RegisterSink(BSTEventSource_TerminalHacked_Event* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_TerminalHacked_Event_RegisterSink

// @f4 0x140ef19b0  bscore/bstevent.h:131
namespace ns_BSTEventSource_TravelMarkerStateChange_Event_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_TravelMarkerStateChange_Event
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_TravelMarkerStateChange_Event_RegisterSink(BSTEventSource_TravelMarkerStateChange_Event* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_TravelMarkerStateChange_Event_RegisterSink

// @f4 0x140ef1b60  bscore/bstevent.h:131
namespace ns_BSTEventSource_WeaponAttack_Event_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_WeaponAttack_Event
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_WeaponAttack_Event_RegisterSink(BSTEventSource_WeaponAttack_Event* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_WeaponAttack_Event_RegisterSink

// @f4 0x140ef1d10  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerAutoAimActorEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct BSTEventSource_BSTValueRequestEvent_PlayerAutoAimActorEvent
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSTValueRequestEvent_PlayerAutoAimActorEvent_RegisterSink(BSTEventSource_BSTValueRequestEvent_PlayerAutoAimActorEvent* lists, void* pSink)
{
	if (!pSink)
		return;
	BSSpinLock_Lock(&lists->mLock, 0);
	if (lists->cNotifying > 0)
		lists->pPendingRegistersA.AddUnique(pSink);
	else
		lists->pSinksA.AddUnique(pSink);
	uint32_t index = lists->pPendingUnregistersA.Find(pSink);
	if (index != 0xFFFFFFFF)
		lists->pPendingUnregistersA.RemoveAt(index);
	lists->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerAutoAimActorEvent_RegisterSink

// @f4 0x140ef1ec0  bscore/bstevent.h:131
namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingRegistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingRegistersA.Push(pSink);
        }
    } else {
        if (pSinksA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pSinksA.Push(pSink);
        }
    }

    uint32_t unregIdx = pPendingUnregistersA.Find(pSink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingUnregistersA.RemoveFast(unregIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent_RegisterSink

// @f4 0x140ef2070  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_SayOnceTimeStampStruct {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_SayOnceTimeStampStruct();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_SayOnceTimeStampStruct() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_SayOnceTimeStampStruct

// @f4 0x140ef2180  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_QuestTargetArray {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESQuest_QuestTargetArray_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_QuestTargetArray();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_QuestTargetArray() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_TESQuest_QuestTargetArray_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_QuestTargetArray

// @f4 0x140ef2290  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_CrimeGoldStruct {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct
{
    unsigned __int64 Key;
    void* value;
    void* value2;
    BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* pNext;
};

struct Table_BSTScatterTableBase_Rehash_CrimeGoldStruct
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* entries;
};

void BSTScatterTableKernel_SetAt_TESFaction_CrimeGoldStruct_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_CrimeGoldStruct* table, BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* entries, unsigned int hash, BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* source);

void BSTScatterTableBase_Rehash_CrimeGoldStruct(Table_BSTScatterTableBase_Rehash_CrimeGoldStruct* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* entries = (BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_TESFaction_CrimeGoldStruct_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CrimeGoldStruct

// @f4 0x140ef23a0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_FriendshipFactionsStruct {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESFaction_FriendshipFactionsStruct_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_FriendshipFactionsStruct();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_FriendshipFactionsStruct() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_TESFaction_FriendshipFactionsStruct_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_FriendshipFactionsStruct

// @f4 0x140ef24b0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_StolenItemValueStruct {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_TESFaction_StolenItemValueStruct_BSTScatterTableHeapAllocator(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_StolenItemValueStruct();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_StolenItemValueStruct() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_TESFaction_StolenItemValueStruct_BSTScatterTableHeapAllocator(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_StolenItemValueStruct

// @f4 0x140ef25c0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_PlayerCharacter {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};


// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_PlayerCharacter_3(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_PlayerCharacter();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_PlayerCharacter() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* poldTable = entries;
    uint32_t uinewsize = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(uinewsize) * sizeof(ScatterEntry),
            0,
            false));
    capacity = uinewsize;
    freeCount = uinewsize;
    entries = newEntries;
    lastFree = uinewsize;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = uinewsize; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (poldTable) {
        ScatterEntry* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->key, 0);
                BSTScatterTableKernel_SetAt_PlayerCharacter_3(this, entries, hash, pentry);
            }
            ++pentry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PlayerCharacter

// @f4 0x140ef26d0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_PlayerCharacter_2 {
// src: RTTI / vtable layout of the engine's hash table; grows the bucket
// array and rehashes the occupied entries into it.
struct HashBucket {
    uint32_t     hash;      // 0x00
    uint32_t     index;     // 0x04
    uint64_t     key;       // 0x08
    HashBucket*  chain;     // 0x10
};

class BSTScatterTableBase {
public:
    uint32_t     field00;     // 0x00
    uint32_t     uiSize;    // 0x04
    uint32_t     uiFree;       // 0x08
    uint32_t     uiLastFree;   // 0x0c
    uint64_t     pTerminator;     // 0x10
    void*        pThreadScrapHeap;   // 0x18
    HashBucket*  pTable;     // 0x20
};

void* ScrapHeap_Allocate(void* allocator, size_t bytes, uint32_t itemSize);
void  BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t hash, uint32_t flags);
void  BSTScatterTableKernel_SetAt_PlayerCharacter_4(BSTScatterTableBase* table, HashBucket* buckets, uint32_t slot, HashBucket* node);
void  ScrapHeap_Deallocate(void* allocator, void* block);

void BSTScatterTableBase_Rehash_PlayerCharacter_2(BSTScatterTableBase* table)
{
    uint32_t uioldsize = table->uiSize;
    HashBucket* poldTable = table->pTable;
    uint32_t newCapacity = uioldsize ? uioldsize * 2 : 8;

    void* block = ScrapHeap_Allocate(table->pThreadScrapHeap, newCapacity * sizeof(HashBucket), 0x10);
    table->uiSize = newCapacity;
    table->uiFree = newCapacity;
    table->pTable = (HashBucket*)block;
    table->uiLastFree = newCapacity;

    if (block) {
        if (newCapacity) {
            char* slot = (char*)block + 0x10;
            do {
                *(uint64_t*)slot = 0;
                slot += sizeof(HashBucket);
            } while (--newCapacity);
        }
    }

    if (poldTable) {
        HashBucket* pentry = poldTable;
        while (uioldsize--) {
            if (pentry->chain) {
                uint32_t bucket;
                BSCRC32_GenerateCRC_2(&bucket, pentry->hash, 0);
                BSTScatterTableKernel_SetAt_PlayerCharacter_4(table, table->pTable, bucket, pentry);
            }
            pentry = (HashBucket*)((char*)pentry + sizeof(HashBucket));
        }
        ScrapHeap_Deallocate(table->pThreadScrapHeap, poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_PlayerCharacter_2

// @f4 0x140ef27e0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Remove {
typedef void* ArrayElement;

void BSTArrayBase_MoveItems(uint32_t* size, ArrayElement* entries, uint32_t destination,
                   uint32_t source, uint32_t length, uint32_t elementSize);

struct BSTArray_MagicItem_ptr_BSTSmallArrayHeapAllocator_32
{
    uint32_t capacityAndFlags;
    union
    {
        ArrayElement entriesInline[4];
        ArrayElement* entriesHeap;
    };
    uint32_t iSize;

    ArrayElement* Entries()
    {
        const uint32_t inlineStorage = 0x80000000u;
        return capacityAndFlags & inlineStorage ? entriesInline : entriesHeap;
    }

    void BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Remove(uint32_t first, uint32_t count);
};

void BSTArray_MagicItem_ptr_BSTSmallArrayHeapAllocator_32::BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == iSize)
    {
        if (Entries())
            iSize = 0;
    }
    else
    {
        const uint32_t tailLength = iSize - aiIndex - aiHowMany;
        BSTArrayBase_MoveItems(&iSize, Entries(), aiIndex, aiIndex + aiHowMany,
                     tailLength, sizeof(ArrayElement));
        iSize -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_Remove

// @f4 0x140ef2860  bscore/BSTArray.inl:1040
namespace ns_BSTArray_Remove_float {
void BSTArray_Remove_float(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_Remove_float

// @f4 0x140ef28c0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Remove {
extern "C" long _InterlockedDecrement(long volatile* value);



class NiLight : public NiRefObject {};
template <class K, class V>
struct BSTTuple {
    K first;
    V second;
};
typedef BSTTuple<NiPointer<NiLight>, bool> LightEntry;
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<LightEntry, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x140ef28c0
void BSTArray<LightEntry, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef LightEntry Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_Remove

// @f4 0x140ef29b0  bscore/BSTArray.inl:1040
namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_Remove {
struct FixedString
{
    const char* pData;
    ~FixedString() throw();
};

void BSFixedString_dtor(FixedString* string) throw();

inline FixedString::~FixedString() throw()
{
    BSFixedString_dtor(this);
}

struct NamedRecord
{
    FixedString name;
    FixedString label;
    void* payload;
    uint32_t flags;
    uint32_t type;
};

void BSTArrayBase_MoveItems(uint32_t* size, NamedRecord* data, uint32_t destination,
                   uint32_t source, uint32_t count, uint32_t elementSize);

inline void DestroyRecords(NamedRecord* first, uint32_t count)
{
    if (count)
    {
        size_t remaining = count;
        do
        {
            first->~NamedRecord();
            ++first;
        } while (--remaining);
    }
}

struct NamedRecordArray
{
    void* allocator;
    NamedRecord* data;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t size;

    void Clear()
    {
        NamedRecord* first = data;
        if (first)
        {
            DestroyRecords(first, size);
            size = 0;
        }
    }

    void BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_Remove(uint32_t first, uint32_t count);
};

void NamedRecordArray::BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_Remove(uint32_t aiIndex, uint32_t aiHowMany)
{
    if (aiHowMany == size)
    {
        Clear();
    }
    else
    {
        DestroyRecords(data + aiIndex, aiHowMany);
        BSTArrayBase_MoveItems(&size, data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(NamedRecord));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_Remove

// @f4 0x140ef2a90  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_SayOnceTimeStampStruct {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_unsigned_int_SayOnceTimeStampStruct_ConditionalRemoveAt_AlwaysMatchFunctor(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_SayOnceTimeStampStruct(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_unsigned_int_SayOnceTimeStampStruct_ConditionalRemoveAt_AlwaysMatchFunctor(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_SayOnceTimeStampStruct

// @f4 0x140ef2ae0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_QuestTargetArray {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* pTable;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_TESQuest_ptr_QuestTargetArray_ptr_ConditionalRemoveAt_AlwaysMatchFunctor(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_QuestTargetArray(UnkOwner* owner, uint64_t* aKey)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableKernel_TESQuest_ptr_QuestTargetArray_ptr_ConditionalRemoveAt_AlwaysMatchFunctor(table, table->pTable, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_QuestTargetArray

// @f4 0x140ef2b30  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_TESObjectREFR_VatsEffectTarget {
// Computes the CRC32 of a 32-bit key (BSCRC32<uint32_t>).
void BSCRC32_GenerateCRC_2(uint32_t& result, uint32_t key, uint32_t seed);

struct ScatterTable;

// Policy object handed to the erase; it carries no state.
struct EntryEraser
{
};

// Unlinks the entry with this key from the table's entries; true if one was found.
bool BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_VatsEffectTarget(ScatterTable* table, void* entries, uint32_t hash, const uint32_t& key, const EntryEraser& eraser);

// A BSTScatterTable keyed by uint32_t: its entry array sits at +0x20.
struct ScatterTable
{
    bool Erase(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(hash, key, 0);
        EntryEraser eraser;
        return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_VatsEffectTarget(this, entries, hash, key, eraser);
    }

    char unknown[0x20];
    void* entries;  // 20
};

struct KeyedTableOwner
{
    bool BSTHashMapBase_Remove_TESObjectREFR_VatsEffectTarget(const uint32_t& key);

    void* vtable;        // 00
    ScatterTable table;  // 08
};

// Removes a key from the owner's table.
bool KeyedTableOwner::BSTHashMapBase_Remove_TESObjectREFR_VatsEffectTarget(const uint32_t& aKey)
{
    return table.Erase(aKey);
}
}   // namespace ns_BSTHashMapBase_Remove_TESObjectREFR_VatsEffectTarget

// @f4 0x140ef2b80  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_VatsEffectTarget_BSTDefaultScrapScatterTable {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_VatsEffectTarget_BSTScatterTableScrapAllocator(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_VatsEffectTarget_BSTDefaultScrapScatterTable(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_VatsEffectTarget_BSTScatterTableScrapAllocator(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_VatsEffectTarget_BSTDefaultScrapScatterTable

// @f4 0x140ef2bd0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_SayOnceTimeStampStruct {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_unsigned_int_SayOnceTimeStampStruct_ConditionalRemoveAt_AlwaysMatchFunctor(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_SayOnceTimeStampStruct(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_unsigned_int_SayOnceTimeStampStruct_ConditionalRemoveAt_AlwaysMatchFunctor(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_SayOnceTimeStampStruct

// @f4 0x140ef2bf0  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_QuestTargetArray {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_TESQuest_ptr_QuestTargetArray_ptr_ConditionalRemoveAt_AlwaysMatchFunctor(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_QuestTargetArray(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_TESQuest_ptr_QuestTargetArray_ptr_ConditionalRemoveAt_AlwaysMatchFunctor(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_QuestTargetArray

// @f4 0x140ef2c10  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_TESObjectREFR_VatsEffectTarget {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_VatsEffectTarget(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_TESObjectREFR_VatsEffectTarget(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_VatsEffectTarget(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_TESObjectREFR_VatsEffectTarget

// @f4 0x140ef2c30  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_VatsEffectTarget_BSTScatterTableScrapAllocator {
struct ScatterTable64;
struct ScatterTableEntry64;

bool BSTScatterTableKernel_ConditionalRemoveAt_VatsEffectTarget_BSTScatterTableScrapAllocator(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool BSTScatterTableKernel_Remove_VatsEffectTarget_BSTScatterTableScrapAllocator(ScatterTable64* table, ScatterTableEntry64* apTable, uint32_t auiHashValue, const uint64_t* aKey)
{
    RemovedEntry functor;
    return BSTScatterTableKernel_ConditionalRemoveAt_VatsEffectTarget_BSTScatterTableScrapAllocator(table, apTable, auiHashValue, aKey, &functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_VatsEffectTarget_BSTScatterTableScrapAllocator

// @f4 0x140ef2c50  gamebryo/corelibs/nimain/nitmapbase.inl:130
// src: New Vegas Hash-map clear / remove all entries reference.
struct MapEntry
{
    MapEntry* m_pkNext;
};
struct PointerMap
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void ClearValue(MapEntry*);
    virtual void vf14();
    virtual void DeleteItem(MapEntry*);

    unsigned int m_uiHashSize;
    MapEntry** m_ppkHashTable;
    int m_kAllocator;

    void __thiscall NiTMapBase_RemoveAll_uchar();
};
void __thiscall PointerMap::NiTMapBase_RemoveAll_uchar()
{
    unsigned int i;

    for (i = 0; i < this->m_uiHashSize; ++i)
    {
        while (this->m_ppkHashTable[i] != 0)
        {
            MapEntry* pkSave = this->m_ppkHashTable[i];
            this->m_ppkHashTable[i] = this->m_ppkHashTable[i]->m_pkNext;
            this->ClearValue(pkSave);
            this->DeleteItem(pkSave);
        }
    }

    this->m_kAllocator = 0;
}

// @f4 0x140ef2d00  bscore/BSTArray.inl:1076
namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_RemoveAt {
class MagicItem;

// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? localData : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : pCurrent(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator() {}

    T* pCurrent;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.pCurrent - static_cast<T*>(this->GetData())); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140ef2d00
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->GetData()) + index);
}

template BSTArrayIterator<MagicItem*> BSTArray<MagicItem*, BSTSmallArrayHeapAllocator<32 > >::RemoveAt(BSTArrayIterator<MagicItem*>);
}   // namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_RemoveAt

// @f4 0x140ef2d80  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_RemoveAt {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
struct BGSBehaviorRootData
{
    uint64_t IdleManagerRootToUse_pData;
    uint64_t BehaviorRootFilename_pData;
    uint64_t Identifier_ulIdentifier;
    uint64_t unk18;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : pCurrent(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator() {}

    T* pCurrent;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.pCurrent - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140ef2d80
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BGSBehaviorRootData> BSTArray<BGSBehaviorRootData, BSScrapArrayAllocator>::RemoveAt(BSTArrayIterator<BGSBehaviorRootData>);
}   // namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_RemoveAt

// @f4 0x140ef2df0  bscore/BSTArray.inl:1076
namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_RemoveAt {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class BGSInstancedQuestObjective
{
    uint64_t pObjective;
    uint64_t unk08;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : pCurrent(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : pCurrent(other.pCurrent) {}
    ~BSTArrayIterator() {}

    T* pCurrent;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.pCurrent - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x140ef2df0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> aWhere)
{
    uint32_t index = IndexOf(aWhere);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BGSInstancedQuestObjective> BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BGSInstancedQuestObjective>);
}   // namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_RemoveAt

// @f4 0x140ef2e90  bscore/bsthashmap.h:410
namespace ns_BSTHashMapBase_RemoveAt_SayOnceTimeStampStruct {
void BSTScatterTableBase_RemoveAtImpl_SayOnceTimeStampStruct(void*, void*);

void* BSTHashMapBase_RemoveAt_SayOnceTimeStampStruct(void* apArg1, void* apArg2)
{
    BSTScatterTableBase_RemoveAtImpl_SayOnceTimeStampStruct(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 8), apArg2);
    return apArg2;
}
}   // namespace ns_BSTHashMapBase_RemoveAt_SayOnceTimeStampStruct

// @f4 0x140ef2eb0  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_SayOnceTimeStampStruct {
namespace
{
struct SayOnceTimeStampStruct
{
    unsigned int uiDate;
    float fHour;
};

struct ScatterEntry
{
    unsigned int Key;
    SayOnceTimeStampStruct Value;
    char padding[4];
    ScatterEntry* pNext;
};

struct ScatterIterator
{
    ScatterEntry* pCurr;
    ScatterEntry* pEnd;
};

struct ScatterTable
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;
    char gap18;
    ScatterEntry* pTable;
};
}

extern "C" void BSCRC32_GenerateCRC_2(unsigned int& crc, unsigned int key, unsigned int mode);

__forceinline bool IsFreeSlot(const ScatterEntry* entry, const ScatterEntry* end)
{
    return entry < end && entry->pNext == nullptr;
}

ScatterIterator* BSTScatterTableBase_RemoveAtImpl_SayOnceTimeStampStruct(ScatterTable* self, ScatterIterator* result, const ScatterIterator* aWhere)
{
    ScatterEntry* pCurr = aWhere->pCurr;
    if (pCurr != nullptr)
    {
        ScatterEntry* pfree = pCurr->pNext;
        if (pfree != nullptr)
        {
            if (pfree == self->pTerminator)
            {
                unsigned int crc;
                BSCRC32_GenerateCRC_2(crc, pCurr->Key, 0);
                ScatterEntry* bucket = &self->pTable[crc & (self->uiSize - 1)];
                if (bucket != pCurr)
                {
                    ScatterEntry* entry = bucket;
                    ScatterEntry** link = &bucket->pNext;
                    if (entry->pNext != pCurr)
                    {
                        do
                        {
                            entry = *link;
                            link = &entry->pNext;
                        } while (*link != pCurr);
                    }
                    entry->pNext = self->pTerminator;
                }
                pfree = pCurr;
                ++pCurr;
            }
            else
            {
                pCurr->Key = pfree->Key;
                pCurr->Value = pfree->Value;
                pCurr->pNext = pfree->pNext;
                if (pfree < pCurr)
                    ++pCurr;
            }
            pfree->pNext = nullptr;
            ++self->uiFree;
        }

        while (IsFreeSlot(pCurr, aWhere->pEnd))
            ++pCurr;
    }
    ScatterEntry* pEnd = aWhere->pEnd;
    result->pCurr = pCurr;
    result->pEnd = pEnd;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_SayOnceTimeStampStruct

// @f4 0x140ef2fb0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BobbleheadCollected {
void BSTArray_RemoveFast_BobbleheadCollected(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BobbleheadCollected

// @f4 0x140ef3010  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140ef3070  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140ef30d0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140ef3130  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_CriticalHitEvent {
void BSTArray_RemoveFast_CriticalHitEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_CriticalHitEvent

// @f4 0x140ef3190  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_CustomMarkerUpdate {
void BSTArray_RemoveFast_CustomMarkerUpdate(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_CustomMarkerUpdate

// @f4 0x140ef31f0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140ef3250  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_FatmanDeaths {
void BSTArray_RemoveFast_FatmanDeaths(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_FatmanDeaths

// @f4 0x140ef32b0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140ef3310  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_FirstThirdPersonSwitch {
void BSTArray_RemoveFast_FirstThirdPersonSwitch(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_FirstThirdPersonSwitch

// @f4 0x140ef3370  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_FusionCoreConsumed {
void BSTArray_RemoveFast_FusionCoreConsumed(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_FusionCoreConsumed

// @f4 0x140ef33d0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_FusionCoreEjected {
void BSTArray_RemoveFast_FusionCoreEjected(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_FusionCoreEjected

// @f4 0x140ef3430  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_HolotapeStateChanged {
void BSTArray_RemoveFast_HolotapeStateChanged(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_HolotapeStateChanged

// @f4 0x140ef3490  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_InvestmentMade {
void BSTArray_RemoveFast_InvestmentMade(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_InvestmentMade

// @f4 0x140ef34f0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140ef3550  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_ItemPickpocketed {
void BSTArray_RemoveFast_ItemPickpocketed(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_ItemPickpocketed

// @f4 0x140ef35b0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140ef3610  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140ef3670  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140ef36d0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_JunkItemFound {
void BSTArray_RemoveFast_JunkItemFound(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_JunkItemFound

// @f4 0x140ef3730  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_LevelIncrease {
void BSTArray_RemoveFast_LevelIncrease(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_LevelIncrease

// @f4 0x140ef3790  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_LocationMarkerArrayUpdate {
void BSTArray_RemoveFast_LocationMarkerArrayUpdate(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_LocationMarkerArrayUpdate

// @f4 0x140ef37f0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_MineDisarmed {
void BSTArray_RemoveFast_MineDisarmed(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_MineDisarmed

// @f4 0x140ef3850  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_MysteriousStrangerVisits {
void BSTArray_RemoveFast_MysteriousStrangerVisits(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_MysteriousStrangerVisits

// @f4 0x140ef38b0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PlayerActiveEffectChanged {
void BSTArray_RemoveFast_PlayerActiveEffectChanged(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PlayerActiveEffectChanged

// @f4 0x140ef3910  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PlayerAddicted {
void BSTArray_RemoveFast_PlayerAddicted(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PlayerAddicted

// @f4 0x140ef3970  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PlayerCharacterQuestEvent {
void BSTArray_RemoveFast_PlayerCharacterQuestEvent(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PlayerCharacterQuestEvent

// @f4 0x140ef39d0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PlayerDifficultySettingChanged {
void BSTArray_RemoveFast_PlayerDifficultySettingChanged(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PlayerDifficultySettingChanged

// @f4 0x140ef3a30  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PlayerInDialogueChanged {
void BSTArray_RemoveFast_PlayerInDialogueChanged(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PlayerInDialogueChanged

// @f4 0x140ef3a90  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PlayerLifeStateChanged {
void BSTArray_RemoveFast_PlayerLifeStateChanged(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PlayerLifeStateChanged

// @f4 0x140ef3af0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_PoisonedWeapon {
void BSTArray_RemoveFast_PoisonedWeapon(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_PoisonedWeapon

// @f4 0x140ef3b50  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_RelationshipChange {
void BSTArray_RemoveFast_RelationshipChange(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_RelationshipChange

// @f4 0x140ef3bb0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140ef3c10  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140ef3c70  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_SpeechChallengeSucceeded {
void BSTArray_RemoveFast_SpeechChallengeSucceeded(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_SpeechChallengeSucceeded

// @f4 0x140ef3cd0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_TerminalHacked {
void BSTArray_RemoveFast_TerminalHacked(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_TerminalHacked

// @f4 0x140ef3d30  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_TravelMarkerStateChange {
void BSTArray_RemoveFast_TravelMarkerStateChange(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_TravelMarkerStateChange

// @f4 0x140ef3d90  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_WeaponAttack {
void BSTArray_RemoveFast_WeaponAttack(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - aiIndex - aiHowMany;
    const uint32_t moved = remaining < aiHowMany ? remaining : aiHowMany;
    array->elements.MoveItems(array->allocator.data, aiIndex, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_WeaponAttack

// @f4 0x140ef3df0  bscore/BSTArray.inl:1121
namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_RemoveFast_BSTArrayIterator {
class MagicItem;

template<unsigned Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned isLocal : 1;
    union {
        void* heap;
        unsigned char local[Bytes];
    };
    void* GetData() { return isLocal ? local : heap; }
};

template<class T> class BSTArrayIterator {
public:
    T* pCurrent;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            pCurrent = 0;
        else
            pCurrent = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : pCurrent(other.pCurrent) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.pCurrent - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<MagicItem*, BSTSmallArrayHeapAllocator<32> > MagicItemArray;
typedef BSTArrayIterator<MagicItem*> MagicItemIterator;

template<>
// src: PC_PDB_2019 0x140ef3df0
MagicItemIterator MagicItemArray::RemoveFast(MagicItemIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(MagicItem*));
    --size;
    return MagicItemIterator(*this, index);
}
}   // namespace ns_BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_RemoveFast_BSTArrayIterator

// @f4 0x140ef3eb0  bscore/BSTArray.inl:1146
struct SmallArray
{
    uint32_t flags;             // 0x00: bit 31 = elements live inline at 0x08
    uint32_t pad04;
    union
    {
        void* heapData;         // 0x08
        char inlineData[32];
    };
    BSTArrayBase base;          // 0x28

    void* Data() { return (flags & 0x80000000) ? inlineData : heapData; }

    void BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_RemoveFast(uint32_t index, uint32_t count);
};

void SmallArray::BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t size = base.size;
    uint32_t total = count;
    uint32_t remaining = size - index - count;
    if (remaining < count)
        count = remaining;
    uint32_t src = size - count;
    base.MoveItems(Data(), index, src, count, 8);
    base.size -= total;
}

// @f4 0x140ef3f10  bscore/BSTArray.inl:1121
namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_RemoveFast_BSTArrayIterator {
// addr: 0x140ef3f10
// src: reasoned from PC_PDB_2019 0x140ef3f10 (BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>::RemoveFast)
// Removes the item an iterator points at by swapping in the last one; returns an iterator to the same slot,
// or a null iterator when the array became empty.

// src: PC_PDB_2019 (BGSBehaviorRootData, 32 bytes, contents not needed here)
struct BGSBehaviorRootData
{
    uint8_t pad[32];
};

// src: PC_PDB_2019 (BSTArrayIterator<BGSBehaviorRootData>, one item pointer)
class BSTArrayIterator_BGSBehaviorRootData
{
public:
    BSTArrayIterator_BGSBehaviorRootData() : pCurrent(0) {}
    BSTArrayIterator_BGSBehaviorRootData(BGSBehaviorRootData* apItem) : pCurrent(apItem) {}
    BSTArrayIterator_BGSBehaviorRootData(const BSTArrayIterator_BGSBehaviorRootData& arOther) : pCurrent(arOther.pCurrent) {}

    BGSBehaviorRootData* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<BGSBehaviorRootData,BSScrapArrayAllocator>, reduced)
class Array
{
public:
    bool empty() const { return uiSize == 0; }

    unsigned int IndexOf(BSTArrayIterator_BGSBehaviorRootData aWhere)
    {
        return static_cast<unsigned int>(aWhere.pCurrent - pData);
    }

    BSTArrayIterator_BGSBehaviorRootData At(unsigned int auiIndex)
    {
        if (empty())
            return BSTArrayIterator_BGSBehaviorRootData();
        return BSTArrayIterator_BGSBehaviorRootData(pData + auiIndex);
    }

    void BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_RemoveFast_uint(unsigned int auiIndex, unsigned int auiHowMany);
    BSTArrayIterator_BGSBehaviorRootData BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_RemoveFast_BSTArrayIterator(BSTArrayIterator_BGSBehaviorRootData aWhere);

    void* pAllocator;                       // 00
    BGSBehaviorRootData* pData;   // 08
    uint32_t uiCapacity;                    // 10
    uint32_t uiPad;                         // 14
    uint32_t uiSize;                        // 18
};

BSTArrayIterator_BGSBehaviorRootData Array::BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_RemoveFast_BSTArrayIterator(BSTArrayIterator_BGSBehaviorRootData aWhere)
{
    unsigned int uiIndex = IndexOf(aWhere);
    BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_RemoveFast_uint(uiIndex, 1);
    return At(uiIndex);
}
}   // namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_RemoveFast_BSTArrayIterator

// @f4 0x140ef3f80  bscore/BSTArray.inl:1146
namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_RemoveFast_uint {
class BSFixedString {
public:
    ~BSFixedString();
    uint64_t pData;
};

struct BGSBehaviorRootData {
    BSFixedString IdleManagerRootToUse;
    BSFixedString BehaviorRootFilename;
    uint8_t unk10[0x10];
};

struct BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator {
    uint8_t unk00[8];
    BGSBehaviorRootData* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unk14;
    BSTArrayBase base;
};

void BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_RemoveFast_uint(BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator* arr, uint32_t aiIndex, uint32_t aiHowMany) {
    uint32_t rem = arr->base.size - aiIndex - aiHowMany;
    uint32_t moveCount = aiHowMany;
    if (rem < aiHowMany) {
        moveCount = rem;
    }
    BGSBehaviorRootData* it = arr->pBuffer + aiIndex;
    if (aiHowMany) {
        size_t i = aiHowMany;
        do {
            it->BehaviorRootFilename.~BSFixedString();
            it->IdleManagerRootToUse.~BSFixedString();
            ++it;
            --i;
        } while (i);
    }
    arr->base.MoveItems(arr->pBuffer, aiIndex, arr->base.size - moveCount, moveCount, sizeof(BGSBehaviorRootData));
    arr->base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_BGSBehaviorRootData_BSScrapArrayAllocator_RemoveFast_uint

// @f4 0x140ef40e0  bscore/BSTArray.inl:1146
void BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 16);
    array->elements.size -= count;
}

// @f4 0x140ef4140  bscore/BSSimpleList.inl:190
namespace ns_BSSimpleList_Crime_RemoveHead {
extern "C" void BSSimpleList_Crime_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Node {
    Node* next;
    Node* prev;
};

struct BSSimpleList_Crime_ptr {
    Node* m_item;
    Node* m_pkNext;
};

extern "C" void BSSimpleList_Crime_RemoveHead(BSSimpleList_Crime_ptr* self, void (*apDeallocateFn)(void*, void*), void* apArg)
{
    Node* pkNext = self->m_pkNext;
    if (pkNext != nullptr) {
        self->m_pkNext = pkNext->prev;
        self->m_item = pkNext->next;
        pkNext->prev = nullptr;
        if (apDeallocateFn != nullptr) {
            apDeallocateFn(pkNext, apArg);
            return;
        }
        BSSimpleList_Crime_dtor(pkNext);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, pkNext, false);
        return;
    }
    self->m_item = nullptr;
}
}   // namespace ns_BSSimpleList_Crime_RemoveHead

// @f4 0x140ef41c0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_SayOnceTimeStampStruct {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_unsigned_int_SayOnceTimeStampStruct_ConditionalRemoveAt_AlwaysMatchFunctor(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_SayOnceTimeStampStruct(BSTScatterTableBase* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_unsigned_int_SayOnceTimeStampStruct_ConditionalRemoveAt_AlwaysMatchFunctor(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_SayOnceTimeStampStruct

// @f4 0x140ef4210  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_QuestTargetArray {
void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t data, uint32_t seed);    // CRC32 of a 64-bit value

inline uint32_t CalculateCRC(uint64_t data)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(crc, data, 0);
    return crc;
}

struct Entry;

class BSTScatterTableBase
{
public:
    void BSTScatterTableBase_RemoveImpl_QuestTargetArray(const uint64_t* key);
    void BSTScatterTableKernel_TESQuest_ptr_QuestTargetArray_ptr_ConditionalRemoveAt_AlwaysMatchFunctor(Entry* entries, uint32_t hash, const uint64_t* key, bool* removed);

    char pad00[0x20];
    Entry* pTable;   // 0x20
};

// Looks the key up (removing it) via BSTScatterTableKernel_TESQuest_ptr_QuestTargetArray_ptr_ConditionalRemoveAt_AlwaysMatchFunctor.
void BSTScatterTableBase::BSTScatterTableBase_RemoveImpl_QuestTargetArray(const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(hash, *aKey, 0);
    bool removed;
    BSTScatterTableKernel_TESQuest_ptr_QuestTargetArray_ptr_ConditionalRemoveAt_AlwaysMatchFunctor(pTable, hash, aKey, &removed);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_QuestTargetArray

// @f4 0x140ef4260  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectREFR_VatsEffectTarget {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_VatsEffectTarget(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_TESObjectREFR_VatsEffectTarget(BSTScatterTableBase* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_TESObjectREFR_VatsEffectTarget(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_TESObjectREFR_VatsEffectTarget

// @f4 0x140ef42b0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_VatsEffectTarget_BSTScatterTableScrapAllocator {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t pThreadScrapHeap;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_VatsEffectTarget_BSTScatterTableScrapAllocator(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_VatsEffectTarget_BSTScatterTableScrapAllocator(BSTScatterTableBase* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_VatsEffectTarget_BSTScatterTableScrapAllocator(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_VatsEffectTarget_BSTScatterTableScrapAllocator

// @f4 0x140ef4320  game/ai/PlayerCharacter.h:403
namespace ns_PLAYER_TARGET_LOC_Reset {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct NiPoint3 {
    __forceinline void Assign(const float& newX, const float& newY, const float& newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    float x;
    float y;
    float z;
};

struct ImpactFlags {
    __forceinline void Reset() {
        fFastTravelDist = 0;
        bResetWeather = false;
        bAllowAutoSave = true;
        bSkyTransition = false;
        bIsValid = false;
        bPreventLoadMenu = false;
    }

    float fFastTravelDist;
    bool bResetWeather;
    bool bAllowAutoSave;
    bool bPreventLoadMenu;
    bool bSkyTransition;
    bool bIsValid;
};

struct PLAYER_TARGET_LOC {
    void PLAYER_TARGET_LOC_Reset();

    uint64_t pWorld;
    uint64_t pInterior;
    uint64_t pTransitionTel;
    NiPoint3 Location;
    NiPoint3 Angle;
    uint64_t pWalkThroughDoor;
    uint64_t pfnArrivalFunc;
    uint64_t iArrivalFuncData;
    uint32_t hFurnitureRef;
    uint32_t hFastTravelMarker;
    ImpactFlags flags;
};

// Resets the impact record.
void PLAYER_TARGET_LOC::PLAYER_TARGET_LOC_Reset() {
    pWorld = 0;
    pInterior = 0;
    pTransitionTel = 0;
    Location.Assign(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
    Angle.Assign(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
    pWalkThroughDoor = 0;
    pfnArrivalFunc = 0;
    iArrivalFuncData = 0;
    hFurnitureRef = BSUntypedPointerHandle_21_5_hNull;
    hFastTravelMarker = BSUntypedPointerHandle_21_5_hNull;
    flags.Reset();
}
}   // namespace ns_PLAYER_TARGET_LOC_Reset

// @f4 0x140ef43b0  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerXRawChannel {
class Actor;

class PlayerControllerXRawChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, PlayerControllerXRawChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerXRawChannel(BSTAnimationGraphDataChannel<Actor, float, PlayerControllerXRawChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerXRawChannel

// @f4 0x140ef43c0  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerXSmoothedChannel {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x40.  src: reasoned name
struct BSTAnimationGraphDataChannel {
    char unknown000[0x20];
    Member member;
    char unknown021[0x1f];
    Item* rotObject;

    void BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerXSmoothedChannel();
};

void ActorMovementDeltaSmoothedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void BSTAnimationGraphDataChannel::BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerXSmoothedChannel()
{
    ActorMovementDeltaSmoothedChannel_Actor_float_Reset(&member, rotObject);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerXSmoothedChannel

// @f4 0x140ef43d0  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerXSumChannel {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct BSTAnimationGraphDataChannel {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* rotObject;

    void BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerXSumChannel();
};

void PlayerControllerXSumChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void BSTAnimationGraphDataChannel::BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerXSumChannel()
{
    PlayerControllerXSumChannel_Actor_float_Reset(&member, rotObject);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerXSumChannel

// @f4 0x140ef43e0  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerYRawChannel {
class Actor;

class PlayerControllerYRawChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, PlayerControllerYRawChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerYRawChannel(BSTAnimationGraphDataChannel<Actor, float, PlayerControllerYRawChannel>* object)
{
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerYRawChannel

// @f4 0x140ef43f0  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerYSmoothedChannel {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x40.  src: reasoned name
struct BSTAnimationGraphDataChannel {
    char unknown000[0x20];
    Member member;
    char unknown021[0x1f];
    Item* rotObject;

    void BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerYSmoothedChannel();
};

void ActorMovementDeltaSmoothedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void BSTAnimationGraphDataChannel::BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerYSmoothedChannel()
{
    ActorMovementDeltaSmoothedChannel_Actor_float_Reset(&member, rotObject);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerYSmoothedChannel

// @f4 0x140ef4400  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerYSumChannel {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct BSTAnimationGraphDataChannel {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* rotObject;

    void BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerYSumChannel();
};

void PlayerControllerYSumChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void BSTAnimationGraphDataChannel::BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerYSumChannel()
{
    PlayerControllerYSumChannel_Actor_float_Reset(&member, rotObject);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerControllerYSumChannel

// @f4 0x140ef4410  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerDirectionSmoothedChannel {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct BSTAnimationGraphDataChannel {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* rotObject;

    void BSTAnimationGraphDataChannel_ResetImpl_PlayerDirectionSmoothedChannel();
};

void PlayerDirectionSmoothedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void BSTAnimationGraphDataChannel::BSTAnimationGraphDataChannel_ResetImpl_PlayerDirectionSmoothedChannel()
{
    PlayerDirectionSmoothedChannel_Actor_float_Reset(&member, rotObject);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerDirectionSmoothedChannel

// @f4 0x140ef4420  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerFirstSpeedSmoothedChannel {
void PlayerFirstSpeedSmoothedChannel_Actor_float_Reset(void *adjusted, void *value);

void BSTAnimationGraphDataChannel_ResetImpl_PlayerFirstSpeedSmoothedChannel(void *object) {
  char *bytes = static_cast<char *>(object);
  void *value = *reinterpret_cast<void **>(bytes + 0x48);
  PlayerFirstSpeedSmoothedChannel_Actor_float_Reset(bytes + 0x20, value);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerFirstSpeedSmoothedChannel

// @f4 0x140ef4430  bsanimation/BSAnimationGraphChannel.h:126
namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerPitchDeltaSmoothedChannel {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x40.  src: reasoned name
struct BSTAnimationGraphDataChannel {
    char unknown000[0x20];
    Member member;
    char unknown021[0x1f];
    Item* rotObject;

    void BSTAnimationGraphDataChannel_ResetImpl_PlayerPitchDeltaSmoothedChannel();
};

void ActorMovementDeltaSmoothedChannel_Actor_float_Reset(Member* member, Item* item);

// Hands the item to the member.
void BSTAnimationGraphDataChannel::BSTAnimationGraphDataChannel_ResetImpl_PlayerPitchDeltaSmoothedChannel()
{
    ActorMovementDeltaSmoothedChannel_Actor_float_Reset(&member, rotObject);
}
}   // namespace ns_BSTAnimationGraphDataChannel_ResetImpl_PlayerPitchDeltaSmoothedChannel

// @f4 0x140ef4440  bscore/BSTScatterTable.h:151
uint32_t BSTScatterTableKernel_RoundUp_BSPointerHandle(uint32_t count)
{
    uint32_t uiresult = 1;
    uint32_t uicnt = uiresult + 30;
    if (count > uiresult)
    {
        while (uicnt-- != 0 && (uiresult += uiresult) < count)
        {
        }
    }
    return uiresult;
}

// @f4 0x140ef4470  bscore/BSTScatterTable.h:1619
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_SayOnceTimeStampStruct_Set_PlayerCharacter {
struct Arg1;
struct BSTScatterTableDefaultKVStorage;
struct SayOnceTimeStampStruct;

struct Arg1
{
	unsigned int u0;
};

#pragma pack(push, 1)
struct BSTScatterTableDefaultKVStorage
{
	unsigned int Key;
	unsigned __int64 Value;
};
#pragma pack(pop)

struct SayOnceTimeStampStruct
{
	unsigned __int64 u0;
};

void BSTScatterTableDefaultKVStorage_unsigned_int_SayOnceTimeStampStruct_Set_PlayerCharacter(BSTScatterTableDefaultKVStorage* apThis, Arg1* aKey, SayOnceTimeStampStruct* aValue)
{
	apThis->Key = aKey->u0;
	unsigned __int64 v0 = aValue->u0;
	apThis->Value = v0;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_SayOnceTimeStampStruct_Set_PlayerCharacter

// @f4 0x140ef4480  bscore/BSTScatterTable.h:1621
namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_SayOnceTimeStampStruct_Set_PlayerCharacter_2 {
struct BSTScatterTableDefaultKVStorage;
struct Object;

#pragma pack(push, 1)
struct BSTScatterTableDefaultKVStorage
{
	unsigned int Key;
	unsigned __int64 Value;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct Object
{
	unsigned int Key;
	unsigned __int64 Value;
};
#pragma pack(pop)

void BSTScatterTableDefaultKVStorage_unsigned_int_SayOnceTimeStampStruct_Set_PlayerCharacter_2(Object* apThis, BSTScatterTableDefaultKVStorage* aRhs)
{
	apThis->Key = aRhs->Key;
	unsigned __int64 v0 = aRhs->Value;
	apThis->Value = v0;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_unsigned_int_SayOnceTimeStampStruct_Set_PlayerCharacter_2

// @f4 0x140ef4490  bscore/BSTArray.inl:451
namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_NiAVObject_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_NiAVObject_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_NiAVObject_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140ef44d0  bscore/BSTArray.inl:451
namespace ns_BSTArray_SetAllocSize_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_TESObjectREFR(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_TESObjectREFR(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 4);
}
}   // namespace ns_BSTArray_SetAllocSize_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSScrapArrayAllocator

// @f4 0x140ef4510  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 280);
}
}   // namespace ns_BSTArray_BSStaticStringT_260_BSScrapArrayAllocator_SetAllocSize

// @f4 0x140ef45c0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_BSTScatterTableHeapAllocator {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_SayOnceTimeStampStruct(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_SayOnceTimeStampStruct(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_BSTScatterTableHeapAllocator

// @f4 0x140ef4710  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESQuest_QuestTargetArray_BSTScatterTableHeapAllocator {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_QuestTargetArray(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESQuest_QuestTargetArray_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_QuestTargetArray(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESQuest_QuestTargetArray_BSTScatterTableHeapAllocator

// @f4 0x140ef4860  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESFaction_CrimeGoldStruct_BSTScatterTableHeapAllocator {
struct BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct
{
    uint64_t Key;
    uint64_t Value[2];
    BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* pTerminator;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* entries)
{
    BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_TESFaction_CrimeGoldStruct_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* entries, uint32_t auiHashValue, const BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* apEntry)
{
    if (entries) {
    BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
    BSTScatterTableEntry_TESFaction_ptr_CrimeGoldStruct* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESFaction_CrimeGoldStruct_BSTScatterTableHeapAllocator

// @f4 0x140ef4a00  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESFaction_FriendshipFactionsStruct_BSTScatterTableHeapAllocator {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_FriendshipFactionsStruct(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESFaction_FriendshipFactionsStruct_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_FriendshipFactionsStruct(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESFaction_FriendshipFactionsStruct_BSTScatterTableHeapAllocator

// @f4 0x140ef4b50  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_TESFaction_StolenItemValueStruct_BSTScatterTableHeapAllocator {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_StolenItemValueStruct(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_TESFaction_StolenItemValueStruct_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_StolenItemValueStruct(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESFaction_StolenItemValueStruct_BSTScatterTableHeapAllocator

// @f4 0x140ef4ca0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_3 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PlayerCharacter(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_PlayerCharacter_3(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_PlayerCharacter(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_3

// @f4 0x140ef4df0  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_4 {

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_PlayerCharacter_2(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_PlayerCharacter_4(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_PlayerCharacter_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_2(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_PlayerCharacter_4

// @f4 0x140ef4f40  gamebryo/corelibs/nimain/nitmapbase.inl:53
namespace ns_NiTMapBase_SetAt_uchar {
// Local family reference: task-0820, adapted after independent review to this target's 32-bit key and value byte at node+0xc.
// Reference: FNV nitmapbase.cpp insertion; target key is 32-bit and value is one byte.
struct NiTMapItem_unsigned_int_unsigned_char {NiTMapItem_unsigned_int_unsigned_char* m_pkNext;unsigned int m_key;unsigned char m_val;};
struct NiTMapBase {virtual void slot0();virtual unsigned int Hash(unsigned int);virtual bool Equals(unsigned int,unsigned int);virtual void Initialize(NiTMapItem_unsigned_int_unsigned_char*,unsigned int,unsigned char);virtual void ClearValue();virtual NiTMapItem_unsigned_int_unsigned_char* Allocate();unsigned int m_uiHashSize;NiTMapItem_unsigned_int_unsigned_char** m_ppkHashTable;unsigned int m_kAllocator;void NiTMapBase_SetAt_uchar(unsigned int,unsigned char);};
void NiTMapBase::NiTMapBase_SetAt_uchar(unsigned int key,unsigned char val){unsigned int uiIndex=Hash(key);NiTMapItem_unsigned_int_unsigned_char* pkItem=m_ppkHashTable[uiIndex];while(pkItem){if(Equals(key,pkItem->m_key)){pkItem->m_val=val;return;}pkItem=pkItem->m_pkNext;}pkItem=Allocate();Initialize(pkItem,key,val);pkItem->m_pkNext=m_ppkHashTable[uiIndex];m_ppkHashTable[uiIndex]=pkItem;++m_kAllocator;}
}   // namespace ns_NiTMapBase_SetAt_uchar

// @f4 0x140ef5000  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_uint_SayOnceTimeStampStruct_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_SayOnceTimeStampStruct(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_uint_SayOnceTimeStampStruct_BSTScatterTableHeapAllocator(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_SayOnceTimeStampStruct_NoOpPreviousValueFunctor(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_SayOnceTimeStampStruct(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_SayOnceTimeStampStruct_BSTScatterTableHeapAllocator

// @f4 0x140ef5090  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_QuestTargetArray_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESQuest_QuestTargetArray_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_QuestTargetArray(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESQuest_QuestTargetArray_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESQuest_QuestTargetArray_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_QuestTargetArray(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_QuestTargetArray_BSTScatterTableHeapAllocator

// @f4 0x140ef5120  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_CrimeGoldStruct_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESFaction_CrimeGoldStruct_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_CrimeGoldStruct(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESFaction_CrimeGoldStruct_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESFaction_CrimeGoldStruct_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_CrimeGoldStruct(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_CrimeGoldStruct_BSTScatterTableHeapAllocator

// @f4 0x140ef51b0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_FriendshipFactionsStruct_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESFaction_FriendshipFactionsStruct_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_FriendshipFactionsStruct(HashMap* map);

void BSTScatterTableBase_SetAtImpl_TESFaction_FriendshipFactionsStruct_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESFaction_FriendshipFactionsStruct_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_FriendshipFactionsStruct(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_FriendshipFactionsStruct_BSTScatterTableHeapAllocator

// @f4 0x140ef5240  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_StolenItemValueStruct_BSTScatterTableHeapAllocator {
struct TableKey;



struct PointerTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESFaction_StolenItemValueStruct_NoOpPreviousValueFunctor(PointerTable* table, TableEntry* entries, uint32_t hash,
                   TableKey* const* key, const StolenItemValueStruct* value, bool* inserted);
void BSTScatterTableBase_Rehash_StolenItemValueStruct(PointerTable* table);

void BSTScatterTableBase_SetAtImpl_TESFaction_StolenItemValueStruct_BSTScatterTableHeapAllocator(PointerTable* table, TableKey* const* aKey, const StolenItemValueStruct* aValue)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_uint64(&computedHash, *aKey, 0);
    const uint32_t hash = computedHash;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_TESFaction_StolenItemValueStruct_NoOpPreviousValueFunctor(table, table->entries, hash, aKey, aValue, &inserted))
        BSTScatterTableBase_Rehash_StolenItemValueStruct(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESFaction_StolenItemValueStruct_BSTScatterTableHeapAllocator

// @f4 0x140ef52d0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_3 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PlayerCharacter(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_PlayerCharacter(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_PlayerCharacter_3(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_PlayerCharacter(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_3

// @f4 0x140ef5360  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_4 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_PlayerCharacter_2(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_PlayerCharacter_2(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_PlayerCharacter_4(HashMap* map, const uint32_t* aKey, void* aValue)
{
    uint32_t hash = CalcHash(*aKey);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_PlayerCharacter_2(map, map->entries, hash, aKey, aValue, &existed))
    {
        BSTScatterTableBase_Rehash_PlayerCharacter_2(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_PlayerCharacter_4

// @f4 0x140ef5480  game/ai/PlayerCharacter.h:513
namespace ns_PlayerCharacter_SetCannibal {
class PlayerCharacter;

// src: RTTI (slot 224 of PlayerCharacter's vtable). It does nothing (an empty virtual function).
void PlayerCharacter_SetCannibal(PlayerCharacter* object)
{
}
}   // namespace ns_PlayerCharacter_SetCannibal

// @f4 0x140ef5490  shared/tesforms/objects/TESLight.h:237
// The object this function writes. Only the one field it touches is declared; everything
// before it is unnamed space. Modelling: nothing in the executable names this type, the pack
// carries no class, and nothing anywhere in the image refers to the function that writes it.
struct TESObjectLIGH
{
    unsigned char space[0x150];
    unsigned int data_color;
    void SetColor(unsigned char low, unsigned char middle, unsigned char high);
};

// Packs three bytes into one word and stores it: the first byte lands in bits 0-7, the second
// in bits 8-15 and the third in bits 16-23, each placed by its byte weight. Bits 24-31 are
// left zero, so only three of the four bytes of the word are ever set.
//
// src: TESObjectLIGH_SetColor - nothing in the executable names it: no symbol at this address, no string
// or fourcc loaded here, no cross-reference of any kind to the address (so neither a caller nor
// a vtable), no unwind record for it either, and no named symbol anywhere in its page block.
void TESObjectLIGH::SetColor(unsigned char low, unsigned char middle, unsigned char high)
{
    data_color = (middle * 0x100) | (high * 0x10000) | low;
}

// @f4 0x140ef54b0  game/ai/PlayerCharacter.h:720
// src: reasoned - set qword at 0xc78
void PlayerCharacter_SetCombatGroup(layout::PlayerCharacter* self, long long value)
{
    self->pCombatGroup = reinterpret_cast<CombatGroup*>(value);
}

// @f4 0x140ef54c0  game/ai/PlayerCharacter.h:704
namespace ns_PlayerCharacter_SetDialogueCameraConsiderResume {
class PlayerCharacter;
extern "C" void PlayerCharacter_SetDialogueCameraConsiderResume(PlayerCharacter* rcx, uint32_t abConsiderResume)
{
    uint8_t* target = (uint8_t*)rcx + 0xe01;

    uint8_t mask = static_cast<uint8_t>(abConsiderResume & 1);
    uint8_t shifted = static_cast<uint8_t>(mask << 6);

    *target = (*target & 0xBF) | shifted;
}
}   // namespace ns_PlayerCharacter_SetDialogueCameraConsiderResume

// @f4 0x140ef54e0  bsshader/BSFadeNode.h:165
// mov byte ptr [rip -> BSFadeNode_bDrawFadingEnabled], cl. // src: reasoned name

extern "C" { extern unsigned char BSFadeNode_bDrawFadingEnabled; }

void BSFadeNode_SetDrawFadingEnabled(char abVal)
{
    BSFadeNode_bDrawFadingEnabled = abVal;
}

// @f4 0x140ef54f0  shared/ai/Package.h:263
namespace ns_TESPackage_SetFlyProceduralFastTravelLand {
// TESPackage_SetFlyProceduralFastTravelLand: sets or clears flag 0x4000 of the 16-bit flags at +0x2A.
// src: reasoned (name unknown)
struct TESPackage {
    uint64_t unk00;  // 00
    uint64_t SourceFiles;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint16_t PackData_iFOBehaviorFlags;  // 28
    uint16_t PackData_iPackageSpecificFlags;  // 2A

    void TESPackage_SetFlyProceduralFastTravelLand(bool a_set);
};

void TESPackage::TESPackage_SetFlyProceduralFastTravelLand(bool abVal)
{
    if (abVal) {
        PackData_iPackageSpecificFlags |= 0x4000;
    } else {
        PackData_iPackageSpecificFlags &= ~0x4000;
    }
}
}   // namespace ns_TESPackage_SetFlyProceduralFastTravelLand

// @f4 0x140ef5510  game/ai/camera/PlayerCamera.h:253
struct PlayerCamera {
    char m_pad[0x1a6];
    unsigned char bFreeRotationReady;
    void SetFreeCameraRotation(bool abFreeRot);
};

void PlayerCamera::SetFreeCameraRotation(bool abFreeRot) { bFreeRotationReady = abFreeRot; }

// @f4 0x140ef5520  game/ai/PlayerCharacter.h:1406
namespace ns_PlayerCharacter_SetIdleChatter {
void PlayerCharacter_SetIdleChatter(void *object, bool abChatter) {
  uint8_t *flag =
      reinterpret_cast<uint8_t *>(static_cast<char *>(object) + 0xe02);
  *flag &= 0xfe;
  *flag |= abChatter & 1;
}
}   // namespace ns_PlayerCharacter_SetIdleChatter

// @f4 0x140ef5540  shared/tesforms/character/BGSInstancedQuestObjective.h:40
void BGSInstancedQuestObjective::SetInstanceID(unsigned int auiID)
{
    uiInstanceID = auiID;
}

// @f4 0x140ef5550  game/ai/PlayerCharacter.h:1212
namespace ns_PlayerCharacter_SetLastRiddenMount {
struct PlayerCharacter {
    void* f000; void* SourceFiles; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* pParentCell; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* data_pObjectReference; void* f0e8; void* pLoadedData; void* pInventoryList; void* spExtraList; void* f108; void* f110; void* pPostUpdateDispelList; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; void* f1b8; void* f1c0; void* f1c8; void* f1d0; void* f1d8; void* f1e0; void* f1e8; void* f1f0; void* f1f8; void* f200; void* f208; void* f210; void* f218; void* f220; void* f228; void* f230; void* f238; void* f240; void* f248; void* f250; void* f258; void* f260; void* f268; void* f270; void* f278; void* f280; void* f288; void* f290; void* f298; void* f2a0; void* f2a8; void* f2b0; void* f2b8; void* f2c0; void* f2c8; void* f2d0; void* f2d8; void* f2e0; void* f2e8; void* pEditorLocForm; void* pEditorLocation; void* pCurrentProcess; void* pActorMover; void* pSpeakingAnimArchType; void* spMovementController; void* pInitialPackage; void* pCombatController; void* pVendorFaction; void* AVStorage_BaseValuesA_pBuffer; void* f340; void* f348; void* AVStorage_ModifiersA_pBuffer; void* f358; void* f360; void* f368; void* pExclusiveBranch; void* f378; void* f380; void* f388; void* f390; void* f398; void* f3a0; void* f3a8; void* f3b0; void* f3b8; void* f3c0; void* f3c8; void* f3d0; void* f3d8; void* f3e0; void* f3e8; void* f3f0; void* f3f8; void* f400; void* pCastPowerItems; void* pSelectedPower; void* pRace; void* pPerks; void* spBiped; void* f430; void* f438; void* f440; void* f448; void* f450; void* f458; void* f460; void* f468; void* f470; void* f478; void* f480; void* f488; void* f490; void* f498; void* f4a0; void* f4a8; void* f4b0; void* f4b8; void* f4c0; void* f4c8; void* f4d0; void* f4d8; void* f4e0; void* f4e8; void* f4f0; void* f4f8; void* f500; void* f508; void* f510; void* f518; void* f520; void* f528; void* f530; void* f538; void* f540; void* f548; void* f550; void* f558; void* f560; void* f568; void* f570; void* f578; void* f580; void* f588; void* f590; void* f598; void* f5a0; void* f5a8; void* f5b0; void* f5b8; void* f5c0; void* f5c8; void* f5d0; void* f5d8; void* f5e0; void* f5e8; void* f5f0; void* f5f8; void* f600; void* f608; void* f610; void* f618; void* f620; void* f628; void* f630; void* f638; void* f640; void* f648; void* CrimeGoldMap_pTerminator; void* f658; void* CrimeGoldMap_pTable; void* f668; void* f670; void* f678; void* StolenItemValueMap_pTerminator; void* f688; void* StolenItemValueMap_pTable; void* f698; void* f6a0; void* f6a8; void* f6b0; void* f6b8; void* f6c0; void* f6c8; void* f6d0; void* f6d8; void* FactionOwnerFriendsMap_pTerminator; void* f6e8; void* FactionOwnerFriendsMap_pTable; void* f6f8; void* f700; void* f708; void* f710; void* f718; void* f720; void* f728; void* f730; void* CurrentMapMarkers_pBuffer; void* f740; void* f748; void* VelocityArray_pBuffer; void* f758; void* f760; void* RunesCast_pBuffer; void* f770; void* f778; void* pAnimationImageSpaceModifierA_pBuffer; void* f788; void* f790; void* pAnimationImageSpaceInstanceA_pBuffer; void* f7a0; void* f7a8; void* PlayerLights_pBuffer; void* f7b8; void* f7c0; void* listQuestLog_m_item; void* listQuestLog_m_pkNext; void* listObjectives_pBuffer; void* f7e0; void* f7e8; void* f7f0; void* f7f8; void* f800; void* QuestTargets_pTerminator; void* f810; void* QuestTargets_pTable; void* f820; void* f828; void* f830; void* CurrentSayOnceInfosMap_pTerminator; void* f840; void* CurrentSayOnceInfosMap_pTable; void* f850; void* f858; void* f860; void* CurrentSpeechRepeatMap_pTerminator; void* f870; void* CurrentSpeechRepeatMap_pTable; void* f880; void* DroppedRefList_m_pkNext; void* f890; void* f898; void* RandomDoorSpaceMap_m_ppkHashTable; void* f8a8; void* pCachedWorldspace; void* f8b8; void* f8c0; void* f8c8; void* f8d0; void* f8d8; void* f8e0; void* kQueuedTargetLoc_pWorld; void* kQueuedTargetLoc_pInterior; void* kQueuedTargetLoc_pTransitionTel; void* f900; void* f908; void* f910; void* kQueuedTargetLoc_pWalkThroughDoor; void* kQueuedTargetLoc_pfnArrivalFunc; void* kQueuedTargetLoc_iArrivalFuncData; void* f930; void* f938; void* f940; void* QueuedFlightLoc_pWorld; void* QueuedFlightLoc_pInterior; void* QueuedFlightLoc_pTransitionTel; void* f960; void* f968; void* f970; void* QueuedFlightLoc_pWalkThroughDoor; void* QueuedFlightLoc_pfnArrivalFunc; void* QueuedFlightLoc_iArrivalFuncData; void* f990; void* f998; void* f9a0; void* f9a8; void* f9b0; void* f9b8; void* pFlightMountPathingSolution; void* pFlightMountPreloadCell; void* f9d0; void* RumorTopicInfoList_pBuffer; void* f9e0; void* f9e8; void* f9f0; void* pClosestConversation; void* pAIConversationRunning; void* fa08; void* fa10; void* fa18; void* spIronsightsDOFInstance; void* pCurrentPrisonFaction; void* fa30; void* spAutoAimDebugSphere; void* pCurrHolotape; void* fa48; void* fa50; void* fa58; void* fa60; void* fa68; void* fa70; void* fa78; void* fa80; void* fa88; void* fa90; void* fa98; void* faa0; void* faa8; void* fab0; void* fab8; void* fac0; void* fac8; void* fad0; void* fad8; void* fae0; void* fae8; void* faf0; void* faf8; void* fb00; void* fb08; void* fb10; void* fb18; void* fb20; void* fb28; void* fb30; void* GrabSpringA_pBuffer; void* fb40; void* fb48; void* fb50; void* fb58; void* fb60; void* fb68; void* sp1stPersonBipedAnim; void* sp1stPerson3D; void* p1stPersonTorso; void* p1stPersonEye; void* fb90; void* fb98; void* fba0; void* fba8; int uiValueStolen;
    int hLastRiddenMount;
};

// src: reasoned - field accessor at offset 0xbb4
void PlayerCharacter_SetLastRiddenMount(PlayerCharacter* self, const layout::BSPointerHandle_Actor* ahMount)
{
    self->hLastRiddenMount = static_cast<int>(ahMount->iBits);
}
}   // namespace ns_PlayerCharacter_SetLastRiddenMount

// @f4 0x140ef5560  game/ai/PlayerCharacter.h:835
namespace ns_PlayerCharacter_SetLastUsedThrownWeapon {
class PlayerCharacter;
// src: reasoned - set qword at 0xda0
void PlayerCharacter_SetLastUsedThrownWeapon(PlayerCharacter* self, long long apThrownWeapon)
{
    *(long long*)((char*)self + 0xda0) = apThrownWeapon;
}
}   // namespace ns_PlayerCharacter_SetLastUsedThrownWeapon

// @f4 0x140ef5570  shared/tesforms/world/TESObjectREFR.h:1972
namespace ns_TESObjectREFR_SetParentCellSimple {
class TESObjectREFR;
// src: reasoned - set qword at 0xb8
void TESObjectREFR_SetParentCellSimple(TESObjectREFR* self, long long apCell)
{
    *(long long*)((char*)self + 0xb8) = apCell;
}
}   // namespace ns_TESObjectREFR_SetParentCellSimple

// @f4 0x140ef5580  game/ai/ProcessLists.h:163
namespace ns_ProcessLists_SetPlayerActionsCommentTimer {
struct ProcessLists {
    void* f000; void* f008; void* MovementSyncSema; void* f018; void* f020; void* f028; void* f030; void* f038; void* HighActorHandleArray_pBuffer; void* f048; void* f050; void* LowActorHandleArray_pBuffer; void* f060; void* f068; void* MiddleHighActorHandleArray_pBuffer; void* f078; void* f080; void* MiddleLowActorHandleArray_pBuffer; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* GlobalTempEffectA_pBuffer; void* f100; void* f108; void* f110; void* MagicEffectA_pBuffer; void* f120; void* f128; void* f130; void* InterfaceEffectA_pBuffer; void* f140; void* f148; void* f150; void* ReferenceMuzzleFlashList_m_item; void* ReferenceMuzzleFlashList_m_pkNext; void* TempShouldMoveArray_pBuffer; void* f170; void* f178; void* f180; void* AliveActorList_m_pkNext; void* f190; void* IdleChatterActorList_m_pkNext; void* f1a0; void* RandomDialogueActorList_m_pkNext; void* InitPackageLocationsQueue_pBuffer; void* f1b8; void* f1c0; void* f1c8; void* InitAnimPositionQueue_pBuffer; void* f1d8; void* f1e0; void* SyncPositionQueue_pBuffer; void* f1f0; void* f1f8;
    float fPlayerActionCommentTimer;
    void SetPlayerActionsCommentTimer(float value);
};

// src: reasoned - field accessor at offset 0x200
void ProcessLists::SetPlayerActionsCommentTimer(float afTime)
{
    fPlayerActionCommentTimer = afTime;
}
}   // namespace ns_ProcessLists_SetPlayerActionsCommentTimer

// @f4 0x140ef5590  shared/tesforms/world/TESObjectREFR.h:1642
namespace ns_TESObjectREFR_SetPlayerRefr {
class TESObjectREFR;
// TESObjectREFR_SetPlayerRefr: stores self into a global pointer slot.
// src: reasoned â€” RIP-relative qword store to a DAT_-bound global.
extern "C" void* TESObjectREFR_pPlayerRefr;

void TESObjectREFR_SetPlayerRefr(TESObjectREFR* apPlayer) {
    TESObjectREFR_pPlayerRefr = apPlayer;
}
}   // namespace ns_TESObjectREFR_SetPlayerRefr

// @f4 0x140ef55a0  bscore/BSTArray.inl:380
namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_SetSize {
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UintArrayScrap::SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSScrapArrayAllocator_Allocate(this, aiNewSize, 4  /* sizeof(uint) */);
        } else {
            bres = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, 4  /* sizeof(uint) */);
        }
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_unsigned_int_BSScrapArrayAllocator_SetSize

// @f4 0x140ef5630  bscore/BSTArray.inl:380
namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        bres = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (bres) {
        array->base.size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_ImageSpaceModifierInstanceForm_BSTArrayHeapAllocator_SetSize

// @f4 0x140ef56c0  bscore/BSTArray.inl:380
namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (aiNewSize == array->base.size) {
        bres = true;
    } else if (aiNewSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            bres = BSTArrayHeapAllocator_Allocate(&array->allocator, aiNewSize, 8);
        } else {
            bres = BSTArrayHeapAllocator_Reallocate(&array->allocator, aiNewSize, array->base.size, 0, 0, 8);
        }
    }
    if (bres) {
        array->base.size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_TESImageSpaceModifier_BSTArrayHeapAllocator_SetSize

// @f4 0x140ef5750  bscore/BSTArray.inl:380
namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_SetSize {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem {
    uint32_t pad[3];
    uint32_t t;
    Elem() : t(0xFF7FFFFFu) {}
};

struct BSTArray_BSTTuple_NiPoint3_AITimeStamp : public BSTArrayHeapAllocator {
    uint32_t iSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem* p = reinterpret_cast<Elem*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x140ef5750
bool BSTArray_BSTTuple_NiPoint3_AITimeStamp::SetSize(uint32_t aiNewSize) {
    bool bResult = true;
    if (aiNewSize == 0) {
        if (data) {
            iSize = 0;
        }
    } else if (aiNewSize == iSize) {
        bResult = true;
    } else {
        if (aiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(Elem));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, iSize, 0, 0, sizeof(Elem));
            }
            if (bResult) {
                ConstructRange(iSize, aiNewSize - iSize);
            }
        } else if (aiNewSize >= iSize) {
            ConstructRange(iSize, aiNewSize - iSize);
        }
    }
    if (bResult) {
        iSize = aiNewSize;
    }
    return bResult;
}
}   // namespace ns_BSTArray_BSTTuple_NiPoint3_AITimeStamp_BSTArrayHeapAllocator_SetSize

// @f4 0x140ef5860  bscore/BSTArray.inl:380
namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* pAllocator, unsigned int auiCount, unsigned int auiItemSize);  // BSTArrayHeapAllocator::Allocate
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* pAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);  // BSTArrayHeapAllocator::Reallocate


// src: PC_PDB_2019 (BGSInstancedQuestObjective, 16 bytes)
class BGSInstancedQuestObjective
{
public:
    BGSInstancedQuestObjective() : pObjective(0), uiInstanceID(0) {}

    BGSQuestObjective* pObjective;            // +0x00
    unsigned __int64 uiInstanceID; // +0x08
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItems = (T*)this->data + auiStart;
        for (unsigned int i = 0; i < auiCount; ++i)
            new (&pItems[i]) T();
    }

    void DestructItems(unsigned int auiStart, unsigned int auiCount)
    {
        T* pItems = (T*)this->data + auiStart;
        while (auiCount--)
        {
            pItems->~T();
            ++pItems;
        }
    }
};

// src: PC_PDB_2019 0x140ef5860
template <>
bool BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    typedef BGSInstancedQuestObjective T;
    bool bres = true;
    if (!aiNewSize)
    {
        if (this->data)
        {
            DestructItems(0, size);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bres = true;
    }
    else if (aiNewSize > this->capacity)
    {
        if (!this->capacity)
            bres = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        else
            bres = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        if (bres)
            ConstructItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructItems(size, aiNewSize - size);
    }
    if (bres)
        size = aiNewSize;
    return bres;
}
}   // namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_SetSize

// @f4 0x140ef5b40  gamebryo/corelibs/nimain/nitmapbase.inl:189
// A node of a hash-map bucket chain: the link to the next item, the key, and
// the value stored under it.
struct MapItem
{
    MapItem* m_pkNext;      // 0x00
    unsigned int m_key;   // 0x08
    unsigned char m_val;  // 0x0C
};

// Stores a key and its value into an item the map has already allocated.
void NiTMapBase_SetValue_uchar(MapItem* unusedThis, MapItem* pkItem, unsigned int key, unsigned char val)
{
    pkItem->m_key = key;
    pkItem->m_val = val;
}

// @f4 0x140ef5b50  bscore/BSTOptional.h:275
namespace ns_BSTOptional_SetValueIfDifferent {

template <uint32_t A, uint32_t B>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
    bool operator==(const BSUntypedPointerHandle& rhs) const {
        return handle == rhs.handle;
    }
};


template <class T>
class BSTOptional {
public:
    union {
        int align;
        char buffer[sizeof(T)];
    } AlignedBuffer;
    bool hasValue;

    bool operator==(const T& arValue) const {
        return hasValue && (*reinterpret_cast<const T*>(AlignedBuffer.buffer) == arValue);
    }

    bool SetValueIfDifferent(const T& arValue);
};

template <>
bool BSTOptional<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > >::SetValueIfDifferent(
    const BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >& arValue) {
    bool bisDifferent = !(*this == arValue);
    if (bisDifferent) {
        if (hasValue) {
            *reinterpret_cast<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >*>(AlignedBuffer.buffer) = arValue;
        } else {
            new (AlignedBuffer.buffer) BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >(arValue);
            hasValue = true;
        }
    }
    return bisDifferent;
}
}   // namespace ns_BSTOptional_SetValueIfDifferent

// @f4 0x140ef5c50  game/ai/PlayerCharacter.h:515
namespace ns_PlayerCharacter_SetVampireFeed {
class PlayerCharacter;

// src: RTTI (slot 226 of PlayerCharacter's vtable). It does nothing (an empty virtual function).
void PlayerCharacter_SetVampireFeed(PlayerCharacter* object)
{
}
}   // namespace ns_PlayerCharacter_SetVampireFeed

// @f4 0x140ef5c60  game/ai/PlayerCharacter.h:1468
namespace ns_PlayerCharacter_ShouldDoCharacterUpdate {
struct PlayerCharacter;

struct PlayerCharacter
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void vf140();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
};


void PlayerCharacter_ShouldDoCharacterUpdate(PlayerCharacter* apArg1)
{
    apArg1->Is3rdPersonVisible();
}
}   // namespace ns_PlayerCharacter_ShouldDoCharacterUpdate

// @f4 0x140ef5c70  game/ai/PlayerCharacter.h:1456
namespace ns_PlayerCharacter_ShouldRespondToActorCollision {
class PlayerCharacter;

bool PlayerCharacter_ShouldRespondToActorCollision(const PlayerCharacter*)
{
    return false;
}
}   // namespace ns_PlayerCharacter_ShouldRespondToActorCollision

// @f4 0x140ef5c80  shared/sky/Sky.h:531
struct Sky
{
    void Sky_SkipWeatherTransition();

    uint8_t unk00[0x394];
    uint32_t uiFlags; // 0x394
};

// Sets flag 0x1000000.
void Sky::Sky_SkipWeatherTransition()
{
    uiFlags |= 0x1000000;
}

// @f4 0x140ef5c90  bsmenu/bstinterpolator.inl:20
namespace ns_BSTInterpolator_StartInterpolation_PlayerCharacter {
// Current time in milliseconds.
extern uint64_t appTimer_uiLastTime;



struct GetCurrentPositionFunctor
{
};

struct BSTInterpolator
{
    EaseOutInterpolator Interpolate;    // 00
    GetCurrentPositionFunctor GetCurr;  // 01
    NiPoint2 Start;                     // 04
    NiPoint2 Finish;                    // 0C
    float fDuration;                     // 14
    float fStartTime;                    // 18
    bool bFinished;                      // 1C

    void BSTInterpolator_StartInterpolation(EaseOutInterpolator& interpolator, GetCurrentPositionFunctor& positionFunctor, NiPoint2 from, NiPoint2 to, float milliseconds, float startPercent);
};

void BSTInterpolator::BSTInterpolator_StartInterpolation(EaseOutInterpolator&, GetCurrentPositionFunctor&, NiPoint2 aStart, NiPoint2 aFinish, float afMilliseconds, float afStartPercent)
{
    Start = aStart;
    Finish = aFinish;
    float now = static_cast<float>(appTimer_uiLastTime);
    bFinished = false;
    fStartTime = now - afMilliseconds * afStartPercent;
    fDuration = afMilliseconds;
}
}   // namespace ns_BSTInterpolator_StartInterpolation_PlayerCharacter

// @f4 0x140ef5ce0  bsmenu/bstinterpolator.inl:39
namespace ns_BSTInterpolator_StartInterpolation_PlayerCharacter_2 {

class EaseOutInterpolator;
class GetCurrentPositionFunctor;
extern uint64_t appTimer_uiLastTime;

template <class T, class Interpolator, class PositionFunctor>
class BSTInterpolator {
public:
    void StartInterpolation(T startValue, T endValue, float duration, float startFraction);

private:
    char precedingFields[4];
    T Start;
    T Finish;
    float fDuration;
    float fStartTime;
    bool bFinished;
};

// src: PC_PDB_2019 0x140ef5ce0
template <>
void BSTInterpolator<NiPoint2, EaseOutInterpolator, GetCurrentPositionFunctor>::StartInterpolation(
    NiPoint2 aStart, NiPoint2 aFinish, float afMilliseconds, float afStartPercent) {
    Start = aStart;
    Finish = aFinish;
    const float currentTime = static_cast<float>(appTimer_uiLastTime);
    fStartTime = currentTime - afMilliseconds * afStartPercent;
    fDuration = afMilliseconds;
    bFinished = false;
}
}   // namespace ns_BSTInterpolator_StartInterpolation_PlayerCharacter_2

// @f4 0x140ef5d20  game/ai/PlayerCharacter.h:683
namespace ns_PlayerCharacter_StopCombat {
void PlayerCharacter_StopPlayerCombat();

void PlayerCharacter_StopCombat(void)
{
    PlayerCharacter_StopPlayerCombat();
    return;
}
}   // namespace ns_PlayerCharacter_StopCombat

// @f4 0x140ef5d30  bscore/bsstring.h:527
// src: PDB 1.10.155 name BSStringT::StrCmp.
struct Obj0ef5 {
    char unk0[0x108];
    const char* pString;
};

int __fastcall BSStringT_char_FixedLengthMemoryManagementPol_StrCmp(Obj0ef5* a, Obj0ef5* arString, bool abIgnoreCase) {
    const char* sb = arString->pString ? arString->pString : "";
    const char* sa = a->pString ? a->pString : "";
    if (sb) {
        if (abIgnoreCase) {
            return _stricmp(sa, sb);
        }
        return strcmp(sa, sb);
    }
    return a->pString != 0;
}

// @f4 0x140ef5da0  bscore/bsstring.h:831
class NamedObject
{
public:
    int BSStringT_char_260_FixedLengthMemoryManagementPol_StrCmp(const char* apString, bool abIgnoreCase);

    char pad00[0x108];
    const char* pString;       // 0x108
};

int NamedObject::BSStringT_char_260_FixedLengthMemoryManagementPol_StrCmp(const char* apString, bool abIgnoreCase)
{
    const char* pstr = pString ? pString : "";
    if (apString)
    {
        if (abIgnoreCase)
            return _stricmp(pstr, apString);
        return strcmp(pstr, apString);
    }
    return pString != 0;
}

// @f4 0x140ef5e00  bscore/bstevent.h:166
namespace ns_BSTEventSource_BobbleheadCollected_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BobbleheadCollected(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_BobbleheadCollected(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_BobbleheadCollected_Event_UnregisterSink

// @f4 0x140ef5fa0  bscore/bstevent.h:166
namespace ns_BSTEventSource_Bounty_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_RemoveFast(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_Bounty_Event_UnregisterSink

// @f4 0x140ef6140  bscore/bstevent.h:166
namespace ns_BSTEventSource_ChestLooted_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_RemoveFast(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_ChestLooted_Event_UnregisterSink

// @f4 0x140ef62e0  bscore/bstevent.h:166
namespace ns_BSTEventSource_CorpseEaten_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_RemoveFast(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_CorpseEaten_Event_UnregisterSink

// @f4 0x140ef6480  bscore/bstevent.h:166
namespace ns_BSTEventSource_CriticalHitEvent_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_CriticalHitEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_CriticalHitEvent(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_CriticalHitEvent_Event_UnregisterSink

// @f4 0x140ef6620  bscore/bstevent.h:166
namespace ns_BSTEventSource_CustomMarkerUpdate_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_CustomMarkerUpdate(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_CustomMarkerUpdate(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_CustomMarkerUpdate_Event_UnregisterSink

// @f4 0x140ef67c0  bscore/bstevent.h:166
namespace ns_BSTEventSource_DaysJailed_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_RemoveFast(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_DaysJailed_Event_UnregisterSink

// @f4 0x140ef6960  bscore/bstevent.h:166
namespace ns_BSTEventSource_FatmanDeaths_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_FatmanDeaths(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_FatmanDeaths(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_FatmanDeaths_Event_UnregisterSink

// @f4 0x140ef6b00  bscore/bstevent.h:166
namespace ns_BSTEventSource_FinePaid_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_RemoveFast(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_FinePaid_Event_UnregisterSink

// @f4 0x140ef6ca0  bscore/bstevent.h:166
namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_FirstThirdPersonSwitch(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_FirstThirdPersonSwitch(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_FirstThirdPersonSwitch_Event_UnregisterSink

// @f4 0x140ef6e40  bscore/bstevent.h:166
namespace ns_BSTEventSource_FusionCoreConsumed_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_FusionCoreConsumed(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_FusionCoreConsumed(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_FusionCoreConsumed_Event_UnregisterSink

// @f4 0x140ef6fe0  bscore/bstevent.h:166
namespace ns_BSTEventSource_FusionCoreEjected_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_FusionCoreEjected(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_FusionCoreEjected(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_FusionCoreEjected_Event_UnregisterSink

// @f4 0x140ef7180  bscore/bstevent.h:166
namespace ns_BSTEventSource_HolotapeStateChanged_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_HolotapeStateChanged(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_HolotapeStateChanged(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_HolotapeStateChanged_Event_UnregisterSink

// @f4 0x140ef7320  bscore/bstevent.h:166
namespace ns_BSTEventSource_InvestmentMade_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_InvestmentMade(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock              mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t                 cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_InvestmentMade(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_InvestmentMade_Event_UnregisterSink

// @f4 0x140ef74c0  bscore/bstevent.h:166
namespace ns_BSTEventSource_ItemCrafted_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_ItemCrafted_Event {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_ItemCrafted_Event_UnregisterSink(BSTEventSource_ItemCrafted_Event* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_ItemCrafted_Event_UnregisterSink

// @f4 0x140ef7660  bscore/bstevent.h:166
namespace ns_BSTEventSource_ItemPickpocketed_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_ItemPickpocketed_Event {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_ItemPickpocketed(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_ItemPickpocketed_Event_UnregisterSink(BSTEventSource_ItemPickpocketed_Event* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_ItemPickpocketed(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_ItemPickpocketed_Event_UnregisterSink

// @f4 0x140ef7800  bscore/bstevent.h:166
namespace ns_BSTEventSource_ItemSteal_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_ItemSteal_Event {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_ItemSteal_Event_UnregisterSink(BSTEventSource_ItemSteal_Event* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_ItemSteal_Event_UnregisterSink

// @f4 0x140ef79a0  bscore/bstevent.h:166
namespace ns_BSTEventSource_JailEscape_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_JailEscape_Event {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_RemoveFast(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_JailEscape_Event_UnregisterSink(BSTEventSource_JailEscape_Event* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_RemoveFast(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_JailEscape_Event_UnregisterSink

// @f4 0x140ef7b40  bscore/bstevent.h:166
namespace ns_BSTEventSource_Jailing_Event_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct BSTEventSource_Jailing_Event
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_Jailing_Event_UnregisterSink(BSTEventSource_Jailing_Event* source, void* pSink)
{
    if (!pSink)
        return;
    BSSpinLock_Lock(&source->mLock, 0);
    if (source->cNotifying > 0)
    {
        SinkArray* list = &source->pPendingUnregistersA;
        if (source->pPendingUnregistersA.Find(pSink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = pSink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(pSink);
        if (found != 0xFFFFFFFF)
            BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pPendingRegistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingRegistersA.RemoveAt(index);
    uint32_t count = source->mLock.lockCount;
    if (count - 1 == 0)
    {
        source->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->mLock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_Jailing_Event_UnregisterSink

// @f4 0x140ef7ce0  bscore/bstevent.h:166
namespace ns_BSTEventSource_JunkItemFound_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_JunkItemFound_Event {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_JunkItemFound(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_JunkItemFound_Event_UnregisterSink(BSTEventSource_JunkItemFound_Event* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_JunkItemFound(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_JunkItemFound_Event_UnregisterSink

// @f4 0x140ef7e80  bscore/bstevent.h:166
namespace ns_BSTEventSource_LevelIncrease_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_LevelIncrease_Event {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_LevelIncrease(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_LevelIncrease_Event_UnregisterSink(BSTEventSource_LevelIncrease_Event* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_LevelIncrease(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_LevelIncrease_Event_UnregisterSink

// @f4 0x140ef8020  bscore/bstevent.h:166
namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_LocationMarkerArrayUpdate_Event {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_LocationMarkerArrayUpdate(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_LocationMarkerArrayUpdate_Event_UnregisterSink(BSTEventSource_LocationMarkerArrayUpdate_Event* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_LocationMarkerArrayUpdate(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_LocationMarkerArrayUpdate_Event_UnregisterSink

// @f4 0x140ef81c0  bscore/bstevent.h:166
namespace ns_BSTEventSource_MineDisarmed_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_MineDisarmed(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_MineDisarmed(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_MineDisarmed_Event_UnregisterSink

// @f4 0x140ef8360  bscore/bstevent.h:166
namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_MysteriousStrangerVisits(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_MysteriousStrangerVisits(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_MysteriousStrangerVisits_Event_UnregisterSink

// @f4 0x140ef8500  bscore/bstevent.h:166
namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerActiveEffectChanged(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerActiveEffectChanged(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_PlayerActiveEffectChanged_Event_UnregisterSink

// @f4 0x140ef86a0  bscore/bstevent.h:166
namespace ns_BSTEventSource_PlayerAddicted_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerAddicted(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerAddicted(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_PlayerAddicted_Event_UnregisterSink

// @f4 0x140ef8840  bscore/bstevent.h:166
namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerCharacterQuestEvent(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerCharacterQuestEvent(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_PlayerCharacterQuestEvent_Event_UnregisterSink

// @f4 0x140ef89e0  bscore/bstevent.h:166
namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerDifficultySettingChanged(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerDifficultySettingChanged(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_PlayerDifficultySettingChanged_Event_UnregisterSink

// @f4 0x140ef8b80  bscore/bstevent.h:166
namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerInDialogueChanged(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerInDialogueChanged(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_PlayerInDialogueChanged_Event_UnregisterSink

// @f4 0x140ef8d20  bscore/bstevent.h:166
namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PlayerLifeStateChanged(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PlayerLifeStateChanged(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_PlayerLifeStateChanged_Event_UnregisterSink

// @f4 0x140ef8ec0  bscore/bstevent.h:166
namespace ns_BSTEventSource_PoisonedWeapon_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_PoisonedWeapon(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_PoisonedWeapon(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_PoisonedWeapon_Event_UnregisterSink

// @f4 0x140ef9060  bscore/bstevent.h:166
namespace ns_BSTEventSource_RelationshipChange_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_RelationshipChange(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_RelationshipChange(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_RelationshipChange_Event_UnregisterSink

// @f4 0x140ef9200  bscore/bstevent.h:166
namespace ns_BSTEventSource_RicochetHit_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_RemoveFast(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_RicochetHit_Event_UnregisterSink

// @f4 0x140ef93a0  bscore/bstevent.h:166
namespace ns_BSTEventSource_SandmanKill_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_RemoveFast(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_RemoveFast(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_SandmanKill_Event_UnregisterSink

// @f4 0x140ef9540  bscore/bstevent.h:166
namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_SpeechChallengeSucceeded(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_SpeechChallengeSucceeded(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_SpeechChallengeSucceeded_Event_UnregisterSink

// @f4 0x140ef96e0  bscore/bstevent.h:166
namespace ns_BSTEventSource_TerminalHacked_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_TerminalHacked(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_TerminalHacked(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_TerminalHacked_Event_UnregisterSink

// @f4 0x140ef9880  bscore/bstevent.h:166
namespace ns_BSTEventSource_TravelMarkerStateChange_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_TravelMarkerStateChange(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_TravelMarkerStateChange(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_TravelMarkerStateChange_Event_UnregisterSink

// @f4 0x140ef9a20  bscore/bstevent.h:166
namespace ns_BSTEventSource_WeaponAttack_Event_UnregisterSink {
extern "C" {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_WeaponAttack(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    long count = static_cast<long>(lock.lockCount);
    if (count - 1 == 0) {
        lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock.lockCount, 0, count);
    } else {
        _InterlockedDecrement((long*)&lock.lockCount);
    }
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock mLock;
    BSTArray<BSTEventSink*> pSinksA;
    BSTArray<BSTEventSink*> pPendingRegistersA;
    BSTArray<BSTEventSink*> pPendingUnregistersA;
    uint8_t cNotifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void UnregisterSink(BSTEventSink* sink);
};

void BSTEventSource::UnregisterSink(BSTEventSink* pSink) {
    if (!pSink) {
        return;
    }

    LockSpinLock(mLock);

    if (cNotifying > 0) {
        if (pPendingUnregistersA.Find(pSink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pPendingUnregistersA.Push(pSink);
        }
    } else {
        uint32_t sinkIdx = pSinksA.Find(pSink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            BSTArray_RemoveFast_WeaponAttack(&pSinksA, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pPendingRegistersA.Find(pSink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pPendingRegistersA.RemoveFast(regIdx);
    }

    UnlockSpinLock(mLock);
}
}   // namespace ns_BSTEventSource_WeaponAttack_Event_UnregisterSink

// @f4 0x140ef9bc0  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_PlayerAutoAimActorEvent {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_BSTValueRequestEvent_PlayerAutoAimActorEvent {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_PlayerAutoAimActorEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_PlayerAutoAimActorEvent(BSTEventSource_BSTValueRequestEvent_PlayerAutoAimActorEvent* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_BSTValueRequestEvent_PlayerAutoAimActorEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_UnregisterSink_PlayerAutoAimActorEvent

// @f4 0x140ef9d60  bscore/bstevent.h:166
namespace ns_BSTEventSource_UnregisterSink_PlayerCommandTypeEvent {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent {
    BSSpinLock mLock;
    ListedObjectArray pSinksA;
    ListedObjectArray pPendingRegistersA;
    ListedObjectArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BSTValueRequestEvent_PlayerCommandTypeEvent(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_UnregisterSink_PlayerCommandTypeEvent(BSTEventSource_BSTValueRequestEvent_PlayerCommandTypeEvent* lists, ListedObject* pSink)
{
    if (!pSink) {
        return;
    }
    BSSpinLock_Lock(&lists->mLock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->cNotifying > 0) {
        ListedObjectArray& deferred = lists->pPendingUnregistersA;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = pSink;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->pSinksA;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == pSink) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_BSTValueRequestEvent_PlayerCommandTypeEvent(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pPendingRegistersA;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == pSink) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->mLock.lockCount;
    if (lockCount - 1 == 0) {
        lists->mLock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->mLock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->mLock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_UnregisterSink_PlayerCommandTypeEvent

// @f4 0x140ef9f00  game/ai/PlayerCharacter.h:1506
namespace ns_PlayerCharacter_UpdateCharacterControllerSimulationSettings {
class PlayerCharacter;

// src: RTTI (slot 210 of PlayerCharacter's vtable). It does nothing (an empty virtual function).
void PlayerCharacter_UpdateCharacterControllerSimulationSettings(PlayerCharacter* object)
{
}
}   // namespace ns_PlayerCharacter_UpdateCharacterControllerSimulationSettings

// @f4 0x140ef9f10  game/ai/PlayerCharacter.h:682
namespace ns_PlayerCharacter_UpdateCombat {
class PlayerCharacter;

// src: RTTI (slot 255 of PlayerCharacter's vtable). It does nothing (an empty virtual function).
void PlayerCharacter_UpdateCombat(PlayerCharacter* object)
{
}
}   // namespace ns_PlayerCharacter_UpdateCombat

// @f4 0x140ef9f20  game/ai/PlayerCharacter.h:1504
// Does nothing (an empty override or callback).
void PlayerCharacter_UpdateCombatControllerSettings()
{
}

// @f4 0x140ef9f30  game/ai/PlayerCharacter.h:1505
namespace ns_PlayerCharacter_UpdateFadeSettings {
// Does nothing (an empty override or callback).
void PlayerCharacter_UpdateFadeSettings()
{
}
}   // namespace ns_PlayerCharacter_UpdateFadeSettings

// @f4 0x140ef9f40  bscore/BSTArray.inl:276
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_begin {
struct BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x8];
    uint32_t iSize;
};

uint64_t* BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_begin(BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16* object, uint64_t* result)
{
    if (object->iSize == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_begin

// @f4 0x140ef9f70  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_BGSActorCellEvent__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_BGSActorCellEvent__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_begin

// @f4 0x140ef9f90  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_BGSActorDeathEvent__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_BGSActorDeathEvent__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_begin

// @f4 0x140ef9fb0  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_BobbleheadCollected {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_BobbleheadCollected_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_BobbleheadCollected(BSTArray_BSTEventSink_BobbleheadCollected_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_BobbleheadCollected

// @f4 0x140ef9fd0  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_Bounty_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_Bounty_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_begin

// @f4 0x140ef9ff0  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_ChestLooted_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_ChestLooted_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa010  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_CorpseEaten_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_CorpseEaten_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa030  bscore/BSTArray.inl:286
// A value that is only valid while its guard is nonzero.
struct GuardedValue
{
    __int64 pBuffer;      // 0x00
    char pad[0x08];     // 0x08
    int iSize;          // 0x10
};

// Copies the guarded value into *out (or zero when the guard is clear) and returns out.
__int64* BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_begin(GuardedValue* obj, __int64* out)
{
    if (obj->iSize == 0)
    {
        *out = 0;
    }
    else
    {
        *out = obj->pBuffer;
    }
    return out;
}

// @f4 0x140efa050  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_CustomMarkerUpdate {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_CustomMarkerUpdate_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_CustomMarkerUpdate(BSTArray_BSTEventSink_CustomMarkerUpdate_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_CustomMarkerUpdate

// @f4 0x140efa070  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_DaysJailed_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_DaysJailed_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa090  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_FatmanDeaths_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_FatmanDeaths_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa0b0  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_FinePaid_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_FinePaid_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa0d0  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_FirstThirdPersonSwitch {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_FirstThirdPersonSwitch_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_FirstThirdPersonSwitch(BSTArray_BSTEventSink_FirstThirdPersonSwitch_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_FirstThirdPersonSwitch

// @f4 0x140efa0f0  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_FusionCoreConsumed {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_FusionCoreConsumed_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_FusionCoreConsumed(BSTArray_BSTEventSink_FusionCoreConsumed_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_FusionCoreConsumed

// @f4 0x140efa110  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_FusionCoreEjected {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_FusionCoreEjected_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_FusionCoreEjected(BSTArray_BSTEventSink_FusionCoreEjected_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_FusionCoreEjected

// @f4 0x140efa130  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_HolotapeStateChanged {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_HolotapeStateChanged_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_HolotapeStateChanged(BSTArray_BSTEventSink_HolotapeStateChanged_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_HolotapeStateChanged

// @f4 0x140efa150  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_InvestmentMade_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_InvestmentMade_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa170  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_begin {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct BSTArray_BSTEventSink_ItemCrafted_Event__ptr {
    void* pBuffer;       // +0x00
    void* unk08;       // +0x08
    uint32_t iSize;      // +0x10
};

void* BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_ItemCrafted_Event__ptr* self, void** dst)
{
    if (self->iSize == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->pBuffer;
    return dst;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa190  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_ItemPickpocketed_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_ItemPickpocketed_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa1b0  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_ItemSteal_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_ItemSteal_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa1d0  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_JailEscape_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_JailEscape_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa1f0  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_Jailing_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_Jailing_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa210  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_JunkItemFound_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_JunkItemFound_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa230  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_LevelIncrease_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_LevelIncrease_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa250  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_LocationMarkerArrayUpdate {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_LocationMarkerArrayUpdate_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_LocationMarkerArrayUpdate(BSTArray_BSTEventSink_LocationMarkerArrayUpdate_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_LocationMarkerArrayUpdate

// @f4 0x140efa270  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_MineDisarmed_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_MineDisarmed_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa290  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_MysteriousStrangerVisits {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_MysteriousStrangerVisits_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_MysteriousStrangerVisits(BSTArray_BSTEventSink_MysteriousStrangerVisits_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_MysteriousStrangerVisits

// @f4 0x140efa2b0  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_PlayerActiveEffectChanged {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_PlayerActiveEffectChanged_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_PlayerActiveEffectChanged(BSTArray_BSTEventSink_PlayerActiveEffectChanged_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerActiveEffectChanged

// @f4 0x140efa2d0  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_PlayerAddicted_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_PlayerAddicted_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa2f0  bscore/BSTArray.inl:286
struct Obj { void* pBuffer; uint8_t unknown8[8]; uint32_t iSize; };
// Writes the held pointer to out when the count is nonzero, else null.
void** BSTArray_begin_PlayerCharacterQuestEvent(Obj* a, void** out)
{
    if (a->iSize == 0) {
        *out = 0;
        return out;
    }
    *out = a->pBuffer;
    return out;
}

// @f4 0x140efa310  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_PlayerDifficultySettingChanged {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_PlayerDifficultySettingChanged_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_PlayerDifficultySettingChanged(BSTArray_BSTEventSink_PlayerDifficultySettingChanged_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerDifficultySettingChanged

// @f4 0x140efa330  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_PlayerInDialogueChanged {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_PlayerInDialogueChanged_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_PlayerInDialogueChanged(BSTArray_BSTEventSink_PlayerInDialogueChanged_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerInDialogueChanged

// @f4 0x140efa350  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_PlayerLifeStateChanged {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_PlayerLifeStateChanged_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_PlayerLifeStateChanged(BSTArray_BSTEventSink_PlayerLifeStateChanged_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerLifeStateChanged

// @f4 0x140efa370  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_PoisonedWeapon_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_PoisonedWeapon_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa390  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_RelationshipChange {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_RelationshipChange_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_RelationshipChange(BSTArray_BSTEventSink_RelationshipChange_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_RelationshipChange

// @f4 0x140efa3b0  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_RicochetHit_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_RicochetHit_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa3d0  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_SandmanKill_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_SandmanKill_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa3f0  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_SpeechChallengeSucceeded {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_SpeechChallengeSucceeded_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_SpeechChallengeSucceeded(BSTArray_BSTEventSink_SpeechChallengeSucceeded_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_SpeechChallengeSucceeded

// @f4 0x140efa410  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_TerminalHacked_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_TerminalHacked_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa430  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_TravelMarkerStateChange {
struct Entry;

struct Iterator
{
    Entry* current;

    explicit Iterator(Entry* entry) : current(entry) {}
};

struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    Iterator BSTArray_begin_TravelMarkerStateChange() const;
};

Iterator EntryArray::BSTArray_begin_TravelMarkerStateChange() const
{
    if (count == 0)
        return Iterator(0);
    return Iterator(entries);
}
}   // namespace ns_BSTArray_begin_TravelMarkerStateChange

// @f4 0x140efa450  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_WeaponAttack_Event__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_WeaponAttack_Event__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_begin

// @f4 0x140efa470  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_PerkPointIncreaseEvent__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_PerkPointIncreaseEvent__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_begin

// @f4 0x140efa490  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_PositionPlayerEvent__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_begin(BSTArray_BSTEventSink_PositionPlayerEvent__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_begin

// @f4 0x140efa4b0  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_QueueSurvivalBumpDownMessage {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_QueueSurvivalBumpDownMessage__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_QueueSurvivalBumpDownMessage(BSTArray_BSTEventSink_QueueSurvivalBumpDownMessage__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_QueueSurvivalBumpDownMessage

// @f4 0x140efa4d0  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_RevertPlayerCharacterEvent {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_RevertPlayerCharacterEvent__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_RevertPlayerCharacterEvent(BSTArray_BSTEventSink_RevertPlayerCharacterEvent__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_RevertPlayerCharacterEvent

// @f4 0x140efa4f0  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_HUDExperienceUpdateEvent {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_HUDExperienceUpdateEvent__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_HUDExperienceUpdateEvent(BSTArray_BSTEventSink_HUDExperienceUpdateEvent__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_HUDExperienceUpdateEvent

// @f4 0x140efa510  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_PlayerAutoAimActorEvent {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTEventSink_PlayerAutoAimActorEvent__ptr {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_PlayerAutoAimActorEvent(BSTArray_BSTEventSink_PlayerAutoAimActorEvent__ptr* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_PlayerAutoAimActorEvent

// @f4 0x140efa530  bscore/BSTArray.inl:286
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_begin {

extern "C" uint64_t* BSTArray_Actor_BSScrapArrayAllocator_begin(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_begin

// @f4 0x140efa550  bscore/BSTArray.inl:286
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
    uint8_t unknown010[0x18];
    uint32_t iSize;
};

uint64_t* BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_begin(TaggedPointer* object, uint64_t* result)
{
    if (object->iSize == 0)
    {
        *result = 0;
        return result;
    }
    if ((object->flags & 0x80000000u) != 0)
        *result = (uint64_t)&object->value;
    else
        *result = (uint64_t)object->value;
    return result;
}

// @f4 0x140efa580  bscore/BSTArray.inl:286
namespace ns_BSTArray_begin_TESObjectREFR {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_begin_TESObjectREFR(BSTArray* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_begin_TESObjectREFR

// @f4 0x140efa5a0  bscore/BSTArray.inl:286
namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BSTTuple_NiPointer_NiLight_bool {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_begin(BSTArray_BSTTuple_NiPointer_NiLight_bool* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_begin

// @f4 0x140efa5c0  bscore/BSTArray.inl:276
namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct BSTArray_BGSInstancedQuestObjective {
    void* pBuffer;
    int unused08;
    int unused0c;
    int iSize;
};

void* BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_begin(BSTArray_BGSInstancedQuestObjective* self, void* out)
{
    if (self->iSize == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->pBuffer;
    return out;
}
}   // namespace ns_BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_begin

// @f4 0x140efa5e0  bscore/BSTArray.inl:297
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_end {
// A pointer into the array, returned by value.
struct Iterator
{
    Iterator(uint32_t* p) : current(p) {}
    uint32_t* current;
};

// A small array: inline storage while bit 31 of the header is set.
struct BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16
{
    Iterator BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_end() const; // end()

    uint32_t* Data() const { return (header & 0x80000000) ? (uint32_t*)&heap : heap; }

    uint32_t  header; // 0x00
    uint32_t* heap;   // 0x08
    uint8_t   unk10[8];
    uint32_t  iSize;   // 0x18
};

Iterator BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16::BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_end() const
{
    if (!iSize)
    {
        return Iterator(NULL);
    }
    return Iterator(Data() + iSize);
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_16_end

// @f4 0x140efa620  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_BGSActorCellEvent_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efa650  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_BGSActorDeathEvent_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efa680  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_BobbleheadCollected {
extern "C" uint64_t* BSTArray_end_BobbleheadCollected(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_BobbleheadCollected

// @f4 0x140efa6b0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efa6e0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_ChestLooted_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efa710  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_CorpseEaten_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efa740  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_end {
extern "C" uint64_t* BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_CriticalHitEvent_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa770  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_CustomMarkerUpdate_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efa7a0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_DaysJailed_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efa7d0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_FatmanDeaths_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efa800  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_end {
extern "C" uint64_t* BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_FinePaid_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa830  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_FirstThirdPersonSwitch(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efa860  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_FusionCoreConsumed_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efa890  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_FusionCoreEjected_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efa8c0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_HolotapeStateChanged(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efa8f0  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_end {
extern "C" uint64_t* BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_InvestmentMade_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa920  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_ItemCrafted_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efa950  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_ItemPickpocketed_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efa980  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_ItemSteal_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efa9b0  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_end {
extern "C" uint64_t* BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_JailEscape_Event_BSTArrayHeapAllocator_end

// @f4 0x140efa9e0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_Jailing_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efaa10  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_JunkItemFound_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efaa40  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_LevelIncrease_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efaa70  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_LocationMarkerArrayUpdate {
extern "C" uint64_t* BSTArray_end_LocationMarkerArrayUpdate(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_LocationMarkerArrayUpdate

// @f4 0x140efaaa0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_MineDisarmed_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efaad0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_MysteriousStrangerVisits(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efab00  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_PlayerActiveEffectChanged(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efab30  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_end {
extern "C" uint64_t* BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_PlayerAddicted_Event_BSTArrayHeapAllocator_end

// @f4 0x140efab60  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_PlayerCharacterQuestEvent(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efab90  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_PlayerDifficultySettingChanged(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efabc0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_PlayerInDialogueChanged(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efabf0  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_PlayerLifeStateChanged {
extern "C" uint64_t* BSTArray_end_PlayerLifeStateChanged(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_PlayerLifeStateChanged

// @f4 0x140efac20  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_PoisonedWeapon_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efac50  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_RelationshipChange_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efac80  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_RicochetHit_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efacb0  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_end {
extern "C" uint64_t* BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_SandmanKill_Event_BSTArrayHeapAllocator_end

// @f4 0x140eface0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_SpeechChallengeSucceeded(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efad10  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_TerminalHacked_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efad40  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_TravelMarkerStateChange(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efad70  bscore/BSTArray.inl:308
namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_end {
extern "C" uint64_t* BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponAttack_Event_BSTArrayHeapAllocator_end

// @f4 0x140efada0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_PerkPointIncreaseEvent_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efadd0  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_PositionPlayerEvent_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efae00  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_end_QueueSurvivalBumpDownMessage(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efae30  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_RevertPlayerCharacterEvent {
extern "C" uint64_t* BSTArray_end_RevertPlayerCharacterEvent(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_RevertPlayerCharacterEvent

// @f4 0x140efae60  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_HUDExperienceUpdateEvent_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efae90  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTEventSink_PlayerAutoAimActorEvent_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}

// @f4 0x140efaec0  bscore/BSTArray.inl:308
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_end {
struct BSTArray_Actor_ptr_BSScrapArrayAllocator {
    uint64_t pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t field_0x14;
    uint32_t iSize;
};

extern "C" void* BSTArray_Actor_BSScrapArrayAllocator_end(BSTArray_Actor_ptr_BSScrapArrayAllocator* self, void* dest) {
    uint32_t count = self->iSize;

    if (count == 0) {
        *(void**)dest = nullptr;
    } else {
        void* base = self->pBuffer;
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *(void**)dest = (static_cast<uint8_t*>(base) + offset);
    }

    return dest;
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_end

// @f4 0x140efaef0  bscore/BSTArray.inl:308
struct SmallBufferArray {
    uint32_t flags;
    uint32_t unk04;
    char* data;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t iSize;
};

void** BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_end(SmallBufferArray* a1, void** out) {
    uint32_t n = a1->iSize;
    if (n == 0) {
        *out = nullptr;
        return out;
    }
    char* p;
    if (a1->flags & 0x80000000u) {
        p = reinterpret_cast<char*>(&a1->data);
    } else {
        p = a1->data;
    }
    size_t idx = n;
    p += idx * 8;
    *out = p;
    return out;
}

// @f4 0x140efaf30  bscore/BSTArray.inl:308
namespace ns_BSTArray_end_BSPointerHandle {
extern "C" uint64_t* BSTArray_end_BSPointerHandle(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_end_BSPointerHandle

// @f4 0x140efaf60  bscore/BSTArray.inl:308
extern "C" uint64_t* BSTArray_BSTTuple_NiPointer_NiLight_bool_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}

// @f4 0x140efaf80  bscore/BSTArray.inl:297
extern "C" uint64_t* BSTArray_BGSInstancedQuestObjective_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t offset = static_cast<uint64_t>(count) << 4;
        *dest = self->unk_0x00 + offset;
    }

    return dest;
}

// @f4 0x140efafa0  Havok/behavior/behavior/character/hkbCharacter.inl:35
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_nearbyCharacters_m_data;
    uint64_t unk18;
    uint64_t m_userData;
    uint64_t unk28;
    uint64_t m_generatorOutput;
    uint64_t m_name;
    uint64_t m_ragdollDriver;
    uint64_t m_ragdollInterface;
    uint64_t m_characterControllerDriver;
    void* m_footIkDriver;
};

void* hkbCharacter_getFootIkDriver(UnkObject* self) {
    return self->m_footIkDriver;
}

// @f4 0x140efafb0  Havok/common/base/math/vector/hkVector4f.inl:961
namespace ns_hkVector4f_sub3clobberW {
// src: reasoned - subtracts corresponding vector lanes from the destination.
void SubtractVectorInPlace(__m128* destination, const __m128* a)
{
    *destination = _mm_sub_ps(*destination, *a);
}
}   // namespace ns_hkVector4f_sub3clobberW

// @f4 0x140efafc0  Havok/common/base/math/vector/sse/hkssevector4.inl:697
namespace ns_hkVector4f_subXYZ {
// src: reasoned - subtracts corresponding vector lanes from the destination.
void SubtractVectorInPlace(__m128* destination, const __m128* xyz)
{
    *destination = _mm_sub_ps(*destination, *xyz);
}
}   // namespace ns_hkVector4f_subXYZ

// @f4 0x140efafd0  Havok/common/base/types/hkrefptr.inl:127
namespace ns_hkRefPtr_hkbFootIkDriver_val {
hkbFootIkDriver* hkRefPtr_hkbFootIkDriver_val(const layout::hkRefPtr_hkbFootIkDriver* value)
{
    return value->m_pntr;
}
}   // namespace ns_hkRefPtr_hkbFootIkDriver_val

// @f4 0x140efafe0  Havok/common/base/types/hkrefptr.inl:127
__int64 hkRefPtr_hknpBSMouseSpringAction_val(const __int64* value)
{
    return *value;
}

// @f4 0x142aa9b40  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PlayerCharacter

// @f4 0x142aa9b70  bsmain/bspointerhandlemanager.h:614
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerCharacter {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerCharacter()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_PlayerCharacter

// @f4 0x142aa9b80  bscore/BSTScatterTable.h:163
extern float Scaleform_Render_Matrix3x4_float_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Scaleform_Render_Matrix3x4_float_Identity[row][col] = 0.0f;
    Scaleform_Render_Matrix3x4_float_Identity[0][0] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[1][1] = 1.0f;
    Scaleform_Render_Matrix3x4_float_Identity[2][2] = 1.0f;
}

// @f4 0x142aa9bd0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCharacter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCharacter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCharacter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCharacter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCharacter

// @f4 0x142aa9be0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCharacter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCharacter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCharacter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCharacter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCharacter

// @f4 0x142aa9bf0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter

// @f4 0x142aa9c00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerCharacter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerCharacter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerCharacter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerCharacter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerCharacter

// @f4 0x142aa9c10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter

// @f4 0x142aa9c20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCharacter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCharacter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCharacter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCharacter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCharacter

// @f4 0x142aa9c30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerCharacter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerCharacter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerCharacter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerCharacter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerCharacter

// @f4 0x142aa9c40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerCharacter {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerCharacter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerCharacter()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerCharacter);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerCharacter

// @f4 0x142aa9c50  game/ai/PlayerCharacter.cpp:475
namespace ns_init_PlayerCharacter_hPrisonContainer {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int PlayerCharacter_hPrisonContainer;

void init_PlayerCharacter_hPrisonContainer()
{
	PlayerCharacter_hPrisonContainer = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_PlayerCharacter_hPrisonContainer

// @f4 0x142aa9c60  bsmain/BSAttachTechniques.h:86
namespace ns_init_BSAttachTechniques_AttachTechniqueM_PlayerCharacter {
void atexit_BSAttachTechniques_AttachTechniqueM_PlayerCharacter();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSAttachTechniques_AttachTechniqueM_PlayerCharacter()
{
    atexit_atonexit(atexit_BSAttachTechniques_AttachTechniqueM_PlayerCharacter);
}
}   // namespace ns_init_BSAttachTechniques_AttachTechniqueM_PlayerCharacter

// @f4 0x142aa9c70  game/ai/PlayerCharacter.cpp:12762
namespace ns_init_CrimeGoldMapLock {
extern unsigned char CrimeGoldMapLock[];
void BSReadWriteLock_ctor(void*);

void init_CrimeGoldMapLock()
{
    BSReadWriteLock_ctor(CrimeGoldMapLock);
}
}   // namespace ns_init_CrimeGoldMapLock

// @f4 0x142aa9c80  game/ai/PlayerCharacter.cpp:14667
extern int CurrentSayOnceInfosMapLock_uiLockCount;

void init_CurrentSayOnceInfosMapLock()
{
    CurrentSayOnceInfosMapLock_uiLockCount = 0;
}

// @f4 0x142aa9c90  bscore/bscoremath.h:47
namespace ns_init_DEG_15_PlayerCharacter {
extern float DEG_1_PlayerCharacter;
extern float DEG_15_PlayerCharacter;

void init_DEG_15_PlayerCharacter()
{
	DEG_15_PlayerCharacter = 15.0f * DEG_1_PlayerCharacter;
}
}   // namespace ns_init_DEG_15_PlayerCharacter

// @f4 0x142aa9cb0  bscore/bscoremath.h:56
namespace ns_init_DEG_180_PlayerCharacter {
extern float DEG_1_PlayerCharacter;
extern float DEG_180_PlayerCharacter;

void init_DEG_180_PlayerCharacter()
{
	DEG_180_PlayerCharacter = 180.0f * DEG_1_PlayerCharacter;
}
}   // namespace ns_init_DEG_180_PlayerCharacter

// @f4 0x142aa9cd0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_PlayerCharacter {
extern float DEG_TO_RAD_PlayerCharacter;
extern float DEG_1_PlayerCharacter;

void init_DEG_1_PlayerCharacter()
{
    DEG_1_PlayerCharacter = DEG_TO_RAD_PlayerCharacter;
}
}   // namespace ns_init_DEG_1_PlayerCharacter

// @f4 0x142aa9cf0  bscore/bscoremath.h:58
namespace ns_init_DEG_360_PlayerCharacter {
extern float DEG_1_PlayerCharacter;
extern float DEG_360_PlayerCharacter;

void init_DEG_360_PlayerCharacter()
{
	DEG_360_PlayerCharacter = 360.0f * DEG_1_PlayerCharacter;
}
}   // namespace ns_init_DEG_360_PlayerCharacter

// @f4 0x142aa9d10  bscore/bscoremath.h:49
namespace ns_init_DEG_45_PlayerCharacter {
extern float DEG_1_PlayerCharacter;
extern float DEG_45_PlayerCharacter;

void init_DEG_45_PlayerCharacter()
{
	DEG_45_PlayerCharacter = 45.0f * DEG_1_PlayerCharacter;
}
}   // namespace ns_init_DEG_45_PlayerCharacter

// @f4 0x142aa9d30  bscore/bscoremath.h:52
namespace ns_init_DEG_90_PlayerCharacter {
extern float DEG_1_PlayerCharacter;
extern float DEG_90_PlayerCharacter;

void init_DEG_90_PlayerCharacter()
{
	DEG_90_PlayerCharacter = 90.0f * DEG_1_PlayerCharacter;
}
}   // namespace ns_init_DEG_90_PlayerCharacter

// @f4 0x142aa9d50  game/ai/PlayerCharacter.cpp:17439
namespace ns_init_SpellExpiredFeedback_DataA {
extern unsigned char SpellExpiredFeedback_DataA_iSize[];
void BSTArrayBase_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_SpellExpiredFeedback_DataA();

void init_SpellExpiredFeedback_DataA()
{
    BSTArrayBase_ctor(SpellExpiredFeedback_DataA_iSize);
    atexit_atonexit(atexit_SpellExpiredFeedback_DataA);
}
}   // namespace ns_init_SpellExpiredFeedback_DataA

// @f4 0x142aa9d70  bsanimation/BSSubGraphDataTypes.h:71
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PlayerCharacter {
extern unsigned char EmptyIdentifierSC_PlayerCharacter[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PlayerCharacter()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PlayerCharacter, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PlayerCharacter

// @f4 0x142aa9d80  game/ai/PlayerCharacter.cpp:16998
extern int BGSEquipIndex_INVALID;
extern int PerkUtilities_GrenadeEquipIndex;

void init_PerkUtilities_GrenadeEquipIndex()
{
	PerkUtilities_GrenadeEquipIndex = BGSEquipIndex_INVALID;
}

// @f4 0x142aa9d90  game/ai/PlayerCharacter.cpp:17001
namespace ns_init_PerkUtilities_GrenadeTrajectoryNameC {
class BSFixedString;

extern BSFixedString GrenadeTrajectoryNameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_PerkUtilities_GrenadeTrajectoryNameC();

// src: The initializer's string literal supplies the name.
void InitializeGrenadeTrajectoryFixedString()
{
    BSFixedString_ctor_char(&GrenadeTrajectoryNameC, "GrenadeTrajectory");
    atexit_atonexit(atexit_PerkUtilities_GrenadeTrajectoryNameC);
}
}   // namespace ns_init_PerkUtilities_GrenadeTrajectoryNameC

// @f4 0x142aa9dc0  game/ai/PlayerCharacter.cpp:16845
void atexit_atonexit(void (*)());
void atexit_PerkUtilities_HighlightedObjectMap();

void init_PerkUtilities_HighlightedObjectMap()
{
    atexit_atonexit(atexit_PerkUtilities_HighlightedObjectMap);
}

// @f4 0x142aa9dd0  game/ai/PlayerCharacter.cpp:14130
extern int MapMarkerLock_uiLockCount;

void init_MapMarkerLock()
{
    MapMarkerLock_uiLockCount = 0;
}

// @f4 0x142aa9de0  game/ai/PlayerCharacter.cpp:673
namespace ns_init_NeckBoneNameG {
class BSFixedString;

extern BSFixedString NeckBoneNameG;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_NeckBoneNameG();
extern int atexit_atonexit(void (*cleanup)());

void init_NeckBoneNameG()
{
    BSFixedString_ctor_char(&NeckBoneNameG, "Neck");
    atexit_atonexit(atexit_NeckBoneNameG);
}
}   // namespace ns_init_NeckBoneNameG

// @f4 0x142aa9e10  game/ai/PlayerCharacter.cpp:17440
namespace ns_init_SpellExpiredFeedback_RWLock {
extern unsigned char SpellExpiredFeedback_RWLock[];
void BSReadWriteLock_ctor(void*);

void init_SpellExpiredFeedback_RWLock()
{
    BSReadWriteLock_ctor(SpellExpiredFeedback_RWLock);
}
}   // namespace ns_init_SpellExpiredFeedback_RWLock

// @f4 0x142aa9fa0  game/ai/PlayerCharacter.cpp:508
namespace ns_init_bDialogueCameraDrawDebug {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bDialogueCameraDrawDebug;   // INISetting "bDialogueCameraDrawDebug:Interface"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bDialogueCameraDrawDebug();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDialogueCameraDrawDebug:Interface": registers it with the INISettingCollection.
// src: STRING "bDialogueCameraDrawDebug:Interface" (the key of the setting at bDialogueCameraDrawDebug)
void InitINISetting_bDialogueCameraDrawDebug_Interface()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bDialogueCameraDrawDebug);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bDialogueCameraDrawDebug);
}
}   // namespace ns_init_bDialogueCameraDrawDebug

// @f4 0x142aaa2a0  game/ai/PlayerCharacter.cpp:11960
namespace ns_init_bLowHealthIModEnabled {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bLowHealthIModEnabled;   // INISetting "bLowHealthIModEnabled:Display"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bLowHealthIModEnabled();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bLowHealthIModEnabled:Display": registers it with the INISettingCollection.
// src: STRING "bLowHealthIModEnabled:Display" (the key of the setting at bLowHealthIModEnabled)
void InitINISetting_bLowHealthIModEnabled_Display()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bLowHealthIModEnabled);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bLowHealthIModEnabled);
}
}   // namespace ns_init_bLowHealthIModEnabled

// @f4 0x142aaa360  game/ai/PlayerCharacter.cpp:500
namespace ns_init_bPlayDialogueRotationsS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bPlayDialogueRotationsS;   // INISetting "bPlayDialogueRotations:Dialogue"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bPlayDialogueRotationsS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPlayDialogueRotations:Dialogue": registers it with the INISettingCollection.
// src: STRING "bPlayDialogueRotations:Dialogue" (the key of the setting at bPlayDialogueRotationsS)
void InitINISetting_bPlayDialogueRotations_Dialogue()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bPlayDialogueRotationsS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bPlayDialogueRotationsS);
}
}   // namespace ns_init_bPlayDialogueRotationsS

// @f4 0x142aaa3c0  game/ai/PlayerCharacter.cpp:9560
namespace ns_init_bPlayerGrabThrowEnable {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bPlayerGrabThrowEnable;   // INISetting "bPlayerGrabThrowEnable:Gameplay"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bPlayerGrabThrowEnable();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bPlayerGrabThrowEnable:Gameplay": registers it with the INISettingCollection.
// src: STRING "bPlayerGrabThrowEnable:Gameplay" (the key of the setting at bPlayerGrabThrowEnable)
void InitINISetting_bPlayerGrabThrowEnable_Gameplay()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bPlayerGrabThrowEnable);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bPlayerGrabThrowEnable);
}
}   // namespace ns_init_bPlayerGrabThrowEnable

// @f4 0x142aaa660  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerCharacter {
extern float fHk2BSScaleSC_PlayerCharacter;
extern float fBS2HkScaleSC_PlayerCharacter;

float init_bhkConvert_fBS2HkScaleSC_PlayerCharacter()
{
    fBS2HkScaleSC_PlayerCharacter = 1.0f / fHk2BSScaleSC_PlayerCharacter;
    return 1.0f / fHk2BSScaleSC_PlayerCharacter;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_PlayerCharacter

// @f4 0x142aaaae0  game/ai/PlayerCharacter.cpp:11976
namespace ns_init_fLowHealthIModInterval {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fLowHealthIModInterval;
void DestroyINISetting_fLowHealthIModInterval_Display();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fLowHealthIModInterval:Display"
void InitINISetting_fLowHealthIModInterval_Display()
{
    INISettingCollection::Register(&fLowHealthIModInterval, 2.0f);
    atexit_atonexit(DestroyINISetting_fLowHealthIModInterval_Display);
}
}   // namespace ns_init_fLowHealthIModInterval

// @f4 0x142aaaca0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCharacter {
extern float DEG_15_PlayerCharacter;
extern float fMaxAngleToConsiderForwardC_PlayerCharacter;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCharacter()
{
    fMaxAngleToConsiderForwardC_PlayerCharacter = DEG_15_PlayerCharacter;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_PlayerCharacter

// @f4 0x142aaad30  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter {
extern float DEG_15_PlayerCharacter;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter = DEG_15_PlayerCharacter;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_PlayerCharacter

// @f4 0x142aab220  game/ai/PlayerCharacter.cpp:497
namespace ns_init_fPlayerFirstPowerArmorDecelerationDampenTimeS {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fPlayerFirstPowerArmorDecelerationDampenTimeS;
void DestroyINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPlayerFirstPowerArmorDecelerationDampenTime:Controls"
void InitINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls()
{
    INISettingCollection::Register(&fPlayerFirstPowerArmorDecelerationDampenTimeS, 0.1f);
    atexit_atonexit(DestroyINISetting_fPlayerFirstPowerArmorDecelerationDampenTime_Controls);
}
}   // namespace ns_init_fPlayerFirstPowerArmorDecelerationDampenTimeS

// @f4 0x142aab290  game/ai/PlayerCharacter.cpp:9561
namespace ns_init_fPlayerGrabThrowImpulseBase {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fPlayerGrabThrowImpulseBase;
void DestroyINISetting_fPlayerGrabThrowImpulseBase_Gameplay();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPlayerGrabThrowImpulseBase:Gameplay"
void InitINISetting_fPlayerGrabThrowImpulseBase_Gameplay()
{
    INISettingCollection::Register(&fPlayerGrabThrowImpulseBase, 250.0f);
    atexit_atonexit(DestroyINISetting_fPlayerGrabThrowImpulseBase_Gameplay);
}
}   // namespace ns_init_fPlayerGrabThrowImpulseBase

// @f4 0x142aab300  game/ai/PlayerCharacter.cpp:9563
namespace ns_init_fPlayerGrabThrowImpulseMax {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fPlayerGrabThrowImpulseMax;
void DestroyINISetting_fPlayerGrabThrowImpulseMax_Gameplay();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPlayerGrabThrowImpulseMax:Gameplay"
void InitINISetting_fPlayerGrabThrowImpulseMax_Gameplay()
{
    INISettingCollection::Register(&fPlayerGrabThrowImpulseMax, 1000.0f);
    atexit_atonexit(DestroyINISetting_fPlayerGrabThrowImpulseMax_Gameplay);
}
}   // namespace ns_init_fPlayerGrabThrowImpulseMax

// @f4 0x142aab3e0  game/ai/PlayerCharacter.cpp:371
namespace ns_init_fPlayerHealthSaveOnPauseLimit {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fPlayerHealthSaveOnPauseLimit;
void DestroyINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPlayerHealthSaveOnPauseLimit:GamePlay"
void InitINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay()
{
    INISettingCollection::Register(&fPlayerHealthSaveOnPauseLimit, 0.25f);
    atexit_atonexit(DestroyINISetting_fPlayerHealthSaveOnPauseLimit_GamePlay);
}
}   // namespace ns_init_fPlayerHealthSaveOnPauseLimit

// @f4 0x142aab450  game/ai/PlayerCharacter.cpp:490
namespace ns_init_fPlayerThirdAccelerationDampenTimeS {

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_INISettingCollection_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting fPlayerThirdAccelerationDampenTimeS;
void DestroyINISetting_fPlayerThirdAccelerationDampenTime_Controls();
int atexit_atonexit(void (*apFunc)());

// src: STRING "fPlayerThirdAccelerationDampenTime:Controls"
void InitINISetting_fPlayerThirdAccelerationDampenTime_Controls()
{
    INISettingCollection::Register(&fPlayerThirdAccelerationDampenTimeS, 0.25f);
    atexit_atonexit(DestroyINISetting_fPlayerThirdAccelerationDampenTime_Controls);
}
}   // namespace ns_init_fPlayerThirdAccelerationDampenTimeS

// @f4 0x142aab7d0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_PlayerCharacter {
extern float DEG_1_PlayerCharacter;
extern float fSmallAngleS_PlayerCharacter;

void init_Movement_Constants_fSmallAngleS_PlayerCharacter()
{
    fSmallAngleS_PlayerCharacter = DEG_1_PlayerCharacter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_PlayerCharacter

// @f4 0x142aab7f0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerCharacter {
extern float DEG_1_PlayerCharacter;
extern float fSmallAngleSpeedS_PlayerCharacter;

void init_Movement_Constants_fSmallAngleSpeedS_PlayerCharacter()
{
    fSmallAngleSpeedS_PlayerCharacter = DEG_1_PlayerCharacter;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_PlayerCharacter

// @f4 0x142aab9d0  game/ai/PlayerCharacter.cpp:16996
namespace ns_init_PerkUtilities_hGrenadeTrajectory {
extern int BSUntypedPointerHandle_21_5_hNull;
extern int PerkUtilities_hGrenadeTrajectory;

void init_PerkUtilities_hGrenadeTrajectory()
{
	PerkUtilities_hGrenadeTrajectory = BSUntypedPointerHandle_21_5_hNull;
}
}   // namespace ns_init_PerkUtilities_hGrenadeTrajectory

// @f4 0x142aab9e0  game/ai/PlayerCharacter.cpp:671
namespace ns_init_hPipBoyLightGoboTexture {
void atexit_atonexit(void (*)());
void atexit_hPipBoyLightGoboTexture();

void init_hPipBoyLightGoboTexture()
{
    atexit_atonexit(atexit_hPipBoyLightGoboTexture);
}
}   // namespace ns_init_hPipBoyLightGoboTexture

// @f4 0x142aab9f0  game/ai/PlayerCharacter.cpp:355
namespace ns_init_iActorsDismemberedPerFrame {

// INISettingCollection (src: RTTI): the registry the game's INI settings add themselves to.
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the collection singleton
extern Setting iActorsDismemberedPerFrame;                 // a statically initialised INI setting
extern __declspec(thread) int etMemContextS;  // the thread's current memory context

void SettingT_INISettingCollection_InitCollection();                 // creates the collection singleton on first use
void atexit_iActorsDismemberedPerFrame();                 // removes the setting again at exit
int atexit_atonexit(void (*func)());    // registers an exit callback

// Registers the setting with the INI collection under memory context 99 and schedules its removal at exit.
void init_iActorsDismemberedPerFrame()
{
    int savedContext = etMemContextS;
    etMemContextS = 99;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iActorsDismemberedPerFrame);
    etMemContextS = savedContext;
    atexit_atonexit(atexit_iActorsDismemberedPerFrame);
}
}   // namespace ns_init_iActorsDismemberedPerFrame

// @f4 0x142aabc30  game/ai/PlayerCharacter.cpp:480
namespace ns_init_spContainerOwner {
extern int BSUntypedPointerHandle_21_5_hNull;
extern unsigned char spContainerOwner[];
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
void atexit_atonexit(void (*)());
void atexit_spContainerOwner();

void init_spContainerOwner()
{
    {
        int tmp;
        tmp = BSUntypedPointerHandle_21_5_hNull;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&tmp, spContainerOwner);
    }
    atexit_atonexit(atexit_spContainerOwner);
}
}   // namespace ns_init_spContainerOwner

// @f4 0x142aabc60  game/ai/PlayerCharacter.cpp:16999
namespace ns_init_PerkUtilities_spGrenadeTrajectoryEffect {
void atexit_atonexit(void (*)());
void atexit_PerkUtilities_spGrenadeTrajectoryEffect();

void init_PerkUtilities_spGrenadeTrajectoryEffect()
{
    atexit_atonexit(atexit_PerkUtilities_spGrenadeTrajectoryEffect);
}
}   // namespace ns_init_PerkUtilities_spGrenadeTrajectoryEffect

// @f4 0x142aabc70  game/ai/PlayerCharacter.cpp:17000
namespace ns_init_PerkUtilities_spGrenadeTrajectoryPreload {
void atexit_atonexit(void (*)());
void atexit_PerkUtilities_spGrenadeTrajectoryPreload();

void init_PerkUtilities_spGrenadeTrajectoryPreload()
{
    atexit_atonexit(atexit_PerkUtilities_spGrenadeTrajectoryPreload);
}
}   // namespace ns_init_PerkUtilities_spGrenadeTrajectoryPreload

// @f4 0x142aabce0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_PlayerCharacter {
extern float fBS2HkScaleSC_PlayerCharacter;
extern float vBS2HkScaleSC_PlayerCharacter;
extern float vBS2HkScaleSC_m128_f32_1_PlayerCharacter;
extern float vBS2HkScaleSC_m128_f32_2_PlayerCharacter;

void init_bhkConvert_vBS2HkScaleSC_PlayerCharacter()
{
	vBS2HkScaleSC_PlayerCharacter = fBS2HkScaleSC_PlayerCharacter;
	vBS2HkScaleSC_m128_f32_1_PlayerCharacter = fBS2HkScaleSC_PlayerCharacter;
	vBS2HkScaleSC_m128_f32_2_PlayerCharacter = fBS2HkScaleSC_PlayerCharacter;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_PlayerCharacter

// @f4 0x142aabd10  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerCharacter {
extern float fHk2BSScaleSC_PlayerCharacter;
extern float vHk2BSScaleSC_PlayerCharacter;
extern float vHk2BSScaleSC_m128_f32_1_PlayerCharacter;
extern float vHk2BSScaleSC_m128_f32_2_PlayerCharacter;

void init_bhkConvert_vHk2BSScaleSC_PlayerCharacter()
{
	vHk2BSScaleSC_PlayerCharacter = fHk2BSScaleSC_PlayerCharacter;
	vHk2BSScaleSC_m128_f32_1_PlayerCharacter = fHk2BSScaleSC_PlayerCharacter;
	vHk2BSScaleSC_m128_f32_2_PlayerCharacter = fHk2BSScaleSC_PlayerCharacter;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_PlayerCharacter

// @f4 0x142be0210
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142be0270
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCharacter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCharacter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_PlayerCharacter

// @f4 0x142be0280
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCharacter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCharacter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_PlayerCharacter

// @f4 0x142be0290
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_PlayerCharacter

// @f4 0x142be02a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerCharacter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerCharacter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderData_PlayerCharacter

// @f4 0x142be02b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_PlayerCharacter

// @f4 0x142be02c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCharacter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCharacter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_PlayerCharacter

// @f4 0x142be02d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerCharacter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerCharacter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiNode_PlayerCharacter

// @f4 0x142be02e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerCharacter {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerCharacter()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_NiTexture_PlayerCharacter

// @f4 0x142be02f0
namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_PlayerCharacter {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AttachTechniqueM_at_8_PlayerCharacter;
void BSTScatterTableBase_dtor_BSAttachTechniques(void *object);

void atexit_BSAttachTechniques_AttachTechniqueM_PlayerCharacter() { BSTScatterTableBase_dtor_BSAttachTechniques(&AttachTechniqueM_at_8_PlayerCharacter); }
}   // namespace ns_atexit_BSAttachTechniques_AttachTechniqueM_PlayerCharacter

// @f4 0x142be0300
namespace ns_atexit_SpellExpiredFeedback_DataA {
extern uint32_t SpellExpiredFeedback_DataA;
extern void* SpellExpiredFeedback_DataA_ExtendedBuffer_Core_Buffer_InternalA_0;
extern uint32_t SpellExpiredFeedback_DataA_iSize;

void BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_DestructItems(void* array, int first, uint32_t count);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* array);
void BSTArrayBase_dtor(void* object);

void atexit_SpellExpiredFeedback_DataA()
{
    if ((SpellExpiredFeedback_DataA & 0x80000000) || SpellExpiredFeedback_DataA_ExtendedBuffer_Core_Buffer_InternalA_0)
    {
        BSTArray_MagicItem_BSTSmallArrayHeapAllocator_32_DestructItems(&SpellExpiredFeedback_DataA, 0, SpellExpiredFeedback_DataA_iSize);
        BSTSmallArrayHeapAllocatorCore_Deallocate(&SpellExpiredFeedback_DataA);
        SpellExpiredFeedback_DataA_iSize = 0;
    }
    BSTArrayBase_dtor(&SpellExpiredFeedback_DataA_iSize);
}
}   // namespace ns_atexit_SpellExpiredFeedback_DataA

// @f4 0x142be0360
namespace ns_atexit_PerkUtilities_GrenadeTrajectoryNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GrenadeTrajectoryNameC;
void BSFixedString_dtor(void *object);

void atexit_PerkUtilities_GrenadeTrajectoryNameC() { BSFixedString_dtor(&GrenadeTrajectoryNameC); }
}   // namespace ns_atexit_PerkUtilities_GrenadeTrajectoryNameC

// @f4 0x142be0370
namespace ns_atexit_PerkUtilities_HighlightedObjectMap {
extern unsigned char PerkUtilities_HighlightedObjectMap_at_8[];
void BSTScatterTableBase_KillTable_PlayerCharacter(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_dtor_BSPointerHandle_VatsEffectTarget(void*);
void BSTScatterTableKernel_NoOpFunctor_PlayerCharacter();

void atexit_PerkUtilities_HighlightedObjectMap()
{
    BSTScatterTableBase_KillTable_PlayerCharacter(PerkUtilities_HighlightedObjectMap_at_8, BSTScatterTableKernel_NoOpFunctor_PlayerCharacter, 1);
    BSTScatterTableKernel_dtor_BSPointerHandle_VatsEffectTarget(PerkUtilities_HighlightedObjectMap_at_8);
}
}   // namespace ns_atexit_PerkUtilities_HighlightedObjectMap

// @f4 0x142be03a0
namespace ns_atexit_NeckBoneNameG {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char NeckBoneNameG;
void BSFixedString_dtor(void *object);

void atexit_NeckBoneNameG() { BSFixedString_dtor(&NeckBoneNameG); }
}   // namespace ns_atexit_NeckBoneNameG

// @f4 0x142be03b0
namespace ns_atexit_PlayerCharacter_SwitchBehaviorGraph_SnapHeadTrack {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SnapHeadTrack;
void BSFixedString_dtor(void *object);

void atexit_PlayerCharacter_SwitchBehaviorGraph_SnapHeadTrack() { BSFixedString_dtor(&SnapHeadTrack); }
}   // namespace ns_atexit_PlayerCharacter_SwitchBehaviorGraph_SnapHeadTrack

// @f4 0x142be04c0
namespace ns_atexit_bDialogueCameraDrawDebug {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDialogueCameraDrawDebug:Interface".
extern SettingT<INISettingCollection> bDialogueCameraDrawDebug;

// Exit-time destructor of the INI setting "bDialogueCameraDrawDebug:Interface".  src: STRING "bDialogueCameraDrawDebug:Interface" (the setting's key)
void DestroyINISetting_bDialogueCameraDrawDebug_Interface()
{
    bDialogueCameraDrawDebug.~SettingT();
}
}   // namespace ns_atexit_bDialogueCameraDrawDebug

// @f4 0x142be06c0
namespace ns_atexit_bLowHealthIModEnabled {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bLowHealthIModEnabled:Display".
extern SettingT<INISettingCollection> bLowHealthIModEnabled;

// Exit-time destructor of the INI setting "bLowHealthIModEnabled:Display".  src: STRING "bLowHealthIModEnabled:Display" (the setting's key)
void DestroyINISetting_bLowHealthIModEnabled_Display()
{
    bLowHealthIModEnabled.~SettingT();
}
}   // namespace ns_atexit_bLowHealthIModEnabled

// @f4 0x142be0740
namespace ns_atexit_bPlayDialogueRotationsS {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bPlayDialogueRotations:Dialogue".
extern SettingT<INISettingCollection> bPlayDialogueRotationsS;

// Exit-time destructor of the INI setting "bPlayDialogueRotations:Dialogue".  src: STRING "bPlayDialogueRotations:Dialogue" (the setting's key)
void DestroyINISetting_bPlayDialogueRotations_Dialogue()
{
    bPlayDialogueRotationsS.~SettingT();
}
}   // namespace ns_atexit_bPlayDialogueRotationsS

// @f4 0x142be0780
namespace ns_atexit_bPlayerGrabThrowEnable {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void Remove(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->Remove(this);
        Setting_dtor(this);
    }
};

// The INI setting "bPlayerGrabThrowEnable:Gameplay".
extern SettingT<INISettingCollection> bPlayerGrabThrowEnable;

// Exit-time destructor of the INI setting "bPlayerGrabThrowEnable:Gameplay".  src: STRING "bPlayerGrabThrowEnable:Gameplay" (the setting's key)
void DestroyINISetting_bPlayerGrabThrowEnable_Gameplay()
{
    bPlayerGrabThrowEnable.~SettingT();
}
}   // namespace ns_atexit_bPlayerGrabThrowEnable

// @f4 0x142be0940
namespace ns_atexit_BobbleheadCollected_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_BobbleheadCollected(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_2;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_2;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_2;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_BobbleheadCollected(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_BobbleheadCollected_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_2);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_2);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_2);
}
}   // namespace ns_atexit_BobbleheadCollected_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be0a30
namespace ns_atexit_Bounty_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_DestructItems(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_3;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_3;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_3;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_BSTEventSink_Bounty_Event_BSTArrayHeapAllocator_DestructItems(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_Bounty_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_3);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_3);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_3);
}
}   // namespace ns_atexit_Bounty_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be0b20
namespace ns_atexit_ChestLooted_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_ChestLooted(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_4;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_4;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_4;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_ChestLooted(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_ChestLooted_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_4);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_4);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_4);
}
}   // namespace ns_atexit_ChestLooted_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be0c10
namespace ns_atexit_CorpseEaten_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_CorpseEaten(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_5;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_5;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_5;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_CorpseEaten(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_CorpseEaten_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_5);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_5);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_5);
}
}   // namespace ns_atexit_CorpseEaten_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be0d00
namespace ns_atexit_CriticalHitEvent_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_CriticalHitEvent(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_CriticalHitEvent(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_CriticalHitEvent_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter);
}
}   // namespace ns_atexit_CriticalHitEvent_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be0df0
namespace ns_atexit_CustomMarkerUpdate_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_CustomMarkerUpdate(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_6;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_6;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_6;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_CustomMarkerUpdate(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_CustomMarkerUpdate_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_6);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_6);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_6);
}
}   // namespace ns_atexit_CustomMarkerUpdate_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be0ee0
namespace ns_atexit_DaysJailed_anonymous_namespace_QEventSource_evtSource {
// atexit_DaysJailed_anonymous_namespace_QEventSource_evtSource: exit-time destruction of a static array of three arrays, last to first. Each
// array destroys its elements, frees its storage and tears down its count and allocator.

void BSTArray_DestructItems_DaysJailed(BSTArrayHeapAllocator* a_allocator, uint32_t a_first, uint32_t a_count);
void BSTArrayBase_dtor(BSTArrayBase* a_base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* a_allocator);

struct ElementArray
{
    ~ElementArray()
    {
        if (allocator.data) {
            BSTArray_DestructItems_DaysJailed(&allocator, 0, base.size);
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_7[3];

void atexit_DaysJailed_anonymous_namespace_QEventSource_evtSource()
{
    evtSource_pSinksA_pBuffer_PlayerCharacter_7[2].~ElementArray();
    evtSource_pSinksA_pBuffer_PlayerCharacter_7[1].~ElementArray();
    evtSource_pSinksA_pBuffer_PlayerCharacter_7[0].~ElementArray();
}
}   // namespace ns_atexit_DaysJailed_anonymous_namespace_QEventSource_evtSource

// @f4 0x142be0fd0
namespace ns_atexit_FatmanDeaths_anonymous_namespace_QEventSource_evtSource {
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_DestructItems_FatmanDeaths(BSTArrayHeapAllocator* allocator, uint32_t first, uint32_t count);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

extern ElementArray evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_7;
extern ElementArray evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_7;
extern ElementArray evtSource_pSinksA_pBuffer_PlayerCharacter_8;

// Releases the elements and storage of an array, then runs its member destructors.
inline void DestroyArray(ElementArray* array) {
    if (array->allocator.data) {
        BSTArray_DestructItems_FatmanDeaths(&array->allocator, 0, array->base.size);
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}

// Exit-time teardown of three static arrays.
void atexit_FatmanDeaths_anonymous_namespace_QEventSource_evtSource() {
    DestroyArray(&evtSource_pPendingUnregistersA_pBuffer_PlayerCharacter_7);
    DestroyArray(&evtSource_pPendingRegistersA_pBuffer_PlayerCharacter_7);
    DestroyArray(&evtSource_pSinksA_pBuffer_PlayerCharacter_8);
}
}   // namespace ns_atexit_FatmanDeaths_anonymous_namespace_QEventSource_evtSource
