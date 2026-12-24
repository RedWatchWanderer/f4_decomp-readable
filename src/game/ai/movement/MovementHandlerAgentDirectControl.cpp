// Functions of game/ai/movement/MovementHandlerAgentDirectControl in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140f37bd0
namespace ns_MovementHandlerAgentDirectControl_ctor {
class __declspec(novtable) MovementAgent {
public:
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};

class __declspec(novtable) IMovementHandlerAgent {
public:
    virtual void Handle() = 0;
};

class __declspec(novtable) HandlerAgentBase_MovementHandlerAgent_ctor
    : public MovementAgent, public IMovementHandlerAgent {
public:
    HandlerAgentBase_MovementHandlerAgent_ctor() throw();
};

struct Position {
    float x;
    float y;
    float z;
    Position() {}
    Position(const float& a, const float& b, const float& c) : x(a), y(b), z(c) {}
    void Set(const float& a, const float& b, const float& c) { x = a; y = b; z = c; }
};

struct BSSpinLock_BSReadWriteLock_ctor : BSSpinLock {
    BSSpinLock_BSReadWriteLock_ctor() throw();
};

#pragma pack(push, 4)
struct ZeroBlock {
    ZeroBlock() throw() : a(0), b(0), c(0) {}
    uint64_t a;
    uint32_t b;
    uint64_t c;
};
#pragma pack(pop)

extern const float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;

class MovementHandlerAgentDirectControl : public HandlerAgentBase_MovementHandlerAgent_ctor { // src: named vtables
public:
    MovementHandlerAgentDirectControl();
    virtual void Update();
    virtual void Handle();

private:
    Position first;                     // 0x20
    uint32_t firstTag;                  // 0x2c
    Position second;                    // 0x30
    ZeroBlock zeros;          // 0x3c
    BSSpinLock_BSReadWriteLock_ctor lock;                    // 0x50
    Position third;                     // 0x58
    uint32_t thirdTag;                  // 0x64
    Position fourth;                    // 0x68
};

MovementHandlerAgentDirectControl::MovementHandlerAgentDirectControl()
    : first(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z), firstTag(0),
      second(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z)
{
    third.Set(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
    thirdTag = 0;
    fourth.Set(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
}
}   // namespace ns_MovementHandlerAgentDirectControl_ctor

// @f4 0x140f37d00
namespace ns_MovementHandlerAgentDirectControl_RegisterWithController {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    void* unk48;
};

void MovementHandlerAgentDirectControl_RegisterWithController(UnkObject* self, void* value) {
    self->unk48 = value;
}
}   // namespace ns_MovementHandlerAgentDirectControl_RegisterWithController

// @f4 0x140f37d10
namespace ns_MovementHandlerAgentDirectControl_UnregisterWithController {
struct Obj {
    char m_pad_0x0[0x48];
    void* m_value;
};

void MovementHandlerAgentDirectControl_UnregisterWithController(Obj* self) { if (self->m_value) self->m_value = 0; }
}   // namespace ns_MovementHandlerAgentDirectControl_UnregisterWithController

// @f4 0x140f37d30
namespace ns_MovementHandlerAgentDirectControl_Init {
struct Object;
class Type1_10;

struct Member20_Object
{
	char data[0xc];
};

struct Member30_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Type1_10* p10;
	char pad18[0x8];
	Member20_Object k20;
	float f2c;
	Member30_Object k30;
};

class Type1_10
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual float V5();
	virtual void V6();
	virtual void V7();
	virtual void V8(void*);
	virtual void V9(void*);
};

float IMovementState_NormalizeSpeed(Type1_10*, float);

void MovementHandlerAgentDirectControl_Init(Object* apThis)
{
	apThis->p10->V9(&apThis->k20);
	float r1 = apThis->p10->V5();
	float r2 = IMovementState_NormalizeSpeed(apThis->p10, r1);
	Type1_10* v0 = apThis->p10;
	apThis->f2c = r2;
	v0->V8(&apThis->k30);
}
}   // namespace ns_MovementHandlerAgentDirectControl_Init

// @f4 0x140f37d80
namespace ns_MovementHandlerAgentDirectControl_GetAgentType {
extern int S2_MovementHandlerAgentDirectControl;
extern unsigned char typeString_MovementHandlerAgentDirectControl[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentDirectControl_QClassAgentType_typeString();

void* MovementHandlerAgentDirectControl_GetAgentType()
{
    if ((S2_MovementHandlerAgentDirectControl & 1) == 0)
    {
        S2_MovementHandlerAgentDirectControl = S2_MovementHandlerAgentDirectControl | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentDirectControl, "Direct Control");
        atexit_atonexit(atexit_MovementHandlerAgentDirectControl_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentDirectControl;
}
}   // namespace ns_MovementHandlerAgentDirectControl_GetAgentType

// @f4 0x140f37de0
namespace ns_MovementHandlerAgentDirectControl_QClassAgentType {
extern int S2_MovementHandlerAgentDirectControl;
extern unsigned char typeString_MovementHandlerAgentDirectControl[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentDirectControl_QClassAgentType_typeString();

void* MovementHandlerAgentDirectControl_QClassAgentType()
{
    if ((S2_MovementHandlerAgentDirectControl & 1) == 0)
    {
        S2_MovementHandlerAgentDirectControl = S2_MovementHandlerAgentDirectControl | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentDirectControl, "Direct Control");
        atexit_atonexit(atexit_MovementHandlerAgentDirectControl_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentDirectControl;
}
}   // namespace ns_MovementHandlerAgentDirectControl_QClassAgentType

// @f4 0x140f37e40
namespace ns_MovementHandlerAgentDirectControl_GetAgentSaveType {
uint8_t MovementHandlerAgentDirectControl_GetAgentSaveType()
{
    return 0x84;
}
}   // namespace ns_MovementHandlerAgentDirectControl_GetAgentSaveType

// @f4 0x140f37e50
namespace ns_MovementHandlerAgentDirectControl_QClassAgentSaveType {
uint8_t MovementHandlerAgentDirectControl_QClassAgentSaveType()
{
    return 0x84;
}
}   // namespace ns_MovementHandlerAgentDirectControl_QClassAgentSaveType

// @f4 0x140f38090
namespace ns_MovementHandlerAgentDirectControl_UpdateLargeDelta {
class MovementHandlerAgentDirectControl;

// src: RTTI (slot 3 of MovementHandlerAgentDirectControl's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementHandlerAgentDirectControl_UpdateLargeDelta(MovementHandlerAgentDirectControl* object)
{
}
}   // namespace ns_MovementHandlerAgentDirectControl_UpdateLargeDelta

// @f4 0x140f380a0
namespace ns_MovementHandlerAgentDirectControl_GetMovementDirectionEuler {
struct BSReadWriteLock
{
    uint32_t threadID;
    uint32_t lockValue;

    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

// Holds a read lock for its lifetime.
struct BSAutoReadLock
{
    BSReadWriteLock* lock;

    BSAutoReadLock(BSReadWriteLock* l) : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoReadLock()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
};

struct LockedData
{
    uint64_t unk00;
};

struct LockedOwner
{
    uint8_t unk00[0x20];
    LockedData data;
    uint8_t unk28[0x28];
    BSReadWriteLock lock;

    LockedData* MovementHandlerAgentDirectControl_GetMovementDirectionEuler();
};

LockedData* LockedOwner::MovementHandlerAgentDirectControl_GetMovementDirectionEuler()
{
    BSAutoReadLock locker(&lock);
    return &data;
}
}   // namespace ns_MovementHandlerAgentDirectControl_GetMovementDirectionEuler

// @f4 0x140f380e0
namespace ns_MovementHandlerAgentDirectControl_GetMovementSpeed {
struct SpinLock
{
    uint32_t ownerThread;
    uint32_t depth;
};

void BSReadWriteLock_LockForRead(SpinLock* lock);
void BSReadWriteLock_UnlockRead(SpinLock* lock);

struct LockedScope
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        BSReadWriteLock_LockForRead(target);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct State
{
    uint8_t inheritedState[0x2c];
    float value;
    uint8_t synchronizedState[0x20];
    SpinLock lock;
};

float MovementHandlerAgentDirectControl_GetMovementSpeed(State* state)
{
    LockedScope scope;
    scope.Enter(&state->lock);
    float value = state->value;
    scope.Leave();
    return value;
}
}   // namespace ns_MovementHandlerAgentDirectControl_GetMovementSpeed

// @f4 0x140f38130
namespace ns_MovementHandlerAgentDirectControl_GetMovementRotationSpeed {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw(); // locks for reading
    void BSReadWriteLock_UnlockRead() throw(); // unlocks for reading
    uint64_t unk00;
};

// Holds a read lock for a scope.
struct ReadLocker
{
    ReadLocker(BSReadWriteLock* lock) : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~ReadLocker()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
    BSReadWriteLock* lock;
};

// Reasoned: an object whose data at 0x30 is guarded by the lock at 0x50.
struct MovementHandlerAgentDirectControl_GetMovementRotationSpeed_Owner
{
    void* MovementHandlerAgentDirectControl_GetMovementRotationSpeed();

    uint8_t                   unk00[0x30];
    uint8_t                   data[0x20]; // 0x30
    BSReadWriteLock lock;       // 0x50
};

// Waits for any writer by taking the read lock once, then returns the data.
void* MovementHandlerAgentDirectControl_GetMovementRotationSpeed_Owner::MovementHandlerAgentDirectControl_GetMovementRotationSpeed()
{
    {
        ReadLocker locker(&lock);
    }
    return data;
}
}   // namespace ns_MovementHandlerAgentDirectControl_GetMovementRotationSpeed

// @f4 0x140f38170
namespace ns_MovementHandlerAgentDirectControl_SetMovementDirection {
void BSReadWriteLock_LockForWrite(void* object);
void BSReadWriteLock_UnlockWrite(void* object);

struct ScopedLock
{
    ScopedLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~ScopedLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockWrite(held);
    }

    void* held;
};

struct SourceData
{
    uint32_t x;
    uint32_t y;
    uint32_t z;

    SourceData& operator=(const SourceData& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

struct TargetObject
{
    char pad00[0x20];
    SourceData current;
    char pad2c[0x10];
    uint32_t flags;
    char pad40[0x10];
    void* unk50;
    SourceData saved;
};

void MovementHandlerAgentDirectControl_SetMovementDirection(TargetObject* self, const SourceData* source)
{
    ScopedLock lock((void*)&self->unk50);

    self->current = *source;
    self->saved = *source;
    self->flags = 0;
}
}   // namespace ns_MovementHandlerAgentDirectControl_SetMovementDirection

// @f4 0x140f381e0
namespace ns_MovementHandlerAgentDirectControl_SetMovementSpeed {
struct BSReadWriteLock {
  void UnlockWrite();
};
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *lock);

class ScopedWriteLock {
public:
  explicit ScopedWriteLock(BSReadWriteLock *lock) : lock_(lock) {
    BSReadWriteLock_LockForWrite(lock_);
  }
  ~ScopedWriteLock() {
    if (lock_)
      lock_->UnlockWrite();
  }

private:
  BSReadWriteLock *lock_;
};

// src: reasoned update of two scalar values protected by a write lock.
void SetLockedScalarPair(void *object, float value) {
  uint8_t *data = static_cast<uint8_t *>(object);
  ScopedWriteLock guard(reinterpret_cast<BSReadWriteLock *>(data + 0x50));
  *reinterpret_cast<uint32_t *>(data + 0x40) = 0;
  *reinterpret_cast<float *>(data + 0x2C) = value;
  *reinterpret_cast<float *>(data + 0x64) = value;
}
}   // namespace ns_MovementHandlerAgentDirectControl_SetMovementSpeed

// @f4 0x140f38240
namespace ns_MovementHandlerAgentDirectControl_SetRotationSpeed {
// Read/write lock used by the object at +0x50.  src: RTTI (BSReadWriteLock)
struct BSReadWriteLock {
    void UnlockWrite();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);   // acquire write lock

struct WriteGuard {
    BSReadWriteLock* lock;
    WriteGuard(BSReadWriteLock* l) : lock(l) { BSReadWriteLock_LockForWrite(lock); }
    ~WriteGuard() { if (lock) lock->UnlockWrite(); }
};

// Source triple copied by the setter.
struct SourceTriple {
    int x;
    int y;
    int z;
};

// Stand-in for the object that owns the lock and the copied position fields.
struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    int posX;
    int posY;
    int posZ;
    int unk3c;
    int unk40;
    int state;
    uint64_t unk48;
    BSReadWriteLock lock;
    int cachedX;
    int cachedY;
    int cachedZ;
};

// MovementHandlerAgentDirectControl_SetRotationSpeed
void MovementHandlerAgentDirectControl_SetRotationSpeed(Target* self, const SourceTriple* src) {
    WriteGuard guard(&self->lock);
    self->posX = src->x; self->posY = src->y; self->posZ = src->z;
    self->cachedX = src->x; self->cachedY = src->y; self->cachedZ = src->z;
    int& s = self->state;
    s = 0;
}
}   // namespace ns_MovementHandlerAgentDirectControl_SetRotationSpeed

// @f4 0x140f385d0
namespace ns_MovementHandlerAgentDirectControl_ClearForcedMovement {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct Vec3
{
    float x;
    float y;
    float z;
};

struct StateData
{
    Vec3 direction;
    uint32_t flags;
    Vec3 rotation;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
};

struct Agent
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    StateData state;
    uint64_t pRegisterInterface;
    uint64_t lock;
    Vec3 targetDirection;
    float targetSpeedMult;
    Vec3 targetRotationSpeed;
};

// src: PC_PDB_2019 0x140f385d0
void MovementHandlerAgentDirectControl_ClearForcedMovement(Agent* agent)
{
    agent->state.direction.x = NiPoint3_ZERO;
    agent->state.direction.y = NiPoint3_ZERO_y;
    agent->state.direction.z = NiPoint3_ZERO_z;
    (&agent->state.flags)[0] = 0;
    agent->state.rotation.x = NiPoint3_ZERO;
    agent->state.rotation.y = NiPoint3_ZERO_y;
    agent->state.rotation.z = NiPoint3_ZERO_z;
    agent->targetDirection.x = NiPoint3_ZERO;
    agent->targetDirection.y = NiPoint3_ZERO_y;
    agent->targetDirection.z = NiPoint3_ZERO_z;
    (&agent->targetSpeedMult)[0] = 0;
    agent->targetRotationSpeed.x = NiPoint3_ZERO;
    agent->targetRotationSpeed.y = NiPoint3_ZERO_y;
    (&agent->targetRotationSpeed.z)[0] = NiPoint3_ZERO_z;
    agent->state.unk3c = 0;
    agent->state.unk40 = 0;
    agent->state.unk44 = 0;
}
}   // namespace ns_MovementHandlerAgentDirectControl_ClearForcedMovement

// @f4 0x140f38680
namespace ns_RampValueAndDecrementTimer_float {
extern "C" void RampValueAndDecrementTimer_float(float* a, float* b, float* c, float d)
{
    float cval = *c;
    if (cval > d) {
        float bval = *b;
        float aval = *a;
        float t = (bval - aval) * d;
        t = t / cval;
        t = t + aval;
        *a = t;
        *c = *c - d;
        return;
    }
    if (cval > 0.0f) {
        *a = *b;
        *c = 0.0f;
    }
}
}   // namespace ns_RampValueAndDecrementTimer_float

// @f4 0x140f386d0
namespace ns_RampValueAndDecrementTimer_NiPoint3 {
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}

    NiPoint3 operator+(const NiPoint3& arPoint) const { return NiPoint3(x + arPoint.x, y + arPoint.y, z + arPoint.z); }
    NiPoint3 operator-(const NiPoint3& arPoint) const { return NiPoint3(x - arPoint.x, y - arPoint.y, z - arPoint.z); }
    NiPoint3& operator+=(const NiPoint3& arPoint)
    {
        x += arPoint.x;
        y += arPoint.y;
        z += arPoint.z;
        return *this;
    }
    NiPoint3 operator*(float afScalar) const { return NiPoint3(x * afScalar, y * afScalar, z * afScalar); }

    float x, y, z;
};


void RampValueAndDecrementTimer_NiPoint3(NiPoint3& arCurrent, const NiPoint3& arTarget, float& arTimeLeft, float afDelta)
{
    if (arTimeLeft > afDelta) {
        arCurrent += (arTarget - arCurrent) * afDelta * (1.0f / arTimeLeft);
        arTimeLeft -= afDelta;
    } else if (arTimeLeft > 0.0f) {
        arCurrent = arTarget;
        arTimeLeft = 0.0f;
    }
}
}   // namespace ns_RampValueAndDecrementTimer_NiPoint3

// @f4 0x140f387b0
namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentDirectControl {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentDirectControl;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent > {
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
class AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementHandlerAgentDirectControl

// @f4 0x140f38800
namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentDirectControl {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentDirectControl;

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
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementHandlerAgentDirectControl

// @f4 0x140f38850
namespace ns_AutoRegisterMovementAgentCreator_MovementHandlerAgentDirectControl_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementHandlerAgentDirectControl;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentDirectControl;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_MovementHandlerAgentDirectControl_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementHandlerAgentDirectControl;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentDirectControl;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementHandlerAgentDirectControl_ctor

// @f4 0x140f38980
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentDirectControl {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentDirectControl;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentDirectControl@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementHandlerAgentDirectControl

// @f4 0x140f389d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentDirectControl {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentDirectControl;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementHandlerAgentDirectControl

// @f4 0x140f38a20
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentDirectControl {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementHandlerAgentDirectControl;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementHandlerAgentDirectControl@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementHandlerAgentDirectControl@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl> : public AutoRegisterCreator<MovementHandlerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementHandlerAgentDirectControl>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementHandlerAgentDirectControl

// @f4 0x140f38a70
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentDirectControl {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentDirectControl;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementHandlerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementHandlerAgentDirectControl

// @f4 0x140f38ac0
namespace ns_MovementHandlerAgentDirectControl_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    uint8_t pad20[0x28];
    void* m48; // +0x48
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MovementHandlerAgentDirectControl_vftable_MovementAgent[];
extern unsigned char MovementHandlerAgentDirectControl_vftable_IMovementHandlerAgent[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* MovementHandlerAgent_dtor(Object*, int);

Object* MovementHandlerAgentDirectControl_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = MovementHandlerAgentDirectControl_vftable_MovementAgent;
    apArg1->m18 = MovementHandlerAgentDirectControl_vftable_IMovementHandlerAgent;
    if (apArg1->m48 != 0)
    {
        apArg1->m48 = 0;
    }
    MovementHandlerAgent_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementHandlerAgentDirectControl_scalar_deleting_dtor

// @f4 0x140f38b80
namespace ns_BSTDerivedCreator_MovementHandlerAgentDirectControl_MovementAgent_Create {
class MemoryManager;
class MovementHandlerAgentDirectControl;
class MovementAgent;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MovementHandlerAgentDirectControl* MovementHandlerAgentDirectControl_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent> {
public:
    virtual ~BSTDerivedCreator();
    virtual MovementHandlerAgentDirectControl* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MovementHandlerAgentDirectControl* BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x78;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return MovementHandlerAgentDirectControl_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_MovementHandlerAgentDirectControl_MovementAgent_Create

// @f4 0x140f38bd0
namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentDirectControl {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementHandlerAgentDirectControl;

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

// src: RTTI (slot 2 of BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementHandlerAgentDirectControl, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementHandlerAgentDirectControl

// @f4 0x142aaeaa0
namespace ns_init_DEG_15_MovementHandlerAgentDirectControl {
extern float DEG_1_MovementHandlerAgentDirectControl;
extern float real_41700000;
extern float DEG_15_MovementHandlerAgentDirectControl;

void init_DEG_15_MovementHandlerAgentDirectControl()
{
	DEG_15_MovementHandlerAgentDirectControl = real_41700000 * DEG_1_MovementHandlerAgentDirectControl;
}
}   // namespace ns_init_DEG_15_MovementHandlerAgentDirectControl

// @f4 0x142aaeac0
namespace ns_init_DEG_1_MovementHandlerAgentDirectControl {
extern float DEG_TO_RAD_MovementHandlerAgentDirectControl;
extern float DEG_1_MovementHandlerAgentDirectControl;

void init_DEG_1_MovementHandlerAgentDirectControl()
{
    DEG_1_MovementHandlerAgentDirectControl = DEG_TO_RAD_MovementHandlerAgentDirectControl;
}
}   // namespace ns_init_DEG_1_MovementHandlerAgentDirectControl

// @f4 0x142aaeae0
namespace ns_init_autoRegisterMovementHandlerAgentDirectControl {
extern "C" char typeString_MovementHandlerAgentDirectControl;
extern "C" unsigned int S2_MovementHandlerAgentDirectControl;
extern "C" void* autoRegisterMovementHandlerAgentDirectControl;
extern "C" char AutoRegisterFactory_vftable_MovementHandlerAgentDirectControl;
extern "C" char AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentDirectControl;
extern "C" char str_Direct_Control;
extern "C" char atexit_MovementHandlerAgentDirectControl_QClassAgentType_typeString;
extern "C" char atexit_autoRegisterMovementHandlerAgentDirectControl;
extern "C" void BSFixedString_ctor_char(void* str, const char* text);
extern "C" void atexit_atonexit(void (*fn)());
extern "C" void* BSTSingletonImplicit_QInstance_MovementAgent();
extern "C" void BSCRC32_GenerateCRC_uint64(unsigned int* crc, unsigned __int64 value, int mode);
extern "C" bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(void* table, void* entries, unsigned int crc, const void* key, void** value, void* functor);
extern "C" void BSTScatterTableBase_Rehash_MovementAgent(void* table);
extern "C" void MovementAgent_RegisterSaveType(unsigned char flags, const void* name);

void init_autoRegisterMovementHandlerAgentAngleGain()
{
	unsigned int guard = S2_MovementHandlerAgentDirectControl;
	if ((guard & 1) == 0)
	{
		S2_MovementHandlerAgentDirectControl = guard | 1;
		BSFixedString_ctor_char(&typeString_MovementHandlerAgentDirectControl, &str_Direct_Control);
		atexit_atonexit((void (*)())&atexit_MovementHandlerAgentDirectControl_QClassAgentType_typeString);
	}

	void* factory = &AutoRegisterFactory_vftable_MovementHandlerAgentDirectControl;
	autoRegisterMovementHandlerAgentDirectControl = factory;
	{
		void* factoryObj = &autoRegisterMovementHandlerAgentDirectControl;
		void* table;
		{
			void* mgr = BSTSingletonImplicit_QInstance_MovementAgent();
			table = (char*)mgr + 8;
		}
		unsigned int crc;
		BSCRC32_GenerateCRC_uint64(&crc, *(unsigned __int64*)&typeString_MovementHandlerAgentDirectControl, 0);
		unsigned int crcVal = crc;
		char functor;
		void** valueSlot = &factoryObj;
		while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_MovementHandlerAgentAnimationDrive(table, *(void**)((char*)table + 0x618), crcVal, &typeString_MovementHandlerAgentDirectControl, valueSlot, &functor))
			BSTScatterTableBase_Rehash_MovementAgent(table);
	}

	void* vt2 = &AutoRegisterMovementAgentCreator_vftable_MovementHandlerAgentDirectControl;
	autoRegisterMovementHandlerAgentDirectControl = vt2;
	MovementAgent_RegisterSaveType(0x84, &typeString_MovementHandlerAgentDirectControl);
	atexit_atonexit((void (*)())&atexit_autoRegisterMovementHandlerAgentDirectControl);
}
}   // namespace ns_init_autoRegisterMovementHandlerAgentDirectControl

// @f4 0x142aaec00
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentDirectControl {
extern float DEG_15_MovementHandlerAgentDirectControl;
extern float fMaxAngleToConsiderForwardC_MovementHandlerAgentDirectControl;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentDirectControl()
{
    fMaxAngleToConsiderForwardC_MovementHandlerAgentDirectControl = DEG_15_MovementHandlerAgentDirectControl;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementHandlerAgentDirectControl

// @f4 0x142aaec20
namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentDirectControl {
extern float DEG_1_MovementHandlerAgentDirectControl;
extern float fSmallAngleS_MovementHandlerAgentDirectControl;

void init_Movement_Constants_fSmallAngleS_MovementHandlerAgentDirectControl()
{
    fSmallAngleS_MovementHandlerAgentDirectControl = DEG_1_MovementHandlerAgentDirectControl;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementHandlerAgentDirectControl

// @f4 0x142aaec40
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentDirectControl {
extern float DEG_1_MovementHandlerAgentDirectControl;
extern float fSmallAngleSpeedS_MovementHandlerAgentDirectControl;

void init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentDirectControl()
{
    fSmallAngleSpeedS_MovementHandlerAgentDirectControl = DEG_1_MovementHandlerAgentDirectControl;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementHandlerAgentDirectControl

// @f4 0x142be5180
namespace ns_atexit_autoRegisterMovementHandlerAgentDirectControl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementHandlerAgentDirectControl;

void atexit_autoRegisterMovementHandlerAgentDirectControl()
{
    autoRegisterMovementHandlerAgentDirectControl = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementHandlerAgentDirectControl

// @f4 0x142be5190
namespace ns_atexit_MovementHandlerAgentDirectControl_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementHandlerAgentDirectControl;
void BSFixedString_dtor(void *object);

void atexit_MovementHandlerAgentDirectControl_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementHandlerAgentDirectControl); }
}   // namespace ns_atexit_MovementHandlerAgentDirectControl_QClassAgentType_typeString
