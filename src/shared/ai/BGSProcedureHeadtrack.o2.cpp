// Functions of shared/ai/BGSProcedureHeadtrack in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <stdlib.h>
#include <string.h>

// @f4 0x140011040
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_BGSProcedureHeadtrack {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSProcedureBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSProcedureTyped_scalar_deleting_dtor_BGSProcedureHeadtrack(void* object, uint32_t flags)
{
    BGSProcedureBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_BGSProcedureHeadtrack

// @f4 0x1400110a0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureHeadtrack {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureHeadtrack(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureHeadtrack

// @f4 0x1400110f0
namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_scalar_deleting_dtor

// @f4 0x140011140
namespace ns_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_scalar_deleting_dtor {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure> vtable slot 0,
// the scalar deleting destructor; the derived destructor is empty, so only the IBSTCreator vtable store remains)
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureHeadtrack_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_scalar_deleting_dtor

// @f4 0x140011190
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSProcedureHeadtrack {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSProcedureHeadtrack(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSProcedureHeadtrack

// @f4 0x1400111f0
namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSProcedureHeadtrack {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSResource_Entry_scalar_deleting_dtor_BGSProcedureHeadtrack(void* object, uint32_t flags)
{
    BSResource_EntryBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSResource_Entry_scalar_deleting_dtor_BGSProcedureHeadtrack

// @f4 0x140011250
namespace ns_IBSTCreator_IProcedure_scalar_deleting_dtor {
class IProcedure;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI (IBSTCreator<IProcedure> vtable slot 0, the scalar deleting destructor)
IBSTCreator<IProcedure>* IBSTCreator_IProcedure_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_IBSTCreator_IProcedure_scalar_deleting_dtor

// @f4 0x1400112a0
namespace ns_BGSProcedureBase_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSProcedureBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSProcedureBase_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSProcedureBase_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSProcedureBase_scalar_deleting_dtor

// @f4 0x140011300
namespace ns_BGSProcedureHeadtrack_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureHeadtrack, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureHeadtrack
{
public:
	virtual ~BGSProcedureHeadtrack() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureHeadtrack_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureHeadtrack::BGSProcedureHeadtrack_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureHeadtrack::~BGSProcedureHeadtrack();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureHeadtrack_scalar_deleting_dtor

// @f4 0x140011360
namespace ns_BGSProcedureHeadtrackExecState_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSProcedureHeadtrackExecState_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BGSProcedureHeadtrackExecState_scalar_deleting_dtor

// @f4 0x1400113b0
namespace ns_BSTArrayBase_IAllocatorFunctor_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTArrayBase_IAllocatorFunctor_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTArrayBase_IAllocatorFunctor_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTArrayBase_IAllocatorFunctor_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTArrayBase_IAllocatorFunctor_scalar_deleting_dtor

// @f4 0x140011400
namespace ns_IPackageDataTypeCheck_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPackageDataTypeCheck_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IPackageDataTypeCheck_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPackageDataTypeCheck_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_IPackageDataTypeCheck_scalar_deleting_dtor

// @f4 0x140011450
namespace ns_IProcedure_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IProcedure_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedure_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_IProcedure_scalar_deleting_dtor

// @f4 0x1400114a0
namespace ns_IProcedureTreeExecState_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* IProcedureTreeExecState_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_IProcedureTreeExecState_scalar_deleting_dtor

// @f4 0x140011500
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_Add {
class BSTArrayBase final {
public:
    struct __declspec(align(8)) IAllocatorFunctor {
    public:
        virtual ~IAllocatorFunctor() throw() {}
    };
    uint32_t AddUninitialized(IAllocatorFunctor&, uint32_t, uint32_t) throw();
    uint32_t size;
};

class BSScrapArrayAllocator {};

template <class T> struct __declspec(align(8)) BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
public:
    BSTArrayAllocatorFunctor(T* a) : allocator(a) {}
    T* allocator;
};

struct Item {
    void* p0;
    void* p1;
    uint64_t f10;
    uint32_t f18;
    uint32_t pad;
    void* p20;
};

struct Outer {
    void* f0;
    Item* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

void BGSObjectInstance_ctor_BGSObjectInstance(Item*, Item*) throw();

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Outer* self, Item* src)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    uint32_t idx = self->base.AddUninitialized(functor, self->capacity, 0x28);
    functor.IAllocatorFunctor::IAllocatorFunctor();
    if (idx != 0xffffffff) {
        Item* dst = self->data + idx;
        if (dst) {
            BGSObjectInstance_ctor_BGSObjectInstance(dst, src);
            dst->f10 = src->f10;
            dst->f18 = src->f18;
            void* p = src->p20;
            dst->p20 = p;
            p = src->p20;
            if (p)
                _InterlockedIncrement((long*)((char*)p + 8));
            dst->p20 = p;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_Add

// @f4 0x1400115b0
namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add {
class BSTArrayBase final {
public:
    struct __declspec(align(8)) IAllocatorFunctor {
    public:
        virtual ~IAllocatorFunctor() throw() {}
    };
    uint32_t AddUninitialized(IAllocatorFunctor&, uint32_t, uint32_t) throw();
    uint32_t size;
};

class BSScrapArrayAllocator {};

template <class T> struct __declspec(align(8)) BSTArrayAllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
public:
    BSTArrayAllocatorFunctor(T* a) : allocator(a) {}
    T* allocator;
};

struct Item {
    void* p0;
    void* p1;
    uint64_t f10;
    uint32_t f18;
    uint32_t pad;
    void* p20;
};

struct Outer {
    void* f0;
    Item* data;
    uint32_t capacity;
    uint32_t pad14;
    BSTArrayBase base;
};

void BGSObjectInstance_ctor_BGSObjectInstance(Item*, Item*) throw();

uint32_t BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Outer* self, Item* src)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor((BSScrapArrayAllocator*)self);
    uint32_t idx = self->base.AddUninitialized(functor, self->capacity, 0x28);
    functor.IAllocatorFunctor::IAllocatorFunctor();
    if (idx != 0xffffffff) {
        Item* dst = self->data + idx;
        if (dst) {
            BGSObjectInstance_ctor_BGSObjectInstance(dst, src);
            dst->f10 = src->f10;
            dst->f18 = src->f18;
            void* p = src->p20;
            dst->p20 = p;
            p = src->p20;
            if (p)
                _InterlockedIncrement((long*)((char*)p + 8));
            dst->p20 = p;
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add

// @f4 0x140011660
namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_AddUninitialized {
struct EquippedItem;  // EquippedItem
class ScrapHeap;

// BSTArray<EquippedItem, BSScrapArrayAllocator>
struct EquippedItemArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EquippedItemArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(EquippedItem) */);
}
}   // namespace ns_BSTArray_EquippedItem_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1400116a0
namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_AddUninitialized {
struct EquippedWeapon;  // EquippedWeapon
class ScrapHeap;

// BSTArray<EquippedWeapon, BSScrapArrayAllocator>
struct EquippedWeaponArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t EquippedWeaponArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(EquippedWeapon) */);
}
}   // namespace ns_BSTArray_EquippedWeapon_BSScrapArrayAllocator_AddUninitialized

// @f4 0x1400116e0
namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Allocate {
class PinnedArrayAllocator;
void BSScrapArrayAllocator_Allocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Allocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Allocate()
{
    BSScrapArrayAllocator_Allocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Allocate

// @f4 0x1400116f0
namespace ns_StaticAllocator_Allocate {
// Hands the object pointer straight back.
void* StaticAllocator_Allocate(void* object)
{
    return object;
}
}   // namespace ns_StaticAllocator_Allocate

// @f4 0x140011700
namespace ns_BSGetCurrentThreadID {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: PC_PDB_2019 0x140011700
unsigned int BSGetCurrentThreadID()
{
    return GetCurrentThreadId();
}
}   // namespace ns_BSGetCurrentThreadID

// @f4 0x140011710
namespace ns_BSmemcpy {
extern void (*imp_memcpy_s)(void);

void BSmemcpy_void_u_int64_void_u_int64(void)
{
    imp_memcpy_s();
    return;
}
}   // namespace ns_BSmemcpy

// @f4 0x140011720
namespace ns_BGSProcedureBase_CanHaveFlagOverrides {
// BGSProcedureBase vtable slot 33 (RTTI): always answers true.
bool BGSProcedureBase_CanHaveFlagOverrides()
{
    return true;
}
}   // namespace ns_BGSProcedureBase_CanHaveFlagOverrides

// @f4 0x140011730
namespace ns_BGSProcedureBase_CheckGuardWarnTargets {
// src: RTTI (BGSProcedureBase, virtual slot 15)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    bool CheckGuardWarnTargets();
};

// Base procedures answer false; procedure types that support this override it.
bool BGSProcedureBase::CheckGuardWarnTargets()
{
    return false;
}
}   // namespace ns_BGSProcedureBase_CheckGuardWarnTargets

// @f4 0x140011740
namespace ns_IProcedureTreeExecState_CleanUp {
// Does nothing (an empty override or callback).
void IProcedureTreeExecState_CleanUp()
{
}
}   // namespace ns_IProcedureTreeExecState_CleanUp

// @f4 0x140011750
namespace ns_BSTArray_Clear_BGSProcedureHeadtrack {
struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSProcedureBase_ParameterArray_ParameterArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSProcedureHeadtrack

// @f4 0x140011780
namespace ns_IProcedure_Compare {
// Always true (a trivial override).
bool IProcedure_Compare()
{
    return true;
}
}   // namespace ns_IProcedure_Compare

// @f4 0x140011790
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSProcedureHeadtrack {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_BSFixedString(TargetObject* object, void* context);

void BSTScatterTableKernel_ConstructEntry_BGSProcedureHeadtrack(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_BSFixedString(object, context);
    void* stored = *source;
    object->unknown010 = value;
    object->unknown008 = stored;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSProcedureHeadtrack

// @f4 0x1400117e0
namespace ns_IProcedure_Copy {
// Does nothing (an empty override or callback).
void IProcedure_Copy()
{
}
}   // namespace ns_IProcedure_Copy

// @f4 0x1400117f0
namespace ns_BSTCreateFactoryManager_BSFixedString_IProcedure_256_Create {
class BSFixedString;
class FactoryManager;

class FactoryCreator
{
public:
    virtual ~FactoryCreator();
    virtual void* Create();
};

FactoryManager* BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();
FactoryCreator* BSTFactoryManager_GetFactory_BGSProcedureHeadtrack(FactoryManager* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator* creator = BSTFactoryManager_GetFactory_BGSProcedureHeadtrack(BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace ns_BSTCreateFactoryManager_BSFixedString_IProcedure_256_Create

// @f4 0x140011830
namespace ns_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_Create {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct HeapArrayStorage
{
    void* entries;
    uint32_t capacity;
};

void BSTArrayHeapAllocator_ctor(HeapArrayStorage* storage) throw();
void BSTArrayBase_ctor(uint32_t* count) throw();

struct ConditionArray
{
    HeapArrayStorage storage;
    uint32_t count;
    uint32_t flags;
    bool active;

    __forceinline ConditionArray() throw()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&count);
        active = false;
    }
};

struct ProcedureVTable;
extern ProcedureVTable BGSProcedureBase_vftable;
extern ProcedureVTable BGSProcedureHeadtrack_vftable;

struct BGSProcedureBase
{
    ProcedureVTable* vtable;
    ConditionArray conditions;

    __forceinline BGSProcedureBase() throw() : vtable(&BGSProcedureBase_vftable) {}
};

struct BGSProcedureHeadtrack : BGSProcedureBase
{
    struct Target
    {
        uint32_t id;
        void* object;

        __forceinline Target() : id(0), object(0) {}
    };

    Target target;

    __forceinline BGSProcedureHeadtrack() throw() { vtable = &BGSProcedureHeadtrack_vftable; }
};

BGSProcedureHeadtrack* BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_Create(void*)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BGSProcedureHeadtrack), 0, false);
    return storage ? new (storage) BGSProcedureHeadtrack : 0;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_Create

// @f4 0x1400118d0
namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Deallocate {
class PinnedArrayAllocator;
void BSScrapArrayAllocator_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Deallocate()
{
    BSScrapArrayAllocator_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Deallocate

// @f4 0x1400118e0
namespace ns_StaticAllocator_Deallocate_BGSProcedureHeadtrack {
// Empty function: does nothing and returns.
void StaticAllocator_Deallocate_BGSProcedureHeadtrack()
{
}
}   // namespace ns_StaticAllocator_Deallocate_BGSProcedureHeadtrack

// @f4 0x1400118f0
namespace ns_NiRefObject_DecRefCount {
struct RefObj {
    void** vtbl;
    long ref;
};

long NiRefObject_DecRefCount(RefObj* self)
{
    long old = _InterlockedExchangeAdd(&self->ref, -1);
    long r = old - 1;
    if (r == 0) {
        typedef void (*Fn)(RefObj*);
        ((Fn)self->vtbl[1])(self);
    }
    return r;
}
}   // namespace ns_NiRefObject_DecRefCount

// @f4 0x140011910
namespace ns_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_Destroy {
class BGSProcedureHeadtrack;

class IProcedure {
public:
    virtual ~IProcedure();
};

template <class Derived, class Base>
struct BSTDerivedCreator;

template <>
struct BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure> {
    virtual ~BSTDerivedCreator();
    virtual BGSProcedureHeadtrack* Create();
    virtual void Destroy(IProcedure* object);
};

// src: RTTI identifies the creator specialization. Destroy is named for the virtual deletion.
void BSTDerivedCreator<BGSProcedureHeadtrack, IProcedure>::Destroy(IProcedure* object)
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureHeadtrack_IProcedure_Destroy

// @f4 0x140011930
namespace ns_BSResource_REntryCache_Destroy_BGSProcedureHeadtrack {
// Allocator instance used for the block and the lock word that guards it.
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void BSResource_EntryBase_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// Runs the finaliser and hands the block to the default allocator.
void BSResource_REntryCache_Destroy_BGSProcedureHeadtrack(void* unused, void* object)
{
    if (object == nullptr)
        return;

    BSResource_EntryBase_dtor(object);

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
}
}   // namespace ns_BSResource_REntryCache_Destroy_BGSProcedureHeadtrack

// @f4 0x1400119a0
namespace ns_BGSProcedureBase_GetAllowPreferredSpeed {
class BGSProcedureBase {
public:
    virtual bool GetAllowPreferredSpeed() const;
};

bool BGSProcedureBase::GetAllowPreferredSpeed() const
{
    return true;
}
}   // namespace ns_BGSProcedureBase_GetAllowPreferredSpeed

// @f4 0x140011a20
namespace ns_BSTHashMapBase_GetAt_BSFixedString_IBSTCreator_IProcedure {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_GetAtImpl_BSFixedString_IBSTCreator_IProcedure(void*);

void BSTHashMapBase_GetAt_BSFixedString_IBSTCreator_IProcedure(Object* apArg1)
{
    BSTScatterTableBase_GetAtImpl_BSFixedString_IBSTCreator_IProcedure(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_GetAt_BSFixedString_IBSTCreator_IProcedure

// @f4 0x140011a30
namespace ns_BSTScatterTableKernel_GetAt_BGSProcedureHeadtrack_2 {
struct HashEntry {
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_0;
    uint32_t bucketCount;
    uint64_t field_8;
    HashEntry* end;
};

// Walks the bucket chain selected by the hash and returns the entry whose key matches.
HashEntry* BSTScatterTableKernel_GetAt_BGSProcedureHeadtrack_2(HashTable* table, HashEntry* buckets, uint32_t hash, uint64_t* key)
{
    HashEntry* found = 0;
    if (buckets != 0) {
        HashEntry* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            HashEntry* node = entry;
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSProcedureHeadtrack_2

// @f4 0x140011a90
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_IBSTCreator_IProcedure {
struct EntryValue;
struct Bucket
{
    uint64_t key;
    EntryValue* value;
    Bucket* next;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct InlineHashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Bucket* endOfChain;
    Bucket inlineBuckets[256];
    Bucket* buckets;

    bool BSTScatterTableBase_GetAtImpl_BSFixedString_IBSTCreator_IProcedure(const uint64_t& key, EntryValue*& output) const;
};

bool InlineHashTable::BSTScatterTableBase_GetAtImpl_BSFixedString_IBSTCreator_IProcedure(const uint64_t& key, EntryValue*& output) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    Bucket* storage = buckets;
    Bucket* result = 0;
    if (storage)
    {
        const size_t index = static_cast<size_t>(capacity - 1) & hash;
        Bucket* entry = storage + index;
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != endOfChain);
        }
    }
    const bool found = result != 0;
    if (found)
        output = result->value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_IBSTCreator_IProcedure

// @f4 0x140011b30
namespace ns_BGSProcedureBase_GetCanSucceed {
// src: RTTI (BGSProcedureBase, virtual slot 21)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    bool GetCanSucceed();
};

// Base procedures answer true; procedure types that differ override it.
bool BGSProcedureBase::GetCanSucceed()
{
    return true;
}
}   // namespace ns_BGSProcedureBase_GetCanSucceed

// @f4 0x140011b40
namespace ns_BGSProcedureBase_GetCombatProcedure {
// Always false (a trivial override).
bool BGSProcedureBase_GetCombatProcedure()
{
    return false;
}
}   // namespace ns_BGSProcedureBase_GetCombatProcedure

// @f4 0x140011b50
namespace ns_BGSProcedureBase_GetContinueWhenDone {
// BGSProcedureBase vtable slot 23 (RTTI): always answers false.
bool BGSProcedureBase_GetContinueWhenDone()
{
    return false;
}
}   // namespace ns_BGSProcedureBase_GetContinueWhenDone

// @f4 0x140011b60
namespace ns_Actor_GetCurrentAIProcess {
// Object with a pointer member at offset 0x300.
struct Owner {
    uint8_t unk000[0x300];
    void* unk300;

    void* Actor_GetCurrentAIProcess();
};

// Returns the pointer stored at offset 0x300.
void* Owner::Actor_GetCurrentAIProcess()
{
    return unk300;
}
}   // namespace ns_Actor_GetCurrentAIProcess

// @f4 0x140011b70
namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSProcedureHeadtrack {
// Shared type-check object for bool package data.
extern uint8_t kPackageDataBoolTypeName_2[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataBool,1>, virtual function slot 2)
struct BGSPackageDataTypeCheckBool {
    virtual void* BGSPackageDataTypeCheck_GetDefaultTypeName_BGSProcedureHeadtrack();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckBool::BGSPackageDataTypeCheck_GetDefaultTypeName_BGSProcedureHeadtrack()
{
    return kPackageDataBoolTypeName_2;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSProcedureHeadtrack

// @f4 0x140011b80
namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSProcedureHeadtrack_2 {
// Shared type-check object for float package data.
extern uint8_t kPackageDataFloatTypeName_2[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataFloat,1>, virtual function slot 2)
struct BGSPackageDataTypeCheckFloat {
    virtual void* BGSPackageDataTypeCheck_GetDefaultTypeName_BGSProcedureHeadtrack_2();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckFloat::BGSPackageDataTypeCheck_GetDefaultTypeName_BGSProcedureHeadtrack_2()
{
    return kPackageDataFloatTypeName_2;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSProcedureHeadtrack_2

// @f4 0x140011b90
namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_GetDefaultTypeName {
// Shared type-check object for AI target reference package data.
extern uint8_t kPackageDataRef2TypeName_2[];

// src: RTTI (BGSPackageDataTypeCheck<IAITarget,BGSPackageDataRef>, virtual function slot 2)
struct BGSPackageDataTypeCheckTargetRef {
    virtual void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_GetDefaultTypeName();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckTargetRef::BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_GetDefaultTypeName()
{
    return kPackageDataRef2TypeName_2;
}
}   // namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_GetDefaultTypeName

// @f4 0x140011ba0
namespace ns_IProcedureTreeExecState_GetDialogueTopicSelection {
// IProcedureTreeExecState vtable slot 3 (RTTI): returns no object.
void* IProcedureTreeExecState_GetDialogueTopicSelection()
{
    return 0;
}
}   // namespace ns_IProcedureTreeExecState_GetDialogueTopicSelection

// @f4 0x140011bb0
namespace ns_BGSProcedureBase_GetEscortTargets {
// src: RTTI (BGSProcedureBase, virtual slot 14)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    uint32_t GetEscortTargets();
};

// Base procedures report zero here; procedure types with a value override it.
uint32_t BGSProcedureBase::GetEscortTargets()
{
    return 0;
}
}   // namespace ns_BGSProcedureBase_GetEscortTargets

// @f4 0x140011bc0
namespace ns_BSTFactoryManager_GetFactory_BGSProcedureHeadtrack {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry { uint64_t key; void* value; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x1800];
    Entry* entries;

    __forceinline Entry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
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
    Table table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue(Owner* table, const uint64_t& key)
{
    void* value = 0;
    Entry* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace ns_BSTFactoryManager_GetFactory_BGSProcedureHeadtrack

// @f4 0x140011c50
namespace ns_BGSProcedureBase_GetFlagOverrides {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* BGSProcedureBase_GetFlagOverrides(UnkObject* self) {
    return self->unk30;
}
}   // namespace ns_BGSProcedureBase_GetFlagOverrides

// @f4 0x140011c60
namespace ns_BGSProcedureBase_GetFollowTarget {
// Returns an invalid reference handle: this procedure has no target.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
extern uint32_t BSUntypedPointerHandle_21_5_hNull;           // the invalid handle value

// A reference handle (after CommonLibF4 BSPointerHandle.h); a default handle is the invalid one.
class ObjectRefHandle
{
public:
    ObjectRefHandle() : _handle(BSUntypedPointerHandle_21_5_hNull) {}
    ObjectRefHandle(const ObjectRefHandle& other) : _handle(other._handle) {}

    uint32_t _handle;
};

// src: RTTI (BGSProcedureBase)
class BGSProcedureBase
{
public:
    ObjectRefHandle GetFollowTarget() const;
};

ObjectRefHandle BGSProcedureBase::GetFollowTarget() const
{
    return ObjectRefHandle();
}
}   // namespace ns_BGSProcedureBase_GetFollowTarget

// @f4 0x140011c70
namespace ns_IProcedureTreeExecState_GetHoldPositionLocation {
// IProcedureTreeExecState vtable slot 4 (RTTI): returns no object.
void* IProcedureTreeExecState_GetHoldPositionLocation()
{
    return 0;
}
}   // namespace ns_IProcedureTreeExecState_GetHoldPositionLocation

// @f4 0x140011c80
namespace ns_BGSProcedureBase_GetMentalOnly {
// src: RTTI (BGSProcedureBase, virtual slot 32)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    bool GetMentalOnly();
};

// Base procedures answer false; procedure types that support this override it.
bool BGSProcedureBase::GetMentalOnly()
{
    return false;
}
}   // namespace ns_BGSProcedureBase_GetMentalOnly

// @f4 0x140011c90
namespace ns_BGSProcedureHeadtrack_GetMentalOnly {
// Always true (a trivial override).
bool BGSProcedureHeadtrack_GetMentalOnly()
{
    return true;
}
}   // namespace ns_BGSProcedureHeadtrack_GetMentalOnly

// @f4 0x140011ca0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSProcedureHeadtrack {
// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BGSProcedureHeadtrack(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSProcedureHeadtrack(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSProcedureHeadtrack

// @f4 0x140011d00
namespace ns_BGSProcedureTyped_GetParamRequired_BGSProcedureHeadtrack {
struct Record24 {
    uint8_t first;
    char pad[23];
};

extern Record24 kProcedureHeadtrackParamTypes_0_bRequired[];

uint8_t BGSProcedureTyped_GetParamRequired_BGSProcedureHeadtrack(uint32_t unused, uint32_t index) {
    return kProcedureHeadtrackParamTypes_0_bRequired[index].first;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_BGSProcedureHeadtrack

// @f4 0x140011d20
namespace ns_BGSProcedureBase_GetSandbox {
// Always false (a trivial override).
bool BGSProcedureBase_GetSandbox()
{
    return false;
}
}   // namespace ns_BGSProcedureBase_GetSandbox

// @f4 0x140011d30
namespace ns_BGSProcedureBase_GetSuccessCompletesPackage {
struct BGSProcedureBase_GetSuccessCompletesPackage_Object {
    uint8_t base[0x28];
    uint32_t flags;
};

// Returns the lowest flag bit of the object.
uint32_t BGSProcedureBase_GetSuccessCompletesPackage(BGSProcedureBase_GetSuccessCompletesPackage_Object* object)
{
    return object->flags & 1;
}
}   // namespace ns_BGSProcedureBase_GetSuccessCompletesPackage

// @f4 0x140011d40
namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSProcedureHeadtrack {
// Shared type-check object for bool package data.
extern uint8_t kPackageDataBoolTypeName_2[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataBool,1>, virtual function slot 1)
struct BGSPackageDataTypeCheckBool {
    virtual void* BGSPackageDataTypeCheck_GetTypeName_BGSProcedureHeadtrack();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckBool::BGSPackageDataTypeCheck_GetTypeName_BGSProcedureHeadtrack()
{
    return kPackageDataBoolTypeName_2;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSProcedureHeadtrack

// @f4 0x140011d50
namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSProcedureHeadtrack_2 {
// Shared type-check object for float package data.
extern uint8_t kPackageDataFloatTypeName_2[];

// src: RTTI (BGSPackageDataTypeCheck<BGSPackageDataFloat,1>, virtual function slot 1)
struct BGSPackageDataTypeCheckFloat {
    virtual void* BGSPackageDataTypeCheck_GetTypeName_BGSProcedureHeadtrack_2();
};

// Returns the shared type-check object.
void* BGSPackageDataTypeCheckFloat::BGSPackageDataTypeCheck_GetTypeName_BGSProcedureHeadtrack_2()
{
    return kPackageDataFloatTypeName_2;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSProcedureHeadtrack_2

// @f4 0x140011d60
namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_GetTypeName {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern unsigned char IAITarget_QTypeS_str[];
extern uint32_t IAITarget_QTypeS_local_static_guard;
extern unsigned char atexit_IAITarget_QTypeS_str[];

void BSFixedString_ctor_char(unsigned char* object, const char* name);
int atexit_atonexit(void* destructor);

unsigned char* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_GetTypeName()
{
    uint32_t state = IAITarget_QTypeS_local_static_guard;
    if ((state & 1) == 0)
    {
        IAITarget_QTypeS_local_static_guard = state | 1;
        BSFixedString_ctor_char(IAITarget_QTypeS_str, "Target");
        atexit_atonexit(atexit_IAITarget_QTypeS_str);
    }
    return IAITarget_QTypeS_str;
}
}   // namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_GetTypeName

// @f4 0x140011dc0
namespace ns_BGSProcedureBase_GetWarningToLeave {
class BGSProcedureBase;

bool BGSProcedureBase_GetWarningToLeave(const BGSProcedureBase*)
{
    return false;
}
}   // namespace ns_BGSProcedureBase_GetWarningToLeave

// @f4 0x140011dd0
namespace ns_BSTScatterTableKernel_HashToEntry_BGSProcedureHeadtrack {
struct Header {
    char pad[4];
    uint32_t count;
};

struct Entry {
    char data[24];
};

Entry* BSTScatterTableKernel_HashToEntry_BGSProcedureHeadtrack(Header* header, Entry* base, uint32_t mask) {
    uint32_t index = (header->count - 1) & mask;
    return &base[index];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSProcedureHeadtrack

// @f4 0x140011df0
namespace ns_BSTScatterTableKernel_HashToEntry_BGSProcedureHeadtrack_2 {
struct Header {
    char pad[4];
    uint32_t count;
};

struct Entry {
    char data[24];
};

Entry* BSTScatterTableKernel_HashToEntry_BGSProcedureHeadtrack_2(Header* header, Entry* base, uint32_t mask) {
    uint32_t index = (header->count - 1) & mask;
    return &base[index];
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSProcedureHeadtrack_2

// @f4 0x140011e10
namespace ns_BSTScatterTableKernel_HashToIndex_BGSProcedureHeadtrack {
// Hash table with a power-of-two bucket count.
struct HashTable {
    uint32_t unk00;
    uint32_t capacity;

    uint32_t BSTScatterTableKernel_HashToIndex_BGSProcedureHeadtrack(uint32_t hash);
};

// Maps a hash value to its bucket index (capacity is a power of two).
uint32_t HashTable::BSTScatterTableKernel_HashToIndex_BGSProcedureHeadtrack(uint32_t hash)
{
    return (capacity - 1) & hash;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BGSProcedureHeadtrack

// @f4 0x140011e20
namespace ns_BGSProcedureBase_InitActorAnimPose {
// Does nothing (an empty override or callback).
void BGSProcedureBase_InitActorAnimPose()
{
}
}   // namespace ns_BGSProcedureBase_InitActorAnimPose

// @f4 0x140011e30
namespace ns_BGSProcedureBase_InitActorLocation {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
};


void BGSProcedureBase_InitActorLocation(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s9();
    return;
}
}   // namespace ns_BGSProcedureBase_InitActorLocation

// @f4 0x140011e40
namespace ns_BGSProcedureBase_InitExecState {
// src: RTTI (BGSProcedureBase, virtual slot 9)
struct BGSProcedureBase {
    virtual ~BGSProcedureBase();

    void InitExecState();
};

// Empty override: base procedures have nothing to do here.
void BGSProcedureBase::InitExecState()
{
}
}   // namespace ns_BGSProcedureBase_InitExecState

// @f4 0x140011e50
namespace ns_IProcedure_InitExecState {
// Does nothing (an empty override or callback).
void IProcedure_InitExecState()
{
}
}   // namespace ns_IProcedure_InitExecState

// @f4 0x140011e60
namespace ns_IProcedureTreeExecState_InitLoadGame {
// Does nothing (an empty override or callback).
void IProcedureTreeExecState_InitLoadGame()
{
}
}   // namespace ns_IProcedureTreeExecState_InitLoadGame

// @f4 0x140011e70
namespace ns_BSTScatterTableKernel_InitializeTable_BGSProcedureHeadtrack {
struct Link
{
    void* ptr;
    uint64_t pad[2];
};

class C
{
public:
    void BSTScatterTableKernel_InitializeTable_BGSProcedureHeadtrack(void* items);
    uint32_t flags;
    uint32_t count;
};

void C::BSTScatterTableKernel_InitializeTable_BGSProcedureHeadtrack(void* items)
{
    if (!items)
        return;
    int n = count;
    if (!n)
        return;
    Link* p = (Link*)((uint8_t*)items + 16);
    while (n--)
    {
        p->ptr = nullptr;
        ++p;
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BGSProcedureHeadtrack

// @f4 0x140011e90
namespace ns_BGSProcedureBase_IsForceGreet {
// Always false (a trivial override).
bool BGSProcedureBase_IsForceGreet()
{
    return false;
}
}   // namespace ns_BGSProcedureBase_IsForceGreet

// @f4 0x140011ea0
namespace ns_IProcedure_Load {
// Does nothing (an empty override or callback).
void IProcedure_Load()
{
}
}   // namespace ns_IProcedure_Load

// @f4 0x140011eb0
namespace ns_IProcedureTreeExecState_LoadGame {
// Does nothing (an empty override or callback).
void IProcedureTreeExecState_LoadGame()
{
}
}   // namespace ns_IProcedureTreeExecState_LoadGame

// @f4 0x140011ec0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_IProcedure {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_IProcedure()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_IBSTCreator_IProcedure

// @f4 0x140011ed0
namespace ns_BSResource_EntryQueue_Push_BGSProcedureHeadtrack {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long millis);

// A node in the guarded link list; the slot that links the next node sits at +0x18.
struct LinkNode {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    LinkNode* next;         // +0x18
};

// The guarded list this function appends to (stand-in until include/ has it: Q5).
struct LinkQueue {
    BSSpinLock lock;        // +0x00 owningThread is the acquire/release word
    LinkNode* head;         // +0x08
    LinkNode** tail;        // +0x10 slot the next node is linked into
};

void BSResource_EntryQueue_Push_BGSProcedureHeadtrack(LinkQueue* queue, LinkNode* node)
{
    if (!node) return;

    unsigned long count = 0;
    while (_InterlockedCompareExchange((long*)&queue->lock.owningThread, 1, 0) != 0) {
        if (count < 10000) {
            ++count;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }

    _mm_mfence();
    *queue->tail = node;
    queue->tail = &node->next;
    _mm_mfence();

    _InterlockedExchange((long*)&queue->lock.owningThread, 0);
}
}   // namespace ns_BSResource_EntryQueue_Push_BGSProcedureHeadtrack

// @f4 0x140011fe0
namespace ns_BSTArrayHeapAllocator_QBuffer_BGSProcedureHeadtrack {
// Reads the primary link of the block.
void* BSTArrayHeapAllocator_QBuffer_BGSProcedureHeadtrack(void** block)
{
    return *block;
}
}   // namespace ns_BSTArrayHeapAllocator_QBuffer_BGSProcedureHeadtrack

// @f4 0x140011ff0
namespace ns_BGSPackageDataBasicTemplate_QData_BGSProcedureHeadtrack {
// BGSPackageDataBasicTemplate_QData_BGSProcedureHeadtrack: float getter at offset 0x10.
// src: reasoned â€” movss getter shape.
struct Self {
    void* f00; void* f08;
    float value;
};
float BGSPackageDataBasicTemplate_QData_BGSProcedureHeadtrack(Self* self) { return self->value; }
}   // namespace ns_BGSPackageDataBasicTemplate_QData_BGSProcedureHeadtrack

// @f4 0x140012000
namespace ns_BGSPackageDataBool_QData {
struct Flags
{
	char pad00[0x8];
	unsigned int uiFlags;
};

unsigned int BGSPackageDataBool_QData(const Flags* apThis)
{
	return static_cast<unsigned int>((static_cast<unsigned __int64>(apThis->uiFlags) >> 1) & 0x1);
}
}   // namespace ns_BGSPackageDataBool_QData

// @f4 0x140012010
namespace ns_BGSProcessContext_QExecState {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSProcessContext_QExecState(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BGSProcessContext_QExecState

// @f4 0x140012020
namespace ns_BGSProcedureTyped_QExpectedParamName_BGSProcedureHeadtrack {
extern "C" void* kProcedureHeadtrackParamTypes_2[];

class TableAccess
{
public:
    void* BGSProcedureTyped_QExpectedParamName_BGSProcedureHeadtrack(uint32_t index);
};

void* TableAccess::BGSProcedureTyped_QExpectedParamName_BGSProcedureHeadtrack(uint32_t index)
{
    return kProcedureHeadtrackParamTypes_2[(uint64_t)index * 3];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_BGSProcedureHeadtrack

// @f4 0x140012040
namespace ns_BGSProcedureTyped_QExpectedParamType_BGSProcedureHeadtrack {
extern "C" void* kProcedureHeadtrackParamTypes_0_pTypeCheck[];

class TableAccess
{
public:
    void* BGSProcedureTyped_QExpectedParamType_BGSProcedureHeadtrack(uint32_t index);
};

void* TableAccess::BGSProcedureTyped_QExpectedParamType_BGSProcedureHeadtrack(uint32_t index)
{
    return kProcedureHeadtrackParamTypes_0_pTypeCheck[(uint64_t)index * 3];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_BGSProcedureHeadtrack

// @f4 0x140012060
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_BGSProcedureHeadtrack {
struct VTable
{
    void* reserved;
    void (*call)(void* self, uint32_t index);
};

struct Entry
{
    VTable* vtable;
};

extern "C" Entry* kProcedureHeadtrackParamTypes_0_pTypeCheck[];

class Dispatcher
{
public:
    void BGSProcedureTyped_QExpectedParamTypeName_BGSProcedureHeadtrack(uint32_t index);
};

void Dispatcher::BGSProcedureTyped_QExpectedParamTypeName_BGSProcedureHeadtrack(uint32_t index)
{
    Entry* e = kProcedureHeadtrackParamTypes_0_pTypeCheck[(uint64_t)index * 3];
    e->vtable->call(e, index);
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_BGSProcedureHeadtrack

// @f4 0x140012080
namespace ns_BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack {
// src: PC_PDB_2019 0x140012080
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IProcedure>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class IProcedure;
class BSFixedString { const char* m_data; };

// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_2;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_2), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedure>, 256, BSTSingletonImplicit> ProcedureFactory;

extern unsigned int BSTSingletonImplicit_initBarrier_2;
extern uint32_t BSTSingletonImplicit_local_static_guard_2;
extern ProcedureFactory BSTSingletonImplicit_instance_2;
void atexit_BSTSingletonImplicit_instance_BGSProcedureHeadtrack();

template <>
ProcedureFactory& BSTSingletonImplicit<ProcedureFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_2;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_2, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_2;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_2 & 1))
    {
        BSTSingletonImplicit_local_static_guard_2 |= 1;
        new (&BSTSingletonImplicit_instance_2) ProcedureFactory;
        atexit(atexit_BSTSingletonImplicit_instance_BGSProcedureHeadtrack);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_2 = 2;
    }
    return BSTSingletonImplicit_instance_2;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack

// @f4 0x140012160
namespace ns_BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_QInstanceS {
extern "C" {
    extern int BGSPackageDataTypeCheck_local_static_guard_2;
    extern void* BGSPackageDataTypeCheck_Instance;
    extern char atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack;
    extern char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
    void atexit_atonexit(void*);
}

void* BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_QInstanceS()
{
    int g = BGSPackageDataTypeCheck_local_static_guard_2;
    if ((g & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_2 = g | 1;
        void* atexit_arg = &atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack;
        BGSPackageDataTypeCheck_Instance = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_arg);
    }
    return &BGSPackageDataTypeCheck_Instance;
}
}   // namespace ns_BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_QInstanceS

// @f4 0x1400121a0
namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSProcedureHeadtrack {
extern "C" {
    extern int BGSPackageDataTypeCheck_local_static_guard_3;
    extern void* BGSPackageDataTypeCheck_Instance_2;
    extern char atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_2;
    extern char BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
    void atexit_atonexit(void*);
}

void* BGSPackageDataTypeCheck_QInstanceS_BGSProcedureHeadtrack()
{
    int g = BGSPackageDataTypeCheck_local_static_guard_3;
    if ((g & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_3 = g | 1;
        void* atexit_arg = &atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_2;
        BGSPackageDataTypeCheck_Instance_2 = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_arg);
    }
    return &BGSPackageDataTypeCheck_Instance_2;
}
}   // namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSProcedureHeadtrack

// @f4 0x1400121e0
namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS {
extern "C" {
    extern int BGSPackageDataTypeCheck_local_static_guard;
    extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    extern char atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_3;
    extern char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
    void atexit_atonexit(void*);
}

void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS()
{
    int g = BGSPackageDataTypeCheck_local_static_guard;
    if ((g & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard = g | 1;
        void* atexit_arg = &atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_3;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_arg);
    }
    return &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
}
}   // namespace ns_BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS

// @f4 0x1400122b0
namespace ns_AITimer_QTimer {
// Same code as 0x14007b910 (matched). Original name unknown.

extern float AITimer_fTimer;

float AITimer_QTimer()
{
    return AITimer_fTimer;
}
}   // namespace ns_AITimer_QTimer

// @f4 0x1400122d0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHeadtrackParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_2;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureHeadtrackParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureHeadtrackParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_2;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHeadtrackParamTypes_QType

// @f4 0x1400122e0
namespace ns_BGSTypedItem_QType_BGSProcedureHeadtrack {
struct StaticTypeIdentity;
extern const StaticTypeIdentity BGSTypedItem_TypeName_7;

class BGSProcedureHeadtrackExecState;
class IProcedureTreeExecState;

template <class Item, class Base>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureHeadtrackExecState, IProcedureTreeExecState> {
public:
    virtual const void* QType() const;
};

const void* BGSTypedItem<BGSProcedureHeadtrackExecState, IProcedureTreeExecState>::QType() const
{
    return &BGSTypedItem_TypeName_7;
}
}   // namespace ns_BGSTypedItem_QType_BGSProcedureHeadtrack

// @f4 0x1400122f0
namespace ns_BGSPackageDataBasicTemplate_QTypeS_BGSProcedureHeadtrack {
// Global object whose address this accessor hands out.
extern uint8_t kPackageDataFloatTypeName_2[];

// Returns the address of the global object.
void* BGSPackageDataBasicTemplate_QTypeS_BGSProcedureHeadtrack()
{
    return kPackageDataFloatTypeName_2;
}
}   // namespace ns_BGSPackageDataBasicTemplate_QTypeS_BGSProcedureHeadtrack

// @f4 0x140012300
namespace ns_BGSPackageDataPointerTemplate_QTypeS_BGSProcedureHeadtrack {
// Global object whose address this accessor hands out.
extern uint8_t kPackageDataRef2TypeName_2[];

// Returns the address of the global object.
void* BGSPackageDataPointerTemplate_QTypeS_BGSProcedureHeadtrack()
{
    return kPackageDataRef2TypeName_2;
}
}   // namespace ns_BGSPackageDataPointerTemplate_QTypeS_BGSProcedureHeadtrack

// @f4 0x140012310
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHeadtrackParamTypes_QTypeS {
// Global object whose address this accessor hands out.
extern uint8_t BGSProcedureTyped_ProcedureTypeName_2[];

// Returns the address of the global object.
void* BGSProcedureTyped_BGSProcedureBase_kProcedureHeadtrackParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_2;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureHeadtrackParamTypes_QTypeS

// @f4 0x140012320
namespace ns_BGSPackageDataBool_QTypeS {
// Global object whose address this accessor hands out.
extern uint8_t kPackageDataBoolTypeName_2[];

// Returns the address of the global object.
void* BGSPackageDataBool_QTypeS()
{
    return kPackageDataBoolTypeName_2;
}
}   // namespace ns_BGSPackageDataBool_QTypeS

// @f4 0x140012330
namespace ns_IAITarget_QTypeS {
extern int IAITarget_QTypeS_local_static_guard;
extern unsigned char IAITarget_QTypeS_str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_IAITarget_QTypeS_str();

void* IAITarget_QTypeS()
{
    if ((IAITarget_QTypeS_local_static_guard & 1) == 0)
    {
        IAITarget_QTypeS_local_static_guard = IAITarget_QTypeS_local_static_guard | 1;
        BSFixedString_ctor_char(IAITarget_QTypeS_str, "Target");
        atexit_atonexit(atexit_IAITarget_QTypeS_str);
    }
    return IAITarget_QTypeS_str;
}
}   // namespace ns_IAITarget_QTypeS

// @f4 0x1400123d0
namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Reallocate {
class PinnedArrayAllocator;
void BSScrapArrayAllocator_Reallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Reallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Reallocate()
{
    BSScrapArrayAllocator_Reallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSScrapArrayAllocator_Reallocate

// @f4 0x1400123e0
namespace ns_BSTFactoryManager_RegisterFactory_BSFixedString_IBSTCreator_IProcedure {
void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(uint64_t* next, uint64_t value, uint64_t* count);

bool BSTFactoryManager_RegisterFactory_BSFixedString_IBSTCreator_IProcedure(uint64_t* object, uint64_t source, uint64_t count)
{
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(object + 1, source, &count);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_BSFixedString_IBSTCreator_IProcedure

// @f4 0x140012400
namespace ns_BSTScatterTableBase_Rehash_BGSProcedureHeadtrack {
// src: PC_PDB_2019 0x140012400

class BSFixedString
{
public:
    const char* data;  // +0x00
};

class IProcedure;

template <class T>
struct IBSTCreator
{
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                     // +0x00
    Value value;                 // +0x08
    BSTScatterTableEntry* next;  // +0x10
};

template <class Key, class Value, unsigned int N, template <class> class HashPolicy>
struct BSTStaticHashMapBase
{
    template <class Entry>
    struct Allocator
    {
    };
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel
{
    typedef typename Traits::entry_type entry_type;

    bool SetAt(entry_type* apTable, unsigned int aHashValue, entry_type* apEntry);

    unsigned int m_uiUnk00;       // +0x0000
    unsigned int m_uiCapacity;    // +0x0004
    unsigned int m_uiUnk08;       // +0x0008
    unsigned int m_uiUnk0C;       // +0x000C
    entry_type* m_pSentinel;      // +0x0010
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits>
{
    typedef typename Traits::entry_type entry_type;

private:
    void Rehash();

public:
    entry_type m_pInlineTable[256];  // +0x0018
    entry_type* m_pTable;            // +0x1818
};

typedef BSTStaticHashMapBase<BSFixedString, const IBSTCreator<IProcedure>*, 256,
                             BSTScatterTableDefaultHashPolicy>
    ProcedureStorage;

typedef ProcedureStorage::Allocator<BSTScatterTableEntry<BSFixedString, const IBSTCreator<IProcedure>*,
                                                         BSTScatterTableDefaultKVStorage> >
    ProcedureAllocator;

typedef BSTScatterTableTraits<BSFixedString, const IBSTCreator<IProcedure>*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>, ProcedureAllocator, 256>
    ProcedureTraits;

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aResult, unsigned __int64 aValue, unsigned int aSeed);
}

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    unsigned int oldCapacity = m_uiCapacity;
    entry_type* pOldTable = m_pTable;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 256;
    entry_type* pNewTable = m_pInlineTable;
    m_uiCapacity = newCapacity;
    m_uiUnk08 = newCapacity;
    m_pTable = pNewTable;
    m_uiUnk0C = newCapacity;

    if (pNewTable != nullptr)
    {
        entry_type* pEntry = pNewTable;
        while (newCapacity--)
            (pEntry++)->next = nullptr;
    }

    if (pOldTable != nullptr && oldCapacity != 0)
    {
        do
        {
            --oldCapacity;
            if (pOldTable->next != nullptr)
            {
                unsigned int hash;
                BSCRC32::GenerateCRC(hash, (unsigned __int64)pOldTable->key.data, 0);
                this->SetAt(m_pTable, hash, pOldTable);
            }
            ++pOldTable;
        } while (oldCapacity != 0);
    }
}

template void BSTScatterTableBase<ProcedureTraits>::Rehash();
}   // namespace ns_BSTScatterTableBase_Rehash_BGSProcedureHeadtrack

// @f4 0x1400124f0
namespace ns_BSResource_EntryDBBase_ReleaseEntry_BGSProcedureHeadtrack {
extern "C" {
extern char BSResource_REntryCache_deadbeef_5;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
bool __fastcall LipSynchAnimDB_DBTraits_IsReleasable(void* entry, void* data);
void __fastcall LipSynchAnimDB_DBTraits_Destroy(void* data);
void __fastcall BSResource_EntryBase_dtor(void* entry);
void __fastcall MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void __fastcall MemoryManager_Deallocate(void* mgr, void* ptr, bool aligned);
void __fastcall BSResource_EntryQueue_Push_BGSProcedureHeadtrack(void* queue, void* entry);
}

namespace BSResource {

struct VolInt {
    volatile long v;
    explicit VolInt(long x) : v(x) {}
};

struct Entry {
    uint32_t uiHash;
    uint32_t pad04[2];
    VolInt uiState;
    uint8_t pad10[0x10];
    uint8_t kData[8];
};

struct Queue {
    uint8_t pad00[0x18];
};

struct EntryDBBase {
    uint8_t pad00[0x80];
    VolInt kLock;
    uint32_t pad84;
    Entry** ppTable;
    uint32_t uiCapacity;
    uint32_t uiTombstones;
    uint32_t uiCount;
    uint8_t pad9c[0x2564];
    Queue aQueues[0x2];

    void ReleaseEntry(Entry* apEntry, uint32_t auiSlot);
};

// Releases a resource cache entry or defers it to a release queue if locked.
// src: PC_PDB_2019 0x1400124f0
void EntryDBBase::ReleaseEntry(Entry* apEntry, uint32_t auiSlot) {
    VolInt desired((long)0x80000000);
    VolInt expected(0);
    uint32_t res = 1;
    if (_InterlockedCompareExchange(&kLock.v, desired.v, expected.v) == 0) {
        _mm_mfence();
        res = 2;
        if (LipSynchAnimDB_DBTraits_IsReleasable(apEntry, apEntry->kData)) {
            VolInt des2((long)0x70000000);
            VolInt exp2((long)0x40000000);
            if (_InterlockedCompareExchange(&apEntry->uiState.v, des2.v, exp2.v) == 0x40000000) {
                uint32_t cap = uiCapacity;
                uint32_t mask = cap - 1;
                uint32_t idx = apEntry->uiHash & mask;
                Entry** table = ppTable;
                res = 3;
                uint32_t rem = cap;
                do {
                    Entry* cur = table[idx];
                    if (cur == apEntry) {
                        table[idx] = reinterpret_cast<Entry*>(&BSResource_REntryCache_deadbeef_5);
                        ++uiTombstones;
                        --uiCount;
                        res = 0;
                        break;
                    }
                    if (cur == 0) {
                        rem = 1;
                    } else {
                        idx = (idx * 5 + 1) & mask;
                    }
                } while (--rem != 0);
            }
        }
        _mm_mfence();
        VolInt zero(0);
        _InterlockedExchange(&kLock.v, zero.v);
    }

    if (res == 0 || res == 3) {
        LipSynchAnimDB_DBTraits_Destroy(apEntry->kData);
        if (apEntry) {
            BSResource_EntryBase_dtor(apEntry);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apEntry, false);
        }
    } else {
        BSResource_EntryQueue_Push_BGSProcedureHeadtrack(&aQueues[(auiSlot - 1) & 0x1], apEntry);
    }
}

} // namespace BSResource
}   // namespace ns_BSResource_EntryDBBase_ReleaseEntry_BGSProcedureHeadtrack

// @f4 0x1400126a0
namespace ns_IProcedure_Save {
// Does nothing (an empty override or callback).
void IProcedure_Save()
{
}
}   // namespace ns_IProcedure_Save

// @f4 0x1400126b0
namespace ns_IProcedureTreeExecState_SaveGame {
// Does nothing (an empty override or callback).
void IProcedureTreeExecState_SaveGame()
{
}
}   // namespace ns_IProcedureTreeExecState_SaveGame

// @f4 0x1400126c0
namespace ns_BSTHashMapBase_SetAt_BSFixedString_IBSTCreator_IProcedure {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(void*);

void BSTHashMapBase_SetAt_BSFixedString_IBSTCreator_IProcedure(Object* apArg1)
{
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_SetAt_BSFixedString_IBSTCreator_IProcedure

// @f4 0x1400126d0
namespace ns_BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack_2 {
class BSTScatterTable {
public:
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    bool BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BGSProcedureHeadtrack(BSTScatterTable* table, BSTScatterTable::Entry* entries);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_BGSProcedureHeadtrack(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack_2

// @f4 0x140012820
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure {
class Table
{
public:
    void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(void** const* key, void* value);
    bool BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack(void* buckets, uint32_t hash, void** const* key, void* value, bool* existed);
    void BSTScatterTableBase_Rehash_BGSProcedureHeadtrack();

    char pad00[0x1818];
    void* buckets;              // 0x1818
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);

void Table::BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(void** const* key, void* value)
{
    bool existed;
    uint32_t hashValue;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hashValue, *key, 0);
    uint32_t hash = hashValue;
    while (!BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack(buckets, hash, key, value, &existed))
        BSTScatterTableBase_Rehash_BGSProcedureHeadtrack();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure

// @f4 0x140012920
namespace ns_BGSProcedureBase_SetSuccessCompletesPackage {
void BGSProcedureBase_SetSuccessCompletesPackage(void* procedure, bool enabled)
{
    char* record = static_cast<char*>(procedure);
    uint32_t& flags = *reinterpret_cast<uint32_t*>(record + 0x28);
    if (enabled)
        flags |= 1;
    else
        flags &= ~1u;
}
}   // namespace ns_BGSProcedureBase_SetSuccessCompletesPackage

// @f4 0x140012930
namespace ns_BSTScatterTableKernel_SetTableCounters_BGSProcedureHeadtrack {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void BSTScatterTableKernel_SetTableCounters_BGSProcedureHeadtrack(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace ns_BSTScatterTableKernel_SetTableCounters_BGSProcedureHeadtrack

// @f4 0x140012940
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_IBSTCreator_IProcedure {
// Copies the given 64-bit value into the second 8-byte slot of the object.
void BSTScatterTableDefaultKVStorage_SetValue_IBSTCreator_IProcedure(uint64_t* object, const uint64_t* newValue)
{
    object[1] = *newValue;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_IBSTCreator_IProcedure

// @f4 0x140012950
namespace ns_BSTScatterTableEntry_SetValue_IBSTCreator_IProcedure {
// Copies the given 64-bit value into the second 8-byte slot of the object.
void BSTScatterTableEntry_SetValue_IBSTCreator_IProcedure(uint64_t* object, const uint64_t* newValue)
{
    object[1] = *newValue;
}
}   // namespace ns_BSTScatterTableEntry_SetValue_IBSTCreator_IProcedure

// @f4 0x140012960
namespace ns_DirectX_XMVectorSubtract {
__m128 DirectX_XMVectorSubtract(const __m128* left, const __m128* right)
{
    return _mm_sub_ps(*left, *right);
}
}   // namespace ns_DirectX_XMVectorSubtract
