// Functions of bspathfinding/MovementMessageActivateDoor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>

// @f4 0x142534ac0
namespace ns_MovementMessageDoor_dtor {
extern "C" void* MovementMessageDoor_vftable;
extern "C" void MovementMessage_dtor(void* self);

struct RefObj {
    void* vtable;
    volatile long refCount;
};

struct Cls {
    void* vtable;
    uint64_t unk08;
    RefObj* refObj;
};

extern "C" void MovementMessageDoor_dtor(Cls* self)
{
    self->vtable = &MovementMessageDoor_vftable;
    RefObj* p = self->refObj;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    MovementMessage_dtor(self);
}
}   // namespace ns_MovementMessageDoor_dtor

// @f4 0x142534b00
namespace ns_MovementMessageDoor_Write {
struct Cls {
    uint8_t unk00[0x10];
    void* unk10;
};

extern "C" void MovementMessageDoor_Write(Cls* self, void* arg)
{
    void** vtbl = *reinterpret_cast<void***>(arg);
    bool flag = self->unk10 != nullptr;
    reinterpret_cast<void(*)(void*, uint8_t)>(vtbl[0x50 / 8])(arg, static_cast<uint8_t>(flag));
    if (flag) {
        void* p = self->unk10;
        if (p != nullptr) {
            void** pvtbl = *reinterpret_cast<void***>(p);
            int r = reinterpret_cast<int(*)(void*)>(pvtbl[1])(p);
            void** avtbl = *reinterpret_cast<void***>(arg);
            reinterpret_cast<void(*)(void*, int)>(avtbl[0x20 / 8])(arg, r);
            void* q = self->unk10;
            void** qvtbl = *reinterpret_cast<void***>(q);
            reinterpret_cast<void(*)(void*, void*)>(qvtbl[0x18 / 8])(q, arg);
        } else {
            void** avtbl = *reinterpret_cast<void***>(arg);
            reinterpret_cast<void(*)(void*, int)>(avtbl[0x20 / 8])(arg, 0);
        }
    }
}
}   // namespace ns_MovementMessageDoor_Write

// @f4 0x142534b90
namespace ns_MovementMessageDoor_Read {
// The second argument's type is a stand-in whose virtual method at vtable slot 10
// (offset 0x50) reports a flag through its out parameter.
struct DoorMessage {
    virtual void slot00() {}
    virtual void slot01() {}
    virtual void slot02() {}
    virtual void slot03() {}
    virtual void slot04() {}
    virtual void slot05() {}
    virtual void slot06() {}
    virtual void slot07() {}
    virtual void slot08() {}
    virtual void slot09() {}
    virtual void queryFlag(bool* out) {}
};

struct DoorState {
    void* unk00;
    void* unk08;
    int unk10;
};

void BSTPathingFactoryManager_Read_BSPathingDoor(DoorMessage* msg, int* state);

void MovementMessageDoor_Read(DoorState* state, DoorMessage* msg) {
    bool flag;
    msg->queryFlag(&flag);
    if (flag) {
        BSTPathingFactoryManager_Read_BSPathingDoor(msg, &state->unk10);
    }
}
}   // namespace ns_MovementMessageDoor_Read

// @f4 0x142534be0
namespace ns_MovementMessageDoor_FixupNumericID {
struct Arg;
// Takes the forwarded argument.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Handle(Arg* arg) = 0;  // vtable +0x28
};

// An object with an optional part at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Part* part;

    void MovementMessageDoor_FixupNumericID(Arg* arg);
};

// Forwards the argument to the part, if there is one.
void Owner::MovementMessageDoor_FixupNumericID(Arg* arg)
{
    if (part)
        part->Handle(arg);
}
}   // namespace ns_MovementMessageDoor_FixupNumericID

// @f4 0x142534c00
namespace ns_MovementMessageDoor_ctor_MovementMessageActivateDoor {
struct RC { unsigned int rc; RC() : rc(0) {} };
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct MovementMessageDoor : RC { virtual ~MovementMessageDoor(); W<void*> m10; MovementMessageDoor(); };
// src: RTTI
MovementMessageDoor::MovementMessageDoor() : m10(0) {}
}   // namespace ns_MovementMessageDoor_ctor_MovementMessageActivateDoor

// @f4 0x142534c20
namespace ns_MovementMessageDoor_ctor_BSTSmartPointer {
struct RefObj8 { void* vt; volatile long refCount; };
struct DoorPtr { RefObj8* p; DoorPtr(const DoorPtr& o) : p(o.p) { if (o.p) _InterlockedIncrement(&o.p->refCount); } };
class MovementMessage { public: MovementMessage() : refCount(0) {} virtual ~MovementMessage(); uint32_t refCount; };
class MovementMessageDoor : public MovementMessage { public: MovementMessageDoor(const DoorPtr& d); virtual ~MovementMessageDoor(); DoorPtr door; };
MovementMessageDoor::MovementMessageDoor(const DoorPtr& d) : door(d) {}
}   // namespace ns_MovementMessageDoor_ctor_BSTSmartPointer

// @f4 0x142534c50
namespace ns_MovementMessageApproachingDoor_ctor_MovementMessageActivateDoor {
// MovementMessageApproachingDoor_ctor_MovementMessageActivateDoor: MovementMessageApproachingDoor constructor: clears the message fields and
// installs the vtable.

class MovementMessageApproachingDoor
{
public:
    virtual ~MovementMessageApproachingDoor() {}

    MovementMessageApproachingDoor* MovementMessageApproachingDoor_ctor_MovementMessageActivateDoor();

    unsigned int type;
    void* door;
};

MovementMessageApproachingDoor* MovementMessageApproachingDoor::MovementMessageApproachingDoor_ctor_MovementMessageActivateDoor()
{
    type = 0;
    door = 0;
    this->MovementMessageApproachingDoor::~MovementMessageApproachingDoor();
    return this;
}
}   // namespace ns_MovementMessageApproachingDoor_ctor_MovementMessageActivateDoor

// @f4 0x142534c70
namespace ns_MovementMessageApproachingDoor_ctor_BSTSmartPointer {
extern uint8_t MovementMessageDoor_vftable[];
extern uint8_t MovementMessageApproachingDoor_vftable[];

uint64_t * MovementMessageApproachingDoor_ctor_BSTSmartPointer(uint64_t *argument1,int64_t *argument2)

{
  int *value1;

  *(uint32_t *)(argument1 + 1) = 0;
  *argument1 = (uint64_t)MovementMessageDoor_vftable;
  argument1[2] = *argument2;
  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    _InterlockedIncrement((long *)(value1));
  }
  *argument1 = (uint64_t)MovementMessageApproachingDoor_vftable;
  return argument1;
}
}   // namespace ns_MovementMessageApproachingDoor_ctor_BSTSmartPointer

// @f4 0x142534cb0
namespace ns_MovementMessageApproachingDoor_dtor {
extern "C" void* MovementMessageDoor_vftable;
extern "C" void MovementMessage_dtor(void* self);

struct RefObj {
    void* vtable;
    volatile long refCount;
};

struct Cls {
    void* vtable;
    uint64_t unk08;
    RefObj* refObj;
};

extern "C" void MovementMessageApproachingDoor_dtor(Cls* self)
{
    self->vtable = &MovementMessageDoor_vftable;
    RefObj* p = self->refObj;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p);
            reinterpret_cast<void(*)(void*, int)>(vt[0])(p, 1);
        }
    }
    MovementMessage_dtor(self);
}
}   // namespace ns_MovementMessageApproachingDoor_dtor

// @f4 0x142534cf0
namespace ns_MovementMessageApproachingDoor_GetType {
extern int icrc_MovementMessageActivateDoor;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageApproachingDoor_GetType()
{
    if (icrc_MovementMessageActivateDoor == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageActivateDoor, "MovementMessageApproachingDoor", 0, 0);
    }
    return icrc_MovementMessageActivateDoor;
}
}   // namespace ns_MovementMessageApproachingDoor_GetType

// @f4 0x142534d30
namespace ns_MovementMessageApproachingDoor_GetClassType {
extern int icrc_MovementMessageActivateDoor;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageApproachingDoor_GetClassType()
{
    if (icrc_MovementMessageActivateDoor == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageActivateDoor, "MovementMessageApproachingDoor", 0, 0);
    }
    return icrc_MovementMessageActivateDoor;
}
}   // namespace ns_MovementMessageApproachingDoor_GetClassType

// @f4 0x142534da0
namespace ns_MovementMessageActivateDoor_ctor {
extern uint8_t MovementMessageDoor_vftable[];
extern uint8_t MovementMessageActivateDoor_vftable_MovementMessageDoor[];
extern uint8_t MovementMessageActivateDoor_vftable_IPathFollowerAction[];

uint64_t * MovementMessageActivateDoor_ctor(uint64_t *argument1,int64_t *argument2)

{
  int *value1;

  *(uint32_t *)(argument1 + 1) = 0;
  *argument1 = (uint64_t)MovementMessageDoor_vftable;
  argument1[2] = *argument2;
  if (*argument2 != 0) {
    value1 = (int *)(*argument2 + 8);
    _InterlockedIncrement((long *)(value1));
  }
  *argument1 = (uint64_t)MovementMessageActivateDoor_vftable_MovementMessageDoor;
  argument1[3] = (uint64_t)MovementMessageActivateDoor_vftable_IPathFollowerAction;
  return argument1;
}
}   // namespace ns_MovementMessageActivateDoor_ctor

// @f4 0x142534df0
namespace ns_MovementMessageActivateDoor_dtor {
extern "C" void* MovementMessageActivateDoor_vftable_MovementMessageDoor;
extern "C" void* MovementMessageActivateDoor_vftable_IPathFollowerAction;
extern "C" void* MovementMessageDoor_vftable;
extern "C" void IPathFollowerAction_dtor(void* self);
extern "C" void MovementMessage_dtor(void* self);

struct RefObj {
    void* vtable;
    volatile long refCount;
};

struct Cls {
    void* vtable;
    uint64_t unk08;
    RefObj* refObj;
    void* vtable18;
};

extern "C" void MovementMessageActivateDoor_dtor(Cls* self)
{
    self->vtable = &MovementMessageActivateDoor_vftable_MovementMessageDoor;
    self->vtable18 = &MovementMessageActivateDoor_vftable_IPathFollowerAction;
    IPathFollowerAction_dtor(reinterpret_cast<uint8_t*>(self) + 0x18);
    RefObj* ref = self->refObj;
    self->vtable = &MovementMessageDoor_vftable;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(ref);
            reinterpret_cast<void(__fastcall*)(RefObj*, int)>(vt[0])(ref, 1);
        }
    }
    MovementMessage_dtor(self);
}
}   // namespace ns_MovementMessageActivateDoor_dtor

// @f4 0x142534e50
namespace ns_MovementMessageActivateDoor_GetType {
extern int icrc_MovementMessageActivateDoor_2;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageActivateDoor_GetType()
{
    if (icrc_MovementMessageActivateDoor_2 == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageActivateDoor_2, "MovementMessageActivateDoor", 0, 0);
    }
    return icrc_MovementMessageActivateDoor_2;
}
}   // namespace ns_MovementMessageActivateDoor_GetType

// @f4 0x142534e90
namespace ns_MovementMessageActivateDoor_GetClassType {
extern int icrc_MovementMessageActivateDoor_2;
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);

int MovementMessageActivateDoor_GetClassType()
{
    if (icrc_MovementMessageActivateDoor_2 == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageActivateDoor_2, "MovementMessageActivateDoor", 0, 0);
    }
    return icrc_MovementMessageActivateDoor_2;
}
}   // namespace ns_MovementMessageActivateDoor_GetClassType

// @f4 0x142534ed0
namespace ns_MovementMessageActivateDoor_GetPathFollowerActionInterface {
struct Obj {
    char m_pad[1];
};
Obj* MovementMessageActivateDoor_GetPathFollowerActionInterface(Obj* self) { return self ? (Obj*)((char*)self + 0x18) : 0; }
}   // namespace ns_MovementMessageActivateDoor_GetPathFollowerActionInterface

// @f4 0x142534ef0
namespace ns_MovementMessageActivateDoor_Init {
// src: PC_PDB_2019 0x142534ef0

// The parameters the path follower hands to the door action each update: where
// it is, the path it walks and how far along that path it has come.
extern const float NiPoint3_ZERO;
extern const float NiPoint3_ZERO_y;
extern const float NiPoint3_ZERO_z;
extern const float real_3f800000;

class NiPoint3A
{
public:
	float x;
	float y;
	float z;
	float pad;
};

class BSPathingSolution
{
public:
	bool FindPointOnPath(float afParameter, float afDistance, bool abFromStart,
	                     float& arfParameter, NiPoint3A& arPoint, float afTime) const;
};

class BSPathingRequest;

template <class T>
class BSTSmartPointer
{
public:
	operator T*() const
	{
		return m_pObject;
	}

	T* operator->() const
	{
		return m_pObject;
	}

	T* m_pObject;   // +0x0
};

struct PathFollowerStateUpdateData
{
	NiPoint3A CurrentLocation;                              // +0x00
	NiPoint3A CurrentEuler;                                 // +0x10
	BSTSmartPointer<BSPathingRequest> spRequest;            // +0x20
	BSTSmartPointer<BSPathingSolution> spPath;              // +0x28
	const void* rMovementState;                             // +0x30
	void* pRegisterInterface;                               // +0x38
	const NiPoint3A* rCurrentPointOnPath;                   // +0x40
	const float fCurrentParameter;                          // +0x48
	const float fDistanceToGoal;                            // +0x4c
	const float fTimeDelta;                                 // +0x50
};

// The moving thing the door watches: the speed it reports decides whether the
// action is worth running this frame.
class IMovementSpeedSource
{
public:
	virtual void Unk_00();
	virtual void Unk_08();
	virtual void Unk_10();
	virtual void Unk_18();
	virtual void Unk_20();
	virtual void Unk_28();
	virtual void Unk_30();
	virtual void Unk_38();
	virtual void Unk_40();
	virtual void Unk_48();
	virtual void Unk_50();
	virtual void Unk_58();
	virtual void Unk_60();
	virtual void Unk_68();
	virtual float GetSpeed();
};

// The door the message was sent for: the message part first, the path follower
// action it answers through 0x18 bytes in.
class MovementMessageDoor
{
public:
	virtual void Unk_00();

	void* m_pUnk08;                         // +0x08
	IMovementSpeedSource* m_pMover;         // +0x10
};

class IPathFollowerAction
{
public:
	virtual bool Init(const PathFollowerStateUpdateData& arUpdateData, float afNodeParameter,
	                  float& arfOutPrepareParameter);
	virtual bool Prepare(const PathFollowerStateUpdateData& arUpdateData, float afNodeParameter,
	                     float& arfOutPrepareParameter);
};

class MovementMessageActivateDoor : public MovementMessageDoor, public IPathFollowerAction
{
public:
	virtual bool Init(const PathFollowerStateUpdateData& arUpdateData, float afNodeParameter,
	                  float& arfOutPrepareParameter);
};

bool MovementMessageActivateDoor::Init(const PathFollowerStateUpdateData& arUpdateData,
                                       float afNodeParameter, float& arfOutPrepareParameter)
{
	float fSpeed = 0.0f;
	if (m_pMover)
		fSpeed = m_pMover->GetSpeed();

	bool bMoving = fSpeed > 0.0f;
	if (bMoving)
	{
		NiPoint3A kPoint;
		kPoint.x = NiPoint3_ZERO;
		kPoint.y = NiPoint3_ZERO_y;
		kPoint.z = NiPoint3_ZERO_z;
		arUpdateData.spPath->FindPointOnPath(afNodeParameter, fSpeed, false,
		                                     arfOutPrepareParameter, kPoint, real_3f800000);
		if (arUpdateData.fCurrentParameter > arfOutPrepareParameter)
			arfOutPrepareParameter = arUpdateData.fCurrentParameter;
	}
	return bMoving;
}
}   // namespace ns_MovementMessageActivateDoor_Init

// @f4 0x142534fd0
namespace ns_MovementMessageActivateDoor_Prepare {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;
extern uint8_t IMovementMessageInterface_TypeString;

extern "C" void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
extern "C" void* MemoryManager_Allocate(uint64_t* heap, uint64_t size, uint32_t alignment, bool aligned);
extern "C" float IMovementState_DenormalizeSpeed(void* target, float value);

struct Task {
    virtual void Release(int flags) = 0;
    long refCount;
};

struct SourceObject {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual float unk70() = 0;
};

struct Slot {
    SourceObject* source;
};

struct FoundObject {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10(Task** task) = 0;
};

struct Finder {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual FoundObject* unk18(void* filter) = 0;
};

struct FloatSource {
    virtual void unk00() = 0;
    virtual float unk08() = 0;
};

struct Provider {
    uint8_t unk00[0x100];
    FloatSource* source;
};

struct Context {
    uint8_t unk00[0x20];
    Provider* provider;
    uint8_t unk28[0x08];
    void* callbackTarget;
    Finder* finder;
};

extern "C" Task* MovementMessageApproachingDoor_ctor_BSTSmartPointer(void* memory, Slot* owner);

bool MovementMessageActivateDoor_Prepare(Slot* slot, Context* context, float* out)
{
    Slot* owner = slot - 1;
    SourceObject* source = owner->source;
    if (source)
    {
        if (source->unk70() > 0.0f)
        {
            Finder* finder = context->finder;
            if (finder)
            {
                FoundObject* found = finder->unk18(&IMovementMessageInterface_TypeString);
                if (found)
                {
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, 0, false);
                    Task* task;
                    if (memory)
                    {
                        task = MovementMessageApproachingDoor_ctor_BSTSmartPointer(memory, owner);
                        if (task)
                            _InterlockedIncrement(&task->refCount);
                    }
                    else
                        task = 0;
                    Task* local = task;
                    if (local)
                        _InterlockedIncrement(&local->refCount);
                    found->unk10(&local);
                    if (local)
                    {
                        Task* dying = local;
                        if (_InterlockedDecrement(&dying->refCount) == 0)
                            dying->Release(1);
                    }
                    if (task && _InterlockedDecrement(&task->refCount) == 0)
                        task->Release(1);
                }
            }
        }
        else
        {
            *out = 0.0f;
            return true;
        }
        float value = context->provider->source->unk08();
        *out = IMovementState_DenormalizeSpeed(context->callbackTarget, value);
        return true;
    }
    *out = 0.0f;
    return true;
}
}   // namespace ns_MovementMessageActivateDoor_Prepare

// @f4 0x142535140
namespace ns_MovementMessageActivateDoor_Execute {
// src: REASONED copies the selected field to the output and reports success.
bool CopyDwordAt48ToOutput0(const void*, const uint32_t* fields, uint32_t* output) {
    output[0] = fields[18];
    return true;
}
}   // namespace ns_MovementMessageActivateDoor_Execute

// @f4 0x142535150
namespace ns_BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessageApproachingDoor {
struct Counted {
    void* vtable;
    volatile long refCount;
};

// Copies a reference-counted pointer into the target and adds a reference to the object it points to; returns the target.
Counted** BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessageApproachingDoor(Counted** target, Counted* const* source)
{
    *target = *source;
    if (*source) {
        _InterlockedIncrement(&(*source)->refCount);
    }
    return target;
}
}   // namespace ns_BSTSmartPointer_MovementMessage_BSTSmartPointerIntrusiveRefCount_ctor_MovementMessageApproachingDoor

// @f4 0x142535170
namespace ns_AutoRegisterCreator_ctor_MovementMessageActivateDoor {
class MovementMessage;
class MovementMessageActivateDoor;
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
template <class Base, uint32_t Size>
class BSTSmartPointerPathingFactoryManager
{
public:
    uint64_t             unk00;
    CreatorMap creators; // 0x08
};

typedef BSTSmartPointerPathingFactoryManager<MovementMessage, 64> MessageFactory;

MessageFactory* BSTSingletonImplicit_QInstance_MovementMessage(); // the movement message factory

// src: RTTI
template <class Creator, class Factory>
class AutoRegisterFactory
{
public:
    // Registers this creator with the factory under the given key.
    AutoRegisterFactory(const BSFixedString& key)
    {
        AutoRegisterFactory* self = this;
        BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(&BSTSingletonImplicit_QInstance_MovementMessage()->creators, key, &self);
    }
    virtual ~AutoRegisterFactory() {}
};

typedef AutoRegisterFactory<BSTDerivedCreator<MovementMessageActivateDoor, MovementMessage>, MessageFactory> DoorRegisterFactory;

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(CreatorMap* creators, const BSFixedString& key, DoorRegisterFactory** creator);

// src: RTTI
template <class Derived, class Factory>
class AutoRegisterCreator : public DoorRegisterFactory
{
public:
    AutoRegisterCreator(const BSFixedString& key);
    virtual ~AutoRegisterCreator() {}
};

// Constructor: registers the activate-door message creator.
template <>
AutoRegisterCreator<MovementMessageActivateDoor, MessageFactory>::AutoRegisterCreator(const BSFixedString& key) :
    DoorRegisterFactory(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementMessageActivateDoor

// @f4 0x1425351c0
namespace ns_AutoRegisterFactory_ctor_MovementMessageActivateDoor {
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class MovementMessage;
class MovementMessageActivateDoor;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(uint32_t& key, IBSTCreator<MovementMessage>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementMessage();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementMessageActivateDoor, MovementMessage >, BSTSmartPointerPathingFactoryManager<MovementMessage, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<MovementMessage>* creator = this;
    BSTSingletonImplicit_QInstance_MovementMessage()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint_IBSTCreator_MovementMessageActorCollision_2(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementMessageActivateDoor

// @f4 0x142535210
namespace ns_AutoRegisterPathing_ctor_MovementMessageActivateDoor {
extern const uint8_t AutoRegisterFactory_vftable_MovementMessageActivateDoor;
extern const uint8_t AutoRegisterPathing_vftable_MovementMessageActivateDoor;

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
Factory* AutoRegisterPathing_ctor_MovementMessageActivateDoor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &AutoRegisterFactory_vftable_MovementMessageActivateDoor;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance_MovementMessage()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_IBSTCreator_MovementMessage_MovementMessageActorCollision(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash_MovementMessage(manager);
    }
    factory->vtable = &AutoRegisterPathing_vftable_MovementMessageActivateDoor;
    return factory;
}
}   // namespace ns_AutoRegisterPathing_ctor_MovementMessageActivateDoor

// @f4 0x142535380
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageActivateDoor {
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

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementMessageActivateDoor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterCreator_scalar_deleting_dtor_MovementMessageActivateDoor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementMessageActivateDoor

// @f4 0x1425353d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageActivateDoor {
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

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementMessageActivateDoor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterFactory_scalar_deleting_dtor_MovementMessageActivateDoor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementMessageActivateDoor

// @f4 0x142535420
namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageActivateDoor {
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

	void* AutoRegisterPathing_scalar_deleting_dtor_MovementMessageActivateDoor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementMessage>::AutoRegisterPathing_scalar_deleting_dtor_MovementMessageActivateDoor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathing_scalar_deleting_dtor_MovementMessageActivateDoor

// @f4 0x142535470
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessageActivateDoor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const IBSTCreator_MovementMessage_vftable[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

struct ActivateDoorMessageCreator
{
    const void* dispatch;

    ActivateDoorMessageCreator* BSTDerivedCreator_scalar_deleting_dtor_MovementMessageActivateDoor(uint32_t deleteFlags);
};

ActivateDoorMessageCreator* ActivateDoorMessageCreator::BSTDerivedCreator_scalar_deleting_dtor_MovementMessageActivateDoor(uint32_t deleteFlags)
{
    dispatch = IBSTCreator_MovementMessage_vftable;
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementMessageActivateDoor

// @f4 0x1425354c0
namespace ns_MovementMessageActivateDoor_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;struct Allocator{void MemoryManager_UpdateInitState(int*);void MemoryManager_Deallocate(void*,bool);};extern Allocator MemoryManager_Instance_cbuffer;
extern void* MovementMessageActivateDoor_vftable_MovementMessageDoor[];extern void* MovementMessageActivateDoor_vftable_IPathFollowerAction[];extern void* MovementMessageDoor_vftable[];
struct Ref{virtual void DeleteThis(unsigned);long count;};
struct Part{void* vtable;void IPathFollowerAction_dtor();};
struct Object{void* vtable;void* field08;Ref* ref;Part part;void MovementMessage_dtor();Object* MovementMessageActivateDoor_scalar_deleting_dtor(unsigned);};
Object* Object::MovementMessageActivateDoor_scalar_deleting_dtor(unsigned flags){vtable=MovementMessageActivateDoor_vftable_MovementMessageDoor;part.vtable=MovementMessageActivateDoor_vftable_IPathFollowerAction;part.IPathFollowerAction_dtor();Ref* p=ref;vtable=MovementMessageDoor_vftable;if(p && !_InterlockedDecrement(&p->count))p->DeleteThis(1);MovementMessage_dtor();if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(this,false);}return this;}
}   // namespace ns_MovementMessageActivateDoor_scalar_deleting_dtor

// @f4 0x142535560
namespace ns_MovementMessageApproachingDoor_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MovementMessageDoor_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* MovementMessage_dtor(void*);

void* MovementMessageApproachingDoor_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = MovementMessageDoor_vftable;
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value->vf0(1);
        }
    }
    MovementMessage_dtor(apArg1);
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
}   // namespace ns_MovementMessageApproachingDoor_scalar_deleting_dtor

// @f4 0x1425355e0
namespace ns_MovementMessageDoor_scalar_deleting_dtor {
extern "C" void MovementMessage_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* lock, void* flag);
extern "C" void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// The movement message vtable.
// src: RTTI (?7MovementMessageDoor)
extern "C" void* MovementMessageDoor_vftable[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer[];

// A reference counted object whose DeleteThis is the first virtual.
// src: reasoned name
struct RefCounted {
    virtual void DeleteThis(uint32_t flags);  // slot 0
    volatile long refCount;                   // +0x08
};

// The movement message door object.
// src: reasoned name
struct MovementMessageDoor {
    void* vtable;            // +0x00
    char pad8[8];
    RefCounted* payload;     // +0x10
};

// Destroys the door message, releasing its payload and freeing the memory.
// src: reasoned name
void* DeleteMovementMessageDoor(MovementMessageDoor* self, uint32_t flags)
{
    *reinterpret_cast<void**>(self) = MovementMessageDoor_vftable;
    RefCounted* payload = self->payload;
    if (payload != NULL) {
        if (_InterlockedDecrement(&payload->refCount) == 0)
            payload->DeleteThis(1);
    }
    MovementMessage_dtor(self);
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_MovementMessageDoor_scalar_deleting_dtor

// @f4 0x142535670
namespace ns_BSTDerivedCreator_MovementMessageActivateDoor_MovementMessage_Create {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

struct Header
{
    Header() throw() : unk08(0) {}
    uint32_t unk08;
};

struct Tail
{
    Tail() throw() : unk10(0) {}
    uint64_t unk10;
};

class __declspec(novtable) MovementMessage : public Header
{
public:
    virtual void v0() {}
};

class __declspec(novtable) MovementMessageDoor : public MovementMessage
{
public:
    MovementMessageDoor() throw() : unk10(0) {}
    virtual void v1() {}
    uint64_t unk10;
};

class __declspec(novtable) IPathFollowerAction
{
public:
    virtual void a0() {}
};

class MovementMessageActivateDoor : public MovementMessageDoor, public IPathFollowerAction
{
public:
    MovementMessageActivateDoor() throw() {}
    virtual void v0() {}
    virtual void v1() {}
    virtual void a0() {}
};

class Creator
{
public:
    MovementMessage* BSTDerivedCreator_MovementMessageActivateDoor_MovementMessage_Create();
};

MovementMessage* Creator::BSTDerivedCreator_MovementMessageActivateDoor_MovementMessage_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* memory = ((MemoryManager*)&MemoryManager_Instance_cbuffer)->Allocate(0x20, 0, false);
    MovementMessageActivateDoor* object = memory ? new (memory) MovementMessageActivateDoor() : 0;
    return object;
}
}   // namespace ns_BSTDerivedCreator_MovementMessageActivateDoor_MovementMessage_Create

// @f4 0x1425356e0
#pragma push_macro("MovementMessage_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_MovementMessageActivateDoor_MovementMessage_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementMessage_DESTRUCTOR_DECLARED
#define MovementMessage_DESTRUCTOR_DECLARED
class MovementMessage {
public:
    virtual ~MovementMessage();
};
#endif

void BSTDerivedCreator_MovementMessageActivateDoor_MovementMessage_Destroy(void*, MovementMessage* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_MovementMessageActivateDoor_MovementMessage_Destroy
#pragma pop_macro("MovementMessage_DESTRUCTOR_DECLARED")

// @f4 0x142535700
namespace ns_BSTSmartPointerIntrusiveRefCount_MovementMessageApproachingDoor_Release {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_MovementMessageApproachingDoor_Release(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_MovementMessageApproachingDoor_Release

// @f4 0x142b3c3c0
namespace ns_init_DEG_15_MovementMessageActivateDoor {
extern float DEG_1_MovementMessageActivateDoor;
extern float real_41700000;
extern float DEG_15_MovementMessageActivateDoor;

void init_DEG_15_MovementMessageActivateDoor()
{
	DEG_15_MovementMessageActivateDoor = real_41700000 * DEG_1_MovementMessageActivateDoor;
}
}   // namespace ns_init_DEG_15_MovementMessageActivateDoor

// @f4 0x142b3c3e0
namespace ns_init_DEG_1_MovementMessageActivateDoor {
extern float DEG_TO_RAD_MovementMessageActivateDoor;
extern float DEG_1_MovementMessageActivateDoor;

void init_DEG_1_MovementMessageActivateDoor()
{
    DEG_1_MovementMessageActivateDoor = DEG_TO_RAD_MovementMessageActivateDoor;
}
}   // namespace ns_init_DEG_1_MovementMessageActivateDoor

// @f4 0x142b3c400
namespace ns_init_autoRegisterMovementMessageActivateDoor {
extern int icrc_MovementMessageActivateDoor_2;
extern unsigned char autoRegisterMovementMessageActivateDoor[];
void BSCRC32_GenerateCRC_char_ForceCaseMode(void*, const char*, int, int);
void AutoRegisterPathing_ctor_MovementMessageActivateDoor(void*, int);
void atexit_atonexit(void (*)());
void atexit_autoRegisterMovementMessageActivateDoor();

void init_autoRegisterMovementMessageActivateDoor()
{
    if (icrc_MovementMessageActivateDoor_2 == 0)
    {
        BSCRC32_GenerateCRC_char_ForceCaseMode(&icrc_MovementMessageActivateDoor_2, "MovementMessageActivateDoor", 0, 0);
    }
    AutoRegisterPathing_ctor_MovementMessageActivateDoor(autoRegisterMovementMessageActivateDoor, icrc_MovementMessageActivateDoor_2);
    atexit_atonexit(atexit_autoRegisterMovementMessageActivateDoor);
}
}   // namespace ns_init_autoRegisterMovementMessageActivateDoor

// @f4 0x142b3c450
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementMessageActivateDoor {
extern float DEG_15_MovementMessageActivateDoor;
extern float fMaxAngleToConsiderForwardC_MovementMessageActivateDoor;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementMessageActivateDoor()
{
    fMaxAngleToConsiderForwardC_MovementMessageActivateDoor = DEG_15_MovementMessageActivateDoor;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementMessageActivateDoor

// @f4 0x142b3c470
namespace ns_init_Movement_Constants_fSmallAngleS_MovementMessageActivateDoor {
extern float DEG_1_MovementMessageActivateDoor;
extern float fSmallAngleS_MovementMessageActivateDoor;

void init_Movement_Constants_fSmallAngleS_MovementMessageActivateDoor()
{
    fSmallAngleS_MovementMessageActivateDoor = DEG_1_MovementMessageActivateDoor;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementMessageActivateDoor

// @f4 0x142b3c490
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementMessageActivateDoor {
extern float DEG_1_MovementMessageActivateDoor;
extern float fSmallAngleSpeedS_MovementMessageActivateDoor;

void init_Movement_Constants_fSmallAngleSpeedS_MovementMessageActivateDoor()
{
    fSmallAngleSpeedS_MovementMessageActivateDoor = DEG_1_MovementMessageActivateDoor;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementMessageActivateDoor

// @f4 0x142c03160
namespace ns_atexit_autoRegisterMovementMessageActivateDoor {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementMessage_vftable;
extern void* autoRegisterMovementMessageActivateDoor;

void atexit_autoRegisterMovementMessageActivateDoor()
{
    autoRegisterMovementMessageActivateDoor = &IBSTCreator_MovementMessage_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementMessageActivateDoor
