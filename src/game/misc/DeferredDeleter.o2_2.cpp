// Functions of game/misc/DeferredDeleter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <Windows.h>
#include <stdint.h>
#include "BSSpinLock.h"

// @f4 0x140d2b0d0
namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_DeferredDeleter(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_DeferredDeleter(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_DeferredDeleter(apArg1, apArg2);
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
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter

// @f4 0x140d2b130
namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_DeferredDeleter_2(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_DeferredDeleter_2(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_DeferredDeleter_2(apArg1, apArg2);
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
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_2

// @f4 0x140d2b190
namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_3 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_DeferredDeleter_3(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_DeferredDeleter_3(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_DeferredDeleter_3(apArg1, apArg2);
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
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_3

// @f4 0x140d2b1f0
namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_4 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_DeferredDeleter_4(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_DeferredDeleter_4(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_DeferredDeleter_4(apArg1, apArg2);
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
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_4

// @f4 0x140d2b250
namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_5 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_DeferredDeleter_5(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_DeferredDeleter_5(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_DeferredDeleter_5(apArg1, apArg2);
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
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_5

// @f4 0x140d2b2b0
namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_6 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_DeferredDeleter_6(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_DeferredDeleter_6(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_DeferredDeleter_6(apArg1, apArg2);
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
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_6

// @f4 0x140d2b310
namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_7 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_DeferredDeleter_7(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_DeferredDeleter_7(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_DeferredDeleter_7(apArg1, apArg2);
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
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_7

// @f4 0x140d2b370
namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_8 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_DeferredDeleter_8(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_DeferredDeleter_8(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_DeferredDeleter_8(apArg1, apArg2);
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
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_8

// @f4 0x140d2b3d0
namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_9 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_DeferredDeleter_9(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_DeferredDeleter_9(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_DeferredDeleter_9(apArg1, apArg2);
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
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_9

// @f4 0x140d2b430
namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_10 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_DeferredDeleter_10(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_DeferredDeleter_10(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_DeferredDeleter_10(apArg1, apArg2);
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
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_DeferredDeleter_10

// @f4 0x140d2b490
namespace ns_NiPointer_BSCloneReserver_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_BSCloneReserver_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiPointer_BSCloneReserver_scalar_deleting_dtor

// @f4 0x140d2b500
namespace ns_NiPointer_QueuedFile_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_QueuedFile_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 48)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiPointer_QueuedFile_scalar_deleting_dtor

// @f4 0x140d2b570
namespace ns_DDQueueCollection_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void DDQueueCollection_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DDQueueCollection_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DDQueueCollection_dtor(apArg1, apArg2);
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
}   // namespace ns_DDQueueCollection_scalar_deleting_dtor

// @f4 0x140d2b5d0
namespace ns_IGCQueue_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IGCQueue, vtable slot 0 is its scalar deleting destructor)
class IGCQueue
{
public:
	virtual ~IGCQueue() {}

	void* IGCQueue_scalar_deleting_dtor(unsigned int flags);
};

void* IGCQueue::IGCQueue_scalar_deleting_dtor(unsigned int flags)
{
	this->IGCQueue::~IGCQueue();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IGCQueue_scalar_deleting_dtor

// @f4 0x140d2b620
namespace ns_MuzzleFlash_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MuzzleFlash_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MuzzleFlash_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MuzzleFlash_dtor(apArg1, apArg2);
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
}   // namespace ns_MuzzleFlash_scalar_deleting_dtor

// @f4 0x140d2b690
namespace ns_BSTArray_Add_BSTEventSink_DeferredDeleter_QueueStatusEvent {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_BSTEventSink_DeferredDeleter_QueueStatusEvent(PointerArray* array, void* const& item) {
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
}   // namespace ns_BSTArray_Add_BSTEventSink_DeferredDeleter_QueueStatusEvent

// @f4 0x140d2b6f0
namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Add {
char* BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Reserve();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Add(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Reserve();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
    }
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value4 = value3 - 1;
    return value4;
}
}   // namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Add

// @f4 0x140d2b720
namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Add {
char* BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Reserve();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Add(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Reserve();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
    }
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value4 = value3 - 1;
    return value4;
}
}   // namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Add

// @f4 0x140d2b750
namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Add {
extern "C" void* BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Reserve(void* self);

struct BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Add_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" uint32_t BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Add(BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Add_Struct* self, uint64_t* src)
{
    void* result = BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Reserve(self);
    if (result != nullptr) {
        *reinterpret_cast<uint64_t*>(result) = src[0];
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(result) + 8) = src[1];
    }
    return self->unk30 - 1;
}
}   // namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Add

// @f4 0x140d2b790
namespace ns_BSTObjectArena_Add_DeferredDeleter {
char* BSTObjectArena_Reserve_DeferredDeleter();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_DeferredDeleter(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_DeferredDeleter();
    if (result1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>(arg1);
        *reinterpret_cast<uint32_t*>(result1) = value2;
    }
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value4 = value3 - 1;
    return value4;
}
}   // namespace ns_BSTObjectArena_Add_DeferredDeleter

// @f4 0x140d2b7c0
namespace ns_BSTObjectArena_Add_DeferredDeleter_2 {
char* BSTObjectArena_Reserve_DeferredDeleter_2();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_DeferredDeleter_2(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_DeferredDeleter_2();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
    }
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value7 = value6 - 1;
    return value7;
}
}   // namespace ns_BSTObjectArena_Add_DeferredDeleter_2

// @f4 0x140d2b800
namespace ns_BSTObjectArena_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount {
char* BSTObjectArena_Reserve_DeferredDeleter_3();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_DeferredDeleter_3();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>(value3));
        }
    }
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value7 = value6 - 1;
    return value7;
}
}   // namespace ns_BSTObjectArena_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount

// @f4 0x140d2b840
namespace ns_BSTObjectArena_NiPointer_BSCloneReserver_BSTObjectArenaHeapAlloc_256_Add {
char* BSTObjectArena_Reserve_DeferredDeleter_4();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_NiPointer_BSCloneReserver_BSTObjectArenaHeapAlloc_256_Add(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_DeferredDeleter_4();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
        *reinterpret_cast<char**>(result1) = value3;
    }
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value6 = value5 - 1;
    return value6;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSCloneReserver_BSTObjectArenaHeapAlloc_256_Add

// @f4 0x140d2b880
namespace ns_BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_Add {
char* BSTObjectArena_Reserve_DeferredDeleter_5();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_Add(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_Reserve_DeferredDeleter_5();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
        *reinterpret_cast<char**>(result1) = value3;
    }
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value6 = value5 - 1;
    return value6;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_Add

// @f4 0x140d2b8c0
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Add {
char* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Reserve();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Add(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Reserve();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
        *reinterpret_cast<char**>(result1) = value3;
    }
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value6 = value5 - 1;
    return value6;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Add

// @f4 0x140d2b900
namespace ns_BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Add {
char* BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Reserve();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Add(char* arg0, char* arg1)
{
    char* result1 = BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Reserve();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg1);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arg1);
        if (value3 != 0) {
            long value4 = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x30)));
        }
        *reinterpret_cast<char**>(result1) = value3;
    }
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg0 + 0x30));
    uint32_t value6 = value5 - 1;
    return value6;
}
}   // namespace ns_BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Add

// @f4 0x140d2b940
namespace ns_CleanupQueue_Add_NiPointer_NiAVObject {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS_2;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add_NiPointer_NiAVObject(void* arg);
};

void QueueWithOverflow_NiPointer_NiAVObject_64_Push(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x56, restoring it afterwards.
void Owner::CleanupQueue_Add_NiPointer_NiAVObject(void* arg)
{
    uint32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x56;
    QueueWithOverflow_NiPointer_NiAVObject_64_Push(&member, arg);
    etMemContextS_2 = saved;
}
}   // namespace ns_CleanupQueue_Add_NiPointer_NiAVObject

// @f4 0x140d2b990
namespace ns_CleanupQueue_Add_DeferredDeleter {
// CleanupQueue_Add_DeferredDeleter: 69 bytes. Saves the thread-local memory context tag, sets it
// to 0x73 for the duration of one call, then restores it.

void QueueWithOverflow_Push_DeferredDeleter_3(void* object, void* argument);
extern __declspec(thread) int etMemContextS_2;

void CleanupQueue_Add_DeferredDeleter(char* object, void* argument)
{
    int previous = etMemContextS_2;
    etMemContextS_2 = 0x73;
    QueueWithOverflow_Push_DeferredDeleter_3(object + 0x80, argument);
    etMemContextS_2 = previous;
}
}   // namespace ns_CleanupQueue_Add_DeferredDeleter

// @f4 0x140d2b9e0
namespace ns_CleanupQueue_Add_TESBoundObject {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS_2;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add_TESBoundObject(void* arg);
};

void QueueWithOverflow_TESBoundObject_64_Push(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x56, restoring it afterwards.
void Owner::CleanupQueue_Add_TESBoundObject(void* arg)
{
    uint32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x56;
    QueueWithOverflow_TESBoundObject_64_Push(&member, arg);
    etMemContextS_2 = saved;
}
}   // namespace ns_CleanupQueue_Add_TESBoundObject

// @f4 0x140d2ba30
namespace ns_CleanupQueue_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS_2;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(void* arg);
};

void QueueWithOverflow_Push_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x56, restoring it afterwards.
void Owner::CleanupQueue_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(void* arg)
{
    uint32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x56;
    QueueWithOverflow_Push_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(&member, arg);
    etMemContextS_2 = saved;
}
}   // namespace ns_CleanupQueue_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount

// @f4 0x140d2ba80
namespace ns_CleanupQueue_Add_NiPointer_BSCloneReserver {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS_2;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add_NiPointer_BSCloneReserver(void* arg);
};

void QueueWithOverflow_NiPointer_BSCloneReserver_64_Push(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x56, restoring it afterwards.
void Owner::CleanupQueue_Add_NiPointer_BSCloneReserver(void* arg)
{
    uint32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x56;
    QueueWithOverflow_NiPointer_BSCloneReserver_64_Push(&member, arg);
    etMemContextS_2 = saved;
}
}   // namespace ns_CleanupQueue_Add_NiPointer_BSCloneReserver

// @f4 0x140d2bad0
namespace ns_CleanupQueue_Add_MovieResource {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct Obj
{
    char pad[0x80];
    char sub[1];            // 0x80

    void CleanupQueue_Add_MovieResource(void* a);
};

void QueueWithOverflow_MovieResource_4_Push(void* sub, void* a);

void Obj::CleanupQueue_Add_MovieResource(void* a)
{
    uint32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x46;
    QueueWithOverflow_MovieResource_4_Push(sub, a);
    etMemContextS_2 = saved;
}
}   // namespace ns_CleanupQueue_Add_MovieResource

// @f4 0x140d2bb20
namespace ns_CleanupQueue_Add_MuzzleFlash {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS_2;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add_MuzzleFlash(void* arg);
};

void QueueWithOverflow_MuzzleFlash_32_Push(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x56, restoring it afterwards.
void Owner::CleanupQueue_Add_MuzzleFlash(void* arg)
{
    uint32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x56;
    QueueWithOverflow_MuzzleFlash_32_Push(&member, arg);
    etMemContextS_2 = saved;
}
}   // namespace ns_CleanupQueue_Add_MuzzleFlash

// @f4 0x140d2bb70
namespace ns_CleanupQueue_Add_NiPointer_QueuedFile {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Member
{
    void QueueWithOverflow_NiPointer_QueuedFile_64_Push(void* arg) throw();
};

struct Owner
{
    void CleanupQueue_Add_NiPointer_QueuedFile(void* arg) throw();

    char pad00[0x80];
    Member member;        // 0x80
};

void Owner::CleanupQueue_Add_NiPointer_QueuedFile(void* arg) throw()
{
    ScopedMemoryContext scope(0x56);
    member.QueueWithOverflow_NiPointer_QueuedFile_64_Push(arg);
}
}   // namespace ns_CleanupQueue_Add_NiPointer_QueuedFile

// @f4 0x140d2bbc0
namespace ns_CleanupQueue_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5 {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Part { char data[0x100]; };
void QueueWithOverflow_Push_DeferredDeleter_2(Part* part, void* a) throw();

struct Owner {
    char pad[0xf00];
    Part part;
};

void CleanupQueue_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(Owner* self, void* a)
{
    ScopedMemoryContext scope(0x56);
    QueueWithOverflow_Push_DeferredDeleter_2(&self->part, a);
}
}   // namespace ns_CleanupQueue_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5

// @f4 0x140d2bc10
namespace ns_CleanupQueue_Add_NiPointer_BSTempEffect {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

void QueueWithOverflow_NiPointer_BSTempEffect_2048_Push(void* self, void* arg) throw();

struct Owner
{
    void CleanupQueue_Add_NiPointer_BSTempEffect(void* arg);
};

void Owner::CleanupQueue_Add_NiPointer_BSTempEffect(void* arg)
{
    uint32_t saved = etMemContextS_2;
    etMemContextS_2 = 0x56;
    QueueWithOverflow_NiPointer_BSTempEffect_2048_Push((char*)this + 0x880, arg);
    etMemContextS_2 = saved;
}
}   // namespace ns_CleanupQueue_Add_NiPointer_BSTempEffect

// @f4 0x140d2bc60
namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add

// @f4 0x140d2bd20
namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Add {
struct LockFreeQueue {
    void* items[0x40];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3f] = item;
    long tail = writeTail;
    if (items[tail & 0x3f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Add

// @f4 0x140d2bde0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add {
struct LockFreeQueue {
    void* items[0x8];
    uint64_t gap0_00;
    uint64_t gap0_01;
    uint64_t gap0_02;
    uint64_t gap0_03;
    uint64_t gap0_04;
    uint64_t gap0_05;
    uint64_t gap0_06;
    uint64_t gap0_07;
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7] = item;
    long tail = writeTail;
    if (items[tail & 0x7]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add

// @f4 0x140d2bea0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter {
struct LockFreeQueue {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xfff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xfff] = item;
    long tail = writeTail;
    if (items[tail & 0xfff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xfff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter

// @f4 0x140d2bf70
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_2 {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_2(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_2(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_2

// @f4 0x140d2c030
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_3 {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_3(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_3(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_3

// @f4 0x140d2c0f0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount

// @f4 0x140d2c1b0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add

// @f4 0x140d2c270
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Add {
struct LockFreeQueue {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xfff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xfff] = item;
    long tail = writeTail;
    if (items[tail & 0xfff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xfff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Add

// @f4 0x140d2c340
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add {
struct LockFreeQueue {
    void* items[0x20];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x1f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x1f] = item;
    long tail = writeTail;
    if (items[tail & 0x1f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x1f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add

// @f4 0x140d2c400
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add

// @f4 0x140d2c4c0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = item;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add

// @f4 0x140d2c580
namespace ns_BSTArray_AddUninitialized_DeferredDeleter {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_DeferredDeleter(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace ns_BSTArray_AddUninitialized_DeferredDeleter

// @f4 0x140d2c5c0
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_TESBoundObject {
struct SlotPool;
struct SlotList;

void** BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Next(SlotPool* pool);
void BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add(SlotList* list, void** slot);

class PooledQueue
{
public:
    bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_TESBoundObject(void* const* value);
};

// Takes a slot from the pool at +0x800, stores the value in it and links it into the list at +0x200; false when the
// pool is exhausted.
bool PooledQueue::BSTLocklessQueue_ObjQueueBase_AllocAndProduce_TESBoundObject(void* const* value)
{
    void** slot = BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Next((SlotPool*)((char*)this + 0x800));
    if (!slot)
        return false;
    *slot = *value;
    BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add((SlotList*)((char*)this + 0x200), slot);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_TESBoundObject

// @f4 0x140d2c610
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_MuzzleFlash {
struct Object;

struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100[0x400];
    uint8_t unknown500[0x8];
};

void BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Add(uint8_t*, void**);
void** BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Next(uint8_t*);  // RingQueuePop (src: f4decomp symbol map)

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_MuzzleFlash(Object* object, void** entry)
{
    void** node;

    node = BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Next(object->unknown500);
    if (node == NULL)
    {
        return false;
    }
    *node = *entry;
    BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Add(object->unknown100, node);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_MuzzleFlash

// @f4 0x140d2c660
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_MovieResource {
// src: PC_PDB_2019 0x140d2c660
struct MovieResource {
    void* pTextureSet;
    unsigned int uiQueueFrame;
};

MovieResource* BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Next(void* apQueue);
void BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add(void* apQueue, MovieResource* apNode);

struct MovieObjQueue {
    unsigned char pad_0000[0x80];
    unsigned char queued[0x280];
    unsigned char freeList[0x280];

    bool AllocAndProduce(MovieResource const& apObj);
};

bool MovieObjQueue::AllocAndProduce(MovieResource const& apObj) {
    MovieResource* node = BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Next(freeList);
    if (node == 0) {
        return false;
    }
    *node = apObj;
    BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add(queued, node);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_MovieResource

// @f4 0x140d2c6c0
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter(void* self, void* param);

extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5(void* self, uint32_t* param)
{
    void* result = BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter((uint8_t*)self + 0xa200);
    if (result == nullptr) {
        return false;
    }
    *(uint32_t*)result = *param;
    BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter((uint8_t*)self + 0x2000, result);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter

// @f4 0x140d2c710
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter_2 {
struct ValueQueueOwner {
    uint8_t unknown000[0x100];
    uint8_t queue[0x600];  // 0x100
    uint8_t pool[0x100];   // 0x700
};

uint32_t* BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter_2(void* pool);
void BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_2(void* queue, uint32_t* node);

// src: reasoned name (takes a node from the pool, stores the value in it and queues it; false when the pool is empty)
bool QueueValue(ValueQueueOwner* owner, const uint32_t* value)
{
    uint32_t* node = BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter_2(owner->pool);
    if (!node)
        return false;
    *node = *value;
    BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_2(owner->queue, node);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter_2

// @f4 0x140d2c760
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter_3 {
struct DshRing;

void* RingQueuePop(DshRing* ring);

struct RefObj {
    virtual void unk00(int flags) = 0;

    long refCount;
};

struct Slot {
    RefObj* obj;
};

struct Container {
    char unk000[0x200];
    char unk200[0x600];
    char ring[8];
};

void BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_3(void* queue, Slot* slot);

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter(Container* self, RefObj** source)
{
    Slot* slot = (Slot*)RingQueuePop((DshRing*)self->ring);
    if (slot == 0)
        return false;

    RefObj* incoming = *source;
    RefObj* previous = slot->obj;
    if (incoming != previous) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);
        slot->obj = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->unk00(1);
    }

    BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_3(&self->unk200, slot);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter_3

// @f4 0x140d2c7f0
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount {
uint64_t BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter_3(uint64_t);
void BSTSmartPointer_operator_assign_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(uint64_t, uint64_t);
void BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(uint64_t, uint64_t);

uint8_t BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount(int64_t argument1,uint64_t argument2)

{
  int64_t value1;

  value1 = BSTLocklessQueue_PtrMultiProdCons_Next_DeferredDeleter_3((uint64_t)(argument1 + 0x800));
  if (value1 == 0) {
    return 0;
  }
  BSTSmartPointer_operator_assign_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount((uint64_t)(value1),(uint64_t)(argument2));
  BSTLocklessQueue_PtrMultiProdCons_Add_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount((uint64_t)(argument1 + 0x200),(uint64_t)(value1));
  return 1;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTSmartPointer_BipedAnim_BSTSmartPointerIntrusiveRefCount

// @f4 0x140d2c860
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_BSCloneReserver {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct RingQueue;

class Shared
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;         // 0x08
};

struct Slot
{
    Shared* object;
};

struct Owner
{
    bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_BSCloneReserver(Shared** source);

    char pad000[0x200];
    char queue200[0x600];           // 0x200
    char queue800[8];               // 0x800
};

Slot* BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Next(void* queue) throw();
void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add(void* queue, Slot* slot) throw();

bool Owner::BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_BSCloneReserver(Shared** source)
{
    Slot* slot = BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Next(queue800);
    if (!slot)
        return false;
    Shared* old = slot->object;
    Shared* incoming = *source;
    if (old != incoming) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        slot->object = incoming;
        if (old) {
            if (AtomicDecrement(&old->refCount) == 0)
                old->Destroy();
        }
    }
    BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add(queue200, slot);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_BSCloneReserver

// @f4 0x140d2c8f0
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter_4 {
// addr: 0x140d2c8f0
// src: public symbol PC_PDB_2019 0x140d2c8f0
// BSTLocklessQueue::ObjQueueBase<PtrMultiProdCons<NiPointer<BSTempEffect>,4096,0>,NiPointer<BSTempEffect>,2048,0>::AllocAndProduce

class BSTempEffect_140d2c8f0
{
public:
    virtual ~BSTempEffect_140d2c8f0();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long uiRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiRefCount == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class NiPointer_140d2c8f0
{
public:
    NiPointer_140d2c8f0& operator=(const NiPointer_140d2c8f0& rhs)
    {
        T* old = m_pObject;
        T* p = rhs.m_pObject;
        if (old != p)
        {
            if (p)
                p->IncRefCount();
            m_pObject = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

typedef NiPointer_140d2c8f0<BSTempEffect_140d2c8f0> TempEffectPtr;

class PtrMultiProdCons_140d2c8f0
{
public:
    TempEffectPtr* BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Next(); // Next
    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Add(TempEffectPtr* apObj); // Add

    char pad[0x8200];
};

class ObjQueueBase_140d2c8f0
{
public:
    TempEffectPtr Objects[2048];
    PtrMultiProdCons_140d2c8f0 Queued;
    PtrMultiProdCons_140d2c8f0 Free;

    bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter_2(const TempEffectPtr& apObj);
};

bool ObjQueueBase_140d2c8f0::BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter_2(const TempEffectPtr& apObj)
{
    TempEffectPtr* pSlot = Free.BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Next();
    if (!pSlot)
        return false;
    *pSlot = apObj;
    Queued.BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Add(pSlot);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter_4

// @f4 0x140d2c980
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter_5 {
struct RefObj {
    virtual void Dtor();
    virtual void DeleteThis();
    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct RingQueue { char data[0x100]; };
struct List { char data[0x300]; };
void* RingQueuePop(RingQueue* q);
void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add(List* list, void* item);

struct Slot {
    RefObj* ref;
};

struct Owner {
    char pad0[0x80];
    List list;
    RingQueue queue;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter_3(Owner* self, RefObj** src)
{
    Slot* slot = (Slot*)RingQueuePop(&self->queue);
    if (!slot)
        return false;
    RefObj* old = slot->ref;
    RefObj* nw = *src;
    if (old != nw) {
        if (nw)
            _InterlockedIncrement(&nw->refCount);
        slot->ref = nw;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add(&self->list, slot);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_DeferredDeleter_5

// @f4 0x140d2ca10
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_NiAVObject {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add(void* self, void* item);

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls {
    uint8_t unk00[0x200];
    uint8_t unk200[0x600];
};

extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_NiAVObject(Cls* self, void** value)
{
    void* item = BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Next(reinterpret_cast<uint8_t*>(self) + 0x800);
    if (item == nullptr) {
        return false;
    }
    void* old = *reinterpret_cast<void**>(item);
    void* nw = *value;
    if (old != nw) {
        if (nw != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(nw)->refCount);
        }
        *reinterpret_cast<void**>(item) = nw;
        if (old != nullptr) {
            long v = _InterlockedExchangeAdd(&reinterpret_cast<RefCounted*>(old)->refCount, -1) - 1;
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(old);
            }
        }
    }
    BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add(reinterpret_cast<uint8_t*>(self) + 0x200, item);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_NiAVObject

// @f4 0x140d2caa0
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_QueuedFile {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
    uint8_t pad201[0x5ff];
    unsigned char m800; // +0x800
};

struct Object2
{
    Object5* m0; // +0x0
};

struct Object3
{
    Object4* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x30];
    int m30; // +0x30
};

struct Object5
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add(void*, Object2*);
Object2* BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Next(void*);

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_QueuedFile(Object* apArg1, Object3* apArg2)
{
    Object2* result = (Object2*)(BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Next(&apArg1->m800));
    if (result == 0)
    {
        return 0;
    }
    if ((void*)result->m0 != (void*)apArg2->m0)
    {
        void* value4 = apArg2->m0;
        Object5* value5 = result->m0;
        if (apArg2->m0 != 0)
        {
            void* value2 = apArg2->m0;
            void* value3 = result->m0;
            _InterlockedIncrement((long*)&apArg2->m0->m30);
            value4 = value2;
            value5 = (Object5*)value3;
        }
        result->m0 = (Object5*)value4;
        if (value5 != 0)
        {
            long result2 = _InterlockedDecrement((long*)&value5->m30);
            if ((result2) == 0)
            {
                value5->vf0(1);
            }
        }
    }
    BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add(&apArg1->m200, result);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiPointer_QueuedFile

// @f4 0x140d2cc40
namespace ns_CleanupQueue_CleanNextItem_DeferredDeleter_2 {
extern "C" long _InterlockedDecrement(volatile long*);

struct GraphManager
{
    volatile long refCount;        // 0x08 (compiler vptr at 0x00)
    virtual void Destroy(int) = 0; // slot 0
};
struct Ptr { GraphManager* p; };
struct Queue { bool QueueWithOverflow_Pop_DeferredDeleter_3(Ptr& out); };
struct CleanupQueue
{
    uint8_t pad[0x80];
    Queue queue;                   // 0x80
    bool CleanNextItem();
};

// src: PC_PDB_2019 0x140d2cc40
bool CleanupQueue::CleanNextItem()
{
    Ptr out = {0};
    bool result = this->queue.QueueWithOverflow_Pop_DeferredDeleter_3(out);
    if (out.p)
    {
        if (_InterlockedDecrement(&out.p->refCount) == 0)
            out.p->Destroy(1);
    }
    return result;
}
}   // namespace ns_CleanupQueue_CleanNextItem_DeferredDeleter_2

// @f4 0x140d2cc90
namespace ns_CleanupQueue_CleanNextItem_DeferredDeleter_3 {
extern "C" bool QueueWithOverflow_TESBoundObject_64_Pop(void* self, void** out);
extern "C" void TESDataHandler_ReleaseForm(void* self, void* ptr);
extern "C" void* BSTSingletonSDMBase_pinstanceS_17;

extern "C" bool CleanupQueue_CleanNextItem_DeferredDeleter(void* self)
{
    void* local;
    bool result = QueueWithOverflow_TESBoundObject_64_Pop(reinterpret_cast<uint8_t*>(self) + 0x80, &local);
    if (result) {
        void* p = local;
        TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_17, p);
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            typedef void (*Fn)(void*, int);
            Fn fn = reinterpret_cast<Fn>(vtbl[0]);
            fn(p, 1);
        }
    }
    return result;
}
}   // namespace ns_CleanupQueue_CleanNextItem_DeferredDeleter_3

// @f4 0x140d2cdc0
namespace ns_CleanupQueue_CleanNextItem_DeferredDeleter_6 {
extern "C" bool QueueWithOverflow_MovieResource_4_Pop(void* self, void* out);
extern "C" void Movie_HandleDelete(void* ptr);
extern "C" void QueueWithOverflow_MovieResource_4_Push(void* self, void* out);
extern "C" uint32_t Main_iFrameCounter;

struct Cls {
    uint8_t unk00[0x80];
    uint8_t unk80[0x680];
    uint8_t unk700[0x10];
};

struct Buf {
    void* data;
    uint32_t count;
};

extern "C" bool CleanupQueue_CleanNextItem_DeferredDeleter_3(Cls* self)
{
    Buf buf;
    buf.data = nullptr;
    buf.count = 0;
    bool ok = QueueWithOverflow_MovieResource_4_Pop(self->unk80, &buf);
    if (ok) {
        uint32_t diff = Main_iFrameCounter - buf.count;
        if (diff >= 2) {
            Movie_HandleDelete(buf.data);
            return ok;
        }
        QueueWithOverflow_MovieResource_4_Push(self->unk700, &buf);
    }
    return ok;
}
}   // namespace ns_CleanupQueue_CleanNextItem_DeferredDeleter_6

// @f4 0x140d2ceb0
namespace ns_CleanupQueue_CleanNextItem_DeferredDeleter_8 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct Object2
{
    virtual void* unk0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};

struct Holder
{
    Object2* ptr;

    void Release()
    {
        if (ptr != 0)
        {
            long count0 = _InterlockedDecrement((long*)&ptr->m30);
            if (count0 == 0)
                ptr->unk0(1);
        }
    }
};


unsigned char QueueWithOverflow_NiPointer_QueuedFile_64_Pop(void*, void*);

int CleanupQueue_CleanNextItem_DeferredDeleter_5(Object* apArg1)
{
    Holder tmp;
    tmp.ptr = 0;
    unsigned char result = QueueWithOverflow_NiPointer_QueuedFile_64_Pop(&apArg1->m80, &tmp);
    tmp.Release();
    return result;
}
}   // namespace ns_CleanupQueue_CleanNextItem_DeferredDeleter_8

// @f4 0x140d2cf00
namespace ns_CleanupQueue_CleanNextItem_DeferredDeleter_9 {
struct DshRing;
void* RingQueuePop(DshRing* ring) throw();

struct Table;
struct Pool;
struct Source;
struct Sink;

bool QueueWithOverflow_Pop_DeferredDeleter(Source* source, uint32_t* value) throw();
bool ReferenceHandleCleanupPolicy_ReferenceQueuePolicy_CleanupItem(Table* table, uint32_t* value) throw();
void BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_2(Sink* sink, void* entry) throw();
uint32_t* BSTObjectArena_Reserve_DeferredDeleter(Pool* pool) throw();

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(0); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class Manager
{
public:
    bool CleanupQueue_CleanNextItem_DeferredDeleter_6();

    char pad00[0x80];
    char source[0xe00 - 0x80];              // 0x80
    char table[0x13480 - 0xe00];            // 0xe00
    char sink[0x13a80 - 0x13480];           // 0x13480
    char ring[0x14080 - 0x13a80];           // 0x13a80
    BSSpinLock lock;                        // 0x14080
    char pool[8];                           // 0x14088
};

bool Manager::CleanupQueue_CleanNextItem_DeferredDeleter_6()
{
    uint32_t value = 0;
    bool result = QueueWithOverflow_Pop_DeferredDeleter((Source*)source, &value);
    if (result && !ReferenceHandleCleanupPolicy_ReferenceQueuePolicy_CleanupItem((Table*)table, &value))
    {
        uint32_t* entry = (uint32_t*)RingQueuePop((DshRing*)ring);
        if (entry)
        {
            *entry = value;
            BSTLocklessQueue_PtrMultiProdCons_Add_DeferredDeleter_2((Sink*)sink, entry);
        }
        else
        {
            BSAutoLock guard(&lock);
            uint32_t* node = BSTObjectArena_Reserve_DeferredDeleter((Pool*)pool);
            if (node)
                *node = value;
        }
    }
    return result;
}
}   // namespace ns_CleanupQueue_CleanNextItem_DeferredDeleter_9
