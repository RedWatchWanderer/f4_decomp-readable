// Functions of bspathfinding/MovementMessageWarpToMultiple in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include <cstdint>
#include <stddef.h>
#include "NiPoint3.h"

// @f4 0x142535d60
namespace ns_MovementMessageWarpToMultiple_ctor {
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);

class MovementMessageWarpToLocation;

template <class T, class Allocator>
class BSTArray {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}
    uint32_t refCount;
};

class MovementMessage : public BSIntrusiveRefCounted {
public:
    virtual ~MovementMessage();
};

class MovementMessageWarpToMultiple : public MovementMessage {
public:
    MovementMessageWarpToMultiple();
    ~MovementMessageWarpToMultiple();

private:
    BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator> LocationsA;
};

// src: PC_PDB_2019 0x142535d60
MovementMessageWarpToMultiple::MovementMessageWarpToMultiple() {}
}   // namespace ns_MovementMessageWarpToMultiple_ctor

// @f4 0x142535db0
namespace ns_MovementMessageWarpToMultiple_dtor {
struct Member10
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x8];
	Member10 k10;
};
extern void* MovementMessageWarpToMultiple_vftable[];
void BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_dtor(void* apThis);
void MovementMessage_dtor(Object* apThis);

void MovementMessageWarpToMultiple_dtor(Object* apThis)
{
	apThis->pVtable = MovementMessageWarpToMultiple_vftable;
	BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_dtor(&apThis->k10);
	MovementMessage_dtor(apThis);
}
}   // namespace ns_MovementMessageWarpToMultiple_dtor

// @f4 0x142535de0
namespace ns_MovementMessageWarpToMultiple_GetType {
extern int icrc_MovementMessageWarpToMultiple;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageWarpToMultiple_GetType()
{
    if (icrc_MovementMessageWarpToMultiple == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageWarpToMultiple, "MovementMessageWarpToMultiple", 0, 0);
    }
    return icrc_MovementMessageWarpToMultiple;
}
}   // namespace ns_MovementMessageWarpToMultiple_GetType

// @f4 0x142535e20
namespace ns_MovementMessageWarpToMultiple_GetClassType {
extern int icrc_MovementMessageWarpToMultiple;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageWarpToMultiple_GetClassType()
{
    if (icrc_MovementMessageWarpToMultiple == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageWarpToMultiple, "MovementMessageWarpToMultiple", 0, 0);
    }
    return icrc_MovementMessageWarpToMultiple;
}
}   // namespace ns_MovementMessageWarpToMultiple_GetClassType

// @f4 0x142535e70
namespace ns_MovementMessageWarpToMultiple_Write {
// src: RTTI (MovementMessageWarpToMultiple, virtual slot 3) and a reasoned name: writes the number of warp targets to
// the stream, then lets each 0x50-byte target write itself through the same slot.

class MessageStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void WriteCount(uint32_t count);
};

class WarpTarget
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Write(MessageStream& stream);

    char unk08[0x50 - 0x08];
};

// src: RTTI (MovementMessage)
class MovementMessage
{
public:
    virtual ~MovementMessage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Write(MessageStream& stream);

    void* unk08;   // 08
};

// src: RTTI (MovementMessageWarpToMultiple)
class MovementMessageWarpToMultiple : public MovementMessage
{
public:
    void Write(MessageStream& stream);

    BSTArrayHeapAllocator targets;   // 10: WarpTarget block
    BSTArrayBase targetCount;        // 20
};

void MovementMessageWarpToMultiple::Write(MessageStream& stream)
{
    uint32_t count = targetCount.size;
    stream.WriteCount(count);
    for (uint32_t i = 0; i < count; ++i) {
        WarpTarget& target = ((WarpTarget*)targets.data)[i];
        target.Write(stream);
    }
}
}   // namespace ns_MovementMessageWarpToMultiple_Write

// @f4 0x142535ee0
namespace ns_MovementMessageWarpToMultiple_Read {
struct Obj {
    char m_pad_0[0x10];
    char m_arr[1];
};

extern "C" void BSPathingStream_Trait_Read_MovementMessageWarpToLocation(unsigned __int64, void*);
void MovementMessageWarpToMultiple_Read(Obj* self, unsigned __int64 a) { BSPathingStream_Trait_Read_MovementMessageWarpToLocation(a, self->m_arr); }
}   // namespace ns_MovementMessageWarpToMultiple_Read

// @f4 0x142535f00
namespace ns_MovementMessageWarpToMultiple_FixupNumericID {
class MovementMessageWarpToMultiple;

void MovementMessageWarpToMultiple_FixupNumericID(MovementMessageWarpToMultiple*)
{
}
}   // namespace ns_MovementMessageWarpToMultiple_FixupNumericID

// @f4 0x142535f10
namespace ns_BSTArray_Add_MovementMessageWarpToLocation {
extern void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t __fastcall BSTArrayBase_AddUninitialized(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall MovementMessageWarpToLocation_ctor_BSPathingLocation(void* a1, void* a2, void* a3);

struct Functor {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall BSTArray_Add_MovementMessageWarpToLocation(void* pThis, void* a2, void* a3) {
    Functor functor;
    functor.m_o0 = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.m_o8 = pThis;
    uint32_t idx = BSTArrayBase_AddUninitialized(static_cast<uint8_t*>(pThis) + 0x10, &functor, *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pThis) + 8), 0x50);
    functor.m_o0 = &BSTArrayBase_IAllocatorFunctor_vftable;
    if (idx != static_cast<uint32_t>(-1)) {
        uint8_t* elem = *reinterpret_cast<uint8_t**>(pThis) + static_cast<uint64_t>(idx) * 0x50;
        if (elem) {
            MovementMessageWarpToLocation_ctor_BSPathingLocation(elem, a2, a3);
        }
    }
    return idx;
}
}   // namespace ns_BSTArray_Add_MovementMessageWarpToLocation

// @f4 0x142535fa0
namespace ns_BSTArray_ConstructItems_MovementMessageWarpToLocation {
void MovementMessageWarpToLocation_ctor_BSPathingLocation(void* entry, void* arg1, void* arg2);

struct Entry50
{
    uint8_t unk00[0x50];
};

struct Owner50
{
    Entry50* entries;
};

void BSTArray_ConstructItems_MovementMessageWarpToLocation(Owner50* owner, uint32_t index, uint32_t count, void* arg1, void* arg2)
{
    Entry50* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry)
            MovementMessageWarpToLocation_ctor_BSPathingLocation(entry, arg1, arg2);
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructItems_MovementMessageWarpToLocation

// @f4 0x142536020
namespace ns_BSPathingStreamWrite_Write_MovementMessageWarpToLocation {
// src: PDB 1.10.155  BSPathingStreamWrite_vtbl (first five slots)
struct BSPathingStreamWrite {
    virtual void DoWrite(const void* value) = 0;
    virtual void DoWrite_2(float value) = 0;
    virtual void DoWrite_3(uint64_t value) = 0;
    virtual void DoWrite_4(int64_t value) = 0;
    virtual void DoWrite_5(uint32_t count) = 0;
};

// src: PDB 1.10.155  MovementMessageWarpToLocation_vtbl (first four slots)
struct MovementMessageWarpToLocation {
    virtual void Destroy() = 0;
    virtual uint32_t GetMessageType() = 0;
    virtual uint32_t GetType() = 0;
    virtual void Write(BSPathingStreamWrite* stream) = 0;
};

struct MovementMessageWarpToLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// BSPathingStreamWrite::Write<BSTArray<MovementMessageWarpToLocation,BSTArrayHeapAllocator> >
// src: PDB 1.10.155
char BSPathingStreamWrite_Write_MovementMessageWarpToLocation(BSPathingStreamWrite* self, const MovementMessageWarpToLocationArray* arVal) {
    uint64_t iSize = arVal->size;
    self->DoWrite_5((uint32_t)iSize);
    if ((uint32_t)iSize != 0) {
        uint64_t offset = 0;
        do {
            MovementMessageWarpToLocation* elem =
                (MovementMessageWarpToLocation*)((char*)arVal->data + offset);
            elem->Write(self);
            offset += 80;
            --iSize;
        } while (iSize != 0);
    }
    return 1;
}
}   // namespace ns_BSPathingStreamWrite_Write_MovementMessageWarpToLocation

// @f4 0x142536080
namespace ns_AutoRegisterCreator_ctor_MovementMessageWarpToMultiple {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_MovementMessageWarpToMultiple[];
extern const void* const AutoRegisterCreator_vftable_MovementMessageWarpToMultiple[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_MovementMessage();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct LocalAutoRegisterCreator {
    const void* const* vftable;

    LocalAutoRegisterCreator* AutoRegisterCreator_ctor_MovementMessageWarpToMultiple(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
LocalAutoRegisterCreator* LocalAutoRegisterCreator::AutoRegisterCreator_ctor_MovementMessageWarpToMultiple(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_MovementMessageWarpToMultiple;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(BSTSingletonImplicit_QInstance_MovementMessage()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_MovementMessageWarpToMultiple;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementMessageWarpToMultiple

// @f4 0x1425360d0
namespace ns_AutoRegisterFactory_ctor_MovementMessageWarpToMultiple {
// vtable of AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>,
// BSTSmartPointerPathingFactoryManager<MovementMessage, 64>>
extern const void* const AutoRegisterFactory_vftable_MovementMessageWarpToMultiple;

class BSFixedString;

void* BSTSingletonImplicit_QInstance_MovementMessage();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(void* creators, const BSFixedString* name, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>, ...> (constructor):
// registers the creator under its name with the pathing factory manager.
const void** AutoRegisterFactory_MovementMessageWarpToMultiple(const void** creator, const BSFixedString* name)
{
    *creator = &AutoRegisterFactory_vftable_MovementMessageWarpToMultiple;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(static_cast<char*>(BSTSingletonImplicit_QInstance_MovementMessage()) + 8, name, &self);
    return creator;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementMessageWarpToMultiple

// @f4 0x142536120
namespace ns_AutoRegisterPathing_ctor_MovementMessageWarpToMultiple {
extern const uint8_t AutoRegisterFactory_vftable_MovementMessageWarpToMultiple;
extern const uint8_t AutoRegisterPathing_vftable_MovementMessageWarpToMultiple;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance_MovementMessage();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_MovementMessage(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterPathing_ctor_MovementMessageWarpToMultiple(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &AutoRegisterFactory_vftable_MovementMessageWarpToMultiple;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_MovementMessage()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_MovementMessage(manager);
    }
    factory->vtable = &AutoRegisterPathing_vftable_MovementMessageWarpToMultiple;
    return factory;
}
}   // namespace ns_AutoRegisterPathing_ctor_MovementMessageWarpToMultiple

// @f4 0x1425361e0
namespace ns_BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_ctor

// @f4 0x142536240
namespace ns_BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_dtor {
class Element
{
public:
    virtual ~Element();

    char data[0x48];
};

struct Array
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase destructor (see BSTArray.h)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator destructor (see BSTArray.h)

void BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_dtor(Array* array)
{
    Element* data = (Element*)array->allocator.data;
    if (data)
    {
        uint32_t count = array->base.size;
        if (count)
        {
            Element* p = data;
            for (uint64_t n = count; n; --n)
            {
                p->~Element();
                ++p;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_dtor

// @f4 0x1425362d0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageWarpToMultiple {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementMessageWarpToMultiple(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterCreator_scalar_deleting_dtor_MovementMessageWarpToMultiple(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageWarpToMultiple

// @f4 0x142536320
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageWarpToMultiple {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementMessageWarpToMultiple(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterFactory_scalar_deleting_dtor_MovementMessageWarpToMultiple(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageWarpToMultiple

// @f4 0x142536370
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageWarpToMultiple {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementMessage;

// src: RTTI (IBSTCreator<MovementMessage>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterPathing_scalar_deleting_dtor_MovementMessageWarpToMultiple(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterPathing_scalar_deleting_dtor_MovementMessageWarpToMultiple(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageWarpToMultiple

// @f4 0x1425363c0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessageWarpToMultiple {
class MovementMessage;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementMessageWarpToMultiple, MovementMessage>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementMessage>* BSTDerivedCreator_MovementMessageWarpToMultiple_MovementMessage_ScalarDeletingDestructor(IBSTCreator<MovementMessage>* object, uint32_t flags)
{
    object->IBSTCreator<MovementMessage>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessageWarpToMultiple

// @f4 0x142536410
namespace ns_MovementMessageWarpToMultiple_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MovementMessageWarpToMultiple_vftable[];
void BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_dtor(void* ptr);
void MovementMessage_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* MovementMessageWarpToMultiple_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = MovementMessageWarpToMultiple_vftable;
    BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_dtor(reinterpret_cast<uint8_t*>(self) + 16);
    MovementMessage_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_MovementMessageWarpToMultiple_scalar_deleting_dtor

// @f4 0x142536480
namespace ns_BSTArray_AddUninitialized_MovementMessageWarpToLocation {
struct MovementMessageWarpToLocation;  // MovementMessageWarpToLocation

// BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>
struct MovementMessageWarpToLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t MovementMessageWarpToLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 80  /* sizeof(MovementMessageWarpToLocation) */);
}
}   // namespace ns_BSTArray_AddUninitialized_MovementMessageWarpToLocation

// @f4 0x1425364c0
namespace ns_BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_Clear {
// Clears an array of 0x50-byte polymorphic elements: destroys each element in place and, when asked to, frees the
// array's block.

class ArrayElement50
{
public:
	virtual ~ArrayElement50();

	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
};

struct ElementArray50
{
	void BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_Clear(bool a_freeMemory);

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

void ElementArray50::BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_Clear(bool a_freeMemory)
{
	ArrayElement50* element = static_cast<ArrayElement50*>(allocator.data);
	if (!element)
		return;
	uint32_t count = base.size;
	for (uint32_t i = 0; i < count; ++i) {
		element->~ArrayElement50();
		++element;
	}
	if (a_freeMemory)
		allocator.Deallocate();
	base.size = 0;
}
}   // namespace ns_BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_Clear

// @f4 0x142536530
namespace ns_BSTArray_ConstructDefaultItems_MovementMessageWarpToLocation {
// MovementMessageWarpToLocation (80 bytes)
struct MovementMessageWarpToLocation {
    // MovementMessageWarpToLocation::MovementMessageWarpToLocation  // src: modding community (Buffout 4 PDB)
    void MovementMessageWarpToLocation_ctor();

    uint8_t bytes[80];
};

// BSTArray<MovementMessageWarpToLocation, BSTArrayHeapAllocator>
struct MovementMessageWarpToLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void MovementMessageWarpToLocationArray::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    MovementMessageWarpToLocation* item = &static_cast<MovementMessageWarpToLocation*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->MovementMessageWarpToLocation_ctor();
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_MovementMessageWarpToLocation

// @f4 0x142536600
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_MovementMessageWarpToMultiple_MovementMessage_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void BSTDerivedCreator_MovementMessageWarpToMultiple_MovementMessage_Destroy(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_MovementMessageWarpToMultiple_MovementMessage_Destroy
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142536620
namespace ns_BSTArray_DestructItems_MovementMessageWarpToLocation {
struct Element
{
    virtual void unk00(int flags);

    uint8_t unk08[0x48];
};

struct ElementArray
{
    Element* elements;
};

void BSTArray_DestructItems_MovementMessageWarpToLocation(ElementArray* array, uint32_t start, uint32_t count)
{
    Element* element = &array->elements[start];
    for (uint32_t i = 0; i < count; ++i)
    {
        element->unk00(0);
        ++element;
    }
}
}   // namespace ns_BSTArray_DestructItems_MovementMessageWarpToLocation

// @f4 0x142536660
namespace ns_BSPathingStream_Trait_Read_MovementMessageWarpToLocation {
extern "C" void BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);

struct Cls {
    void* vtable;
};

struct Elem {
    void* vtable;
};

struct Arr {
    Elem* data;
};

extern "C" bool BSPathingStream_Trait_Read_MovementMessageWarpToLocation(Cls* self, Arr* arr)
{
    uint32_t count;
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(Cls*, uint32_t*)>(vtbl[4])(self, &count);
    BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_SetSize(arr, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            Elem* elem = reinterpret_cast<Elem*>(
                reinterpret_cast<uint8_t*>(arr->data) + static_cast<uint64_t>(i) * 0x50);
            void** evtbl = *reinterpret_cast<void***>(elem);
            reinterpret_cast<void(*)(Elem*, Cls*)>(evtbl[4])(elem, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_MovementMessageWarpToLocation

// @f4 0x1425366d0
namespace ns_BSPathingStream_Trait_MovementMessageWarpToLocation_Read {
struct Visitor {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's virtual function 4) and answers true.
bool BSPathingStream_Trait_MovementMessageWarpToLocation_Read(void* object, Visitor* visitor)
{
    visitor->Visit(object);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_MovementMessageWarpToLocation_Read

// @f4 0x1425366f0
namespace ns_BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_SetSize {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_ConstructDefaultItems_MovementMessageWarpToLocation(void*, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems_MovementMessageWarpToLocation(void*, uint32_t, uint32_t);
}

typedef void (*ElemDtorFn)(void*, uint32_t);
struct ArrElem {
    void** vtbl;
    uint8_t rest[0x48];
    __forceinline ~ArrElem() {
        ((ElemDtorFn)vtbl[0])(this, 0);
    }
};

struct ArrAlloc {
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x1425366f0
    bool BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
};

bool DynArray::BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(ArrElem));
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems_MovementMessageWarpToLocation(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_MovementMessageWarpToLocation(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems_MovementMessageWarpToLocation(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_MovementMessageWarpToLocation_BSTArrayHeapAllocator_SetSize

// @f4 0x1425367e0
namespace ns_BSPathingStream_Trait_Write_MovementMessageWarpToLocation {
// One element of the array.  src: reasoned name
struct Element;

struct ElementVtbl {
    void* pad000[3];                                // +0x00 .. +0x17
    void (*apply)(Element* self, void* owner);      // +0x18
};

struct Element {
    ElementVtbl* vtable;
};

// Owner of the elements.  src: reasoned name
struct Owner;

struct OwnerVtbl {
    void* pad000[4];                                    // +0x00 .. +0x1f
    void (*reserve)(Owner* self, uint32_t count);       // +0x20
};

struct Owner {
    OwnerVtbl* vtable;
};

// 0x50-byte element array.  src: reasoned name
struct ElementArray {
    void* data;         // +0
    char pad008[8];
    uint32_t count;     // +0x10
    uint32_t pad014;
};

// Applies every element of the array.  src: reasoned name
bool BSPathingStream_Trait_Write_MovementMessageWarpToLocation(Owner* self, ElementArray* array)
{
    uint32_t count = array->count;
    self->vtable->reserve(self, count);

    if (count) {
        uint64_t offset = 0;
        uint64_t remaining = count;
        do {
            Element* element = (Element*)((char*)array->data + offset);
            element->vtable->apply(element, self);
            offset += 0x50;
        } while (--remaining);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_MovementMessageWarpToLocation

// @f4 0x142536840
namespace ns_BSPathingStream_Trait_MovementMessageWarpToLocation_Write {
struct Visitor {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Visit(void* object);
};

// Lets the visitor it is given visit the object (the visitor's virtual function 3) and answers true.
bool BSPathingStream_Trait_MovementMessageWarpToLocation_Write(void* object, Visitor* visitor)
{
    visitor->Visit(object);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_MovementMessageWarpToLocation_Write

// @f4 0x142b3c500
namespace ns_init_autoRegisterMovementMessageWarpToMultiple {
extern int icrc_MovementMessageWarpToMultiple;
extern unsigned char autoRegisterMovementMessageWarpToMultiple[];
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void AutoRegisterPathing_ctor_MovementMessageWarpToMultiple(void*, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterMovementMessageWarpToMultiple();

void init_autoRegisterMovementMessageWarpToMultiple()
{
    if (icrc_MovementMessageWarpToMultiple == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageWarpToMultiple, "MovementMessageWarpToMultiple", 0, 0);
    }
    AutoRegisterPathing_ctor_MovementMessageWarpToMultiple(autoRegisterMovementMessageWarpToMultiple, icrc_MovementMessageWarpToMultiple);
    atexit_atonexit(atexit_autoRegisterMovementMessageWarpToMultiple);
}
}   // namespace ns_init_autoRegisterMovementMessageWarpToMultiple

// @f4 0x142c03180
namespace ns_atexit_autoRegisterMovementMessageWarpToMultiple {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementMessage_vftable;
extern void* autoRegisterMovementMessageWarpToMultiple;

void atexit_autoRegisterMovementMessageWarpToMultiple()
{
    autoRegisterMovementMessageWarpToMultiple = &IBSTCreator_MovementMessage_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementMessageWarpToMultiple
