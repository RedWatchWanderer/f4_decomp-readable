// Functions of shared/pathfinding/searches/PathingRequestHide in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x1407965d0
namespace ns_PathingRequestHide_ctor_void {
extern const void* const PathingRequestHide_vftable[];

struct RequestPart
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct HideRequestState
{
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint16_t unk80;
    uint8_t flags;
    uint8_t unk83;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    RequestPart part;
    uint32_t value;
};

void PathingRequest_ctor_void(HideRequestState* object);
void BSPathingLocation_ctor_void(RequestPart* part);

HideRequestState* PathingRequestHide_ctor(HideRequestState* object)
{
    PathingRequest_ctor_void(object);
    object->vtable = PathingRequestHide_vftable;
    BSPathingLocation_ctor_void(&object->part);
    uint32_t* valueSlot = &object->value;
    *valueSlot = 0x43000000;
    object->flags |= 2;
    return object;
}
}   // namespace ns_PathingRequestHide_ctor_void

// @f4 0x140796620
namespace ns_PathingRequestHide_ctor_PathingRequestHide {
// Stand-in for the PathingRequest base copy constructor (PathingRequest_ctor_PathingRequest).
class PathingRequestBase_PathingRequest_ctor_PathingRequest
{
public:
    PathingRequestBase_PathingRequest_ctor_PathingRequest(const PathingRequestBase_PathingRequest_ctor_PathingRequest& other) throw();
    virtual void Dummy0();

    char pad08[0x82 - 8];
    uint8_t flags;                  // 0x82
    char pad83[0x140 - 0x83];
};

struct PathingLocation_BSPathingLocation_ctor_void
{
    PathingLocation_BSPathingLocation_ctor_void() throw();
    char data[0x30];
};

void BSPathingLocation_operator_assign(PathingLocation_BSPathingLocation_ctor_void* dst, const PathingLocation_BSPathingLocation_ctor_void& src) throw();

class PathingRequestHide : public PathingRequestBase_PathingRequest_ctor_PathingRequest
{
public:
    PathingRequestHide(const PathingRequestHide& other);
    virtual void Dummy1();

    PathingLocation_BSPathingLocation_ctor_void location;     // 0x140
    uint32_t extra;                             // 0x170
};

PathingRequestHide::PathingRequestHide(const PathingRequestHide& other)
    : PathingRequestBase_PathingRequest_ctor_PathingRequest(other)
{
    BSPathingLocation_operator_assign(&location, other.location);
    uint32_t* p = &extra;
    *p = other.extra;
    flags |= 2;
}
}   // namespace ns_PathingRequestHide_ctor_PathingRequestHide

// @f4 0x140796690
namespace ns_PathingRequestHide_operator_assign {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestHide_operator_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace ns_PathingRequestHide_operator_assign

// @f4 0x1407966c0
namespace ns_PathingRequestHide_CopyTo {
struct Object;
struct Arg1;

struct Member140_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	unsigned int u170;
};

struct Member140_Arg1
{
	char data[0x30];
};

struct Arg1
{
	char pad00[0x140];
	Member140_Arg1 k140;
	unsigned int u170;
};

void BSPathingRequest_CopyTo();
void BSPathingLocation_operator_assign(void*, void*);

void PathingRequestHide_CopyTo(Object* apThis, Arg1* apArg1)
{
	BSPathingRequest_CopyTo();
	BSPathingLocation_operator_assign(&apArg1->k140, &apThis->k140);
	unsigned int v0 = apThis->u170;
	apArg1->u170 = v0;
}
}   // namespace ns_PathingRequestHide_CopyTo

// @f4 0x140796710
namespace ns_PathingRequestHide_GetType {
extern int icrc_PathingRequestHide;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int PathingRequestHide_GetType()
{
    if (icrc_PathingRequestHide == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestHide, "PathingRequestHide", 0, 0);
    }
    return icrc_PathingRequestHide;
}
}   // namespace ns_PathingRequestHide_GetType

// @f4 0x140796750
namespace ns_PathingRequestHide_GetClassType {
extern int icrc_PathingRequestHide;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int PathingRequestHide_GetClassType()
{
    if (icrc_PathingRequestHide == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestHide, "PathingRequestHide", 0, 0);
    }
    return icrc_PathingRequestHide;
}
}   // namespace ns_PathingRequestHide_GetClassType

// @f4 0x140796790
namespace ns_PathingRequestHide_Write {
struct Object;
class Arg1;

struct Member140_Object
{
	char data[0x30];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	float f170;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
};

void PathingRequest_Write();
void BSPathingLocation_Write(void*, Arg1*);

void PathingRequestHide_Write(Object* apThis, Arg1* apArg1)
{
	PathingRequest_Write();
	BSPathingLocation_Write(&apThis->k140, apArg1);
	apArg1->V1(apThis->f170);
}
}   // namespace ns_PathingRequestHide_Write

// @f4 0x1407967e0
namespace ns_PathingRequestHide_Read {
struct Object;
class Arg1;

struct Member140_Object
{
	char data[0x30];
};

struct Member170_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x140];
	Member140_Object k140;
	Member170_Object k170;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(void*);
};

void PathingRequest_Read();
void BSPathingLocation_Read(void*, Arg1*);

void PathingRequestHide_Read(Object* apThis, Arg1* apArg1)
{
	PathingRequest_Read();
	BSPathingLocation_Read(&apThis->k140, apArg1);
	apArg1->V1(&apThis->k170);
}
}   // namespace ns_PathingRequestHide_Read

// @f4 0x140796820
namespace ns_AutoRegisterCreator_ctor_PathingRequestHide {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const AutoRegisterFactory_vftable_115[];
extern const void* const AutoRegisterCreator_vftable_86[];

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
struct AutoRegisterCreator140796820 {
    const void* const* vftable;

    AutoRegisterCreator140796820* AutoRegisterCreator_ctor_PathingRequestHide(const FixedString& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator140796820* AutoRegisterCreator140796820::AutoRegisterCreator_ctor_PathingRequestHide(const FixedString& name)
{
    vftable = AutoRegisterFactory_vftable_115;
    void* self = this;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingRequest(BSTSingletonImplicit_QInstance_QuestPathingRequest()->factories, name, self);
    vftable = AutoRegisterCreator_vftable_86;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestHide

// @f4 0x140796870
namespace ns_AutoRegisterFactory_ctor_PathingRequestHide {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestHide;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestHide, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_QuestPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingRequest(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestHide

// @f4 0x1407968c0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestHide {
extern const uint8_t AutoRegisterFactory_vftable_115;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_13;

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
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestHide(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &AutoRegisterFactory_vftable_115;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_QuestPathingRequest()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_QuestPathingRequest(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_13;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestHide

// @f4 0x1407969d0
namespace ns_PathingRequestHide_dtor {
// PathingRequestHide_dtor: runs BSPathingLocation_dtor on its part at +0x140, then PathingRequest_dtor on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BSPathingLocation_dtor();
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
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    Inner part;  // 140

    void PathingRequest_dtor();
    void PathingRequestHide_dtor();
};

void Object::PathingRequestHide_dtor()
{
    part.BSPathingLocation_dtor();
    PathingRequest_dtor();
}
}   // namespace ns_PathingRequestHide_dtor

// @f4 0x140796a00
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestHide {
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
//   AutoRegisterCreator<PathingRequestHide, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_PathingRequestHide_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestHide

// @f4 0x140796a50
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestHide {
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
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestHide(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestHide

// @f4 0x140796aa0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestHide {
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
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestHide(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestHide

// @f4 0x140796af0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestHide {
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
void* BSTDerivedCreator_scalar_deleting_dtor_PathingRequestHide(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestHide

// @f4 0x140796b40
namespace ns_PathingRequestHide_scalar_deleting_dtor {
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void PathingRequest_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

extern "C" void* PathingRequestHide_scalar_deleting_dtor(void* self, uint32_t flags)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    BSPathingLocation_dtor(p + 0x140);
    PathingRequest_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_PathingRequestHide_scalar_deleting_dtor

// @f4 0x140796bb0
namespace ns_BSTDerivedCreator_PathingRequestHide_BSPathingRequest_Create {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);

struct BSPathingLocation {
    float location[3];
    const void* navMesh;
    void* cell;
    void* worldSpace;
    unsigned short triangle;
    unsigned char flags, state;
    void SetUnused() { flags |= 2; }
};

class __declspec(novtable) BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    unsigned refCount;
    BSPathingLocation origin;
    unsigned char originParameters[0x18];
    BSPathingLocation destination;
    unsigned char requestParameters[0xb8];
};

class PathingRequest;
extern void PathingRequest_ctor_void(PathingRequest*) throw();
extern void BSPathingLocation_ctor_void(BSPathingLocation*) throw();

class __declspec(novtable) PathingRequest : public BSPathingRequest {
public:
    PathingRequest() { PathingRequest_ctor_void(this); }
};

class PathingRequestHide : public PathingRequest {
    BSPathingLocation ThreatLocation;
    float fMinHideDistance;
public:
    PathingRequestHide() {
        BSPathingLocation_ctor_void(&ThreatLocation);
        fMinHideDistance = 128.0f;
        destination.SetUnused();
    }
    virtual ~PathingRequestHide();
};

template<class Base>
class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};

template<class Derived, class Base>
class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template<class Derived, class Base>
// src: PC_PDB_2019 0x140796bb0
Base* BSTDerivedCreator<Derived, Base>::Create() const {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Derived), 0, false);
    return new (storage) Derived;
}

template BSPathingRequest* BSTDerivedCreator<PathingRequestHide, BSPathingRequest>::Create() const;
}   // namespace ns_BSTDerivedCreator_PathingRequestHide_BSPathingRequest_Create

// @f4 0x140796c30
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_PathingRequestHide_BSPathingRequest_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_PathingRequestHide_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestHide_BSPathingRequest_Destroy
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140796c50
namespace ns_PathingRequestHide_GetThreatLocation {
struct Obj { char m_pad[1]; };
Obj* PathingRequestHide_GetThreatLocation(Obj* self) { return (Obj*)((char*)self + 0x140); }
}   // namespace ns_PathingRequestHide_GetThreatLocation

// @f4 0x142a66460
namespace ns_init_autoRegisterPathingRequestHide {
extern int icrc_PathingRequestHide;
extern unsigned char autoRegisterPathingRequestHide[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestHide(void*, int);
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestHide();

void init_autoRegisterPathingRequestHide()
{
    if (icrc_PathingRequestHide == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestHide, "PathingRequestHide", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestHide(autoRegisterPathingRequestHide, icrc_PathingRequestHide);
    atexit_atonexit(atexit_autoRegisterPathingRequestHide);
}
}   // namespace ns_init_autoRegisterPathingRequestHide

// @f4 0x142bbe590
namespace ns_atexit_autoRegisterPathingRequestHide {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestHide;

void atexit_autoRegisterPathingRequestHide()
{
    autoRegisterPathingRequestHide = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestHide
