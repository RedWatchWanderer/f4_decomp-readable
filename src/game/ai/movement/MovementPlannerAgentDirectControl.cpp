// Functions of game/ai/movement/MovementPlannerAgentDirectControl in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140f3be10
namespace ns_MovementPlannerAgentDirectControl_dtor {
uint64_t IMovementInterface_dtor(uint64_t);
uint64_t MovementPlannerAgent_dtor(uint64_t);
class DispatchInterface_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char MovementPlannerAgentDirectControl_vftable_MovementAgent[];
extern unsigned char MovementPlannerAgentDirectControl_vftable_IMovementPlannerAgent[];
extern unsigned char MovementPlannerAgentDirectControl_vftable[];
extern unsigned char IMovementQueryState_vftable[];
extern unsigned char IMovementQueryState_TypeString[];

uint64_t MovementPlannerAgentDirectControl_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(MovementPlannerAgentDirectControl_vftable_MovementAgent);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(MovementPlannerAgentDirectControl_vftable_IMovementPlannerAgent);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(MovementPlannerAgentDirectControl_vftable);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value4 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(IMovementQueryState_vftable);
        const uint64_t callResult1 = IMovementInterface_dtor(arg1 + 0x20);
        return MovementPlannerAgent_dtor(arg1);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_40*>(value4)->Invoke(reinterpret_cast<uintptr_t>(IMovementQueryState_TypeString));
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(IMovementQueryState_vftable);
    IMovementInterface_dtor(arg1 + 0x20);
    return MovementPlannerAgent_dtor(arg1);
}
}   // namespace ns_MovementPlannerAgentDirectControl_dtor

// @f4 0x140f3be90
namespace ns_MovementPlannerAgentDirectControl_RegisterWithController {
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

extern unsigned char IMovementQueryState_TypeString[];

void MovementPlannerAgentDirectControl_RegisterWithController(Holder* holder, Listener* listener)
{
    holder->unknown028 = listener;
    listener->unknown008(IMovementQueryState_TypeString, &holder->unknown020);
}
}   // namespace ns_MovementPlannerAgentDirectControl_RegisterWithController

// @f4 0x140f3bec0
namespace ns_MovementPlannerAgentDirectControl_UnregisterWithController {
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

extern uint8_t IMovementQueryState_TypeString;   // the key

// src: the function's name is not known. Passes IMovementQueryState_TypeString to the held object's slot 4 and forgets the object.
void MovementPlannerAgentDirectControl_UnregisterWithController(KeyedReleaseOwner* owner)
{
    if (owner->target) {
        owner->target->v04(&IMovementQueryState_TypeString);
        owner->target = 0;
    }
}
}   // namespace ns_MovementPlannerAgentDirectControl_UnregisterWithController

// @f4 0x140f3bf00
namespace ns_MovementPlannerAgentDirectControl_GetAgentType {
extern int S2_MovementPlannerAgentDirectControl;
extern unsigned char typeString_MovementPlannerAgentDirectControl[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPlannerAgentDirectControl_QClassAgentType_typeString();

void* MovementPlannerAgentDirectControl_GetAgentType()
{
    if ((S2_MovementPlannerAgentDirectControl & 1) == 0)
    {
        S2_MovementPlannerAgentDirectControl = S2_MovementPlannerAgentDirectControl | 1;
        BSFixedString_ctor_char(typeString_MovementPlannerAgentDirectControl, "Planner Direct Control");
        atexit_atonexit(atexit_MovementPlannerAgentDirectControl_QClassAgentType_typeString);
    }
    return typeString_MovementPlannerAgentDirectControl;
}
}   // namespace ns_MovementPlannerAgentDirectControl_GetAgentType

// @f4 0x140f3bf60
namespace ns_MovementPlannerAgentDirectControl_QClassAgentType {
extern int S2_MovementPlannerAgentDirectControl;
extern unsigned char typeString_MovementPlannerAgentDirectControl[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementPlannerAgentDirectControl_QClassAgentType_typeString();

void* MovementPlannerAgentDirectControl_QClassAgentType()
{
    if ((S2_MovementPlannerAgentDirectControl & 1) == 0)
    {
        S2_MovementPlannerAgentDirectControl = S2_MovementPlannerAgentDirectControl | 1;
        BSFixedString_ctor_char(typeString_MovementPlannerAgentDirectControl, "Planner Direct Control");
        atexit_atonexit(atexit_MovementPlannerAgentDirectControl_QClassAgentType_typeString);
    }
    return typeString_MovementPlannerAgentDirectControl;
}
}   // namespace ns_MovementPlannerAgentDirectControl_QClassAgentType

// @f4 0x140f3bfc0
namespace ns_MovementPlannerAgentDirectControl_GetAgentSaveType {
uint8_t MovementPlannerAgentDirectControl_GetAgentSaveType()
{
    return 0x88;
}
}   // namespace ns_MovementPlannerAgentDirectControl_GetAgentSaveType

// @f4 0x140f3bfd0
namespace ns_MovementPlannerAgentDirectControl_QClassAgentSaveType {
unsigned char MovementPlannerAgentDirectControl_QClassAgentSaveType()
{
    return 0x88;
}
}   // namespace ns_MovementPlannerAgentDirectControl_QClassAgentSaveType

// @f4 0x140f3c0e0
namespace ns_MovementPlannerAgentDirectControl_UpdateLargeDelta {
class MovementPlannerAgentDirectControl;

// src: RTTI (slot 3 of MovementPlannerAgentDirectControl's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementPlannerAgentDirectControl_UpdateLargeDelta(MovementPlannerAgentDirectControl* object)
{
}
}   // namespace ns_MovementPlannerAgentDirectControl_UpdateLargeDelta

// @f4 0x140f3c0f0
namespace ns_MovementPlannerAgentDirectControl_GetTargetDirection {
// Takes the read lock.  src: reasoned name
extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
// Releases the read lock.  src: reasoned name
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the spin lock for the enclosing scope.  src: reasoned name
class LockGuard
{
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { BSReadWriteLock_LockForRead(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            BSReadWriteLock_UnlockRead(m_lock);
    }

    BSSpinLock* m_lock;
};

// The object holding the lock at +0x30.  src: reasoned name
struct Object
{
    uint8_t    pad000[0x30];
    BSSpinLock lock30;   // +0x30
    uint8_t    pad038[0x08];
    uint8_t    field40;  // +0x40
};

// Locks the object and returns the field at +0x40.  src: reasoned name
uint8_t* MovementPlannerAgentDirectControl_GetTargetDirection(Object* self)
{
    LockGuard guard(self->lock30);
    return &self->field40;
}
}   // namespace ns_MovementPlannerAgentDirectControl_GetTargetDirection

// @f4 0x140f3c130
namespace ns_MovementPlannerAgentDirectControl_GetTargetSpeed {
void BSReadWriteLock_LockForRead(void* lock);
void BSReadWriteLock_UnlockRead(void* lock);

struct ScopedLock
{
    ScopedLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForRead(lock);
    }

    ~ScopedLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockRead(held);
    }

    void* held;
};

struct Owner
{
    char pad00[0x30];
    void* lock30;
    char pad38[0x50 - 0x38];
    float value50;
};

float MovementPlannerAgentDirectControl_GetTargetSpeed(Owner* self)
{
    ScopedLock lock((void*)&self->lock30);

    return self->value50;
}
}   // namespace ns_MovementPlannerAgentDirectControl_GetTargetSpeed

// @f4 0x140f3c180
namespace ns_MovementPlannerAgentDirectControl_SetTargetDirection {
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

// src: reasoned point update protected by the embedded write lock.
void SetLockedPoint(void *object, const NiPoint3 &point) {
  uint8_t *data = static_cast<uint8_t *>(object);
  ScopedWriteLock guard(reinterpret_cast<BSReadWriteLock *>(data + 0x30));
  *reinterpret_cast<NiPoint3 *>(data + 0x40) = point;
}
}   // namespace ns_MovementPlannerAgentDirectControl_SetTargetDirection

// @f4 0x140f3c1e0
namespace ns_MovementPlannerAgentDirectControl_SetTargetSpeed {
void BSReadWriteLock_LockForWrite(void* object);
void BSReadWriteLock_UnlockWrite(void* object);

struct ScopedWriteLock
{
    ScopedWriteLock(void* lock) : held(lock)
    {
        BSReadWriteLock_LockForWrite(lock);
    }

    ~ScopedWriteLock()
    {
        if (held != 0)
            BSReadWriteLock_UnlockWrite(held);
    }

    void* held;
};

struct Owner
{
    char pad00[0x30];
    void* unk30;
    char pad38[0x18];
    float unk50;
};

void MovementPlannerAgentDirectControl_SetTargetSpeed(Owner* self, float value)
{
    ScopedWriteLock lock((void*)&self->unk30);

    self->unk50 = value;
}
}   // namespace ns_MovementPlannerAgentDirectControl_SetTargetSpeed

// @f4 0x140f3c230
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_MovementPlannerAgentDirectControl_SetTargetAngle {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    unsigned int uiWriterThread;   // 0x0
    unsigned int uiLock;           // 0x4
};

template <class T>
struct BSAutoLockWriteLockPolicy
{
    static void Lock(T& arLock) { arLock.LockForWrite(); }
    static void Unlock(T& arLock) { arLock.UnlockWrite(); }
};

// A point with all three components at the largest float: "no point".
extern const NiPoint3 NiPoint3_INFINITY_POINT3;

// const float fSmallAngleS, a constant of this file. The game fills it in at start-up from the float in
// front of it, so it is defined here the same way.
extern const float DEG_1_MovementPlannerAgentDirectControl;
static const float fSmallAngleS_MovementPlannerAgentDirectControl = DEG_1_MovementPlannerAgentDirectControl;

// What a pathing agent should face: nothing, an angle or a point, with two tolerances.
struct BSPathingFaceTarget
{
    enum
    {
        FACE_ANGLE = 1
    };

    // Faces a fixed angle with the default tolerances.
    void SetAngle(NiPoint3 aPoint, float afAngle)
    {
        eType = FACE_ANGLE;
        fAngle = afAngle;
        kPoint = aPoint;
        fTolerance14 = fSmallAngleS_MovementPlannerAgentDirectControl;
        fTolerance18 = fSmallAngleS_MovementPlannerAgentDirectControl;
    }

    int      eType;          // 0x00
    NiPoint3 kPoint;         // 0x04
    float    fAngle;         // 0x10
    float    fTolerance14;   // 0x14
    float    fTolerance18;   // 0x18
};

struct IMovementControllerRegisterInterface;

struct MovementVector
{
    unsigned char pad_00[0x20];
};

class MovementPlannerAgentDirectControl
{
public:
    void SetTargetAngle(const NiPoint3& arTargetAngle);

    unsigned char                         pad_00[0x28];         // MovementPlannerAgent, IMovementQueryState
    IMovementControllerRegisterInterface* pRegisterInterface;   // 0x28
    BSReadWriteLock                       Lock;                 // 0x30
    unsigned char                         pad_38[0x8];
    MovementVector                        TargetVector;         // 0x40
    BSPathingFaceTarget                   Target;               // 0x60
};

// src: PC_PDB_2019 0x140f3c230
// Under the write lock, makes the face target the heading (z) of the given angles.
void MovementPlannerAgentDirectControl::SetTargetAngle(const NiPoint3& arTargetAngle)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> kLocker(Lock);
    Target.SetAngle(NiPoint3_INFINITY_POINT3, arTargetAngle.z);
}
}   // namespace ns_MovementPlannerAgentDirectControl_SetTargetAngle
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x140f3c2c0
namespace ns_MovementPlannerAgentDirectControl_ClearTargetMovement {
class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();

    uint32_t uiWriterThread;
    volatile uint32_t uiLockCount;
};

class BSAutoWriteLock
{
public:
    explicit BSAutoWriteLock(BSReadWriteLock* apLock) throw() : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (pLock)
            pLock->UnlockWrite();
    }

    BSReadWriteLock* pLock;
};

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float afX, float afY, float afZ) : x(afX), y(afY), z(afZ) {}
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
    NiPoint3& operator=(const NiPoint3& pt) { x = pt.x; y = pt.y; z = pt.z; return *this; }
    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO
extern NiPoint3 NiPoint3_INFINITY_POINT3;

class BSPathingFaceTarget
{
public:
    int iType;              // 0x00
    NiPoint3 Direction;     // 0x04
    int iTarget;            // 0x10
    float fMinAngle;        // 0x14
    float fMaxAngle;        // 0x18
    int pad1c;
};
class MovementVector
{
public:
    NiPoint3 Vector;        // 0x00
    int pad0c;
    int iType;              // 0x10
    char pad14[0xc];
};

class MovementPlannerAgentDirectControl
{
public:
    void ClearTargetMovement();

    char MovementPlannerAgent_and_IMovementQueryState[0x28];
    void* pRegisterInterface;           // 0x28
    BSReadWriteLock Lock;               // 0x30
    char pad38[8];
    MovementVector TargetVector;        // 0x40
    BSPathingFaceTarget Target;         // 0x60
};

// src: PC_PDB_2019 0x140f3c2c0
void MovementPlannerAgentDirectControl::ClearTargetMovement()
{
    BSAutoWriteLock lock(&Lock);
    NiPoint3 kDir = NiPoint3_INFINITY_POINT3;
    Target.iType = 0;
    Target.iTarget = 0;
    Target.Direction = kDir;
    Target.fMinAngle = 3.402823466e+38f;
    Target.fMaxAngle = 3.402823466e+38f;
    TargetVector.Vector = NiPoint3_ZERO;
    TargetVector.iType = 0;
}
}   // namespace ns_MovementPlannerAgentDirectControl_ClearTargetMovement

// @f4 0x140f3c360
namespace ns_MovementPlannerAgentDirectControl_QFaceTarget {
// Takes the read lock.  src: reasoned name
extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
// Releases the read lock.  src: reasoned name
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);

// Holds the spin lock for the enclosing scope.  src: reasoned name
class LockGuard
{
public:
    LockGuard(BSSpinLock& lock) : m_lock(&lock) { BSReadWriteLock_LockForRead(&lock); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            BSReadWriteLock_UnlockRead(m_lock);
    }

    BSSpinLock* m_lock;
};

// The object holding the lock at +0x10.  src: reasoned name
struct Object
{
    uint8_t    pad000[0x10];
    BSSpinLock lock10;   // +0x10
    uint8_t    pad018[0x28];
    uint8_t    field40;  // +0x40
};

// Locks the object and returns the field at +0x40.  src: reasoned name
uint8_t* MovementPlannerAgentDirectControl_QFaceTarget(Object* self)
{
    LockGuard guard(self->lock10);
    return &self->field40;
}
}   // namespace ns_MovementPlannerAgentDirectControl_QFaceTarget

// @f4 0x140f3c4c0
namespace ns_AutoRegisterCreator_ctor_MovementPlannerAgentDirectControl {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPlannerAgentDirectControl;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent > {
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
class AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementPlannerAgentDirectControl

// @f4 0x140f3c510
namespace ns_AutoRegisterFactory_ctor_MovementPlannerAgentDirectControl {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPlannerAgentDirectControl;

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
AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementPlannerAgentDirectControl

// @f4 0x140f3c560
namespace ns_AutoRegisterMovementAgentCreator_MovementPlannerAgentDirectControl_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementPlannerAgentDirectControl;
extern void* AutoRegisterMovementAgentCreator_vftable_MovementPlannerAgentDirectControl;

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
CreatorObject* AutoRegisterMovementAgentCreator_MovementPlannerAgentDirectControl_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementPlannerAgentDirectControl;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_vftable_MovementPlannerAgentDirectControl;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementPlannerAgentDirectControl_ctor

// @f4 0x140f3c740
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentDirectControl {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementPlannerAgentDirectControl;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementPlannerAgentDirectControl@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementPlannerAgentDirectControl@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementPlannerAgentDirectControl

// @f4 0x140f3c790
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentDirectControl {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementPlannerAgentDirectControl;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementPlannerAgentDirectControl@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (slot 0 of AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>* object, unsigned int flags)
{
    object->AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>::~AutoRegisterFactory();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementPlannerAgentDirectControl

// @f4 0x140f3c7e0
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentDirectControl {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BSFixedString;

class MovementAgent;

class MovementPlannerAgentDirectControl;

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

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (.?AV?$AutoRegisterFactory@U?$BSTDerivedCreator@VMovementPlannerAgentDirectControl@@VMovementAgent@@@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> {
public:
    virtual ~AutoRegisterFactory() {}
};

// src: RTTI (.?AU?$AutoRegisterCreator@VMovementPlannerAgentDirectControl@@V?$BSTCreateFactoryManager@VBSFixedString@@VMovementAgent@@$0EA@@@@@)
template <>
struct AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> : public AutoRegisterFactory<BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterCreator() {}
};

// src: RTTI (.?AU?$AutoRegisterMovementAgentCreator@VMovementPlannerAgentDirectControl@@@@)
template <>
struct AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl> : public AutoRegisterCreator<MovementPlannerAgentDirectControl, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> {
public:
    virtual ~AutoRegisterMovementAgentCreator() {}
};

// src: RTTI (slot 0 of AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl>* object, unsigned int flags)
{
    object->AutoRegisterMovementAgentCreator<MovementPlannerAgentDirectControl>::~AutoRegisterMovementAgentCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementPlannerAgentDirectControl

// @f4 0x140f3c830
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerAgentDirectControl {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementPlannerAgentDirectControl;

template <class TDerived, class TBase> struct BSTDerivedCreator;

template <class TBase> struct IBSTCreator;

// src: RTTI (.?AU?$IBSTCreator@VMovementAgent@@@@)
template <>
struct IBSTCreator<MovementAgent> {
public:
    virtual ~IBSTCreator() {}
};

// src: RTTI (.?AU?$BSTDerivedCreator@VMovementPlannerAgentDirectControl@@VMovementAgent@@@@)
template <>
struct BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> : public IBSTCreator<MovementAgent> {
public:
    virtual ~BSTDerivedCreator() {}
};

// src: RTTI (slot 0 of BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>* object, unsigned int flags)
{
    object->BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>::~BSTDerivedCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementPlannerAgentDirectControl

// @f4 0x140f3c880
namespace ns_IMovementQueryState_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryState, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryState
{
public:
	virtual ~IMovementQueryState() { IMovementInterface_dtor(this); }

	void* IMovementQueryState_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementQueryState::IMovementQueryState_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementQueryState::~IMovementQueryState();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementQueryState_scalar_deleting_dtor

// @f4 0x140f3c8e0
namespace ns_MovementPlannerAgentDirectControl_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementPlannerAgentDirectControl;

void MovementPlannerAgentDirectControl_dtor(MovementPlannerAgentDirectControl* object);  // MovementPlannerAgentDirectControl's destructor

// src: RTTI (slot 0 of MovementPlannerAgentDirectControl's vtable, .?AVMovementPlannerAgentDirectControl@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementPlannerAgentDirectControl* object, unsigned int flags)
{
    MovementPlannerAgentDirectControl_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_MovementPlannerAgentDirectControl_scalar_deleting_dtor

// @f4 0x140f3c940
namespace ns_BSTDerivedCreator_MovementPlannerAgentDirectControl_MovementAgent_Create {
class MemoryManager;
class MovementPlannerAgentDirectControl;
class MovementAgent;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern MovementPlannerAgentDirectControl* MovementPlannerAgentDirectControl_ctor(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent> {
public:
    virtual ~BSTDerivedCreator();
    virtual MovementPlannerAgentDirectControl* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
MovementPlannerAgentDirectControl* BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>::Create()
{
    const int initialized = 2;
    if (MemoryManager_Instance_uiinitFence != initialized) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    const size_t objectSize = 0x80;
    void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, objectSize, 0, false);
    if (storage) {
        return MovementPlannerAgentDirectControl_ctor(storage);
    }
    return nullptr;
}
}   // namespace ns_BSTDerivedCreator_MovementPlannerAgentDirectControl_MovementAgent_Create

// @f4 0x140f3c990
namespace ns_BSTDerivedCreator_Destroy_MovementPlannerAgentDirectControl {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementPlannerAgentDirectControl;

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

// src: RTTI (slot 2 of BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>'s vtable, shared by the factory classes built on it). Destroys an object
// this creator made: deletes it through its virtual destructor.
void Destroy(BSTDerivedCreator<MovementPlannerAgentDirectControl, MovementAgent>* creator, MovementAgent* object)
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_Destroy_MovementPlannerAgentDirectControl

// @f4 0x140f3c9b0
namespace ns_MovementVector_SetEulerAnglesAndSpeed {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	char pad0c[0x4];
	float f10;
};

void MovementVector_SetEulerAnglesAndSpeed(Object* apThis, Arg1* apArg1, float afArg2)
{
	apThis->u0 = apArg1->u0;
	apThis->u4 = apArg1->u4;
	unsigned int v0 = apArg1->u8;
	apThis->u8 = v0;
	apThis->f10 = afArg2;
}
}   // namespace ns_MovementVector_SetEulerAnglesAndSpeed

// @f4 0x142aaf6c0
namespace ns_init_DEG_15_MovementPlannerAgentDirectControl {
extern float DEG_1_MovementPlannerAgentDirectControl;
extern float real_41700000;
extern float DEG_15_MovementPlannerAgentDirectControl;

void init_DEG_15_MovementPlannerAgentDirectControl()
{
	DEG_15_MovementPlannerAgentDirectControl = real_41700000 * DEG_1_MovementPlannerAgentDirectControl;
}
}   // namespace ns_init_DEG_15_MovementPlannerAgentDirectControl

// @f4 0x142aaf6e0
namespace ns_init_DEG_1_MovementPlannerAgentDirectControl {
extern float DEG_TO_RAD_MovementPlannerAgentDirectControl;
extern float DEG_1_MovementPlannerAgentDirectControl;

void init_DEG_1_MovementPlannerAgentDirectControl()
{
    DEG_1_MovementPlannerAgentDirectControl = DEG_TO_RAD_MovementPlannerAgentDirectControl;
}
}   // namespace ns_init_DEG_1_MovementPlannerAgentDirectControl

// @f4 0x142aaf820
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPlannerAgentDirectControl {
extern float DEG_15_MovementPlannerAgentDirectControl;
extern float fMaxAngleToConsiderForwardC_MovementPlannerAgentDirectControl;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPlannerAgentDirectControl()
{
    fMaxAngleToConsiderForwardC_MovementPlannerAgentDirectControl = DEG_15_MovementPlannerAgentDirectControl;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementPlannerAgentDirectControl

// @f4 0x142aaf840
namespace ns_init_Movement_Constants_fSmallAngleS_MovementPlannerAgentDirectControl {
extern float DEG_1_MovementPlannerAgentDirectControl;
extern float fSmallAngleS_MovementPlannerAgentDirectControl;

void init_Movement_Constants_fSmallAngleS_MovementPlannerAgentDirectControl()
{
    fSmallAngleS_MovementPlannerAgentDirectControl = DEG_1_MovementPlannerAgentDirectControl;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementPlannerAgentDirectControl

// @f4 0x142aaf860
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPlannerAgentDirectControl {
extern float DEG_1_MovementPlannerAgentDirectControl;
extern float fSmallAngleSpeedS_MovementPlannerAgentDirectControl;

void init_Movement_Constants_fSmallAngleSpeedS_MovementPlannerAgentDirectControl()
{
    fSmallAngleSpeedS_MovementPlannerAgentDirectControl = DEG_1_MovementPlannerAgentDirectControl;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementPlannerAgentDirectControl

// @f4 0x142be54c0
namespace ns_atexit_autoRegisterMovementPlannerAgentDirectControl {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementPlannerAgentDirectControl;

void atexit_autoRegisterMovementPlannerAgentDirectControl()
{
    autoRegisterMovementPlannerAgentDirectControl = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementPlannerAgentDirectControl

// @f4 0x142be54d0
namespace ns_atexit_MovementPlannerAgentDirectControl_QClassAgentType_typeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_MovementPlannerAgentDirectControl;
void BSFixedString_dtor(void *object);

void atexit_MovementPlannerAgentDirectControl_QClassAgentType_typeString() { BSFixedString_dtor(&typeString_MovementPlannerAgentDirectControl); }
}   // namespace ns_atexit_MovementPlannerAgentDirectControl_QClassAgentType_typeString
