// Functions of shared/pathfinding/searches/PathingRequestFlee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x140791ee0
namespace ns_PathingRequestFlee_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned int uiValue;
};
extern void* PathingRequestFlee_vftable[];
void PathingRequest_ctor_void(Object* apThis);

Object* PathingRequestFlee_ctor_void(Object* apThis)
{
	PathingRequest_ctor_void(apThis);
	apThis->pVtable = PathingRequestFlee_vftable;
	apThis->uiValue = 0x43000000;
	return apThis;
}
}   // namespace ns_PathingRequestFlee_ctor_void

// @f4 0x140791f20
namespace ns_PathingRequestFlee_ctor_PathingRequestFlee {
struct Object
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
};

struct Source
{
	char pad00[0x140];
	unsigned int u140;
};

void PathingRequest_ctor_PathingRequest(Object* apThis, Source* apOther);
extern void* PathingRequestFlee_vftable[];

Object* PathingRequestFlee_ctor_PathingRequestFlee(Object* apThis, Source* apOther)
{
	PathingRequest_ctor_PathingRequest(apThis, apOther);
	apThis->pVtable = PathingRequestFlee_vftable;
	apThis->u140 = apOther->u140;
	return apThis;
}
}   // namespace ns_PathingRequestFlee_ctor_PathingRequestFlee

// @f4 0x140791f60
namespace ns_PathingRequestFlee_operator_assign {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlee_operator_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace ns_PathingRequestFlee_operator_assign

// @f4 0x140791f90
namespace ns_PathingRequestFlee_CopyTo {
// Copies the request's members to another request of the same kind: as any pathing request, then the value at +0x140.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (PathingRequest)
class PathingRequest
{
public:
    virtual ~PathingRequest();
    void BSPathingRequest_CopyTo(PathingRequest& destination) const;   // the pathing request's own CopyMembers
};

// src: RTTI (PathingRequestFlee); the value is named by its offset
class PathingRequestFlee : public PathingRequest
{
public:
    void CopyTo(PathingRequestFlee& destination) const;

    unsigned char unknown008[0x138];
    float unknown140;   // 140
};

void PathingRequestFlee::CopyTo(PathingRequestFlee& destination) const
{
    PathingRequest::BSPathingRequest_CopyTo(destination);
    destination.unknown140 = unknown140;
}
}   // namespace ns_PathingRequestFlee_CopyTo

// @f4 0x140791fd0
namespace ns_PathingRequestFlee_GetType {
extern int icrc_PathingRequestFlee;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int PathingRequestFlee_GetType()
{
    if (icrc_PathingRequestFlee == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestFlee, "PathingRequestFlee", 0, 0);
    }
    return icrc_PathingRequestFlee;
}
}   // namespace ns_PathingRequestFlee_GetType

// @f4 0x140792010
namespace ns_PathingRequestFlee_GetClassType {
extern int icrc_PathingRequestFlee;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int PathingRequestFlee_GetClassType()
{
    if (icrc_PathingRequestFlee == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestFlee, "PathingRequestFlee", 0, 0);
    }
    return icrc_PathingRequestFlee;
}
}   // namespace ns_PathingRequestFlee_GetClassType

// @f4 0x140792050
namespace ns_PathingRequestFlee_Write {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
};

struct Object
{
	char pad00[0x140];
	float f140;
};

void PathingRequest_Write();

void PathingRequestFlee_Write(Object* apThis, Arg1* apArg1)
{
	PathingRequest_Write();
	apArg1->V1(apThis->f140);
}
}   // namespace ns_PathingRequestFlee_Write

// @f4 0x140792090
namespace ns_PathingRequestFlee_Read {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1(void*);
};

struct Member140_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
};

void PathingRequest_Read();

void PathingRequestFlee_Read(Object* apThis, Arg1* apArg1)
{
	PathingRequest_Read();
	apArg1->V1(&apThis->k140);
}
}   // namespace ns_PathingRequestFlee_Read

// @f4 0x1407920c0
namespace ns_AutoRegisterCreator_ctor_PathingRequestFlee {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_108[];
extern const void* const AutoRegisterCreator_vftable_83[];

struct FixedString {
    const char* data;
};

struct FactoryManager {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager* BSTSingletonImplicit_QInstance_QuestPathingRequest();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingRequest(void* factories, const FixedString& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator1407920c0 {
    const void* const* vftable;

    AutoRegisterCreator1407920c0* AutoRegisterCreator_ctor_PathingRequestFlee(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator1407920c0* AutoRegisterCreator1407920c0::AutoRegisterCreator_ctor_PathingRequestFlee(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_108;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingRequest(BSTSingletonImplicit_QInstance_QuestPathingRequest()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_83;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestFlee

// @f4 0x140792110
namespace ns_AutoRegisterFactory_ctor_PathingRequestFlee {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlee;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlee, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_QuestPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingRequest(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestFlee

// @f4 0x140792160
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlee {
extern const uint8_t AutoRegisterFactory_vftable_108;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_6;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlee(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &AutoRegisterFactory_vftable_108;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_QuestPathingRequest()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_QuestPathingRequest(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_6;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlee

// @f4 0x140792280
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlee {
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
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlee(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlee

// @f4 0x1407922d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlee {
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
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlee(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlee

// @f4 0x140792320
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlee {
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
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlee(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlee

// @f4 0x140792370
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestFlee {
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
//   BSTDerivedCreator<PathingRequestFlee, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFlee_BSPathingRequest_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* object, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestFlee

// @f4 0x1407923c0
namespace ns_PathingRequestFlee_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFlee_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_PathingRequestFlee_scalar_deleting_dtor

// @f4 0x140792420
namespace ns_BSTDerivedCreator_PathingRequestFlee_BSPathingRequest_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x138];
	unsigned int u140;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PathingRequestFlee_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingRequest_ctor_void(Result1*);

Result1* BSTDerivedCreator_PathingRequestFlee_BSPathingRequest_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x148, 0, false));
	if (r1)
	{
	PathingRequest_ctor_void(r1);
	r1->u140 = 0x43000000;
	r1->pVtable = PathingRequestFlee_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestFlee_BSPathingRequest_Create

// @f4 0x140792490
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_PathingRequestFlee_BSPathingRequest_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_PathingRequestFlee_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestFlee_BSPathingRequest_Destroy
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x142a660e0
namespace ns_init_autoRegisterPathingRequestFlee {
extern int icrc_PathingRequestFlee;
extern unsigned char autoRegisterPathingRequestFlee[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlee(void*, int);
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestFlee();

void init_autoRegisterPathingRequestFlee()
{
    if (icrc_PathingRequestFlee == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestFlee, "PathingRequestFlee", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlee(autoRegisterPathingRequestFlee, icrc_PathingRequestFlee);
    atexit_atonexit(atexit_autoRegisterPathingRequestFlee);
}
}   // namespace ns_init_autoRegisterPathingRequestFlee

// @f4 0x142bbe3a0
namespace ns_atexit_autoRegisterPathingRequestFlee {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestFlee;

void atexit_autoRegisterPathingRequestFlee()
{
    autoRegisterPathingRequestFlee = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestFlee
