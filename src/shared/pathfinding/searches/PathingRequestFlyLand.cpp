// Functions of shared/pathfinding/searches/PathingRequestFlyLand in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "BSTArray.h"
#include <float.h>
#include <atomic>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include <type_traits>
#include <stdint.h>

// @f4 0x140794f40
namespace ns_PathingRequestFlyLand_ctor {
extern uint8_t PathingRequestFlyLand_vftable[];
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern void PathingRequestFly_ctor(void);

uint64_t * PathingRequestFlyLand_ctor(uint64_t *argument1)
{
  PathingRequestFly_ctor();
  *argument1 = reinterpret_cast<uint64_t>(PathingRequestFlyLand_vftable);
  *(uint32_t *)(argument1 + 0x2c) = 0;
  *(float *)((int64_t)argument1 + 0x164) = NiPoint3_ZERO;
  *(float *)(argument1 + 0x2d) = NiPoint3_ZERO_y;
  *(float *)((int64_t)argument1 + 0x16c) = NiPoint3_ZERO_z;
  argument1[0x2e] = 0;
  *(uint32_t *)(argument1 + 0x2f) = 0;
  *(uint16_t *)((int64_t)argument1 + 0x17c) = 1;
  *(uint8_t *)((int64_t)argument1 + 0x17e) = 0;
  return argument1;
}
}   // namespace ns_PathingRequestFlyLand_ctor

// @f4 0x140794fc0
namespace ns_PathingRequestFlyLand_ctor_2 {
extern "C" void PathingRequestFly_ctor_2(void* self, void* other);
extern "C" uint8_t PathingRequestFlyLand_vftable[];

struct Cls {
    uint8_t unk00[0x160];
    uint32_t unk160;
    uint32_t unk164;
    uint32_t unk168;
    uint32_t unk16c;
    uint32_t unk170;
    uint32_t unk174;
    uint32_t unk178;
    uint16_t unk17c;
    uint8_t unk17e;
};

extern "C" Cls* PathingRequestFlyLand_ctor_2(Cls* self, Cls* other)
{
    PathingRequestFly_ctor_2(self, other);
    void* vtbl = PathingRequestFlyLand_vftable;
    *reinterpret_cast<void**>(self) = vtbl;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk160 = 0;
    self->unk164 = other->unk164;
    self->unk168 = other->unk168;
    self->unk16c = other->unk16c;
    self->unk170 = other->unk170;
    self->unk174 = other->unk174;
    self->unk178 = other->unk178;
    self->unk17c = other->unk17c;
    self->unk17e = other->unk17e;
    return self;
}
}   // namespace ns_PathingRequestFlyLand_ctor_2

// @f4 0x140795060
namespace ns_PathingRequestFlyLand_operator_assign {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlyLand_operator_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace ns_PathingRequestFlyLand_operator_assign

// @f4 0x140795090
namespace ns_PathingRequestFlyLand_CopyTo {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x164];
	unsigned int u164;
	unsigned int u168;
	unsigned int u16c;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned short u17c;
	unsigned char u17e;
};

struct Arg1
{
	char pad00[0x164];
	unsigned int u164;
	unsigned int u168;
	unsigned int u16c;
	unsigned int u170;
	unsigned int u174;
	unsigned int u178;
	unsigned short u17c;
	unsigned char u17e;
};

void PathingRequestFly_CopyTo();

void PathingRequestFlyLand_CopyTo(Object* apThis, Arg1* apArg1)
{
	apArg1->u164 = apThis->u164;
	apArg1->u168 = apThis->u168;
	apArg1->u16c = apThis->u16c;
	apArg1->u170 = apThis->u170;
	apArg1->u174 = apThis->u174;
	apArg1->u178 = apThis->u178;
	apArg1->u17c = (unsigned short)apThis->u17c;
	apArg1->u17e = (unsigned char)apThis->u17e;
	PathingRequestFly_CopyTo();
}
}   // namespace ns_PathingRequestFlyLand_CopyTo

// @f4 0x140795100
namespace ns_PathingRequestFlyLand_GetType {
extern int icrc_PathingRequestFlyLand;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestFlyLand_GetType()
{
    if (icrc_PathingRequestFlyLand == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFlyLand, "PathingRequestFlyLand", 0, 0);
    }
    return icrc_PathingRequestFlyLand;
}
}   // namespace ns_PathingRequestFlyLand_GetType

// @f4 0x140795140
namespace ns_PathingRequestFlyLand_GetClassType {
extern int icrc_PathingRequestFlyLand;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int PathingRequestFlyLand_GetClassType()
{
    if (icrc_PathingRequestFlyLand == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFlyLand, "PathingRequestFlyLand", 0, 0);
    }
    return icrc_PathingRequestFlyLand;
}
}   // namespace ns_PathingRequestFlyLand_GetClassType

// @f4 0x140795180
namespace ns_PathingRequestFlyLand_Write {
class SaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05();
    virtual void WriteUInt16(uint16_t value);
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void WriteUInt8(uint8_t value);
    virtual void WriteFormID(uint32_t formID);
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const uint32_t* handle, TESObjectREFR** result);

struct PackageData {
    void PathingRequestFlyLand_Write(SaveStream* stream);
    void PathingRequestFly_Write(SaveStream* stream);

    uint8_t unk00[0x160];
    uint32_t targetHandle;
    float x;
    float y;
    float z;
    uint32_t count;
    float minRange;
    float maxRange;
    uint16_t flags;
    uint8_t type;
};

// Saves the package data including the target's form ID.
void PackageData::PathingRequestFlyLand_Write(SaveStream* stream) {
    PathingRequestFly_Write(stream);
    stream->WriteFloat(x);
    stream->WriteFloat(y);
    stream->WriteFloat(z);
    stream->WriteUInt32(count);
    stream->WriteFloat(minRange);
    stream->WriteFloat(maxRange);
    stream->WriteUInt16(flags);
    stream->WriteUInt8(type);
    TESObjectREFR* target = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&targetHandle, &target);
    TESObjectREFR* held = target;
    uint32_t formID = 0;
    if (held) {
        formID = held->iFormID;
    }
    stream->WriteFormID(formID);
    if (held) {
        static_cast<BSHandleRefObject*>(held)->DecRefCount();
    }
}
}   // namespace ns_PathingRequestFlyLand_Write

// @f4 0x1407953f0
namespace ns_PathingRequestFlyLand_lambda_bb38a8cf_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathingRequestFlyLand_lambda_bb38a8cf_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_PathingRequestFlyLand_lambda_bb38a8cf_operator_call

// @f4 0x140795470
namespace ns_PathingRequestFlyLand_lambda_8d964cbf_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool PathingRequestFlyLand_lambda_8d964cbf_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_PathingRequestFlyLand_lambda_8d964cbf_operator_call

// @f4 0x140795500
namespace ns_PathingRequestFlyLand_lambda_fbfc1bff_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PathingRequestFlyLand_lambda_fbfc1bff_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PathingRequestFlyLand_lambda_fbfc1bff_operator_call

// @f4 0x140795550
namespace ns_PathingRequestFlyLand_lambda_fbfc1bff_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool PathingRequestFlyLand_lambda_fbfc1bff_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_PathingRequestFlyLand_lambda_fbfc1bff_helper_func_cdecl

// @f4 0x1407955d0
namespace ns_PathingRequestFlyLand_lambda_9d1c293b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool PathingRequestFlyLand_lambda_9d1c293b_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_PathingRequestFlyLand_lambda_9d1c293b_operator_call

// @f4 0x1407955f0
namespace ns_PathingRequestFlyLand_lambda_9d1c293b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool PathingRequestFlyLand_lambda_9d1c293b_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_PathingRequestFlyLand_lambda_9d1c293b_helper_func_cdecl

// @f4 0x140795630
namespace ns_BSPathingStreamRead_ReadEnum_LANDING_TYPE {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_LANDING_TYPE(Source* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_LANDING_TYPE

// @f4 0x140795670
namespace ns_AutoRegisterCreator_ctor_PathingRequestFlyLand {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyLand;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingRequestFlyLand, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestFlyLand, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_PathingRequestFlyLand

// @f4 0x1407956c0
namespace ns_AutoRegisterFactory_ctor_PathingRequestFlyLand {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyLand;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BSPathingRequest();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance_BSPathingRequest()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_QuestPathingRequest_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_PathingRequestFlyLand

// @f4 0x140795710
namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyLand {
extern const uint8_t AutoRegisterFactory_vftable_PathingRequestFlyLand;
extern const uint8_t AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestFlyLand;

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

FactoryInstance* BSTSingletonImplicit_QInstance_BSPathingRequest();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt_QuestPathingRequest(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash_BSPathingRequest_64(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyLand(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &AutoRegisterFactory_vftable_PathingRequestFlyLand;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_BSPathingRequest()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_BSPathingRequest_64(manager);
    }
    factory->vtable = &AutoRegisterSmartPtrDerivedPathingType_vftable_PathingRequestFlyLand;
    return factory;
}
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyLand

// @f4 0x140795830
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyLand {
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
//   AutoRegisterCreator<PathingRequestFlyLand, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* AutoRegisterCreator_PathingRequestFlyLand_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_PathingRequestFlyLand

// @f4 0x140795880
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyLand {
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
void* AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyLand(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_PathingRequestFlyLand

// @f4 0x1407958d0
namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyLand {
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
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyLand(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_dtor_PathingRequestFlyLand

// @f4 0x140795920
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestFlyLand {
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
//   BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFlyLand_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_PathingRequestFlyLand

// @f4 0x140795970
namespace ns_PathingRequestFlyLand_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFlyLand_scalar_deleting_dtor(void* apArg1, int apArg2)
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
}   // namespace ns_PathingRequestFlyLand_scalar_deleting_dtor

// @f4 0x1407959d0
namespace ns_BSTDerivedCreator_PathingRequestFlyLand_BSPathingRequest_Create {
class MemoryManager;
class PathingRequestFlyLand;
class BSPathingRequest;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern PathingRequestFlyLand* PathingRequestFlyLand_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual PathingRequestFlyLand* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
PathingRequestFlyLand* BSTDerivedCreator<PathingRequestFlyLand, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x180;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return PathingRequestFlyLand_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestFlyLand_BSPathingRequest_Create

// @f4 0x140795a20
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_PathingRequestFlyLand_BSPathingRequest_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_PathingRequestFlyLand_BSPathingRequest_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_PathingRequestFlyLand_BSPathingRequest_Destroy
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140795a40
namespace ns_BSPathingStream_Trait_unsigned_short_Read {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
};


void BSPathingStream_Trait_unsigned_short_Read(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s6();
    return;
}
}   // namespace ns_BSPathingStream_Trait_unsigned_short_Read

// @f4 0x140795a50
namespace ns_BSPathingStream_Trait_unsigned_short_Write {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
};


void BSPathingStream_Trait_unsigned_short_Write(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s6();
    return;
}
}   // namespace ns_BSPathingStream_Trait_unsigned_short_Write

// @f4 0x142a66360
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PathingRequestFlyLand {
extern unsigned char EmptyIdentifierSC_PathingRequestFlyLand[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_PathingRequestFlyLand()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_PathingRequestFlyLand, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_PathingRequestFlyLand

// @f4 0x142a66370
namespace ns_init_autoRegisterPathingRequestFlyLand {
extern int icrc_PathingRequestFlyLand;
extern unsigned char autoRegisterPathingRequestFlyLand[];
void AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyLand(void*, int);
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterPathingRequestFlyLand();

void init_autoRegisterPathingRequestFlyLand()
{
    if (icrc_PathingRequestFlyLand == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_PathingRequestFlyLand, "PathingRequestFlyLand", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor_PathingRequestFlyLand(autoRegisterPathingRequestFlyLand, icrc_PathingRequestFlyLand);
    atexit_atonexit(atexit_autoRegisterPathingRequestFlyLand);
}
}   // namespace ns_init_autoRegisterPathingRequestFlyLand

// @f4 0x142bbe4e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PathingRequestFlyLand {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_PathingRequestFlyLand

// @f4 0x142bbe560
namespace ns_atexit_autoRegisterPathingRequestFlyLand {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_BSPathingRequest_vftable;
extern void* autoRegisterPathingRequestFlyLand;

void atexit_autoRegisterPathingRequestFlyLand()
{
    autoRegisterPathingRequestFlyLand = &IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterPathingRequestFlyLand
