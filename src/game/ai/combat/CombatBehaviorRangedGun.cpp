// Functions of game/ai/combat/CombatBehaviorRangedGun in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include "BSFixedString.h"
#include <emmintrin.h>
#include "BSTArray.h"
#include <float.h>
#include <new>
#include <string.h>
#include <atomic>
#include <windows.h>

// @f4 0x14088e2e0
namespace ns_CombatBehaviorRangedGun_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorRangedGun_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_CombatBehaviorRangedGun_lambda_3763db3e_ctor

// @f4 0x14088e300
namespace ns_CombatBehaviorRangedGun_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorRangedGun_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorRangedGun_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_CombatBehaviorRangedGun_lambda_3763db3e_operator_call

// @f4 0x14088e340
namespace ns_CombatBehaviorRangedGun_lambda_3917b636_ctor {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& CombatBehaviorRangedGun_lambda_3917b636_ctor(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::CombatBehaviorRangedGun_lambda_3917b636_ctor(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace ns_CombatBehaviorRangedGun_lambda_3917b636_ctor

// @f4 0x14088e350
namespace ns_CombatBehaviorRangedGun_lambda_3917b636_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorRangedGun_lambda_3917b636_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorRangedGun_lambda_3917b636_operator_call

// @f4 0x14088e3a0
namespace ns_CombatBehaviorRangedGun_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorRangedGun_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatBehaviorRangedGun_lambda_4b841932_operator_call

// @f4 0x14088e3f0
namespace ns_CombatBehaviorContextGun_ctor_CombatBehaviorRangedGun {
void CombatStaticBlackboard_ctor_CombatBehaviorContextGun();
void BGSObjectInstance_ctor_TESForm(uint64_t, uint64_t, uint64_t);

uint32_t * CombatBehaviorContextGun_ctor_CombatBehaviorRangedGun(uint32_t *argument1)

{

  CombatStaticBlackboard_ctor_CombatBehaviorContextGun();

  *argument1 = 0xff7fffff;

  argument1[1] = 0xff7fffff;

  *(uint64_t *)(argument1 + 4) = 0;

  *(uint64_t *)(argument1 + 6) = 0;

  argument1[2] = 0xff7fffff;

  argument1[3] = 0xff7fffff;

  *(uint64_t *)(argument1 + 8) = 0;

  BGSObjectInstance_ctor_TESForm((uint64_t)(argument1 + 10),(uint64_t)(0),(uint64_t)(0));

  argument1[0xe] = 0xffffffff;

  return argument1;

}
}   // namespace ns_CombatBehaviorContextGun_ctor_CombatBehaviorRangedGun

// @f4 0x14088eee0
namespace ns_CombatBehaviorContextGun_Exit {
struct Actor;
struct CombatHolder;
struct CombatContext;
struct CombatBehaviorContextGun;

// A 32-bit pointer handle.  // src: PDB 1.10.155
struct ActorHandle
{
    unsigned iBits;
};

// The handle plus its cached smart pointer, saved actor and raw bits.
// src: PDB 1.10.155
struct CombatHandlePtr
{
    Actor* spObject;
    Actor* volatile pObject;
    Actor* savedAttacker;
    unsigned handleBits;
};

extern unsigned char BSUntypedPointerHandle_21_5_hNull[];  // hNull handle bits  // src: PDB 1.10.155

extern "C" void __declspec(noalias) BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(ActorHandle* handle, CombatHandlePtr* result);  // GetSmartPointer
extern "C" void Actor_ChangeGunState(Actor* actor, int state);                       // ChangeGunState

// The refcounted subobject embedded in Actor; slot 1 is DeleteThis.
// src: PDB 1.10.155
struct RefCountedObject
{
    virtual void firstVirtual() {}
    virtual void DeleteThis() {}
    volatile long m_uiRefCount;
};

// Actor state words.  // src: PDB 1.10.155
struct ActorState
{
    void* vtable;
    unsigned moveFlags;
    volatile unsigned actionFlags;  // nStance at bits 11-13, nGunState at bits 14-17
};

struct Actor
{
    char pad0[0x20];
    RefCountedObject handleRefObject;  // src: PDB 1.10.155
    char pad30[0xF8];
    ActorState actorState;  // src: PDB 1.10.155
};

struct CombatHolder
{
    char pad0[0x68];
    CombatContext* context;
};

struct CombatContext
{
    char pad0[0x68];
    unsigned handleBits;
    char pad6C[0x178 - 0x6C];
    Actor* attacker;
};

struct CombatState
{
    char pad0[0x158];
    CombatHolder* holder;
};

// Per-thread combat state slot.  // src: PDB 1.10.155
extern __declspec(thread) CombatState* CombatBehaviorController_pCurrentThread;

struct CombatBehaviorContextGun
{
    void Exit();  // src: PC_PDB_2019 0x14088eee0
};

// CombatBehaviorContextGun::Exit  // src: PC_PDB_2019 0x14088eee0
void CombatBehaviorContextGun::Exit()
{
    CombatState* state = CombatBehaviorController_pCurrentThread;
    CombatContext* context = state->holder->context;

    unsigned rawBits = context->handleBits;
    Actor* attacker = context->attacker;

    ActorHandle bitsHandle;
    bitsHandle.iBits = rawBits;

    ActorHandle* selected = (ActorHandle*)BSUntypedPointerHandle_21_5_hNull;
    if (attacker == nullptr)
        selected = &bitsHandle;
    unsigned iBits = selected->iBits;

    CombatHandlePtr spattacker;
    spattacker.savedAttacker = attacker;
    spattacker.spObject = nullptr;
    ActorHandle* handle = (ActorHandle*)&spattacker.handleBits;
    handle->iBits = iBits;

    Actor* heldActor = nullptr;
    Actor* current = attacker;

    if (iBits != 0)
    {
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(handle, &spattacker);
        heldActor = spattacker.spObject;
        current = heldActor;
        spattacker.pObject = heldActor;
    }
    else
    {
        spattacker.pObject = current;
    }

    if (current != nullptr && (unsigned)(((current->actorState.actionFlags >> 11) & 7) - 2) > 3 &&
        ((((current->actorState.actionFlags >> 14) & 0xF) - 6) & 0xFFFFFFFDu) == 0)
        Actor_ChangeGunState(current, 0);

    if (heldActor != nullptr)
    {
        RefCountedObject* ref = &heldActor->handleRefObject;
        if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3ff) == 0)
            ref->DeleteThis();
    }
}
}   // namespace ns_CombatBehaviorContextGun_Exit

// @f4 0x14088efe0
namespace ns_CombatBehaviorContextGun_GetAttackType {
struct WeaponFlags
{
	uint32_t pad00_10 : 11;
	uint32_t flag11 : 1;
	uint32_t pad12_14 : 3;
	uint32_t flag15 : 1;
	uint32_t pad16_31 : 16;
};

struct TESObjectWEAP
{
	struct InstanceData
	{
		bool IsFlag15() const { return flags.flag15 != 0; }
		bool IsFlag11() const { return flags.flag11 != 0; }

		uint64_t unk00[0x110 / 8];
		WeaponFlags flags;
	};

	bool IsFlag15() const { return flags.flag15 != 0; }
	bool IsFlag11() const { return flags.flag11 != 0; }

	uint64_t unk00[0x2a8 / 8];
	WeaponFlags flags;
};

template <class T>
struct BGSObjectInstanceT
{
	T* object;
	typename T::InstanceData* instanceData;

	bool IsFlag15() const
	{
		return instanceData ? instanceData->IsFlag15() : object->IsFlag15();
	}

	bool IsFlag11() const
	{
		return instanceData ? instanceData->IsFlag11() : object->IsFlag11();
	}
};

template <class T>
class CombatBehaviorContext
{
};

class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
	enum ATTACK_TYPE
	{
		ATTACK_TYPE_0 = 0,
		ATTACK_TYPE_1 = 1,
		ATTACK_TYPE_2 = 2
	};

	ATTACK_TYPE GetAttackType() const;

	uint64_t TargetUpdateTimer;
	uint64_t GunStateUpdateTimer;
	void* spAimController;
	void* spSuppressionAimController;
	void* pCurrentAimController;
	BGSObjectInstanceT<TESObjectWEAP> Weapon;
	uint32_t EquipIndex;
};

// src: PC_PDB_2019 0x14088efe0
CombatBehaviorContextGun::ATTACK_TYPE CombatBehaviorContextGun::GetAttackType() const
{
	if (Weapon.IsFlag15())
	{
		return ATTACK_TYPE_1;
	}
	if (Weapon.IsFlag11())
	{
		return ATTACK_TYPE_2;
	}
	return ATTACK_TYPE_0;
}
}   // namespace ns_CombatBehaviorContextGun_GetAttackType

// @f4 0x14088f360
namespace ns_CombatBehaviorContextGun_StartFiring {
class TESObjectCELL;
class BGSEquipIndex {
public:
  unsigned uiIndex;
  BGSEquipIndex(const BGSEquipIndex &r) throw() : uiIndex(r.uiIndex) {}
};

class BSFixedString;

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class ActorState {
public:
  virtual ~ActorState() throw();
  unsigned stateFlags1, stateFlags2;
  unsigned GetStance() const { return (stateFlags2 >> 11) & 7; }
  unsigned GetGunState() const { return (stateFlags2 >> 14) & 0xf; }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x128 - 0xc0];
  ActorState state;
  bool IsAttacking(BGSEquipIndex aEquipIndex) const throw();
  bool IsMovementAnimationDriven() const throw();
  float GetAmmoClipPercentage(BGSEquipIndex aEquipIndex) const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct AITimeStamp {
  float fTime;
};
class CombatState {
public:
  void StartedRangedAttack() throw();
};
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  char state50[0x68 - 0x50];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char stack[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
static inline CombatController *CurrentController() throw() {
  return CombatBehaviorController_pCurrentThread->pController->pCombatController;
}

class TESObjectWEAP {
public:
  class InstanceData {
  public:
    char data[0x110];
    unsigned flags;
    bool GetFlag(unsigned bit) const { return (flags >> bit) & 1; }
  };
  char formData[0x198];
  InstanceData weaponData;
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  typename T::InstanceData *pInstanceData;
  bool GetFlag(unsigned bit) const { return pInstanceData ? pInstanceData->GetFlag(bit) : pObject->weaponData.GetFlag(bit); }
  int GetFireType() const {
    if (GetFlag(15))
      return 1;
    return GetFlag(11) ? 2 : 0;
  }
};
template <class T> class CombatBehaviorContext {
public:
  static T *GetContext() throw();
};
class CombatProjectileAimController {
public:
  void StartFiring() throw();
};
class ActionInput {
public:
  struct Data {
    unsigned value;
    Data(BGSEquipIndex i) throw() : value(i.uiIndex) {}
  };
};
class CombatAnimation {
public:
  enum ANIM {};
  static bool Execute(Actor *apActor, ANIM aeAnim, ActionInput::Data aActionData) throw();
};
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun> {
public:
  float TargetUpdateTimer[2];
  float GunStateUpdateTimer[2];
  NiPointer<CombatProjectileAimController> *spAimController, *spSuppressionAimController;
  CombatProjectileAimController *pCurrentAimController;
  BGSObjectInstanceT<TESObjectWEAP> Weapon;
  BGSEquipIndex EquipIndex;
  bool StartFiring();
};

// src: PC_PDB_2019 0x14088f360
bool CombatBehaviorContextGun::StartFiring() {
  ActorRef spattacker(CurrentController()->Attacker());
  int eanim;
  int etype = Weapon.GetFireType();
  if (etype == 1)
    eanim = Weapon.GetFlag(9) ? 0x11 : 0xf;
  else
    eanim = etype == 0 ? 0xe : 0x13;
  bool bstarted = CombatAnimation::Execute(spattacker.actor, static_cast<CombatAnimation::ANIM>(eanim),
                                                 ActionInput::Data(EquipIndex));
  if (bstarted && pCurrentAimController) {
    CurrentController()->pCombatState->StartedRangedAttack();
    pCurrentAimController->StartFiring();
  }
  return bstarted;
}
}   // namespace ns_CombatBehaviorContextGun_StartFiring

// @f4 0x14088f500
namespace ns_CombatBehaviorContextGun_StopFiring {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (ATTACK_STATE_ENUM; the bow states assumed)
enum ATTACK_STATE_ENUM
{
    ATTACK_STATE_BOW_ATTACHED = 8,
    ATTACK_STATE_BOW_DRAWN = 9,
    ATTACK_STATE_BOW_RELEASING = 10
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    __declspec(noalias) ATTACK_STATE_ENUM GetAttackState(BGSEquipIndex aEquipIndex) const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread

namespace ActionInput
{
    // The data an action input carries (here the equip slot it acts with).  src: PC_PDB_2019 (ActionInput::Data)
    struct Data
    {
        Data(const BGSEquipIndex& aIndex) : kEquipIndex(aIndex) {}

        BGSEquipIndex kEquipIndex;
    };
}

// src: PC_PDB_2019 (CombatAnimation::Execute)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_STOP_FIRING = 16
    };

    __declspec(noalias) static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData) throw();
};

// src: PC_PDB_2019 (CombatProjectileAimController::StopFiring)
class CombatProjectileAimController
{
public:
    void StopFiring() throw();
};

// src: PC_PDB_2019 (CombatBehaviorContextGun, 64 bytes: pCurrentAimController at 0x20, EquipIndex at 0x38)
class CombatBehaviorContextGun
{
public:
    enum ATTACK_TYPE
    {
        ATTACK_TYPE_NONE = 0
    };

    __declspec(noalias) ATTACK_TYPE GetAttackType() const throw();
    void StopFiring();

    char cContextData[0x20];
    CombatProjectileAimController* pCurrentAimController;   // 0x20
    char cContextData28[0x38 - 0x28];
    BGSEquipIndex EquipIndex;                               // 0x38
};

// Plays the attacker's stop-firing animation when it has an attack type, then stops the current aim controller firing.
// src: PC_PDB_2019 0x14088f500
void CombatBehaviorContextGun::StopFiring()
{
    CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pController->GetAttacker());
    if (spattacker.pActor)
    {
        if (GetAttackType() != ATTACK_TYPE_NONE)
            CombatAnimation::Execute(spattacker.pActor, CombatAnimation::ANIM_STOP_FIRING, EquipIndex);
        if (pCurrentAimController)
            pCurrentAimController->StopFiring();
    }
}
}   // namespace ns_CombatBehaviorContextGun_StopFiring

// @f4 0x14088f600
namespace ns_CombatBehaviorContextGun_StartCharge {
// src: PC_PDB_2019 0x14088f600
// CombatBehaviorContextGun::StartCharge: plays the combat charge animation (CombatAnimation 0x12) for the weapon in
// this context's equip slot on the thread's current combat attacker.

// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject() throw();
    virtual void DeleteThis() throw();

    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;  // 08
};

// src: RTTI (Actor; its BSHandleRefObject base sits at +0x20)
class Actor
{
public:
    void* vtable;                  // 00
    void* formData[3];             // 08
    BSHandleRefObject handleRef;   // 20
};

// src: PC_PDB_2019 (BSPointerHandle<Actor>)
struct ActorHandle
{
    ActorHandle(const ActorHandle& rhs) : handle(rhs.handle) {}
    operator bool() const { return handle != 0; }

    uint32_t handle;
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;   // the empty handle

// src: PC_PDB_2019 (NiPointer<Actor>, released through the handle ref count)
struct ActorPtr
{
    ActorPtr() throw() : ptr(0) {}
    ActorPtr& operator=(ActorPtr&& rhs) throw() { Actor* p = rhs.ptr; rhs.ptr = 0; ptr = p; return *this; }
    ~ActorPtr() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }

    Actor* ptr;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const ActorHandle& ahHandle, ActorPtr& aspSmartPointerOut) throw();

// Reasoned: a cached actor pointer, or the handle to look it up through when nothing is cached.
struct CachedActorReference
{
    CachedActorReference(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;          // 00
    ActorHandle hActor;     // 08
};

// Reasoned: resolves a CachedActorReference: the looked-up actor (kept alive) or the cached one.
struct ActorLookup
{
    ActorLookup(const CachedActorReference& arReference)
    {
        if (arReference.hActor) {
            BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(arReference.hActor, spActor);
            pActor = spActor.ptr;
        } else {
            pActor = arReference.pActor;
        }
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: keeps the actor of a CachedActorReference alive while it is used.
struct ActorReferenceLock
{
    ActorReferenceLock(const CachedActorReference& arReference)
    {
        ActorLookup lookup(arReference);
        pActor = lookup.pActor;
        spActor = static_cast<ActorPtr&&>(lookup.spActor);
    }

    ActorPtr spActor;   // 00
    Actor* pActor;      // 08
};

// Reasoned: the combat controller of the actor whose behavior tree runs on this thread.
struct CombatController
{
    CachedActorReference GetAttacker() const { return CachedActorReference(pAttacker, hAttacker); }

    char unk000[0x68];
    ActorHandle hAttacker;      // 068
    char unk06c[0x178 - 0x6c];
    Actor* pAttacker;           // 178
};

struct CombatBehaviorTreeData
{
    char unk00[0x68];
    CombatController* pCombatController;   // 68
};

struct CombatBehaviorThread
{
    char unk000[0x158];
    CombatBehaviorTreeData* pTreeData;     // 158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current behavior-tree run

// src: PC_PDB_2019 (BGSEquipIndex)
struct BGSEquipIndex
{
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (ActionInput::Data)
class ActionInput
{
public:
    struct Data
    {
        union
        {
            float fData;
            int iData;
            unsigned int uiData;
        };
    };
};

// src: PC_PDB_2019 (CombatAnimation::Execute)
class CombatAnimation
{
public:
    enum ANIM
    {
        ANIM_CHARGE = 0x12
    };

    static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData) throw();
};

class CombatBehaviorContextGun
{
public:
    bool StartCharge() throw();

    char unk00[0x38];
    BGSEquipIndex EquipIndex;   // 38
};

bool CombatBehaviorContextGun::StartCharge() throw()
{
    ActorReferenceLock spattacker(CombatBehaviorController_pCurrentThread->pTreeData->pCombatController->GetAttacker());
    ActionInput::Data data;
    data.uiData = EquipIndex.uiIndex;
    ActionInput::Data& rData = data;   // passed on through a reference, which keeps data in memory
    return CombatAnimation::Execute(spattacker.pActor, CombatAnimation::ANIM_CHARGE, rData);
}
}   // namespace ns_CombatBehaviorContextGun_StartCharge

// @f4 0x14088fd20
namespace ns_CombatBehaviorContextGun_StopSuppression {
extern "C" void CombatAimController_ClearAim(void* self);

struct CombatBehaviorContextGun_StopSuppression_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

extern "C" void CombatBehaviorContextGun_StopSuppression(CombatBehaviorContextGun_StopSuppression_Struct* self)
{
    void* p10 = self->unk10;
    if (p10 != nullptr && self->unk18 != nullptr) {
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p10) + 0x34) &= 0xFFFFBFFFU;
        void* p18 = self->unk18;
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p18) + 0x34) |= 2U;
        CombatAimController_ClearAim(p18);
        self->unk20 = self->unk10;
    }
}
}   // namespace ns_CombatBehaviorContextGun_StopSuppression

// @f4 0x14088fd90
namespace ns_CombatBehaviorContextGun_ShouldStartSuppression {
class CombatState {
public:
    char precedingStateData[0x26];
    bool targetDetected;
};

class CombatController {
public:
    char precedingControllerData[0x48];
    CombatState* state;
};

class CombatBehaviorController {
public:
    char precedingControllerData[0x68];
    CombatController* combatController;
};

class CombatBehaviorThread {
public:
    char precedingThreadData[0x158];
    CombatBehaviorController* behaviorController;
};

extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class ActorStance;
class NiPoint3;
class TESObjectREFR;
class NiAVObject;

class CombatProjectileAimController {
public:
    virtual ~CombatProjectileAimController();
    virtual void DeleteThis();
    virtual unsigned GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer*) const;
    virtual void LoadGame(BGSLoadGameBuffer*);
    virtual bool CheckAim(float tolerance);
    virtual bool CheckAim(const NiPoint3&);
    virtual bool CheckAim(const NiPoint3&, const NiPoint3&);
    virtual bool CheckAim(const ActorStance&, TESObjectREFR&);
    virtual bool CheckAim(const ActorStance&, TESObjectREFR&, const NiPoint3&);
    virtual bool CheckAim(const ActorStance&, const NiPoint3&, TESObjectREFR&);

    bool CheckRange();
};

class CombatBehaviorContextGun {
public:
    bool ShouldStartSuppression() const;
    float CalcSuppressiveFireTime() const;

private:
    float firingTimes[4];
    CombatProjectileAimController* aimController;
    CombatProjectileAimController* suppressionAimController;
    CombatProjectileAimController* currentAimController;
};

// src: PC_PDB_2019 0x14088fd90
bool CombatBehaviorContextGun::ShouldStartSuppression() const
{
    return suppressionAimController && currentAimController == aimController &&
           !CombatBehaviorController_pCurrentThread->behaviorController->combatController->state->targetDetected &&
           CalcSuppressiveFireTime() > 0.0f && suppressionAimController->CheckRange() &&
           suppressionAimController->CheckAim(45.0f);
}
}   // namespace ns_CombatBehaviorContextGun_ShouldStartSuppression

// @f4 0x14088fe30
namespace ns_CombatBehaviorContextGun_ShouldStopSuppression {
class CombatState
{
public:
    char precedingStateData[0x26];
    bool targetDetected;
};

class CombatController
{
public:
    char precedingControllerData[0x48];
    CombatState* state;
};

class CombatBehaviorController
{
public:
    char precedingControllerData[0x68];
    CombatController* combatController;
};

class CombatBehaviorThread
{
public:
    char precedingThreadData[0x158];
    CombatBehaviorController* behaviorController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatProjectileAimController
{
public:
    bool CheckRange();
    bool CheckAim(float tolerance) { return vtable->checkAim(this, tolerance); }

private:
    struct VTable
    {
        void* precedingMethods[0x50 / sizeof(void*)];
        bool (*checkAim)(CombatProjectileAimController*, float);
    };
    const VTable* vtable;
};

class CombatBehaviorContextGun
{
public:
    bool ShouldStopSuppression() const;

private:
    float firingTimes[4];
    CombatProjectileAimController* aimController;
    CombatProjectileAimController* suppressionAimController;
    CombatProjectileAimController* currentAimController;
};

// src: PC_PDB_2019 0x14088fe30
bool CombatBehaviorContextGun::ShouldStopSuppression() const
{
    return currentAimController != aimController &&
           CombatBehaviorController_pCurrentThread->behaviorController->combatController->state->targetDetected &&
           aimController->CheckRange() && aimController->CheckAim(30.0f);
}
}   // namespace ns_CombatBehaviorContextGun_ShouldStopSuppression

// @f4 0x1408902a0
namespace ns_CombatBehaviorContextGun_CalcFireChargeTime {
extern const float fCombatRangedGunFireChargeSuppressionMultMax_uValue_str;
extern const float fCombatRangedGunFireChargeSuppressionMultMin_uValue_str;
extern const float fCombatRangedGunFireChargeMultMax_uValue_str;
extern const float fCombatRangedGunFireChargeMultMin_uValue_str;

float BSRandom_Float(float a, float b);

struct Stats
{
    char pad[0xf8];
    float rate;
};

struct Fallback
{
    char pad[0x290];
    float rate;
};

struct Owner
{
    char pad10[0x10];
    void* begin;
    char pad18[8];
    void* end;
    Fallback* fallback;
    Stats* stats;

    float CombatBehaviorContextGun_CalcFireChargeTime();
};

float Owner::CombatBehaviorContextGun_CalcFireChargeTime()
{
    float scale;
    if (end != begin)
        scale = BSRandom_Float(fCombatRangedGunFireChargeSuppressionMultMin_uValue_str, fCombatRangedGunFireChargeSuppressionMultMax_uValue_str);
    else
        scale = BSRandom_Float(fCombatRangedGunFireChargeMultMin_uValue_str, fCombatRangedGunFireChargeMultMax_uValue_str);
    float rate;
    if (stats)
        rate = stats->rate;
    else
        rate = fallback->rate;
    return rate * scale;
}
}   // namespace ns_CombatBehaviorContextGun_CalcFireChargeTime

// @f4 0x140890470
namespace ns_CombatBehaviorContextGun_SaveGame {
uint64_t CombatStaticBlackboard_SaveGame_CombatBehaviorContextGun();
uint64_t CombatObjectT_Save_CombatObject(uint64_t, uint64_t);
uint64_t BGSObjectInstance_SaveGame_BGSSaveFormBuffer(uint64_t, uint64_t);
uint64_t BGSEquipIndex_SaveGame(uint64_t, uint64_t);
uint64_t AITimer_SaveGame(uint64_t, uint64_t);

uint64_t CombatBehaviorContextGun_SaveGame(uint64_t arg1, uint64_t arg2)
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorContextGun();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    CombatObjectT_Save_CombatObject(arg2, value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    CombatObjectT_Save_CombatObject(arg2, value4);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    CombatObjectT_Save_CombatObject(arg2, value6);
    BGSObjectInstance_SaveGame_BGSSaveFormBuffer(arg1 + 0x28, arg2);
    BGSEquipIndex_SaveGame(arg1 + 0x38, arg2);
    AITimer_SaveGame(arg1, arg2);
    return AITimer_SaveGame(arg1 + 0x8, arg2);
}
}   // namespace ns_CombatBehaviorContextGun_SaveGame

// @f4 0x1408904f0
namespace ns_CombatBehaviorContextGun_LoadGame {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}

    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatProjectileAimController)
class CombatProjectileAimController : public CombatObject {
};

class TESForm;
class TESObjectWEAP;
class TBO_InstanceData;

// An object with its instance data.  src: PC_PDB_2019 BGSObjectInstance
class BGSObjectInstance {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

// An object instance of one form type.  src: PC_PDB_2019 BGSObjectInstanceT
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
};

// An equip slot index.  src: PC_PDB_2019 BGSEquipIndex
class BGSEquipIndex {
public:
    uint32_t uiIndex;
};

// A timer on the combat AI clock.  src: PC_PDB_2019 AITimer
class AITimer {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    float fStartTime;
    float fTargetTime;
};

// Reads a four-byte value from a save game.  src: f4decomp_symbols.json (LoadFourByteField)
void LoadFourByteField(uint32_t& arValue, BGSLoadGameBuffer* apLoadGameBuffer);

// src: PC_PDB_2019 (CombatBehaviorContextBase)
class CombatBehaviorContextBase {
};

// The static blackboard data of a behavior context.  src: PC_PDB_2019 CombatBehaviorStaticBlackboardBase
template <class Context, class Base>
class CombatBehaviorStaticBlackboardBase : public Base {
};

// A blackboard of static members.  src: PC_PDB_2019 CombatStaticBlackboard
template <class Base>
class CombatStaticBlackboard : public Base {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 CombatBehaviorStaticBlackboard
template <class Context, class Base>
class CombatBehaviorStaticBlackboard : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<Context, Base> > {
};

// The base of a behavior context.  src: PC_PDB_2019 CombatBehaviorContext
template <class Context>
class CombatBehaviorContext : public CombatBehaviorStaticBlackboard<Context, CombatBehaviorContextBase> {
};

// The context of the gun behaviors.  src: PC_PDB_2019 CombatBehaviorContextGun
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun> {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    AITimer TargetUpdateTimer;
    AITimer GunStateUpdateTimer;
    NiPointer<CombatProjectileAimController> spAimController;
    NiPointer<CombatProjectileAimController> spSuppressionAimController;
    CombatProjectileAimController* pCurrentAimController;
    BGSObjectInstanceT<TESObjectWEAP> Weapon;
    BGSEquipIndex EquipIndex;
};

// Reads the blackboard, the aim controllers, the gun and its timers from a save game.  src: PC_PDB_2019 0x1408904f0
void CombatBehaviorContextGun::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    CombatBehaviorContext<CombatBehaviorContextGun>::LoadGame(apLoadGameBuffer);
    spAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    spSuppressionAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    pCurrentAimController = static_cast<CombatProjectileAimController*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    Weapon.LoadGame(apLoadGameBuffer);
    LoadFourByteField(EquipIndex.uiIndex, apLoadGameBuffer);
    TargetUpdateTimer.LoadGame(apLoadGameBuffer);
    GunStateUpdateTimer.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorContextGun_LoadGame

// @f4 0x1408905c0
namespace ns_CombatBehaviorGunBurstFire_Enter {
class TESObjectCELL;
class BGSEquipIndex {
public:
  unsigned uiIndex;
};

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  NiPointer &operator=(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
    return *this;
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
  bool CanRangedAttack(BGSEquipIndex aEquipIndex) const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &handle,
      NiPointer<T> &out) throw();
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pPointer);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct CombatTargetState {
  char state[0x27];
  bool bTargetDetected;
};
struct CombatController {
  char state[0x48];
  CombatTargetState *pTargetState;
  char state50[0x18];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatProjectileAimController {
public:
  bool CheckRange() throw();
};
struct AITimer {
  float fStartTime, fTargetTime;
  void Start(float t) throw();
};
class CombatBehaviorContextGun {
public:
  AITimer TargetUpdateTimer, GunStateUpdateTimer;
  NiPointer<CombatProjectileAimController> spAimController,
      spSuppressionAimController;
  CombatProjectileAimController *pCurrentAimController;
  char weaponState[0x10];
  BGSEquipIndex EquipIndex;
  bool CheckAmmo() const throw();
  bool CheckDetection() const throw();
  bool CheckAim() const throw();
  bool StartFiring() throw();
  float CalcBurstFireTime() const throw();
};
struct ContextEntry {
  unsigned __int64 node;
  unsigned offset, size;
};
struct ContextStore {
  char *data;
  unsigned __int64 capacity;
  unsigned entryCapacity;
  union {
    ContextEntry local[4];
    ContextEntry *heap;
  };
  ContextEntry *Entries() { return entryCapacity & 0x80000000u ? local : heap; }
};
struct CombatBehaviorThread {
  char stack[0x128];
  ContextStore *context;
  unsigned index;
  char nodeState[0x24];
  CombatBehaviorController *pController;
  CombatBehaviorContextGun *Context() throw() {
    return reinterpret_cast<CombatBehaviorContextGun *>(
        context->data + context->Entries()[index].offset);
  }
  void SetFailed(bool abFailed) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;
inline void AITimer::Start(float t) throw() {
  fStartTime = AITimer_fTimer;
  fTargetTime = t;
}
extern float fCombatRangedGunUpdateTime_uValue_str;
template <class T> class CombatBehaviorContextAction {};
class CombatBehaviorGunBurstFire
    : public CombatBehaviorContextAction<CombatBehaviorContextGun> {
  AITimer UpdateTimer;
  AITimer FireTimer;
  AITimer CooldownTimer;

public:
  void Enter() throw();
};
// src: PC_PDB_2019 0x1408905c0
void CombatBehaviorGunBurstFire::Enter() throw() {
  ActorRef spattacker(
      CombatBehaviorController_pCurrentThread->pController->pCombatController->Attacker());
  CombatBehaviorContextGun *context = CombatBehaviorController_pCurrentThread->Context();
  if (spattacker.actor->CanRangedAttack(context->EquipIndex) &&
      context->CheckAmmo() && context->CheckDetection() &&
      (!context->pCurrentAimController ||
       context->pCurrentAimController->CheckRange()) &&
      context->CheckAim() && context->StartFiring()) {
    FireTimer.Start(context->CalcBurstFireTime());
    UpdateTimer.Start(fCombatRangedGunUpdateTime_uValue_str);
  } else {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorGunBurstFire_Enter

// @f4 0x140890a20
namespace ns_CombatBehaviorGunBurstFire_SaveGame {
// src: reasoned name. Three pointer-sized parts handled the same way.
struct ThreeSameParts {
    void* first;   // 00
    void* second;  // 08
    void* third;   // 10
};

void AITimer_SaveGame(void* part, void* argument);  // handles one part

// src: reasoned name (one instance of a template). Hands each of the three parts and the argument to 0x140e8f060.
void CombatBehaviorGunBurstFire_SaveGame(ThreeSameParts* parts, void* argument)
{
    AITimer_SaveGame(&parts->first, argument);
    AITimer_SaveGame(&parts->second, argument);
    AITimer_SaveGame(&parts->third, argument);
}
}   // namespace ns_CombatBehaviorGunBurstFire_SaveGame

// @f4 0x140890a60
namespace ns_CombatBehaviorGunBurstFire_LoadGame {
// src: reasoned name. Three pointer-sized parts handled the same way.
struct ThreeSameParts {
    void* first;   // 00
    void* second;  // 08
    void* third;   // 10
};

void AITimer_LoadGame(void* part, void* argument);  // handles one part

// src: reasoned name (one instance of a template). Hands each of the three parts and the argument to 0x140e8f110.
void CombatBehaviorGunBurstFire_LoadGame(ThreeSameParts* parts, void* argument)
{
    AITimer_LoadGame(&parts->first, argument);
    AITimer_LoadGame(&parts->second, argument);
    AITimer_LoadGame(&parts->third, argument);
}
}   // namespace ns_CombatBehaviorGunBurstFire_LoadGame

// @f4 0x140890aa0
namespace ns_CombatBehaviorGunSuppressiveBurstFire_Enter {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStackObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr kCurrentObject;
};

// The combat behavior thread running on this OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct CombatTarget
{
    uint8_t pad00[0x6c];
    uint32_t uiId;
};

struct CombatAim
{
    uint8_t pad00[0x10];
    CombatTarget* pTarget;
    uint8_t pad18[0xc];
    uint32_t uiTargetId;
    uint8_t pad28[0xc];
    uint32_t uiFlags;
};

struct GunData
{
    uint8_t pad00[0x10];
    CombatAim* pAim;
    CombatAim* pFire;
    CombatAim* pPrevFire;
};

class CombatBehaviorGunBurstFire
{
public:
    void Enter();
};

class CombatBehaviorGunSuppressiveBurstFire : public CombatBehaviorGunBurstFire
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x140890aa0
void CombatBehaviorGunSuppressiveBurstFire::Enter()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    GunData* pData = pThread->GetCurrentObject().Get<GunData>();
    CombatAim* pAim = pData->pAim;
    if (pAim && pData->pFire)
    {
        uint32_t uiId = pAim->uiTargetId;
        if (!uiId || (pAim->pTarget && pAim->pTarget->uiId == uiId))
        {
            pAim->uiFlags |= 0x4000;
            pData->pFire->uiFlags &= ~2u;
            pData->pPrevFire = pData->pFire;
            CombatBehaviorGunBurstFire::Enter();
            return;
        }
    }
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace ns_CombatBehaviorGunSuppressiveBurstFire_Enter

// @f4 0x140890b60
namespace ns_CombatBehaviorGunSuppressiveBurstFire_Exit {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    CombatBehaviorStackObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr kCurrentObject;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatAimController
{
public:
    void ClearAim();
    uint8_t pad00[0x34];
    uint32_t uiFlags;
};

class CombatBehaviorContextGun
{
public:
    void StopFiring();
    uint8_t pad00[0x10];
    CombatAimController* pAim;
    CombatAimController* pFire;
    CombatAimController* pPrevFire;
};

extern float real_ff7fffff;

class CombatBehaviorGunBurstFire
{
public:
    uint8_t pad00[0xc];
    float fBurstTime;
};

class CombatBehaviorGunSuppressiveBurstFire : public CombatBehaviorGunBurstFire
{
public:
    void Exit();
};

// src: PC_PDB_2019 0x140890b60
void CombatBehaviorGunSuppressiveBurstFire::Exit()
{
    if (!(fBurstTime <= real_ff7fffff))
    {
        CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
        uint32_t uiIndex = pThread->kCurrentObject.uiIndex;
        pThread->kCurrentObject.pStack->GetData<CombatBehaviorContextGun>(uiIndex)->StopFiring();
    }
    CombatBehaviorContextGun* pData = CombatBehaviorController_pCurrentThread->GetCurrentObject().Get<CombatBehaviorContextGun>();
    if (pData->pAim && pData->pFire)
    {
        pData->pAim->uiFlags &= ~0x4000u;
        CombatAimController* pFire = pData->pFire;
        pFire->uiFlags |= 2;
        pFire->ClearAim();
        pData->pPrevFire = pData->pAim;
    }
}
}   // namespace ns_CombatBehaviorGunSuppressiveBurstFire_Exit

// @f4 0x140890c40
namespace ns_CombatBehaviorGunFire_Enter {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class Actor;
class CombatBehaviorTreeNode;
class HandleManager;
template <int A, int B> class BSUntypedPointerHandle;
template <class T> class NiPointer;

class BGSEquipIndex
{
public:
    uint32_t uiIndex;
};

template <class T, class H>
class BSPointerHandle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : iBits(arHandle.iBits) {}
    uint32_t iBits;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class BSHandleRefObject
{
public:
    virtual void Slot0();
    virtual void DeleteThis() throw();

    void DecRefHandle() throw()
    {
        if ((AtomicDecrement(&iRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long iRefCount;
};

class Actor
{
public:
    bool CanRangedAttack(BGSEquipIndex aEquipIndex) const;

    char pad00[0x20];
    BSHandleRefObject handleRef;    // 0x20
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};

template <class T, class M>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointerOut);
};

extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;    // the null handle

// Actor source as held by the combat controller: the cached actor wins over the handle.
struct CombatActorSource
{
    Actor* pCached;
    ActorHandle hActor;

    CombatActorSource(Actor* apCached, ActorHandle ahActor)
        : pCached(apCached), hActor(apCached ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}
};

struct CombatActorResolver
{
    NiPointer<Actor> spActor;
    Actor* pActor;

    void Resolve(const CombatActorSource& arSource)
    {
        if (arSource.hActor.iBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arSource.hActor, spActor);
            pActor = spActor.m_pObject;
        }
        else
        {
            pActor = arSource.pCached;
        }
    }
};

class CombatController
{
public:
    char pad000[0x68];
    ActorHandle hAttacker;      // 0x68
    char pad06c[0x178 - 0x6c];
    Actor* pCachedAttacker;     // 0x178
};

class CombatProjectileAimController
{
public:
    bool CheckRange();
};

class CombatBehaviorContextGun
{
public:
    bool StartFiring();
    bool CheckAmmo() const;
    bool CheckDetection() const;
    bool CheckAim() const;

    char pad00[0x20];
    CombatProjectileAimController* pAimController;  // 0x20
    char pad28[0x38 - 0x28];
    BGSEquipIndex EquipIndex;                       // 0x38
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct LocalStackFrameArray
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

struct CombatBlackboard
{
    char pad00[0x68];
    CombatController* pCombatController;    // 0x68
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStack Stack;                      // 0x000
    LocalStackFrameArray StackFrameArray;      // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                           // 0x128
    char pad138[0x158 - 0x138];
    CombatBlackboard* pBlackboard;        // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorGunFire
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x140890c40
void CombatBehaviorGunFire::Enter()
{
    CombatController* controller = CombatBehaviorController_pCurrentThread->pBlackboard->pCombatController;
    CombatActorSource source(controller->pCachedAttacker, controller->hAttacker);
    CombatActorResolver spattacker;
    spattacker.Resolve(source);
    Actor* held = spattacker.spActor.m_pObject;
    Actor* attacker = spattacker.pActor;
    CombatBehaviorContextGun* context = CombatBehaviorController_pCurrentThread->ContextPtr.Get<CombatBehaviorContextGun>();
    if (!attacker->CanRangedAttack(context->EquipIndex) || !context->CheckAmmo() || !context->CheckDetection()
        || (context->pAimController && !context->pAimController->CheckRange()) || !context->CheckAim()
        || !context->StartFiring())
    {
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        thread->SetFailed(true);
        thread->Ascend();
    }
    if (held)
        held->handleRef.DecRefHandle();
}
}   // namespace ns_CombatBehaviorGunFire_Enter

// @f4 0x140891030
namespace ns_CombatBehaviorGunSuppressiveFire_Enter {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStackObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr kCurrentObject;
};

// The combat behavior thread running on this OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct CombatTarget
{
    uint8_t pad00[0x6c];
    uint32_t uiId;
};

struct CombatAim
{
    uint8_t pad00[0x10];
    CombatTarget* pTarget;
    uint8_t pad18[0xc];
    uint32_t uiTargetId;
    uint8_t pad28[0xc];
    uint32_t uiFlags;
};

struct GunData
{
    uint8_t pad00[0x10];
    CombatAim* pAim;
    CombatAim* pFire;
    CombatAim* pPrevFire;
};

class CombatBehaviorGunFire
{
public:
    void Enter();
};

class CombatBehaviorGunSuppressiveFire : public CombatBehaviorGunFire
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x140891030
void CombatBehaviorGunSuppressiveFire::Enter()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    GunData* pData = pThread->GetCurrentObject().Get<GunData>();
    CombatAim* pAim = pData->pAim;
    if (pAim && pData->pFire)
    {
        uint32_t uiId = pAim->uiTargetId;
        if (!uiId || (pAim->pTarget && pAim->pTarget->uiId == uiId))
        {
            pAim->uiFlags |= 0x4000;
            pData->pFire->uiFlags &= ~2u;
            pData->pPrevFire = pData->pFire;
            CombatBehaviorGunFire::Enter();
            return;
        }
    }
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace ns_CombatBehaviorGunSuppressiveFire_Enter

// @f4 0x1408910f0
namespace ns_CombatBehaviorGunSuppressiveFire_Exit {
// src: PC_PDB_2019 0x1408910f0
struct CombatObjectEntry
{
    void* pType;
    unsigned int uiOffset;
    unsigned int pad;
};

struct CombatBehaviorStack
{
    char* pBuffer;                 // +0x00
    char pad08[8];
    unsigned int uiCapacityAndFlag; // +0x10
    unsigned int pad14;
    union
    {
        CombatObjectEntry* pHeap;           // +0x18
        CombatObjectEntry aLocal[1];
    };
    CombatObjectEntry* GetEntries() { return (uiCapacityAndFlag & 0x80000000) ? aLocal : pHeap; }
};

class CombatAimController
{
public:
    void ClearAim();
    char pad[0x34];
    unsigned int uiFlags; // +0x34
};

class CombatBehaviorContextGun
{
public:
    void StopFiring();
    char pad[0x10];
    CombatAimController* pAimController;   // +0x10
    CombatAimController* pFireController;  // +0x18
    CombatAimController* pLastController;  // +0x20
};

class CombatBehaviorThread
{
public:
    char pad[0x128];
    CombatBehaviorStack* pContextStack; // +0x128
    unsigned int uiContextIndex;                  // +0x130
    template <class T> T* GetContext()
    {
        CombatBehaviorStack* pStack = pContextStack;
        return (T*)(pStack->pBuffer + pStack->GetEntries()[uiContextIndex].uiOffset);
    }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread; // the running behaviour thread

class CombatBehaviorGunFire {};

class CombatBehaviorGunSuppressiveFire : public CombatBehaviorGunFire
{
public:
    char pad[8];
    void Exit();
};

void CombatBehaviorGunSuppressiveFire::Exit()
{
    CombatBehaviorController_pCurrentThread->GetContext<CombatBehaviorContextGun>()->StopFiring();
    CombatBehaviorContextGun* pContext = CombatBehaviorController_pCurrentThread->GetContext<CombatBehaviorContextGun>();
    if (pContext->pAimController && pContext->pFireController)
    {
        pContext->pAimController->uiFlags &= ~0x4000u;
        CombatAimController* pFire = pContext->pFireController;
        pFire->uiFlags |= 2;
        pFire->ClearAim();
        pContext->pLastController = pContext->pAimController;
    }
}
}   // namespace ns_CombatBehaviorGunSuppressiveFire_Exit

// @f4 0x1408911b0
namespace ns_CombatBehaviorGunFireCharge_Enter {
class TESObjectCELL;
class BGSEquipIndex {
public:
  unsigned uiIndex;
};

class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  NiPointer &operator=(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
    return *this;
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
};
class Actor : public TESObjectREFR {
public:
  bool CanRangedAttack(BGSEquipIndex aEquipIndex) const throw();
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &handle,
      NiPointer<T> &out) throw();
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle BSUntypedPointerHandle_21_5_hNull;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pPointer;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pPointer);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};

struct CombatTargetState {
  char state[0x27];
  bool bTargetDetected;
};
struct CombatController {
  char state[0x48];
  CombatTargetState *pTargetState;
  char state50[0x18];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
  ActorSource Attacker() throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
class CombatProjectileAimController {
public:
  bool CheckRange() throw();
};
struct AITimer {
  float fStartTime, fTargetTime;
  void Start(float t) throw();
};
class CombatBehaviorContextGun {
public:
  AITimer TargetUpdateTimer, GunStateUpdateTimer;
  NiPointer<CombatProjectileAimController> spAimController,
      spSuppressionAimController;
  CombatProjectileAimController *pCurrentAimController;
  char weaponState[0x10];
  BGSEquipIndex EquipIndex;
  bool CheckAmmo() const throw();
  bool CheckDetection() const throw();
  bool StartCharge() throw();
  float CalcFireChargeTime() const throw();
};
struct ContextEntry {
  unsigned __int64 node;
  unsigned offset, size;
};
struct ContextStore {
  char *data;
  unsigned __int64 capacity;
  unsigned entryCapacity;
  union {
    ContextEntry local[4];
    ContextEntry *heap;
  };
  ContextEntry *Entries() { return entryCapacity & 0x80000000u ? local : heap; }
};
struct CombatBehaviorThread {
  char stack[0x128];
  ContextStore *context;
  unsigned index;
  char nodeState[0x24];
  CombatBehaviorController *pController;
  CombatBehaviorContextGun *Context() throw() {
    return reinterpret_cast<CombatBehaviorContextGun *>(
        context->data + context->Entries()[index].offset);
  }
  void SetFailed(bool abFailed) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
extern float AITimer_fTimer;
inline void AITimer::Start(float t) throw() {
  fStartTime = AITimer_fTimer;
  fTargetTime = t;
}
class CombatBehaviorGunFire {
  void *vtbl;
};
class CombatBehaviorGunFireCharge : public CombatBehaviorGunFire {
  AITimer ChargeTimer;

public:
  void Enter() throw();
};
// src: PC_PDB_2019 0x1408911b0
void CombatBehaviorGunFireCharge::Enter() throw() {
  ActorRef spattacker(
      CombatBehaviorController_pCurrentThread->pController->pCombatController->Attacker());
  CombatBehaviorContextGun *context = CombatBehaviorController_pCurrentThread->Context();
  bool bStarted = false;
  if (spattacker.actor->CanRangedAttack(context->EquipIndex) &&
      context->CheckAmmo() &&
      (context->pCurrentAimController != context->spAimController.ptr ||
       CombatBehaviorController_pCurrentThread->pController->pCombatController->pTargetState
           ->bTargetDetected) &&
      context->CheckDetection() &&
      (!context->pCurrentAimController ||
       context->pCurrentAimController->CheckRange())) {
    bStarted = context->StartCharge();
    ChargeTimer.Start(context->CalcFireChargeTime());
  }
  if (!bStarted) {
    CombatBehaviorThread *thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(true);
    thread->Ascend();
  }
}
}   // namespace ns_CombatBehaviorGunFireCharge_Enter

// @f4 0x140891360
namespace ns_CombatBehaviorGunFireCharge_Update {
// src: PC_PDB_2019 0x140891360

struct AITimer {
    float m_start;
    float m_end;
};

class CombatProjectileAimController {
public:
    bool CheckRange();
};

class CombatBehaviorGunFire {
public:
    char m_pad00[8];
    void Update();
};

class CombatBehaviorGunFireCharge : public CombatBehaviorGunFire {
public:
    AITimer ChargeTimer;
    void Update();
};

struct CombatBehaviorStack {
    void* m_base;
    char m_pad00[8];
    unsigned int m_flags;
    unsigned int m_pad01;
    void* m_storage;
};

struct ContextHandle {
    CombatBehaviorStack* m_stack;
    unsigned int m_index;
};

struct CombatBehaviorThread {
    char m_pad00[0x128];
    ContextHandle m_context;
};

class CombatBehaviorContextGun {
public:
    char m_pad00[0x20];
    CombatProjectileAimController* pCurrentAimController;
    bool CheckDetection() const;
    bool CheckAim() const;
    bool ShouldStartSuppression() const;
    bool StartFiring();
};

class CombatBehaviorAccessors {
public:
    static void Fail();
};

extern "C" __declspec(thread) char tls_pad_0[0x8f0];
extern "C" __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
extern "C" const float real_ff7fffff;
extern "C" const float AITimer_fTimer;
extern "C" const float fcombatRangedGunFireChargeUpdateTime_uValue_str;

static __forceinline bool TimerIsSet(const AITimer& timer)
{
    return timer.m_end > real_ff7fffff;
}

static __forceinline bool TimerIsExpired(const AITimer& timer)
{
    return (AITimer_fTimer - timer.m_start) >= timer.m_end;
}

void CombatBehaviorGunFireCharge::Update()
{
    if (TimerIsSet(ChargeTimer))
    {
        if (TimerIsExpired(ChargeTimer))
        {
            CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
            ContextHandle handle = thread->m_context;
            CombatBehaviorStack* stack = handle.m_stack;
            unsigned int index = handle.m_index;
            char* elems = (stack->m_flags & 0x80000000u) ? (char*)&stack->m_storage : (char*)stack->m_storage;
            unsigned int offset = *(unsigned int*)(elems + (unsigned long long)index * 16 + 8);
            CombatBehaviorContextGun* context = (CombatBehaviorContextGun*)((char*)stack->m_base + offset);

            if (context->CheckDetection() &&
                (!context->pCurrentAimController || context->pCurrentAimController->CheckRange()) &&
                context->CheckAim())
            {
                if (context->StartFiring())
                {
                    ChargeTimer.m_start = -3.402823466e+38f;
                    ChargeTimer.m_end = -3.402823466e+38f;
                    return;
                }
                return CombatBehaviorAccessors::Fail();
            }

            if (context->ShouldStartSuppression())
                return CombatBehaviorAccessors::Fail();

            ChargeTimer.m_end = AITimer_fTimer + fcombatRangedGunFireChargeUpdateTime_uValue_str - ChargeTimer.m_start;
            return;
        }
    }

    if (!TimerIsSet(ChargeTimer))
        CombatBehaviorGunFire::Update();
}
}   // namespace ns_CombatBehaviorGunFireCharge_Update

// @f4 0x140891490
namespace ns_CombatBehaviorGunFireCharge_SaveGame {
struct Object
{
    uint8_t unknown000[0x8];
    uint8_t unknown008;
};

void AITimer_SaveGame(void* object, void* data);

void CombatBehaviorGunFireCharge_SaveGame(Object* object, void* data)
{
    AITimer_SaveGame(object, data);
    AITimer_SaveGame(&object->unknown008, data);
}
}   // namespace ns_CombatBehaviorGunFireCharge_SaveGame

// @f4 0x1408914d0
namespace ns_CombatBehaviorGunFireCharge_LoadGame {
void AITimer_LoadGame(NiObject* object, void* arg);

void CombatBehaviorGunFireCharge_LoadGame(NiObject* object, void* arg)
{
    AITimer_LoadGame(object, arg);
    AITimer_LoadGame(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object) + 8), arg);
}
}   // namespace ns_CombatBehaviorGunFireCharge_LoadGame

// @f4 0x140891510
namespace ns_CombatBehaviorGunSuppressiveFireCharge_Enter {
struct CombatBehaviorStackFrame
{
    uint64_t unk00;
    uint32_t uiDataOffset;
    uint32_t unk0c;
};

struct CombatBehaviorStack
{
    char* pDataBuffer;
    uint64_t unk08;
    uint32_t uiCapacity : 31;
    uint32_t bLocal : 1;
    uint32_t unk14;
    union
    {
        CombatBehaviorStackFrame* pHeap;
        CombatBehaviorStackFrame kLocal[1];
    };

    CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
    template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }
};

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* pStack;
    uint32_t uiIndex;

    template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();

    CombatBehaviorStackObjectPtr GetCurrentObject() const { return kCurrentObject; }

    uint8_t pad00[0x128];
    CombatBehaviorStackObjectPtr kCurrentObject;
};

// The combat behavior thread running on this OS thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

struct CombatTarget
{
    uint8_t pad00[0x6c];
    uint32_t uiId;
};

struct CombatAim
{
    uint8_t pad00[0x10];
    CombatTarget* pTarget;
    uint8_t pad18[0xc];
    uint32_t uiTargetId;
    uint8_t pad28[0xc];
    uint32_t uiFlags;
};

struct GunData
{
    uint8_t pad00[0x10];
    CombatAim* pAim;
    CombatAim* pFire;
    CombatAim* pPrevFire;
};

class CombatBehaviorGunFireCharge
{
public:
    void Enter();
};

class CombatBehaviorGunSuppressiveFireCharge : public CombatBehaviorGunFireCharge
{
public:
    void Enter();
};

// src: PC_PDB_2019 0x140891510
void CombatBehaviorGunSuppressiveFireCharge::Enter()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    GunData* pData = pThread->GetCurrentObject().Get<GunData>();
    CombatAim* pAim = pData->pAim;
    if (pAim && pData->pFire)
    {
        uint32_t uiId = pAim->uiTargetId;
        if (!uiId || (pAim->pTarget && pAim->pTarget->uiId == uiId))
        {
            pAim->uiFlags |= 0x4000;
            pData->pFire->uiFlags &= ~2u;
            pData->pPrevFire = pData->pFire;
            CombatBehaviorGunFireCharge::Enter();
            return;
        }
    }
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace ns_CombatBehaviorGunSuppressiveFireCharge_Enter

// @f4 0x1408915d0
namespace ns_CombatBehaviorGunSuppressiveFireCharge_Exit {
// src: PC_PDB_2019 0x1408915d0
// CombatBehaviorGunSuppressiveFireCharge::Exit() (Game/AI/Combat/CombatBehaviorRangedGun.cpp): stops firing and, when
// a charge aim controller was swapped in, hands aiming back to the regular aim controller.

// src: PC_PDB_2019 (CombatAimController, reduced)
class CombatAimController
{
public:
    void ClearAim();

    char unk00[0x34];
    unsigned int uiFlags;   // 34
};

// src: PC_PDB_2019 (CombatBehaviorContextGun, reduced)
class CombatBehaviorContextGun
{
public:
    void StopFiring();

    char unk00[0x10];
    CombatAimController* pAimController;          // 10
    CombatAimController* pChargeAimController;    // 18
    CombatAimController* pCurrentAimController;   // 20
};

// One frame of the behavior stack: the object and the offset of its data in the stack buffer.
struct CombatBehaviorStackEntry
{
    void* pObject;          // 00
    unsigned int uiOffset;  // 08
};

// src: PC_PDB_2019 (CombatBehaviorStack, reduced): the data buffer and its frames (small array, local storage when the
// top bit of the capacity word is set)
class CombatBehaviorStack
{
public:
    CombatBehaviorStackEntry* GetEntries() { return (uiCapacity & 0x80000000) ? (CombatBehaviorStackEntry*)&pEntries : pEntries; }

    template <class T>
    T* GetData(unsigned int auiIndex) { return (T*)(pBuffer + GetEntries()[auiIndex].uiOffset); }

    char* pBuffer;                         // 00
    char unk08[0x10 - 0x08];
    unsigned int uiCapacity;               // 10
    CombatBehaviorStackEntry* pEntries;    // 18
};

// src: PC_PDB_2019 (CombatBehaviorThread, reduced)
class CombatBehaviorThread
{
public:
    template <class T>
    T* GetCurrentContext() { return pStack->GetData<T>(uiCurrentFrame); }

    char unk000[0x128];
    CombatBehaviorStack* pStack;   // 128
    unsigned int uiCurrentFrame;   // 130
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the running combat behavior thread

// src: PC_PDB_2019 (CombatBehaviorGunFireCharge / CombatBehaviorGunSuppressiveFireCharge)
class CombatBehaviorGunFireCharge
{
public:
    void Exit();
};

class CombatBehaviorGunSuppressiveFireCharge : public CombatBehaviorGunFireCharge
{
public:
    void Exit();
};

void CombatBehaviorGunSuppressiveFireCharge::Exit()
{
    CombatBehaviorController_pCurrentThread->GetCurrentContext<CombatBehaviorContextGun>()->StopFiring();

    CombatBehaviorContextGun* pContext = CombatBehaviorController_pCurrentThread->GetCurrentContext<CombatBehaviorContextGun>();
    if (pContext->pAimController && pContext->pChargeAimController) {
        pContext->pAimController->uiFlags &= ~0x4000;
        CombatAimController* pChargeAimController = pContext->pChargeAimController;
        pChargeAimController->uiFlags |= 2;
        pChargeAimController->ClearAim();
        pContext->pCurrentAimController = pContext->pAimController;
    }
}
}   // namespace ns_CombatBehaviorGunSuppressiveFireCharge_Exit

// @f4 0x140891880
namespace ns_CombatBehaviorGunReload_ProcessEvent {
class Actor;
struct BGSEquipIndex {
  unsigned int uiIndex;
};

class Actor {
public:
  unsigned int GetCurrentAmmoCount(BGSEquipIndex aIndex);
};

namespace ActionInput {
struct Data {
  float fValue;
  Data(float a = 0.0f) : fValue(a) {}
};
}

class CombatAnimation {
public:
  enum ANIM { ANIM_RELOAD = 0x1a };
  static bool Execute(Actor *apActor, ANIM aAnim, ActionInput::Data aData);
};

namespace BSRandom {
float Float0To1();
}

struct WeaponData {
  char pad0[0x110];
  unsigned int uiFlags;
  char pad114[0x130 - 0x114];
  unsigned short usAmmoCapacity;

  bool GetChargingReload() const { return (uiFlags >> 3) & 1; }
};

struct TESObjectWEAP {
  char pad0[0x198];
  WeaponData weapData;
};

struct CombatBehaviorContextGun {
  char pad0[0x28];
  TESObjectWEAP *pWeapon;
  WeaponData *pInstanceData;
  BGSEquipIndex EquipIndex;

  bool GetChargingReload() const {
    return pInstanceData ? pInstanceData->GetChargingReload()
                         : pWeapon->weapData.GetChargingReload();
  }
  unsigned short GetAmmoCapacity() const {
    return pInstanceData ? pInstanceData->usAmmoCapacity
                         : pWeapon->weapData.usAmmoCapacity;
  }
};

struct CombatBehaviorStackEntry {
  void *pNode;
  unsigned int uiContextOffset;
};

struct CombatBehaviorStack {
  char *pContextData;
  char pad8[8];
  struct EntryArray {
    unsigned int uiFlags;
    union {
      CombatBehaviorStackEntry *pEntries;
      CombatBehaviorStackEntry InlineEntries[1];
    };
    CombatBehaviorStackEntry *GetEntries() {
      return (uiFlags & 0x80000000) ? InlineEntries : pEntries;
    }
    CombatBehaviorStackEntry &operator[](unsigned int i) { return GetEntries()[i]; }
  } Entries;
};

struct CombatBehaviorStackPos {
  CombatBehaviorStack *pStack;
  unsigned int uiIndex;

  template <class T> T *GetContext() const {
    return (T *)(pStack->pContextData + pStack->Entries[uiIndex].uiContextOffset);
  }
};

struct CombatBehaviorThread {
  char pad0[0x128];
  CombatBehaviorStackPos CurrentPos;

  CombatBehaviorStackPos GetCurrentPos() const { return CurrentPos; }
};

extern "C" __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;

class CombatAnimationEvent {
public:
  Actor &rActor;
  BSFixedString Event;
  BSFixedString Payload;
};

extern "C" BSFixedString FixedStrings_strReloadComplete;
extern "C" float fCombatRangedGunReloadChargingChance_uValue_str;

class CombatBehaviorGunReload {
public:
  void ProcessEvent(CombatAnimationEvent const &arEvent);
};

// src: PC_PDB_2019 0x140891880
void CombatBehaviorGunReload::ProcessEvent(CombatAnimationEvent const &arEvent) {
  if (arEvent.Event.pData == FixedStrings_strReloadComplete.pData) {
    CombatBehaviorContextGun *pContext =
        CombatBehaviorController_pCurrentThread->GetCurrentPos().GetContext<CombatBehaviorContextGun>();
    float fChance = fCombatRangedGunReloadChargingChance_uValue_str;
    if (!(BSRandom::Float0To1() > fChance) &&
        pContext->GetChargingReload()) {
      unsigned short usCapacity = pContext->GetAmmoCapacity();
      if (arEvent.rActor.GetCurrentAmmoCount(pContext->EquipIndex) < usCapacity)
        CombatAnimation::Execute(&arEvent.rActor, CombatAnimation::ANIM_RELOAD,
                                 ActionInput::Data(0.0f));
    }
  }
}
}   // namespace ns_CombatBehaviorGunReload_ProcessEvent

// @f4 0x140892630
namespace ns_CombatBehaviorGunReloadBehindCover_Exit {
// src: PC_PDB_2019 0x140892630 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread[];
extern uint8_t CombatMovementResource[];
bool CombatBehaviorController_GetResource(uint8_t*, uint8_t*, uint8_t*);
void CombatBehaviorResource_ForceReleaseResource(uint8_t*, uint8_t*);

void CombatBehaviorGunReloadBehindCover_Exit(uint8_t* self)
{
    uint64_t h18;
    uint64_t t0;
    uint64_t t1;
    bool r2;
    uint64_t t3;
    int32_t r4;
    h18 = (uint64_t)0;
    t0 = *(uint64_t*)(CombatBehaviorController_pCurrentThread);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x158);
    r2 = CombatBehaviorController_GetResource((uint8_t*)t1, CombatMovementResource, (uint8_t*)&h18);
    if (((uint8_t)r2 != (uint8_t)0x0)) {
        CombatBehaviorResource_ForceReleaseResource((uint8_t*)h18, (uint8_t*)*(uint64_t*)(CombatBehaviorController_pCurrentThread));
    }
    t3 = h18;
    if ((t3 != (uint64_t)0)) {
        r4 = _InterlockedDecrement((long*)((uint8_t*)(uint8_t*)t3 + 0x8));
        if ((r4 == 0)) {
            ((void (*)())*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t3) + 0x8))();
        }
    }
}
}   // namespace ns_CombatBehaviorGunReloadBehindCover_Exit

// @f4 0x1408926b0
namespace ns_CombatBehaviorGunReloadBehindCover_SaveGame {
extern "C" void CombatObjectT_Save_CombatObject(void* self, void* data);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t size);

struct Target {
    uint64_t unk00;
    void* unk08;
    float unk10;
    float unk14;
    float unk18;
};

struct Buffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" void CombatBehaviorGunReloadBehindCover_SaveGame(Target* self, Buffer* buffer)
{
    CombatObjectT_Save_CombatObject(buffer, self->unk08);
    float x = self->unk10;
    float y = self->unk14;
    float z = self->unk18;
    uint32_t newSize = buffer->unk14 + 0xc;
    if (newSize > buffer->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(buffer, newSize);
    }
    uint8_t* dst = buffer->data + buffer->unk14;
    *reinterpret_cast<float*>(dst) = x;
    *reinterpret_cast<float*>(dst + 4) = y;
    *reinterpret_cast<float*>(dst + 8) = z;
    buffer->unk14 = newSize;
}
}   // namespace ns_CombatBehaviorGunReloadBehindCover_SaveGame

// @f4 0x140892740
namespace ns_CombatBehaviorGunReloadBehindCover_LoadGame {
class BGSLoadFormBuffer;
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;
class CombatObjectSaveLoadManager;

// The engine's reference-counted base: a private stand-in.
// src: PDB 1.10.155 (class name, member names)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    uint32_t IncRefCount() { return _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    uint32_t DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
        {
            DeleteThis();
        }
        return newRefCount;
    }

    uint32_t m_uiRefCount;
};

// The engine's counted pointer: a private stand-in. It releases its object through its own Release member.
// src: PDB 1.10.155 (class name, member names, Acquire, Release and their parameter name)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(NULL) {}
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer() { Release(m_pObject); }

    T* Acquire(T* apObject)
    {
        if (apObject)
        {
            apObject->IncRefCount();
        }
        return apObject;
    }
    void Release(T* apObject)
    {
        if (apObject)
        {
            apObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(rhs.m_pObject);
            Release(pOld);
        }
        return *this;
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = Acquire(apObject);
            Release(pOld);
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

class CombatBehaviorGunReloadBehindCover;
class CombatPath;

class CombatBehaviorGunReloadBehindCover
{
public:
    void LoadGame(BGSLoadFormBuffer*);

    uint8_t unknown000[0x8];
    NiPointer<CombatPath> spPath;
    uint8_t unknown010[0xc];
};

class CombatObject : public NiRefObject
{
public:
};

class CombatPath : public CombatObject
{
public:
};

class BGSLoadGameBuffer
{
public:
    // src: PC_PDB_2019 0x140d06e20
    void LoadDataEndian(void*, unsigned int, unsigned int);
};

template <class, class, class, class> class CombatObjectT;
template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>
{
public:
    // src: PC_PDB_2019 0x14108b190
    static CombatObject* Load(BGSLoadGameBuffer*);
};

class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: PC_PDB_2019 0x140892740 (function name)
// src: PDB 1.10.155 (parameter names, class names, member names, member types, base classes)
void CombatBehaviorGunReloadBehindCover::LoadGame(BGSLoadFormBuffer* loadGameBuffer)
{
    CombatObject* entry;

    entry = CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(loadGameBuffer);
    this->spPath = static_cast<CombatPath*>(entry);
    loadGameBuffer->LoadDataEndian(this->unknown010, 0xc, 4);
}
}   // namespace ns_CombatBehaviorGunReloadBehindCover_LoadGame

// @f4 0x1408927f0
namespace ns_CombatBehaviorRangedGun_lambda_f4ba842c_operator_call {
struct Condition
{
    uint16_t value;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*ConditionTest)(const Condition* condition, const Condition* input);
extern ConditionTest** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct ConditionInput
{
    const Condition* input;

    int32_t CombatBehaviorRangedGun_lambda_f4ba842c_operator_call(const Condition* condition) const;
};

int32_t ConditionInput::CombatBehaviorRangedGun_lambda_f4ba842c_operator_call(const Condition* condition) const
{
    if (!(condition->flags & 0x80))
    {
        const Condition* argument = input;
        const size_t conditionType = condition->type;
        const size_t argumentType = argument->type;
        const bool result = CombatMathUtilities_pCheckIntersectionFunctionArray[conditionType][argumentType](condition, argument);
        if (result == (condition->flags & 1))
            return 0;
    }
    return 1;
}
}   // namespace ns_CombatBehaviorRangedGun_lambda_f4ba842c_operator_call

// @f4 0x140892860
namespace ns_CombatBehaviorRangedGun_lambda_1e35682c_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatBehaviorRangedGun_lambda_1e35682c_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorRangedGun_lambda_1e35682c_operator_call

// @f4 0x1408928d0
namespace ns_CombatBehaviorRangedGun_lambda_7324678f_operator_call {
// src: reasoned name. A collision pair handler (the dispatch tables hold one per pair of shape types).
typedef void (*CollisionPairHandler)();

extern CollisionPairHandler** CombatMathUtilities_pCheckIntersectionFunctionArray;  // a collision pair dispatch table, indexed by the two shape types

// src: reasoned name. The head of a collision shape: its type index at +2 and flags at +3.
struct CollisionShapeHeader {
    uint16_t unk00;  // 00
    uint8_t type;    // 02
    uint8_t flags;   // 03
};

// src: reasoned name. A query holding the shape tested against.
struct CollisionPairQuery {
    CollisionShapeHeader* other;  // 00
};

// Looks up the pair handler for the two shape types and asks it about the pair.
inline bool Handle(CollisionShapeHeader* shape, CollisionShapeHeader* other)
{
    return reinterpret_cast<bool (*)(CollisionShapeHeader*, CollisionShapeHeader*)>(
        CombatMathUtilities_pCheckIntersectionFunctionArray[shape->type][other->type])(shape, other);
}

// src: reasoned name (one instance of a collision filter template). 1 unless the shape takes part (flag 0x80) and the pair handler disagrees with its expected answer (flag bit 0).
uint32_t CombatBehaviorRangedGun_lambda_7324678f_operator_call(CollisionPairQuery* query, CollisionShapeHeader* shape)
{
    if (shape->flags & 0x80) {
        if (Handle(shape, query->other) != (shape->flags & 1)) {
            return 0;
        }
    }
    return 1;
}
}   // namespace ns_CombatBehaviorRangedGun_lambda_7324678f_operator_call

// @f4 0x140892930
namespace ns_CombatBehaviorTreeGun_Initialize {
struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_comma(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_index(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_operator_assign_2(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false));
}


extern const char CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorGunReload_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorGunReloadBehindCover_vftable;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
extern const char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextGun;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorGunSuppressiveFireCharge;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorGunFireCharge_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorGunSuppressiveBurstFire;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorLoopFallbackSelector;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveFire_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorGunFire_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_IndexChildSelector;
extern const char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextGun;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
extern const char CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextGun;

struct Actor;
struct EquipContext;
struct InventoryItem;
struct GunContext;
struct Attacker {};
struct ChanceExpression { float (*evaluate)(Actor*); Attacker subject; };
struct RandomExpression { bool (*test)(float); ChanceExpression chance; };
struct RandomNode : TreeNode { RandomExpression expression; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ConditionNode : TreeNode { bool (*test)(const GunContext*); bool enabled; };
struct ValueNode : TreeNode { TreeNode* child; unsigned (*select)(const GunContext*); };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
bool RandomBoolChance(float);
const InventoryItem* CombatBehaviorEquipContext_QEquippedItem(EquipContext*);
unsigned CombatBehaviorContextGun_GetAttackType(const GunContext*);
bool CombatBehaviorContextGun_CheckShouldReload(const GunContext*);
float CombatAIFormulas_CalcRangedGunReloadBehindCoverChance(Actor*);
float CombatAIFormulas_CalcRangedGunAttackChance(Actor*);

void CombatBehaviorTreeGun_Initialize(BehaviorTree* tree) {
    IdleNode* idle;
    if (IdleNode* storage=AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
        storage->duration=0.25f;
        idle=storage;
    } else {
        idle=0;
    }
    TreeNode* reload;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorGunReload_vftable;
        reload=storage;
    } else {
        reload=0;
    }
    TreeNode* coveredReload;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorGunReloadBehindCover_vftable;
        coveredReload=storage;
    } else {
        coveredReload=0;
    }
    ChanceExpression randomReloadChance;
    randomReloadChance.evaluate=CombatAIFormulas_CalcRangedGunReloadBehindCoverChance;
    RandomExpression randomReloadPredicate={RandomBoolChance,randomReloadChance};
    RandomNode* randomReload;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
        storage->expression=randomReloadPredicate;
        storage->enabled=true;
        randomReload=storage;
    } else {
        randomReload=0;
    }
    char randomReloadLabel[260];
    FormatTextBuffer(randomReloadLabel,sizeof(randomReloadLabel),"RandomNode - %s","Reload Behind Cover");
    FixedString randomReloadName;
    BSFixedString_operator_assign_2(&randomReload->name,BSFixedString_ctor_char(&randomReloadName,randomReloadLabel));
    BSFixedString_dtor(&randomReloadName);
    CombatBehaviorTreeNode_AddChild(randomReload,coveredReload);
    TreeBranch coveredReloadBranch;
    CombatBehaviorTree_AddNode(&coveredReloadBranch,"Reload Behind Cover",coveredReload);
    TreeNode* reloadSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        reloadSelector=storage;
    } else {
        reloadSelector=0;
    }
    ConditionNode* checkReload;
    if (ConditionNode* storage=AllocateNode<ConditionNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextGun;
        storage->test=CombatBehaviorContextGun_CheckShouldReload;
        storage->enabled=true;
        checkReload=storage;
    } else {
        checkReload=0;
    }
    char checkReloadLabel[260];
    FormatTextBuffer(checkReloadLabel,sizeof(checkReloadLabel),"ConditionalNode - %s","Reload Selector");
    FixedString checkReloadName;
    BSFixedString_operator_assign_2(&checkReload->name,BSFixedString_ctor_char(&checkReloadName,checkReloadLabel));
    BSFixedString_dtor(&checkReloadName);
    CombatBehaviorTreeNode_AddChild(checkReload,reloadSelector);
    TreeBranch reloadSelectorBranch;
    CombatBehaviorTree_AddNode(&reloadSelectorBranch,"Reload Selector",reloadSelector);
    TreeNode* suppressCharge;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatBehaviorGunSuppressiveFireCharge;
        suppressCharge=storage;
    } else {
        suppressCharge=0;
    }
    TreeNode* fireCharge;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorGunFireCharge_vftable;
        fireCharge=storage;
    } else {
        fireCharge=0;
    }
    TreeNode* chargeSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        chargeSelector=storage;
    } else {
        chargeSelector=0;
    }
    ChanceExpression randomChargeChance;
    randomChargeChance.evaluate=CombatAIFormulas_CalcRangedGunAttackChance;
    RandomExpression randomChargePredicate={RandomBoolChance,randomChargeChance};
    RandomNode* randomCharge;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
        storage->expression=randomChargePredicate;
        storage->enabled=true;
        randomCharge=storage;
    } else {
        randomCharge=0;
    }
    char randomChargeLabel[260];
    FormatTextBuffer(randomChargeLabel,sizeof(randomChargeLabel),"RandomNode - %s","Fire Charge Selector");
    FixedString randomChargeName;
    BSFixedString_operator_assign_2(&randomCharge->name,BSFixedString_ctor_char(&randomChargeName,randomChargeLabel));
    BSFixedString_dtor(&randomChargeName);
    CombatBehaviorTreeNode_AddChild(randomCharge,chargeSelector);
    TreeBranch chargeSelectorBranch;
    CombatBehaviorTree_AddNode(&chargeSelectorBranch,"Fire Charge Selector",chargeSelector);
    TreeNode* suppressBurst;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatBehaviorGunSuppressiveBurstFire;
        suppressBurst=storage;
    } else {
        suppressBurst=0;
    }
    TreeNode* fireBurst;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_vftable;
        fireBurst=storage;
    } else {
        fireBurst=0;
    }
    TreeNode* burstSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatBehaviorLoopFallbackSelector;
        burstSelector=storage;
    } else {
        burstSelector=0;
    }
    ChanceExpression randomBurstChance;
    randomBurstChance.evaluate=CombatAIFormulas_CalcRangedGunAttackChance;
    RandomExpression randomBurstPredicate={RandomBoolChance,randomBurstChance};
    RandomNode* randomBurst;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
        storage->expression=randomBurstPredicate;
        storage->enabled=true;
        randomBurst=storage;
    } else {
        randomBurst=0;
    }
    char randomBurstLabel[260];
    FormatTextBuffer(randomBurstLabel,sizeof(randomBurstLabel),"RandomNode - %s","Burst Fire Selector");
    FixedString randomBurstName;
    BSFixedString_operator_assign_2(&randomBurst->name,BSFixedString_ctor_char(&randomBurstName,randomBurstLabel));
    BSFixedString_dtor(&randomBurstName);
    CombatBehaviorTreeNode_AddChild(randomBurst,burstSelector);
    TreeBranch burstSelectorBranch;
    CombatBehaviorTree_AddNode(&burstSelectorBranch,"Burst Fire Selector",burstSelector);
    TreeNode* suppressFire;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveFire_vftable;
        suppressFire=storage;
    } else {
        suppressFire=0;
    }
    TreeNode* fire;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorGunFire_vftable;
        fire=storage;
    } else {
        fire=0;
    }
    TreeNode* fireSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatBehaviorLoopFallbackSelector;
        fireSelector=storage;
    } else {
        fireSelector=0;
    }
    ChanceExpression randomFireChance;
    randomFireChance.evaluate=CombatAIFormulas_CalcRangedGunAttackChance;
    RandomExpression randomFirePredicate={RandomBoolChance,randomFireChance};
    RandomNode* randomFire;
    if (RandomNode* storage=AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
        storage->expression=randomFirePredicate;
        storage->enabled=true;
        randomFire=storage;
    } else {
        randomFire=0;
    }
    char randomFireLabel[260];
    FormatTextBuffer(randomFireLabel,sizeof(randomFireLabel),"RandomNode - %s","Fire Selector");
    FixedString randomFireName;
    BSFixedString_operator_assign_2(&randomFire->name,BSFixedString_ctor_char(&randomFireName,randomFireLabel));
    BSFixedString_dtor(&randomFireName);
    CombatBehaviorTreeNode_AddChild(randomFire,fireSelector);
    TreeBranch fireSelectorBranch;
    CombatBehaviorTree_AddNode(&fireSelectorBranch,"Fire Selector",fireSelector);
    TreeNode* selector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_IndexChildSelector;
        selector=storage;
    } else {
        selector=0;
    }
    ValueNode* mode;
    if (ValueNode* storage=AllocateNode<ValueNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextGun;
        storage->child=selector;
        storage->select=CombatBehaviorContextGun_GetAttackType;
        mode=storage;
    } else {
        mode=0;
    }
    FixedString modeName;
    BSFixedString_operator_assign_2(&selector->name,BSFixedString_ctor_char(&modeName,"Gun Attack Type Selector"));
    BSFixedString_dtor(&modeName);
    char modeLabel[260];
    FormatTextBuffer(modeLabel,sizeof(modeLabel),"ValueNode - %s","Gun Attack Type Selector");
    TreeBranch modeBranch;
    CombatBehaviorTree_AddNode(&modeBranch,modeLabel,mode);
    TreeNode* attackSelector;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        attackSelector=storage;
    } else {
        attackSelector=0;
    }
    TreeNode* repeat;
    if (TreeNode* storage=AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
        repeat=storage;
    } else {
        repeat=0;
    }
    ContextNode* context;
    if (ContextNode* storage=AllocateNode<ContextNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch=&CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextGun;
        storage->item=CombatBehaviorEquipContext_QEquippedItem;
        context=storage;
    } else {
        context=0;
    }
    TreeBranch idleBranch;
    TreeBranch* idleBranchLink=CombatBehaviorTree_AddNode(&idleBranch,"Gun Attack Idle",idle);
    TreeBranch reloadBranch;
    TreeBranch* reloadBranchLink=CombatBehaviorTree_AddNode(&reloadBranch,"Reload",reload);
    TreeBranch* coveredReloadChildren=CombatBehaviorTree_TreeBuilder_operator_comma(&coveredReloadBranch,reloadBranchLink);
    TreeBranch* reloadSelectorChildren=CombatBehaviorTree_TreeBuilder_operator_index(&reloadSelectorBranch,coveredReloadChildren);
    TreeBranch suppressChargeBranch;
    TreeBranch* suppressChargeBranchLink=CombatBehaviorTree_AddNode(&suppressChargeBranch,"Suppressive Fire Charge",suppressCharge);
    TreeBranch fireChargeBranch;
    TreeBranch* fireChargeBranchLink=CombatBehaviorTree_AddNode(&fireChargeBranch,"Fire Charge",fireCharge);
    TreeBranch* fireChargeChildren=CombatBehaviorTree_TreeBuilder_operator_comma(fireChargeBranchLink,suppressChargeBranchLink);
    TreeBranch* chargeSelectorChildren=CombatBehaviorTree_TreeBuilder_operator_index(&chargeSelectorBranch,fireChargeChildren);
    TreeBranch suppressBurstBranch;
    TreeBranch* suppressBurstBranchLink=CombatBehaviorTree_AddNode(&suppressBurstBranch,"Suppressive Burst Fire",suppressBurst);
    TreeBranch fireBurstBranch;
    TreeBranch* fireBurstBranchLink=CombatBehaviorTree_AddNode(&fireBurstBranch,"Burst Fire",fireBurst);
    TreeBranch* fireBurstChildren=CombatBehaviorTree_TreeBuilder_operator_comma(fireBurstBranchLink,suppressBurstBranchLink);
    TreeBranch* burstSelectorChildren=CombatBehaviorTree_TreeBuilder_operator_index(&burstSelectorBranch,fireBurstChildren);
    TreeBranch suppressFireBranch;
    TreeBranch* suppressFireBranchLink=CombatBehaviorTree_AddNode(&suppressFireBranch,"Suppressive Fire",suppressFire);
    TreeBranch fireBranch;
    TreeBranch* fireBranchLink=CombatBehaviorTree_AddNode(&fireBranch,"Fire",fire);
    TreeBranch* fireChildren=CombatBehaviorTree_TreeBuilder_operator_comma(fireBranchLink,suppressFireBranchLink);
    TreeBranch* fireSelectorChildren=CombatBehaviorTree_TreeBuilder_operator_index(&fireSelectorBranch,fireChildren);
    fireSelectorChildren=CombatBehaviorTree_TreeBuilder_operator_comma(fireSelectorChildren,burstSelectorChildren);
    fireSelectorChildren=CombatBehaviorTree_TreeBuilder_operator_comma(fireSelectorChildren,chargeSelectorChildren);
    TreeBranch* modeChildren=CombatBehaviorTree_TreeBuilder_operator_index(&modeBranch,fireSelectorChildren);
    modeChildren=CombatBehaviorTree_TreeBuilder_operator_comma(modeChildren,reloadSelectorChildren);
    modeChildren=CombatBehaviorTree_TreeBuilder_operator_comma(modeChildren,idleBranchLink);
    TreeBranch attackSelectorBranch;
    TreeBranch* attackSelectorBranchLink=CombatBehaviorTree_AddNode(&attackSelectorBranch,"Gun Attack Selector",attackSelector);
    TreeBranch* attackSelectorChildren=CombatBehaviorTree_TreeBuilder_operator_index(attackSelectorBranchLink,modeChildren);
    TreeBranch repeatBranch;
    TreeBranch* repeatBranchLink=CombatBehaviorTree_AddNode(&repeatBranch,"Gun Attack Repeat",repeat);
    TreeBranch* repeatChildren=CombatBehaviorTree_TreeBuilder_operator_index(repeatBranchLink,attackSelectorChildren);
    TreeBranch contextBranch;
    TreeBranch* contextBranchLink=CombatBehaviorTree_AddNode(&contextBranch,"Gun Context",context);
    TreeBranch* contextChildren=CombatBehaviorTree_TreeBuilder_operator_index(contextBranchLink,repeatChildren);
    CombatBehaviorTree_CreateTree(tree,CombatBehaviorTree_TreeBuilder_GetNode(contextChildren));
    contextBranch.Release();
    repeatBranch.Release();
    attackSelectorBranch.Release();
    modeBranch.Release();
    fireSelectorBranch.Release();
    fireBranch.Release();
    suppressFireBranch.Release();
    burstSelectorBranch.Release();
    fireBurstBranch.Release();
    suppressBurstBranch.Release();
    chargeSelectorBranch.Release();
    fireChargeBranch.Release();
    suppressChargeBranch.Release();
    reloadSelectorBranch.Release();
    coveredReloadBranch.Release();
    reloadBranch.Release();
    idleBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeGun_Initialize

// @f4 0x1408938b0
namespace ns_CombatBehaviorRangedGun_lambda_39337aff_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorRangedGun_lambda_39337aff_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorRangedGun_lambda_39337aff_operator_call

// @f4 0x140893930
namespace ns_CombatBehaviorRangedGun_lambda_5a53ff34_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorRangedGun_lambda_5a53ff34_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorRangedGun_lambda_5a53ff34_operator_call

// @f4 0x1408939b0
namespace ns_CombatBehaviorRangedGun_lambda_ce27b37c_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_BSModelDB;  // the host singleton

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool CombatBehaviorRangedGun_lambda_ce27b37c_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorRangedGun_lambda_ce27b37c_operator_call

// @f4 0x140893a40
namespace ns_CombatBehaviorRangedGun_lambda_eee8c2da_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool CombatBehaviorRangedGun_lambda_eee8c2da_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatBehaviorRangedGun_lambda_eee8c2da_operator_call

// @f4 0x140893a60
namespace ns_CombatBehaviorRangedGun_lambda_eee8c2da_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool CombatBehaviorRangedGun_lambda_eee8c2da_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_CombatBehaviorRangedGun_lambda_eee8c2da_helper_func_cdecl

// @f4 0x140893ab0
namespace ns_CombatBehaviorRangedGun_lambda_e2768f58_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatBehaviorRangedGun_lambda_e2768f58_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatBehaviorRangedGun_lambda_e2768f58_operator_call

// @f4 0x140893b00
namespace ns_CombatBehaviorRangedGun_lambda_e2768f58_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorRangedGun_lambda_e2768f58_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatBehaviorRangedGun_lambda_e2768f58_helper_func_cdecl

// @f4 0x140893b60
namespace ns_CombatBehaviorRangedGun_lambda_c0dd3cba_operator_call {
// Control word of a model database entry. // src: PDB 1.10.155
struct ModelDBEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSModelDB;

extern "C" void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* aDatabase, ModelDBEntry* aEntry);

// Force-loads the model entry when its control word is in the pending state.
// src: PDB 1.10.155 (<lambda_c0dd3cba5e96b57344da00b4db58564a>::operator())
char CombatBehaviorRangedGun_lambda_c0dd3cba_operator_call(void* aHandle, ModelDBEntry** aEntryPtr)
{
    (void)aHandle;
    ModelDBEntry* entry = *aEntryPtr;
    unsigned __int64 databasePtr = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t state = entry->Ctrl & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB((void*)(databasePtr + 0x100), entry);
        (void)entry->Ctrl;
    }
    return 1;
}
}   // namespace ns_CombatBehaviorRangedGun_lambda_c0dd3cba_operator_call

// @f4 0x140893bb0
namespace ns_CombatBehaviorRangedGun_lambda_c0dd3cba_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorRangedGun_lambda_c0dd3cba_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatBehaviorRangedGun_lambda_c0dd3cba_helper_func_cdecl

// @f4 0x140893cf0
namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc1_float_Actor {
class StepTarget;

// src: reasoned name. A step: a follow-up to run, a function run on a resolved target, and the target's source.
struct ResolvedStep {
    void (*next)();                   // 00
    void (*run)(StepTarget* target);  // 08
    char source[8];                   // 10
};

StepTarget* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* source);  // resolves the target

// src: reasoned name (one instance of a template). Runs the function on the resolved target, then the follow-up.
void CombatBehaviorExpression_operator_cast_bool_bool_float_CombatBehaviorTree_CombatBehaviorAttacker(ResolvedStep* step)
{
    step->run(CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(step->source));
    step->next();
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_bool_bool_CombatBehaviorFunc1_float_Actor

// @f4 0x140893d70
namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_float_Actor_CombatBehaviorTree_CombatBehaviorAttacker {
class StepTarget;

// src: reasoned name. A step: a follow-up to run, a function run on a resolved target, and the target's source.
struct ResolvedStep {
    void (*next)();                   // 00
    void (*run)(StepTarget* target);  // 08
    char source[8];                   // 10
};

StepTarget* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* source);  // resolves the target

// src: reasoned name (one instance of a template). Runs the function on the resolved target, then the follow-up.
void CombatBehaviorFunc1_operator_cast_bool_bool_float_Actor_CombatBehaviorTree_CombatBehaviorAttacker(ResolvedStep* step)
{
    step->run(CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(step->source));
    step->next();
}
}   // namespace ns_CombatBehaviorFunc1_operator_cast_bool_bool_float_Actor_CombatBehaviorTree_CombatBehaviorAttacker

// @f4 0x140893fb0
namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorContextGun {
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextGun(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorContextGun(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextGun(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorContextGun

// @f4 0x140893fd0
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextGun {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextGun;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_2(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextGun(void* result, const char* name, void** value, Owner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextGun;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_operator_assign_2(&owner->field_08, BSFixedString_ctor_char(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf_char_uint64(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorContextGun

// @f4 0x1408940c0
namespace ns_CombatBehaviorStack_Allocate_IndexChildSelector {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_IndexChildSelector(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_IndexChildSelector

// @f4 0x140894110
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorLoopFallbackSelector {
struct Elem8 { int32_t unk00; int32_t unk04; };

struct Iter {
    void* arr;
    uint32_t off;
    Iter(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter CombatBehaviorStack_Allocate_CombatBehaviorLoopFallbackSelector();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter Arr::CombatBehaviorStack_Allocate_CombatBehaviorLoopFallbackSelector() {
    uint32_t newSize = sizeBytes + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = sizeBytes;
    Iter it(this, oldSize);
    sizeBytes = newSize;
    Elem8* p = reinterpret_cast<Elem8*>(data + oldSize);
    if (p) {
        p->unk04 = -1;
    }
    return it;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorLoopFallbackSelector

// @f4 0x140894210
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextGun_CombatInventoryItem {
struct StackBuffer;

// A position in a byte stack: the buffer and the offset of the item.
struct StackRef {
    StackBuffer* buffer;
    uint32_t offset;

    StackRef(StackBuffer* b, uint32_t o) : buffer(b), offset(o) {}
};

// A growable byte stack.
struct StackBuffer {
    uint8_t* data;       // 0x00
    uint32_t capacity;   // 0x08
    uint32_t size;       // 0x0C

    void CombatBehaviorStack_CheckBuffer(uint32_t required);
    StackRef CombatBehaviorStack_Allocate_CombatBehaviorContextGun(void** (*const& getter)(void*));
};

// A saved frame position.
struct FrameEntry {
    StackBuffer* buffer;
    uint32_t offset;
};

// Byte stack plus the offsets of its frames (inline storage while bit 31 of capacity is set).
struct FrameStack {
    StackBuffer bytes;        // 0x00
    uint32_t frameCapacity;   // 0x10
    uint32_t pad14;
    union {
        FrameEntry* heapFrames;
        FrameEntry localFrames[1];
    };

    FrameEntry* GetFrames() { return (frameCapacity & 0x80000000) ? localFrames : heapFrames; }
};

// The current frame: its stack and index.
struct FrameRef {
    FrameStack* stack;
    uint32_t index;

    void* Get() { return stack->bytes.data + stack->GetFrames()[index].offset; }
};

struct ThreadContext {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    FrameRef frame;   // 0x128
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

struct SingletonArray {
    void* data;
    uint32_t capacity;
    uint32_t pad0C;
    uint32_t size;
    uint32_t pad14;
    uint32_t extraSize;   // 0x18
};
SingletonArray* GetSingletonArray();

void CombatBehaviorContextGun_ctor_CombatInventoryItem(void* memory, void* source);

inline uint32_t AlignUp4(uint32_t value) { return (value + 3) & ~3u; }

// Pushes a node record (0x40 bytes plus the shared extra data) built from the current frame.
StackRef StackBuffer::CombatBehaviorStack_Allocate_CombatBehaviorContextGun(void** (*const& getter)(void*))
{
    uint32_t required = AlignUp4(AlignUp4(GetSingletonArray()->extraSize) + 0x40) + size;
    CombatBehaviorStack_CheckBuffer(required);
    uint32_t start = size;
    size = required;
    StackRef result(this, start);
    void* memory = data + start;
    if (memory) {
        ThreadContext* context = CombatBehaviorController_pCurrentThread;
        FrameRef frame = context->frame;
        CombatBehaviorContextGun_ctor_CombatInventoryItem(memory, *getter(frame.Get()));
    }
    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextGun_CombatInventoryItem

// @f4 0x1408942d0
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGunBurstFire {
// An append-only byte buffer.
struct Buffer {
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t size;      // 0x0C
};

// A position inside a buffer: the buffer and a byte offset.
struct Cursor {
    Buffer* buffer;   // 0x00
    uint32_t offset;  // 0x08
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t newSize);

Cursor* CombatBehaviorStack_Allocate_CombatBehaviorGunBurstFire(Buffer* __restrict buffer, Cursor* __restrict result)
{
    uint32_t newSize = buffer->size + 24;

    CombatBehaviorStack_CheckBuffer(buffer, newSize);

    uint32_t offset = buffer->size;
    result->buffer = buffer;
    result->offset = offset;
    buffer->size = newSize;

    float* values = (float*)(buffer->data + offset);
    if (values) {
        values[0] = -3.402823466e+38f;
        values[1] = -3.402823466e+38f;
        values[2] = -3.402823466e+38f;
        values[3] = -3.402823466e+38f;
        values[4] = -3.402823466e+38f;
        values[5] = -3.402823466e+38f;
    }

    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGunBurstFire

// @f4 0x140894350
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGunFire {
// CombatBehaviorStack_Allocate_CombatBehaviorGunFire: appends a new 8-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (two floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX) {}

    float unknown00;
    float unknown04;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_CombatBehaviorGunFire();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_CombatBehaviorGunFire()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGunFire

// @f4 0x1408943b0
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGunFireCharge {
// CombatBehaviorStack_Allocate_CombatBehaviorGunFireCharge: appends a new 16-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (four floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX), unknown08(-FLT_MAX), unknown0c(-FLT_MAX) {}

    float unknown00;
    float unknown04;
    float unknown08;
    float unknown0c;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_CombatBehaviorGunFireCharge();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_CombatBehaviorGunFireCharge()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGunFireCharge

// @f4 0x140894470
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGunReloadBehindCover {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorEventSink_ctor_CombatBehaviorGunReload(uint64_t);

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorGunReloadBehindCover(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (value1 + 0x20));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (value1 + 0x20);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value3;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value3) + value7) == 0) {
        return arg2;
    }
    CombatBehaviorEventSink_ctor_CombatBehaviorGunReload((static_cast<uint64_t>(value3) + value7) + 0x1);
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value3) + value7) + 0x8) = 0;
    const float value10 = NiPoint3_ZERO;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value3) + value7) + 0x10) = value10;
    const float value12 = NiPoint3_ZERO_y;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value3) + value7) + 0x14) = value12;
    const float value14 = NiPoint3_ZERO_z;
    *reinterpret_cast<float*>((static_cast<uint64_t>(value3) + value7) + 0x18) = value14;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGunReloadBehindCover

// @f4 0x1408944f0
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGunSuppressiveBurstFire {
// An append-only byte buffer.
struct Buffer {
    uint8_t* data;      // 0x00
    uint32_t capacity;  // 0x08
    uint32_t size;      // 0x0C
};

// A position inside a buffer: the buffer and a byte offset.
struct Cursor {
    Buffer* buffer;   // 0x00
    uint32_t offset;  // 0x08
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t newSize);

Cursor* CombatBehaviorStack_Allocate_CombatBehaviorGunSuppressiveBurstFire(Buffer* __restrict buffer, Cursor* __restrict result)
{
    uint32_t newSize = buffer->size + 24;

    CombatBehaviorStack_CheckBuffer(buffer, newSize);

    uint32_t offset = buffer->size;
    result->buffer = buffer;
    result->offset = offset;
    buffer->size = newSize;

    float* values = (float*)(buffer->data + offset);
    if (values) {
        values[0] = -3.402823466e+38f;
        values[1] = -3.402823466e+38f;
        values[2] = -3.402823466e+38f;
        values[3] = -3.402823466e+38f;
        values[4] = -3.402823466e+38f;
        values[5] = -3.402823466e+38f;
    }

    return result;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGunSuppressiveBurstFire

// @f4 0x140894570
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGunSuppressiveFire {
// CombatBehaviorStack_Allocate_CombatBehaviorGunSuppressiveFire: appends a new 8-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (two floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX) {}

    float unknown00;
    float unknown04;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_CombatBehaviorGunSuppressiveFire();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_CombatBehaviorGunSuppressiveFire()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGunSuppressiveFire

// @f4 0x1408945d0
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGunSuppressiveFireCharge {
// CombatBehaviorStack_Allocate_CombatBehaviorGunSuppressiveFireCharge: appends a new 16-byte record to a byte buffer: makes room for it (CombatBehaviorStack_CheckBuffer), builds it in place
// (four floats at the lowest finite value) and returns a handle of the buffer and the record's offset. The buffer, the record and the handle are private stand-ins in own words; the record's fields are named by
// their offsets.

struct Record
{
    Record() : unknown00(-FLT_MAX), unknown04(-FLT_MAX), unknown08(-FLT_MAX), unknown0c(-FLT_MAX) {}

    float unknown00;
    float unknown04;
    float unknown08;
    float unknown0c;
};

struct ByteBuffer;

struct RecordHandle
{
    ByteBuffer* buffer;
    uint32_t offset;
};

struct ByteBuffer
{
    RecordHandle CombatBehaviorStack_Allocate_CombatBehaviorGunSuppressiveFireCharge();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);   // makes room for the given size

    uint8_t* data;
    uint32_t unknown008;
    uint32_t size;
};

RecordHandle ByteBuffer::CombatBehaviorStack_Allocate_CombatBehaviorGunSuppressiveFireCharge()
{
    uint32_t newSize = size + sizeof(Record);
    CombatBehaviorStack_CheckBuffer(newSize);
    RecordHandle handle = { this, size };
    size = newSize;
    new (data + handle.offset) Record;
    return handle;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorGunSuppressiveFireCharge

// @f4 0x1408946e0
namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextGun {
// Heap that node allocations come from, and its initialisation flag.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextGun;

void MemoryManager_UpdateInitState(void* heap, int* guard);
void* MemoryManager_Allocate(void* heap, uint32_t size, uint32_t alignment, bool clear);
void CombatBehaviorTreeNode_ctor(void* node);

// Node with a vtable, a 64-bit value and a flag byte, 0x38 bytes.
struct TreeNode {
    void* vtable;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    uint64_t value;
    bool flag;
};

static inline void* AllocateFromHeap(uint32_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Allocates a node, constructs its base, and stores the flag and a copy of the source value.
TreeNode* CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextGun(const uint64_t* source, bool flag)
{
    TreeNode* node = static_cast<TreeNode*>(AllocateFromHeap(0x38));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextGun;
        node->value = *source;
        node->flag = flag;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateConditionalNode_CombatBehaviorContextGun

// @f4 0x140894770
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextGun {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextGun;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateContext_CombatBehaviorContextGun(uint64_t* source)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextGun;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextGun

// @f4 0x140894830
namespace ns_CombatBehaviorTree_CreateObject_IndexChildSelector {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

// src: RTTI
class IndexChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorChildSelector;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector> >::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_IndexChildSelector

// @f4 0x1408948a0
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorLoopFallbackSelector {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

// src: RTTI
class NextChildSelector;
// src: RTTI
template <class Selector>
class CombatBehaviorLoopFallbackSelector;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorLoopFallbackSelector<NextChildSelector> >::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorLoopFallbackSelector

// @f4 0x140894910
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunBurstFire {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGunBurstFire;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunBurstFire>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunBurstFire

// @f4 0x140894980
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunFire {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGunFire;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunFire>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunFire

// @f4 0x1408949f0
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunFireCharge {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGunFireCharge;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunFireCharge>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunFireCharge

// @f4 0x140894a60
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunReload {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGunReload;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunReload>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunReload

// @f4 0x140894ad0
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunReloadBehindCover {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGunReloadBehindCover;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunReloadBehindCover>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunReloadBehindCover

// @f4 0x140894b40
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunSuppressiveBurstFire {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGunSuppressiveBurstFire;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveBurstFire>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunSuppressiveBurstFire

// @f4 0x140894bb0
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunSuppressiveFire {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGunSuppressiveFire;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFire>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunSuppressiveFire

// @f4 0x140894c20
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunSuppressiveFireCharge {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorGunSuppressiveFireCharge;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorGunSuppressiveFireCharge>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorGunSuppressiveFireCharge

// @f4 0x140894cb0
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextGun {
struct Info
{
    uint8_t unk00[0x18];
    uint32_t size;
};

struct Buffer
{
    uint8_t* data;
    uint32_t unk08;
    uint32_t remaining;
};

Info* BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(Buffer* buffer);
void CombatBehaviorContextGun_dtor(uint8_t* where);

void CombatBehaviorStack_Deallocate_CombatBehaviorContextGun(Buffer* buffer)
{
    Info* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(buffer);
    uint32_t aligned = (info->size + 3) & 0xfffffffc;
    uint32_t reserved = aligned + 0x40;
    CombatBehaviorContextGun_dtor(buffer->data + (buffer->remaining - reserved));
    buffer->remaining -= (reserved + 3) & 0xfffffffc;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextGun

// @f4 0x140894d20
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorGunReload {
// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

void CombatBehaviorGunReload_scalar_deleting_dtor(void* entry, uint32_t unk);  // destroys one 0x4-byte entry

// src: reasoned name (one instance of a template). Destroys the top 0x4-byte entry and pops it.
void CombatBehaviorStack_Deallocate_CombatBehaviorGunReload(EntryByteStackTop* stack)
{
    CombatBehaviorGunReload_scalar_deleting_dtor(stack->data + (stack->top - 0x4), 0);
    stack->top -= 0x4;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorGunReload

// @f4 0x140894d50
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorGunReloadBehindCover {
// src: reasoned name. A 0x20-byte element of a byte stack; 0x140895f80 destroys one.
struct StackElement {
    char bytes[0x20];

    void CombatBehaviorGunReloadBehindCover_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x20-byte element and pops it.
void CombatBehaviorStack_Deallocate_CombatBehaviorGunReloadBehindCover(ByteStack* stack)
{
    reinterpret_cast<StackElement*>(stack->block + (stack->used - 0x20))->CombatBehaviorGunReloadBehindCover_dtor();
    stack->used -= 0x20;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorGunReloadBehindCover

// @f4 0x140894f50
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextGun {
// src: reasoned name. The record whose size field (+0x18) is used.
struct SizedInfoF50 {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfoF50* BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(void* object);  // the info for the object

// src: reasoned name. The 4-byte aligned size plus a 0x40-byte header.
uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextGun(void* object)
{
    return ((BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(object)->size + 3) & ~3u) + 0x40;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextGun

// @f4 0x140894f70
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextGun {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(SizedSource* source);  // the description of the source

// src: reasoned name. Returns the source's size rounded up to a multiple of 4, plus a 0x40-byte header.
uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextGun(SizedSource* source)
{
    return ((BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(source)->size + 3) & ~3u) + 0x40;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextGun

// @f4 0x140895090
namespace ns_CombatObjectT_Load_CombatObject_CombatProjectileAimController {
class ResultSource;
class ResultValue;

ResultValue* CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(ResultSource* source);  // computes the value

// src: reasoned name (one instance of an out-parameter getter template). Stores the computed value into *out.
void CombatObjectT_Load_CombatObject_CombatProjectileAimController(ResultSource* source, ResultValue** out)
{
    *out = CombatObjectT_Load_CombatObject_CombatObjectSaveLoadManager(source);
}
}   // namespace ns_CombatObjectT_Load_CombatObject_CombatProjectileAimController

// @f4 0x1408950e0
namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorContextGun(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextGun_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextGun(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_ctor

// @f4 0x140895100
namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorGunReload {
struct Target;

struct Manager {
    char field_000[0x68];
    Target* target;
};

struct Context {
    char field_000[0x158];
    Manager* manager;
};

struct Request {
    void* field_00;
    void* field_08;
    void* callback;
};

extern __declspec(thread) Context* CombatBehaviorController_pCurrentThread;
extern int CombatEventT_CombatAnimationEvent_uiEventID;

void CombatPtr_ctor_CombatBehaviorThread(Request* request, Context* context, char* item);
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorGunReload();
void CombatEventSource_Register(Target* target, int id, Request* request);

// Builds a request for an item and its context and hands it to the context's target.
char* CombatBehaviorEventSink_ctor_CombatBehaviorGunReload(char* object)
{
    Context* context = CombatBehaviorController_pCurrentThread;
    Request request;
    CombatPtr_ctor_CombatBehaviorThread(&request, context, object ? object - 1 : 0);
    request.callback = CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorGunReload;
    CombatEventSource_Register(context->manager->target, CombatEventT_CombatAnimationEvent_uiEventID, &request);
    return object;
}
}   // namespace ns_CombatBehaviorEventSink_ctor_CombatBehaviorGunReload

// @f4 0x140895210
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextGun {
void CombatStaticBlackboard_ctor_CombatBehaviorContextGun(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextGun(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorContextGun(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorContextGun

// @f4 0x140895230
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc1_float_Actor {
extern void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor[];  // the vtable of CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@@@@@@@@@) (src: RTTI)

// src: reasoned name. The 3 words copied into the object.
struct CopiedWords3 {
    void* words[3];
};

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@@@@@@@@@)), seen as its vtable, the copied words and the flag.
struct CombatBehaviorTreeConditionalNodeView {
    void** vtable;  // 00
    char unk08[0x20];
    void* copied0;  // 28
    void* copied1;  // 30
    void* copied2;  // 38
    bool flag;  // 40
};

void CombatBehaviorTreeNode_ctor(CombatBehaviorTreeConditionalNodeView* object);  // the base part's constructor

// src: RTTI (CombatBehaviorTreeConditionalNode<...> (decorated .?AV?$CombatBehaviorTreeConditionalNode@V?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6A_NM@ZV?$CombatBehaviorExpression@V?$CombatBehaviorFunc1@P6AMPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@@@@@@@@@)'s constructor, written out as a free function). Builds the base part, sets the vtable,
// copies the 3 words and stores the flag; returns the object.
CombatBehaviorTreeConditionalNodeView* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorTree_CombatBehaviorAttacker(CombatBehaviorTreeConditionalNodeView* object, const CopiedWords3* words, bool flag)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorFunc1_bool_float_Actor;
    object->copied0 = words->words[0];
    object->copied1 = words->words[1];
    object->copied2 = words->words[2];
    object->flag = flag;
    return object;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorFunc1_float_Actor

// @f4 0x140895290
namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextGun {
extern "C" void CombatBehaviorTreeNode_ctor(void* self);
extern "C" void* CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextGun;

struct CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextGun_Struct
{
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

extern "C" CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextGun_Struct* CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextGun(CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextGun_Struct* self, void** src, uint8_t flag)
{
    CombatBehaviorTreeNode_ctor(self);
    self->vtable = &CombatBehaviorTreeConditionalNode_vftable_CombatBehaviorContextGun;
    self->unk28 = *reinterpret_cast<uint64_t*>(src);
    self->unk30 = flag;
    return self;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_ctor_CombatBehaviorContextGun

// @f4 0x1408952e0
namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextGun {
extern void* CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextGun[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextGun(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextGun;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextGun

// @f4 0x140895320
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_ctor {
extern char CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_vftable;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_ctor

// @f4 0x140895350
namespace ns_CombatBehaviorTreeNodeObject_ctor_IndexChildSelector {
extern char CombatBehaviorTreeNodeObject_vftable_IndexChildSelector;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_IndexChildSelector(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_vftable_IndexChildSelector;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_ctor_IndexChildSelector

// @f4 0x140895380
namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorLoopFallbackSelector {
extern char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorLoopFallbackSelector;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_ctor_CombatBehaviorLoopFallbackSelector(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorLoopFallbackSelector;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_ctor_CombatBehaviorLoopFallbackSelector

// @f4 0x1408953b0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_vftable;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_ctor

// @f4 0x1408953e0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunFire_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorGunFire_vftable;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorGunFire_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorGunFire_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunFire_ctor

// @f4 0x140895410
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunFireCharge_ctor {
struct CombatBehaviorNode {
    const void* const* dispatch;
};

extern "C" {
    extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorGunFireCharge_vftable[];
    void CombatBehaviorTreeNode_ctor(CombatBehaviorNode*);
}

CombatBehaviorNode* CombatBehaviorTreeNodeObject_CombatBehaviorGunFireCharge_ctor(CombatBehaviorNode* node)
{
    CombatBehaviorTreeNode_ctor(node);
    node->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorGunFireCharge_vftable;
    return node;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunFireCharge_ctor

// @f4 0x140895440
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunReload_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorGunReload_vftable;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorGunReload_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorGunReload_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunReload_ctor

// @f4 0x140895470
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunReloadBehindCover_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorGunReloadBehindCover_vftable;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorGunReloadBehindCover_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorGunReloadBehindCover_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunReloadBehindCover_ctor

// @f4 0x1408954a0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveBurstFire_ctor {
extern char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorGunSuppressiveBurstFire;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveBurstFire_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorGunSuppressiveBurstFire;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveBurstFire_ctor

// @f4 0x1408954d0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveFire_ctor {
extern char CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveFire_vftable;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveFire_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveFire_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveFire_ctor

// @f4 0x140895500
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveFireCharge_ctor {
extern char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorGunSuppressiveFireCharge;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveFireCharge_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorGunSuppressiveFireCharge;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveFireCharge_ctor

// @f4 0x140895530
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_IndexChildSelector {
extern char CombatBehaviorTreeNodeObjectBase_vftable_IndexChildSelector;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_IndexChildSelector(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_vftable_IndexChildSelector;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_IndexChildSelector

// @f4 0x140895560
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorLoopFallbackSelector {
extern char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorLoopFallbackSelector;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorLoopFallbackSelector(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorLoopFallbackSelector;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorLoopFallbackSelector

// @f4 0x140895590
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_vftable;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_ctor

// @f4 0x1408955c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_vftable;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_ctor

// @f4 0x1408955f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_vftable;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_ctor

// @f4 0x140895620
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_ctor {
extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_vftable;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_vftable;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_ctor

// @f4 0x140895650
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReloadBehindCover_ctor {
extern char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorGunReloadBehindCover;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReloadBehindCover_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorGunReloadBehindCover;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReloadBehindCover_ctor

// @f4 0x140895680
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorGunSuppressiveBurstFire {
extern char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorGunSuppressiveBurstFire;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorGunSuppressiveBurstFire(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorGunSuppressiveBurstFire;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorGunSuppressiveBurstFire

// @f4 0x1408956b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunSuppressiveFire_ctor {
extern char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorGunSuppressiveFire;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunSuppressiveFire_ctor(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorGunSuppressiveFire;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunSuppressiveFire_ctor

// @f4 0x1408956e0
namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorGunSuppressiveFireCharge {
extern char CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorGunSuppressiveFireCharge;

struct VtableObject {
    void* vtable;
};

void CombatBehaviorTreeNode_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorGunSuppressiveFireCharge(VtableObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeNodeObjectBase_vftable_CombatBehaviorGunSuppressiveFireCharge;
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_ctor_CombatBehaviorGunSuppressiveFireCharge

// @f4 0x140895710
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextGun {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct LocalCombatBehaviorTreeValueNodeT {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextGun[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorContextGun@@P81@EBA?AW4ATTACK_TYPE@1@XZ@@@@@@6B@
LocalCombatBehaviorTreeValueNodeT* ConstructCombatBehaviorTreeValueNodeT(LocalCombatBehaviorTreeValueNodeT* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_CombatBehaviorContextGun;
    object->expression = expression;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorContextGun

// @f4 0x140895760
namespace ns_CombatDelegate_void_cdecl_CombatAnimationEvent_ctor {
extern "C" {
    void CombatPtr_ctor_CombatBehaviorThread(void* param1);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_1;
    void* unk_field_2;
};

TargetObject* CombatDelegate_void_cdecl_CombatAnimationEvent_ctor(TargetObject* self, void* unk_arg1, void* unk_arg2, void* unk_arg3) {
    void* arg_r9 = unk_arg3;

    CombatPtr_ctor_CombatBehaviorThread(self);

    self->unk_field_2 = arg_r9;

    return self;
}
}   // namespace ns_CombatDelegate_void_cdecl_CombatAnimationEvent_ctor

// @f4 0x1408957e0
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextGun {
// src: reasoned name. One field of a data layout: it constructs its part of the block (virtual slot 3).
class LayoutField {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Construct(void* part);  // 03 (reasoned name)

    char unk08[8];
    uint32_t offset;  // 10
};

// src: reasoned name. A data layout: its fields and the size of the block they describe.
struct DataLayout {
    LayoutField** fields;  // 00
    uint32_t capacity;     // 08
    char unk0C[4];
    uint32_t count;        // 10
    char unk14[4];
    uint32_t size;         // 18
};

// src: reasoned name. An object whose data block at +0x40 is described by a layout.
struct LayoutData40 {
    char unk00[0x40];
    char block[1];  // 40
};

DataLayout* BSTSingletonImplicit_QInstance_CombatBehaviorContextGun();  // the layout of the block

// src: reasoned name (one instance of a template). Clears the block and lets every field of the layout construct
// its part; returns the object.
LayoutData40* CombatStaticBlackboard_ctor_CombatBehaviorContextGun(LayoutData40* object)
{
    DataLayout* layout = BSTSingletonImplicit_QInstance_CombatBehaviorContextGun();
    if (layout->count) {
        memset(object->block, 0, layout->size);
        for (uint32_t i = 0; i < layout->count; ++i) {
            LayoutField* field = layout->fields[i];
            field->Construct(reinterpret_cast<char*>(object) + field->offset);
        }
    }
    return object;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorContextGun

// @f4 0x140895860
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextGun {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextGun(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorContextGun

// @f4 0x140895910
namespace ns_CombatBehaviorGunReload_ctor {
void CombatBehaviorEventSink_ctor_CombatBehaviorGunReload(char* part);  // sets up the part

// src: reasoned name (a constructor, written out). Sets up the part at +1 and returns the object.
char* CombatBehaviorGunReload_ctor(char* object)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorGunReload(object + 1);
    return object;
}
}   // namespace ns_CombatBehaviorGunReload_ctor

// @f4 0x140895930
namespace ns_CombatBehaviorGunReloadBehindCover_ctor {
extern "C" {
    void CombatBehaviorEventSink_ctor_CombatBehaviorGunReload(char* base);
    extern float NiPoint3_ZERO;
    extern float NiPoint3_ZERO_y;
    extern float NiPoint3_ZERO_z;
}

struct Obj {
    char unk00;
    char unk01;
    __int64 unk08;
    float f10;
    float f14;
    float f18;
};

// CombatBehaviorGunReloadBehindCover_ctor: constructs an object with a tagged virtual-base pointer.
Obj* CombatBehaviorGunReloadBehindCover_ctor(Obj* self)
{
    CombatBehaviorEventSink_ctor_CombatBehaviorGunReload(reinterpret_cast<char*>(self) + 1);
    self->unk08 = 0;
    self->f10 = NiPoint3_ZERO;
    self->f14 = NiPoint3_ZERO_y;
    self->f18 = NiPoint3_ZERO_z;
    return self;
}
}   // namespace ns_CombatBehaviorGunReloadBehindCover_ctor

// @f4 0x1408959f0
namespace ns_CombatBehaviorTreeGun_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeGun {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeGun (src: RTTI)
extern const void* const CombatBehaviorTreeGun_vftable[];
// tree name "Gun"
extern const char str_Gun[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Gun": constructor of CombatBehaviorTreeGun
CombatBehaviorTreeGun* ConstructCombatBehaviorTreeGun(CombatBehaviorTreeGun* tree)
{
    CombatBehaviorTree_ctor(tree, str_Gun);
    tree->vtable = CombatBehaviorTreeGun_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeGun_ctor

// @f4 0x140895ae0
namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_dtor {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(void* object);

void CombatBehaviorContext_CombatBehaviorContextGun_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_dtor

// @f4 0x140895b40
namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorGunReload {
// The thread-local pointer at offset 0x8f0 holds the per-thread context used here.
extern __declspec(thread) void* CombatBehaviorController_pCurrentThread;
extern uint32_t CombatEventT_CombatAnimationEvent_uiEventID;

uint64_t CombatPtr_ctor_CombatBehaviorThread(void* out, void* context, uint64_t index);
uint64_t CombatEventSource_Unregister(void* object, uint32_t mode, uint64_t value);

struct LocalResult {
    uint64_t first;
    uint64_t second;
};

void CombatBehaviorEventSink_dtor_CombatBehaviorGunReload(uint64_t count) {
    void* context = CombatBehaviorController_pCurrentThread;
    uint64_t index = count ? count - 1 : 0;
    void* holder = *reinterpret_cast<void**>(reinterpret_cast<char*>(context) + 0x158);
    void* object = *reinterpret_cast<void**>(reinterpret_cast<char*>(holder) + 0x68);
    LocalResult local;
    uint64_t value = CombatPtr_ctor_CombatBehaviorThread(&local, context, index);
    CombatEventSource_Unregister(object, CombatEventT_CombatAnimationEvent_uiEventID, value);
}
}   // namespace ns_CombatBehaviorEventSink_dtor_CombatBehaviorGunReload

// @f4 0x140895ba0
namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextGun {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(void* object);

void CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextGun(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorStaticBlackboard_dtor_CombatBehaviorContextGun

// @f4 0x140895dc0
namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextGun {
// Array of pointers: the heap block and the element count, in the order the engine lays them out.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// An object called through a virtual slot with its address inside the owner.
struct ChildLink {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4(void* target) = 0;

    uint64_t field_8;
    uint32_t offset;
};

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(void* object);

void CombatStaticBlackboard_dtor_CombatBehaviorContextGun(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatStaticBlackboard_dtor_CombatBehaviorContextGun

// @f4 0x140895e20
namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextGun {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextGun(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_CombatStaticBlackboardMemberArray_dtor_CombatBehaviorContextGun

// @f4 0x140895e80
namespace ns_CombatBehaviorContextGun_dtor {
// addr: 0x140895e80
// src: PC_PDB_2019 0x140895e80
// src: public symbol name, PC_PDB_2019 0x140895e80
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
    void DecRefCount()
    {
        long n = _InterlockedDecrement(&m_uiRefCount);
        if (n == 0)
            DeleteThis();
    }
};

class CombatObject
{
public:
    virtual ~CombatObject();
    volatile long iRefCount;
};

struct BlackboardMember
{
    struct VTable
    {
        void* slots[4];
        void (*Destroy)(BlackboardMember* self, void* apData); // +0x20
    };
    VTable* vtbl;
    char pad08[8];
    unsigned int uiOffset; // +0x10
};

struct SingletonArray
{
    BlackboardMember** pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
};

struct LocalSingletonArray;
LocalSingletonArray* GetSingletonArray() throw();

class CombatBehaviorContextGun
{
public:
    void CombatBehaviorContextGun_dtor() throw();
    char pad00[0x10];
    NiRefObject* spA;
    NiRefObject* spB;
    char pad20[0x10];
    CombatObject* spC;
    char pad38[8];
};

void CombatBehaviorContextGun::CombatBehaviorContextGun_dtor() throw()
{
    CombatObject* c = spC;
    if (c && _InterlockedDecrement(&c->iRefCount) == 0)
        delete c;
    NiRefObject* b = spB;
    if (b)
        b->DecRefCount();
    NiRefObject* a = spA;
    if (a)
        a->DecRefCount();
    SingletonArray* pArray = reinterpret_cast<SingletonArray*>(GetSingletonArray());
    if (pArray->uiSize)
    {
        for (unsigned int i = 0; i < pArray->uiSize; ++i)
        {
            BlackboardMember* pMember = pArray->pData[i];
            pMember->vtbl->Destroy(pMember, (char*)this + pMember->uiOffset);
        }
    }
}
}   // namespace ns_CombatBehaviorContextGun_dtor

// @f4 0x140895f20
namespace ns_CombatBehaviorGunReload_dtor {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

class EventHandler;

// src: reasoned name. What the state object leads to: the event handler at +0x68.
struct ThreadStateOwner {
    char unk00[0x68];
    EventHandler* handler;  // 68
};

// src: reasoned name. The part of the state object holding the owner.
struct ThreadStateView158 {
    char unk000[0x158];
    ThreadStateOwner* owner;  // 158
};

// src: reasoned name. The part of the object before the one the caller holds (0x1 bytes).
struct EventObjectFront1 {
    char unk[0x1];
};

// src: reasoned name. The part of the object the caller holds.
struct EventObjectHeldPart {
    char unk;

    EventObjectHeldPart* Part()
    {
        return this;
    }
};

// src: reasoned name. The object the event is about, reached from the part the caller holds.
struct HeldEventObject1 : public EventObjectFront1, public EventObjectHeldPart {
};

// src: reasoned name. A handle to the object, built for the event.
struct EventObjectHandle {
    void* value;  // 00
    void* unk08;  // 08
};

EventObjectHandle* CombatPtr_ctor_CombatBehaviorThread(EventObjectHandle* handle, ThreadState* state, void* object);  // makes the handle
void CombatEventSource_Unregister(EventHandler* handler, uint32_t event, EventObjectHandle* handle);  // sends the event

extern uint32_t CombatEventT_CombatAnimationEvent_uiEventID;  // the event's id

// src: reasoned name (one instance of a template). Makes a handle to the whole object with the running thread's state
// and sends the event to that state's event handler.
void CombatBehaviorGunReload_dtor(HeldEventObject1* whole)
{
    EventObjectHeldPart* part = whole->Part();
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    HeldEventObject1* object = static_cast<HeldEventObject1*>(part);
    EventHandler* handler = reinterpret_cast<ThreadStateView158*>(state)->owner->handler;
    EventObjectHandle handle;
    CombatEventSource_Unregister(handler, CombatEventT_CombatAnimationEvent_uiEventID, CombatPtr_ctor_CombatBehaviorThread(&handle, state, object));
}
}   // namespace ns_CombatBehaviorGunReload_dtor

// @f4 0x140895f80
namespace ns_CombatBehaviorGunReloadBehindCover_dtor {
extern "C" unsigned CombatEventT_CombatAnimationEvent_uiEventID;

// src: PDB 1.10.155 (CombatPath refcounted object)
struct CombatPath;

struct CombatPathVTable
{
    char pad0[8];
    void (__fastcall* DeleteThis)(CombatPath* self);
};

struct CombatPath
{
    CombatPathVTable* vftable;
    volatile long m_uiRefCount;
    char pad10[0xF0];
};

// src: PDB 1.10.155 (CombatBehaviorGunReloadBehindCover)
struct CombatBehaviorGunReload
{
    char pad0;
};

struct CombatBehaviorGunReloadBehindCover : CombatBehaviorGunReload
{
    char pad1[7];
    CombatPath* spPath;
};

// src: PDB 1.10.155 (CombatBehaviorThread)
struct CombatBehaviorController
{
    char pad0[0x68];
    void* pCombatController;
};

struct CombatBehaviorThread
{
    char pad0[0x158];
    CombatBehaviorController* pController;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

extern "C" void* __fastcall CombatPtr_ctor_CombatBehaviorThread(void* result, CombatBehaviorThread* thread, CombatBehaviorGunReload* node);
extern "C" void __fastcall CombatEventSource_Unregister(void* controller, unsigned eventID, void* combatPtr);

// CombatBehaviorGunReloadBehindCover::~CombatBehaviorGunReloadBehindCover  // src: PDB 1.10.155
void __fastcall CombatBehaviorGunReloadBehindCover_dtor(CombatBehaviorGunReloadBehindCover* thisptr)
{
    CombatPath* path = thisptr->spPath;
    if (path != nullptr && _InterlockedDecrement(&path->m_uiRefCount) == 0)
        path->vftable->DeleteThis(path);

    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;

    CombatBehaviorGunReload* afterBase = (CombatBehaviorGunReload*)thisptr + 1;
    CombatBehaviorGunReload* node;
    if (afterBase != nullptr)
        node = afterBase - 1;
    else
        node = nullptr;

    void* controller = thread->pController->pCombatController;

    struct CombatPtr
    {
        void* pObject;
        void* pOwner;
    } combatPtrStorage;
    void* combatPtr = CombatPtr_ctor_CombatBehaviorThread(&combatPtrStorage, thread, node);

    CombatEventSource_Unregister(controller, CombatEventT_CombatAnimationEvent_uiEventID, combatPtr);
}
}   // namespace ns_CombatBehaviorGunReloadBehindCover_dtor

// @f4 0x140896140
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc1_bool_float_Actor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc1_float_Actor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorFunc1_bool_float_Actor

// @f4 0x1408961a0
namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextGun {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextGun(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeConditionalNode_scalar_deleting_dtor_CombatBehaviorContextGun

// @f4 0x140896200
namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorContextGun {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorContextGun(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorContextGun

// @f4 0x140896260
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextGun {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextGun(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextGun

// @f4 0x1408962c0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_IndexChildSelector {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_IndexChildSelector(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_IndexChildSelector

// @f4 0x140896320
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorLoopFallbackSelector {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorLoopFallbackSelector(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorLoopFallbackSelector

// @f4 0x140896380
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunBurstFire {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunBurstFire(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunBurstFire

// @f4 0x1408963e0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunFire_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_CombatBehaviorGunFire_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunFire_scalar_deleting_dtor

// @f4 0x140896440
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunFireCharge {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunFireCharge(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunFireCharge

// @f4 0x1408964a0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunReload {
struct MemoryManager;
class CombatBehaviorGunReload;
template <class Behavior> class CombatBehaviorTreeNodeObject;
typedef CombatBehaviorTreeNodeObject<CombatBehaviorGunReload> ReloadNode;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void CombatBehaviorTreeNode_dtor(ReloadNode* node);

ReloadNode* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunReload(ReloadNode* node, uint32_t deleteFlags)
{
    CombatBehaviorTreeNode_dtor(node);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
    return node;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunReload

// @f4 0x140896500
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunReloadBehindCover {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunReloadBehindCover(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunReloadBehindCover

// @f4 0x140896560
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunSuppressiveBurstFire {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunSuppressiveBurstFire(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunSuppressiveBurstFire

// @f4 0x1408965c0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunSuppressiveFire {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunSuppressiveFire(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunSuppressiveFire

// @f4 0x140896620
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunSuppressiveFireCharge {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunSuppressiveFireCharge(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorGunSuppressiveFireCharge

// @f4 0x140896680
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_IndexChildSelector {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_IndexChildSelector(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_IndexChildSelector

// @f4 0x1408966e0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorLoopFallbackSelector {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorLoopFallbackSelector(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorLoopFallbackSelector

// @f4 0x140896740
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunBurstFire {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunBurstFire(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunBurstFire

// @f4 0x1408967a0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunFire {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunFire(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunFire

// @f4 0x140896800
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunFireCharge {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunFireCharge(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunFireCharge

// @f4 0x140896860
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunReload {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunReload(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunReload

// @f4 0x1408968c0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunReloadBehindCover {
struct CombatBehaviorTreeNode;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNode* node);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

CombatBehaviorTreeNode* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunReloadBehindCover(CombatBehaviorTreeNode* node, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(node);
    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, node, false);
    }
    return node;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunReloadBehindCover

// @f4 0x140896920
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunSuppressiveBurstFire {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunSuppressiveBurstFire(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunSuppressiveBurstFire

// @f4 0x140896980
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunSuppressiveFire {
struct MemoryManager;
struct SuppressiveFireNode;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);
void CombatBehaviorTreeNode_dtor(SuppressiveFireNode* node);

struct SuppressiveFireNode
{
    SuppressiveFireNode* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunSuppressiveFire(uint32_t deletionFlags);
};

SuppressiveFireNode* SuppressiveFireNode::CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunSuppressiveFire(uint32_t deletionFlags)
{
    CombatBehaviorTreeNode_dtor(this);
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunSuppressiveFire

// @f4 0x1408969e0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunSuppressiveFireCharge {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunSuppressiveFireCharge(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorGunSuppressiveFireCharge

// @f4 0x140896a40
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextGun {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextGun(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorContextGun

// @f4 0x140896aa0
namespace ns_CombatBehaviorContextGun_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextGun_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextGun_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextGun_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorContextGun_scalar_deleting_dtor

// @f4 0x140896b00
namespace ns_CombatBehaviorGunReload_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned int CombatEventT_CombatAnimationEvent_uiEventID;

class MemoryManager
{
public:
    friend class CombatBehaviorGunReload;
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

class CombatBehaviorThread;
struct GunReloadListener;

class CombatPtr
{
public:
    void* thread;
    void* behavior;
};

class CombatEventSource
{
protected:
    friend struct GunReloadListener;
    void Unregister(unsigned int event, const CombatPtr& listener);
};

struct CombatEventState
{
    unsigned char state[0x68];
    CombatEventSource* source;
};

class CombatBehaviorThread
{
public:
    unsigned char threadState[0x158];
    CombatEventState* events;
};

struct GunReloadContext {};
struct GunReloadListener
{
    ~GunReloadListener();
};

class CombatBehaviorGunReload : public GunReloadContext, public GunReloadListener
{
public:
    void* CombatBehaviorGunReload_scalar_deleting_dtor(unsigned int flags);
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
const CombatPtr& CombatPtr_ctor_CombatBehaviorThread(CombatPtr* listener, CombatBehaviorThread* thread, CombatBehaviorGunReload* behavior);

inline GunReloadListener::~GunReloadListener()
{
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    CombatBehaviorGunReload* behavior = static_cast<CombatBehaviorGunReload*>(this);
    CombatEventSource* source = thread->events->source;
    CombatPtr listener;
    const CombatPtr& listenerPtr = CombatPtr_ctor_CombatBehaviorThread(&listener, thread, behavior);
    source->Unregister(CombatEventT_CombatAnimationEvent_uiEventID, listenerPtr);
}

// src: PC_PDB_2019 0x140896b00 (scalar deleting destructor)
void* CombatBehaviorGunReload::CombatBehaviorGunReload_scalar_deleting_dtor(unsigned int flags)
{
    this->~CombatBehaviorGunReload();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(this, false);
    }
    return this;
}
}   // namespace ns_CombatBehaviorGunReload_scalar_deleting_dtor

// @f4 0x140896bb0
namespace ns_CombatBehaviorGunReloadBehindCover_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorGunReloadBehindCover_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorGunReloadBehindCover_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorGunReloadBehindCover_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorGunReloadBehindCover_scalar_deleting_dtor

// @f4 0x140896c10
namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_Abort {
// Thread-local task state.  Stand-in: the shared headers do not define it yet.
struct ThreadState
{
    uint64_t unk000; uint64_t unk008; uint64_t unk010; uint64_t unk018;
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t unk0e0; uint64_t unk0e8; uint64_t unk0f0; uint64_t unk0f8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140;
    uint32_t state;          // +0x148
    uint32_t unk14c;         // +0x14c
    uint32_t flags;          // +0x150
    uint32_t unk154; uint32_t unk158; uint32_t unk15c;  // +0x154..+0x15f
    ThreadState* dependent;  // +0x160
};

// Cancels the thread's queued task, then forwards the argument to the task routine.
extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;
extern "C" void CombatBehaviorContext_CombatBehaviorContextGun_Fail(void* arg);

void CombatBehaviorContext_CombatBehaviorContextGun_Abort(void* arg)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (state->state == 2) {
        uint32_t flags = state->flags;
        bool active = (flags >> 3) & 1u;
        if (active) {
            ThreadState* dependent = state->dependent;
            if (!dependent || dependent->state != 2) {
                state->state = 0;
                flags &= ~8u;
                state->flags = flags;
            }
        }
    }
    CombatBehaviorContext_CombatBehaviorContextGun_Fail(arg);
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_Abort

// @f4 0x140896c80
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_Abort {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorContext_CombatBehaviorContextGun_Abort(unsigned __int64, Ptr*);
void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_Abort(int, Ptr* p) { CombatBehaviorContext_CombatBehaviorContextGun_Abort(p->m_off + p->m_base, p); }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_Abort

// @f4 0x140896c90
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_IndexChildSelector {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_IndexChildSelector()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_IndexChildSelector

// @f4 0x140896cc0
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorLoopFallbackSelector {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorLoopFallbackSelector()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorLoopFallbackSelector

// @f4 0x140896cf0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_Abort

// @f4 0x140896d20
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_Abort

// @f4 0x140896d50
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_Abort

// @f4 0x140896d80
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_Abort

// @f4 0x140896db0
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorGunReloadBehindCover {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorGunReloadBehindCover()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorGunReloadBehindCover

// @f4 0x140896de0
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorGunSuppressiveBurstFire {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorGunSuppressiveBurstFire()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorGunSuppressiveBurstFire

// @f4 0x140896e10
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunSuppressiveFire_Abort {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunSuppressiveFire_Abort()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunSuppressiveFire_Abort

// @f4 0x140896e40
namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorGunSuppressiveFireCharge {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorGunSuppressiveFireCharge()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Abort_CombatBehaviorGunSuppressiveFireCharge

// @f4 0x140896e70
namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorContextGun {
struct Obj {
    char m_pad_0[0x40];
    char m_arr[1];
};

extern "C" void memset_2(void*, int, int);
void CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorContextGun(Obj* self, int a) { memset_2(self->m_arr, 0, a); }
}   // namespace ns_CombatBehaviorStaticBlackboardBase_AllocateBuffer_CombatBehaviorContextGun

// @f4 0x140896e80
namespace ns_AITimer_Clear {
// src: reasoned name. A pair of floats.
struct FloatPair {
    float first;   // 00
    float second;  // 04
};

// src: reasoned name. Sets both floats to -FLT_MAX.
void AITimer_Clear(FloatPair* pair)
{
    pair->first = -FLT_MAX;
    pair->second = -FLT_MAX;
}
}   // namespace ns_AITimer_Clear

// @f4 0x140896e90
namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextGun {
// Does nothing (an empty override or callback).
void CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextGun()
{
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_DeallocateBuffer_CombatBehaviorContextGun

// @f4 0x140896ea0
namespace ns_CombatAimController_Disable {
struct Record
{
    unsigned __int64 field00, field08, field10, field18, field20, field28;
    unsigned int field30;
    unsigned int flags;
};
extern void CombatAimController_ClearAim(Record* record);

// src: reasoned - sets flag bit one before clearing flag bit zero through its helper.
void SetSecondFlagAndClearFirst(Record* record)
{
    record->flags |= 2;
    CombatAimController_ClearAim(record);
}
}   // namespace ns_CombatAimController_Disable

// @f4 0x140896eb0
namespace ns_CombatAimController_Enable {
// stand-in: only the flag word at 0x34 is known; the fields before it are placeholders at their offsets
class UnknownFlagsOwner34 {
public:
    void CombatAimController_Enable();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
    uint32_t flags34;
};

// clears bit 1 of the flag word at 0x34 (its neighbour at 0x140896ea0 sets it)
void UnknownFlagsOwner34::CombatAimController_Enable()
{
    flags34 &= ~2u;
}
}   // namespace ns_CombatAimController_Enable

// @f4 0x140896ec0
namespace ns_CombatBehaviorChildSelector_IndexChildSelector_Enter {
// Per-thread context whose name table lives at +0x138.
struct ThreadContext {
    uint8_t unknown000[0x138];
    void* nameTable;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread; // current thread's context

int IndexChildSelector_SelectChild(const char* name, void* table, int length);
void CombatBehaviorThread_Descend_uint(ThreadContext* context, int index);
void CombatBehaviorThread_SetFailed(ThreadContext* context, bool flag);
void CombatBehaviorThread_Ascend(ThreadContext* context);

// Looks up the name (skipping its one-character prefix) in the current context's table and selects it; an unknown
// name falls back to the default entry.
void CombatBehaviorChildSelector_IndexChildSelector_Enter(const char* prefixedName)
{
    void* table = CombatBehaviorController_pCurrentThread->nameTable;
    int index = IndexChildSelector_SelectChild(prefixedName + 1, table, -1);
    if (index != -1) {
        CombatBehaviorThread_Descend_uint(CombatBehaviorController_pCurrentThread, index);
        return;
    }
    CombatBehaviorThread_SetFailed(CombatBehaviorController_pCurrentThread, true);
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorChildSelector_IndexChildSelector_Enter

// @f4 0x140896f30
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc1_bool_float_Actor {
typedef uint64_t (*Callback0R)(void);
typedef void (*Callback1V)(uint64_t);
extern void CombatBehaviorThread_Ascend(uint64_t);
extern void CombatBehaviorThread_Descend_uint(uint64_t, uint64_t);
extern uint64_t CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(uint64_t);

void CombatBehaviorTreeConditionalNode_Enter_float_Actor_CombatBehaviorTree_CombatBehaviorAttacker(int64_t argument1,int64_t argument2)
{
  uint64_t value1;
  char value2;

  value1 = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor((uint64_t)(argument1 + 0x38));
  ((Callback1V)(*(uint64_t *)(argument1 + 0x30)))((uint64_t)(value1));
  value2 = (char)(((Callback0R)(*(uint64_t *)(argument1 + 0x28)))());
  if (value2 != '\0') {
    CombatBehaviorThread_Descend_uint((uint64_t)(argument2), (uint64_t)(0));
    return;
  }
  if (*(char *)(argument1 + 0x40) != '\0') {
    *(uint32_t *)(argument2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend((uint64_t)(argument2));
  return;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorFunc1_bool_float_Actor

// @f4 0x140896f90
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextGun {
typedef uint64_t code_t(...);


extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread;
void CombatBehaviorThread_Ascend(int64_t a1);
void CombatBehaviorThread_Descend_uint(int64_t a1,uint32_t a2);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextGun(int64_t a1,int64_t a2)
{
  int64_t l1;
  int64_t *pl2;
  char c3;
  int64_t *pl4;

  l1 = *(int64_t *) ((int64_t)&CombatBehaviorController_pCurrentThread);
  pl2 = *(int64_t **)(l1 + 0x128);
  pl4 = pl2 + 3;
  if ((*(uint32_t *)(pl2 + 2) & 0x80000000) == 0) {
    pl4 = (int64_t *)(*(int64_t **)(l1 + 0x128))[3];
  }
  c3 = (char)((**(code_t **)(a1 + 0x28)) ((uint64_t)*(uint32_t *)(pl4 + (uint64_t)*(uint32_t *)(l1 + 0x130) * 2 + 1) + *(*(int64_t **)(l1 + 0x128))));
  if (c3 != '\0') {
    CombatBehaviorThread_Descend_uint(a2,0);
    return;
  }
  if (*(char *)(a1 + 0x30) != '\0') {
    *(uint32_t *)(a2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend(a2);
  return;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorContextGun

// @f4 0x140897030
namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorContextGun {
struct CombatBehaviorThread;

struct CombatBehaviorStack                     // src: PDB 1.10.155
{
    uint8_t* pBuffer;
    uint32_t uiBufferSize;
    uint32_t uiSize;

    struct ObjectPtr                            // src: PDB 1.10.155
    {
        const CombatBehaviorStack* pStack;
        uint32_t uiPosition;
    };
};

struct CombatBehaviorObjectPtr                 // src: PDB 1.10.155
{
    CombatBehaviorThread* pThread;
    uint32_t uiStackIndex;
};

struct CombatBehaviorStackFrameArray            // src: PDB 1.10.155
{
    uint8_t data[0x108];
    uint32_t uiSize;
    uint32_t pad;
};

struct CombatBehaviorThread                    // src: PDB 1.10.155
{
    CombatBehaviorStack Stack;                     // 0x000
    CombatBehaviorStackFrameArray StackFrameArray; // 0x010
    uint32_t uiStackPosition;                      // 0x120
    uint32_t uiReserved;                           // 0x124
    CombatBehaviorObjectPtr ContextPtr;            // 0x128
    uint8_t pad138[0x10];                          // 0x138
    uint32_t eStatus;                              // 0x148
};

struct ContextNode {
    uint8_t pad00[0x28];
    uint8_t Data1;
};

extern "C" void CombatBehaviorStack_Allocate_CombatBehaviorContextGun(CombatBehaviorStack* stack, CombatBehaviorStack::ObjectPtr* out, const void* expr);
extern "C" void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, uint32_t size);
extern "C" void CombatBehaviorContextGun_Update(uint64_t value);
extern "C" void CombatBehaviorThread_Descend_uint(CombatBehaviorThread* thread, int childIndex);

void CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorContextGun(ContextNode* node, CombatBehaviorThread* apThread)
{
    CombatBehaviorStack::ObjectPtr pcontextPtr;
    CombatBehaviorStack_Allocate_CombatBehaviorContextGun(&apThread->Stack, &pcontextPtr, &node->Data1);

    uint32_t newSize = apThread->Stack.uiSize + 16;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, newSize);

    uint32_t oldSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = newSize;
    std::atomic_signal_fence(std::memory_order_seq_cst);

    CombatBehaviorObjectPtr* dest = reinterpret_cast<CombatBehaviorObjectPtr*>(apThread->Stack.pBuffer + oldSize);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    dest->pThread = apThread->ContextPtr.pThread;
    *reinterpret_cast<uint64_t*>(&dest->uiStackIndex) = *reinterpret_cast<const uint64_t*>(&apThread->ContextPtr.uiStackIndex);

    uint32_t frameIndex = apThread->StackFrameArray.uiSize - 1;
    CombatBehaviorObjectPtr newContext;
    newContext.pThread = apThread;
    newContext.uiStackIndex = frameIndex;
    apThread->ContextPtr = newContext;

    CombatBehaviorContextGun_Update(pcontextPtr.pStack
        ? static_cast<uint64_t>(pcontextPtr.uiPosition) + *reinterpret_cast<const uint64_t*>(pcontextPtr.pStack)
        : 0);

    if (apThread->eStatus != 1)
        CombatBehaviorThread_Descend_uint(apThread, 0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorContextGun

// @f4 0x1408971f0
namespace ns_CombatBehaviorTreeNodeObject_Enter_IndexChildSelector {
// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;     // 0x00
    unsigned int uiBufferSize;  // 0x08
    unsigned int uiSize;        // 0x0c
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;          // 0x000
    char pad010[0x110];                 // 0x010 - stack frame array
    unsigned int uiStackPosition;       // 0x120
    char pad124[0x14];                  // 0x124
    void* pCurrentNode;                 // 0x138
};

// The current combat behavior thread.  // src: PDB 1.10.155
extern __declspec(thread) struct CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// CheckBuffer (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, unsigned int newSize);

// IndexChildSelector::SelectChild (src: PDB 1.10.155)
extern "C" int __fastcall IndexChildSelector_SelectChild(void* selector, void* currentNode, unsigned int index);

// CombatBehaviorThread::SetFailed (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_SetFailed(CombatBehaviorThread* thread, bool failed);

// CombatBehaviorThread::Ascend (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// CombatBehaviorThread::Descend (src: PDB 1.10.155)
extern "C" void __fastcall CombatBehaviorThread_Descend_uint(CombatBehaviorThread* thread, int childIndex);

// CombatBehaviorTreeNodeObject<CombatBehaviorChildSelector<IndexChildSelector> >::Enter
// src: PDB 1.10.155 - RTTI virtual slot 2
void __fastcall CombatBehaviorTreeNodeObject_Enter_IndexChildSelector(void* /*this*/, CombatBehaviorThread* apThread)
{
    unsigned int newSize = apThread->Stack.uiSize + 4;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, newSize);
    apThread->Stack.uiSize = newSize;

    const unsigned int& stackPosition = apThread->uiStackPosition;
    unsigned __int64 stackAddress = (unsigned __int64)apThread->Stack.pBuffer + stackPosition;
    CombatBehaviorThread* nodeThread = CombatBehaviorController_pCurrentThread;
    void* currentNode = nodeThread->pCurrentNode;
    unsigned int childIndex = IndexChildSelector_SelectChild((void*)(stackAddress + 1), currentNode, 0xFFFFFFFFu);

    if (childIndex != -1)
    {
        CombatBehaviorThread_Descend_uint(CombatBehaviorController_pCurrentThread, childIndex);
    }
    else
    {
        CombatBehaviorThread_SetFailed(CombatBehaviorController_pCurrentThread, true);
        CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_IndexChildSelector

// @f4 0x140897280
namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorLoopFallbackSelector {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFallbackSelector_NextChildSelector_Enter(void* self);

struct BSSimpleList {
    void* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_Enter_CombatBehaviorLoopFallbackSelector(void* self, BSSimpleList* list)
{
    uint32_t newSize = list->size + 8;
    CombatBehaviorStack_CheckBuffer(list, newSize);
    uint32_t oldSize = list->size;
    list->size = newSize;
    uint8_t* p = static_cast<uint8_t*>(list->data) + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 4) = 0xFFFFFFFF;
    }
    uint8_t* q = static_cast<uint8_t*>(list->data) + list->unk120;
    CombatBehaviorFallbackSelector_NextChildSelector_Enter(q);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorLoopFallbackSelector

// @f4 0x1408972d0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorGunBurstFire_Enter(void* self);

struct CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_Enter_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_Enter(CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_Enter_Struct* self, CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_Enter_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint32_t* p = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize);
    if (p != nullptr)
    {
        p[0] = 0xff7fffff;
        p[1] = 0xff7fffff;
        p[2] = 0xff7fffff;
        p[3] = 0xff7fffff;
        p[4] = 0xff7fffff;
        p[5] = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset);
    CombatBehaviorGunBurstFire_Enter(target);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_Enter

// @f4 0x140897340
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunFire_Enter {
// Byte stack that combat behavior nodes keep their state on.
struct BehaviorStack
{
    char* data;
    uint32_t capacity;       // 0x08
    uint32_t size;           // 0x0c
    uint8_t pad10[0x110];
    uint32_t contextOffset;  // 0x120
};

void CombatBehaviorStack_CheckBuffer(BehaviorStack* stack, uint32_t size);

void CombatBehaviorGunFire_Enter(char* context);

// Per-node state of the gun-fire behavior: two timestamps, unset by default.
struct GunFireState
{
    float lastFireTime;
    float nextFireTime;

    GunFireState() : lastFireTime(-FLT_MAX), nextFireTime(-FLT_MAX) {}
};

// Behavior tree node for gun fire.
struct GunFireNode
{
    void CombatBehaviorTreeNodeObject_CombatBehaviorGunFire_Enter(BehaviorStack* stack);
};

// Enter: pushes a fresh gun-fire state onto the stack, then starts the behavior on the current context.
void GunFireNode::CombatBehaviorTreeNodeObject_CombatBehaviorGunFire_Enter(BehaviorStack* stack)
{
    uint32_t newSize = stack->size + sizeof(GunFireState);
    CombatBehaviorStack_CheckBuffer(stack, newSize);
    uint32_t offset = stack->size;
    stack->size = newSize;
    new (stack->data + offset) GunFireState;
    CombatBehaviorGunFire_Enter(stack->data + stack->contextOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunFire_Enter

// @f4 0x140897390
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunFireCharge_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorGunFireCharge_Enter(void* self);

struct Container {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorGunFireCharge_Enter(void* unused_rcx, Container* self)
{
    uint32_t newSize = self->size + 0x10;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* p = self->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 4) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 8) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0xc) = 0xff7fffff;
    }
    uint32_t off = self->unk120;
    CombatBehaviorGunFireCharge_Enter(self->data + off);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunFireCharge_Enter

// @f4 0x1408973f0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunReload_Enter {
typedef struct CombatBehaviorGunReload CombatBehaviorGunReload;

struct CombatBehaviorThread
{
    void *pBuffer;
    char pad_c[0x04];
    unsigned int uiSize;
    char pad_10[0x120 - 0x10];
    unsigned int uiStackPosition;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorThread *apThread, unsigned int a2);
void CombatBehaviorEventSink_ctor_CombatBehaviorGunReload(void *thisptr);
void CombatBehaviorGunReload_Enter(CombatBehaviorGunReload *thisptr);

void CombatBehaviorTreeNodeObject_CombatBehaviorGunReload__Enter(
    void *pThis, CombatBehaviorThread *apThread)  // src: PDB 1.10.155
{
    unsigned int v3 = apThread->uiSize + 4;
    CombatBehaviorStack_CheckBuffer(apThread, v3);
    unsigned int oldSize = apThread->uiSize;
    apThread->uiSize = v3;
    uint8_t *p = (uint8_t *)apThread->pBuffer + oldSize;
    if (p != nullptr)
        CombatBehaviorEventSink_ctor_CombatBehaviorGunReload((void *)(p + 1));
    CombatBehaviorGunReload *pReload = (CombatBehaviorGunReload *)((uint8_t *)apThread->pBuffer + apThread->uiStackPosition);
    CombatBehaviorGunReload_Enter(pReload);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunReload_Enter

// @f4 0x140897440
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunReloadBehindCover_Enter {
struct ReloadNode;
struct ReloadState;

struct ReloadFlags
{
    uint8_t animationState[7];
};

struct ReloadParameters
{
    uint8_t status;
    ReloadFlags flags;
    void* cover;
    float coverX;
    float coverY;
    float coverZ;
};

struct BehaviorBuffer
{
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t used;
    uint8_t behaviorState[0x110];
    uint32_t reloadStateOffset;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void CombatBehaviorStack_CheckBuffer(BehaviorBuffer* buffer, uint32_t capacity);
void CombatBehaviorEventSink_ctor_CombatBehaviorGunReload(ReloadFlags* flags);
void CombatBehaviorGunReloadBehindCover_Enter(ReloadState* state);

void CombatBehaviorTreeNodeObject_CombatBehaviorGunReloadBehindCover_Enter(ReloadNode*, BehaviorBuffer* context)
{
    const uint32_t required = context->used + sizeof(ReloadParameters);
    CombatBehaviorStack_CheckBuffer(context, required);
    const uint32_t offset = context->used;
    context->used = required;

    ReloadParameters* parameters = reinterpret_cast<ReloadParameters*>(context->buffer + offset);
    if (parameters)
    {
        CombatBehaviorEventSink_ctor_CombatBehaviorGunReload(&parameters->flags);
        parameters->cover = 0;
        parameters->coverX = NiPoint3_ZERO;
        parameters->coverY = NiPoint3_ZERO_y;
        parameters->coverZ = NiPoint3_ZERO_z;
    }
    return CombatBehaviorGunReloadBehindCover_Enter(reinterpret_cast<ReloadState*>(context->buffer + context->reloadStateOffset));
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunReloadBehindCover_Enter

// @f4 0x1408974c0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveBurstFire_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorGunSuppressiveBurstFire_Enter(void* self);

struct CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_Enter_Struct
{
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10[0x22];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveBurstFire_Enter(CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_Enter_Struct* self, CombatBehaviorTreeNodeObject_CombatBehaviorGunBurstFire_Enter_Struct* param_rdx)
{
    uint32_t newSize = param_rdx->unk0c + 0x18;
    CombatBehaviorStack_CheckBuffer(param_rdx, newSize);
    uint32_t oldSize = param_rdx->unk0c;
    param_rdx->unk0c = newSize;
    uint32_t* p = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + oldSize);
    if (p != nullptr)
    {
        p[0] = 0xff7fffff;
        p[1] = 0xff7fffff;
        p[2] = 0xff7fffff;
        p[3] = 0xff7fffff;
        p[4] = 0xff7fffff;
        p[5] = 0xff7fffff;
    }
    uint32_t offset = param_rdx->unk120;
    void* target = reinterpret_cast<void*>(reinterpret_cast<uint8_t*>(param_rdx->unk00) + offset);
    CombatBehaviorGunSuppressiveBurstFire_Enter(target);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveBurstFire_Enter

// @f4 0x140897530
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveFire_Enter {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorGunSuppressiveFire_Enter(void* pointer);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveFire_Enter(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
    }
    CombatBehaviorGunSuppressiveFire_Enter(object->base + object->unknown120);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorGunSuppressiveFire_Enter

// @f4 0x140897580
namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorGunSuppressiveFireCharge {
struct Vec4Min
{
    Vec4Min() throw() : x(-3.402823466e+38f), y(-3.402823466e+38f), z(-3.402823466e+38f), w(-3.402823466e+38f) {}
    float x, y, z, w;
};

struct BehaviorStack
{
    char* data;                     // 0x000
    uint32_t pad08;
    uint32_t top;                   // 0x00C
    char pad010[0x120 - 0x10];
    uint32_t frame;                 // 0x120
};

void CombatBehaviorStack_CheckBuffer(BehaviorStack* stack, uint32_t size);
void CombatBehaviorGunSuppressiveFireCharge_Enter(void* frame);

void CombatBehaviorTreeNodeObject_Enter_CombatBehaviorGunSuppressiveFireCharge(void* node, BehaviorStack* stack)
{
    uint32_t top = stack->top + sizeof(Vec4Min);
    CombatBehaviorStack_CheckBuffer(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) Vec4Min;
    CombatBehaviorGunSuppressiveFireCharge_Enter(stack->data + stack->frame);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorGunSuppressiveFireCharge

// @f4 0x1408975e0
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextGun {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_uint(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
};

// The context CombatBehaviorContextGun behaviors run in.  src: RTTI
class CombatBehaviorContextGun {
public:
    // Nothing to do here for this context.  src: reasoned
    void Enter() {}
    // CombatBehaviorContextGun::Update(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextGun_Update();
    void Update() { CombatBehaviorContextGun_Update(); }
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextGun* context = object.Get<CombatBehaviorContextGun>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend_uint(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextGun

// @f4 0x140897680
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorGunReload {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorGunReload_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorGunReload(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->target);
    CombatBehaviorGunReload_ProcessEvent(CombatPtr_GetObjectA(owner), argument);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorGunReload

// @f4 0x1408976d0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_Exit {
class CombatBehaviorContextBase;
class CombatBehaviorTreeNode;
template <class T, class Base> class CombatBehaviorStaticBlackboardBase;

class CombatBehaviorContextGun
{
public:
    void Exit();
    ~CombatBehaviorContextGun();
};

template <class T>
class CombatStaticBlackboardMemberArray
{
public:
    char pad00[0x18];
    uint32_t uiSize;            // 0x18
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

template <class A, class B>
struct BSTTuple
{
    A first;
    B second;
};

class CombatBehaviorStack
{
public:
    template <class T>
    void Pop(T& arValue)
    {
        const T* p = (const T*)(pBuffer + (uint32_t)(uiSize - sizeof(T)));
        arValue = *p;
        uiSize -= sizeof(T);
    }

    template <class T>
    void Deallocate()
    {
        uint32_t size = ((BSTSingletonImplicit<CombatStaticBlackboardMemberArray<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> > >::QInstance().uiSize + 3) & ~3u) + 0x40;
        ((T*)(pBuffer + (uiSize - size)))->~T();
        uiSize -= (size + 3) & ~3u;
    }

    unsigned char* pBuffer;     // 0x00
    uint32_t uiBufferSize;      // 0x08
    uint32_t uiSize;            // 0x0c
};

// BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
struct LocalStackFrameArray
{
    typedef BSTTuple<const CombatBehaviorTreeNode*, unsigned int> Frame;

    Frame* GetData() const { return (uiCapacity & 0x80000000) ? (Frame*)&pHeap : pHeap; }

    uint32_t uiCapacity;        // 0x00 (flag 0x80000000: local storage)
    uint32_t pad04;
    Frame* pHeap;               // 0x08 (or the first local element)
};

class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        template <class T>
        T* Get() const
        {
            return (T*)(pThread->Stack.pBuffer + pThread->StackFrameArray.GetData()[uiFrame].second);
        }

        CombatBehaviorThread* pThread;  // 0x00
        uint32_t uiFrame;               // 0x08
    };

    CombatBehaviorStack Stack;                  // 0x000
    LocalStackFrameArray StackFrameArray;  // 0x010
    char pad020[0x128 - 0x20];
    ObjectPtr ContextPtr;                       // 0x128
};

class CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    char pad08[0x28 - 0x8];
};

template <class Context>
class CombatBehaviorTreeCreateContextNode : public CombatBehaviorTreeCreateContextNodeBase
{
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

// src: PC_PDB_2019 0x1408976d0
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextGun>::Exit(CombatBehaviorThread* apThread) const
{
    CombatBehaviorThread::ObjectPtr contextPtr;
    apThread->Stack.Pop(contextPtr);
    apThread->ContextPtr.Get<CombatBehaviorContextGun>()->Exit();
    apThread->Stack.Deallocate<CombatBehaviorContextGun>();
    apThread->ContextPtr = contextPtr;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_Exit

// @f4 0x140897780
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_IndexChildSelector {
// Virtual function slot 3 of a CombatBehavior child selector (RTTI): it shrinks the
// signed child counter at +0x0C of the node it is given by a fixed amount.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void AdjustChildCount(void* node);
};

void CombatBehaviorTreeNodeObjectBase::AdjustChildCount(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_IndexChildSelector

// @f4 0x140897790
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorLoopFallbackSelector {
// The combat behavior tree's execution stack: node records are pushed as raw bytes.
struct CombatBehaviorTreeStack {
    void* records;         // base of the record buffer
    uint32_t unk08;
    uint32_t recordBytes;  // total bytes of pushed records
};

static_assert(offsetof(CombatBehaviorTreeStack, recordBytes) == 0x0C, "recordBytes sits at 0x0C");

// src: RTTI ?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorLoopFallbackSelector@VNextChildSelector@@@@
class CombatBehaviorTreeNodeObjectBase {
public:
    virtual void Exit(CombatBehaviorTreeStack* stack);
};

// Pops the 8-byte record this node pushed on the execution stack.
void CombatBehaviorTreeNodeObjectBase::Exit(CombatBehaviorTreeStack* stack) {
    stack->recordBytes -= 8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorLoopFallbackSelector

// @f4 0x140897830
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_Exit {
class CombatBehaviorGunFire;
extern void CombatBehaviorContextGun_StopFiring(CombatBehaviorGunFire*);

struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned uiBufferSize;
    unsigned uiSize;
};

struct BehaviorFrame {
    const void* node;
    unsigned stackOffset;
    unsigned state;
};

struct BehaviorFrames {
    CombatBehaviorStack stack;
    unsigned capacity;
    union {
        BehaviorFrame* heap;
        BehaviorFrame local[1];
    };
};

struct BehaviorCursor {
    BehaviorFrames* frames;
    unsigned index;
    unsigned depth;
};

struct CombatBehaviorThread {
    CombatBehaviorStack stack;
    unsigned char executionState[0x118];
    BehaviorCursor current;
    BehaviorCursor GetCurrent() const { return current; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread*) const = 0;
    const char* Name;
    CombatBehaviorTreeNode* pParent;
    CombatBehaviorTreeNode** pChildArray;
    unsigned uiChildCount;
};

class CombatBehaviorGunFire {
    void* state;
};

template <class T>
class CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
public:
    virtual void Exit(CombatBehaviorThread* apThread) const;
};

template <>
// src: PC_PDB_2019 0x140897830
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFire>::Exit(CombatBehaviorThread* apThread) const {
    BehaviorCursor current = CombatBehaviorController_pCurrentThread->GetCurrent();
    BehaviorFrames* frames = current.frames;
    BehaviorFrame* entries = (frames->capacity & 0x80000000u) ? frames->local : frames->heap;
    CombatBehaviorContextGun_StopFiring(reinterpret_cast<CombatBehaviorGunFire*>(frames->stack.pBuffer + entries[current.index].stackOffset));
    apThread->stack.uiSize -= sizeof(CombatBehaviorGunFire);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_Exit

// @f4 0x140897890
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_Exit {
// Behavior-tree node instance; its body is handled by CombatBehaviorContextGun_StopFiring.
struct CombatBehaviorNodeInstance;

void CombatBehaviorContextGun_StopFiring(CombatBehaviorNodeInstance* instance);

// One entry of a tree's node table: the instance lives at base + offset.
struct CombatBehaviorNodeEntry
{
    void* node;
    uint32_t offset;
};

// Node table of the running behavior tree. Bit 31 of flags means the entries are stored inline.
struct CombatBehaviorTreeData
{
    char* base;
    uint64_t unk08;
    uint32_t flags;
    union
    {
        CombatBehaviorNodeEntry* entries;
        CombatBehaviorNodeEntry inlineEntries[1];
    };

    CombatBehaviorNodeEntry* GetEntries() { return (flags & 0x80000000) ? inlineEntries : entries; }
};

// Reference to one node of a tree: the tree's node table and the node's index in it.
struct CombatBehaviorNodeRef
{
    CombatBehaviorTreeData* tree;
    uint32_t index;
};

// Per-thread behavior-tree execution context.
struct CombatBehaviorThreadContext
{
    char unk000[0x128];
    CombatBehaviorNodeRef current;
};

extern __declspec(thread) CombatBehaviorThreadContext* CombatBehaviorController_pCurrentThread;

// Stack of the running tree; each frame is 16 bytes.
struct CombatBehaviorStack
{
    uint64_t unk00;
    uint32_t unk08;
    int32_t top;
};

// Stands in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunFireCharge> (src: RTTI); this is its slot 3.
struct CombatBehaviorGunFireChargeNode
{
    virtual ~CombatBehaviorGunFireChargeNode();
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_Exit(CombatBehaviorStack* stack);
};

// Runs the current node's instance, then pops its frame.
void CombatBehaviorGunFireChargeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_Exit(CombatBehaviorStack* stack)
{
    CombatBehaviorThreadContext* context = CombatBehaviorController_pCurrentThread;
    CombatBehaviorNodeRef current = context->current;
    CombatBehaviorNodeEntry* entries = current.tree->GetEntries();
    CombatBehaviorContextGun_StopFiring(reinterpret_cast<CombatBehaviorNodeInstance*>(current.tree->base + entries[current.index].offset));
    stack->top -= 16;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_Exit

// @f4 0x1408978f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_Exit {
// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

void CombatBehaviorGunReload_scalar_deleting_dtor(void* entry, uint32_t unk);  // destroys one 0x4-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top 0x4-byte entry and pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_Exit(void* owner, EntryByteStackTop* stack)
{
    CombatBehaviorGunReload_scalar_deleting_dtor(stack->data + (stack->top - 0x4), 0);
    stack->top -= 0x4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_Exit

// @f4 0x140897920
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReloadBehindCover_Exit {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void CombatBehaviorGunReloadBehindCover_Exit(void* entry);  // called on the marked entry
void CombatBehaviorGunReloadBehindCover_dtor(void* entry);  // destroys one 0x20-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Handles the marked
// entry, then destroys the top 0x20-byte entry and pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReloadBehindCover_Exit(void* owner, EntryByteStack* stack)
{
    CombatBehaviorGunReloadBehindCover_Exit(stack->data + stack->markOffset);
    CombatBehaviorGunReloadBehindCover_dtor(stack->data + (stack->top - 0x20));
    stack->top -= 0x20;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReloadBehindCover_Exit

// @f4 0x140897950
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorGunSuppressiveBurstFire {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void CombatBehaviorGunSuppressiveBurstFire_Exit(void* entry);  // called on the marked entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Hands the marked entry
// to 0x140890b60, then pops the top 0x18 bytes.
void CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorGunSuppressiveBurstFire(void* owner, EntryByteStack* stack)
{
    CombatBehaviorGunSuppressiveBurstFire_Exit(stack->data + stack->markOffset);
    stack->top -= 0x18;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorGunSuppressiveBurstFire

// @f4 0x140897980
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunSuppressiveFire_Exit {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void CombatBehaviorGunSuppressiveFire_Exit(void* entry);  // called on the marked entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Hands the marked entry
// to 0x1408910f0, then pops the top 0x8 bytes.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunSuppressiveFire_Exit(void* owner, EntryByteStack* stack)
{
    CombatBehaviorGunSuppressiveFire_Exit(stack->data + stack->markOffset);
    stack->top -= 0x8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunSuppressiveFire_Exit

// @f4 0x1408979b0
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorGunSuppressiveFireCharge {
// Virtual slot 3 of the suppressive-fire-charge behavior node: destroys the node's object in the context's object
// stack and pops its 16-byte slot.

struct NodeObject
{
	void CombatBehaviorGunSuppressiveFireCharge_Exit();

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
};

struct BehaviorContext
{
	char* objectStack;     // 000
	uint32_t unk008;       // 008
	uint32_t stackSize;    // 00C
	uint64_t unk010;       // 010
	uint64_t unk018;       // 018
	uint64_t unk020;       // 020
	uint64_t unk028;       // 028
	uint64_t unk030;       // 030
	uint64_t unk038;       // 038
	uint64_t unk040;       // 040
	uint64_t unk048;       // 048
	uint64_t unk050;       // 050
	uint64_t unk058;       // 058
	uint64_t unk060;       // 060
	uint64_t unk068;       // 068
	uint64_t unk070;       // 070
	uint64_t unk078;       // 078
	uint64_t unk080;       // 080
	uint64_t unk088;       // 088
	uint64_t unk090;       // 090
	uint64_t unk098;       // 098
	uint64_t unk0A0;       // 0A0
	uint64_t unk0A8;       // 0A8
	uint64_t unk0B0;       // 0B0
	uint64_t unk0B8;       // 0B8
	uint64_t unk0C0;       // 0C0
	uint64_t unk0C8;       // 0C8
	uint64_t unk0D0;       // 0D0
	uint64_t unk0D8;       // 0D8
	uint64_t unk0E0;       // 0E0
	uint64_t unk0E8;       // 0E8
	uint64_t unk0F0;       // 0F0
	uint64_t unk0F8;       // 0F8
	uint64_t unk100;       // 100
	uint64_t unk108;       // 108
	uint64_t unk110;       // 110
	uint64_t unk118;       // 118
	uint32_t objectOffset; // 120
};

struct SuppressiveFireChargeNode
{
	void CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorGunSuppressiveFireCharge(BehaviorContext* a_context);
};

void SuppressiveFireChargeNode::CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorGunSuppressiveFireCharge(BehaviorContext* a_context)
{
	NodeObject* object = (NodeObject*)(a_context->objectStack + a_context->objectOffset);
	object->CombatBehaviorGunSuppressiveFireCharge_Exit();
	a_context->stackSize -= sizeof(NodeObject);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorGunSuppressiveFireCharge

// @f4 0x140897a00
namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_Fail {
struct ScrapStackEntry
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry* heap;
        ScrapStackEntry local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray entries; // 010
};

__declspec(thread) extern ScrapStack* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack* stack, bool flag);
void CombatBehaviorThread_Ascend(ScrapStack* stack);
void CombatBehaviorThread_Abort(ScrapStack* stack);

void CombatBehaviorContext_CombatBehaviorContextGun_Fail(void* address)
{
    ScrapStack* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_Fail

// @f4 0x140897a70
namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextGun {
struct Entry;

struct EntryArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase base;
};

bool FindCombatBlackboardMember(Entry* entry, void* key);

Entry* CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextGun(EntryArray* array, void* key)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t count = array->base.size;
    for (uint32_t i = 0; i < count && found == 0xFFFFFFFF; ++i) {
        Entry** entries = static_cast<Entry**>(array->storage.data);
        if (FindCombatBlackboardMember(entries[i], key)) {
            found = i;
        }
    }
    return found != 0xFFFFFFFF ? static_cast<Entry**>(array->storage.data)[found] : 0;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_FindMember_CombatBehaviorContextGun

// @f4 0x140897b60
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc1_bool_float_Actor {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_Actor;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_Actor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_Actor();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc1_bool_float_Actor()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_Actor & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_Actor = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_Actor | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_Actor, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_Actor);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_Actor;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorFunc1_bool_float_Actor

// @f4 0x140897bc0
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextGun {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextGun;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGun[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGun();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextGun()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextGun & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextGun = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextGun | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGun, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGun);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGun;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorContextGun

// @f4 0x140897c20
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_IndexChildSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_IndexChildSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_IndexChildSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_IndexChildSelector();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_IndexChildSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_IndexChildSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_IndexChildSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_IndexChildSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_IndexChildSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_IndexChildSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_IndexChildSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_IndexChildSelector

// @f4 0x140897c80
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorLoopFallbackSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoopFallbackSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoopFallbackSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoopFallbackSelector();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorLoopFallbackSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoopFallbackSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoopFallbackSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoopFallbackSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoopFallbackSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoopFallbackSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoopFallbackSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorLoopFallbackSelector

// @f4 0x140897ce0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunBurstFire;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunBurstFire[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunBurstFire();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunBurstFire & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunBurstFire = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunBurstFire | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunBurstFire, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunBurstFire);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunBurstFire;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_GetClassType

// @f4 0x140897d40
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunFire;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFire();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunFire & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunFire = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunFire | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFire);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetClassType

// @f4 0x140897da0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGunFireCharge {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunFireCharge;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFireCharge[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFireCharge();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGunFireCharge()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunFireCharge & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunFireCharge = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunFireCharge | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFireCharge, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFireCharge);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFireCharge;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGunFireCharge

// @f4 0x140897e00
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_GetClassType {
void BSFixedString_ctor_char(void** text, const char* value);
int atexit_atonexit(void (*func)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReload();

extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunReload;
extern void* CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReload;

// Returns the cached "CombatBehaviorTreeNodeObject" string, creating it on first use.
void** CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_GetClassType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunReload & 1)) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunReload |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReload, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReload);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReload;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_GetClassType

// @f4 0x140897e60
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGunReloadBehindCover {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunReloadBehindCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReloadBehindCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReloadBehindCover();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGunReloadBehindCover()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunReloadBehindCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunReloadBehindCover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunReloadBehindCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReloadBehindCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReloadBehindCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReloadBehindCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGunReloadBehindCover

// @f4 0x140897ec0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGunSuppressiveBurstFire {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveBurstFire;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveBurstFire[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveBurstFire();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGunSuppressiveBurstFire()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveBurstFire & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveBurstFire = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveBurstFire | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveBurstFire, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveBurstFire);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveBurstFire;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGunSuppressiveBurstFire

// @f4 0x140897f20
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGunSuppressiveFire {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFire;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFire[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFire();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGunSuppressiveFire()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFire & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFire = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFire | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFire, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFire);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFire;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGunSuppressiveFire

// @f4 0x140897f80
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGunSuppressiveFireCharge {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFireCharge;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFireCharge[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFireCharge();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGunSuppressiveFireCharge()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFireCharge & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFireCharge = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFireCharge | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFireCharge, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFireCharge);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFireCharge;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorGunSuppressiveFireCharge

// @f4 0x140897fe0
namespace ns_CombatAnimatedPath_GetClassType {
extern uint32_t CombatAnimatedPath_GetClassType_local_static_guard;
extern const char str_CombatAnimatedPath[];
extern uint32_t CombatAnimatedPath_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatAnimatedPath_GetClassType()
{
    if ((CombatAnimatedPath_GetClassType_local_static_guard & 1) == 0) {
        CombatAnimatedPath_GetClassType_local_static_guard |= 1;
        CombatAnimatedPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatAnimatedPath);
    }
    return CombatAnimatedPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatAnimatedPath_GetClassType

// @f4 0x140898020
namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_GetContext {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* CombatBehaviorContext_CombatBehaviorContextGun_GetContext()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(CombatBehaviorController_pCurrentThread);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_GetContext

// @f4 0x140898070
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextGun {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* CombatBehaviorContextChild_GetContext_CombatBehaviorContextGun()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(CombatBehaviorController_pCurrentThread);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorContextGun

// @f4 0x1408980c0
namespace ns_BSTArray_GetLast_uint {
// src: reasoned name. A 16-byte item.
struct Item16 {
    char bytes[0x10];
};

// src: reasoned name. An array of 16-byte items (block at +0, count at +0x10).
struct Item16Array {
    Item16* data;       // 00
    uint32_t capacity;  // 08
    uint32_t pad0C;     // 0C
    uint32_t size;      // 10
};

// src: reasoned name (BSTArray<T>::back, one instance of the template). Returns the last item.
Item16* BSTArray_GetLast_uint(Item16Array* array)
{
    return &array->data[array->size - 1];
}
}   // namespace ns_BSTArray_GetLast_uint

// @f4 0x1408980d0
namespace ns_CombatState_GetLastAttackTimeStamp {
// CombatState_GetLastAttackTimeStamp: returns the 32-bit handle at +0x58 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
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
    uint32_t handle;  // 58

    Handle CombatState_GetLastAttackTimeStamp();
};

Handle Object::CombatState_GetLastAttackTimeStamp()
{
    return Handle(handle);
}
}   // namespace ns_CombatState_GetLastAttackTimeStamp

// @f4 0x1408980e0
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextGun {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorContextGun();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextGun()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorContextGun();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorContextGun

// @f4 0x140898100
namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_GetObjectExtraSize {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t CombatBehaviorContext_CombatBehaviorContextGun_GetObjectExtraSize(SizedSource* source)
{
    return (BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(source)->size + 3) & ~3u;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_GetObjectExtraSize

// @f4 0x140898120
namespace ns_CombatAimController_GetTarget {
class Actor;
class TESObjectREFR;

extern unsigned int BSUntypedPointerHandle_21_5_hNull;

template <unsigned int IDBits = 21, unsigned int AgeBits = 5>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : uiHandle(arOther.uiHandle) {}

    operator bool() const { return uiHandle != 0; }

    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : Handle(arOther) {}
};

template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy()
    {
        pCached = 0;
        hHandle.uiHandle = 0;
    }

    CombatHandlePtrProxy(BSPointerHandle<T> aHandle)
        : hHandle(aHandle)
    {
        pCached = 0;
    }

    CombatHandlePtrProxy(T* apCached, const BSPointerHandle<T>& arHandle)
        : pCached(apCached)
        , hHandle(apCached ? *reinterpret_cast<const BSPointerHandle<T>*>(&BSUntypedPointerHandle_21_5_hNull) : arHandle)
    {
    }

    T* pCached;
    BSPointerHandle<T> hHandle;
};

class CombatTargetPtrProxy
    : public CombatHandlePtrProxy<Actor>
    , public CombatHandlePtrProxy<TESObjectREFR>
{
public:
    CombatTargetPtrProxy()
        : CombatHandlePtrProxy<Actor>()
        , CombatHandlePtrProxy<TESObjectREFR>()
    {
    }

    CombatTargetPtrProxy(BSPointerHandle<TESObjectREFR> aHandle)
        : CombatHandlePtrProxy<Actor>()
        , CombatHandlePtrProxy<TESObjectREFR>(aHandle)
    {
    }

    CombatTargetPtrProxy(Actor* apActor, const BSPointerHandle<Actor>& arHandle)
        : CombatHandlePtrProxy<Actor>(apActor, arHandle)
        , CombatHandlePtrProxy<TESObjectREFR>()
    {
    }
};

class CombatController
{
public:
    void* pVtbl;
    void* pReserved08;
    void* pReserved10;
    void* pReserved18;
    void* pReserved20;
    void* pReserved28;
    void* pReserved30;
    void* pReserved38;
    void* pReserved40;
    void* pReserved48;
    void* pReserved50;
    void* pReserved58;
    void* pReserved60;
    unsigned int uiReserved68;
    BSPointerHandle<Actor> hTarget;
    void* pReserved70;
    void* pReserved78;
    void* pReserved80;
    void* pReserved88;
    void* pReserved90;
    void* pReserved98;
    void* pReservedA0;
    void* pReservedA8;
    void* pReservedB0;
    void* pReservedB8;
    void* pReservedC0;
    void* pReservedC8;
    void* pReservedD0;
    void* pReservedD8;
    void* pReservedE0;
    void* pReservedE8;
    void* pReservedF0;
    void* pReservedF8;
    void* pReserved100;
    void* pReserved108;
    void* pReserved110;
    void* pReserved118;
    void* pReserved120;
    void* pReserved128;
    void* pReserved130;
    void* pReserved138;
    void* pReserved140;
    void* pReserved148;
    void* pReserved150;
    void* pReserved158;
    void* pReserved160;
    void* pReserved168;
    void* pReserved170;
    void* pReserved178;
    Actor* pCachedTarget;

    BSPointerHandle<Actor> GetTargetHandle() const { return hTarget; }
    CombatTargetPtrProxy GetTarget() const
    {
        return CombatTargetPtrProxy(pCachedTarget, GetTargetHandle());
    }
};

class CombatAimControllerBase
{
public:
    void* pVtbl;
    unsigned __int64 uiRefCount;
};

class CombatAimController : public CombatAimControllerBase
{
public:
    CombatController* pCombatController;
    NiPoint3 AimLocation;
    BSPointerHandle<TESObjectREFR> hTarget;
    int ePriority;
    int eCurrentPriority;
    unsigned int uiOwnerID;
    int Flags;
    unsigned __int64 UpdateTimer;

    CombatTargetPtrProxy GetTarget() const;
};

// src: PC_PDB_2019 0x140898120
CombatTargetPtrProxy CombatAimController::GetTarget() const
{
    return hTarget
        ? CombatTargetPtrProxy(hTarget)
        : (pCombatController ? pCombatController->GetTarget() : CombatTargetPtrProxy());
}
}   // namespace ns_CombatAimController_GetTarget

// @f4 0x1408981e0
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc1_bool_float_Actor {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_Actor;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_Actor[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_Actor();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc1_bool_float_Actor()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_Actor & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_Actor = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorFunc1_bool_float_Actor | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_Actor, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_Actor);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_Actor;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorFunc1_bool_float_Actor

// @f4 0x140898240
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextGun {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextGun;
extern unsigned char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGun[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGun();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextGun()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextGun & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextGun = CombatBehaviorTreeConditionalNode_local_static_guard_CombatBehaviorContextGun | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGun, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGun);
    }
    return CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGun;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorContextGun

// @f4 0x1408982a0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_IndexChildSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_IndexChildSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_IndexChildSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_IndexChildSelector();

void* CombatBehaviorTreeNodeObjectBase_GetType_IndexChildSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_IndexChildSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_IndexChildSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_IndexChildSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_IndexChildSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_IndexChildSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_IndexChildSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_IndexChildSelector

// @f4 0x140898300
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorLoopFallbackSelector {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoopFallbackSelector;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoopFallbackSelector[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoopFallbackSelector();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorLoopFallbackSelector()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoopFallbackSelector & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoopFallbackSelector = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorLoopFallbackSelector | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoopFallbackSelector, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoopFallbackSelector);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoopFallbackSelector;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorLoopFallbackSelector

// @f4 0x140898360
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunBurstFire;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunBurstFire[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunBurstFire();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunBurstFire & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunBurstFire = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunBurstFire | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunBurstFire, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunBurstFire);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunBurstFire;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_GetType

// @f4 0x1408983c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetType {
struct NodeName
{
    uint64_t storage;
};

extern NodeName CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetClassType_type;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunFire; // initialisation flags of the function-local name object

void BSFixedString_ctor_char(NodeName* name, const char* text);
int atexit_atonexit(void (*function)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFire();

NodeName* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunFire & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunFire |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFire);
    }
    return &CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetType

// @f4 0x140898420
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunFireCharge;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFireCharge[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFireCharge();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunFireCharge & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunFireCharge = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunFireCharge | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFireCharge, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFireCharge);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFireCharge;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_GetType

// @f4 0x140898480
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunReload;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReload[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReload();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunReload & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunReload = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunReload | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReload, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReload);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReload;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_GetType

// @f4 0x1408984e0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGunReloadBehindCover {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunReloadBehindCover;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReloadBehindCover[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReloadBehindCover();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGunReloadBehindCover()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunReloadBehindCover & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunReloadBehindCover = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunReloadBehindCover | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReloadBehindCover, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReloadBehindCover);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReloadBehindCover;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGunReloadBehindCover

// @f4 0x140898540
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGunSuppressiveBurstFire {
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveBurstFire;
extern void* CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveBurstFire;
extern void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveBurstFire();
void BSFixedString_ctor_char(void** str, const char* text);
int atexit_atonexit(void (*func)());

// src: STRING "CombatBehaviorTreeNodeObject": returns the lazily constructed cached string.
void** GetCombatBehaviorTreeNodeObjectString()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveBurstFire & 1)) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveBurstFire |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveBurstFire, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveBurstFire);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveBurstFire;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGunSuppressiveBurstFire

// @f4 0x1408985a0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGunSuppressiveFire {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFire;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFire[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFire();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGunSuppressiveFire()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFire & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFire = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFire | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFire, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFire);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFire;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGunSuppressiveFire

// @f4 0x140898600
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGunSuppressiveFireCharge {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFireCharge;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFireCharge[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFireCharge();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGunSuppressiveFireCharge()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFireCharge & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFireCharge = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorGunSuppressiveFireCharge | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFireCharge, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFireCharge);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFireCharge;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorGunSuppressiveFireCharge

// @f4 0x140898660
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextGun {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
struct CombatBehaviorContextGun { public: enum ATTACK_TYPE { kTYPE }; };
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x140898660
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextGun, CombatBehaviorContextGun::ATTACK_TYPE (CombatBehaviorContextGun::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextGun>()->*Value.Expression.Function)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorContextGun

// @f4 0x1408986b0
namespace ns_CombatAimController_IsCombatTarget {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x10];
    void* target;  // 10
    char unk18[0xc];
    uint32_t id;  // 24
};

// src: reasoned name. The target compared by id (+0x6c).
struct IdTarget {
    char unk00[0x6c];
    uint32_t id;  // 6C
};

// src: reasoned name. True unless the record names an id that its target does not have.
bool CombatAimController_IsCombatTarget(const Record* record)
{
    uint32_t id = record->id;
    if (id) {
        const IdTarget* target = static_cast<const IdTarget*>(record->target);
        if (!target || target->id != id) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatAimController_IsCombatTarget

// @f4 0x1408986d0
namespace ns_ActorState_IsHidingBehindCover {
// ActorState_IsHidingBehindCover: reads a packed bitfield and tests two sub-fields.
struct ActorState_IsHidingBehindCover_obj
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t field0c;
};

bool ActorState_IsHidingBehindCover(ActorState_IsHidingBehindCover_obj *p)
{
    uint32_t v = p->field0c;
    uint32_t a = (v >> 11) & 7u;
    uint32_t b = ((v >> 14) & 0xfu) - 6u;
    return (a - 2u <= 3u) && ((b & ~2u) != 0u);
}
}   // namespace ns_ActorState_IsHidingBehindCover

// @f4 0x140898700
namespace ns_CombatBehaviorChildSelector_IndexChildSelector_LoadGame {
// Does nothing (an empty override or callback).
void CombatBehaviorChildSelector_IndexChildSelector_LoadGame()
{
}
}   // namespace ns_CombatBehaviorChildSelector_IndexChildSelector_LoadGame

// @f4 0x140898710
namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_LoadGame {
void CombatStaticBlackboard_LoadGame_CombatBehaviorContextGun();

void CombatBehaviorContext_CombatBehaviorContextGun_LoadGame(void)
{
    CombatStaticBlackboard_LoadGame_CombatBehaviorContextGun();
    return;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextGun_LoadGame

// @f4 0x140898830
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_IndexChildSelector {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_IndexChildSelector(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_IndexChildSelector

// @f4 0x140898860
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorLoopFallbackSelector {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void BGSLoadGameBuffer_LoadDataEndian(void* object, void* pointer, uint32_t count, uint32_t size);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorLoopFallbackSelector(void* context, Object* object, void* destination)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown004 = 0xffffffff;
    }
    BGSLoadGameBuffer_LoadDataEndian(destination, object->base + object->unknown120 + 4, 4, 4);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorLoopFallbackSelector

// @f4 0x1408988d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct Cls {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_LoadGame(Cls* self, Cls* obj, void* src)
{
    uint32_t newSize = obj->size + 0x18;
    CombatBehaviorStack_CheckBuffer(obj, newSize);
    uint32_t oldSize = obj->size;
    obj->size = newSize;
    uint8_t* p = obj->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x00) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x04) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x08) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x0c) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
    }
    uint8_t* q = obj->data + obj->offset120;
    AITimer_LoadGame(q, src);
    AITimer_LoadGame(q + 8, src);
    AITimer_LoadGame(q + 0x10, src);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_LoadGame

// @f4 0x140898970
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct Buffer {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_LoadGame(void* self, Buffer* buf, void* src)
{
    uint32_t newSize = buf->size + 8;
    CombatBehaviorStack_CheckBuffer(buf, newSize);
    uint32_t oldSize = buf->size;
    buf->size = newSize;
    uint8_t* p = buf->data + oldSize;
    if (p != nullptr) {
        *(uint32_t*)p = 0xff7fffff;
        *(uint32_t*)(p + 4) = 0xff7fffff;
    }
    void* dst = buf->data + buf->unk120;
    AITimer_LoadGame(dst, src);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_LoadGame

// @f4 0x1408989d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void AITimer_LoadGame(uint8_t* destination, void* source);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_LoadGame(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0xff7fffff;
        element->unknown004 = 0xff7fffff;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    uint32_t finalOffset = object->unknown120;
    uint8_t* destination = object->base + finalOffset;
    AITimer_LoadGame(destination, source);
    AITimer_LoadGame(destination + 8, source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_LoadGame

// @f4 0x140898a50
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_LoadGame {
// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name. The part at +1 of the pushed entry.
struct EntryPart3 {
    char unk[3];
};

void CombatBehaviorEventSink_ctor_CombatBehaviorGunReload(EntryPart3* part) throw();  // builds the part

// src: reasoned name. The 4-byte entry pushed here: its part is built in place.
struct PushedPartEntry {
    PushedPartEntry() { CombatBehaviorEventSink_ctor_CombatBehaviorGunReload(&part); }

    char unk00;       // 00
    EntryPart3 part;  // 01
};

void CombatBehaviorStack_CheckBuffer(ByteStack* stack, uint32_t size);  // makes room for the given byte size

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Pushes a 4-byte entry
// whose part is built in place.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_LoadGame(void* owner, ByteStack* stack)
{
    uint32_t used = stack->used + 4;
    CombatBehaviorStack_CheckBuffer(stack, used);
    uint32_t offset = stack->used;
    stack->used = used;
    new (stack->block + offset) PushedPartEntry;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_LoadGame

// @f4 0x140898b60
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGunSuppressiveBurstFire {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct Cls {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGunSuppressiveBurstFire(Cls* self, Cls* obj, void* src)
{
    uint32_t newSize = obj->size + 0x18;
    CombatBehaviorStack_CheckBuffer(obj, newSize);
    uint32_t oldSize = obj->size;
    obj->size = newSize;
    uint8_t* p = obj->data + oldSize;
    if (p != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x00) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x04) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x08) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x0c) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x10) = 0xff7fffff;
        *reinterpret_cast<uint32_t*>(p + 0x14) = 0xff7fffff;
    }
    uint8_t* q = obj->data + obj->offset120;
    AITimer_LoadGame(q, src);
    AITimer_LoadGame(q + 8, src);
    AITimer_LoadGame(q + 0x10, src);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGunSuppressiveBurstFire

// @f4 0x140898c00
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGunSuppressiveFire {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void AITimer_LoadGame(void* dst, void* src);

struct Buffer {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGunSuppressiveFire(void* self, Buffer* buf, void* src)
{
    uint32_t newSize = buf->size + 8;
    CombatBehaviorStack_CheckBuffer(buf, newSize);
    uint32_t oldSize = buf->size;
    buf->size = newSize;
    uint8_t* p = buf->data + oldSize;
    if (p != nullptr) {
        *(uint32_t*)p = 0xff7fffff;
        *(uint32_t*)(p + 4) = 0xff7fffff;
    }
    void* dst = buf->data + buf->unk120;
    AITimer_LoadGame(dst, src);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGunSuppressiveFire

// @f4 0x140898c60
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGunSuppressiveFireCharge {
// src: PDB 1.10.155
struct AITimer
{
    float fStartTime;
    float fTargetTime;
};

// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
    unsigned char StackFrameArray[0x110];
    unsigned int uiStackPosition;
};

void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* stack, unsigned int newSize);
void AITimer_LoadGame(AITimer* timer, void* buffer);

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorGunSuppressiveFireCharge>::LoadGame  // src: PDB 1.10.155
void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGunSuppressiveFireCharge(void* aThis, CombatBehaviorThread* apThread, void* apLoadGameBuffer)
{
    unsigned int v5 = apThread->Stack.uiSize + 16;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, v5);
    unsigned int uiSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = v5;
    unsigned char* v7 = apThread->Stack.pBuffer + uiSize;
    if (v7 != nullptr)
    {
        AITimer* timers = (AITimer*)v7;
        timers[0].fStartTime = -FLT_MAX;
        timers[0].fTargetTime = -FLT_MAX;
        timers[1].fStartTime = -FLT_MAX;
        timers[1].fTargetTime = -FLT_MAX;
    }
    AITimer* v8 = (AITimer*)(apThread->Stack.pBuffer + apThread->uiStackPosition);
    AITimer_LoadGame(v8, apLoadGameBuffer);
    AITimer_LoadGame(v8 + 1, apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorGunSuppressiveFireCharge

// @f4 0x140898ce0
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextGun {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorContextGun(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorContextGun(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor(&local);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)arg2)->value < total)
            ((ShapeOwner*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorContextGun

// @f4 0x140898ec0
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextGun {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextGun();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_CombatBehaviorContextGun;
extern uint32_t BSTSingletonImplicit_local_static_guard_CombatBehaviorContextGun;
extern SingletonArray BSTSingletonImplicit_instance_CombatBehaviorContextGun;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextGun;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_CombatBehaviorContextGun, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_CombatBehaviorContextGun;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_CombatBehaviorContextGun & 1)) {
        BSTSingletonImplicit_local_static_guard_CombatBehaviorContextGun |= 1;
        BSTSingletonImplicit_instance_CombatBehaviorContextGun.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorContextGun);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_CombatBehaviorContextGun = 2;
    }
    return &BSTSingletonImplicit_instance_CombatBehaviorContextGun;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorContextGun

// @f4 0x1408990c0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_SaveGame {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorContextGun_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorContextGun_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_SaveGame

// @f4 0x1408990e0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_IndexChildSelector {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_IndexChildSelector()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_IndexChildSelector

// @f4 0x1408990f0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorLoopFallbackSelector {
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorLoopFallbackSelector(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value151 = *reinterpret_cast<const uint32_t*>(arg3 + 0x14);
    const uint32_t value191 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(static_cast<uint64_t>(value191) + value251 + 0x4);
    const uint32_t value381 = *reinterpret_cast<const uint32_t*>(arg3 + 0x10);
    if (!((value151 + 4) <= value381)) {
        BGSSaveGameBuffer_ExpandBuffer(arg3, (value151 + 4));
    }
    const uint32_t value541 = *reinterpret_cast<const uint32_t*>(arg3 + 0x14);
    const uint64_t value571 = *reinterpret_cast<const uint64_t*>(arg3 + 0x8);
    *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value541) + value571) = value281;
    *reinterpret_cast<uint32_t*>(arg3 + 0x14) = (value151 + 4);
    return value571;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorLoopFallbackSelector

// @f4 0x140899150
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_SaveGame {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void AITimer_SaveGame(void* part, void* argument);  // handles one part

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Hands each of the
// marked entry's three pointer-sized parts and the argument to 0x140e8f060.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_SaveGame(void* owner, EntryByteStack* stack, void* argument)
{
    char* entry = stack->data + stack->markOffset;
    AITimer_SaveGame(entry, argument);
    AITimer_SaveGame(entry + 8, argument);
    AITimer_SaveGame(entry + 0x10, argument);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_SaveGame

// @f4 0x1408991a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void AITimer_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    AITimer_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_SaveGame

// @f4 0x1408991c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_SaveGame {
struct Object
{
    uint8_t* unknown000;
    uint8_t unknown008[0x118];
    uint32_t unknown120;
};

void AITimer_SaveGame(uint8_t* address, uint8_t* buffer);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_SaveGame(uint8_t* object, Object* source, uint8_t* buffer)
{
    uint32_t index = source->unknown120;
    uint8_t* first = source->unknown000 + index;
    AITimer_SaveGame(first, buffer);
    AITimer_SaveGame(first + 8, buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_SaveGame

// @f4 0x140899200
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_SaveGame

// @f4 0x140899210
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGunReloadBehindCover {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorGunReloadBehindCover_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGunReloadBehindCover(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorGunReloadBehindCover_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGunReloadBehindCover

// @f4 0x140899230
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGunSuppressiveBurstFire {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void AITimer_SaveGame(void* part, void* argument);  // handles one part

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Hands each of the
// marked entry's three pointer-sized parts and the argument to 0x140e8f060.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGunSuppressiveBurstFire(void* owner, EntryByteStack* stack, void* argument)
{
    char* entry = stack->data + stack->markOffset;
    AITimer_SaveGame(entry, argument);
    AITimer_SaveGame(entry + 8, argument);
    AITimer_SaveGame(entry + 0x10, argument);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGunSuppressiveBurstFire

// @f4 0x140899280
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGunSuppressiveFire {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void AITimer_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGunSuppressiveFire(Context* context, Blob* blob, Arg* arg)
{
    AITimer_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGunSuppressiveFire

// @f4 0x1408992a0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGunSuppressiveFireCharge {
void AITimer_SaveGame(void* apThis, void* apArg);

void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGunSuppressiveFireCharge(void* apThis, char* apStack, void* apArg)
{
	char* pValue = *reinterpret_cast<char**>(apStack) + *reinterpret_cast<unsigned int*>(apStack + 0x120);
	AITimer_SaveGame(pValue, apArg);
	AITimer_SaveGame(pValue + 8, apArg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorGunSuppressiveFireCharge

// @f4 0x1408992e0
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextGun {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorContextGun(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorContextGun(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_2(stream, stream->position - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorContextGun

// @f4 0x140899400
namespace ns_CombatBehaviorLoopFallbackSelector_NextChildSelector_Update {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object this test reads (+0x148).
struct ThreadStateMode {
    char unk000[0x148];
    uint32_t mode;  // 148
};

void CombatBehaviorThread_SetFailed(ThreadState* state, bool flag);  // the first step
void CombatBehaviorThread_Restart(ThreadState* state);  // the step outside mode 1
void CombatBehaviorFallbackSelector_NextChildSelector_Enter(void* object);  // the follow-up in mode 1

// src: reasoned name (one instance of a template). In mode 1 runs the first step (false) and hands the object to
// 0x14086ed10; otherwise runs the second step on the state.
void CombatBehaviorLoopFallbackSelector_NextChildSelector_Update(void* object)
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    if (reinterpret_cast<ThreadStateMode*>(state)->mode != 1) {
        CombatBehaviorThread_Restart(state);
    } else {
        CombatBehaviorThread_SetFailed(state, false);
        CombatBehaviorFallbackSelector_NextChildSelector_Enter(object);
    }
}
}   // namespace ns_CombatBehaviorLoopFallbackSelector_NextChildSelector_Update

// @f4 0x140899450
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_IndexChildSelector {
// src: RTTI (CombatBehaviorThread appears in the RTTI type names of CombatBehaviorMemberFunc<CombatBehaviorThread, ...>)
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update_IndexChildSelector()
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_IndexChildSelector

// @f4 0x140899480
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorLoopFallbackSelector {
// CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorLoopFallbackSelector: looks at the record at a byte buffer's current offset: when the thread's current context is in state
// 1 it runs CombatBehaviorThread_SetFailed on the context and hands the record to CombatBehaviorFallbackSelector_NextChildSelector_Enter, otherwise it runs CombatBehaviorThread_Restart on
// the context. The context is a thread-local placeholder global; the buffer, the context and the caller are private
// stand-ins in own words.

struct ThreadContext
{
    uint8_t unknown000[0x148];
    int32_t state;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

struct RecordBuffer
{
    uint8_t* data;
    uint8_t unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorThread_SetFailed(ThreadContext* context, bool flag);
void CombatBehaviorThread_Restart(ThreadContext* context);
void CombatBehaviorFallbackSelector_NextChildSelector_Enter(void* record);

struct RecordVisitor
{
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorLoopFallbackSelector(RecordBuffer* buffer);
};

void RecordVisitor::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorLoopFallbackSelector(RecordBuffer* buffer)
{
    void* record = buffer->data + buffer->offset;
    ThreadContext* context = CombatBehaviorController_pCurrentThread;
    if (context->state != 1)
    {
        CombatBehaviorThread_Restart(context);
    }
    else
    {
        CombatBehaviorThread_SetFailed(context, false);
        CombatBehaviorFallbackSelector_NextChildSelector_Enter(record);
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorLoopFallbackSelector

// @f4 0x1408994e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGunBurstFire_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_Update(BehaviorThread* thread)
{
    CombatBehaviorGunBurstFire_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_Update

// @f4 0x1408994f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGunFire_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_Update(BehaviorThread* thread)
{
    CombatBehaviorGunFire_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_Update

// @f4 0x140899500
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGunFireCharge_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_Update(BehaviorThread* thread)
{
    CombatBehaviorGunFireCharge_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_Update

// @f4 0x140899510
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGunReload_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_Update(BehaviorThread* thread)
{
    CombatBehaviorGunReload_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_Update

// @f4 0x140899520
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorGunReloadBehindCover {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGunReloadBehindCover_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorGunReloadBehindCover(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorGunReloadBehindCover(BehaviorThread* thread)
{
    CombatBehaviorGunReloadBehindCover_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorGunReloadBehindCover

// @f4 0x140899530
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorGunSuppressiveBurstFire {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorGunBurstFire_Update(unsigned __int64, Ptr*);
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorGunSuppressiveBurstFire(int, Ptr* p) { CombatBehaviorGunBurstFire_Update(p->m_off + p->m_base, p); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorGunSuppressiveBurstFire

// @f4 0x140899540
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunSuppressiveFire_Update {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorGunFire_Update(unsigned __int64, Ptr*);
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunSuppressiveFire_Update(int, Ptr* p) { CombatBehaviorGunFire_Update(p->m_off + p->m_base, p); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunSuppressiveFire_Update

// @f4 0x140899550
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorGunSuppressiveFireCharge {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorGunFireCharge_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorGunSuppressiveFireCharge(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorGunSuppressiveFireCharge(BehaviorThread* thread)
{
    CombatBehaviorGunFireCharge_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorGunSuppressiveFireCharge

// @f4 0x140899560
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextGun {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

void CombatBehaviorContextGun_Update(void* argument);  // the call made with the state installed

// src: reasoned name (one instance of a template; the first parameter is unused). Installs the given state object
// for this thread, calls 0x14088e990 with the argument and puts the previous state back.
void CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextGun(void* owner, ThreadState* state, void* argument)
{
    ThreadState* saved = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = state;
    CombatBehaviorContextGun_Update(argument);
    CombatBehaviorController_pCurrentThread = saved;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextGun

// @f4 0x1408995b0
namespace ns_CombatBehaviorChildSelector_IndexChildSelector_Validate {
bool CombatBehaviorNode_Validate(void* apThis);
bool IndexChildSelector_Validate(void* apThis);

bool CombatBehaviorChildSelector_IndexChildSelector_Validate(void* apThis)
{
	bool bA = CombatBehaviorNode_Validate(apThis);
	if (!IndexChildSelector_Validate(apThis))
		bA = false;
	return bA;
}
}   // namespace ns_CombatBehaviorChildSelector_IndexChildSelector_Validate

// @f4 0x1408995f0
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_Actor {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_Actor(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_Actor(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorFunc1_bool_float_Actor

// @f4 0x140899600
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextGun {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextGun(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextGun(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextGun

// @f4 0x140899610
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_Validate {
// src: reasoned name. A record whose 32-bit field at +0x20 holds its state.
struct StateRecord {
    char unk00[0x20];
    uint32_t state;  // 20
};

// src: reasoned name (one instance of a filter functor template). Whether the record's state is 1; the functor
// itself is unused.
struct StateIsOneFilter {
    bool CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_Validate(const StateRecord* record) const;
};

bool StateIsOneFilter::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_Validate(const StateRecord* record) const
{
    return record->state == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextGun_Validate

// @f4 0x140899620
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_IndexChildSelector {
// CombatBehaviorTreeNodeObjectBase_Validate_IndexChildSelector: a filter's test of an object: true when both CombatBehaviorNode_Validate and IndexChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool IndexChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate_IndexChildSelector(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate_IndexChildSelector(TestedObject* object)
{
    bool accepted = CombatBehaviorNode_Validate(object);
    if (!IndexChildSelector_Validate(object))
        accepted = false;
    return accepted;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_IndexChildSelector

// @f4 0x140899660
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorLoopFallbackSelector {
extern void CombatBehaviorNode_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorLoopFallbackSelector(void*, void* value)
{
    CombatBehaviorNode_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorLoopFallbackSelector

// @f4 0x140899670
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunBurstFire_Validate

// @f4 0x140899680
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_Validate

// @f4 0x140899690
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFireCharge_Validate

// @f4 0x1408996a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_Validate {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_Validate(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunReload_Validate

// @f4 0x1408996b0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGunReloadBehindCover {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGunReloadBehindCover(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGunReloadBehindCover

// @f4 0x1408996c0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGunSuppressiveBurstFire {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGunSuppressiveBurstFire(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGunSuppressiveBurstFire

// @f4 0x1408996d0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGunSuppressiveFire {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGunSuppressiveFire(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGunSuppressiveFire

// @f4 0x1408996e0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGunSuppressiveFireCharge {
extern void CombatBehaviorAction_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGunSuppressiveFireCharge(void*, void* value)
{
    CombatBehaviorAction_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorGunSuppressiveFireCharge

// @f4 0x142a71830
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedGun {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedGun();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedGun() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedGun);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedGun

// @f4 0x142a71860
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorRangedGun {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorRangedGun()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorRangedGun

// @f4 0x142a71870
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGun {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGun();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGun()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGun);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGun

// @f4 0x142a71880
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGun {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGun();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGun()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGun);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGun

// @f4 0x142a71890
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGun {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGun();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGun()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGun);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGun

// @f4 0x142a718a0
namespace ns_init_CombatEventT_CombatAnimationEvent_uiEventID {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatAnimationEvent_uiEventID;

void init_CombatEventT_CombatAnimationEvent_uiEventID()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatAnimationEvent_uiEventID = value;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value + 1;
}
}   // namespace ns_init_CombatEventT_CombatAnimationEvent_uiEventID

// @f4 0x142a718c0
namespace ns_init_DEG_15_CombatBehaviorRangedGun {
extern float DEG_1_CombatBehaviorRangedGun;
extern float real_41700000;
extern float DEG_15_CombatBehaviorRangedGun;

void init_DEG_15_CombatBehaviorRangedGun()
{
	DEG_15_CombatBehaviorRangedGun = real_41700000 * DEG_1_CombatBehaviorRangedGun;
}
}   // namespace ns_init_DEG_15_CombatBehaviorRangedGun

// @f4 0x142a718e0
namespace ns_init_DEG_180_CombatBehaviorRangedGun {
extern float DEG_1_CombatBehaviorRangedGun;
extern float real_43340000;
extern float DEG_180_CombatBehaviorRangedGun;

void init_DEG_180_CombatBehaviorRangedGun()
{
	DEG_180_CombatBehaviorRangedGun = real_43340000 * DEG_1_CombatBehaviorRangedGun;
}
}   // namespace ns_init_DEG_180_CombatBehaviorRangedGun

// @f4 0x142a71900
namespace ns_init_DEG_1_CombatBehaviorRangedGun {
extern float DEG_TO_RAD_CombatBehaviorRangedGun;
extern float DEG_1_CombatBehaviorRangedGun;

void init_DEG_1_CombatBehaviorRangedGun()
{
    DEG_1_CombatBehaviorRangedGun = DEG_TO_RAD_CombatBehaviorRangedGun;
}
}   // namespace ns_init_DEG_1_CombatBehaviorRangedGun

// @f4 0x142a71920
namespace ns_init_DEG_45_CombatBehaviorRangedGun {
extern float DEG_1_CombatBehaviorRangedGun;
extern float real_42340000;
extern float DEG_45_CombatBehaviorRangedGun;

void init_DEG_45_CombatBehaviorRangedGun()
{
	DEG_45_CombatBehaviorRangedGun = real_42340000 * DEG_1_CombatBehaviorRangedGun;
}
}   // namespace ns_init_DEG_45_CombatBehaviorRangedGun

// @f4 0x142a71940
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorRangedGun {
extern unsigned char EmptyIdentifierSC_CombatBehaviorRangedGun[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorRangedGun()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorRangedGun, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorRangedGun

// @f4 0x142a71950
namespace ns_init_GunTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeGun {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeGun GunTree;
// vtable of CombatBehaviorTreeGun (src: RTTI)
extern const void* const CombatBehaviorTreeGun_vftable[];
// tree name "Gun"
extern const char str_Gun[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_GunTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Gun": dynamic initializer of the global CombatBehaviorTreeGun
void InitCombatBehaviorTreeGun()
{
    CombatBehaviorTree_ctor(&GunTree, str_Gun);
    GunTree.vtable = CombatBehaviorTreeGun_vftable;
    atexit_atonexit(atexit_GunTree);
}
}   // namespace ns_init_GunTree

// @f4 0x142a71990
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedGun {
extern float fHk2BSScaleSC_CombatBehaviorRangedGun;
extern float fBS2HkScaleSC_CombatBehaviorRangedGun;

float init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedGun()
{
    fBS2HkScaleSC_CombatBehaviorRangedGun = 1.0f / fHk2BSScaleSC_CombatBehaviorRangedGun;
    return 1.0f / fHk2BSScaleSC_CombatBehaviorRangedGun;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedGun

// @f4 0x142a719b0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedGun {
extern float DEG_15_CombatBehaviorRangedGun;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorRangedGun;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedGun()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorRangedGun = DEG_15_CombatBehaviorRangedGun;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedGun

// @f4 0x142a719d0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedGun {
extern float DEG_1_CombatBehaviorRangedGun;
extern float fSmallAngleS_CombatBehaviorRangedGun;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedGun()
{
    fSmallAngleS_CombatBehaviorRangedGun = DEG_1_CombatBehaviorRangedGun;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedGun

// @f4 0x142a719f0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedGun {
extern float DEG_1_CombatBehaviorRangedGun;
extern float fSmallAngleSpeedS_CombatBehaviorRangedGun;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedGun()
{
    fSmallAngleSpeedS_CombatBehaviorRangedGun = DEG_1_CombatBehaviorRangedGun;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedGun

// @f4 0x142a71a10
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedGun {
extern float fBS2HkScaleSC_CombatBehaviorRangedGun;
extern float vBS2HkScaleSC_CombatBehaviorRangedGun;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorRangedGun;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorRangedGun;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedGun()
{
	vBS2HkScaleSC_CombatBehaviorRangedGun = fBS2HkScaleSC_CombatBehaviorRangedGun;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorRangedGun = fBS2HkScaleSC_CombatBehaviorRangedGun;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorRangedGun = fBS2HkScaleSC_CombatBehaviorRangedGun;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedGun

// @f4 0x142a71a40
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedGun {
extern float fHk2BSScaleSC_CombatBehaviorRangedGun;
extern float vHk2BSScaleSC_CombatBehaviorRangedGun;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorRangedGun;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorRangedGun;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedGun()
{
	vHk2BSScaleSC_CombatBehaviorRangedGun = fHk2BSScaleSC_CombatBehaviorRangedGun;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorRangedGun = fHk2BSScaleSC_CombatBehaviorRangedGun;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorRangedGun = fHk2BSScaleSC_CombatBehaviorRangedGun;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedGun

// @f4 0x142bc53c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedGun {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedGun

// @f4 0x142bc5420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGun {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGun()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorRangedGun

// @f4 0x142bc5430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGun {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGun()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorRangedGun

// @f4 0x142bc5440
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGun {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGun()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorRangedGun

// @f4 0x142bc5450
namespace ns_atexit_GunTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char GunTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_GunTree() { CombatBehaviorTree_dtor(&GunTree); }
}   // namespace ns_atexit_GunTree

// @f4 0x142bc5460
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextGun {
void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

struct Array : BSTArrayHeapAllocator, BSTArrayBase
{
    void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(uint32_t first, uint32_t count); // destroys a range of elements
};

extern Array BSTSingletonImplicit_instance_CombatBehaviorContextGun;

// Static destructor of the array: destroys the elements and frees the storage.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextGun()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextGun.data)
    {
        BSTSingletonImplicit_instance_CombatBehaviorContextGun.BSTArray_DestructItems_CombatStaticBlackboardMemberBase(0, BSTSingletonImplicit_instance_CombatBehaviorContextGun.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextGun.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextGun.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextGun);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextGun);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextGun

// @f4 0x142bc54c0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_Actor {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_Actor;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_Actor() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_Actor); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorFunc1_bool_float_Actor

// @f4 0x142bc54d0
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGun {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGun;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGun() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGun); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextGun

// @f4 0x142bc54e0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_IndexChildSelector {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_IndexChildSelector;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_IndexChildSelector() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_IndexChildSelector); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_IndexChildSelector

// @f4 0x142bc54f0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoopFallbackSelector {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoopFallbackSelector;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoopFallbackSelector() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoopFallbackSelector); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLoopFallbackSelector

// @f4 0x142bc5500
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunBurstFire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunBurstFire;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunBurstFire() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunBurstFire); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunBurstFire

// @f4 0x142bc5510
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFire() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorGunFire_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFire

// @f4 0x142bc5520
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFireCharge {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFireCharge;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFireCharge() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFireCharge); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunFireCharge

// @f4 0x142bc5530
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReload {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReload;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReload() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReload); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReload

// @f4 0x142bc5540
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReloadBehindCover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReloadBehindCover;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReloadBehindCover() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReloadBehindCover); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunReloadBehindCover

// @f4 0x142bc5550
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveBurstFire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveBurstFire;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveBurstFire() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveBurstFire); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveBurstFire

// @f4 0x142bc5560
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFire {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFire;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFire() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFire); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFire

// @f4 0x142bc5570
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFireCharge {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFireCharge;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFireCharge() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFireCharge); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorGunSuppressiveFireCharge
