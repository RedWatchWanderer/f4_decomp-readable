// Functions of shared/pathfinding/searches/PathingRequestSafeStraightLine in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x1407985f0
namespace ns_PathingRequestSafeStraightLine_ctor_void {
struct Object
{
	void** pVtable;
	char pad08[0x180];
	unsigned __int64 uiValue;
};
extern void* PathingRequestSafeStraightLine_vftable[];
void PathingRequestClosePoint_ctor_void(Object* apThis);

Object* PathingRequestSafeStraightLine_ctor_void(Object* apThis)
{
	PathingRequestClosePoint_ctor_void(apThis);
	apThis->pVtable = PathingRequestSafeStraightLine_vftable;
	apThis->uiValue = 0;
	return apThis;
}
}   // namespace ns_PathingRequestSafeStraightLine_ctor_void

// @f4 0x140798630
namespace ns_PathingRequestSafeStraightLine_ctor_PathingRequestSafeStraightLine {
extern "C" void PathingRequestClosePoint_ctor_PathingRequestClosePoint(void* self);
extern "C" void* PathingRequestSafeStraightLine_vftable;

extern "C" void* PathingRequestSafeStraightLine_ctor_PathingRequestSafeStraightLine(void* self, void* other)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    uint8_t* q = reinterpret_cast<uint8_t*>(other);
    PathingRequestClosePoint_ctor_PathingRequestClosePoint(self);
    *reinterpret_cast<void**>(p) = &PathingRequestSafeStraightLine_vftable;
    *reinterpret_cast<void**>(p + 0x188) = *reinterpret_cast<void**>(q + 0x188);
    return self;
}
}   // namespace ns_PathingRequestSafeStraightLine_ctor_PathingRequestSafeStraightLine

// @f4 0x140798680
namespace ns_PathingRequestSafeStraightLine_operator_assign {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestSafeStraightLine_operator_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace ns_PathingRequestSafeStraightLine_operator_assign

// @f4 0x1407986b0
namespace ns_PathingRequestSafeStraightLine_CopyTo {
// Copies the request's members to another request of the same kind: as any pathing request, then the value at +0x188.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
// src: RTTI (PathingRequest)
class PathingRequest
{
public:
    virtual ~PathingRequest();
    void BSPathingRequest_CopyTo(PathingRequest& destination) const;   // the pathing request's own CopyMembers
};

// src: RTTI (PathingRequestSafeStraightLine); the value is named by its offset
class PathingRequestSafeStraightLine : public PathingRequest
{
public:
    void PathingRequestSafeStraightLine_CopyTo(PathingRequestSafeStraightLine& destination) const;

    unsigned char unknown008[0x180];
    uint64_t unknown188;   // 188
};

void PathingRequestSafeStraightLine::PathingRequestSafeStraightLine_CopyTo(PathingRequestSafeStraightLine& destination) const
{
    PathingRequest::BSPathingRequest_CopyTo(destination);
    destination.unknown188 = unknown188;
}
}   // namespace ns_PathingRequestSafeStraightLine_CopyTo

// @f4 0x1407986f0
namespace ns_PathingRequestSafeStraightLine_GetType {
extern int icrc_PathingRequestSafeStraightLine;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int PathingRequestSafeStraightLine_GetType()
{
    if (icrc_PathingRequestSafeStraightLine == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestSafeStraightLine, "PathingRequestSafeStraightLine", 0, 0);
    }
    return icrc_PathingRequestSafeStraightLine;
}
}   // namespace ns_PathingRequestSafeStraightLine_GetType

// @f4 0x140798730
namespace ns_PathingRequestSafeStraightLine_GetClassType {
extern int icrc_PathingRequestSafeStraightLine;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int PathingRequestSafeStraightLine_GetClassType()
{
    if (icrc_PathingRequestSafeStraightLine == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestSafeStraightLine, "PathingRequestSafeStraightLine", 0, 0);
    }
    return icrc_PathingRequestSafeStraightLine;
}
}   // namespace ns_PathingRequestSafeStraightLine_GetClassType

// @f4 0x140798770
namespace ns_PathingRequestSafeStraightLine_Write {
void PathingRequest_Write();

void PathingRequestSafeStraightLine_Write(void)
{
    PathingRequest_Write();
    return;
}
}   // namespace ns_PathingRequestSafeStraightLine_Write

// @f4 0x140798780
namespace ns_PathingRequestSafeStraightLine_Read {
void PathingRequest_Read();

void PathingRequestSafeStraightLine_Read(void)
{
    PathingRequest_Read();
    return;
}
}   // namespace ns_PathingRequestSafeStraightLine_Read

// @f4 0x140798790
namespace ns_AutoRegisterCreator_ctor_PathingRequestSafeStraightLine {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestSafeStraightLine;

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
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest > {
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
class AutoRegisterCreator<PathingRequestSafeStraightLine, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestSafeStraightLine, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestSafeStraightLine

// @f4 0x1407987e0
namespace ns_AutoRegisterFactory_ctor_PathingRequestSafeStraightLine {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestSafeStraightLine;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_QuestPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingRequest(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestSafeStraightLine

// @f4 0x140798830
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestSafeStraightLine {
extern const uint8_t AutoRegisterFactory_vftable_119;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_17;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestSafeStraightLine(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &AutoRegisterFactory_vftable_119;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_QuestPathingRequest()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_QuestPathingRequest(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_17;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestSafeStraightLine

// @f4 0x140798940
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestSafeStraightLine {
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
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestSafeStraightLine(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestSafeStraightLine

// @f4 0x140798990
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestSafeStraightLine {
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
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestSafeStraightLine(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestSafeStraightLine

// @f4 0x1407989e0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestSafeStraightLine {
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
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestSafeStraightLine(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestSafeStraightLine

// @f4 0x140798a30
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestSafeStraightLine {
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
//   BSTDerivedCreator<PathingRequestSafeStraightLine, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestSafeStraightLine_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestSafeStraightLine

// @f4 0x140798a80
namespace ns_PathingRequestSafeStraightLine_scalar_deleting_dtor {
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void PathingRequest_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct PathingRequestClosePoint_scalar_deleting_dtor_Ref {
    void* vtable;
    volatile long refCount;
};

extern "C" void* PathingRequestSafeStraightLine_scalar_deleting_dtor(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingLocation_dtor(p + 0x148);

    PathingRequestClosePoint_scalar_deleting_dtor_Ref* ref = *reinterpret_cast<PathingRequestClosePoint_scalar_deleting_dtor_Ref**>(p + 0x140);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (*ReleaseFn)(PathingRequestClosePoint_scalar_deleting_dtor_Ref*, int);
            ReleaseFn fn = *reinterpret_cast<ReleaseFn*>(ref->vtable);
            fn(ref, 1);
        }
    }

    PathingRequest_dtor(self);

    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }

    return self;
}
}   // namespace ns_PathingRequestSafeStraightLine_scalar_deleting_dtor

// @f4 0x140798b10
namespace ns_BSTDerivedCreator_PathingRequestSafeStraightLine_BSPathingRequest_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x180];
	unsigned __int64 u188;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PathingRequestSafeStraightLine_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingRequestClosePoint_ctor_void(Result1*);

Result1* BSTDerivedCreator_PathingRequestSafeStraightLine_BSPathingRequest_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x190, 0, false));
	if (r1)
	{
	PathingRequestClosePoint_ctor_void(r1);
	r1->u188 = 0;
	r1->pVtable = PathingRequestSafeStraightLine_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestSafeStraightLine_BSPathingRequest_Create

// @f4 0x140798b80
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_Destroy_PathingRequestSafeStraightLine {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_Destroy_PathingRequestSafeStraightLine(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_Destroy_PathingRequestSafeStraightLine
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140798ba0
namespace ns_PathingRequestSafeStraightLine_GetTarget {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void* PathingRequestSafeStraightLine_GetTarget(Obj* self) { return self->m_value; }
}   // namespace ns_PathingRequestSafeStraightLine_GetTarget

// @f4 0x140798bb0
namespace ns_PathingRequestSafeStraightLine_SetTarget {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void PathingRequestSafeStraightLine_SetTarget(Obj* self, void* v) { self->m_value = v; }
}   // namespace ns_PathingRequestSafeStraightLine_SetTarget

// @f4 0x142a665a0
namespace ns_init_autoRegisterPathingRequestSafeStraightLine {
extern int icrc_PathingRequestSafeStraightLine;
extern unsigned char autoRegisterPathingRequestSafeStraightLine[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestSafeStraightLine(void*, int);
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestSafeStraightLine();

void init_autoRegisterPathingRequestSafeStraightLine()
{
    if (icrc_PathingRequestSafeStraightLine == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestSafeStraightLine, "PathingRequestSafeStraightLine", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestSafeStraightLine(autoRegisterPathingRequestSafeStraightLine, icrc_PathingRequestSafeStraightLine);
    atexit_atonexit(atexit_autoRegisterPathingRequestSafeStraightLine);
}
}   // namespace ns_init_autoRegisterPathingRequestSafeStraightLine

// @f4 0x142bbe5d0
namespace ns_atexit_autoRegisterPathingRequestSafeStraightLine {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestSafeStraightLine;

void atexit_autoRegisterPathingRequestSafeStraightLine()
{
    autoRegisterPathingRequestSafeStraightLine = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestSafeStraightLine
