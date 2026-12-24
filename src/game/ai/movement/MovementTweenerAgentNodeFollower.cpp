// Functions of game/ai/movement/MovementTweenerAgentNodeFollower in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140f3edd0
namespace ns_MovementTweenerAgentNodeFollower_lambda_3763db3e_ctor {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* MovementTweenerAgentNodeFollower_lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}
}   // namespace ns_MovementTweenerAgentNodeFollower_lambda_3763db3e_ctor

// @f4 0x140f3edf0
namespace ns_MovementTweenerAgentNodeFollower_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool MovementTweenerAgentNodeFollower_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::MovementTweenerAgentNodeFollower_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_MovementTweenerAgentNodeFollower_lambda_3763db3e_operator_call

// @f4 0x140f3ee30
namespace ns_MovementTweenerAgentNodeFollower_lambda_3917b636_ctor {
// MovementTweenerAgentNodeFollower_lambda_3917b636_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self { int value; };
Self* MovementTweenerAgentNodeFollower_lambda_3917b636_ctor(Self* self, Self* other) {
    self->value = other->value;
    return self;
}
}   // namespace ns_MovementTweenerAgentNodeFollower_lambda_3917b636_ctor

// @f4 0x140f3ee40
namespace ns_MovementTweenerAgentNodeFollower_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool MovementTweenerAgentNodeFollower_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MovementTweenerAgentNodeFollower_lambda_3917b636_operator_call

// @f4 0x140f3ee90
namespace ns_MovementTweenerAgentNodeFollower_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementTweenerAgentNodeFollower_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_MovementTweenerAgentNodeFollower_lambda_4b841932_operator_call

// @f4 0x140f3ef40
namespace ns_MovementTweenerAgentNodeFollower_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    Object2* m28; // +0x28
    uint8_t pad30[0x8];
    Object3* m38; // +0x38
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char ITweenerNodeFollowerSetup_vftable[];
extern unsigned char MovementTweenerAgentNodeFollower_vftable_MovementAgent[];
extern unsigned char MovementTweenerAgentNodeFollower_vftable_IMovementTweenerAgent[];
extern unsigned char MovementTweenerAgentNodeFollower_vftable[];
extern unsigned char ITweenerNodeFollowerSetup_TypeString[];
void IMovementInterface_dtor(void*);
void MovementTweenerAgent_dtor(void*);

void MovementTweenerAgentNodeFollower_dtor(Object* apArg1)
{
    apArg1->m0 = MovementTweenerAgentNodeFollower_vftable_MovementAgent;
    apArg1->m18 = MovementTweenerAgentNodeFollower_vftable_IMovementTweenerAgent;
    apArg1->m20 = MovementTweenerAgentNodeFollower_vftable;
    if (apArg1->m28 != 0)
    {
        apArg1->m28->vf4(ITweenerNodeFollowerSetup_TypeString);
        apArg1->m28 = 0;
    }
    if (apArg1->m38 != 0)
    {
        Object3* value2 = apArg1->m38;
        long count0 = _InterlockedDecrement((long*)&apArg1->m38->m8);
        if (count0 == 0)
        {
            value2->vf1();
        }
    }
    apArg1->m20 = ITweenerNodeFollowerSetup_vftable;
    IMovementInterface_dtor(&apArg1->m20);
    MovementTweenerAgent_dtor(apArg1);
}
}   // namespace ns_MovementTweenerAgentNodeFollower_dtor

// @f4 0x140f3efd0
namespace ns_MovementTweenerAgentNodeFollower_Activate {
struct Form
{
    void* dispatch;
    uint64_t formMetadata;
    uint32_t flags;
    uint32_t formId;
    uint16_t fileIndex;
    uint8_t type;
    uint8_t recordState[5];
};

struct ReferenceCount
{
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long count;

    void AddReference() { _InterlockedIncrement(&count); }

    void Release()
    {
        if ((_InterlockedDecrement(&count) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct Actor : Form
{
    ReferenceCount references;
};

struct FormSource
{
    virtual void Release() = 0;
    virtual uint32_t GetFormId() = 0;
};

struct ActorHandle
{
    uint32_t value;
};

struct ActorBinding
{
    void* dispatch;
    void* bindingOwner;
    FormSource* source;
    uint8_t sourceState[0x18];
    uint32_t formId;
    uint32_t handle;
};

Form* TESForm_GetFormByNumericID(uint32_t formId);
ActorHandle* Actor_GetActorHandle(Actor* actor, ActorHandle* handle);

void MovementTweenerAgentNodeFollower_Activate(ActorBinding* binding)
{
    binding->formId = binding->source->GetFormId();
    Form* form = TESForm_GetFormByNumericID(binding->formId);
    if (form && form->type == 0x41)
    {
        Actor* actor = static_cast<Actor*>(form);
        actor->references.AddReference();
        ActorHandle handle;
        binding->handle = Actor_GetActorHandle(actor, &handle)->value;
        actor->references.Release();
    }
}
}   // namespace ns_MovementTweenerAgentNodeFollower_Activate

// @f4 0x140f3f050
namespace ns_MovementTweenerAgentNodeFollower_RegisterWithController {
struct Holder
{
    uint8_t unknown000[0x20];
    uint8_t unknown020;
    uint8_t unknown021[0x7];
    void* unknown028;
};

class Listener
{
public:
    virtual void unknown000();
    virtual void unknown008(const unsigned char* global, uint8_t* field);
};

extern unsigned char ITweenerNodeFollowerSetup_TypeString[];

void MovementTweenerAgentNodeFollower_RegisterWithController(Holder* holder, Listener* listener)
{
    holder->unknown028 = listener;
    listener->unknown008(ITweenerNodeFollowerSetup_TypeString, &holder->unknown020);
}
}   // namespace ns_MovementTweenerAgentNodeFollower_RegisterWithController

// @f4 0x140f3f080
namespace ns_MovementTweenerAgentNodeFollower_UnregisterWithController {
// src: reasoned layout from this function: the held object (slot 4 takes a key)
class KeyedReleaseTarget {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04(const void* key);
};

// src: reasoned layout from this function: the owner (the held object at +0x28)
struct KeyedReleaseOwner {
    uint8_t unk00[0x28];
    KeyedReleaseTarget* target;   // 28
};

extern uint8_t ITweenerNodeFollowerSetup_TypeString;   // the key

// src: the function's name is not known. Passes ITweenerNodeFollowerSetup_TypeString to the held object's slot 4 and forgets the object.
void MovementTweenerAgentNodeFollower_UnregisterWithController(KeyedReleaseOwner* owner)
{
    if (owner->target) {
        owner->target->v04(&ITweenerNodeFollowerSetup_TypeString);
        owner->target = 0;
    }
}
}   // namespace ns_MovementTweenerAgentNodeFollower_UnregisterWithController

// @f4 0x140f3f0c0
namespace ns_MovementTweenerAgentNodeFollower_GetAgentType {
extern int S2_MovementTweenerAgentNodeFollower;
extern unsigned char typeString_MovementTweenerAgentNodeFollower[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementTweenerAgentNodeFollower_QClassAgentType_typeString();

void* MovementTweenerAgentNodeFollower_GetAgentType()
{
    if ((S2_MovementTweenerAgentNodeFollower & 1) == 0)
    {
        S2_MovementTweenerAgentNodeFollower = S2_MovementTweenerAgentNodeFollower | 1;
        BSFixedString_ctor_char(typeString_MovementTweenerAgentNodeFollower, "Node Follower");
        atexit_atonexit(atexit_MovementTweenerAgentNodeFollower_QClassAgentType_typeString);
    }
    return typeString_MovementTweenerAgentNodeFollower;
}
}   // namespace ns_MovementTweenerAgentNodeFollower_GetAgentType

// @f4 0x140f3f120
namespace ns_MovementTweenerAgentNodeFollower_QClassAgentType {
extern int S2_MovementTweenerAgentNodeFollower;
extern unsigned char typeString_MovementTweenerAgentNodeFollower[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementTweenerAgentNodeFollower_QClassAgentType_typeString();

void* MovementTweenerAgentNodeFollower_QClassAgentType()
{
    if ((S2_MovementTweenerAgentNodeFollower & 1) == 0)
    {
        S2_MovementTweenerAgentNodeFollower = S2_MovementTweenerAgentNodeFollower | 1;
        BSFixedString_ctor_char(typeString_MovementTweenerAgentNodeFollower, "Node Follower");
        atexit_atonexit(atexit_MovementTweenerAgentNodeFollower_QClassAgentType_typeString);
    }
    return typeString_MovementTweenerAgentNodeFollower;
}
}   // namespace ns_MovementTweenerAgentNodeFollower_QClassAgentType

// @f4 0x140f3f180
namespace ns_MovementTweenerAgentNodeFollower_GetAgentSaveType {
unsigned char MovementTweenerAgentNodeFollower_GetAgentSaveType()
{
    return 0x8d;
}
}   // namespace ns_MovementTweenerAgentNodeFollower_GetAgentSaveType

// @f4 0x140f3f190
namespace ns_MovementTweenerAgentNodeFollower_QClassAgentSaveType {
// Returns a fixed one-byte code.
unsigned char MovementTweenerAgentNodeFollower_QClassAgentSaveType()
{
    return 0x8D;
}
}   // namespace ns_MovementTweenerAgentNodeFollower_QClassAgentSaveType

// @f4 0x140f3f360
namespace ns_MovementTweenerAgentNodeFollower_SaveGame {
class MovementTweenerAgentNodeFollower;

// src: RTTI (slot 11 of MovementTweenerAgentNodeFollower's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementTweenerAgentNodeFollower_SaveGame(MovementTweenerAgentNodeFollower* object)
{
}
}   // namespace ns_MovementTweenerAgentNodeFollower_SaveGame

// @f4 0x140f3f370
namespace ns_MovementTweenerAgentNodeFollower_LoadGame {
class MovementTweenerAgentNodeFollower;

// src: RTTI (slot 12 of MovementTweenerAgentNodeFollower's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementTweenerAgentNodeFollower_LoadGame(MovementTweenerAgentNodeFollower* object)
{
}
}   // namespace ns_MovementTweenerAgentNodeFollower_LoadGame

// @f4 0x140f3f380
namespace ns_MovementTweenerAgentNodeFollower_lambda_d66c3b52_ctor {
// MovementTweenerAgentNodeFollower_lambda_d66c3b52_ctor: copy dword from arg2 to arg1, return arg1.
// src: reasoned â€” load/store/return-this shape (L42).
struct Self { int value; };
Self* MovementTweenerAgentNodeFollower_lambda_d66c3b52_ctor(Self* self, Self* other) {
    self->value = other->value;
    return self;
}
}   // namespace ns_MovementTweenerAgentNodeFollower_lambda_d66c3b52_ctor

// @f4 0x140f3f390
namespace ns_MovementTweenerAgentNodeFollower_lambda_d66c3b52_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool MovementTweenerAgentNodeFollower_lambda_d66c3b52_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MovementTweenerAgentNodeFollower_lambda_d66c3b52_operator_call

// @f4 0x140f3f410
namespace ns_MovementTweenerAgentNodeFollower_lambda_11862429_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool MovementTweenerAgentNodeFollower_lambda_11862429_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_MovementTweenerAgentNodeFollower_lambda_11862429_operator_call

// @f4 0x140f3f4a0
namespace ns_MovementTweenerAgentNodeFollower_lambda_aad54531_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool MovementTweenerAgentNodeFollower_lambda_aad54531_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_MovementTweenerAgentNodeFollower_lambda_aad54531_operator_call

// @f4 0x140f3f4c0
namespace ns_MovementTweenerAgentNodeFollower_lambda_aad54531_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool MovementTweenerAgentNodeFollower_lambda_aad54531_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_MovementTweenerAgentNodeFollower_lambda_aad54531_helper_func_cdecl

// @f4 0x140f3f510
namespace ns_MovementTweenerAgentNodeFollower_lambda_72dab89c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementTweenerAgentNodeFollower_lambda_72dab89c_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_MovementTweenerAgentNodeFollower_lambda_72dab89c_operator_call

// @f4 0x140f3f560
namespace ns_MovementTweenerAgentNodeFollower_lambda_72dab89c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool MovementTweenerAgentNodeFollower_lambda_72dab89c_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_MovementTweenerAgentNodeFollower_lambda_72dab89c_helper_func_cdecl

// @f4 0x140f3f5c0
namespace ns_AutoRegisterCreator_ctor_MovementTweenerAgentNodeFollower {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementTweenerAgentNodeFollower;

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
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementTweenerAgentNodeFollower

// @f4 0x140f3f610
namespace ns_AutoRegisterFactory_ctor_MovementTweenerAgentNodeFollower {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementTweenerAgentNodeFollower;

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
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementTweenerAgentNodeFollower

// @f4 0x140f3f660
namespace ns_AutoRegisterMovementAgentCreator_MovementTweenerAgentNodeFollower_ctor {
class MovementAgent;
class MovementTweenerAgentNodeFollower;
class BSFixedString;

// src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator;

// The key-to-creator map; its layout is not known yet.
struct CreatorMap
{
    uint64_t unk00;
};

// src: RTTI
template <class Key, class Base, uint32_t Size>
class BSTCreateFactoryManager
{
public:
    uint64_t             unk00;
    CreatorMap creators; // 0x08
};

typedef BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> AgentFactory;

AgentFactory* BSTSingletonImplicit_QInstance_MovementAgent(); // the movement message factory

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    // Registers this creator with the factory under the given key.
    AutoRegisterFactory(const BSFixedString& key)
    {
        AutoRegisterFactory* self = this;
        BSTScatterTableBase_SetAtImpl_MovementAgent(&BSTSingletonImplicit_QInstance_MovementAgent()->creators, key, &self);
    }
    virtual ~AutoRegisterFactory() {}
};

typedef AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, AgentFactory> FollowerRegisterFactory;

void BSTScatterTableBase_SetAtImpl_MovementAgent(CreatorMap* creators, const BSFixedString& key, FollowerRegisterFactory** creator);

void MovementAgent_RegisterSaveType(bool flag, const BSFixedString& key) throw(); // records the agent's flag

// src: RTTI
template <class Agent>
class AutoRegisterMovementAgentCreator : public FollowerRegisterFactory
{
public:
    AutoRegisterMovementAgentCreator(const BSFixedString& key, bool flag);
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// Constructor: registers the node-follower agent creator and records its flag.
template <>
AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>::AutoRegisterMovementAgentCreator(const BSFixedString& key, bool flag) :
    FollowerRegisterFactory(key)
{
    MovementAgent_RegisterSaveType(flag, key);
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementTweenerAgentNodeFollower_ctor

// @f4 0x140f3f760
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerAgentNodeFollower {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementTweenerAgentNodeFollower;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementTweenerAgentNodeFollower@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementTweenerAgentNodeFollower

// @f4 0x140f3f7b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentNodeFollower {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementTweenerAgentNodeFollower;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementTweenerAgentNodeFollower

// @f4 0x140f3f800
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementTweenerAgentNodeFollower {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementTweenerAgentNodeFollower;

template <class TDerived, class TManager> struct AutoRegisterCreator;

template <class TCreator, class TManager> class AutoRegisterFactory;

template <class T> struct AutoRegisterMovementAgentCreator;

template <class TKey, class TBase, int N> class BSTCreateFactoryManager;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementTweenerAgentNodeFollower@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementTweenerAgentNodeFollower@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower> : public AutoRegisterCreator<MovementTweenerAgentNodeFollower, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementTweenerAgentNodeFollower>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementTweenerAgentNodeFollower

// @f4 0x140f3f850
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementTweenerAgentNodeFollower {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementTweenerAgentNodeFollower;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementTweenerAgentNodeFollower@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementTweenerAgentNodeFollower

// @f4 0x140f3f8a0
namespace ns_ITweenerNodeFollowerSetup_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (ITweenerNodeFollowerSetup, vtable slot 0 is its scalar deleting destructor)
class ITweenerNodeFollowerSetup
{
public:
	virtual ~ITweenerNodeFollowerSetup() { IMovementInterface_dtor(this); }

	void* ITweenerNodeFollowerSetup_scalar_deleting_dtor(unsigned int flags);
};

void* ITweenerNodeFollowerSetup::ITweenerNodeFollowerSetup_scalar_deleting_dtor(unsigned int flags)
{
	this->ITweenerNodeFollowerSetup::~ITweenerNodeFollowerSetup();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_ITweenerNodeFollowerSetup_scalar_deleting_dtor

// @f4 0x140f3f900
namespace ns_MovementTweenerAgentNodeFollower_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementTweenerAgentNodeFollower;

void MovementTweenerAgentNodeFollower_dtor(MovementTweenerAgentNodeFollower* object);  // MovementTweenerAgentNodeFollower's destructor

// src: RTTI (slot 0 of MovementTweenerAgentNodeFollower's vtable, .?AVMovementTweenerAgentNodeFollower@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementTweenerAgentNodeFollower* object, unsigned int flags)
{
    MovementTweenerAgentNodeFollower_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_MovementTweenerAgentNodeFollower_scalar_deleting_dtor

// @f4 0x140f3f960
namespace ns_BSTDerivedCreator_MovementTweenerAgentNodeFollower_MovementAgent_Create {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, unsigned, bool);

class __declspec(novtable) MovementAgent {
public:
    virtual ~MovementAgent();
    unsigned char agentData[16];
};
class __declspec(novtable) IMovementTweenerAgent {
public:
    virtual ~IMovementTweenerAgent();
};
class __declspec(novtable) ITweenerNodeFollowerSetup {
public:
    virtual ~ITweenerNodeFollowerSetup();
};
class MovementTweenerAgent;
void MovementTweenerAgent_ctor(MovementTweenerAgent*) throw();
class __declspec(novtable) MovementTweenerAgent : public MovementAgent, public IMovementTweenerAgent {
public:
    MovementTweenerAgent() { MovementTweenerAgent_ctor(this); }
};
struct BSReadWriteLock {
    unsigned uiWriterThread;
    volatile unsigned uiLock;
    BSReadWriteLock() {}
};
BSReadWriteLock BSReadWriteLock_ctor() throw();
extern unsigned BSUntypedPointerHandle_21_5_hNull;
class IMovementControllerRegisterInterface;
class NiAVObject;
class Actor;
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
    unsigned value;
public:
    BSUntypedPointerHandle() : value(BSUntypedPointerHandle_21_5_hNull) {}
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
template <class T> class NiPointer {
    T* ptr;
public:
    NiPointer() : ptr(0) {}
};
class MovementTweenerAgentNodeFollower : public MovementTweenerAgent, public ITweenerNodeFollowerSetup {
    IMovementControllerRegisterInterface* pRegisterInterface;
    unsigned MyID;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    NiPointer<NiAVObject> spNodeToFollow;
    BSReadWriteLock Lock;
public:
    virtual ~MovementTweenerAgentNodeFollower();
    MovementTweenerAgentNodeFollower() : pRegisterInterface(0), MyID(0), Lock(BSReadWriteLock_ctor()) {}
};

template <class Base> class IBSTCreator {
public:
    virtual ~IBSTCreator();
    virtual Base* Create() const = 0;
};
template <class Derived, class Base> class BSTDerivedCreator : public IBSTCreator<Base> {
public:
    virtual Base* Create() const;
};

template <>
// src: PC_PDB_2019 0x140f3f960
MovementAgent* BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>::Create() const
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(MovementTweenerAgentNodeFollower), 0, false);
    return new (storage) MovementTweenerAgentNodeFollower;
}
}   // namespace ns_BSTDerivedCreator_MovementTweenerAgentNodeFollower_MovementAgent_Create

// @f4 0x140f3fa00
namespace ns_BSTDerivedCreator_MovementTweenerAgentNodeFollower_MovementAgent_Destroy {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementTweenerAgentNodeFollower;

template <class TDerived, class TBase> struct BSTDerivedCreator;

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVMovementAgent@@)
class MovementAgent : public BSIntrusiveRefCounted {
public:
    virtual ~MovementAgent() {}
};

// src: RTTI (slot 2 of BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementTweenerAgentNodeFollower, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_MovementTweenerAgentNodeFollower_MovementAgent_Destroy

// @f4 0x142aafdf0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementTweenerAgentNodeFollower {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementTweenerAgentNodeFollower();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementTweenerAgentNodeFollower() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementTweenerAgentNodeFollower);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementTweenerAgentNodeFollower

// @f4 0x142aafe20
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MovementTweenerAgentNodeFollower {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MovementTweenerAgentNodeFollower()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MovementTweenerAgentNodeFollower

// @f4 0x142aafe30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAgentNodeFollower {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAgentNodeFollower();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAgentNodeFollower()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAgentNodeFollower);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAgentNodeFollower

// @f4 0x142aafe40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementTweenerAgentNodeFollower {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementTweenerAgentNodeFollower();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementTweenerAgentNodeFollower()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementTweenerAgentNodeFollower);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementTweenerAgentNodeFollower

// @f4 0x142aafe50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementTweenerAgentNodeFollower {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementTweenerAgentNodeFollower();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementTweenerAgentNodeFollower()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementTweenerAgentNodeFollower);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementTweenerAgentNodeFollower

// @f4 0x142aafe60
namespace ns_init_ITweenerNodeFollowerSetup_TypeString {
class BSFixedString;

extern BSFixedString ITweenerNodeFollowerSetup_TypeString;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_ITweenerNodeFollowerSetup_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeITweenerNodeFollowerSetupFixedString()
{
    BSFixedString_ctor_char(&ITweenerNodeFollowerSetup_TypeString, "ITweenerNodeFollowerSetup");
    atexit_atonexit(atexit_ITweenerNodeFollowerSetup_TypeString);
}
}   // namespace ns_init_ITweenerNodeFollowerSetup_TypeString

// @f4 0x142aafe90
namespace ns_init_DEG_15_MovementTweenerAgentNodeFollower {
extern float DEG_1_MovementTweenerAgentNodeFollower;
extern float real_41700000;
extern float DEG_15_MovementTweenerAgentNodeFollower;

void init_DEG_15_MovementTweenerAgentNodeFollower()
{
	DEG_15_MovementTweenerAgentNodeFollower = real_41700000 * DEG_1_MovementTweenerAgentNodeFollower;
}
}   // namespace ns_init_DEG_15_MovementTweenerAgentNodeFollower

// @f4 0x142aafeb0
namespace ns_init_DEG_1_MovementTweenerAgentNodeFollower {
extern float DEG_TO_RAD_MovementTweenerAgentNodeFollower;
extern float DEG_1_MovementTweenerAgentNodeFollower;

void init_DEG_1_MovementTweenerAgentNodeFollower()
{
    DEG_1_MovementTweenerAgentNodeFollower = DEG_TO_RAD_MovementTweenerAgentNodeFollower;
}
}   // namespace ns_init_DEG_1_MovementTweenerAgentNodeFollower

// @f4 0x142aafed0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MovementTweenerAgentNodeFollower {
extern unsigned char EmptyIdentifierSC_MovementTweenerAgentNodeFollower[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MovementTweenerAgentNodeFollower()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_MovementTweenerAgentNodeFollower, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MovementTweenerAgentNodeFollower

// @f4 0x142ab0000
namespace ns_init_bhkConvert_fBS2HkScaleSC_MovementTweenerAgentNodeFollower {
extern float fHk2BSScaleSC_MovementTweenerAgentNodeFollower;
extern float fBS2HkScaleSC_MovementTweenerAgentNodeFollower;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_MovementTweenerAgentNodeFollower()
{
    fBS2HkScaleSC_MovementTweenerAgentNodeFollower = 1.0f / fHk2BSScaleSC_MovementTweenerAgentNodeFollower;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MovementTweenerAgentNodeFollower

// @f4 0x142ab0020
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerAgentNodeFollower {
extern float DEG_15_MovementTweenerAgentNodeFollower;
extern float fMaxAngleToConsiderForwardC_MovementTweenerAgentNodeFollower;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerAgentNodeFollower()
{
    fMaxAngleToConsiderForwardC_MovementTweenerAgentNodeFollower = DEG_15_MovementTweenerAgentNodeFollower;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementTweenerAgentNodeFollower

// @f4 0x142ab0040
namespace ns_init_Movement_Constants_fSmallAngleS_MovementTweenerAgentNodeFollower {
extern float DEG_1_MovementTweenerAgentNodeFollower;
extern float fSmallAngleS_MovementTweenerAgentNodeFollower;

void init_Movement_Constants_fSmallAngleS_MovementTweenerAgentNodeFollower()
{
    fSmallAngleS_MovementTweenerAgentNodeFollower = DEG_1_MovementTweenerAgentNodeFollower;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementTweenerAgentNodeFollower

// @f4 0x142ab0060
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerAgentNodeFollower {
extern float DEG_1_MovementTweenerAgentNodeFollower;
extern float fSmallAngleSpeedS_MovementTweenerAgentNodeFollower;

void init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerAgentNodeFollower()
{
    fSmallAngleSpeedS_MovementTweenerAgentNodeFollower = DEG_1_MovementTweenerAgentNodeFollower;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementTweenerAgentNodeFollower

// @f4 0x142ab0080
namespace ns_init_bhkConvert_vBS2HkScaleSC_MovementTweenerAgentNodeFollower {
extern float fBS2HkScaleSC_MovementTweenerAgentNodeFollower;
extern float vBS2HkScaleSC_MovementTweenerAgentNodeFollower;
extern float vBS2HkScaleSC_m128_f32_1_MovementTweenerAgentNodeFollower;
extern float vBS2HkScaleSC_m128_f32_2_MovementTweenerAgentNodeFollower;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_MovementTweenerAgentNodeFollower()
{
    vBS2HkScaleSC_MovementTweenerAgentNodeFollower = fBS2HkScaleSC_MovementTweenerAgentNodeFollower;
    vBS2HkScaleSC_m128_f32_1_MovementTweenerAgentNodeFollower = fBS2HkScaleSC_MovementTweenerAgentNodeFollower;
    vBS2HkScaleSC_m128_f32_2_MovementTweenerAgentNodeFollower = fBS2HkScaleSC_MovementTweenerAgentNodeFollower;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MovementTweenerAgentNodeFollower

// @f4 0x142ab00b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_MovementTweenerAgentNodeFollower {
extern float fHk2BSScaleSC_MovementTweenerAgentNodeFollower;
extern float vHk2BSScaleSC_MovementTweenerAgentNodeFollower;
extern float vHk2BSScaleSC_m128_f32_1_MovementTweenerAgentNodeFollower;
extern float vHk2BSScaleSC_m128_f32_2_MovementTweenerAgentNodeFollower;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_MovementTweenerAgentNodeFollower()
{
    vHk2BSScaleSC_MovementTweenerAgentNodeFollower = fHk2BSScaleSC_MovementTweenerAgentNodeFollower;
    vHk2BSScaleSC_m128_f32_1_MovementTweenerAgentNodeFollower = fHk2BSScaleSC_MovementTweenerAgentNodeFollower;
    vHk2BSScaleSC_m128_f32_2_MovementTweenerAgentNodeFollower = fHk2BSScaleSC_MovementTweenerAgentNodeFollower;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MovementTweenerAgentNodeFollower

// @f4 0x142be5720
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementTweenerAgentNodeFollower {
// Dynamic atexit destructor for singleton reference counting // src: PDB 1.10.155

extern unsigned char BSTSingletonSDMBase_pinstanceS_Pathing[];

struct SingletonEntry
{
	uint64_t *vtable;
	volatile long refCount;
};

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementTweenerAgentNodeFollower(void)
{
	int i = 0x1fffff;
	uint64_t **pSingleton = (uint64_t **)&BSTSingletonSDMBase_pinstanceS_Pathing[-0x10];
	pSingleton += 2;
	do
	{
		pSingleton -= 2;
		SingletonEntry *pEntry = (SingletonEntry *)*pSingleton;
		if (pEntry != 0 && (_InterlockedDecrement(&pEntry->refCount) & 0x3ff) == 0)
		{
			((void(__fastcall *)(SingletonEntry *))pEntry->vtable[1])(pEntry);
		}
		--i;
	}
	while (i >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementTweenerAgentNodeFollower

// @f4 0x142be5780
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAgentNodeFollower {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAgentNodeFollower()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_MovementTweenerAgentNodeFollower

// @f4 0x142be5790
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementTweenerAgentNodeFollower {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementTweenerAgentNodeFollower()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_MovementTweenerAgentNodeFollower

// @f4 0x142be57a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementTweenerAgentNodeFollower {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementTweenerAgentNodeFollower()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_MovementTweenerAgentNodeFollower

// @f4 0x142be57b0
namespace ns_atexit_ITweenerNodeFollowerSetup_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char ITweenerNodeFollowerSetup_TypeString;
void BSFixedString_dtor(void *object);

void atexit_ITweenerNodeFollowerSetup_TypeString() { BSFixedString_dtor(&ITweenerNodeFollowerSetup_TypeString); }
}   // namespace ns_atexit_ITweenerNodeFollowerSetup_TypeString

// @f4 0x142be57c0
namespace ns_atexit_autoRegisterMovementTweenerAgentNodeFollower {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementTweenerAgentNodeFollower;

void atexit_autoRegisterMovementTweenerAgentNodeFollower()
{
    autoRegisterMovementTweenerAgentNodeFollower = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementTweenerAgentNodeFollower

// @f4 0x142be57d0
namespace ns_atexit_MovementTweenerAgentNodeFollower_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementTweenerAgentNodeFollower;
void BSFixedString_dtor(void *object);

void atexit_MovementTweenerAgentNodeFollower_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementTweenerAgentNodeFollower); }
}   // namespace ns_atexit_MovementTweenerAgentNodeFollower_QClassAgentType_typeString
