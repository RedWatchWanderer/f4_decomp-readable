// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include "BSScrapArray.h"
#include "BSSpinLock.h"

// @f4 0x140de75f0
namespace ns_BSTStaticFreeList_scalar_deleting_dtor_Actor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTFreeList_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTStaticFreeList_scalar_deleting_dtor_Actor(void** self, uint32_t flags) {
    *self = BSTFreeList_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTStaticFreeList_scalar_deleting_dtor_Actor

// @f4 0x140de7640
namespace ns_BSTTuple_scalar_deleting_dtor_Actor {
// Releases a held reference-counted object and optionally frees the holder.

extern MemoryManager MemoryManager_Instance_cbuffer;

struct RefCountedObject
{
    virtual void DeleteThis(unsigned int a_flags);
    long refCount;
};

struct RefHolder
{
    void* owner;
    RefCountedObject* object;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* a_manager, unsigned int* a_state);

RefHolder* BSTTuple_scalar_deleting_dtor_Actor(RefHolder* a_this, unsigned int a_flags)
{
    RefCountedObject* object = a_this->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0)
        object->DeleteThis(1);
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(a_this, false);
    }
    return a_this;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_Actor

// @f4 0x140de76b0
namespace ns_BSTTuple_scalar_deleting_dtor_Actor_2 {
struct OwnedObject;

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct RefCounted
{
    long refCount;
};

struct Object
{
    uint64_t unk00;
    RefCounted* child;
};

void BSPathingSolution_dtor(RefCounted* child);
void MemoryManager_UpdateInitState(uint64_t*,int*);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

static inline void freeObject(void* object)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((uint64_t*)(reinterpret_cast<uint8_t*>(&MemoryManager_Instance_cbuffer)), &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate((uint64_t*)(reinterpret_cast<uint8_t*>(&MemoryManager_Instance_cbuffer)), (OwnedObject*)object, false);
}

Object* BSTTuple_scalar_deleting_dtor_Actor_2(Object* object, uint32_t flags)
{
    RefCounted* child = object->child;
    if (child != 0)
    {
        if (_InterlockedDecrement(&child->refCount) == 0)
        {
            BSPathingSolution_dtor(child);
            freeObject(child);
        }
    }
    if (flags & 1)
        freeObject(object);
    return object;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_Actor_2

// @f4 0x140de7750
namespace ns_BSTTuple_scalar_deleting_dtor_Actor_3 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    virtual void vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual int vf3(int);
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, Object*, int);
void MemoryManager_UpdateInitState(void*, void*);

Object* BSTTuple_scalar_deleting_dtor_Actor_3(Object* apArg1, int apArg2)
{
    void* value2 = apArg1->m8;
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        if (apArg1->m8->vf3(apArg2) == 0)
        {
            value->vf0(1);
        }
        value2 = value;
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_Actor_3

// @f4 0x140de77d0
namespace ns_BSTTuple_BSFixedString_float_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTTuple_BSFixedString_float_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTTuple_BSFixedString_float_scalar_deleting_dtor

// @f4 0x140de7830
namespace ns_CombatQueuedEventT_CombatAnimationEvent_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned) throw();

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

extern void* CombatQueuedEvent_vftable[]; // ??_7CombatQueuedEvent@@6B@

void BSFixedString_dtor(void* str) throw(); // releases a fixed string

// src: RTTI (CombatQueuedEventT<CombatAnimationEvent>)
struct CombatQueuedAnimationEvent
{
    CombatQueuedAnimationEvent* CombatQueuedEventT_CombatAnimationEvent_scalar_deleting_dtor(uint32_t flags);

    void**  vtable;
    uint8_t unk08[8];
    uint8_t eventName[8]; // 0x10
    uint8_t payload[8];   // 0x18
};

// Virtual slot 0, the scalar deleting destructor: releases both strings, restores the base vtable and frees the
// block when asked.
CombatQueuedAnimationEvent* CombatQueuedAnimationEvent::CombatQueuedEventT_CombatAnimationEvent_scalar_deleting_dtor(uint32_t flags)
{
    BSFixedString_dtor(payload);
    BSFixedString_dtor(eventName);
    vtable = CombatQueuedEvent_vftable;
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_CombatQueuedEventT_CombatAnimationEvent_scalar_deleting_dtor

// @f4 0x140de78a0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor

// @f4 0x140de78f0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_2(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_2

// @f4 0x140de7940
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_3 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_3(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_3

// @f4 0x140de7990
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_4 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_4(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_4

// @f4 0x140de79e0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_5 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_5(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_5

// @f4 0x140de7a30
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_6 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_6(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_6

// @f4 0x140de7a80
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_7 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_7(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_7

// @f4 0x140de7ad0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_8 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_8(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_8

// @f4 0x140de7b20
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_9 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_9(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_9

// @f4 0x140de7b70
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_10 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_10(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_10

// @f4 0x140de7bc0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_11 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_11(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_11

// @f4 0x140de7c10
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_12 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_12(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_12(uint32_t flags)
{
    vftable = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_12

// @f4 0x140de7c60
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_13 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_13(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_13

// @f4 0x140de7cb0
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_14 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_14(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_14

// @f4 0x140de7d00
namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_15 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_15(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_MessageHandlerWrapper_scalar_deleting_dtor_Actor_15

// @f4 0x140de7d50
namespace ns_Actor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Actor_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);

void* Actor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Actor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_Actor_scalar_deleting_dtor

// @f4 0x140de7db0
namespace ns_AliasAddPackagesToListFunc_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVAliasAddPackagesToListFunc@?A0xf44e5b54@@; in an anonymous namespace in the original)
class AliasAddPackagesToListFunc : public TESObjectREFRDef::IAliasFunctor {
public:
    virtual ~AliasAddPackagesToListFunc() {}
};

// src: RTTI (slot 0 of AliasAddPackagesToListFunc's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AliasAddPackagesToListFunc* object, unsigned int flags)
{
    object->AliasAddPackagesToListFunc::~AliasAddPackagesToListFunc();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AliasAddPackagesToListFunc_scalar_deleting_dtor

// @f4 0x140de7e00
namespace ns_CombatController_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatController_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatController_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatController_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CombatController_scalar_deleting_dtor

// @f4 0x140de7e60
namespace ns_CombatQueuedEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (CombatQueuedEvent, vtable slot 0 is its scalar deleting destructor)
class CombatQueuedEvent
{
public:
	virtual ~CombatQueuedEvent() {}

	void* CombatQueuedEvent_scalar_deleting_dtor(unsigned int flags);
};

void* CombatQueuedEvent::CombatQueuedEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->CombatQueuedEvent::~CombatQueuedEvent();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_CombatQueuedEvent_scalar_deleting_dtor

// @f4 0x140de7eb0
namespace ns_DeathItemAdder_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVDeathItemAdder@?A0xf44e5b54@@; in an anonymous namespace in the original)
class DeathItemAdder : public TESObjectREFRDef::IAliasFunctor {
public:
    virtual ~DeathItemAdder() {}
};

// src: RTTI (slot 0 of DeathItemAdder's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DeathItemAdder* object, unsigned int flags)
{
    object->DeathItemAdder::~DeathItemAdder();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DeathItemAdder_scalar_deleting_dtor

// @f4 0x140de7f00
namespace ns_DefaultMessageMap_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x218];
    unsigned char m220; // +0x220
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTFreeList_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_295;
void* BSTScatterTableBase_dtor_Actor(void*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* DefaultMessageMap_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSTSingletonSDMBase_pinstanceS_295 = 0;
    BSTScatterTableBase_dtor_Actor(&apArg1->m220, apArg2);
    apArg1->m0 = BSTFreeList_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_DefaultMessageMap_scalar_deleting_dtor

// @f4 0x140de7f80
namespace ns_DialogueItem_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void DialogueItem_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DialogueItem_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DialogueItem_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_DialogueItem_scalar_deleting_dtor

// @f4 0x140de7fe0
namespace ns_EnsureAliasCanBePickpocketedFunc_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: RTTI (.?AVIAliasFunctor@TESObjectREFRDef@@)
namespace TESObjectREFRDef {
    class IAliasFunctor {
    public:
        virtual ~IAliasFunctor() {}
    };
}

// src: RTTI (.?AVEnsureAliasCanBePickpocketedFunc@?A0xf44e5b54@@; in an anonymous namespace in the original)
class EnsureAliasCanBePickpocketedFunc : public TESObjectREFRDef::IAliasFunctor {
public:
    virtual ~EnsureAliasCanBePickpocketedFunc() {}
};

// src: RTTI (slot 0 of EnsureAliasCanBePickpocketedFunc's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(EnsureAliasCanBePickpocketedFunc* object, unsigned int flags)
{
    object->EnsureAliasCanBePickpocketedFunc::~EnsureAliasCanBePickpocketedFunc();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_EnsureAliasCanBePickpocketedFunc_scalar_deleting_dtor

// @f4 0x140de8030
namespace ns_EquippedWeapon_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object3* m8; // +0x8
    uint8_t pad10[0x10];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* EquippedWeapon_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m20 != 0)
    {
        Object2* value = apArg1->m20;
        long count0 = _InterlockedDecrement((long*)&apArg1->m20->m8);
        if (count0 == 0)
        {
            value->vf1(apArg2);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object3* value2 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value2->vf0(1);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_EquippedWeapon_scalar_deleting_dtor

// @f4 0x140de80c0
namespace ns_ActorMovementMessageMap_IMessageHandlerWrapper_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t ActorMovementMessageMap_IMessageHandlerWrapper_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* ActorMovementMessageMap_IMessageHandlerWrapper_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = ActorMovementMessageMap_IMessageHandlerWrapper_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_ActorMovementMessageMap_IMessageHandlerWrapper_scalar_deleting_dtor

// @f4 0x140de8110
namespace ns_IMovementState_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementState, vtable slot 0 is its scalar deleting destructor)
class IMovementState
{
public:
	virtual ~IMovementState() { IMovementInterface_dtor(this); }

	void* IMovementState_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementState::IMovementState_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementState::~IMovementState();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementState_scalar_deleting_dtor

// @f4 0x140de8170
namespace ns_IPostAnimationChannelUpdateFunctor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void IPostAnimationChannelUpdateFunctor_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IPostAnimationChannelUpdateFunctor_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IPostAnimationChannelUpdateFunctor_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_IPostAnimationChannelUpdateFunctor_scalar_deleting_dtor

// @f4 0x140de81d0
namespace ns_LoadGameMagicCasterVisitor_scalar_deleting_dtor {
class SaveLoadMagicCasterVisitor {
public:
    virtual ~SaveLoadMagicCasterVisitor() {}
    SaveLoadMagicCasterVisitor* LoadGameMagicCasterVisitor_scalar_deleting_dtor(uint32_t deleteFlags);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

SaveLoadMagicCasterVisitor* SaveLoadMagicCasterVisitor::LoadGameMagicCasterVisitor_scalar_deleting_dtor(uint32_t deleteFlags)
{
    SaveLoadMagicCasterVisitor::~SaveLoadMagicCasterVisitor();
    if (deleteFlags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_LoadGameMagicCasterVisitor_scalar_deleting_dtor

// @f4 0x140de8220
namespace ns_Perks_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void Perks_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* Perks_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    Perks_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_Perks_scalar_deleting_dtor

// @f4 0x140de8280
namespace ns_RevertSelectedSpellFunctor_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (SaveLoadMagicCasterVisitor, vtable slot 0 is its scalar deleting destructor)
class SaveLoadMagicCasterVisitor
{
public:
	virtual ~SaveLoadMagicCasterVisitor() {}

	void* RevertSelectedSpellFunctor_scalar_deleting_dtor(unsigned int flags);
};

void* SaveLoadMagicCasterVisitor::RevertSelectedSpellFunctor_scalar_deleting_dtor(unsigned int flags)
{
	this->SaveLoadMagicCasterVisitor::~SaveLoadMagicCasterVisitor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_RevertSelectedSpellFunctor_scalar_deleting_dtor

// @f4 0x140de82d0
namespace ns_SaveGameMagicCasterVisitor_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (SaveLoadMagicCasterVisitor, vtable slot 0 is its scalar deleting destructor)
class SaveLoadMagicCasterVisitor
{
public:
	virtual ~SaveLoadMagicCasterVisitor() {}

	void* SaveGameMagicCasterVisitor_scalar_deleting_dtor(unsigned int flags);
};

void* SaveLoadMagicCasterVisitor::SaveGameMagicCasterVisitor_scalar_deleting_dtor(unsigned int flags)
{
	this->SaveLoadMagicCasterVisitor::~SaveLoadMagicCasterVisitor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_SaveGameMagicCasterVisitor_scalar_deleting_dtor

// @f4 0x140de8320
namespace ns_SaveLoadMagicCasterVisitor_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (SaveLoadMagicCasterVisitor, vtable slot 0 is its scalar deleting destructor)
class SaveLoadMagicCasterVisitor
{
public:
	virtual ~SaveLoadMagicCasterVisitor() {}

	void* SaveLoadMagicCasterVisitor_scalar_deleting_dtor(unsigned int flags);
};

void* SaveLoadMagicCasterVisitor::SaveLoadMagicCasterVisitor_scalar_deleting_dtor(unsigned int flags)
{
	this->SaveLoadMagicCasterVisitor::~SaveLoadMagicCasterVisitor();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_SaveLoadMagicCasterVisitor_scalar_deleting_dtor

// @f4 0x140de84b0
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_Add {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* pThis, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor {
    void* vftable;
    void* ptr;
};

struct Struct {
    uint32_t m_o00;
    uint32_t m_o04;
    void* m_o08;
    uint8_t m_o10[16];
    uint32_t m_o20;
};

uint32_t BSTArray_float_BSTSmallArrayHeapAllocator_24_Add(Struct* pThis, const uint32_t* pVal) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
    functor.ptr = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(&pThis->m_o20, &functor, pThis->m_o00 & 0x7FFFFFFF, 4);
    uint32_t* pData = (pThis->m_o00 & 0x80000000) ? (uint32_t*)&pThis->m_o08 : (uint32_t*)pThis->m_o08;
    uint32_t* pElem = &pData[idx];
    if (pElem) {
        *pElem = *pVal;
    }
    return idx;
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_Add

// @f4 0x140de8520
namespace ns_BSTArray_Add_BSTEventSink_BSMovementDataChangedEvent {
struct Object;

struct ObjectPointerArray
{
    Object** entries;
    uint32_t capacity;
    uint32_t sizeAtLastAllocation;
    uint32_t count;

    uint32_t BSTArray_Add_BSTEventSink_BSMovementDataChangedEvent(Object* const& object);
};

struct AllocatorDispatch;
extern "C" const AllocatorDispatch BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct HeapAllocationFunctor
{
    const AllocatorDispatch* dispatch;
    ObjectPointerArray* storage;
};

extern "C" uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, HeapAllocationFunctor* allocator,
                                 uint32_t capacity, uint32_t elementSize);

uint32_t ObjectPointerArray::BSTArray_Add_BSTEventSink_BSMovementDataChangedEvent(Object* const& object)
{
    const uint32_t available = capacity;
    HeapAllocationFunctor allocator = { &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this };
    uint32_t index = BSTArrayBase_AddUninitialized(&count, &allocator, available, sizeof(Object*));
    if (index != UINT32_MAX)
    {
        Object** storage = entries;
        Object** slot = storage + index;
        if (slot)
            *slot = object;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_BSMovementDataChangedEvent

// @f4 0x140de8580
namespace ns_BSTArray_Add_BSTEventSink_BSSubGraphActivationUpdate {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_BSSubGraphActivationUpdate(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_BSSubGraphActivationUpdate

// @f4 0x140de85e0
namespace ns_BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorItemEquipped_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de8640
namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de86a0
namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de8700
namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de8760
namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de87c0
namespace ns_BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_FactionRankChange_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de8820
namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de8880
namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_Add

// @f4 0x140de88e0
namespace ns_BSTArray_Add_BSTEventSink_bhkCharacterMoveFinishEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_bhkCharacterMoveFinishEvent(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_bhkCharacterMoveFinishEvent

// @f4 0x140de8940
namespace ns_BSTArray_Add_BSTEventSink_bhkCharacterStateChangeEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_bhkCharacterStateChangeEvent(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSTEventSink_bhkCharacterStateChangeEvent

// @f4 0x140de89a0
namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Add {
// The allocator of a small array: the capacity in the top bit of the first word, then either the inline
// storage or the heap block the entries were moved to.
// src: RTTI (BSTSmallArrayHeapAllocator class template)
template <int InlineBytes>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacityAndStorage;  // 0x00, bit 31 set while the entries are still inline
    union
    {
        void* inlineEntries[InlineBytes / sizeof(void*)];  // 0x08
        void** heapEntries;                                // 0x08
    };
};

typedef BSTSmallArrayHeapAllocator<8> SmallPointerStorage;
typedef BSTArrayAllocatorFunctor<SmallPointerStorage> SmallPointerAllocator;

// An array of up to 1 pointers held inline, growing to a heap block as needed.
class SmallPointerArray : public SmallPointerStorage
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Add(SmallPointerArray* array, void* const& entry)
{
    const uint32_t capacity = array->capacityAndStorage & 0x7fffffff;
    SmallPointerAllocator allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, sizeof(void*));
    if (index != uint32_t(-1))
    {
        void** entries = array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
        new (entries + index) void*(entry);
    }
    return index;
}
}   // namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Add

// @f4 0x140de8a20
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_Add {
// The scrap-heap array allocator (src: RTTI, ??_7?$BSTArrayAllocatorFunctor@VBSScrapArrayAllocator@@@@6B@).
class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    void** data;                // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    uint32_t BSTArray_TESPackage_BSScrapArrayAllocator_Add(void* const* value);

    BSTArrayBase base;          // 0x18
};

// Appends a pointer; returns its index (0xFFFFFFFF on failure).
uint32_t ScrapArray::BSTArray_TESPackage_BSScrapArrayAllocator_Add(void* const* value)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(void*));
    if (index != 0xffffffff)
    {
        void** item = data + index;
        if (item)
            *item = *value;
    }
    return index;
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_Add

// @f4 0x140de8a80
namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Add {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void BGSObjectInstance_ctor_BGSObjectInstance(void* a_elem, const void* a_src);

struct Functor {
    void* vftable;
    void* m_allocator;
};

struct Array {
    uint64_t m_o00;
    uint8_t* m_o08;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[8];
};

uint32_t BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Add(Array* a_this, const void* a_src) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.m_allocator = a_this;
    uint32_t idx = BSTArrayBase_AddUninitialized(a_this->m_o18, &functor, a_this->m_o10, 0x10);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    uint8_t* elem = a_this->m_o08 + (static_cast<uint64_t>(idx) << 4);
    if (elem) {
        BGSObjectInstance_ctor_BGSObjectInstance(elem, a_src);
    }
    return idx;
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Add

// @f4 0x140de8b00
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Add_Actor {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Add_Actor(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Add_Actor

// @f4 0x140de8b30
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Add {
char* BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Add(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Reserve();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x28)));
        }
        *reinterpret_cast<char**>(result1) = value3;
    }
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x38));
    uint32_t value6 = value5 - 1;
    return value6;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Add

// @f4 0x140de8b90
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_AddUninitialized {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_float_BSTSmallArrayHeapAllocator_24_AddUninitialized();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_float_BSTSmallArrayHeapAllocator_24_AddUninitialized()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 4);
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_AddUninitialized

// @f4 0x140de8bd0
namespace ns_BSTArray_AddUninitialized_Actor {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSMovementDataChangedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSMovementDataChangedEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_Actor

// @f4 0x140de8c10
namespace ns_BSTArray_AddUninitialized_Actor_2 {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSSubGraphActivationUpdatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSSubGraphActivationUpdate*));
}
}   // namespace ns_BSTArray_AddUninitialized_Actor_2

// @f4 0x140de8c50
namespace ns_BSTArray_AddUninitialized_Actor_3 {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkActorItemEquipped_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkActorItemEquipped_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_Actor_3

// @f4 0x140de8c90
namespace ns_BSTArray_AddUninitialized_Actor_4 {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkActorKill_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkActorKill_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_Actor_4

// @f4 0x140de8cd0
namespace ns_BSTArray_AddUninitialized_Actor_5 {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkAssaultCrime_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkAssaultCrime_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_Actor_5

// @f4 0x140de8d10
namespace ns_BSTArray_AddUninitialized_Actor_6 {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkAttachReference_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkAttachReference_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_Actor_6

// @f4 0x140de8d50
namespace ns_BSTArray_AddUninitialized_Actor_7 {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkDisarmedEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkDisarmedEvent_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_Actor_7

// @f4 0x140de8d90
namespace ns_BSTArray_AddUninitialized_Actor_8 {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkFactionRankChange_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkFactionRankChange_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_Actor_8

// @f4 0x140de8dd0
namespace ns_BSTArray_AddUninitialized_Actor_9 {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkGrandTheftHorse_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkGrandTheftHorse_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_Actor_9

// @f4 0x140de8e10
namespace ns_BSTArray_AddUninitialized_Actor_10 {
struct BSTEventSinkMurderCrime_Event;  // BSTEventSink<MurderCrime::Event>

// BSTArray<BSTEventSink<MurderCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMurderCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMurderCrime_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMurderCrime_Event*));
}
}   // namespace ns_BSTArray_AddUninitialized_Actor_10

// @f4 0x140de8e50
namespace ns_BSTArray_AddUninitialized_Actor_11 {
struct BSTEventSinkBhkCharacterMoveFinishEvent;  // BSTEventSink<bhkCharacterMoveFinishEvent>

// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterMoveFinishEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBhkCharacterMoveFinishEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBhkCharacterMoveFinishEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_Actor_11

// @f4 0x140de8e90
namespace ns_BSTArray_AddUninitialized_Actor_12 {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBhkCharacterStateChangeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBhkCharacterStateChangeEvent*));
}
}   // namespace ns_BSTArray_AddUninitialized_Actor_12

// @f4 0x140de8ed0
namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_AddUninitialized {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
	uint32_t capacity;
	char pad04[4];
	char local[N];
};

struct SmallArray
{
	BSTSmallArrayHeapAllocator<8> kAlloc;
	BSTArrayBase kBase;
};

uint32_t BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_AddUninitialized(SmallArray* apThis)
{
	BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> > kFunctor(&apThis->kAlloc);
	return apThis->kBase.AddUninitialized(kFunctor, apThis->kAlloc.capacity & 0x7fffffff, 8);
}
}   // namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_AddUninitialized

// @f4 0x140de8f10
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_AddUninitialized {
struct TESPackage;  // TESPackage
class ScrapHeap;

// BSTArray<TESPackage*, BSScrapArrayAllocator>
struct TESPackagePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESPackagePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESPackage*));
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140de8f50
namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_AddUninitialized {
struct BGSObjectInstance;  // BGSObjectInstance
class ScrapHeap;

// BSTArray<BGSObjectInstance, BSScrapArrayAllocator>
struct BGSObjectInstanceArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSObjectInstanceArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(BGSObjectInstance) */);
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_AddUninitialized

// @f4 0x140de9010
namespace ns_BSTScatterTableHeapAllocator_Allocate_Actor {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_Actor(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_Actor

// @f4 0x140de90a0
namespace ns_BSTObjectArena_Begin_Actor {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary80(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x80) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x80);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_Begin_Actor

// @f4 0x140de9150
namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent {
extern "C" void  BSSpinLock_Lock(BSSpinLock* pLock, uint32_t uiUnused);
extern "C" void* BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor(void* pOwner, void* pParam);
extern "C" void  BSTEventSource_PlayerCommandTypeEvent_Notify(void* pTarget, void* pParam);

// The lazily created shared object the value is written into.  src: reasoned name
extern "C" void* BSTSingletonSDMBase_pinstanceS_244;
extern "C" char  BSTSingletonSDMOpStaticBuffer_cBuffer_142[];
extern "C" char* BSTSingletonSDMBase_pinstanceS_8;

// The state block this update runs on: a value, its enable flag and the lock.
// src: reasoned name
struct StateBlock
{
    uint8_t    m_auGap00[0x08];
    uint32_t   m_uiValue08;   // +0x08
    uint8_t    m_ucEnabled0c; // +0x0c
    uint8_t    m_auGap0d[0x03];
    BSSpinLock m_lock;        // +0x10
};

// What the shared object stores: a value and whether it is set.  src: reasoned name
struct SetParam
{
    int32_t m_iValue;     // +0x00
    bool    m_bEnabled;   // +0x04
};

// Returns the shared object, creating it on first use.  src: reasoned name
static __forceinline void* GetSharedTarget()
{
    void* pTarget = BSTSingletonSDMBase_pinstanceS_244;
    if (pTarget == 0)
    {
        pTarget = BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_142, BSTSingletonSDMBase_pinstanceS_8 + 0x10);
        BSTSingletonSDMBase_pinstanceS_244 = pTarget;
    }
    return pTarget;
}

// Drops one reference from the lock, clearing the owner with the last count.
// src: reasoned name (the layout matches BSSpinLock.h)
static __forceinline void Unlock(BSSpinLock* pLock)
{
    uint32_t uiOldCount = pLock->lockCount;
    uint32_t uiNewCount = uiOldCount - 1;
    if (uiNewCount == 0)
    {
        pLock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&pLock->lockCount, uiNewCount, uiOldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&pLock->lockCount);
    }
}

// Publishes the state value to the shared object under the lock.  src: reasoned name
void BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent(StateBlock* self)
{
    BSSpinLock* pLock = &self->m_lock;
    BSSpinLock_Lock(pLock, 0);

    if (self->m_ucEnabled0c != 0)
    {
        SetParam param;
        param.m_iValue = self->m_uiValue08;
        param.m_bEnabled = true;
        BSTEventSource_PlayerCommandTypeEvent_Notify((char*)GetSharedTarget() + 0x10, &param);
    }
    else
    {
        SetParam param;
        param.m_bEnabled = false;
        BSTEventSource_PlayerCommandTypeEvent_Notify((char*)GetSharedTarget() + 0x10, &param);
    }

    if (pLock != 0)
        Unlock(pLock);
}
}   // namespace ns_BSTValueEventSource_PlayerCommandTypeEvent_BroadcastEvent

// @f4 0x140de9220
namespace ns_Actor_CheckTempModifiers {
// Does nothing (an empty override or callback).
void Actor_CheckTempModifiers()
{
}
}   // namespace ns_Actor_CheckTempModifiers

// @f4 0x140de9230
namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_Clear {
// BSTArray_float_BSTSmallArrayHeapAllocator_24_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

struct SmallArray {
    void BSTArray_float_BSTSmallArrayHeapAllocator_24_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 20
};

void SmallArray::BSTArray_float_BSTSmallArrayHeapAllocator_24_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_float_BSTSmallArrayHeapAllocator_24_Clear

// @f4 0x140de9270
namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkActorCPMEvent;  // BSTEventSink<ActorCPMEvent>

// BSTArray<BSTEventSink<ActorCPMEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorCPMEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorCPMEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ActorCPMEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140de92a0
namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkBGSFootstepEvent;  // BSTEventSink<BGSFootstepEvent>

// BSTArray<BSTEventSink<BGSFootstepEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSFootstepEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSFootstepEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_BGSFootstepEvent_BSTArrayHeapAllocator_Clear

// @f4 0x140de92d0
namespace ns_BSTArray_Clear_Actor {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorItemEquipped_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Actor

// @f4 0x140de9300
namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkActorKill_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140de9330
namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkAssaultCrime_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140de9360
namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkAttachReference_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_AttachReference_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140de9390
namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDisarmedEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_DisarmedEvent_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140de93c0
namespace ns_BSTArray_Clear_Actor_2 {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkFactionRankChange_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Actor_2

// @f4 0x140de93f0
namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkGrandTheftHorse_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_GrandTheftHorse_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140de9420
namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkMurderCrime_Event;  // BSTEventSink<MurderCrime::Event>

// BSTArray<BSTEventSink<MurderCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMurderCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMurderCrime_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_Clear

// @f4 0x140de9450
namespace ns_BSTArray_Clear_Actor_3 {
struct EntryArray
{
    void* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

void BSTArrayHeapAllocator_Deallocate(EntryArray* array);

void BSTArray_Clear_Actor(EntryArray* array, bool releaseStorage)
{
    if (array->entries)
    {
        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(array);
        array->count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Actor_3

// @f4 0x140de9480
namespace ns_BSTArray_Clear_Actor_4 {
struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Actor_4

// @f4 0x140de94b0
namespace ns_BSTArray_Clear_Actor_5 {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBhkCharacterStateChangeEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Actor_5

// @f4 0x140de94e0
namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Clear {
// BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray {
    void BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray::BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_Clear

// @f4 0x140de9520
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_TESPackage_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_TESPackage_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_Clear

// @f4 0x140de9550
namespace ns_BSTArray_Clear_Actor_6 {
// A reference-counted object: vtable at +0x00, count at +0x08.
// src: reasoned name
struct RefObject {
    virtual void Delete(int freeMemory);
    long refCount;   // +0x08
};

// One 0x10-byte slot in the tracked array; the object is at +0x08.
// src: reasoned name
struct Slot {
    uint64_t  pad000;
    RefObject* object;   // +0x08
};

// The owner holding the tracked array at +0x08 and its count at +0x18.
// src: reasoned name
struct Owner {
    uint64_t pad000;
    Slot*    slots;     // +0x08
    uint64_t pad010;
    uint32_t count;     // +0x18
};

extern "C" void BSScrapArrayAllocator_Deallocate(Owner* self);

// Releases every tracked object and optionally frees the array.
// src: reasoned name
void BSTArray_Clear_Actor_2(Owner* self, bool a2)
{
    if (self->slots != NULL)
    {
        uint32_t count = self->count;
        Slot* slots = self->slots;
        for (uint32_t i = 0; i < count; ++i)
        {
            RefObject* object = slots[i].object;
            if (object != NULL && _InterlockedDecrement(&object->refCount) == 0)
                object->Delete(1);
        }

        if (a2)
            BSScrapArrayAllocator_Deallocate(self);

        self->count = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Actor_6

// @f4 0x140de95d0
namespace ns_BSTArray_Clear_Actor_7 {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

struct BSPathingSolution {
    volatile long refCount;
};
void BSPathingSolution_dtor(BSPathingSolution*) throw();

struct BSScrapArrayAllocator {
    void Deallocate() throw();
    void* pad00;
    void* data;         // 0x08
    uint64_t pad10;     // 0x10
};

struct PathSolutionPtr {
    BSPathingSolution* ptr;
    ~PathSolutionPtr() throw()
    {
        BSPathingSolution* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(p, false);
        }
    }
};

struct SolutionTuple {
    BSPathingSolution* key;
    PathSolutionPtr value;
};

template <class T, class Allocator>
struct BSTArrayBody : public Allocator {
    uint32_t size;      // 0x18
    void BSTArray_Clear_Actor_3(bool abFreeMemory);
};

// src: PC_PDB_2019 0x140de95d0
template <class T, class Allocator>
void BSTArrayBody<T, Allocator>::BSTArray_Clear_Actor_3(bool abFreeMemory)
{
    if (this->data)
    {
        uint32_t count = size;
        if (count)
        {
            T* items = (T*)this->data;
            for (uint32_t i = 0; i < count; i++)
                items[i].~T();
        }
        if (abFreeMemory)
            this->Deallocate();
        size = 0;
    }
}

template struct BSTArrayBody<SolutionTuple, BSScrapArrayAllocator>;
}   // namespace ns_BSTArray_Clear_Actor_7

// @f4 0x140de9690
namespace ns_BSTArray_Clear_Actor_8 {
// One 16-byte slot of the list; the live object is its second word.
// src: reasoned name
struct ListEntry {
    uint64_t unused00; // +0x00
    void* object;      // +0x08
};

// A growable list of objects that owns its heap block.  src: reasoned name
struct ObjectList {
    void* heap;        // +0x00
    ListEntry* data;   // +0x08
    uint32_t capacity; // +0x10
    uint8_t pad14[4];
    uint32_t count;    // +0x18

    void Clear(bool freeMemory);
};

// The object's fourth vtable slot reports whether it is still wanted; the first
// is its deleting destructor.  src: reasoned name
typedef int (*IsWantedFn)(void* object);
typedef void (*DeleteObjectFn)(void* object, int flags);

// Releases the list's heap block.  src: reasoned name
extern "C" void BSScrapArrayAllocator_Deallocate(void* list);

// Deletes every object the list still holds, then optionally releases the
// storage and resets the count.  src: reasoned name
void ObjectList::Clear(bool freeMemory)
{
    ListEntry* entries = data;
    if (entries == NULL)
        return;

    uint32_t n = count;
    for (uint32_t i = 0; i < n; ++i) {
        void* object = entries[i].object;
        if (object != NULL && !((IsWantedFn)(*(void***)object)[3])(object)) {
            void** vtable = *(void***)object;
            ((DeleteObjectFn)vtable[0])(object, 1);
        }
    }

    if (freeMemory)
        BSScrapArrayAllocator_Deallocate(this);

    count = 0;
}
}   // namespace ns_BSTArray_Clear_Actor_8

// @f4 0x140de9730
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Clear {
struct Object
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* pointer;
    uint8_t unknown010[0x8];
    uint32_t value;
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(Object* object);

void BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Clear(Object* object, bool notify)
{
    void* target = (object->flags & 0x80000000) != 0 ? (void*)&object->pointer : object->pointer;
    if (target != NULL)
    {
        if (notify)
        {
            BSTSmallArrayHeapAllocatorCore_Deallocate(object);
        }
        object->value = 0;
    }
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Clear

// @f4 0x140de9770
namespace ns_BSTArray_Clear_Actor_9 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_Actor_4(bool enable);
};

void NiCamera::BSTArray_Clear_Actor_4(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_Actor_9

// @f4 0x140de97a0
namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Clear {
class NiRefObject {
public:
    virtual void DeleteThis(uint32_t flags);

    volatile long refCount;
};

// A counted pointer.  src: modding community (NiPointer)
class NiObjectPointer {
public:
    ~NiObjectPointer() {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis(1);
        }
    }

    NiRefObject* object;
};

struct PointerEntry {
    uint64_t key;
    NiObjectPointer object;
};

struct PointerEntryArray;
void BSScrapArrayAllocator_Deallocate(PointerEntryArray* array);

struct PointerEntryArray {
    void BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Clear(bool freeMemory);

    uint64_t unk00;
    PointerEntry* data;
    uint32_t capacity;
    uint32_t unk14;
    uint32_t size;
};

// Releases every entry, optionally frees the storage, and empties the array.
void PointerEntryArray::BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Clear(bool freeMemory) {
    PointerEntry* entry = data;
    if (entry) {
        uint32_t count = size;
        if (count) {
            size_t remaining = count;
            do {
                entry->~PointerEntry();
                ++entry;
            } while (--remaining);
        }
        if (freeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_Clear

// @f4 0x140de9820
namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_Clear {
// The reference type released through vtable slot 1.  src: reasoned name
class RefTypeA {
public:
    virtual void Slot0();
    virtual void Release();  // vtable slot 1

    long m_count;  // +0x08
};

// The reference type deleted through vtable slot 0 with a flag.  src: reasoned name
class RefTypeB {
public:
    virtual void DeleteThis(int32_t flags);  // vtable slot 0

    long m_count;  // +0x08
};

// One entry of the managed array.  src: reasoned name
struct ManagedElement {
    RefTypeB* m_pB;   // +0x00
    uint8_t m_pad08[0x10];
    RefTypeA* m_pA;   // +0x18
};

// The managed array: the block at +0x08 and the element count at +0x18.
// src: reasoned name
struct ManagedArray {
    uint8_t m_pad00[8];
    void* m_pData;      // +0x08
    uint8_t m_pad10[8];
    uint32_t m_uiCount; // +0x18
};

// Releases the block that holds the array's elements.  src: reasoned name
extern "C" void BSScrapArrayAllocator_Deallocate(void* array);

// Releases one reference-counted object through slot 1.  src: reasoned name
static __forceinline void ReleaseRefA(RefTypeA* ref)
{
    if (ref != NULL) {
        long remaining = _InterlockedDecrement(&ref->m_count);
        if (remaining == 0)
            ref->Release();
    }
}

// Releases one reference-counted object through slot 0 with the deleting flag.
// src: reasoned name
static __forceinline void ReleaseRefB(RefTypeB* ref)
{
    if (ref != NULL) {
        long remaining = _InterlockedDecrement(&ref->m_count);
        if (remaining == 0)
            ref->DeleteThis(1);
    }
}

// Drops every element's references, optionally releases the block and clears
// the element count.  src: reasoned name
void ClearArray(ManagedArray* self, bool releaseBlock)
{
    void* data = self->m_pData;
    if (data == NULL)
        return;

    uint32_t count = self->m_uiCount;
    if (count != 0) {
        size_t remaining = count;
        ManagedElement* element = (ManagedElement*)((char*)data + 8);
        do {
            ReleaseRefA(element->m_pA);
            ReleaseRefB(element->m_pB);
            element = (ManagedElement*)((char*)element + 0x28);
        } while (--remaining);
    }

    if (releaseBlock)
        BSScrapArrayAllocator_Deallocate(self);

    self->m_uiCount = 0;
}
}   // namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_Clear

// @f4 0x140de98b0
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Clear {
struct Block {
    void* items[32];
    Block* next;
};

struct BlockList {
    uint64_t field_00;
    Block* head;
    Block** headSlot;
    Block* current;
    Block* freeList;
    void** field_28;
    void** cursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(BlockList* list, Block* block);

inline void DiscardBlock(BlockList* list, Block* block, Block* next, bool release)
{
    if (block == list->current) {
        list->field_28 = 0;
        list->cursor = 0;
        list->headSlot = &list->head;
        list->current = 0;
    } else {
        list->cursor = reinterpret_cast<void**>(next);
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(list, block);
    } else {
        block->next = list->freeList;
        list->freeList = list->head;
    }
    list->head = next;
}

// Releases the chained blocks of a list, optionally freeing them.
void BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Clear(BlockList* list, bool release)
{
    if (list->count != 0) {
        do {
            Block* block = list->head;
            list->cursor += 1;
            if (list->cursor >= block->items + 32)
                DiscardBlock(list, block, block->next, release);
            --list->count;
        } while (list->count != 0);
    }
    if (list->head != 0) {
        do {
            DiscardBlock(list, list->head, list->head->next, release);
        } while (list->head != 0);
    }
    list->current = 0;
    list->field_28 = 0;
    list->cursor = 0;
    list->headSlot = &list->head;
    if (release) {
        while (list->freeList != 0) {
            Block* next = list->freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(list, list->freeList);
            list->freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140de9a00
namespace ns_BSTObjectArena_Clear_Actor {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item {
    void* str;
    uint64_t unk08;

    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining 16-byte items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_Actor

// @f4 0x140de9b50
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Clear {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct RefBase {
    virtual ~RefBase();
    virtual void DeleteThis();
    volatile long refCount;

    void DecRef() {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

struct TargetObj {
    uint8_t pad[0x20];
    RefBase ref;
};

struct Item {
    TargetObj* ptr;

    ~Item() {
        TargetObj* p = ptr;
        if (p) {
            p->ref.DecRef();
        }
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases remaining handle-ref items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_Clear

// @f4 0x140de9cc0
namespace ns_BSTObjectArena_Clear_Actor_2 {
extern "C" void ScrapHeap_Deallocate(void* alloc, void* page);

struct Page {
    uint32_t items[32];
    Page* next;
};

struct ChunkQueue {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint32_t* headPtr;
    uint32_t* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            ScrapHeap_Deallocate(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Clears queued uint32 entries and optionally frees active and free-list pages.
// src: reasoned name
void ChunkQueue::Clear(bool freePages) {
    while (count != 0) {
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            ScrapHeap_Deallocate(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_Actor_2

// @f4 0x140de9e20
namespace ns_AIProcess_ClearArchetypeChangeType {
void AIProcess_SetArchetypeChangeType(void*, uint8_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void AIProcess_ClearArchetypeChangeType(void* p0)
{
    uint8_t l38;
    l38 = 0x0;
    AIProcess_SetArchetypeChangeType(p0, &l38);
}
}   // namespace ns_AIProcess_ClearArchetypeChangeType

// @f4 0x140de9f40
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ClearFront {
// BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x140de9fd0
namespace ns_BSTObjectArena_ClearFront_Actor {
struct BSFixedString
{
    uint8_t unknown000[0x10];
    ~BSFixedString();
};

struct Object
{
    uint8_t unknown000[0x8];
    BSFixedString* strings;
    uint8_t unknown010[0x20];
    BSFixedString* cursor;
    uint32_t count;
};

void BSTObjectArena_RemoveHeadPage_Actor(Object* object, bool flag);

void BSTObjectArena_ClearFront_Actor(Object* object, bool flag)
{
    object->cursor->~BSFixedString();
    ++object->cursor;
    if (object->cursor >= object->strings + 32)
        BSTObjectArena_RemoveHeadPage_Actor(object, flag);
    --object->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_Actor

// @f4 0x140dea020
namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_ClearFront {
class RefCounted
{
public:
    virtual void unknown000();
    virtual void unknown008();

    long refCount;
};

struct Inner
{
    uint8_t unknown000[0x20];
    RefCounted counted;
};

struct Object
{
    uint8_t unknown000[0x8];
    Inner** base;
    uint8_t unknown010[0x20];
    Inner** cursor;
    uint32_t count;
};

void BSTObjectArena_RemoveHeadPage_Actor_2(Object* object, bool flag);

void BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_ClearFront(Object* object, bool flag)
{
    Inner* inner = *object->cursor;
    if (inner != NULL)
    {
        RefCounted* counted = &inner->counted;
        if ((_InterlockedDecrement(&counted->refCount) & 0x3FF) == 0)
            counted->unknown008();
    }
    Inner** base = object->base;
    ++object->cursor;
    if (object->cursor >= base + 32)
        BSTObjectArena_RemoveHeadPage_Actor_2(object, flag);
    --object->count;
}
}   // namespace ns_BSTObjectArena_NiPointer_Actor_BSTObjectArenaScrapAlloc_32_ClearFront

// @f4 0x140dea090
namespace ns_BSTObjectArena_ClearFront_Actor_2 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BGSBodyPartDefs::LIMB_ENUM (4 bytes, read from the page size).  src: reasoned
struct BGSBodyPartDefs_LIMB_ENUMItem {
    uint8_t bytes[0x4];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BGSBodyPartDefs_LIMB_ENUMItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BGSBodyPartDefs_LIMB_ENUMItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            Deallocate(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace ns_BSTObjectArena_ClearFront_Actor_2

// @f4 0x140dea170
namespace ns_TESNPC_ComputeDefaultPackage {
void* TESNPC_GetDefaultPackList(void*);
void TESNPC_ComputePackage(void*, void*, void*);

void TESNPC_ComputeDefaultPackage(void* object, void* object2)
{
    TESNPC_ComputePackage(object, object2, TESNPC_GetDefaultPackList(object));
}
}   // namespace ns_TESNPC_ComputeDefaultPackage

// @f4 0x140dea210
namespace ns_BSTScatterTableKernel_ConstructEntry_Actor {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_BSFixedString(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_Actor(TargetObject* object, void* value, void* context, RefCounted** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_BSFixedString(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement(&(*source)->refCount);
    object->unknown010 = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_Actor

// @f4 0x140dea260
namespace ns_BSTCreateFactoryManager_unsigned_int_BSPathingRequest_64_Create {
class BSFixedString;
class FactoryManager;

class FactoryCreator
{
public:
    virtual ~FactoryCreator();
    virtual void* Create();
};

FactoryManager* BSTSingletonImplicit_QInstance_QuestPathingRequest();
FactoryCreator* BSTFactoryManager_GetFactory_Actor(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_Actor(BSTSingletonImplicit_QInstance_QuestPathingRequest(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_unsigned_int_BSPathingRequest_64_Create

// @f4 0x140dea300
namespace ns_BSTScatterTableHeapAllocator_Deallocate_Actor {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_Actor(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_Actor

// @f4 0x140dea360
namespace ns_BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_Destroy {
void BSTScatterTableBase_dtor_Actor(char*);
extern char BSTFreeList_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_295;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_Destroy(char* p0)
{
    BSTSingletonSDMBase_pinstanceS_295 = 0;
    BSTScatterTableBase_dtor_Actor((p0 + 0x220));
    *reinterpret_cast<char**>(p0) = BSTFreeList_vftable;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_Destroy

// @f4 0x140dea3e0
namespace ns_BSTArray_DestructItems_Actor {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_Actor()
{
}
}   // namespace ns_BSTArray_DestructItems_Actor

// @f4 0x140dea3f0
namespace ns_BSTArray_DestructItems_Actor_2 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_Actor_2()
{
}
}   // namespace ns_BSTArray_DestructItems_Actor_2

// @f4 0x140dea400
namespace ns_BSTArray_DestructItems_Actor_3 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_Actor_3()
{
}
}   // namespace ns_BSTArray_DestructItems_Actor_3

// @f4 0x140dea410
namespace ns_BSTArray_DestructItems_Actor_4 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_Actor_4()
{
}
}   // namespace ns_BSTArray_DestructItems_Actor_4

// @f4 0x140dea420
namespace ns_BSTArray_DestructItems_Actor_5 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_Actor_5()
{
}
}   // namespace ns_BSTArray_DestructItems_Actor_5

// @f4 0x140dea430
namespace ns_BSTArray_DestructItems_Actor_6 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_Actor_6()
{
}
}   // namespace ns_BSTArray_DestructItems_Actor_6

// @f4 0x140dea440
namespace ns_BSTArray_DestructItems_Actor_7 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_Actor_7()
{
}
}   // namespace ns_BSTArray_DestructItems_Actor_7

// @f4 0x140dea450
namespace ns_BSTArray_DestructItems_Actor_8 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_Actor_8()
{
}
}   // namespace ns_BSTArray_DestructItems_Actor_8

// @f4 0x140dea460
namespace ns_BSTArray_DestructItems_Actor_9 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_Actor_9()
{
}
}   // namespace ns_BSTArray_DestructItems_Actor_9

// @f4 0x140dea470
namespace ns_BSTArray_DestructItems_Actor_10 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_Actor_10()
{
}
}   // namespace ns_BSTArray_DestructItems_Actor_10

// @f4 0x140dea480
namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_DestructItems()
{
}
}   // namespace ns_BSTArray_SpellItem_BSTSmallArrayHeapAllocator_8_DestructItems

// @f4 0x140dea490
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_TESPackage_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_DestructItems

// @f4 0x140dea4a0
namespace ns_BSTArray_DestructItems_Actor_11 {
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
    T* ptr;
};

template<class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

typedef BSTTuple<BSPathingRequest*, BSTSmartPointer<BSPathingRequest> > RequestEntry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140dea4a0
void BSTArray<RequestEntry, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    RequestEntry* first = static_cast<RequestEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~RequestEntry();
}
}   // namespace ns_BSTArray_DestructItems_Actor_11

// @f4 0x140dea4f0
namespace ns_BSTArray_DestructItems_Actor_12 {
// src: reasoned name. Destroys a run of 16-byte entries of a scrap-allocator array (data at +8): each entry's
// intrusive smart pointer (+8) drops its reference, and the last reference destroys and frees the object.

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

struct SharedData;
void BSPathingSolution_dtor(SharedData* data) throw();   // ~SharedData

struct SharedData
{
    ~SharedData() { BSPathingSolution_dtor(this); }
    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }

    long refCount;   // 00
};

template <class T>
struct BSTSmartPointer
{
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* ptr;
};

struct Entry
{
    void* key;                            // 00
    BSTSmartPointer<SharedData> data;     // 08
};

struct EntryScrapArray
{
    void DestroyItems(uint32_t index, uint32_t count);

    void* heap;     // 00
    Entry* data;    // 08
};

void EntryScrapArray::DestroyItems(uint32_t index, uint32_t count)
{
    Entry* item = data + index;
    for (uint32_t i = 0; i < count; ++i) {
        item->~Entry();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_Actor_12

// @f4 0x140dea580
namespace ns_BSTArray_DestructItems_Actor_13 {
class IMovementPlayIdleResult {
public:
    virtual ~IMovementPlayIdleResult();
    virtual void GetResult() = 0;
    virtual unsigned IncRef() = 0;
    virtual unsigned DecRef() = 0;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() {
        T* previous = pPtr;
        if (previous && previous->DecRef() == 0)
            delete previous;
    }
    T* pPtr;
};

template <class Key, class Value>
struct BSTTuple {
    Key first;
    Value second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

typedef BSTTuple<IMovementPlayIdleResult*, BSTSmartPointer<IMovementPlayIdleResult, BSTSmartPointerIntrusiveRefCount> > IdleEntry;

template <>
// src: PC_PDB_2019 0x140dea580
void BSTArray<IdleEntry, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    IdleEntry* first = static_cast<IdleEntry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~IdleEntry();
}
}   // namespace ns_BSTArray_DestructItems_Actor_13

// @f4 0x140dea610
namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_DestructItems {
class TESBoundObject;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;

    ~BGSObjectInstance()
    {
        TBO_InstanceData* instance = instanceData;
        if (instance && _InterlockedDecrement(&instance->refCount) == 0)
            delete instance;
    }
};

class ScrapHeap;
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140dea610
void BSTArray<BGSObjectInstance, BSScrapArrayAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    BGSObjectInstance* first = static_cast<BGSObjectInstance*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~BGSObjectInstance();
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_DestructItems

// @f4 0x140dea660
namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_DestructItems {
struct RefObjectA
{
    virtual void Destroy(uint32_t flags) throw();
    volatile long refCount;     // 0x08
};

struct RefObjectB
{
    virtual void Unknown00() throw();
    virtual void Release() throw();
    volatile long refCount;     // 0x08
};

struct PtrA
{
    RefObjectA* object;
    ~PtrA() throw()
    {
        RefObjectA* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Destroy(1);
    }
};

struct PtrB
{
    RefObjectB* object;
    ~PtrB() throw()
    {
        RefObjectB* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            p->Release();
    }
};

struct Element
{
    uint64_t pad00;
    PtrA first;       // 0x08
    uint64_t pad10[2];
    PtrB second;      // 0x20
};

struct Array
{
    uint64_t pad00;
    Element* data;    // 0x08

    void BSTArray_EquippedWeapon_BSScrapArrayAllocator_DestructItems(uint32_t first, uint32_t count);
};

void Array::BSTArray_EquippedWeapon_BSScrapArrayAllocator_DestructItems(uint32_t first, uint32_t count)
{
    Element* element = &data[first];
    for (uint32_t i = 0; i < count; ++i)
        element[i].~Element();
}
}   // namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_DestructItems

// @f4 0x140dea870
namespace ns_NiQuaternion_FromAngleAxisZ {
struct Object;

struct Object
{
    float unknown000;
    float unknown004;
    float unknown008;
    float unknown00c;
};

float cosf_2(float);
float sinf_2(float);

void NiQuaternion_FromAngleAxisZ(Object* object, float amount)
{
    float scale;

    scale = sinf_2(amount * 0.5f);
    object->unknown00c = scale;
    scale = cosf_2(amount * 0.5f);
    object->unknown004 = 0.0f;
    object->unknown008 = 0.0f;
    object->unknown000 = scale;
}
}   // namespace ns_NiQuaternion_FromAngleAxisZ

// @f4 0x140dea8d0
namespace ns_Actor_GetAcrobatics {
extern float real_3f800000;

float Actor_GetAcrobatics()
{
    return real_3f800000;
}
}   // namespace ns_Actor_GetAcrobatics

// @f4 0x140dea8e0
namespace ns_Actor_GetActionSoundValue {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    long long unk328;
    long long unk330;
    long long unk338;
    long long unk340;
    long long unk348;
    long long unk350;
    long long unk358;
    long long unk360;
    long long unk368;
    long long unk370;
    long long unk378;
    long long unk380;
    long long unk388;
    long long unk390;
    unsigned char pad398;
    unsigned char pad399;
    unsigned char pad39a;
    unsigned char pad39b;
    unsigned int unk39c;
};

unsigned int Actor_GetActionSoundValue(C* self)
{
    return self->unk39c;
}
}   // namespace ns_Actor_GetActionSoundValue

// @f4 0x140dea8f0
namespace ns_Actor_GetActorLevel {
extern "C" {
    extern void TESActorBaseData_GetLevel(void* rcx);
}

void Actor_GetActorLevel(void* rcx) {
    void* rcx_ptr = *(void**)((uint8_t*)rcx + 0xe0);
    void* target_rcx = (void*)((uintptr_t)rcx_ptr + 0x68);

    TESActorBaseData_GetLevel(target_rcx);
}
}   // namespace ns_Actor_GetActorLevel

// @f4 0x140dea900
namespace ns_ActorState_GetAllowedToFly {
struct Object
{
    uint32_t ActorState_GetAllowedToFly() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 8; // 0x0C
    uint32_t flag : 1;    // bit 8
};

// Returns flag bit 8.
uint32_t Object::ActorState_GetAllowedToFly() const
{
    return flag;
}
}   // namespace ns_ActorState_GetAllowedToFly

// @f4 0x140dea910
namespace ns_ActorPackage_GetAllowsSwim {
// src: reasoned name (a flag test: bit 18 of the uint32_t at offset 0x24; its real name is not known yet).
uint8_t ActorPackage_GetAllowsSwim(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x24) & 0x40000) != 0;
}
}   // namespace ns_ActorPackage_GetAllowsSwim

// @f4 0x140dea920
namespace ns_ActorPackage_GetAlwaysSneak {
// src: reasoned name (a flag test: bit 17 of the uint32_t at offset 0x24; its real name is not known yet).
uint8_t ActorPackage_GetAlwaysSneak(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x24) & 0x20000) != 0;
}
}   // namespace ns_ActorPackage_GetAlwaysSneak

// @f4 0x140dea930
namespace ns_DialogueResponse_GetAnimArchTypeKeyword {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* DialogueResponse_GetAnimArchTypeKeyword(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_DialogueResponse_GetAnimArchTypeKeyword

// @f4 0x140dea940
namespace ns_ActorUtils_ArmorRatingVisitor_GetArmorCount {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int ActorUtils_ArmorRatingVisitor_GetArmorCount(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace ns_ActorUtils_ArmorRatingVisitor_GetArmorCount

// @f4 0x140dea950
namespace ns_BSTArray_GetAt_Actor {
struct Object
{
    uint32_t* BSTArray_GetAt_Actor(uint32_t index) const;

    uint8_t unk00[0x8];
    uint32_t* items; // 0x08
};

// The address of the item at the index.
uint32_t* Object::BSTArray_GetAt_Actor(uint32_t index) const
{
    return &items[index];
}
}   // namespace ns_BSTArray_GetAt_Actor

// @f4 0x140dea960
namespace ns_BSTHashMapBase_GetAt_Actor {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_Actor(void*);

void BSTHashMapBase_GetAt_Actor(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_Actor(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_Actor

// @f4 0x140dea970
namespace ns_BSTHashMapBase_GetAt_u_int_IBSTCreator_BSPathingRequest {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_u_int_IBSTCreator_BSPathingRequest(void*);

void BSTHashMapBase_GetAt_u_int_IBSTCreator_BSPathingRequest(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_u_int_IBSTCreator_BSPathingRequest(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_u_int_IBSTCreator_BSPathingRequest

// @f4 0x140dea980
namespace ns_BSTHashMapBase_GetAt_Actor_2 {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_Actor_3(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_Actor_3(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_Actor_2(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_Actor_2

// @f4 0x140dea9e0
namespace ns_BSTHashMapBase_GetAt_Actor_3 {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_Actor_4(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_Actor_4(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_Actor_3(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_Actor_3

// @f4 0x140deaa40
namespace ns_BSTScatterTableKernel_GetAt_Actor_5 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_Actor_5(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_Actor_5(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor_5

// @f4 0x140deaaa0
namespace ns_BSTScatterTableKernel_GetAt_Actor_6 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_Actor_6(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_Actor_6(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor_6

// @f4 0x140deab00
namespace ns_BSTScatterTableKernel_GetAt_Actor_7 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_Actor_7(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_Actor_7(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor_7

// @f4 0x140deab60
namespace ns_BSTScatterTableKernel_GetAt_Actor_8 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_Actor_8(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_Actor_8(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_Actor_8

// @f4 0x140deabc0
namespace ns_BSTScatterTableBase_GetAtImpl_Actor {
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_Actor(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x198);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_Actor

// @f4 0x140deac60
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_IBSTCreator_BSPathingRequest {
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_u_int_IBSTCreator_BSPathingRequest(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_IBSTCreator_BSPathingRequest

// @f4 0x140dead00
namespace ns_BSTScatterTableBase_GetAtImpl_Actor_2 {
// BSTScatterTableBase_GetAtImpl_Actor_2: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_Actor_3(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_Actor_2(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_Actor_2(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_Actor_3(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_Actor_2

// @f4 0x140dead60
namespace ns_BSTScatterTableBase_GetAtImpl_Actor_3 {
// BSTScatterTableBase_GetAtImpl_Actor_3: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_Actor_4(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_Actor_3(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_Actor_3(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_Actor_4(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_Actor_3

// @f4 0x140deae00
namespace ns_Actor_GetCannibal {
class Actor;

bool Actor_GetCannibal(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_GetCannibal

// @f4 0x140deae10
namespace ns_TESObjectWEAP_GetCantDrop {
struct TESObjectWEAP_GetCantDrop_Other
{
    bool IsSet() const { return flag ? true : false; }
    uint8_t  unk00[0x110];
    uint32_t unkLow : 17;
    uint32_t flag   : 1;
    uint32_t unkHigh : 14;
};

// Reasoned: the flag of the given object (bit 17 at 0x110), or this object's own (bit 17 at 0x2a8).
struct TESObjectWEAP_GetCantDrop_Object
{
    bool TESObjectWEAP_GetCantDrop(const TESObjectWEAP_GetCantDrop_Other* other) const;
    bool IsSet() const { return flag ? true : false; }

    uint8_t  unk00[0x2a8];
    uint32_t unkLow : 17;
    uint32_t flag   : 1;
    uint32_t unkHigh : 14;
};

bool TESObjectWEAP_GetCantDrop_Object::TESObjectWEAP_GetCantDrop(const TESObjectWEAP_GetCantDrop_Other* other) const
{
    if (other)
        return other->IsSet();
    return IsSet();
}
}   // namespace ns_TESObjectWEAP_GetCantDrop

// @f4 0x140deae30
namespace ns_TESForm_GetChildCanUse {
// src: reasoned name (a flag test: bit 29 of the uint32_t at offset 0x10; its real name is not known yet).
uint8_t TESForm_GetChildCanUse(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x10) & 0x20000000) != 0;
}
}   // namespace ns_TESForm_GetChildCanUse

// @f4 0x140deae40
namespace ns_TESRace_GetChildRace {
struct Object
{
    char pad00[0x1a0];
    uint32_t flags;             // 0x1a0

    uint32_t TESRace_GetChildRace() const;
};

uint32_t Object::TESRace_GetChildRace() const
{
    return (flags >> 2) & 1;
}
}   // namespace ns_TESRace_GetChildRace

// @f4 0x140deae50
namespace ns_CombatPathMovementMessage_GetClassType {
extern uint32_t CombatPathMovementMessage_GetClassType_local_static_guard;
extern const char string_824[];
extern uint32_t CombatPathMovementMessage_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatPathMovementMessage_GetClassType()
{
    if ((CombatPathMovementMessage_GetClassType_local_static_guard & 1) == 0) {
        CombatPathMovementMessage_GetClassType_local_static_guard |= 1;
        CombatPathMovementMessage_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_824);
    }
    return CombatPathMovementMessage_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathMovementMessage_GetClassType

// @f4 0x140deae90
namespace ns_MovementMessageNewPath_GetClassType {
extern int MovementMessageNewPath_GetClassType_icrc;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int MovementMessageNewPath_GetClassType()
{
    if (MovementMessageNewPath_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&MovementMessageNewPath_GetClassType_icrc, "MovementMessageNewPath", 0, 0);
    }
    return MovementMessageNewPath_GetClassType_icrc;
}
}   // namespace ns_MovementMessageNewPath_GetClassType

// @f4 0x140deaed0
namespace ns_MovementMessagePathComplete_GetClassType {
extern int MovementMessagePathComplete_GetClassType_icrc;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int MovementMessagePathComplete_GetClassType()
{
    if (MovementMessagePathComplete_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&MovementMessagePathComplete_GetClassType_icrc, "MovementMessagePathComplete", 0, 0);
    }
    return MovementMessagePathComplete_GetClassType_icrc;
}
}   // namespace ns_MovementMessagePathComplete_GetClassType

// @f4 0x140deaf10
namespace ns_MovementMessagePathFailed_GetClassType {
extern int MovementMessagePathFailed_GetClassType_icrc;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int MovementMessagePathFailed_GetClassType()
{
    if (MovementMessagePathFailed_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&MovementMessagePathFailed_GetClassType_icrc, "MovementMessagePathFailed", 0, 0);
    }
    return MovementMessagePathFailed_GetClassType_icrc;
}
}   // namespace ns_MovementMessagePathFailed_GetClassType

// @f4 0x140deaf50
namespace ns_MovementMessageUpdateRequestImmediate_GetClassType {
extern int MovementMessageUpdateRequestImmediate_GetClassType_icrc;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int MovementMessageUpdateRequestImmediate_GetClassType()
{
    if (MovementMessageUpdateRequestImmediate_GetClassType_icrc == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&MovementMessageUpdateRequestImmediate_GetClassType_icrc, "MovementMessageNewPathImmediate", 0, 0);
    }
    return MovementMessageUpdateRequestImmediate_GetClassType_icrc;
}
}   // namespace ns_MovementMessageUpdateRequestImmediate_GetClassType

// @f4 0x140deafe0
namespace ns_bhkCharacterController_GetCurrentState {
struct Object;

struct Member2a0_Object
{
	char data[0x18];
};

struct Object
{
	char pad00[0x2a0];
	Member2a0_Object k2a0;
	unsigned __int64 u2b8;
};

unsigned int hknpCharacterContext_getState(void*);
void hknpCharacterStateManager_getState(unsigned __int64, unsigned int);

void bhkCharacterController_GetCurrentState(Object* apThis)
{
	unsigned __int64 v0 = apThis->u2b8;
	unsigned int r0 = hknpCharacterContext_getState(&apThis->k2a0);
	hknpCharacterStateManager_getState(v0, (unsigned int)r0);
}
}   // namespace ns_bhkCharacterController_GetCurrentState

// @f4 0x140deb060
namespace ns_Actor_GetEditorLocation_void {
struct Obj {
    char m_pad_0x0[0x2f8];
    void* m_value;
};

void* Actor_GetEditorLocation(Obj* self) { return self->m_value; }
}   // namespace ns_Actor_GetEditorLocation_void

// @f4 0x140deb070
namespace ns_AIProcess_GetEmotionsDisposition {
// Returns zero.
int AIProcess_GetEmotionsDisposition() { return 0; }
}   // namespace ns_AIProcess_GetEmotionsDisposition

// @f4 0x140deb080
namespace ns_AIProcess_GetEquippedWeapons {
uint64_t AIProcess_ForEachEquippedItem_lambda_8c842921(uint64_t, uint8_t, uint64_t);

uint32_t AIProcess_GetEquippedWeapons(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    uint64_t outputValue2;
    outputValue1 = arg2;
    outputValue2 = reinterpret_cast<uintptr_t>(&outputValue1);
    AIProcess_ForEachEquippedItem_lambda_8c842921(arg1, 0x2b, reinterpret_cast<uintptr_t>(&outputValue2));
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0x18);
    return value4;
}
}   // namespace ns_AIProcess_GetEquippedWeapons

// @f4 0x140deb0b0
namespace ns_Actor_GetEquippedWeight {
// Tests the object's state.  src: reasoned name
extern "C" bool Actor_IsOnMount(void* self);

// Computes the fallback value.  src: reasoned name
extern "C" float Actor_CalcEquippedWeight(void* self);

// The owner.  src: reasoned name
struct Self
{
    char pad000[0x3ac];
    float m_f3ac;  // 0x3ac
};

// Returns the object's value, or a fallback.
// src: reasoned name
float Actor_GetEquippedWeight(Self* self)
{
    if (Actor_IsOnMount(self))
        return 0.0f;

    if (self->m_f3ac >= 0.0f)
        return self->m_f3ac;

    return Actor_CalcEquippedWeight(self);
}
}   // namespace ns_Actor_GetEquippedWeight

// @f4 0x140deb100
namespace ns_Actor_GetExclusiveBranch {
struct Obj {
    char m_pad_0x0[0x370];
    void* m_value;
};

void* Actor_GetExclusiveBranch(Obj* self) { return self->m_value; }
}   // namespace ns_Actor_GetExclusiveBranch

// @f4 0x140deb110
namespace ns_BGSBodyPart_GetExplosionChance {
// movzx eax, byte ptr [rcx + 0x118]. // src: reasoned name

unsigned char BGSBodyPart_GetExplosionChance(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x118);
}
}   // namespace ns_BGSBodyPart_GetExplosionChance

// @f4 0x140deb120
namespace ns_BGSBodyPart_GetExplosionSpecialDebris {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint8_t unk50;
};

void* BGSBodyPart_GetExplosionSpecialDebris(UnkObject* self) {
    return &self->unk50;
}
}   // namespace ns_BGSBodyPart_GetExplosionSpecialDebris

// @f4 0x140deb130
namespace ns_BGSBodyPart_GetExplosionSpecialDebrisScale {
float BGSBodyPart_GetExplosionSpecialDebrisScale(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x110);
}
}   // namespace ns_BGSBodyPart_GetExplosionSpecialDebrisScale

// @f4 0x140deb140
namespace ns_ActorPackage_GetFOEnableAggroRadiusBehavior {
// src: reasoned name (a flag test: bit 6 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableAggroRadiusBehavior(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x40) != 0;
}
}   // namespace ns_ActorPackage_GetFOEnableAggroRadiusBehavior

// @f4 0x140deb150
namespace ns_ActorPackage_GetFOEnableAvoidRadiationBehavior {
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    bool flag : 1;
};
bool ActorPackage_GetFOEnableAvoidRadiationBehavior(const Record* record)
{
    return record->flag;
}
}   // namespace ns_ActorPackage_GetFOEnableAvoidRadiationBehavior

// @f4 0x140deb160
namespace ns_ActorPackage_GetFOEnableFriendlyFireComments {
// src: reasoned name (a flag test: bit 5 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableFriendlyFireComments(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x20) != 0;
}
}   // namespace ns_ActorPackage_GetFOEnableFriendlyFireComments

// @f4 0x140deb170
namespace ns_ActorPackage_GetFOEnableGreetCorpseBehavior {
// src: reasoned name (a flag test: bit 3 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableGreetCorpseBehavior(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x8) != 0;
}
}   // namespace ns_ActorPackage_GetFOEnableGreetCorpseBehavior

// @f4 0x140deb180
namespace ns_ActorPackage_GetFOEnableHellosToPlayer {
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    bool flag : 1;
};
bool ActorPackage_GetFOEnableHellosToPlayer(const Record* record)
{
    return record->flag;
}
}   // namespace ns_ActorPackage_GetFOEnableHellosToPlayer

// @f4 0x140deb190
namespace ns_ActorPackage_GetFOEnableIdleChatterBehavior {
struct Unk {
    int unk00; int unk04; int unk08; int unk0c; int unk10;
    int unk14; int unk18; int unk1c; int unk20; int unk24;
    unsigned short unk28 : 7;
    unsigned short unk28_high : 1;
    bool ActorPackage_GetFOEnableIdleChatterBehavior();
};

bool Unk::ActorPackage_GetFOEnableIdleChatterBehavior()
{
    return unk28_high;
}
}   // namespace ns_ActorPackage_GetFOEnableIdleChatterBehavior

// @f4 0x140deb1a0
namespace ns_ActorPackage_GetFOEnableIdleChatterOffforScene {
struct Object
{
    bool ActorPackage_GetFOEnableIdleChatterOffforScene() const;

    uint8_t unk00[0x28];
    uint16_t unkBits : 10; // 0x28
    uint16_t flag : 1;    // bit 10
};

// Returns flag bit 10.
bool Object::ActorPackage_GetFOEnableIdleChatterOffforScene() const
{
    return flag;
}
}   // namespace ns_ActorPackage_GetFOEnableIdleChatterOffforScene

// @f4 0x140deb1b0
namespace ns_ActorPackage_GetFOEnableObserveCombatBehavior {
// src: reasoned name (a flag test: bit 2 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableObserveCombatBehavior(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x4) != 0;
}
}   // namespace ns_ActorPackage_GetFOEnableObserveCombatBehavior

// @f4 0x140deb1c0
namespace ns_ActorPackage_GetFOEnableRandomConversations {
// src: reasoned name (a flag test: bit 1 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableRandomConversations(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x2) != 0;
}
}   // namespace ns_ActorPackage_GetFOEnableRandomConversations

// @f4 0x140deb1d0
namespace ns_ActorPackage_GetFOEnableReactionToPlayerActions {
// src: reasoned name (a flag test: bit 4 of the uint8_t at offset 0x28; its real name is not known yet).
uint8_t ActorPackage_GetFOEnableReactionToPlayerActions(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0x28) & 0x10) != 0;
}
}   // namespace ns_ActorPackage_GetFOEnableReactionToPlayerActions

// @f4 0x140deb1e0
namespace ns_ActorPackage_GetFOEnableWorldInteractions {
struct Object
{
    bool ActorPackage_GetFOEnableWorldInteractions() const;

    uint8_t unk00[0x28];
    uint16_t unkBits : 9; // 0x28
    uint16_t flag : 1;    // bit 9
};

// Returns flag bit 9.
bool Object::ActorPackage_GetFOEnableWorldInteractions() const
{
    return flag;
}
}   // namespace ns_ActorPackage_GetFOEnableWorldInteractions

// @f4 0x140deb1f0
namespace ns_IMovementState_GetFaceTargetSource {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
};


void IMovementState_GetFaceTargetSource(Object* apArg1)
{
    apArg1->vf26();
}
}   // namespace ns_IMovementState_GetFaceTargetSource

// @f4 0x140deb200
namespace ns_BSTFactoryManager_GetFactory_Actor {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry { uint32_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    ScatterTable table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_Actor

// @f4 0x140deb4c0
namespace ns_BSTScatterTableKernel_GetNewEntry_Actor {
// BSTScatterTableEntry<uint, BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>*>: one slot of the hash table.
struct UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry {
    uint32_t key;
    void* value;
    UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSTFreeListElem<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>*: the counts of a hash table.
struct UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* GetNewEntry(UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntryKernel::GetNewEntry(UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* entries)
{
    UintBSTFreeListElemActorMovementMessageMap16_RawMessageHandlerWrapperTypeEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Actor

// @f4 0x140deb520
namespace ns_BSTScatterTableKernel_GetNewEntry_Actor_2 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSResponse<BSFixedString,Actor,BSFixedString,DoNothingUnhandledPolicy>,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSResponseBSFixedStringActorBSFixedStringDoNothingUnhandledPolicyBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Actor_2

// @f4 0x140deb6b0
namespace ns_Calendar_GetPackedDate {
extern "C" int Calendar_GetYear(void* self);
extern "C" char Calendar_GetDay(void* self);
extern "C" int Calendar_GetMonth(void* self);

extern "C" int Calendar_GetPackedDate(void* self)
{
    int a = Calendar_GetYear(self);
    int b = Calendar_GetDay(self);
    int c = Calendar_GetMonth(self);
    return ((a << 4) | c) << 9 | b;
}
}   // namespace ns_Calendar_GetPackedDate

// @f4 0x140deb710
namespace ns_Actor_GetPowerAttackPercent {
class Actor;

bool Actor_GetPowerAttackPercent(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_GetPowerAttackPercent

// @f4 0x140deb720
namespace ns_TESActorBaseData_GetProtected {
// src: reasoned name (a flag test: bit 11 of the uint32_t at offset 0x8; its real name is not known yet).
uint8_t TESActorBaseData_GetProtected(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x8) & 0x800) != 0;
}
}   // namespace ns_TESActorBaseData_GetProtected

// @f4 0x140deb730
namespace ns_TESObjectWEAP_GetReach {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float TESObjectWEAP_GetReach(char* arg0, char* arg1)
{
    if (arg1 != 0) {
        float value2 = *reinterpret_cast<float*>((arg1 + 0xCC));
        return value2;
    }
    float value1 = *reinterpret_cast<float*>((arg0 + 0x264));
    return value1;
}
}   // namespace ns_TESObjectWEAP_GetReach

// @f4 0x140deb750
namespace ns_FleePackage_GetRefFleeTo {
// FleePackage_GetRefFleeTo: returns the 32-bit handle at +0xF4 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint32_t unkF0;  // F0
    uint32_t handle;  // F4

    Handle FleePackage_GetRefFleeTo();
};

Handle Object::FleePackage_GetRefFleeTo()
{
    return Handle(handle);
}
}   // namespace ns_FleePackage_GetRefFleeTo

// @f4 0x140deb760
namespace ns_Crime_GetReportedflag {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int Crime_GetReportedflag(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_Crime_GetReportedflag

// @f4 0x140deb770
namespace ns_Actor_GetResetAI {
struct Obj {
    char m_pad_0x0[0x2d0];
    unsigned m_value;
};

unsigned Actor_GetResetAI(Obj* self) { return (self->m_value >> 17) & 1; }
}   // namespace ns_Actor_GetResetAI

// @f4 0x140deb780
namespace ns_ActorState_GetRunning {
void ActorState_DoGetMoveModeBits(void*, int);

void ActorState_GetRunning(void* apArg1)
{
    ActorState_DoGetMoveModeBits(apArg1, 0x80);
}
}   // namespace ns_ActorState_GetRunning

// @f4 0x140deb790
namespace ns_TES_GetSaveGridXY {
// src: REASONED copies the observed fields in order.
void CopyDword78To0And7CTo4(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[30];
    dest[1] = src[31];
}
}   // namespace ns_TES_GetSaveGridXY

// @f4 0x140deb7a0
namespace ns_ActorPackage_GetServicesEnabled {
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    bool flag : 1;
};
bool ActorPackage_GetServicesEnabled(const Record* record)
{
    return record->flag;
}
}   // namespace ns_ActorPackage_GetServicesEnabled

// @f4 0x140deb7b0
namespace ns_Actor_GetSoundCallbackSuccess {
struct Obj {
    char m_pad_0x0[0x2d0];
    unsigned m_value;
};

unsigned Actor_GetSoundCallbackSuccess(Obj* self) { return (self->m_value >> 28) & 1; }
}   // namespace ns_Actor_GetSoundCallbackSuccess

// @f4 0x140deb7c0
namespace ns_Actor_GetSpeakingAnimArchType {
struct Obj {
    char m_pad_0x0[0x310];
    void* m_value;
};

void* Actor_GetSpeakingAnimArchType(Obj* self) { return self->m_value; }
}   // namespace ns_Actor_GetSpeakingAnimArchType

// @f4 0x140deb7d0
namespace ns_ActorState_GetStanceModifier {
// Reasoned: 1 when the 4-bit mode in bits 14-17 of the flags at 0x0c is 6 or 8, else 0.
struct ActorState_GetStanceModifier_Object
{
    int32_t ActorState_GetStanceModifier() const;

    uint8_t  unk00[0xc];
    uint32_t unkLow : 14; // 0x0c
    uint32_t mode : 4;    // bits 14-17
    uint32_t unkHigh : 14;
};

int32_t ActorState_GetStanceModifier_Object::ActorState_GetStanceModifier() const
{
    bool result = mode == 6 || mode == 8;
    return result;
}
}   // namespace ns_ActorState_GetStanceModifier

// @f4 0x140deb7f0
namespace ns_PlayerCharacter_GetStealWarning {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    long long unk328;
    long long unk330;
    long long unk338;
    long long unk340;
    long long unk348;
    long long unk350;
    long long unk358;
    long long unk360;
    long long unk368;
    long long unk370;
    long long unk378;
    long long unk380;
    long long unk388;
    long long unk390;
    long long unk398;
    long long unk3a0;
    long long unk3a8;
    long long unk3b0;
    long long unk3b8;
    long long unk3c0;
    long long unk3c8;
    long long unk3d0;
    long long unk3d8;
    long long unk3e0;
    long long unk3e8;
    long long unk3f0;
    long long unk3f8;
    long long unk400;
    long long unk408;
    long long unk410;
    long long unk418;
    long long unk420;
    long long unk428;
    long long unk430;
    long long unk438;
    long long unk440;
    long long unk448;
    long long unk450;
    long long unk458;
    long long unk460;
    long long unk468;
    long long unk470;
    long long unk478;
    long long unk480;
    long long unk488;
    long long unk490;
    long long unk498;
    long long unk4a0;
    long long unk4a8;
    long long unk4b0;
    long long unk4b8;
    long long unk4c0;
    long long unk4c8;
    long long unk4d0;
    long long unk4d8;
    long long unk4e0;
    long long unk4e8;
    long long unk4f0;
    long long unk4f8;
    long long unk500;
    long long unk508;
    long long unk510;
    long long unk518;
    long long unk520;
    long long unk528;
    long long unk530;
    long long unk538;
    long long unk540;
    long long unk548;
    long long unk550;
    long long unk558;
    long long unk560;
    long long unk568;
    long long unk570;
    long long unk578;
    long long unk580;
    long long unk588;
    long long unk590;
    long long unk598;
    long long unk5a0;
    long long unk5a8;
    long long unk5b0;
    long long unk5b8;
    long long unk5c0;
    long long unk5c8;
    long long unk5d0;
    long long unk5d8;
    long long unk5e0;
    long long unk5e8;
    long long unk5f0;
    long long unk5f8;
    long long unk600;
    long long unk608;
    long long unk610;
    long long unk618;
    long long unk620;
    long long unk628;
    long long unk630;
    long long unk638;
    long long unk640;
    long long unk648;
    long long unk650;
    long long unk658;
    long long unk660;
    long long unk668;
    long long unk670;
    long long unk678;
    long long unk680;
    long long unk688;
    long long unk690;
    long long unk698;
    long long unk6a0;
    long long unk6a8;
    long long unk6b0;
    long long unk6b8;
    long long unk6c0;
    long long unk6c8;
    long long unk6d0;
    long long unk6d8;
    long long unk6e0;
    long long unk6e8;
    long long unk6f0;
    long long unk6f8;
    long long unk700;
    long long unk708;
    long long unk710;
    long long unk718;
    long long unk720;
    long long unk728;
    long long unk730;
    long long unk738;
    long long unk740;
    long long unk748;
    long long unk750;
    long long unk758;
    long long unk760;
    long long unk768;
    long long unk770;
    long long unk778;
    long long unk780;
    long long unk788;
    long long unk790;
    long long unk798;
    long long unk7a0;
    long long unk7a8;
    long long unk7b0;
    long long unk7b8;
    long long unk7c0;
    long long unk7c8;
    long long unk7d0;
    long long unk7d8;
    long long unk7e0;
    long long unk7e8;
    long long unk7f0;
    long long unk7f8;
    long long unk800;
    long long unk808;
    long long unk810;
    long long unk818;
    long long unk820;
    long long unk828;
    long long unk830;
    long long unk838;
    long long unk840;
    long long unk848;
    long long unk850;
    long long unk858;
    long long unk860;
    long long unk868;
    long long unk870;
    long long unk878;
    long long unk880;
    long long unk888;
    long long unk890;
    long long unk898;
    long long unk8a0;
    long long unk8a8;
    long long unk8b0;
    long long unk8b8;
    long long unk8c0;
    long long unk8c8;
    long long unk8d0;
    long long unk8d8;
    long long unk8e0;
    long long unk8e8;
    long long unk8f0;
    long long unk8f8;
    long long unk900;
    long long unk908;
    long long unk910;
    long long unk918;
    long long unk920;
    long long unk928;
    long long unk930;
    long long unk938;
    long long unk940;
    long long unk948;
    long long unk950;
    long long unk958;
    long long unk960;
    long long unk968;
    long long unk970;
    long long unk978;
    long long unk980;
    long long unk988;
    long long unk990;
    long long unk998;
    long long unk9a0;
    long long unk9a8;
    long long unk9b0;
    long long unk9b8;
    long long unk9c0;
    long long unk9c8;
    long long unk9d0;
    long long unk9d8;
    long long unk9e0;
    long long unk9e8;
    long long unk9f0;
    long long unk9f8;
    long long unka00;
    unsigned int unka08;
};

unsigned int PlayerCharacter_GetStealWarning(C* self)
{
    return self->unka08;
}
}   // namespace ns_PlayerCharacter_GetStealWarning

// @f4 0x140deb800
namespace ns_ActorState_GetTalkingToPlayer {
struct Object
{
    uint32_t ActorState_GetTalkingToPlayer() const;

    uint8_t unk00[0x8];
    uint32_t unkBits : 28; // 0x08
    uint32_t flag : 1;    // bit 28
};

// Returns flag bit 28.
uint32_t Object::ActorState_GetTalkingToPlayer() const
{
    return flag;
}
}   // namespace ns_ActorState_GetTalkingToPlayer

// @f4 0x140deb810
namespace ns_ActorPackage_GetTarget {
// ActorPackage_GetTarget: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle ActorPackage_GetTarget();
};

Handle Object::ActorPackage_GetTarget()
{
    return Handle(handle);
}
}   // namespace ns_ActorPackage_GetTarget

// @f4 0x140deb820
namespace ns_Actor_GetTargetStatsObject {
struct Member
{
    uint8_t unk00;
};

struct Owner
{
    uint8_t unk00[0x110];
    Member member; // 0x110
};

// The owner of the member (the member lives at 0x110).
Owner* Actor_GetTargetStatsObject(Member* member)
{
    return reinterpret_cast<Owner*>(reinterpret_cast<uint8_t*>(member) - 0x110);
}
}   // namespace ns_Actor_GetTargetStatsObject

// @f4 0x140deb830
namespace ns_TESFaction_GetTrackCrime {
// src: reasoned name (a flag test: bit 6 of the uint32_t at offset 0x58; its real name is not known yet).
uint8_t TESFaction_GetTrackCrime(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x58) & 0x40) != 0;
}
}   // namespace ns_TESFaction_GetTrackCrime

// @f4 0x140deb840
namespace ns_TrespassPackage_GetTrespassOwner {
struct Object {
    uint8_t pad0[0xd0];
    void* field_d0;
};

void* TrespassPackage_GetTrespassOwner(Object* obj)
{
    return obj->field_d0;
}
}   // namespace ns_TrespassPackage_GetTrespassOwner

// @f4 0x140deb850
namespace ns_BSNavmesh_GetTriangle_Safe {
struct BSNavmesh_GetTriangle_Safe_Entry
{
    uint8_t data[0x18];
};

// Reasoned: entry i (24-byte entries at 0x28, count at 0x38), or NULL out of range.
struct BSNavmesh_GetTriangle_Safe_Table
{
    BSNavmesh_GetTriangle_Safe_Entry* BSNavmesh_GetTriangle_Safe(uint16_t index);

    uint8_t              unk00[0x28];
    BSNavmesh_GetTriangle_Safe_Entry* entries; // 0x28
    uint64_t             unk30;
    uint32_t             count;   // 0x38
};

BSNavmesh_GetTriangle_Safe_Entry* BSNavmesh_GetTriangle_Safe_Table::BSNavmesh_GetTriangle_Safe(uint16_t index)
{
    if (index < count)
        return &entries[index];
    return NULL;
}
}   // namespace ns_BSNavmesh_GetTriangle_Safe

// @f4 0x140deb870
namespace ns_bhkCharacterController_GetUseCharRB {
extern uint8_t bhkCharacterController_bUseCharacterRBS_uValue_str;

uint32_t bhkCharacterController_GetUseCharRB()
{
    return bhkCharacterController_bUseCharacterRBS_uValue_str;
}
}   // namespace ns_bhkCharacterController_GetUseCharRB

// @f4 0x140deb880
namespace ns_DialogueResponse_GetUseEmotion {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

unsigned int DialogueResponse_GetUseEmotion(UnkObject* self) {
    return self->unk38;
}
}   // namespace ns_DialogueResponse_GetUseEmotion

// @f4 0x140deb890
namespace ns_Actor_GetUsesAttackPercents {
class Actor;

bool Actor_GetUsesAttackPercents(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_GetUsesAttackPercents

// @f4 0x140deb8a0
namespace ns_Actor_GetVampireFeed {
class Actor;

bool Actor_GetVampireFeed(const Actor*)
{
    return false;
}
}   // namespace ns_Actor_GetVampireFeed

// @f4 0x140deb8b0
namespace ns_TESFaction_GetVendorFaction {
// src: reasoned name (a flag test: bit 14 of the uint32_t at offset 0x58; its real name is not known yet).
uint8_t TESFaction_GetVendorFaction(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x58) & 0x4000) != 0;
}
}   // namespace ns_TESFaction_GetVendorFaction

// @f4 0x140deb8c0
namespace ns_TESPackage_GetWaiting {
struct Record
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    bool flag : 1;
};
bool TESPackage_GetWaiting(const Record* record)
{
    return record->flag;
}
}   // namespace ns_TESPackage_GetWaiting

// @f4 0x140deb8d0
namespace ns_Actor_GoToPrison {
class Actor;

// src: RTTI (slot 218 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Actor_GoToPrison(Actor* object)
{
}
}   // namespace ns_Actor_GoToPrison

// @f4 0x140deb8e0
namespace ns_TESRace_GoesOverWater {
struct Object;

struct Object
{
	char pad00[0x1a0];
	unsigned int u1a0;
	char pad1a4[0x34];
	unsigned int u1d8;
};

unsigned char TESRace_GoesOverWater(Object* apThis)
{
	if (!((unsigned char)(apThis->u1a0 >> 7) & 1))
	{
	unsigned int v0 = apThis->u1d8 >> 2;
	if (!((unsigned char)(v0) & 1))
	{
	return 0;
	}
	}
	return 1;
}
}   // namespace ns_TESRace_GoesOverWater

// @f4 0x140deb900
namespace ns_DoNothingUnhandledPolicy_BSFixedString_HandleUnhandled {
// Empty stub: performs no work and returns to the caller.
void __stdcall DoNothingUnhandledPolicy_BSFixedString_HandleUnhandled() {}
}   // namespace ns_DoNothingUnhandledPolicy_BSFixedString_HandleUnhandled

// @f4 0x140deb910
namespace ns_AIProcess_HasCachedValues {
// AIProcess_HasCachedValues: whether the pointer at +0x58 is set.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    void*    value;  // 58

    bool AIProcess_HasCachedValues();
};

bool Object::AIProcess_HasCachedValues()
{
    return value != 0;
}
}   // namespace ns_AIProcess_HasCachedValues

// @f4 0x140deb920
namespace ns_bhkCharacterController_HasPhysicsStepSubscriptions {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
};


void bhkCharacterController_HasPhysicsStepSubscriptions(Object* apArg1)
{
    apArg1->vf70();
}
}   // namespace ns_bhkCharacterController_HasPhysicsStepSubscriptions

// @f4 0x140deb930
namespace ns_BSTScatterTableKernel_HashToEntry_Actor {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_Actor(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_Actor

// @f4 0x140deb950
namespace ns_BSTScatterTableKernel_HashToEntry_Actor_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_Actor_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_Actor_2

// @f4 0x140deb970
namespace ns_BSTScatterTableKernel_HashToEntry_Actor_3 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_Actor_3(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_Actor_3

// @f4 0x140deb990
namespace ns_BSTScatterTableKernel_HashToEntry_Actor_4 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_Actor_4(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_Actor_4

// @f4 0x140deb9b0
namespace ns_BSTScatterTableKernel_HashToEntry_Actor_5 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_Actor_5(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_Actor_5

// @f4 0x140deb9d0
namespace ns_BSTScatterTableKernel_HashToEntry_Actor_6 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_Actor_6(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_Actor_6

// @f4 0x140deb9f0
namespace ns_BSTScatterTableKernel_HashToIndex_Actor {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_Actor(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_Actor

// @f4 0x140deba00
namespace ns_BSTScatterTableKernel_HashToIndex_Actor_2 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_Actor_2(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_Actor_2

// @f4 0x140deba10
namespace ns_BSTScatterTableKernel_HashToIndex_Actor_3 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_Actor_3(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_Actor_3

// @f4 0x140deba20
namespace ns_PlayerCharacter_IncNumCrimes {
// Reasoned: per-slot counters at 0xbe0.
struct PlayerCharacter_IncNumCrimes_Object
{
    void PlayerCharacter_IncNumCrimes(int32_t slot, int32_t amount);

    uint8_t unk000[0xbe0];
    int32_t counters[1]; // 0xbe0
};

void PlayerCharacter_IncNumCrimes_Object::PlayerCharacter_IncNumCrimes(int32_t slot, int32_t amount)
{
    counters[slot] += amount;
}
}   // namespace ns_PlayerCharacter_IncNumCrimes

// @f4 0x140deba30
namespace ns_VATS_IncrementKillCount {
// inc dword ptr [rcx + 0x80]. // src: reasoned name

void VATS_IncrementKillCount(void* self, void* a2)
{
    ++(*(int*)((char*)self + 0x80));
}
}   // namespace ns_VATS_IncrementKillCount

// @f4 0x140deba40
namespace ns_BSTFreeList_ActorMovementMessageMap_16_RawMessageHandlerWrapperType_Init {
struct BSTFreeListElem {
    char rawElem[24];
    BSTFreeListElem* pNext;
};

struct BSTFreeList {
    void* vtable;
    volatile long uiLock;
    BSTFreeListElem* pFree;
};

// BSTFreeList<ActorMovementMessageMap<16>::RawMessageHandlerWrapperType>::Init  // src: PDB 1.10.155
void BSTFreeList_ActorMovementMessageMap_16_RawMessageHandlerWrapperType_Init(BSTFreeList* freeList, unsigned int auiNumElem, BSTFreeListElem* apElem)
{
    freeList->pFree = apElem;
    while (_InterlockedCompareExchange(&freeList->uiLock, 1, 0) != 0)
        ;
    _mm_mfence();
    unsigned int count = auiNumElem - 1;
    if (count != 0) {
        unsigned __int64 remaining = count;
        do {
            apElem->pNext = apElem + 1;
            ++apElem;
            --remaining;
        } while (remaining != 0);
    }
    apElem->pNext = nullptr;
    _mm_mfence();
    _InterlockedCompareExchange(&freeList->uiLock, 0, 1);
}
}   // namespace ns_BSTFreeList_ActorMovementMessageMap_16_RawMessageHandlerWrapperType_Init

// @f4 0x140debaa0
namespace ns_BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_295;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer;
Singleton* DefaultMessageMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_295)
        BSTSingletonSDMBase_pinstanceS_295 = DefaultMessageMap_ctor(&BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140debad0
namespace ns_BSTSingletonSDMBase_InitSDM_Actor {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_295;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer;
Singleton* DefaultMessageMap_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Actor()
{
    if (!BSTSingletonSDMBase_pinstanceS_295)
        BSTSingletonSDMBase_pinstanceS_295 = DefaultMessageMap_ctor(&BSTSingletonSDMOpStaticBuffer_DefaultMessageMap_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Actor

// @f4 0x140debb00
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_Actor_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_Actor_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_InitialReserve

// @f4 0x140debb40
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialReserve {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialReserve

// @f4 0x140debb80
namespace ns_BSTArray_InitialReserve_Actor {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_Actor(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_Actor(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 4);
}
}   // namespace ns_BSTArray_InitialReserve_Actor

// @f4 0x140debbc0
namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_InitialReserve {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_BGSObjectInstance_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_BGSObjectInstance_BSScrapArrayAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 16);
}
}   // namespace ns_BSTArray_BGSObjectInstance_BSScrapArrayAllocator_InitialReserve

// @f4 0x140debc00
namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor8ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x8) && count) {
        entries->size = count;
    }
}
}   // namespace ns_BSTArray_TESBoundObject_BSScrapArrayAllocator_InitialSetup

// @f4 0x140debe10
namespace ns_MagicTarget_IsEffectTarget {
// MagicTarget_IsEffectTarget: 20 bytes.
// Nullary predicate: reports whether the callee returns a non-null result.

void* MagicTarget_FindEffect();

bool MagicTarget_IsEffectTarget()
{
    return MagicTarget_FindEffect() != 0;
}
}   // namespace ns_MagicTarget_IsEffectTarget

// @f4 0x140debf00
namespace ns_ActorState_IsSleeping {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool ActorState_IsSleeping(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*)>(arg0))[36](arg0);
    bool value3 = result2 == 7;
    return value3;
}
}   // namespace ns_ActorState_IsSleeping

// @f4 0x140debf50
namespace ns_BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_KillSDM {
extern "C" void BSTScatterTableBase_dtor_Actor(void* self);
extern "C" void* BSTFreeList_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_295;

extern "C" void BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_KillSDM()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_295;
    if (obj != nullptr) {
        BSTSingletonSDMBase_pinstanceS_295 = nullptr;
        BSTScatterTableBase_dtor_Actor(reinterpret_cast<uint8_t*>(obj) + 0x220);
        *reinterpret_cast<void**>(obj) = &BSTFreeList_vftable;
        BSTSingletonSDMBase_pinstanceS_295 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_DefaultMessageMap_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140debfa0
namespace ns_BSTSingletonSDMBase_KillSDM_Actor {
extern "C" void BSTScatterTableBase_dtor_Actor(void* self);
extern "C" void* BSTFreeList_vftable;
extern "C" void* BSTSingletonSDMBase_pinstanceS_295;

extern "C" void BSTSingletonSDMBase_KillSDM_Actor()
{
    void* obj = BSTSingletonSDMBase_pinstanceS_295;
    if (obj != nullptr) {
        BSTSingletonSDMBase_pinstanceS_295 = nullptr;
        BSTScatterTableBase_dtor_Actor(reinterpret_cast<uint8_t*>(obj) + 0x220);
        *reinterpret_cast<void**>(obj) = &BSTFreeList_vftable;
        BSTSingletonSDMBase_pinstanceS_295 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Actor

// @f4 0x140dec030
namespace ns_Actor_MagicTargetIsActor {
class Actor;

bool Actor_MagicTargetIsActor(const Actor*)
{
    return true;
}
}   // namespace ns_Actor_MagicTargetIsActor

// @f4 0x140dec040
namespace ns_bhkCharacterControllerCinfo_MarkFlag {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
};
void bhkCharacterControllerCinfo_MarkFlag(UnknownRecord* record, int value)
{
    record->unk64 |= value;
}
}   // namespace ns_bhkCharacterControllerCinfo_MarkFlag

// @f4 0x140dec050
namespace ns_FleePackage_ModFleeTimer {
struct Object;

struct Object
{
	char pad00[0xec];
	float fec;
};

void FleePackage_ModFleeTimer(Object* apThis, float afArg1)
{
	apThis->fec = afArg1 + apThis->fec;
}
}   // namespace ns_FleePackage_ModFleeTimer

// @f4 0x140dec070
namespace ns_TrespassPackage_ModNumberActors {
struct Record
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int unk9c;
    int unka0;
    int unka4;
    int unka8;
    int unkac;
    int unkb0;
    int unkb4;
    int unkb8;
    int unkbc;
    int unkc0;
    int unkc4;
    int unkc8;
    int unkcc;
    int unkd0;
    int unkd4;
    int unkd8;
    int unkdc;
    int unke0;
};
void TrespassPackage_ModNumberActors(Record* record, int value)
{
    record->unke0 += value;
}
}   // namespace ns_TrespassPackage_ModNumberActors

// @f4 0x140dec080
namespace ns_Movement_MaxSpeeds_ModifyRotationSpeeds {
struct Object;

struct Object
{
    uint8_t pad0[0x40u];
    float m40; // +0x40
    float m44; // +0x44
    float m48; // +0x48
    float m4c; // +0x4c
    float m50; // +0x50
    float m54; // +0x54
    float m58; // +0x58
    float m5c; // +0x5c
    float m60; // +0x60
    float m64; // +0x64
    float m68; // +0x68
    float m6c; // +0x6c
};


void Movement_MaxSpeeds_ModifyRotationSpeeds(Object* apArg1, float apArg2)
{
    if (apArg2 >= 0.0f)
    {
        float value;
        value = apArg2 * apArg1->m44;
        (&apArg1->m40)[0] = apArg2 * ((&apArg1->m40)[0]);
        (&apArg1->m44)[0] = value;
        apArg1->m48 = apArg2 * apArg1->m48;
        (&apArg1->m4c)[0] = (apArg2 * (apArg1->m4c));
        apArg1->m50 = apArg2 * (apArg1->m50);
        (&apArg1->m54)[0] = apArg2 * (&apArg1->m54)[0];
        apArg1->m58 = apArg2 * apArg1->m58;
        (&apArg1->m5c)[0] = apArg2 * (&apArg1->m5c)[0];
        apArg1->m60 = apArg2 * apArg1->m60;
        (&apArg1->m64)[0] = apArg2 * (&apArg1->m64)[0];
        (&apArg1->m68)[0] = apArg2 * apArg1->m68;
        apArg1->m6c = apArg2 * (&apArg1->m6c)[0];
    }
}
}   // namespace ns_Movement_MaxSpeeds_ModifyRotationSpeeds

// @f4 0x140dec1b0
namespace ns_Movement_MaxSpeeds_ModifyTranslationSpeeds {
struct Object;

struct Object
{
    float m0;
    float m4;
    float m8;
    float mc;
    float m10;
    float m14;
    float m18;
    float m1c;
    float m20;
    float m24;
    float m28;
    float m2c;
    float m30;
    float m34;
    float m38;
    float m3c;
};

void Movement_MaxSpeeds_ModifyTranslationSpeeds(Object* apArg1, float apArg2)
{
    if (apArg2 >= 0.0f)
    {
        float value;
        value = apArg2 * apArg1->m4;
        (&apArg1->m0)[0] = apArg2 * ((&apArg1->m0)[0]);
        (&apArg1->m4)[0] = value;
        apArg1->m8 = apArg2 * apArg1->m8;
        (&apArg1->mc)[0] = (apArg2 * (apArg1->mc));
        apArg1->m10 = apArg2 * apArg1->m10;
        apArg1->m14 = apArg2 * (&apArg1->m14)[0];
        apArg1->m18 = apArg2 * apArg1->m18;
        (&apArg1->m1c)[0] = apArg2 * (&apArg1->m1c)[0];
        apArg1->m20 = apArg2 * apArg1->m20;
        (&apArg1->m24)[0] = (&apArg1->m24)[0] * apArg2;
        apArg1->m28 = apArg2 * apArg1->m28;
        (&apArg1->m2c)[0] = apArg2 * (&apArg1->m2c)[0];
        apArg1->m30 = apArg2 * apArg1->m30;
        (&apArg1->m34)[0] = apArg2 * (&apArg1->m34)[0];
        apArg1->m38 = apArg2 * apArg1->m38;
        apArg1->m3c = apArg2 * (&apArg1->m3c)[0];
    }
}
}   // namespace ns_Movement_MaxSpeeds_ModifyTranslationSpeeds

// @f4 0x140dec290
namespace ns_BSTArray_MoveItems_Actor {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSMovementDataChangedEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSMovementDataChangedEvent*));
}
}   // namespace ns_BSTArray_MoveItems_Actor

// @f4 0x140dec2c0
namespace ns_BSTArray_MoveItems_Actor_2 {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSSubGraphActivationUpdatePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSSubGraphActivationUpdate*));
}
}   // namespace ns_BSTArray_MoveItems_Actor_2

// @f4 0x140dec2f0
namespace ns_BSTArray_MoveItems_Actor_3 {
struct BSTEventSinkActorItemEquipped_Event;  // BSTEventSink<ActorItemEquipped::Event>

// BSTArray<BSTEventSink<ActorItemEquipped::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorItemEquipped_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorItemEquipped_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkActorItemEquipped_Event*));
}
}   // namespace ns_BSTArray_MoveItems_Actor_3

// @f4 0x140dec320
namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkActorKill_Event;  // BSTEventSink<ActorKill::Event>

// BSTArray<BSTEventSink<ActorKill::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkActorKill_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkActorKill_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkActorKill_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140dec350
namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkAssaultCrime_Event;  // BSTEventSink<AssaultCrime::Event>

// BSTArray<BSTEventSink<AssaultCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAssaultCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAssaultCrime_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkAssaultCrime_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_AssaultCrime_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140dec380
namespace ns_BSTArray_MoveItems_Actor_4 {
struct BSTEventSinkAttachReference_Event;  // BSTEventSink<AttachReference::Event>

// BSTArray<BSTEventSink<AttachReference::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkAttachReference_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkAttachReference_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkAttachReference_Event*));
}
}   // namespace ns_BSTArray_MoveItems_Actor_4

// @f4 0x140dec3b0
namespace ns_BSTArray_MoveItems_Actor_5 {
struct BSTEventSinkDisarmedEvent_Event;  // BSTEventSink<DisarmedEvent::Event>

// BSTArray<BSTEventSink<DisarmedEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkDisarmedEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkDisarmedEvent_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkDisarmedEvent_Event*));
}
}   // namespace ns_BSTArray_MoveItems_Actor_5

// @f4 0x140dec3e0
namespace ns_BSTArray_MoveItems_Actor_6 {
struct BSTEventSinkFactionRankChange_Event;  // BSTEventSink<FactionRankChange::Event>

// BSTArray<BSTEventSink<FactionRankChange::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkFactionRankChange_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkFactionRankChange_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkFactionRankChange_Event*));
}
}   // namespace ns_BSTArray_MoveItems_Actor_6

// @f4 0x140dec410
namespace ns_BSTArray_MoveItems_Actor_7 {
struct BSTEventSinkGrandTheftHorse_Event;  // BSTEventSink<GrandTheftHorse::Event>

// BSTArray<BSTEventSink<GrandTheftHorse::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkGrandTheftHorse_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkGrandTheftHorse_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkGrandTheftHorse_Event*));
}
}   // namespace ns_BSTArray_MoveItems_Actor_7

// @f4 0x140dec440
namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_MoveItems {
struct BSTEventSinkMurderCrime_Event;  // BSTEventSink<MurderCrime::Event>

// BSTArray<BSTEventSink<MurderCrime::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkMurderCrime_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkMurderCrime_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkMurderCrime_Event*));
}
}   // namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_MoveItems

// @f4 0x140dec470
namespace ns_BSTArray_MoveItems_Actor_8 {
struct BSTEventSinkBhkCharacterMoveFinishEvent;  // BSTEventSink<bhkCharacterMoveFinishEvent>

// BSTArray<BSTEventSink<bhkCharacterMoveFinishEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterMoveFinishEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBhkCharacterMoveFinishEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBhkCharacterMoveFinishEvent*));
}
}   // namespace ns_BSTArray_MoveItems_Actor_8

// @f4 0x140dec4a0
namespace ns_BSTArray_MoveItems_Actor_9 {
struct BSTEventSinkBhkCharacterStateChangeEvent;  // BSTEventSink<bhkCharacterStateChangeEvent>

// BSTArray<BSTEventSink<bhkCharacterStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBhkCharacterStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBhkCharacterStateChangeEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBhkCharacterStateChangeEvent*));
}
}   // namespace ns_BSTArray_MoveItems_Actor_9

// @f4 0x140dec4d0
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_MoveItems {
class ScrapHeap;

// src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* allocator; // 0x00
    void*      data;      // 0x08
    uint32_t   capacity;  // 0x10
};

// A scrap-heap array of 8-byte items.
struct Array : BSScrapArrayAllocator, BSTArrayBase
{
    void BSTArray_Actor_BSScrapArrayAllocator_MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);
};

// Moves count items from srcIndex to destIndex.
void Array::BSTArray_Actor_BSScrapArrayAllocator_MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    MoveItems(data, destIndex, srcIndex, count, 8);
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_MoveItems

// @f4 0x140dec500
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_MoveItems {
extern "C" {
    void BSTArrayBase_MoveItems(BSTArrayBase* self, void* param_rdx, uint32_t param_r8, uint32_t param_r9, uint32_t param_rsp_20, uint32_t param_rsp_28);
}

void BSTArray_TESPackage_BSScrapArrayAllocator_MoveItems(BSTArrayBase* param_rcx, uint32_t param_rdx, uint32_t param_r8, uint32_t param_r9)
{
    void* param_rax = (void*)param_rcx;
    void* param_rdx_deref = *(void**)((uint8_t*)param_rax + 8);

    uint32_t stack_28 = 8;
    uint32_t stack_20 = param_r9;
    uint32_t arg_r8 = param_r8;
    uint32_t arg_rdx = param_rdx;

    BSTArrayBase_MoveItems(
        (BSTArrayBase*)((uint8_t*)param_rcx + 0x18),
        param_rdx_deref,
        arg_rdx,
        arg_r8,
        stack_20,
        stack_28
    );
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_MoveItems

// @f4 0x140dec530
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_MoveItems {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize10(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x18)->MoveItems(items, dest, source, count, 0x10);
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_MoveItems

// @f4 0x140dec570
namespace ns_BSTScatterTableKernel_NoOpFunctor_Actor {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Actor()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_Actor

// @f4 0x140dec580
namespace ns_BSTEventSource_BGSFootstepEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_BGSFootstepEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_BGSFootstepEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_BGSFootstepEvent_Notify

// @f4 0x140dec880
namespace ns_BSTEventSource_ActorItemEquipped_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ActorItemEquipped_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ActorItemEquipped_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorItemEquipped_Event_Notify

// @f4 0x140decb80
namespace ns_BSTEventSource_ActorKill_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_ActorKill_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_ActorKill_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorKill_Event_Notify

// @f4 0x140dece80
namespace ns_BSTEventSource_AssaultCrime_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_AssaultCrime_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_AssaultCrime_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_AssaultCrime_Event_Notify

// @f4 0x140ded180
namespace ns_BSTEventSource_AttachReference_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_AttachReference_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_AttachReference_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_AttachReference_Event_Notify

// @f4 0x140ded480
namespace ns_BSTEventSource_DisarmedEvent_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_DisarmedEvent_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_DisarmedEvent_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_DisarmedEvent_Event_Notify

// @f4 0x140ded780
namespace ns_BSTEventSource_FactionRankChange_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_FactionRankChange_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_FactionRankChange_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_FactionRankChange_Event_Notify

// @f4 0x140deda80
namespace ns_BSTEventSource_GrandTheftHorse_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_GrandTheftHorse_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_GrandTheftHorse_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_GrandTheftHorse_Event_Notify

// @f4 0x140dedd80
namespace ns_BSTEventSource_MurderCrime_Event_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_MurderCrime_Event_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_MurderCrime_Event_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_MurderCrime_Event_Notify

// @f4 0x140dee080
namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_PerkValueEvents_PerkValueChangedEvent_Notify

// @f4 0x140dee380
namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_MovementMessageUpdateRequestImmediate_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_MovementMessageUpdateRequestImmediate_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_MovementMessageUpdateRequestImmediate_Notify

// @f4 0x140dee680
namespace ns_BSTEventSource_PlayerCommandTypeEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_PlayerCommandTypeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_PlayerCommandTypeEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_PlayerCommandTypeEvent_Notify

// @f4 0x140dee980
namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_Notify {
void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent;
class Unknown;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink {
public:
    virtual ~UnknownSink();
    virtual int ProcessEvent(const UnknownEvent* event, Unknown* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink*> sinks;
    BSTArray<UnknownSink*> pendingRegisters;
    BSTArray<UnknownSink*> pendingUnregisters;
    int8_t notifying;

    void BSTEventSource_bhkCharacterStateChangeEvent_Notify(const UnknownEvent* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown::BSTEventSource_bhkCharacterStateChangeEvent_Notify(const UnknownEvent* event)
{
    BSSpinLock_Lock(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_Notify

// @f4 0x140deece0
namespace ns_Actor_PayFine {
class Actor;

// src: RTTI (slot 220 of Actor's vtable); the function's name is not known. It does nothing (an empty virtual function).
void Actor_PayFine(Actor* object)
{
}
}   // namespace ns_Actor_PayFine

// @f4 0x140deecf0
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor {
// External helper: reads a flag out of the object in the fourth argument.
void ActorWantBlockChannel_Actor_int_operator_call(void* a1, void* a2, bool a3, void* a4, int* out);

// The animation data channel layout this function needs: a pair of embedded objects, a cached
// result dword and an actor pointer.
struct Channel {
    void* unk00;
    void* unk08;
    void* unk10;
    int   result;
    void* actor;
};

int BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor(Channel* self, bool b)
{
    int value;
    ActorWantBlockChannel_Actor_int_operator_call(&self->actor, &self->unk10, b, self->actor, &value);
    return self->result = value;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor

// @f4 0x140deed30
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2 {
extern "C" void ActorCCNormDotUpChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorCCNormDotUpChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2

// @f4 0x140deed80
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_3 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void ActorDirectionChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_3(Object* object, uint8_t flag)
{
    float result;
    ActorDirectionChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, flag, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_3

// @f4 0x140deedd0
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_4 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void ActorDirectionDegreesChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_4(Object* object, uint8_t flag)
{
    float result;
    ActorDirectionDegreesChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, flag, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_4

// @f4 0x140deee20
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_5 {
extern "C" void ActorLeftWeaponSpeedChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_5(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorLeftWeaponSpeedChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_5

// @f4 0x140deee70
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_6 {
extern "C" void ActorPitchChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_6(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorPitchChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_6

// @f4 0x140deeec0
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_7 {
extern "C" void ActorPitchDeltaChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_7(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorPitchDeltaChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_7

// @f4 0x140deef10
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_8 {
extern "C" void ActorRollChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_8(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorRollChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_8

// @f4 0x140deef60
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_9 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void ActorSpeedChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_9(Object* object, uint8_t flag)
{
    float result;
    ActorSpeedChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, flag, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_9

// @f4 0x140deefb0
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_10 {
struct Val { float v; };
struct Smoother
{
    char pad00[0x10];
    float state[2];         // 0x10
    Val val;          // 0x18
    char pad1c[4];
    char sub[0x28];         // 0x20
    void* source;           // 0x48
};

void ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(void* sub, void* state, uint8_t flag, void* source, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_10(Smoother* self, uint8_t flag)
{
    Val r;
    ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(self->sub, self->state, flag, self->source, &r.v);
    Val t; t.v = r.v;
    self->val = t;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_10

// @f4 0x140def000
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_11 {
extern "C" void ActorTimeDeltaChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_11(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorTimeDeltaChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_11

// @f4 0x140def050
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_12 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
    uint64_t unknown028;
};

void ActorTurnDeltaChannel_Actor_float_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_12(Object* object, uint8_t flag)
{
    float result;
    ActorTurnDeltaChannel_Actor_float_operator_call(&object->unknown020, &object->unknown010, flag, object->unknown028, &result);
    float copy = result;
    object->unknown018 = *(uint32_t*)&copy;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_12

// @f4 0x140def0a0
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_13 {
struct Val { float v; };
struct Smoother
{
    char pad00[0x10];
    float state[2];         // 0x10
    Val val;          // 0x18
    char pad1c[4];
    char sub[0x20];         // 0x20
    void* source;           // 0x40
};

void ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(void* sub, void* state, uint8_t flag, void* source, float* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_13(Smoother* self, uint8_t flag)
{
    Val r;
    ActorMovementDeltaSmoothedChannel_Actor_float_operator_call(self->sub, self->state, flag, self->source, &r.v);
    Val t; t.v = r.v;
    self->val = t;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_13

// @f4 0x140def0f0
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_14 {
extern "C" void ActorWeaponSpeedChannel_Actor_float_operator_call(void* self, void* out, uint8_t flag, void* arg, void* stackPtr);

struct BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint64_t unk20;
};

extern "C" void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_14(BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_2_Struct* self, uint8_t flag)
{
    uint64_t unk20 = self->unk20;
    float result;
    ActorWeaponSpeedChannel_Actor_float_operator_call(&self->unk20, &self->unk10, flag, (void*)unk20, &result);
    float copy = result;
    self->unk18 = *reinterpret_cast<uint32_t*>(&copy);
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_14

// @f4 0x140def140
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_15 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
};

void ActorCCOnStairsChannel_Actor_bool_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, void* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_15(Object* object, uint8_t flag)
{
    uint8_t result;
    ActorCCOnStairsChannel_Actor_bool_operator_call(&object->unknown020, &object->unknown010, flag, object->unknown020, &result);
    object->unknown018 = result;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_15

// @f4 0x140def180
namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_16 {
struct Object
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
    uint8_t unknown011[0x7];
    uint32_t unknown018;
    uint64_t unknown020;
};

void ActorCCSuportChannel_Actor_bool_operator_call(uint64_t* field, uint8_t* data, uint8_t flag, uint64_t value, void* result);

void BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_16(Object* object, uint8_t flag)
{
    uint8_t result;
    ActorCCSuportChannel_Actor_bool_operator_call(&object->unknown020, &object->unknown010, flag, object->unknown020, &result);
    object->unknown018 = result;
}
}   // namespace ns_BSTAnimationGraphDataChannel_PollChannelUpdateImpl_Actor_16

// @f4 0x140def1c0
namespace ns_ActorUtils_ArmorRatingVisitor_PostProcess {
class TESObjectARMO;

struct ArmorList : BSScrapArrayAllocator, BSTArrayBase {
};

namespace ActorUtils {

// Visitor over an actor's worn armor.  src: RTTI (class name)
struct ArmorRatingVisitor {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ArmorList armors;

    void PostProcess(TESObjectARMO* armor);
};

// Appends the visited armor to the collected list.
void ArmorRatingVisitor::PostProcess(TESObjectARMO* armor)
{
    ArmorList& list = armors;
    uint32_t currentCapacity = list.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&list);
    uint32_t index = list.AddUninitialized(functor, currentCapacity, sizeof(TESObjectARMO*));
    if (index != 0xFFFFFFFF)
        new (static_cast<TESObjectARMO**>(list.data) + index) TESObjectARMO*(armor);
}

}
}   // namespace ns_ActorUtils_ArmorRatingVisitor_PostProcess

// @f4 0x140def2e0
namespace ns_ActorValue_QANIMATION_MULT {
struct Ret {
    char m_pad_0x0[0x30];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QANIMATION_MULT() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x30); }
}   // namespace ns_ActorValue_QANIMATION_MULT

// @f4 0x140def4f0
namespace ns_ActorValue_QBLINDNESS {
struct Ret {
    char m_pad_0x0[0x50];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QBLINDNESS() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x50); }
}   // namespace ns_ActorValue_QBLINDNESS

// @f4 0x140def510
namespace ns_ActorValue_QBLOODY_MESS {
struct Ret {
    char m_pad_0x0[0x60];
    void* m_value;
};

extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();
void* ActorValue_QBLOODY_MESS() { return *(void**)((char*)BSTSingletonImplicit_ActorValue_QInstance() + 0x60); }
}   // namespace ns_ActorValue_QBLOODY_MESS

// @f4 0x140def720
namespace ns_ActorValue_QDEAFNESS {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlotB0() {
    return BSTSingletonImplicit_ActorValue_QInstance()[22];
}
}   // namespace ns_ActorValue_QDEAFNESS

// @f4 0x140defc90
namespace ns_bhkCharacterController_QIsSwimming {
uint32_t hknpCharacterContext_getState(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool bhkCharacterController_QIsSwimming(char* arg0)
{
    uint32_t result1 = hknpCharacterContext_getState((arg0 + 0x2A0));
    bool value2 = result1 == 5;
    return value2;
}
}   // namespace ns_bhkCharacterController_QIsSwimming

// @f4 0x140defdb0
namespace ns_Actor_QLastRiddenMount {
// Copies the current global value into the caller's output slot and returns that slot.
extern int BSUntypedPointerHandle_21_5_hNull;

int* Actor_QLastRiddenMount(void* self, int* out) {
    *out = BSUntypedPointerHandle_21_5_hNull;
    return out;
}
}   // namespace ns_Actor_QLastRiddenMount

// @f4 0x140defdc0
namespace ns_MenuTopicManager_QLastSpeaker {
// MenuTopicManager_QLastSpeaker: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle MenuTopicManager_QLastSpeaker();
};

Handle Object::MenuTopicManager_QLastSpeaker()
{
    return Handle(handle);
}
}   // namespace ns_MenuTopicManager_QLastSpeaker

// @f4 0x140defdd0
namespace ns_DetectionState_QLastVisibleLocation {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint8_t unk1C;
};

void* DetectionState_QLastVisibleLocation(UnkObject* self) {
    return &self->unk1C;
}
}   // namespace ns_DetectionState_QLastVisibleLocation

// @f4 0x140defde0
namespace ns_FixedStrings_QLeftWeaponSpeed {
extern char FixedStrings_strLeftWeaponSpeed;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QLeftWeaponSpeed() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QLeftWeaponSpeed() const
{
    return &FixedStrings_strLeftWeaponSpeed;
}
}   // namespace ns_FixedStrings_QLeftWeaponSpeed

// @f4 0x140defdf0
namespace ns_CFilter_QLinkedGroup {
struct Object
{
    uint32_t CFilter_QLinkedGroup() const;

    uint32_t unkBits : 15; // 0x00
    uint32_t flag : 1;    // bit 15
};

// Returns flag bit 15.
uint32_t Object::CFilter_QLinkedGroup() const
{
    return flag;
}
}   // namespace ns_CFilter_QLinkedGroup

// @f4 0x140defe00
namespace ns_MovementMessageWarpToLocation_QLocation {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* MovementMessageWarpToLocation_QLocation(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_MovementMessageWarpToLocation_QLocation

// @f4 0x140defe10
namespace ns_FixedStrings_QLookAtOutOfRange {
extern char FixedStrings_strLookAtOutOfRange;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QLookAtOutOfRange() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QLookAtOutOfRange() const
{
    return &FixedStrings_strLookAtOutOfRange;
}
}   // namespace ns_FixedStrings_QLookAtOutOfRange

// @f4 0x140defe20
namespace ns_ActorValue_QMOVEMENT_NOISE_MULT {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot160() {
    return BSTSingletonImplicit_ActorValue_QInstance()[44];
}
}   // namespace ns_ActorValue_QMOVEMENT_NOISE_MULT

// @f4 0x140df00d0
namespace ns_ActorValue_QROTATION_SPEED_CONDITION {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot210() {
    return BSTSingletonImplicit_ActorValue_QInstance()[66];
}
}   // namespace ns_ActorValue_QROTATION_SPEED_CONDITION

// @f4 0x140df0180
namespace ns_ActorValue_QSNEAK {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot228() {
    return BSTSingletonImplicit_ActorValue_QInstance()[69];
}
}   // namespace ns_ActorValue_QSNEAK

// @f4 0x140df01a0
namespace ns_ActorValue_QSTAMINA {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot240() {
    return BSTSingletonImplicit_ActorValue_QInstance()[72];
}
}   // namespace ns_ActorValue_QSTAMINA

// @f4 0x140df01c0
namespace ns_ActorValue_QSUSPICIOUS {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot250() {
    return BSTSingletonImplicit_ActorValue_QInstance()[74];
}
}   // namespace ns_ActorValue_QSUSPICIOUS

// @f4 0x140df0260
namespace ns_Actor_QSpeakingDone {
// Whether the actor is done speaking: bit 0x20 of its flags is clear.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: CommonLibF4 NiFlags.h
template <class Integral, class Owner>
class NiTFlags
{
public:
    Integral flags;   // 00
};

// src: RTTI (Actor), niFlags after CommonLibF4 Actor.h
class Actor
{
public:
    virtual ~Actor();

    bool QSpeakingDone() const;   // src: CommonLibF4 Actor.h (Actor slot 111; vtable from the f4decomp symbol map)

    unsigned char unknown008[0x2C8];
    NiTFlags<uint32_t, Actor> niFlags;   // 2D0
};

bool Actor::QSpeakingDone() const
{
    return !static_cast<bool>((niFlags.flags >> 5) & 1);
}
}   // namespace ns_Actor_QSpeakingDone

// @f4 0x140df0270
namespace ns_PlayerCharacter_QSpeechChallengeReward {
// src: reasoned name (a flag test: bit 4 of the uint8_t at offset 0xE01; its real name is not known yet).
uint8_t PlayerCharacter_QSpeechChallengeReward(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0xE01) & 0x10) != 0;
}
}   // namespace ns_PlayerCharacter_QSpeechChallengeReward

// @f4 0x140df0280
namespace ns_FixedStrings_QStaggerMagnitude {
extern char FixedStrings_strStaggerMagnitude;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QStaggerMagnitude() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QStaggerMagnitude() const
{
    return &FixedStrings_strStaggerMagnitude;
}
}   // namespace ns_FixedStrings_QStaggerMagnitude

// @f4 0x140df0290
namespace ns_Actor_QStartSceneInfoRun {
// src: reasoned name (a flag test: bit 6 of the uint32_t at offset 0x440; its real name is not known yet).
uint8_t Actor_QStartSceneInfoRun(const void* object)
{
    return (*reinterpret_cast<const uint32_t*>(static_cast<const char*>(object) + 0x440) & 0x40) != 0;
}
}   // namespace ns_Actor_QStartSceneInfoRun

// @f4 0x140df02a0
namespace ns_BSTransformDeltaEvent_QStartTransform {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* BSTransformDeltaEvent_QStartTransform(UnkObject* self) {
    return &self->unk40;
}
}   // namespace ns_BSTransformDeltaEvent_QStartTransform

// @f4 0x140df02b0
namespace ns_MovementMessageSetStaticPath_QStaticPath {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int MovementMessageSetStaticPath_QStaticPath(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_MovementMessageSetStaticPath_QStaticPath

// @f4 0x140df02c0
namespace ns_TESFaction_QStealCrimeGoldMult {
float TESFaction_QStealCrimeGoldMult(const void* record)
{
    const char* data = static_cast<const char*>(record);
    return *reinterpret_cast<const float*>(data + 0x9c);
}
}   // namespace ns_TESFaction_QStealCrimeGoldMult

// @f4 0x140df02d0
namespace ns_bhkWorld_QStepTime {
extern float bhkWorld_fStepTimeS;

float bhkWorld_QStepTime()
{
    return bhkWorld_fStepTimeS;
}
}   // namespace ns_bhkWorld_QStepTime

// @f4 0x140df02e0
namespace ns_CreatureSounds_QStopLoopWhenUnconscious {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int CreatureSounds_QStopLoopWhenUnconscious(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_CreatureSounds_QStopLoopWhenUnconscious

// @f4 0x140df02f0
namespace ns_TESTopicInfo_QSubtitlePriority {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint16_t unk40;
    uint8_t unk42;
};

unsigned int TESTopicInfo_QSubtitlePriority(UnkObject* self) {
    return self->unk42;
}
}   // namespace ns_TESTopicInfo_QSubtitlePriority

// @f4 0x140df0300
namespace ns_DialogueItem_QSubtitleShown {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint16_t unk3C;
    uint8_t unk3E;
};

unsigned int DialogueItem_QSubtitleShown(UnkObject* self) {
    return self->unk3E;
}
}   // namespace ns_DialogueItem_QSubtitleShown

// @f4 0x140df0310
namespace ns_bhkCharacterController_QSwimFloatHeight {
float bhkCharacterController_QSwimFloatHeight(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x344);
}
}   // namespace ns_bhkCharacterController_QSwimFloatHeight

// @f4 0x140df0320
namespace ns_FixedStrings_QSyncForwardState {
extern char FixedStrings_strSyncForwardState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncForwardState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncForwardState() const
{
    return &FixedStrings_strSyncForwardState;
}
}   // namespace ns_FixedStrings_QSyncForwardState

// @f4 0x140df0330
namespace ns_FixedStrings_QSyncJumpState {
extern char FixedStrings_strSyncJumpState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncJumpState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncJumpState() const
{
    return &FixedStrings_strSyncJumpState;
}
}   // namespace ns_FixedStrings_QSyncJumpState

// @f4 0x140df0340
namespace ns_FixedStrings_QSyncLocomotionState {
extern char FixedStrings_strSyncLocomotionState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncLocomotionState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncLocomotionState() const
{
    return &FixedStrings_strSyncLocomotionState;
}
}   // namespace ns_FixedStrings_QSyncLocomotionState

// @f4 0x140df0350
namespace ns_FixedStrings_QSyncSightedState {
extern char FixedStrings_strSyncSightedState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncSightedState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncSightedState() const
{
    return &FixedStrings_strSyncSightedState;
}
}   // namespace ns_FixedStrings_QSyncSightedState

// @f4 0x140df0360
namespace ns_FixedStrings_QSyncStrafeState {
extern char FixedStrings_strSyncStrafeState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncStrafeState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncStrafeState() const
{
    return &FixedStrings_strSyncStrafeState;
}
}   // namespace ns_FixedStrings_QSyncStrafeState

// @f4 0x140df0370
namespace ns_FixedStrings_QSyncTurnState {
extern char FixedStrings_strSyncTurnState;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QSyncTurnState() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QSyncTurnState() const
{
    return &FixedStrings_strSyncTurnState;
}
}   // namespace ns_FixedStrings_QSyncTurnState

// @f4 0x140df0380
namespace ns_BSBoneMap_QTag {
extern char BSBoneMap_TagS;

class BGSProcedureRangeExecState
{
public:
    const void* BSBoneMap_QTag() const;
};

const void* BGSProcedureRangeExecState::BSBoneMap_QTag() const
{
    return &BSBoneMap_TagS;
}
}   // namespace ns_BSBoneMap_QTag

// @f4 0x140df0390
namespace ns_ExtraCanTalkToPlayer_QTalkToPlayer {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

unsigned int ExtraCanTalkToPlayer_QTalkToPlayer(UnkObject* self) {
    return self->unk18;
}
}   // namespace ns_ExtraCanTalkToPlayer_QTalkToPlayer

// @f4 0x140df03a0
namespace ns_PathingRequestFlyAction_QTargetCollisionGroup {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    unsigned char pad190;
    unsigned char pad191;
    unsigned char pad192;
    unsigned char pad193;
    unsigned int unk194;
};

unsigned int PathingRequestFlyAction_QTargetCollisionGroup(C* self)
{
    return self->unk194;
}
}   // namespace ns_PathingRequestFlyAction_QTargetCollisionGroup

// @f4 0x140df03b0
namespace ns_RefrInteraction_QTargetHandle {
// RefrInteraction_QTargetHandle: returns the 32-bit handle at +0x14 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint32_t unk10;  // 10
    uint32_t handle;  // 14

    Handle RefrInteraction_QTargetHandle();
};

Handle Object::RefrInteraction_QTargetHandle()
{
    return Handle(handle);
}
}   // namespace ns_RefrInteraction_QTargetHandle

// @f4 0x140df03c0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_Actor {
extern char BSTScatterTableKernel_deadbeef_238;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_Actor() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_Actor() const
{
    return &BSTScatterTableKernel_deadbeef_238;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_Actor

// @f4 0x140df03d0
namespace ns_BGSBodyPart_QTessellationFactor {
float BGSBodyPart_QTessellationFactor(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0xe0);
}
}   // namespace ns_BGSBodyPart_QTessellationFactor

// @f4 0x140df03e0
namespace ns_bhkCharacterStateChangeEvent_QTo {
struct UnknownRecord
{
    int unk00;
    int unk04;
};
int bhkCharacterStateChangeEvent_QTo(const UnknownRecord* record)
{
    return record->unk04;
}
}   // namespace ns_bhkCharacterStateChangeEvent_QTo

// @f4 0x140df03f0
namespace ns_CalcEquippedWeightFunctor_QTotal {
// src: reasoned name - the owner of the float this accessor returns.
class FirstFieldHolder
{
public:
    uint64_t unk00;
    float unk08;
};

float CalcEquippedWeightFunctor_QTotal(FirstFieldHolder* object)
{
    return object->unk08;
}
}   // namespace ns_CalcEquippedWeightFunctor_QTotal

// @f4 0x140df0400
namespace ns_GetClothingValueVisitor_QTotal {
struct UnkObject {
    float unk00;
};

float GetClothingValueVisitor_QTotal(UnkObject* self) {
    return self->unk00;
}
}   // namespace ns_GetClothingValueVisitor_QTotal

// @f4 0x140df0410
namespace ns_AIProcess_QTrackedDamage {
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40; void* f48;
    void* f50; void* f58; void* f60; void* f68; void* f70;
    void* f78; void* f80; void* f88; void* f90; void* f98;
    float value;
};

// src: reasoned — float getter at offset 0xa0
float AIProcess_QTrackedDamage(Self* self)
{
    return self->value;
}
}   // namespace ns_AIProcess_QTrackedDamage

// @f4 0x140df0420
namespace ns_PlayerCharacter_QTravelUseDoor {
// src: reasoned name (a flag test: bit 2 of the uint8_t at offset 0xDFC; its real name is not known yet).
uint8_t PlayerCharacter_QTravelUseDoor(const void* object)
{
    return (*reinterpret_cast<const uint8_t*>(static_cast<const char*>(object) + 0xDFC) & 0x4) != 0;
}
}   // namespace ns_PlayerCharacter_QTravelUseDoor

// @f4 0x140df0430
namespace ns_TESFaction_QTrespassCrimeGold {
// TESFaction_QTrespassCrimeGold: returns the 16-bit value at +0x96.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint32_t unk90;  // 90
    uint16_t unk94;  // 94
    uint16_t value;  // 96

    uint16_t TESFaction_QTrespassCrimeGold();
};

uint16_t Object::TESFaction_QTrespassCrimeGold()
{
    return value;
}
}   // namespace ns_TESFaction_QTrespassCrimeGold

// @f4 0x140df0440
namespace ns_FixedStrings_QTweenPosition {
extern char FixedStrings_strTweenPosition;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QTweenPosition() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QTweenPosition() const
{
    return &FixedStrings_strTweenPosition;
}
}   // namespace ns_FixedStrings_QTweenPosition

// @f4 0x140df0450
namespace ns_FixedStrings_QTweenRotation {
extern char FixedStrings_strTweenRotation;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QTweenRotation() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QTweenRotation() const
{
    return &FixedStrings_strTweenRotation;
}
}   // namespace ns_FixedStrings_QTweenRotation

// @f4 0x140df0460
namespace ns_TESRace_QUseLowPriorityPushable {
struct Obj {
    char m_pad_0x0[0x1d8];
    unsigned m_value;
};

unsigned TESRace_QUseLowPriorityPushable(Obj* self) { return (self->m_value >> 21) & 1; }
}   // namespace ns_TESRace_QUseLowPriorityPushable

// @f4 0x140df0470
namespace ns_TESRace_QUseOptimalSpeeds {
struct Obj {
    char m_pad_0x0[0x1d8];
    unsigned m_value;
};

unsigned TESRace_QUseOptimalSpeeds(Obj* self) { return (self->m_value >> 17) & 1; }
}   // namespace ns_TESRace_QUseOptimalSpeeds

// @f4 0x140df0480
namespace ns_TESRace_QUseVelocityObstacles {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskDwordAt1D8By1(const uint32_t* fields) {
    return static_cast<uint32_t>(fields[118]) & 0x1;
}
}   // namespace ns_TESRace_QUseVelocityObstacles

// @f4 0x140df0490
namespace ns_TESForm_QUsedAsMovingPlatform {
// An object with a 32-bit flag word at +0x10 (its earlier fields are not known here).
struct FlagMaskObject
{
	void* unk00;
	void* unk08;
	unsigned int m_flags;  // 10

	bool TESForm_QUsedAsMovingPlatform() const;
};

// Tests flag bit 11.
bool FlagMaskObject::TESForm_QUsedAsMovingPlatform() const
{
	return (m_flags & 0x800) > 0;
}
}   // namespace ns_TESForm_QUsedAsMovingPlatform

// @f4 0x140df04a0
namespace ns_TESRace_QUsesLargeActorPathing {
struct Obj {
    char m_pad_0x0[0x1d8];
    unsigned m_value;
};

unsigned TESRace_QUsesLargeActorPathing(Obj* self) { return (self->m_value >> 11) & 1; }
}   // namespace ns_TESRace_QUsesLargeActorPathing

// @f4 0x140df04b0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_Actor {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_Actor(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_Actor

// @f4 0x140df04c0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_Actor_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_Actor_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_Actor_2

// @f4 0x140df04d0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_Actor_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_Actor_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_Actor_3

// @f4 0x140df04e0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_Actor_4 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_Actor_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_Actor_4

// @f4 0x140df04f0
namespace ns_BSTScatterTableEntry_QValue_Actor {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_Actor(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_Actor

// @f4 0x140df0500
namespace ns_BSTScatterTableEntry_QValue_Actor_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_Actor_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_Actor_2

// @f4 0x140df0510
namespace ns_BSTScatterTableEntry_QValue_Actor_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_Actor_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_Actor_3

// @f4 0x140df0520
namespace ns_BSTScatterTableEntry_QValue_Actor_4 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_Actor_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_Actor_4

// @f4 0x140df0530
namespace ns_TargetEntry_QVelocityAtHit {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* TargetEntry_QVelocityAtHit(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_TargetEntry_QVelocityAtHit

// @f4 0x140df0540
namespace ns_bhkCharacterController_QVelocityTime {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030; void* f038; void* f040; void* f048; void* f050; void* f058; void* f060; void* f068; void* f070; void* f078; void* f080; void* f088; void* f090; void* f098; void* f0a0; void* f0a8; void* f0b0; void* f0b8; void* f0c0; void* f0c8; void* f0d0; void* f0d8; void* f0e0; void* f0e8; void* f0f0; void* f0f8; void* f100; void* f108; void* f110; void* f118; void* f120; void* f128; void* f130; void* f138; void* f140; void* f148; void* f150; void* f158; void* f160; void* f168; void* f170; void* f178; void* f180; void* f188; void* f190; void* f198; void* f1a0; void* f1a8; void* f1b0; void* f1b8; void* f1c0; void* f1c8; void* f1d0; void* f1d8; void* f1e0; void* f1e8; void* f1f0; void* f1f8; void* f200; void* f208; void* f210; void* f218; void* f220; void* f228; void* f230; void* f238; void* f240; void* f248; void* f250; void* f258; void* f260; void* f268; void* f270; void* f278; void* f280; void* f288; void* f290; void* f298; void* f2a0; void* f2a8; void* f2b0; void* f2b8; void* f2c0; void* f2c8; void* f2d0; void* f2d8; void* f2e0; void* f2e8; void* f2f0; void* f2f8; void* f300;
    float value;
};

// src: reasoned - field accessor at offset 0x308
float bhkCharacterController_QVelocityTime(Self* self)
{
    return self->value;
}
}   // namespace ns_bhkCharacterController_QVelocityTime

// @f4 0x140df0550
namespace ns_FixedStrings_QVelocityZ {
extern char FixedStrings_strVelocityZ;

class BGSProcedureRangeExecState
{
public:
    const void* FixedStrings_QVelocityZ() const;
};

const void* BGSProcedureRangeExecState::FixedStrings_QVelocityZ() const
{
    return &FixedStrings_strVelocityZ;
}
}   // namespace ns_FixedStrings_QVelocityZ

// @f4 0x140df0560
namespace ns_TESFaction_QVendorBuysNonStolen {
// movzx eax, byte ptr [rcx + 0xb2]. // src: reasoned name

unsigned char TESFaction_QVendorBuysNonStolen(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xb2);
}
}   // namespace ns_TESFaction_QVendorBuysNonStolen

// @f4 0x140df0570
namespace ns_TESFaction_QVendorBuysStolen {
// movzx eax, byte ptr [rcx + 0xb0]. // src: reasoned name

unsigned char TESFaction_QVendorBuysStolen(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xb0);
}
}   // namespace ns_TESFaction_QVendorBuysStolen

// @f4 0x140df0580
namespace ns_TESFaction_QVendorNotBuySell {
// movzx eax, byte ptr [rcx + 0xb1]. // src: reasoned name

unsigned char TESFaction_QVendorNotBuySell(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0xb1);
}
}   // namespace ns_TESFaction_QVendorNotBuySell

// @f4 0x140df0590
namespace ns_ActorValue_QWATER_WALKING {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot288() {
    return BSTSingletonImplicit_ActorValue_QInstance()[81];
}
}   // namespace ns_ActorValue_QWATER_WALKING

// @f4 0x140df05b0
namespace ns_ActorValue_QWEAP_RELOAD_SPEED_MULT {
extern const uint64_t* BSTSingletonImplicit_ActorValue_QInstance();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot298() {
    return BSTSingletonImplicit_ActorValue_QInstance()[83];
}
}   // namespace ns_ActorValue_QWEAP_RELOAD_SPEED_MULT

// @f4 0x140df0630
namespace ns_BSTEventSource_BSMovementDataChangedEvent_RegisterSink {
// A list of pointers held in the engine's growable array.
struct EntryList
{
    BSTArrayHeapAllocator storage;   // 00
    BSTArrayBase base;               // 10
};

// Keeps pointers in three lists behind a spin lock: the active list, the
// alternate list used while the flag is set, and the list of pending entries.
struct EntryQueue
{
    BSSpinLock lock;         // 00
    EntryList current;       // 08
    EntryList alternate;     // 20
    EntryList pending;       // 38
    uint8_t useAlternate;    // 50
};

// Waits for the lock and takes it.
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t spinCount);

void BSTEventSource_BSMovementDataChangedEvent_RegisterSink(EntryQueue* queue, void* item)
{
    if (!item)
        return;

    BSSpinLock_Lock(&queue->lock, 0);
    if (queue->useAlternate > 0)
    {
        EntryList* list = &queue->alternate;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }
    else
    {
        EntryList* list = &queue->current;
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < list->base.size && index == (uint32_t)-1; ++i)
        {
            if (static_cast<void* const*>(list->storage.data)[i] == item)
                index = i;
        }
        if (index == (uint32_t)-1)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&list->storage);
            index = list->base.AddUninitialized(allocator, list->storage.capacity, sizeof(void*));
            if (index != (uint32_t)-1)
            {
                void** slot = static_cast<void**>(list->storage.data) + index;
                if (slot)
                    *slot = item;
            }
        }
    }

    EntryList& pending = queue->pending;
    uint32_t pendingCount = pending.base.size;
    uint32_t pendingIndex = (uint32_t)-1;
    for (uint32_t i = 0; i < pendingCount && pendingIndex == (uint32_t)-1; ++i)
    {
        if (static_cast<void* const*>(pending.storage.data)[i] == item)
            pendingIndex = i;
    }
    if (pendingIndex != (uint32_t)-1)
    {
        uint32_t tail = pending.base.size - pendingIndex - 1;
        uint32_t count = tail < 1 ? tail : 1;
        pending.base.MoveItems(pending.storage.data, pendingIndex,
            pending.base.size - count, count, sizeof(void*));
        --pending.base.size;
    }

    uint32_t lockCount = queue->lock.lockCount;
    if (lockCount - 1 == 0)
    {
        queue->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&queue->lock.lockCount, 0, lockCount);
    }
    else
    {
        _InterlockedDecrement((long*)&queue->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BSMovementDataChangedEvent_RegisterSink

// @f4 0x140df07e0
namespace ns_BSTEventSource_BSSubGraphActivationUpdate_RegisterSink {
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_BSSubGraphActivationUpdate_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSSubGraphActivationUpdate_RegisterSink

// @f4 0x140df0990
namespace ns_BSTEventSource_ActorItemEquipped_Event_RegisterSink {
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ActorItemEquipped_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorItemEquipped_Event_RegisterSink

// @f4 0x140df0b40
namespace ns_BSTEventSource_ActorKill_Event_RegisterSink {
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_ActorKill_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_ActorKill_Event_RegisterSink

// @f4 0x140df0cf0
namespace ns_BSTEventSource_AssaultCrime_Event_RegisterSink {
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_AssaultCrime_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_AssaultCrime_Event_RegisterSink

// @f4 0x140df0ea0
namespace ns_BSTEventSource_AttachReference_Event_RegisterSink {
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_AttachReference_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_AttachReference_Event_RegisterSink

// @f4 0x140df1050
namespace ns_BSTEventSource_DisarmedEvent_Event_RegisterSink {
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_DisarmedEvent_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_DisarmedEvent_Event_RegisterSink

// @f4 0x140df1200
namespace ns_BSTEventSource_FactionRankChange_Event_RegisterSink {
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_FactionRankChange_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_FactionRankChange_Event_RegisterSink

// @f4 0x140df13b0
namespace ns_BSTEventSource_GrandTheftHorse_Event_RegisterSink {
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_GrandTheftHorse_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_GrandTheftHorse_Event_RegisterSink

// @f4 0x140df1560
namespace ns_BSTEventSource_MurderCrime_Event_RegisterSink {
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_MurderCrime_Event_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_MurderCrime_Event_RegisterSink

// @f4 0x140df1710
namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_RegisterSink {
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_bhkCharacterMoveFinishEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_bhkCharacterMoveFinishEvent_RegisterSink

// @f4 0x140df18c0
namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_RegisterSink {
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
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void BSTEventSource_bhkCharacterStateChangeEvent_RegisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace ns_BSTEventSource_bhkCharacterStateChangeEvent_RegisterSink

// @f4 0x140df1a70
namespace ns_BSTScatterTableBase_Rehash_Actor {
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_Actor_3(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_Actor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x198);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x10;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x198) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_Actor_3(self, *reinterpret_cast<void**>(base + 0x198), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_Actor

// @f4 0x140df1b20
namespace ns_BSTScatterTableBase_Rehash_Actor_2 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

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

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_Actor_4(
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
    void BSTScatterTableBase_Rehash_Actor_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_Actor_2() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_Actor_4(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_Actor_2

// @f4 0x140df1c90
namespace ns_BSTSmartPointerIntrusiveRefCount_IMovementPlayIdleResult_Release {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_IMovementPlayIdleResult_Release(char* arg0)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg0);
        uint32_t result2 = (*reinterpret_cast<uint32_t (***)(char*)>(arg0))[3](arg0);
        if (result2 == 0) {
            char* value3 = *reinterpret_cast<char**>(arg0);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(arg0))[0](arg0, 1);
        }
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_IMovementPlayIdleResult_Release

// @f4 0x140df1ce0
namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Remove {
void BSTArray_Actor_BSScrapArrayAllocator_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x8);
        base->size -= count;
    }
}
}   // namespace ns_BSTArray_Actor_BSScrapArrayAllocator_Remove

// @f4 0x140df1d50
namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_Remove {
void BSTArray_TESPackage_BSScrapArrayAllocator_Remove(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x8);
        base->size -= count;
    }
}
}   // namespace ns_BSTArray_TESPackage_BSScrapArrayAllocator_Remove

// @f4 0x140df1dc0
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Remove {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseOrderedInlineRangeOfItemSize10(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    if (count == oldCount) {
        void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
        if (items) {
            entries->size = 0;
        }
        return;
    }
    uint32_t remaining = oldCount - first - count;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, first + count, remaining, 0x10);
    entries->size -= count;
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Remove

// @f4 0x140df1e40
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveAt {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct LinkedRefChild
{
    uint64_t unk00;
    uint64_t unk08;
};

struct BSTArrayIterator
{
    explicit BSTArrayIterator(LinkedRefChild* p) : ptr(p) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    LinkedRefChild* ptr;
};

struct SmallArray
{
    uint32_t flags;
    uint32_t pad04;
    LinkedRefChild* heapData;
    uint64_t inlineSlot1;
    BSTArrayBase base;

    LinkedRefChild* Data()
    {
        if (flags & 0x80000000)
            return (LinkedRefChild*)&heapData;
        return heapData;
    }
    BSTArrayIterator BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveAt(BSTArrayIterator aWhere);
};

void BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Remove(SmallArray* self, uint32_t index, uint32_t count);

BSTArrayIterator SmallArray::BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveAt(BSTArrayIterator aWhere)
{
    BSTArrayIterator where(aWhere);
    uint32_t index = (uint32_t)(where.ptr - Data());
    BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_Remove(this, index, 1);
    if (base.size == 0)
        return BSTArrayIterator(0);
    return BSTArrayIterator(Data() + index);
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveAt

// @f4 0x140df1ed0
namespace ns_BSTHashMapBase_RemoveAt_Actor {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(void* out, uint32_t value, uint32_t zero);
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt_Actor(void* self, void* a, uint32_t b, void* c, void* d);

struct Cls {
    uint8_t unk00[0x8];
    uint8_t unk08[0x198];
    void* ptr1a0;
};

extern "C" void BSTHashMapBase_RemoveAt_Actor(Cls* self, uint32_t* a, void* b)
{
    uint8_t* rsi = reinterpret_cast<uint8_t*>(self) + 8;
    uint32_t local40;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&local40, *a, 0);
    void* local50 = b;
    BSTScatterTableKernel_ConditionalRemoveAt_Actor(rsi, *reinterpret_cast<void**>(rsi + 0x198), local40, a, &local50);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_Actor

// @f4 0x140df1f30
namespace ns_BSTScatterTableKernel_RemoveAt_Actor {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt_Actor(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt_Actor(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt_Actor(a, b, c, d, &value);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_Actor

// @f4 0x140df1f60
namespace ns_BSTScatterTableBase_RemoveAtImpl_Actor {
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_Actor(void* table, void* entries, uint32_t hash, const uint32_t* key, void** value);

bool BSTScatterTableBase_RemoveAtImpl_Actor(void* table, const uint32_t* key, void* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    void* entries = *reinterpret_cast<void**>(static_cast<uint8_t*>(table) + 0x198);
    void* tmp = value;
    return BSTScatterTableKernel_ConditionalRemoveAt_Actor(table, entries, hash, key, &tmp);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_Actor

// @f4 0x140df1fc0
namespace ns_BSTArray_RemoveFast_Actor {
void BSTArray_RemoveFast_Actor(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_Actor

// @f4 0x140df2020
namespace ns_BSTArray_RemoveFast_Actor_2 {
void BSTArray_RemoveFast_Actor_2(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_Actor_2

// @f4 0x140df2080
namespace ns_BSTArray_RemoveFast_Actor_3 {
void BSTArray_RemoveFast_Actor_3(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_Actor_3

// @f4 0x140df20e0
namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_BSTEventSink_ActorKill_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140df2140
namespace ns_BSTArray_RemoveFast_Actor_4 {
void BSTArray_RemoveFast_Actor_4(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_Actor_4

// @f4 0x140df21a0
namespace ns_BSTArray_RemoveFast_Actor_5 {
void BSTArray_RemoveFast_Actor_5(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_Actor_5

// @f4 0x140df2200
namespace ns_BSTArray_RemoveFast_Actor_6 {
void BSTArray_RemoveFast_Actor_6(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_Actor_6

// @f4 0x140df2260
namespace ns_BSTArray_RemoveFast_Actor_7 {
void BSTArray_RemoveFast_Actor_7(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_Actor_7

// @f4 0x140df22c0
namespace ns_BSTArray_RemoveFast_Actor_8 {
void BSTArray_RemoveFast_Actor_8(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_Actor_8

// @f4 0x140df2320
namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_BSTEventSink_MurderCrime_Event_BSTArrayHeapAllocator_RemoveFast

// @f4 0x140df2380
namespace ns_BSTArray_RemoveFast_Actor_9 {
void BSTArray_RemoveFast_Actor_9(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_Actor_9

// @f4 0x140df23e0
namespace ns_BSTArray_RemoveFast_Actor_10 {
void BSTArray_RemoveFast_Actor_10(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_Actor_10

// @f4 0x140df2440
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveFast_BSTArrayIterator_IDLE_REPLAY_DELAY {
struct IDLE_REPLAY_DELAY {
    unsigned char storage[16];
};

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
    T* current;
    template<class A> BSTArrayIterator(A& a, unsigned i) {
        if (a.size == 0)
            current = 0;
        else
            current = a.GetData() + i;
    }
    BSTArrayIterator(const BSTArrayIterator& other) : current(other.current) {}
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(Allocator::GetData()); }
    unsigned IndexOf(BSTArrayIterator<T> it) {
        return static_cast<unsigned>(it.current - GetData());
    }
    BSTArrayIterator<T> RemoveFast(BSTArrayIterator<T> aWhere);
};
typedef BSTArray<IDLE_REPLAY_DELAY, BSTSmallArrayHeapAllocator<16>> DelayArray;
typedef BSTArrayIterator<IDLE_REPLAY_DELAY> DelayIterator;

template<>
// src: PC_PDB_2019 0x140df2440
DelayIterator DelayArray::RemoveFast(DelayIterator aWhere)
{
    unsigned index = IndexOf(aWhere);
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(IDLE_REPLAY_DELAY));
    --size;
    return DelayIterator(*this, index);
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveFast_BSTArrayIterator_IDLE_REPLAY_DELAY

// @f4 0x140df2500
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveFast_u_int_u_int {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize10(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x10);
    entries->size -= count;
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_RemoveFast_u_int_u_int

// @f4 0x140df2560
namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x140df25e0
namespace ns_BSTObjectArena_RemoveHeadPage_Actor {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_Actor(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_Actor
