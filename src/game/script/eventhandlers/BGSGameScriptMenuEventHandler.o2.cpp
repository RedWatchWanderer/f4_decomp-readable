// Functions of game/script/eventhandlers/BGSGameScriptMenuEventHandler in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include "BSScript_IVirtualMachine.h"
#include "BSTEventSource.inl"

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
class LooksMenuEvent;
template void BSTEventSource<LooksMenuEvent>::RegisterSink(BSTEventSink<LooksMenuEvent>*);

// @f4 0x14133e6c0  bscore/bstevent.h:131
class TutorialEvent;
template void BSTEventSource<TutorialEvent>::RegisterSink(BSTEventSink<TutorialEvent>*);

// @f4 0x14133f050  bscore/bstevent.h:166
class LooksMenuEvent;
template void BSTEventSource<LooksMenuEvent>::UnregisterSink(BSTEventSink<LooksMenuEvent>*);

// @f4 0x14133f1f0  bscore/bstevent.h:166
class TutorialEvent;
template void BSTEventSource<TutorialEvent>::UnregisterSink(BSTEventSink<TutorialEvent>*);
