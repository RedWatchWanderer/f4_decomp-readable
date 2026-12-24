// Functions of game/interface/PipboyStatusData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x140c44370
namespace ns_PipboyStatusData_ctor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline void* HeapAllocate(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer.Allocate(size, 0, false);
}

struct PipboyObject;
// Pipboy value base (constructor not named in the symbols).
class PipboyValue_ctor_ {
public:
    PipboyValue_ctor_(PipboyObject* parent);
    virtual ~PipboyValue_ctor_();
    static void* operator new(size_t size) throw() { return HeapAllocate(size); }
    static void operator delete(void*) {}
    uint32_t id;
    uint16_t flags;
    PipboyObject* parentObject;
};

template <class T> class PipboyPrimitiveValue : public PipboyValue_ctor_ {
public:
    PipboyPrimitiveValue(PipboyObject* parent, T initial) : PipboyValue_ctor_(parent), value(initial) {}
    virtual ~PipboyPrimitiveValue();
    T value;
};

// Pipboy array (constructor not named in the symbols).
class PipboyArray_ctor_ {
public:
    PipboyArray_ctor_(PipboyObject* parent);
    static void* operator new(size_t size) throw() { return HeapAllocate(size); }
    static void operator delete(void*) {}
    char data[0x80];
};
void PipboyArray_CreateElement_float(PipboyArray_ctor_* array, float value);
void PipboyObject_AddMember(PipboyObject* object, const BSFixedString& name, void* value);

struct PipboyDataGroupArg_PipboyDataGroup_ctor;
class PipboyDataGroup {
public:
    PipboyDataGroup(PipboyDataGroupArg_PipboyDataGroup_ctor* manager, PipboyObject* parent);
    virtual ~PipboyDataGroup();
    char groupData[0x90];
};

template <class Event> struct BSTEventSource;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const Event& event, BSTEventSource<Event>* source);
};

struct PlayerLifeStateChanged { struct Event; };
struct PlayerInDialogueChanged { struct Event; };
class MenuOpenCloseEvent;
struct BGSInventoryListEvent { struct Event; };
struct LoadingStatusChanged { struct Event; };
struct VATSEvents { struct ModeChange; };
class UserEventEnabledEvent;

extern BSFixedString PipboyStatusData_IsDataUnavailableKeySC, PipboyStatusData_IsPlayerDeadKeySC, PipboyStatusData_IsPlayerInDialogueKeySC, PipboyStatusData_IsMenuOpenKeySC, PipboyStatusData_IsPipboyNotEquippedKeySC, PipboyStatusData_IsLoadingKeySC,
    PipboyStatusData_IsInAnimationKeySC, PipboyStatusData_IsInVatsKeySC, PipboyStatusData_IsInVatsPlaybackKeySC, PipboyStatusData_IsInAutoVanityKeySC, PipboyStatusData_IsPlayerMovementLockedSC, PipboyStatusData_IsPlayerPipboyLockedSC, PipboyStatusData_PipboyEffectColorKeySC;
extern float fPipboyEffectColorR_uValue_str, fPipboyEffectColorG_uValue_str, fPipboyEffectColorB_uValue_str;

// src: RTTI (PipboyStatusData and its event sink vtables)
class PipboyStatusData : public PipboyDataGroup,
                         public BSTEventSink<PlayerLifeStateChanged::Event>,
                         public BSTEventSink<PlayerInDialogueChanged::Event>,
                         public BSTEventSink<MenuOpenCloseEvent>,
                         public BSTEventSink<BGSInventoryListEvent::Event>,
                         public BSTEventSink<LoadingStatusChanged::Event>,
                         public BSTEventSink<VATSEvents::ModeChange>,
                         public BSTEventSink<UserEventEnabledEvent> {
public:
    PipboyStatusData(PipboyDataGroupArg_PipboyDataGroup_ctor* manager, PipboyObject* parent);
    virtual ~PipboyStatusData();
    PipboyObject* statusObject;
    PipboyArray_ctor_* colorArray;
};

PipboyStatusData::PipboyStatusData(PipboyDataGroupArg_PipboyDataGroup_ctor* manager, PipboyObject* parent)
    : PipboyDataGroup(manager, parent), statusObject(parent)
{
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsDataUnavailableKeySC, new PipboyPrimitiveValue<bool>(object, true));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsPlayerDeadKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsPlayerInDialogueKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsMenuOpenKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsPipboyNotEquippedKeySC, new PipboyPrimitiveValue<bool>(object, true));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsLoadingKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsInAnimationKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsInVatsKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsInVatsPlaybackKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsInAutoVanityKeySC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsPlayerMovementLockedSC, new PipboyPrimitiveValue<bool>(object, false));
    }
    {
        PipboyObject* object = statusObject;
        PipboyObject_AddMember(object, PipboyStatusData_IsPlayerPipboyLockedSC, new PipboyPrimitiveValue<bool>(object, false));
    }
    PipboyObject* object = statusObject;
    PipboyArray_ctor_* color = new PipboyArray_ctor_(object);
    PipboyObject_AddMember(object, PipboyStatusData_PipboyEffectColorKeySC, color);
    colorArray = color;
    PipboyArray_CreateElement_float(colorArray, fPipboyEffectColorR_uValue_str);
    PipboyArray_CreateElement_float(colorArray, fPipboyEffectColorG_uValue_str);
    PipboyArray_CreateElement_float(colorArray, fPipboyEffectColorB_uValue_str);
}
}   // namespace ns_PipboyStatusData_ctor

// @f4 0x140c468c0
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_bf5eea74 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_95757d19(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_bf5eea74(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_bf5eea74(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_95757d19(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_bf5eea74
