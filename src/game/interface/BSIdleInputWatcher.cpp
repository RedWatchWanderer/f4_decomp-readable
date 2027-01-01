// Functions of game/interface/BSIdleInputWatcher in the original source (src: PDB 1.10.155).
#define BSSPINLOCK_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTEVENTSOURCE_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <windows.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include "shared/BSTArrayIterator.h"
#include "shared/EventSourceSpinLock.h"
#include "shared/Member20_Object.h"
#include "BSFixedString.h"
#include "BSTEventSink.h"
#include "types/BSInputEnableManager.h"
#include "types/BSInputEventReceiver.h"
#include "types/MenuOpenCloseEvent.h"
#include "enums/INPUT_DEVICE.h"
#include "enums/BSEventNotifyControl.h"
#include "BSTArray.inl"
#include "BSTEventSource.inl"

template <class L, class R> struct ArrayEqualFunctor;
struct IdleInputEvent;

// @f4 0x1409e6010  game/interface/BSIdleInputWatcher.cpp:97
void* InterfaceStrings_QLoadingMenu();
void* InterfaceStrings_QConsole();
void* InterfaceStrings_QMainMenu();

struct Key
{
    void* MenuName;
    uint8_t bOpening;
};

struct State
{
    uint8_t unk00[0x68];
    uint64_t tick;
    uint8_t counter;
};

int BSIdleInputWatcher_ProcessEvent(State* state, Key* arEvent)
{
    void* a = *(void**)InterfaceStrings_QLoadingMenu();
    if (arEvent->MenuName != a)
    {
        void* b = *(void**)InterfaceStrings_QConsole();
        if (arEvent->MenuName != b)
        {
            void* c = *(void**)InterfaceStrings_QMainMenu();
            if (arEvent->MenuName != c)
                return Continue;
        }
    }
    if (arEvent->bOpening != 0)
    {
        ++state->counter;
        return Continue;
    }

    if (state->counter != 0)
        --state->counter;

    state->tick = GetTickCount64();
    return Continue;
}

// @f4 0x1409e6090  game/interface/BSIdleInputWatcher.cpp:78
// src: reasoned name. An object with a tick stamp at +0x78 and a frozen flag at +0x81.
struct TickStampOwner {
    char unk00[0x78];
    ULONGLONG uiLastInputTime;  // 78
    char byDisableCount;
    bool bIsInputIdle;      // 81
};

// src: reasoned name. Stamps the object with the current tick count unless it is frozen.
void BSIdleInputWatcher_ResetInputTime(TickStampOwner* owner)
{
    if (!owner->bIsInputIdle) {
        owner->uiLastInputTime = GetTickCount64();
    }
}

// @f4 0x1409e60c0  game/interface/BSIdleInputWatcher.cpp:34
namespace ns_BSIdleInputWatcher_PerformInputProcessing {
// src: PC_PDB_2019 0x1409e60c0

extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();


struct IdleInputEvent {
    bool bStarting;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& arEvent);

    uint64_t mLock;
    uint64_t pSinksA_pBuffer;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pPendingRegistersA_pBuffer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t pPendingUnregistersA_pBuffer;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
};




class InputEvent {
public:
    virtual ~InputEvent();
    virtual bool HasIDCode() const;
    virtual const BSFixedString& QUserEvent() const;

    uint32_t eDevice;
    int32_t _DeviceID;
    uint32_t eEventType;
    InputEvent* pNext;
    uint32_t uiTimeCode;
    int32_t eHandled;
};

struct InputStateInner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t uiState;
};

struct InputStateHolder {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    InputStateInner* pInner;
};

extern InputStateHolder* pMoviePlayer;
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern void* BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;
extern bool bresetWhenAble;
extern float fSecsBeforeIdle_uValue_str;

extern "C" bool BSInputDeviceManager_IsGamepadConnected(void* apDeviceManager);

class BSIdleInputWatcher : public BSInputEventReceiver,
                           public BSTEventSink<MenuOpenCloseEvent> {
public:
    uint64_t unk18;
    BSTEventSource<IdleInputEvent> kEventSource;
    uint64_t uiLastInputTime;
    uint8_t byDisableCount;
    bool bIsInputIdle;

private:
    virtual void PerformInputProcessing(const InputEvent* apQueueHead);
};

void BSIdleInputWatcher::PerformInputProcessing(const InputEvent* apQueueHead) {
    if (byDisableCount != 0 ||
        (pMoviePlayer->pInner != 0 && pMoviePlayer->pInner->uiState != 0) ||
        !BSTSingletonSDMBase_pinstanceS_BSInputEnableManager->UserEventEnabled(3)) {
        if (!bresetWhenAble) {
            bresetWhenAble = true;
        }
        return;
    }

    if (bresetWhenAble) {
        if (!bIsInputIdle) {
            uiLastInputTime = GetTickCount64();
        }
        bresetWhenAble = false;
    }

    for (const InputEvent* pcurrEvent = apQueueHead; pcurrEvent != 0; pcurrEvent = pcurrEvent->pNext) {
        if (pcurrEvent->QUserEvent().QLength() != 0) {
            if (!BSInputDeviceManager_IsGamepadConnected(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager) || pcurrEvent->eDevice > ID_MOUSE) {
                uiLastInputTime = GetTickCount64();
                if (bIsInputIdle) {
                    bIsInputIdle = false;
                    IdleInputEvent kEvent;
                    kEvent.bStarting = false;
                    kEventSource.Notify(kEvent);
                }
            }
        }
    }

    if (!bIsInputIdle && uiLastInputTime != static_cast<uint64_t>(-1)) {
        if (static_cast<float>(GetTickCount64() - uiLastInputTime) > fSecsBeforeIdle_uValue_str * 1000.0f) {
            bIsInputIdle = true;
            IdleInputEvent kEvent;
            kEvent.bStarting = true;
            kEventSource.Notify(kEvent);
        }
    }
}
}   // namespace ns_BSIdleInputWatcher_PerformInputProcessing

// @f4 0x1409e6240  game/interface/BSIdleInputWatcher.cpp:86
// The process-wide state.  src: reasoned name
struct Global
{
    char pad000[0x18];
    void* m_p18;   // 0x18
};

// The sub-object.  src: reasoned name
struct Sub
{
    char pad000[0x30];
    int m_i30;   // 0x30
};

// The caller.  src: reasoned name
struct BSIdleInputWatcher
{
    char pad000[0x80];
    unsigned char byDisableCount;   // 0x80
    bool ShouldCheckForIdleness();
};

// The global state.  src: reasoned name
extern "C" Global* pMoviePlayer;

// The query target.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;

// Runs the query.  src: reasoned name
extern "C" bool BSInputEnableManager_UserEventEnabled(void* a1, int a2);

// Tests the state.
// src: reasoned name
bool BSIdleInputWatcher::ShouldCheckForIdleness()
{
    if (byDisableCount == 0) {
        {
            Sub* p = (Sub*)pMoviePlayer->m_p18;
            bool v = false;
            if (p != NULL)
                v = p->m_i30 != 0;
            if (v)
                return false;
        }

        if (BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 3)) return true;
    }
    return false;
}

// @f4 0x1409e62c0  bscore/bstarrayalg.h:197
namespace ns_Find_IdleInputEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_IdleInputEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSTEventSink<IdleInputEvent>*,BSTEventSink<IdleInputEvent>*>& arFunctor)
{
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_IdleInputEvent_ArrayEqualFunctor

// @f4 0x1409e6310  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_IdleInputEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BSTEventSink_IdleInputEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_IdleInputEvent

// @f4 0x1409e6360  bscore/bstarrayalg.h:305
namespace ns_IsInArray_IdleInputEvent_ArrayEqualFunctor {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_IdleInputEvent_ArrayEqualFunctor(const PointerArray* arArray, void* const& arValue,
    const ArrayEqualFunctor<BSTEventSink<IdleInputEvent>*,BSTEventSink<IdleInputEvent>*>& arFunctor)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_IdleInputEvent_ArrayEqualFunctor

// @f4 0x1409e63c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_IdleInputEvent {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray contains, one instance of the template). Whether some item equals item.
bool IsInArray_BSTEventSink_IdleInputEvent(const PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (static_cast<void* const*>(arArray->data)[i] == arValue) {
            index = i;
        }
    }
    return index != -1;
}
}   // namespace ns_IsInArray_BSTEventSink_IdleInputEvent

// @f4 0x1409e6420  bscore/BSTArray.inl:43
template BSTArray<BSTEventSink<IdleInputEvent>*, BSTArrayHeapAllocator>::BSTArray();

// @f4 0x1409e6460  bscore/bstevent.h:126
template BSTEventSource<IdleInputEvent>::BSTEventSource();

// @f4 0x1409e6570  bscore/BSTArray.inl:155
template BSTArray<BSTEventSink<IdleInputEvent>*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1409e65d0
template BSTEventSource<IdleInputEvent>::~BSTEventSource();

// @f4 0x1409e66a0  game/interface/BSIdleInputWatcher.h:42
namespace ns_BSIdleInputWatcher_dtor {
struct BSIdleInputWatcher;

struct BSIdleInputWatcher
{
	void** pVtable;
	char pad08[0x8];
	void** pVtable10;
	char pad18[0x8];
	Member20_Object k20;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
extern void* BSIdleInputWatcher_vftable_BSInputEventReceiver[];
extern void* BSIdleInputWatcher_vftable_BSTEventSink[];
extern void* BSTEventSink_MenuOpenCloseEvent_vftable[];
void BSTEventSource_IdleInputEvent_dtor(void*);

void BSIdleInputWatcher_dtor(BSIdleInputWatcher* apThis)
{
	apThis->pVtable = BSIdleInputWatcher_vftable_BSInputEventReceiver;
	apThis->pVtable10 = BSIdleInputWatcher_vftable_BSTEventSink;
	BSTEventSource_IdleInputEvent_dtor(&apThis->k20);
	apThis->pVtable10 = BSTEventSink_MenuOpenCloseEvent_vftable;
	BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher = 0;
}
}   // namespace ns_BSIdleInputWatcher_dtor

// @f4 0x1409e6750
namespace ns_BSIdleInputWatcher_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* initFlag);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

// BSIdleInputWatcher (src: RTTI)
struct BSIdleInputWatcher {
    const void* const* vtable;
    char unknown08[0x08];
    const void* const* vtable10;
    char unknown18[0x08];
    char member20[8];
};

// src: RTTI vtable ??_7?$BSTEventSink@VMenuOpenCloseEvent@@@@6B@
extern const void* const BSTEventSink_MenuOpenCloseEvent_vftable[];
// src: RTTI vtable ??_7BSIdleInputWatcher@@6B@
extern const void* const BSIdleInputWatcher_vftable_BSInputEventReceiver[];
// src: RTTI vtable ??_7BSIdleInputWatcher@@6B?$BSTEventSink@VMenuOpenCloseEvent@@@@@
extern const void* const BSIdleInputWatcher_vftable_BSTEventSink[];
extern void* BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher;
void BSTEventSource_IdleInputEvent_dtor(void* object);

// src: RTTI (scalar deleting destructor, slot 0 of the BSIdleInputWatcher vtable)
BSIdleInputWatcher* BSIdleInputWatcher_ScalarDeletingDestructor(BSIdleInputWatcher* object, uint32_t flags)
{
    object->vtable = BSIdleInputWatcher_vftable_BSInputEventReceiver;
    object->vtable10 = BSIdleInputWatcher_vftable_BSTEventSink;
    BSTEventSource_IdleInputEvent_dtor(object->member20);
    object->vtable10 = BSTEventSink_MenuOpenCloseEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_BSIdleInputWatcher = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSIdleInputWatcher_scalar_deleting_dtor

// @f4 0x1409e67e0  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
template unsigned int BSTArray<BSTEventSink<IdleInputEvent>*, BSTArrayHeapAllocator>::Add(BSTEventSink<IdleInputEvent>* const&);

// @f4 0x1409e6840  bscore/BSTArray.inl:731
template unsigned int BSTArray<BSTEventSink<IdleInputEvent>*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x1409e6880  bscore/BSTArray.inl:1188
template void BSTArray<BSTEventSink<IdleInputEvent>*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1409e68e0  bscore/BSTArray.inl:1478
template void BSTArray<BSTEventSink<IdleInputEvent>*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x1409e6910  bscore/bstevent.h:207
template void BSTEventSource<IdleInputEvent>::Notify(const IdleInputEvent&);

// @f4 0x1409e6c50  bscore/BSTArray.inl:1146
template void BSTArray<BSTEventSink<IdleInputEvent>*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);
