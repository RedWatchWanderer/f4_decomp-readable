// Functions of shared/pathfinding/searches/PathingRequestRotate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x140798090
namespace ns_PathingRequestRotate_ctor_void {
// Constructs the base request.  src: reasoned name
extern "C" void* PathingRequest_ctor_void(void* aSelf);

// The PathingRequestRotate virtual table.  src: symbol map
extern "C" char PathingRequestRotate_vftable[];

// The object being constructed.  src: reasoned name
struct Self
{
    void* m_pVtbl;              // 0x00
    char pad008[0xd0];
    unsigned int m_uFlagsD8;    // 0xD8
};

// Constructs the rotate pathing request.  src: reasoned name
Self* PathingRequestRotate_ctor_void(Self* self)
{
    PathingRequest_ctor_void(self);
    void** pVtbl = &self->m_pVtbl;
    *pVtbl = PathingRequestRotate_vftable;
    self->m_uFlagsD8 |= 0x200;
    return self;
}
}   // namespace ns_PathingRequestRotate_ctor_void

// @f4 0x1407980d0
namespace ns_PathingRequestRotate_ctor_BSPathingFaceTarget {
extern "C" void PathingRequest_ctor_void(void* self, void* arg);
extern "C" void BSPathingGoal_SetFaceTarget(void* self, void* arg);
extern "C" void* PathingRequestRotate_vftable;

extern "C" void* PathingRequestRotate_ctor_BSPathingFaceTarget(void* self, void* arg)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    PathingRequest_ctor_void(self, arg);
    *reinterpret_cast<void**>(p) = &PathingRequestRotate_vftable;
    BSPathingGoal_SetFaceTarget(p + 0x48, arg);
    return self;
}
}   // namespace ns_PathingRequestRotate_ctor_BSPathingFaceTarget

// @f4 0x140798110
namespace ns_PathingRequestRotate_ctor_PathingRequestRotate {
extern char PathingRequestRotate_vftable;

struct VtableObject {
    void* vtable;
};

void PathingRequest_ctor_PathingRequest(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* PathingRequestRotate_ctor_PathingRequestRotate(VtableObject* object)
{
    PathingRequest_ctor_PathingRequest(object);
    object->vtable = &PathingRequestRotate_vftable;
    return object;
}
}   // namespace ns_PathingRequestRotate_ctor_PathingRequestRotate

// @f4 0x140798140
namespace ns_PathingRequestRotate_GetType {
extern int icrc_PathingRequestRotate;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int PathingRequestRotate_GetType()
{
    if (icrc_PathingRequestRotate == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestRotate, "PathingRequestRotate", 0, 0);
    }
    return icrc_PathingRequestRotate;
}
}   // namespace ns_PathingRequestRotate_GetType

// @f4 0x140798180
namespace ns_PathingRequestRotate_GetClassType {
extern int icrc_PathingRequestRotate;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int PathingRequestRotate_GetClassType()
{
    if (icrc_PathingRequestRotate == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestRotate, "PathingRequestRotate", 0, 0);
    }
    return icrc_PathingRequestRotate;
}
}   // namespace ns_PathingRequestRotate_GetClassType

// @f4 0x1407981c0
namespace ns_AutoRegisterCreator_ctor_PathingRequestRotate {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestRotate;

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
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestRotate, BSPathingRequest > {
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
class AutoRegisterCreator<PathingRequestRotate, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestRotate, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestRotate

// @f4 0x140798210
namespace ns_AutoRegisterFactory_ctor_PathingRequestRotate {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestRotate;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestRotate, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_QuestPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingRequest(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestRotate

// @f4 0x140798260
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestRotate {
extern const uint8_t AutoRegisterFactory_vftable_118;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_16;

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

FactoryInstance* BSTSingletonImplicit_QInstance_QuestPathingRequest();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_QuestPathingRequest(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestRotate(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &AutoRegisterFactory_vftable_118;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_QuestPathingRequest()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_QuestPathingRequest(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_16;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestRotate

// @f4 0x140798380
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestRotate {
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
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestRotate(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestRotate

// @f4 0x1407983d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestRotate {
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
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestRotate(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestRotate

// @f4 0x140798420
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestRotate {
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
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestRotate(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestRotate

// @f4 0x140798470
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestRotate {
class BSPathingRequest;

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

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<PathingRequestRotate, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestRotate_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestRotate

// @f4 0x1407984c0
namespace ns_PathingRequestRotate_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestRotate_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_PathingRequestRotate_scalar_deleting_dtor

// @f4 0x140798520
namespace ns_BSTDerivedCreator_PathingRequestRotate_BSPathingRequest_Create {
// src: PC_PDB_2019 0x140798520 (declaration types; members are read and written at byte offsets)

extern uint8_t PathingRequestRotate_vftable[];
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t MemoryManager_Instance_uiinitFence[];
uint8_t* MemoryManager_Allocate(uint8_t*, uint64_t, uint32_t, bool);
void PathingRequest_ctor_void(uint8_t*);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);

uint8_t* BSTDerivedCreator_PathingRequestRotate_BSPathingRequest_Create(uint8_t* self)
{
    uint8_t* r0;
    if ((*(uint32_t*)MemoryManager_Instance_uiinitFence != 2)) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, MemoryManager_Instance_uiinitFence);
    }
    r0 = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (uint64_t)0x140, 0, false);
    if (((uint64_t)r0 != (uint64_t)0)) {
        PathingRequest_ctor_void(r0);
        *(uint64_t*)(r0) = (uint64_t)PathingRequestRotate_vftable;
        *(uint32_t*)(r0 + 0xd8) = (((uint32_t*)(r0 + 0xd8))[0] | 0x200);
        return r0;
    } else {
        return 0;
    }
}
}   // namespace ns_BSTDerivedCreator_PathingRequestRotate_BSPathingRequest_Create

// @f4 0x140798590
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_PathingRequestRotate_BSPathingRequest_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_PathingRequestRotate_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestRotate_BSPathingRequest_Destroy
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x1407985b0
namespace ns_BSPathingActorAttributes_SetSkipRepathRestrictions {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt18Mask200(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[6] |= 0x200;
    } else {
        fields[6] &= ~0x200;
    }
}
}   // namespace ns_BSPathingActorAttributes_SetSkipRepathRestrictions

// @f4 0x1407985d0
namespace ns_BSPathingRequest_SetSkipRepathRestrictions {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAtD8Mask200(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[54] |= 0x200;
    } else {
        fields[54] &= ~0x200;
    }
}
}   // namespace ns_BSPathingRequest_SetSkipRepathRestrictions

// @f4 0x142a66550
namespace ns_init_autoRegisterPathingRequestRotate {
extern int icrc_PathingRequestRotate;
extern unsigned char autoRegisterPathingRequestRotate[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestRotate(void*, int);
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestRotate();

void init_autoRegisterPathingRequestRotate()
{
    if (icrc_PathingRequestRotate == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestRotate, "PathingRequestRotate", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestRotate(autoRegisterPathingRequestRotate, icrc_PathingRequestRotate);
    atexit_atonexit(atexit_autoRegisterPathingRequestRotate);
}
}   // namespace ns_init_autoRegisterPathingRequestRotate

// @f4 0x142bbe5c0
namespace ns_atexit_autoRegisterPathingRequestRotate {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestRotate;

void atexit_autoRegisterPathingRequestRotate()
{
    autoRegisterPathingRequestRotate = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestRotate
