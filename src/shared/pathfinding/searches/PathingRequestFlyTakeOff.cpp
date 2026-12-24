// Functions of shared/pathfinding/searches/PathingRequestFlyTakeOff in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1407960a0
namespace ns_PathingRequestFlyTakeOff_ctor_void {
extern char PathingRequestFlyTakeOff_vftable;

struct VtableObject {
    void* vtable;
};

void PathingRequestFly_ctor_void(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PathingRequestFlyTakeOff_ctor_void(VtableObject* object)
{
    PathingRequestFly_ctor_void(object);
    object->vtable = &PathingRequestFlyTakeOff_vftable;
    return object;
}
}   // namespace ns_PathingRequestFlyTakeOff_ctor_void

// @f4 0x1407960d0
namespace ns_PathingRequestFlyTakeOff_ctor_PathingRequestFlyTakeOff {
extern char PathingRequestFlyTakeOff_vftable;

struct VtableObject {
    void* vtable;
};

void PathingRequestFly_ctor_PathingRequestFly(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PathingRequestFlyTakeOff_ctor_PathingRequestFlyTakeOff(VtableObject* object)
{
    PathingRequestFly_ctor_PathingRequestFly(object);
    object->vtable = &PathingRequestFlyTakeOff_vftable;
    return object;
}
}   // namespace ns_PathingRequestFlyTakeOff_ctor_PathingRequestFlyTakeOff

// @f4 0x140796100
namespace ns_PathingRequestFlyTakeOff_operator_assign {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlyTakeOff_operator_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace ns_PathingRequestFlyTakeOff_operator_assign

// @f4 0x140796130
namespace ns_PathingRequestFlyTakeOff_CopyTo {
void PathingRequestFly_CopyTo();

void PathingRequestFlyTakeOff_CopyTo(void)
{
    PathingRequestFly_CopyTo();
    return;
}
}   // namespace ns_PathingRequestFlyTakeOff_CopyTo

// @f4 0x140796140
namespace ns_PathingRequestFlyTakeOff_GetType {
extern int icrc_PathingRequestFlyTakeOff;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int PathingRequestFlyTakeOff_GetType()
{
    if (icrc_PathingRequestFlyTakeOff == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestFlyTakeOff, "PathingRequestFlyTakeOff", 0, 0);
    }
    return icrc_PathingRequestFlyTakeOff;
}
}   // namespace ns_PathingRequestFlyTakeOff_GetType

// @f4 0x140796180
namespace ns_PathingRequestFlyTakeOff_GetClassType {
extern int icrc_PathingRequestFlyTakeOff;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int PathingRequestFlyTakeOff_GetClassType()
{
    if (icrc_PathingRequestFlyTakeOff == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestFlyTakeOff, "PathingRequestFlyTakeOff", 0, 0);
    }
    return icrc_PathingRequestFlyTakeOff;
}
}   // namespace ns_PathingRequestFlyTakeOff_GetClassType

// @f4 0x1407961c0
namespace ns_PathingRequestFlyTakeOff_Write {
void PathingRequestFly_Write();

void PathingRequestFlyTakeOff_Write(void)
{
    PathingRequestFly_Write();
    return;
}
}   // namespace ns_PathingRequestFlyTakeOff_Write

// @f4 0x1407961d0
namespace ns_PathingRequestFlyTakeOff_Read {
void PathingRequestFly_Read();

void PathingRequestFlyTakeOff_Read(void)
{
    PathingRequestFly_Read();
    return;
}
}   // namespace ns_PathingRequestFlyTakeOff_Read

// @f4 0x1407961e0
namespace ns_AutoRegisterCreator_ctor_PathingRequestFlyTakeOff {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyTakeOff;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingRequest(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_QuestPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_QuestPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingRequest(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingRequestFlyTakeOff, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestFlyTakeOff, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestFlyTakeOff

// @f4 0x140796230
namespace ns_AutoRegisterFactory_ctor_PathingRequestFlyTakeOff {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyTakeOff;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingRequest(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_QuestPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_QuestPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingRequest(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestFlyTakeOff

// @f4 0x140796280
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyTakeOff {
struct PathRequestCreator
{
    const void* const* dispatch;
};

struct FactoryEntry
{
    uint32_t typeId;
    PathRequestCreator* creator;
    FactoryEntry* next;
};

struct FactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    FactoryEntry* endOfChain;
    FactoryEntry inlineEntries[64];
    FactoryEntry* entries;
};

struct FactoryManager
{
    uint64_t field00;
    FactoryTable table;
};

struct InsertionPolicy {};

extern const void* const AutoRegisterFactory_vftable_114[];
extern const void* const AutoRegisterSmartPtrDerivedPathingType_vftable_12[];

FactoryManager* BSTSingletonImplicit_QInstance_QuestPathingRequest();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t typeId, uint32_t seed);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryTable* table, FactoryEntry* entries, uint32_t hash,
                   const uint32_t* typeId, PathRequestCreator* const* creator,
                   const InsertionPolicy* policy);
void BSTScatterTableBase_Rehash_QuestPathingRequest(FactoryTable* table);

PathRequestCreator* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyTakeOff(PathRequestCreator* factory, uint32_t typeId)
{
    factory->dispatch = AutoRegisterFactory_vftable_114;
    PathRequestCreator* creator = factory;
    const uint32_t requestedType = typeId;
    FactoryTable& table = BSTSingletonImplicit_QInstance_QuestPathingRequest()->table;

    uint32_t computedHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&computedHash, requestedType, 0);
    const uint32_t hash = computedHash;
    InsertionPolicy policy;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(&table, table.entries, hash, &typeId, &creator, &policy))
        BSTScatterTableBase_Rehash_QuestPathingRequest(&table);

    factory->dispatch = AutoRegisterSmartPtrDerivedPathingType_vftable_12;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyTakeOff

// @f4 0x1407963a0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyTakeOff {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyTakeOff(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyTakeOff

// @f4 0x1407963f0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyTakeOff {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyTakeOff(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyTakeOff

// @f4 0x140796440
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyTakeOff {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_BSPathingRequest_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyTakeOff(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_BSPathingRequest_vftable;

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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyTakeOff

// @f4 0x140796490
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestFlyTakeOff {
class BSPathingRequest;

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
//   BSTDerivedCreator<PathingRequestFlyTakeOff, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFlyTakeOff_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
{
    object->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestFlyTakeOff

// @f4 0x1407964e0
namespace ns_PathingRequestFlyTakeOff_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFlyTakeOff_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PathingRequest_dtor(apArg1, apArg2);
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
}   // namespace ns_PathingRequestFlyTakeOff_scalar_deleting_dtor

// @f4 0x140796540
namespace ns_BSTDerivedCreator_PathingRequestFlyTakeOff_BSPathingRequest_Create {
struct Result1;

struct Result1
{
	void** pVtable;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PathingRequestFlyTakeOff_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingRequestFly_ctor_void(Result1*);

Result1* BSTDerivedCreator_PathingRequestFlyTakeOff_BSPathingRequest_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x160, 0, false));
	if (r1)
	{
	PathingRequestFly_ctor_void(r1);
	r1->pVtable = PathingRequestFlyTakeOff_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestFlyTakeOff_BSPathingRequest_Create

// @f4 0x1407965b0
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_PathingRequestFlyTakeOff_BSPathingRequest_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_PathingRequestFlyTakeOff_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestFlyTakeOff_BSPathingRequest_Destroy
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x142a66410
namespace ns_init_autoRegisterPathingRequestFlyTakeOff {
extern int icrc_PathingRequestFlyTakeOff;
extern unsigned char autoRegisterPathingRequestFlyTakeOff[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyTakeOff(void*, int);
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestFlyTakeOff();

void init_autoRegisterPathingRequestFlyTakeOff()
{
    if (icrc_PathingRequestFlyTakeOff == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestFlyTakeOff, "PathingRequestFlyTakeOff", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyTakeOff(autoRegisterPathingRequestFlyTakeOff, icrc_PathingRequestFlyTakeOff);
    atexit_atonexit(atexit_autoRegisterPathingRequestFlyTakeOff);
}
}   // namespace ns_init_autoRegisterPathingRequestFlyTakeOff

// @f4 0x142bbe580
namespace ns_atexit_autoRegisterPathingRequestFlyTakeOff {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestFlyTakeOff;

void atexit_autoRegisterPathingRequestFlyTakeOff()
{
    autoRegisterPathingRequestFlyTakeOff = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestFlyTakeOff
