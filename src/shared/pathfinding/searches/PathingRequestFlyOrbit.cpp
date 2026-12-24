// Functions of shared/pathfinding/searches/PathingRequestFlyOrbit in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include <type_traits>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140795a60
namespace ns_PathingRequestFlyOrbit_ctor_void {
// src: PC_PDB_2019 0x140795a60

class PathingRequestFly {
public:
    PathingRequestFly();
    virtual ~PathingRequestFly();

    char m_pad[0x158];
};

class PathingRequestFlyOrbit : public PathingRequestFly {
public:
    enum DIRECTION : int {
        kDirection_Default = 0,
    };

    PathingRequestFlyOrbit();

    float fRadius;
    DIRECTION eDirection;
};

PathingRequestFlyOrbit::PathingRequestFlyOrbit()
    : PathingRequestFly()
    , fRadius(0.0f)
    , eDirection(kDirection_Default) {}
}   // namespace ns_PathingRequestFlyOrbit_ctor_void

// @f4 0x140795a90
namespace ns_PathingRequestFlyOrbit_ctor_float_PathingRequestFlyOrbit_DIRECTION {
struct PathingRequestFly
{
    const void* dispatch;
    std::aligned_storage<0x158, 8>::type flightState;
};

struct PathingRequestFlyOrbit : PathingRequestFly
{
    float radius;
    uint32_t orbitDirection;

    PathingRequestFlyOrbit* PathingRequestFlyOrbit_ctor_float_PathingRequestFlyOrbit_DIRECTION(float orbitRadius, uint32_t direction);
};

extern const void* const PathingRequestFlyOrbit_vftable[];
void PathingRequestFly_ctor_void(PathingRequestFly* request);

PathingRequestFlyOrbit* PathingRequestFlyOrbit::PathingRequestFlyOrbit_ctor_float_PathingRequestFlyOrbit_DIRECTION(float orbitRadius, uint32_t direction)
{
    PathingRequestFly_ctor_void(this);
    dispatch = PathingRequestFlyOrbit_vftable;
    radius = orbitRadius;
    orbitDirection = direction;
    return this;
}
}   // namespace ns_PathingRequestFlyOrbit_ctor_float_PathingRequestFlyOrbit_DIRECTION

// @f4 0x140795ae0
namespace ns_PathingRequestFlyOrbit_ctor_PathingRequestFlyOrbit {
// PathingRequestFlyOrbit_ctor_PathingRequestFlyOrbit: PathingRequestFlyOrbit copy constructor: copies the base request, then the
// orbit parameters.

class PathingRequestFlyOrbit
{
public:
    virtual ~PathingRequestFlyOrbit() {}

    PathingRequestFlyOrbit* PathingRequestFlyOrbit_ctor_PathingRequestFlyOrbit(const PathingRequestFlyOrbit& a_other);
    void PathingRequestFly_ctor_PathingRequestFly(const PathingRequestFlyOrbit& a_other);

    unsigned char pad008[0x158];
    unsigned int orbitA;
    unsigned int orbitB;
};

PathingRequestFlyOrbit* PathingRequestFlyOrbit::PathingRequestFlyOrbit_ctor_PathingRequestFlyOrbit(const PathingRequestFlyOrbit& a_other)
{
    PathingRequestFly_ctor_PathingRequestFly(a_other);
    this->PathingRequestFlyOrbit::~PathingRequestFlyOrbit();
    orbitA = a_other.orbitA;
    orbitB = a_other.orbitB;
    return this;
}
}   // namespace ns_PathingRequestFlyOrbit_ctor_PathingRequestFlyOrbit

// @f4 0x140795b30
namespace ns_PathingRequestFlyOrbit_operator_assign {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlyOrbit_operator_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace ns_PathingRequestFlyOrbit_operator_assign

// @f4 0x140795b60
namespace ns_PathingRequestFlyOrbit_CopyTo {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x160];
	unsigned int u160;
	unsigned int u164;
};

struct Arg1
{
	char pad00[0x160];
	unsigned int u160;
	unsigned int u164;
};

void PathingRequestFly_CopyTo();

void PathingRequestFlyOrbit_CopyTo(Object* apThis, Arg1* apArg1)
{
	apArg1->u160 = apThis->u160;
	apArg1->u164 = apThis->u164;
	PathingRequestFly_CopyTo();
}
}   // namespace ns_PathingRequestFlyOrbit_CopyTo

// @f4 0x140795b90
namespace ns_PathingRequestFlyOrbit_GetType {
extern int icrc_PathingRequestFlyOrbit;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int PathingRequestFlyOrbit_GetType()
{
    if (icrc_PathingRequestFlyOrbit == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestFlyOrbit, "PathingRequestFlyOrbit", 0, 0);
    }
    return icrc_PathingRequestFlyOrbit;
}
}   // namespace ns_PathingRequestFlyOrbit_GetType

// @f4 0x140795bd0
namespace ns_PathingRequestFlyOrbit_GetClassType {
extern int icrc_PathingRequestFlyOrbit;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int PathingRequestFlyOrbit_GetClassType()
{
    if (icrc_PathingRequestFlyOrbit == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestFlyOrbit, "PathingRequestFlyOrbit", 0, 0);
    }
    return icrc_PathingRequestFlyOrbit;
}
}   // namespace ns_PathingRequestFlyOrbit_GetClassType

// @f4 0x140795c10
namespace ns_PathingRequestFlyOrbit_Write {
// The stream a pathing request writes itself to.
class BSPathingStreamWrite {
public:
    virtual ~BSPathingStreamWrite();
    virtual void WriteFloat(float value);
    virtual void WriteSlot2();
    virtual void WriteSlot3();
    virtual void WriteUInt32(uint32_t value);
};

void PathingRequestFly_Write(void* request, BSPathingStreamWrite* stream);

class PathingRequestFlyOrbit {
public:
    void SaveToStream(BSPathingStreamWrite* stream);

    uint8_t unknown000[0x160];
    float orbitRadius;
    uint32_t orbitDirection;
};

// src: RTTI (PathingRequestFlyOrbit, virtual function slot 3); reasoned name
void PathingRequestFlyOrbit::SaveToStream(BSPathingStreamWrite* stream)
{
    PathingRequestFly_Write(this, stream);
    stream->WriteFloat(orbitRadius);
    stream->WriteUInt32(orbitDirection);
}
}   // namespace ns_PathingRequestFlyOrbit_Write

// @f4 0x140795c60
namespace ns_PathingRequestFlyOrbit_Read {
uint64_t PathingRequestFly_Read();
class DispatchInterface_22 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

uint32_t PathingRequestFlyOrbit_Read(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    PathingRequestFly_Read();
    reinterpret_cast<DispatchInterface_22*>(arg2)->Invoke(arg1 + 0x160);
    outputValue1 = 0;
    reinterpret_cast<DispatchInterface_38*>(arg2)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value7 = outputValue1;
    *reinterpret_cast<uint32_t*>(arg1 + 0x164) = value7;
    return value7;
}
}   // namespace ns_PathingRequestFlyOrbit_Read

// @f4 0x140795cb0
namespace ns_AutoRegisterCreator_ctor_PathingRequestFlyOrbit {
struct PathingFactoryDispatch;
struct PathingFactoryTable;
struct FlyOrbitFactory;

struct PathingFactoryManager {
    void* dispatch;

    PathingFactoryTable& GetTable() {
        return *reinterpret_cast<PathingFactoryTable*>(this + 1);
    }
};

extern const PathingFactoryDispatch AutoRegisterFactory_vftable_113;
extern const PathingFactoryDispatch AutoRegisterCreator_vftable_85;
extern PathingFactoryManager* BSTSingletonImplicit_QInstance_QuestPathingRequest();
extern void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingRequest(PathingFactoryTable* table, const uint32_t& key,
                        FlyOrbitFactory* const& factory);

struct FlyOrbitFactory {
    const PathingFactoryDispatch* dispatch;

    FlyOrbitFactory* AutoRegisterCreator_ctor_PathingRequestFlyOrbit(const uint32_t& key);
};

FlyOrbitFactory* FlyOrbitFactory::AutoRegisterCreator_ctor_PathingRequestFlyOrbit(const uint32_t& key) {
    dispatch = &AutoRegisterFactory_vftable_113;
    FlyOrbitFactory* registeredFactory = this;
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingRequest(&BSTSingletonImplicit_QInstance_QuestPathingRequest()->GetTable(), key, registeredFactory);
    dispatch = &AutoRegisterCreator_vftable_85;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestFlyOrbit

// @f4 0x140795d00
namespace ns_AutoRegisterFactory_ctor_PathingRequestFlyOrbit {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyOrbit;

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
AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyOrbit, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_QuestPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_BSPathingRequest(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestFlyOrbit

// @f4 0x140795d50
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyOrbit {
extern const uint8_t AutoRegisterFactory_vftable_113;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_11;

struct PathingFactory {
    const void* vtable;
};

struct PathingFactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct PathingFactoryInstance {
    uint64_t field_0;
    PathingFactoryManager manager;
};

PathingFactoryInstance* BSTSingletonImplicit_QInstance_QuestPathingRequest();
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(PathingFactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   PathingFactory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_QuestPathingRequest(PathingFactoryManager* manager);

// Registers the factory with the pathing factory manager, retrying until the registration is accepted.
PathingFactory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyOrbit(PathingFactory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    PathingFactory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &AutoRegisterFactory_vftable_113;
    PathingFactoryManager* manager = &BSTSingletonImplicit_QInstance_QuestPathingRequest()->manager;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_QuestPathingRequest(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_11;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyOrbit

// @f4 0x140795e70
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyOrbit {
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
void* AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyOrbit(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyOrbit

// @f4 0x140795ec0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyOrbit {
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
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyOrbit(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyOrbit

// @f4 0x140795f10
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyOrbit {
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
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyOrbit(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyOrbit

// @f4 0x140795f60
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestFlyOrbit {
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
//   BSTDerivedCreator<PathingRequestFlyOrbit, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFlyOrbit_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestFlyOrbit

// @f4 0x140795fb0
namespace ns_PathingRequestFlyOrbit_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFlyOrbit_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_PathingRequestFlyOrbit_scalar_deleting_dtor

// @f4 0x140796010
namespace ns_BSTDerivedCreator_PathingRequestFlyOrbit_BSPathingRequest_Create {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x158];
	unsigned __int64 u160;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* PathingRequestFlyOrbit_vftable[];
void MemoryManager_UpdateInitState(void*, void*);
void PathingRequestFly_ctor_void(Result1*);

Result1* BSTDerivedCreator_PathingRequestFlyOrbit_BSPathingRequest_Create()
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	Result1* r1 = static_cast<Result1*>(MemoryManager_Instance_cbuffer.Allocate(0x168, 0, false));
	if (r1)
	{
	PathingRequestFly_ctor_void(r1);
	r1->u160 = 0;
	r1->pVtable = PathingRequestFlyOrbit_vftable;
	return r1;
	}
	return r1;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestFlyOrbit_BSPathingRequest_Create

// @f4 0x140796080
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_PathingRequestFlyOrbit_BSPathingRequest_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_PathingRequestFlyOrbit_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestFlyOrbit_BSPathingRequest_Destroy
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x142a663c0
namespace ns_init_autoRegisterPathingRequestFlyOrbit {
extern int icrc_PathingRequestFlyOrbit;
extern unsigned char autoRegisterPathingRequestFlyOrbit[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyOrbit(void*, int);
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestFlyOrbit();

void init_autoRegisterPathingRequestFlyOrbit()
{
    if (icrc_PathingRequestFlyOrbit == 0)
    {
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&icrc_PathingRequestFlyOrbit, "PathingRequestFlyOrbit", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyOrbit(autoRegisterPathingRequestFlyOrbit, icrc_PathingRequestFlyOrbit);
    atexit_atonexit(atexit_autoRegisterPathingRequestFlyOrbit);
}
}   // namespace ns_init_autoRegisterPathingRequestFlyOrbit

// @f4 0x142bbe570
namespace ns_atexit_autoRegisterPathingRequestFlyOrbit {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestFlyOrbit;

void atexit_autoRegisterPathingRequestFlyOrbit()
{
    autoRegisterPathingRequestFlyOrbit = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestFlyOrbit
