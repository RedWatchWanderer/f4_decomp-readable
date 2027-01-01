// Functions of game/script/eventhandlers/BGSGameScriptMenuEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSScript_IVirtualMachine.h"

// @f4 0x141336620  game/script/eventhandlers/BGSGameScriptMenuEventHandler.cpp:265
namespace ns_GameScript_MenuEventHandler_ctor {
extern "C" void* BSTSingletonSDMBase_pinstanceS_MenuEventHandler;
extern "C" void* BSTSingletonSDMBase_pinstanceS_GameVM;
extern "C" char BSTScatterTableKernel_deadbeef_EventRegistrationObjectList[];
extern "C" void BSTArrayBase_ctor(void*);
extern "C" void BSTArrayHeapAllocator_ctor(void*);

class MenuOpenCloseEvent {};
class LooksMenuEvent {};
class TutorialEvent {};

template <class T>
struct __declspec(novtable) BSTEventSink {
    virtual void ReceiveEvent(T const*) = 0;
};

struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class U>
struct BSTSingletonSDM {
    char pad;
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_MenuEventHandler = static_cast<T*>(this); }
};

struct EventLock : BSSpinLock {
    EventLock() { owningThread = 0; lockCount = 0; }
};

struct EventMap {
    char pad0[0xc];
    unsigned int first;
    unsigned int firstPad;
    unsigned int second;
    void* sentinel;
    char pad1[8];
    void* tail;

    EventMap() : first(0), firstPad(0), second(0), sentinel(BSTScatterTableKernel_deadbeef_EventRegistrationObjectList), tail(0) {}
};

struct ListenerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ListenerArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

struct BSScript_IVirtualMachine {
    void** vtable;
    volatile long uiRefCount;
};

struct BSTSmartPointer_BSScript_IVirtualMachine {
    BSScript_IVirtualMachine* pPtr;
    BSTSmartPointer_BSScript_IVirtualMachine() : pPtr(0) {}
};

struct VMHolder {
    char pad[0xb0];
    BSScript_IVirtualMachine* pVM;
};

namespace GameScript {
class MenuEventHandler
    : public BSTEventSink<MenuOpenCloseEvent>
    , public BSTEventSink<LooksMenuEvent>
    , public BSTEventSink<TutorialEvent>
    , public BSTSingletonSDM<MenuEventHandler, BSTSingletonSDMOpStaticBuffer> {
public:
    BSTSmartPointer_BSScript_IVirtualMachine pVM;
    EventLock MenuOpenCloseLock;
    EventMap MenuOpenCloseEvents;
    EventLock LooksMenuEventLock;
    ListenerArray LooksMenuEventListeners;
    EventLock TutorialEventLock;
    EventMap TutorialEventListeners;

    MenuEventHandler();
};

MenuEventHandler::MenuEventHandler() {
    BSScript_IVirtualMachine* next = reinterpret_cast<VMHolder*>(BSTSingletonSDMBase_pinstanceS_GameVM)->pVM;
    BSScript_IVirtualMachine* current = pVM.pPtr;
    if (next != current) {
        if (next) {
            _InterlockedIncrement(&next->uiRefCount);
        }
        pVM.pPtr = next;
        if (current) {
            if (_InterlockedDecrement(&current->uiRefCount) == 0)
                delete reinterpret_cast<BSScript::IVirtualMachine*>(current);
        }
    }
}
}

// src: PC_PDB_2019 0x141336620
}   // namespace ns_GameScript_MenuEventHandler_ctor

// @f4 0x14133e510  bscore/bstevent.h:131
namespace ns_BSTEventSource_LooksMenuEvent_RegisterSink {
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

struct BSTEventSource_LooksMenuEvent
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_LooksMenuEvent_RegisterSink(BSTEventSource_LooksMenuEvent* lists, void* pSink)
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
}   // namespace ns_BSTEventSource_LooksMenuEvent_RegisterSink

// @f4 0x14133e6c0  bscore/bstevent.h:131
namespace ns_BSTEventSource_TutorialEvent_RegisterSink {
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

struct BSTEventSource_TutorialEvent
{
	BSSpinLock mLock;
	PointerArray pSinksA;
	PointerArray pPendingRegistersA;
	PointerArray pPendingUnregistersA;
	uint8_t cNotifying;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_TutorialEvent_RegisterSink(BSTEventSource_TutorialEvent* lists, void* pSink)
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
}   // namespace ns_BSTEventSource_TutorialEvent_RegisterSink

// @f4 0x14133f050  bscore/bstevent.h:166
namespace ns_BSTEventSource_LooksMenuEvent_UnregisterSink {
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
struct BSTEventSource_LooksMenuEvent
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_LooksMenuEvent_UnregisterSink(BSTEventSource_LooksMenuEvent* source, void* pSink)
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
            BSTArray_BSTEventSink_LooksMenuEvent_BSTArrayHeapAllocator_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pPendingRegistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingRegistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_LooksMenuEvent_UnregisterSink

// @f4 0x14133f1f0  bscore/bstevent.h:166
namespace ns_BSTEventSource_TutorialEvent_UnregisterSink {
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
struct BSTEventSource_TutorialEvent
{
    BSSpinLock mLock;
    SinkArray sinks;
    SinkArray pPendingRegistersA;
    SinkArray pPendingUnregistersA;
    uint8_t cNotifying;
};

void BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_TutorialEvent_UnregisterSink(BSTEventSource_TutorialEvent* source, void* pSink)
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
            BSTArray_BSTEventSink_TutorialEvent_BSTArrayHeapAllocator_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pPendingRegistersA.Find(pSink);
    if (index != 0xFFFFFFFF)
        source->pPendingRegistersA.RemoveAt(index);
    source->mLock.Unlock();
}
}   // namespace ns_BSTEventSource_TutorialEvent_UnregisterSink
