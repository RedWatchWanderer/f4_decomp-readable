// Functions of game/ai/combat/CombatBehaviorRangedBow in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <stdint.h>
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <new>

// @f4 0x141188350
namespace ns_lambda_3763db3e_ctor_CombatBehaviorRangedBow {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_CombatBehaviorRangedBow(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_CombatBehaviorRangedBow

// @f4 0x141188370
namespace ns_lambda_3763db3e_operator_call_CombatBehaviorRangedBow {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_CombatBehaviorRangedBow(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_CombatBehaviorRangedBow(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_CombatBehaviorRangedBow

// @f4 0x1411883b0
namespace ns_lambda_3917b636_ctor_CombatBehaviorRangedBow {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_CombatBehaviorRangedBow(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_CombatBehaviorRangedBow

// @f4 0x1411883c0
namespace ns_lambda_3917b636_operator_call_CombatBehaviorRangedBow {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_CombatBehaviorRangedBow(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CombatBehaviorRangedBow

// @f4 0x141188410
namespace ns_lambda_4b841932_operator_call_CombatBehaviorRangedBow {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_CombatBehaviorRangedBow(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_CombatBehaviorRangedBow

// @f4 0x141188460
namespace ns_CombatBehaviorContextBow_ctor_void {
struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};
void CombatStaticBlackboard_ctor_CombatBehaviorRangedBow(Object* apThis);

Object* CombatBehaviorContextBow_ctor_void(Object* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorRangedBow(apThis);
	apThis->u0 = 0;
	apThis->u8 = 0xffffffff;
	return apThis;
}
}   // namespace ns_CombatBehaviorContextBow_ctor_void

// @f4 0x141188490
namespace ns_CombatBehaviorContextBow_ctor_CombatInventoryItem {
class NiAVObject;
class BGSEquipSlot;
class BGSEquipIndex {
public:
  unsigned index;
  BGSEquipIndex() : index(~0u) {}
};
class BSHandleRefObject : public NiRefObject {
public:
  void release() {
    if (!(_InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount)) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSEquipIndex GetEquipIndex(const BGSEquipSlot *) const;
};
class Actor : public TESObjectREFR {
public:
  NiAVObject *GetFireNode(BGSEquipIndex) const;
};

class CombatState;
class CombatController {
public:
  char behaviorState[0x48];
  CombatState *pCombatState;
  char steering[0x18];
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
struct CombatBehaviorController {
  char state[0x68];
  CombatController *pCombatController;
};
struct CombatBehaviorThread {
  char executionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *CombatBehaviorController_pCurrentThread;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->release();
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
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                              NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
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
  ActorSource(Actor *ptr, ActorHandle h) throw() : direct(ptr), handle(ptr ? BSUntypedPointerHandle_21_5_hNull : h) {}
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

extern float AITimer_fTimer;
extern const float fCombatRangedBowAimVariance_uValue_str;
class TESAmmo;
class BGSProjectile;
class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData();
  long refs;
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  TBO_InstanceData *spInstanceData;
  BGSObjectInstance(const BGSObjectInstance &);
};
class CombatInventoryItem {
public:
  struct Methods {
    void *slots[6];
    float (*GetMaxRange)(const CombatInventoryItem *);
  } *methods;
  unsigned referenceCount, itemID;
  BGSObjectInstance Item;
  float fScore;
  unsigned Flags;
  const BGSEquipSlot *Slot;
};
class CombatInventoryItemRanged : public CombatInventoryItem {
public:
  TESAmmo *QAmmo() const;
};
class CombatAimController : public NiRefObject {
public:
  enum PRIORITY { kBowPriority = 4 };
  char targetingState[0x20];
  unsigned uiOwnerID, Flags;
  void SetOwnerID(const BGSObjectInstance &item, BGSEquipIndex equip) {
    uiOwnerID = (item.pObject ? item.pObject->iFormID << 8 : 0) | equip.index;
  }
  struct Timer {
    float fStartTime, fTargetTime;
    bool Expired() const { return AITimer_fTimer - fStartTime >= fTargetTime; }
  } UpdateTimer;
};
class CombatProjectileAimController : public CombatAimController {
public:
  char projectileData[0x74];
  float fAimVariance;
  char fireNodeState[0x18];
  CombatProjectileAimController(CombatController *, BGSProjectile *, const BGSObjectInstance &,
                                NiAVObject *, float, PRIORITY);
  void *operator new(size_t, void *memory) { return memory; }
  void operator delete(void *, void *) {}
  struct Methods {
    void *preceding[13];
    void (*Update)(CombatProjectileAimController *);
  };
  void release() { DecRefCount(); }
  void Update() { (*reinterpret_cast<Methods **>(this))->Update(this); }
  bool CanUpdate() const {
    return (static_cast<unsigned char>(~static_cast<unsigned char>(Flags >> 1)) & 1) != 0;
  }
};
class TESObjectWEAP : public TESForm {
public:
  struct InstanceData : TBO_InstanceData {};
  BGSProjectile *GetProjectile(const TESAmmo *, const InstanceData *) const;
};
class CombatBehaviorContextBow;
class CombatBehaviorContextBase;
template <class Context, class Base> class CombatBehaviorStaticBlackboardBase {};
template <class B> class CombatStaticBlackboard {
public:
  CombatStaticBlackboard();
};
template <class Context>
class CombatBehaviorContext
    : public CombatStaticBlackboard<
          CombatBehaviorStaticBlackboardBase<Context, CombatBehaviorContextBase>> {};
class CombatBehaviorContextBow : public CombatBehaviorContext<CombatBehaviorContextBow> {
public:
  NiPointer<CombatProjectileAimController> spAimController;
  BGSEquipIndex EquipIndex;
  CombatBehaviorContextBow(const CombatInventoryItem *) throw();
};

// src: PC_PDB_2019 0x141188490
CombatBehaviorContextBow::CombatBehaviorContextBow(const CombatInventoryItem *apEquippedItem) throw() {

  CombatController *combat = CombatBehaviorController_pCurrentThread->pController->pCombatController;
  ActorRef spattacker(ActorSource(combat->spCachedAttacker, ActorHandle(combat->hAttacker)));

  BGSObjectInstance item(apEquippedItem->Item);
  TBO_InstanceData *retainedData = item.spInstanceData;
  if (retainedData && !_InterlockedDecrement(&retainedData->refs))
    delete retainedData;
  Actor *attacker = spattacker.actor;
  TESObjectWEAP::InstanceData *instanceData =
      static_cast<TESObjectWEAP::InstanceData *>(item.spInstanceData);
  EquipIndex = attacker->GetEquipIndex(apEquippedItem->Slot);
  TESAmmo *ammo = static_cast<const CombatInventoryItemRanged *>(apEquippedItem)->QAmmo();
  BGSProjectile *projectile =
      static_cast<TESObjectWEAP *>(item.pObject)->GetProjectile(ammo, instanceData);
  if (ammo && projectile) {
    void *memory = MemoryManager::Instance().Allocate(sizeof(CombatProjectileAimController), 0, false);
    CombatProjectileAimController *controller;
    if (memory) {
      CombatController *owner = CombatBehaviorController_pCurrentThread->pController->pCombatController;
      BGSEquipIndex index = EquipIndex;
      float range = apEquippedItem->methods->GetMaxRange(apEquippedItem);
      NiAVObject *fireNode = attacker->GetFireNode(index);
      controller = new (memory) CombatProjectileAimController(owner, projectile, item, fireNode, range,
                                                              CombatAimController::kBowPriority);
    } else
      controller = 0;
    spAimController.Set(controller);
    CombatProjectileAimController *aim = spAimController.ptr;
    aim->SetOwnerID(item, EquipIndex);
    spAimController.ptr->fAimVariance = fCombatRangedBowAimVariance_uValue_str;
    if (spAimController.ptr->UpdateTimer.Expired() && spAimController.ptr->CanUpdate())
      spAimController.ptr->Update();
  }
}
}   // namespace ns_CombatBehaviorContextBow_ctor_CombatInventoryItem

// @f4 0x1411889b0
namespace ns_CombatBehaviorContextBow_ReleaseBow {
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

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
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

// src: PC_PDB_2019 (BGSEquipIndex)
struct BGSEquipIndex
{
    unsigned int uiIndex;
};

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
        ANIM_RELEASE_BOW = 10
    };

    __declspec(noalias) static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData) throw();
};

// src: PC_PDB_2019 (CombatProjectileAimController::StartFiring)
class CombatProjectileAimController
{
public:
    void StartFiring() throw();
};

// src: PC_PDB_2019 (CombatBehaviorContextBow, 16 bytes)
class CombatBehaviorContextBow
{
public:
    bool ReleaseBow();

    NiPointer<CombatProjectileAimController> spAimController;   // 0x00
    BGSEquipIndex EquipIndex;                                   // 0x08
};

// Plays the attacker's bow release and, when it plays, starts the aim controller firing.
// src: PC_PDB_2019 0x1411889b0
bool CombatBehaviorContextBow::ReleaseBow()
{
    CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pController->GetAttacker());
    const bool bReleased = CombatAnimation::Execute(spattacker.pActor, CombatAnimation::ANIM_RELEASE_BOW, EquipIndex);
    if (bReleased && spAimController)
        spAimController->StartFiring();
    return bReleased;
}
}   // namespace ns_CombatBehaviorContextBow_ReleaseBow

// @f4 0x141188ab0
namespace ns_CombatBehaviorContextBow_LowerBow {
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
        ANIM_LOWER_BOW = 11
    };

    __declspec(noalias) static bool Execute(Actor* apActor, ANIM aeAnim, ActionInput::Data aData) throw();
};

// src: PC_PDB_2019 (CombatProjectileAimController: its flags at 0x34)
class CombatProjectileAimController
{
public:
    // Stops drawing and firing.
    void StopFiring() { uiFlags &= ~0x140u; }

    char cData[0x34];
    unsigned int uiFlags;   // 0x34
};

// src: PC_PDB_2019 (CombatBehaviorContextBow, 16 bytes)
class CombatBehaviorContextBow
{
public:
    void LowerBow();

    NiPointer<CombatProjectileAimController> spAimController;   // 0x00
    BGSEquipIndex EquipIndex;                                   // 0x08
};

// Stops the aim controller drawing and firing, and lowers the attacker's bow while it is drawn.
// src: PC_PDB_2019 0x141188ab0
void CombatBehaviorContextBow::LowerBow()
{
    if (spAimController)
        spAimController->StopFiring();
    CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pController->GetAttacker());
    if (spattacker.pActor)
    {
        const ATTACK_STATE_ENUM eState = spattacker->GetAttackState(EquipIndex);
        if (eState >= ATTACK_STATE_BOW_ATTACHED && eState <= ATTACK_STATE_BOW_RELEASING)
            CombatAnimation::Execute(spattacker.pActor, CombatAnimation::ANIM_LOWER_BOW, EquipIndex);
    }
}
}   // namespace ns_CombatBehaviorContextBow_LowerBow

// @f4 0x141188bf0
namespace ns_CombatBehaviorContextBow_SaveGame {
// CombatBehaviorContextBow_SaveGame: saves the record: the base part, the member at +8, then registers the object
// at +0 with the stream.

struct SaveStream
{
    void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* a_object);
};

struct SavedMember
{
    void BGSEquipIndex_SaveGame(SaveStream* a_stream);
};

struct SavedRecord
{
    void CombatBehaviorContextBow_SaveGame(SaveStream* a_stream);
    void CombatStaticBlackboard_SaveGame_CombatBehaviorRangedBow(SaveStream* a_stream);

    void* object;
    SavedMember member;
};

void SavedRecord::CombatBehaviorContextBow_SaveGame(SaveStream* a_stream)
{
    CombatStaticBlackboard_SaveGame_CombatBehaviorRangedBow(a_stream);
    member.BGSEquipIndex_SaveGame(a_stream);
    a_stream->CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(object);
}
}   // namespace ns_CombatBehaviorContextBow_SaveGame

// @f4 0x141188c30
namespace ns_CombatBehaviorContextBow_LoadGame {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void IncRefCount() { _InterlockedIncrement(&m_refCount); }

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	NiPointer& operator=(T* a_object)
	{
		T* old = m_object;
		if (old != a_object) {
			if (a_object) {
				a_object->IncRefCount();
			}
			m_object = a_object;
			if (old) {
				old->DecRefCount();
			}
		}
		return *this;
	}

	T* m_object;
};

class BGSLoadGameBuffer;

// src: symbol map (the callee's real name and signature)
void LoadFourByteField(unsigned int& a_field, BGSLoadGameBuffer* a_buffer);
NiRefObject* CombatObjectT_Load_CombatObject(BGSLoadGameBuffer* a_buffer);

class LoadedObject;

void CombatStaticBlackboard_LoadGame_CombatBehaviorRangedBow(LoadedObject* a_object, BGSLoadGameBuffer* a_buffer);

// Loads the first part through CombatStaticBlackboard_LoadGame_CombatBehaviorRangedBow, then the four-byte field at +8 and the object pointer at +0.
class LoadedObject
{
public:
	void CombatBehaviorContextBow_LoadGame(BGSLoadGameBuffer* a_buffer);

	NiPointer<NiRefObject> m_object;  // 00
	unsigned int           m_value;   // 08
};

void LoadedObject::CombatBehaviorContextBow_LoadGame(BGSLoadGameBuffer* a_buffer)
{
	CombatStaticBlackboard_LoadGame_CombatBehaviorRangedBow(this, a_buffer);
	LoadFourByteField(m_value, a_buffer);
	m_object = CombatObjectT_Load_CombatObject(a_buffer);
}
}   // namespace ns_CombatBehaviorContextBow_LoadGame

// @f4 0x1411891d0
namespace ns_CombatBehaviorBowAttack_SaveGame {
void AITimer_SaveGame(void* apThis);
void AITimeStamp_SaveGame(void* apThis, void* apArg);

void CombatBehaviorBowAttack_SaveGame(char* apThis, void* apArg)
{
	AITimer_SaveGame(apThis);
	AITimeStamp_SaveGame(apThis + 8, apArg);
}
}   // namespace ns_CombatBehaviorBowAttack_SaveGame

// @f4 0x141189210
namespace ns_CombatBehaviorBowAttack_LoadGame {
void AITimer_LoadGame(void* apThis);
void AITimeStamp_LoadGame(void* apThis, void* apArg);

void CombatBehaviorBowAttack_LoadGame(char* apThis, void* apArg)
{
	AITimer_LoadGame(apThis);
	AITimeStamp_LoadGame(apThis + 8, apArg);
}
}   // namespace ns_CombatBehaviorBowAttack_LoadGame

// @f4 0x141189250
namespace ns_CombatBehaviorTreeBow_Initialize {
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
void BSFixedString_operator_assign_BSFixedString_2(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false));
}


class Actor;
class EquipContext;
struct InventoryItem;
struct Attacker {};
struct ChanceExpression { float (*evaluate)(const Actor*); Attacker attacker; };
struct RandomExpression { bool (*test)(float); ChanceExpression input; };
struct RandomNode : TreeNode { RandomExpression chance; bool enabled; };
struct IdleNode : TreeNode { float duration; };
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
bool RandomBoolChance_float(float chance);
const InventoryItem* CombatBehaviorEquipContext_QEquippedItem(EquipContext*);
float CombatAIFormulas_CalcRangedBowAttackChance(const Actor*);
extern const char CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_vftable;
extern const char CombatBehaviorTreeConditionalNode_vftable_8;
extern const char CombatBehaviorTreeNodeObject_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
extern const char CombatBehaviorTreeCreateContextNode1_vftable_6;

void CombatBehaviorTreeBow_Initialize(BehaviorTree* tree)
{
    IdleNode* idle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
        storage->duration = 0.25f;
        idle = storage;
    } else {
        idle = 0;
    }
    TreeNode* attack;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_vftable;
        attack = storage;
    } else {
        attack = 0;
    }
    ChanceExpression chance;
    chance.evaluate = CombatAIFormulas_CalcRangedBowAttackChance;
    RandomExpression condition = { RandomBoolChance_float, chance };
    RandomNode* random;
    if (RandomNode* storage = AllocateNode<RandomNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeConditionalNode_vftable_8;
        storage->chance = condition;
        storage->enabled = true;
        random = storage;
    } else {
        random = 0;
    }
    char label[260];
    FormatTextBuffer(label, sizeof(label), "RandomNode - %s", "Bow Attack");
    FixedString labelText;
    BSFixedString_operator_assign_BSFixedString_2(&random->name, BSFixedString_ctor_char(&labelText, label));
    BSFixedString_dtor(&labelText);
    CombatBehaviorTreeNode_AddChild(random, attack);
    TreeBranch attackBranch;
    CombatBehaviorTree_AddNode(&attackBranch, "Bow Attack", attack);
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeNode* repeat;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
        repeat = storage;
    } else {
        repeat = 0;
    }
    ContextNode* context;
    if (ContextNode* storage = AllocateNode<ContextNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeCreateContextNode1_vftable_6;
        storage->item = CombatBehaviorEquipContext_QEquippedItem;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch idleBranch;
    TreeBranch* children = CombatBehaviorTree_TreeBuilder_operator_comma(&attackBranch, CombatBehaviorTree_AddNode(&idleBranch, "Bow Attack Idle", idle));
    TreeBranch selectorBranch;
    children = CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&selectorBranch, "Bow Attack Selector", selector), children);
    TreeBranch repeatBranch;
    children = CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&repeatBranch, "Bow Attack Repeat", repeat), children);
    TreeBranch contextBranch;
    children = CombatBehaviorTree_TreeBuilder_operator_index(CombatBehaviorTree_AddNode(&contextBranch, "Bow Context", context), children);
    CombatBehaviorTree_CreateTree(tree, CombatBehaviorTree_TreeBuilder_GetNode(children));
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    attackBranch.Release();
    idleBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeBow_Initialize

// @f4 0x1411896a0
namespace ns_lambda_5a2f7457_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_5a2f7457_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_5a2f7457_operator_call

// @f4 0x141189720
namespace ns_lambda_9bf9851b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9bf9851b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_9bf9851b_operator_call

// @f4 0x1411897a0
namespace ns_lambda_aec62c08_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_aec62c08_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_aec62c08_operator_call

// @f4 0x141189830
namespace ns_lambda_479bae0f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_479bae0f_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_479bae0f_operator_call

// @f4 0x141189850
namespace ns_lambda_479bae0f_helper_func_cdecl {
// The engine-wide object the registration is sent to.
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* registry, void* item);

// Registers the caller's object with the engine-wide registry and reports success.
bool lambda_479bae0f_helper_func_cdecl(void* item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_479bae0f_helper_func_cdecl

// @f4 0x1411898a0
namespace ns_lambda_66ab848d_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_66ab848d_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_66ab848d_operator_call

// @f4 0x1411898f0
namespace ns_lambda_66ab848d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_66ab848d_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_66ab848d_helper_func_cdecl

// @f4 0x141189950
namespace ns_lambda_32e2ed41_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_32e2ed41_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_32e2ed41_operator_call

// @f4 0x1411899a0
namespace ns_lambda_32e2ed41_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_32e2ed41_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_32e2ed41_helper_func_cdecl

// @f4 0x141189a00
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorBowAttack {
struct ScrapBuffer;

struct BufferSlot {
    ScrapBuffer* buffer;
    uint32_t offset;
};

struct NearestEntry {
    __forceinline NearestEntry() : x(-3.402823466e+38f), y(-3.402823466e+38f), z(-3.402823466e+38f) {}

    float x;
    float y;
    float z;
};

struct ScrapBuffer {
    BufferSlot CombatBehaviorStack_Allocate_CombatBehaviorBowAttack();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);

    char* data;
    uint32_t capacity;
    uint32_t size;
};

// Appends a point at -FLT_MAX and returns where it was placed.
BufferSlot ScrapBuffer::CombatBehaviorStack_Allocate_CombatBehaviorBowAttack() {
    uint32_t newSize = size + sizeof(NearestEntry);
    CombatBehaviorStack_CheckBuffer(newSize);
    BufferSlot slot;
    slot.buffer = this;
    slot.offset = size;
    size = newSize;
    new (data + slot.offset) NearestEntry();
    return slot;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorBowAttack

// @f4 0x141189a60
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextBow {
uint64_t BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow();
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatStaticBlackboard_ctor_CombatBehaviorRangedBow(uint64_t);

uint64_t CombatBehaviorStack_Allocate_CombatBehaviorContextBow(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow();
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1 + 0x18);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    CombatBehaviorStack_CheckBuffer(arg1, (((((value2 + 3) & 0xfffffffcu) + 16) & 0xfffffffcu) + value3));
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = (((((value2 + 3) & 0xfffffffcu) + 16) & 0xfffffffcu) + value3);
    *reinterpret_cast<uint64_t*>(arg2) = arg1;
    *reinterpret_cast<uint32_t*>(arg2 + 0x8) = value5;
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1);
    if ((static_cast<uint64_t>(value5) + value9) == 0) {
        return arg2;
    }
    CombatStaticBlackboard_ctor_CombatBehaviorRangedBow((static_cast<uint64_t>(value5) + value9));
    *reinterpret_cast<uint64_t*>((static_cast<uint64_t>(value5) + value9)) = 0;
    *reinterpret_cast<uint32_t*>((static_cast<uint64_t>(value5) + value9) + 0x8) = 0xffffffffu;
    return arg2;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextBow

// @f4 0x141189ae0
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorRangedBow {
struct Info {
    uint8_t pad0[0x18];
    uint32_t size;
};

struct Entry {
    uint64_t a;
    uint32_t offset;
    uint32_t pad;
};

struct Table {
    uint8_t* base;
    uint64_t pad8;
    uint32_t flags;
    uint32_t pad14;
    Entry* ptr;
};

struct ThreadData {
    uint8_t pad0[0x128];
    Table* table;
    volatile uint64_t index;
};

extern __declspec(thread) ThreadData* CombatBehaviorController_pCurrentThread;

struct Ret {
    void* buf;
    uint32_t offset;
};

struct Callback {
    void** (*fn)(void*);
};

struct Buffer {
    uint8_t* data;
    uint32_t pad8;
    uint32_t used;

    Ret CombatBehaviorStack_Allocate_CombatBehaviorRangedBow(Callback* cb);
};

Info* BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(Buffer* b) throw();
void CombatBehaviorStack_CheckBuffer(Buffer* b, uint32_t size) throw();
void CombatBehaviorContextBow_ctor_CombatInventoryItem(void* p, void* val) throw();

static inline uint32_t Align4(uint32_t v)
{
    return (v + 3) & 0xfffffffc;
}

Ret Buffer::CombatBehaviorStack_Allocate_CombatBehaviorRangedBow(Callback* cb)
{
    Info* info = BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(this);
    uint32_t newUsed = Align4(Align4(info->size) + 0x10) + this->used;
    CombatBehaviorStack_CheckBuffer(this, newUsed);
    uint32_t oldUsed = this->used;
    this->used = newUsed;
    Ret r;
    r.buf = this;
    r.offset = oldUsed;
    uint8_t* ptr = this->data + oldUsed;
    if (ptr) {
        ThreadData* td = CombatBehaviorController_pCurrentThread;
        Table* table = td->table;
        uint32_t idx = (uint32_t)td->index;
        Entry* entries = (table->flags & 0x80000000) ? (Entry*)&table->ptr : table->ptr;
        void* item = table->base + entries[idx].offset;
        void** res = cb->fn(item);
        CombatBehaviorContextBow_ctor_CombatInventoryItem(ptr, *res);
    }
    return r;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorRangedBow

// @f4 0x141189ba0
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorRangedBow {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeCreateContextNode1_vftable_6;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateContext_CombatBehaviorRangedBow(uint64_t* source)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeCreateContextNode1_vftable_6;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorRangedBow

// @f4 0x141189c20
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBowAttack {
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

class CombatBehaviorBowAttack;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorBowAttack>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorBowAttack

// @f4 0x141189ca0
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextBow {
extern "C" void* BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(void* self);
extern "C" void CombatBehaviorContextBow_dtor(void* ptr);

extern "C" void CombatBehaviorStack_Deallocate_CombatBehaviorContextBow(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* info = BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(self);
    uint32_t size = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(info) + 0x18);
    uint32_t aligned = (size + 3) & 0xFFFFFFFC;
    uint32_t total = aligned + 0x10;
    uint32_t offset = *reinterpret_cast<uint32_t*>(p + 0xC) - total;
    CombatBehaviorContextBow_dtor(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(p)) + offset);
    *reinterpret_cast<uint32_t*>(p + 0xC) -= (total + 3) & 0xFFFFFFFC;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextBow

// @f4 0x141189d70
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextBow {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow();

unsigned int CombatBehaviorStack_GetObjectSize_CombatBehaviorContextBow()
{
	Result0* r0 = BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow();
	return ((r0->u18 + 3) & 0xfffffffc) + 0x10;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextBow

// @f4 0x141189d90
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextBow {
struct Result0;

struct Result0
{
	char pad00[0x18];
	unsigned int u18;
};

Result0* BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow();

unsigned int CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextBow()
{
	Result0* r0 = BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow();
	return ((r0->u18 + 3) & 0xfffffffc) + 0x10;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextBow

// @f4 0x141189dc0
namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_ctor {
void CombatStaticBlackboard_ctor_CombatBehaviorRangedBow(void* apThis);

void* CombatBehaviorContext_CombatBehaviorContextBow_ctor(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorRangedBow(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_ctor

// @f4 0x141189de0
namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorRangedBow {
void CombatStaticBlackboard_ctor_CombatBehaviorRangedBow(void* apThis);

void* CombatBehaviorStaticBlackboard_ctor_CombatBehaviorRangedBow(void* apThis)
{
	CombatStaticBlackboard_ctor_CombatBehaviorRangedBow(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorStaticBlackboard_ctor_CombatBehaviorRangedBow

// @f4 0x141189e00
namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorRangedBow {
// Base constructor, declared by address like the rest of the engine's unmodelled functions.
extern "C" void CombatBehaviorTreeNode_ctor(void* self, void* arg);

// vftable of CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextBow, ...> (src: RTTI symbol).
extern "C" char CombatBehaviorTreeCreateContextNode1_vftable_6;

// CombatBehaviorTreeCreateContextNode1 instance layout (src: RTTI / this function's stores).
struct ContextNode {
    void* vfptr;      // +0x00
    int unk08;        // +0x08
    int unk0C;        // +0x0c
    int unk10;        // +0x10
    int unk14;        // +0x14
    int unk18;        // +0x18
    int unk1C;        // +0x1c
    int unk20;        // +0x20
    int unk24;        // +0x24
    void* context;    // +0x28
};

// Constructor: runs the base constructor, installs the derived vftable and copies the context pointer.
ContextNode* CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorRangedBow(ContextNode* self, void** arg) {
    CombatBehaviorTreeNode_ctor(self, arg);
    self->vfptr = &CombatBehaviorTreeCreateContextNode1_vftable_6;
    self->context = *arg;
    return self;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorRangedBow

// @f4 0x141189e40
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_ctor

// @f4 0x141189e70
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBowAttack_ctor

// @f4 0x141189ea0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_ctor

// @f4 0x141189ed0
namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorRangedBow {
struct QueryResult {
    void** entries;
    uint64_t unk08;
    uint32_t count;
    uint32_t unk14;
    uint32_t byteCount;
};

struct QueryItem {
    virtual void fn0() {}
    virtual void fn1() {}
    virtual void fn2() {}
    virtual void apply(void* base) {}
    uint64_t unk08;
    uint32_t offset;
};

struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t buffer;
};

QueryResult* BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(Target* self);


Target* CombatStaticBlackboard_ctor_CombatBehaviorRangedBow(Target* self)
{
    QueryResult* result = BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(self);
    if (result->count != 0) {
        memset(&self->buffer, 0, result->byteCount);
        for (uint32_t i = 0; i < result->count; ++i) {
            QueryItem* item = static_cast<QueryItem*>(result->entries[i]);
            item->apply(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(self) + item->offset));
        }
    }
    return self;
}
}   // namespace ns_CombatStaticBlackboard_ctor_CombatBehaviorRangedBow

// @f4 0x141189f50
namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorRangedBow {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* CombatStaticBlackboardMemberArray_ctor_CombatBehaviorRangedBow(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_CombatStaticBlackboardMemberArray_ctor_CombatBehaviorRangedBow

// @f4 0x141189f90
namespace ns_CombatBehaviorTreeBow_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeBow {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeBow (src: RTTI)
extern const void* const CombatBehaviorTreeBow_vftable[];
// tree name "Bow"
extern const char string_137[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "Bow": constructor of CombatBehaviorTreeBow
CombatBehaviorTreeBow* ConstructCombatBehaviorTreeBow(CombatBehaviorTreeBow* tree)
{
    CombatBehaviorTree_ctor(tree, string_137);
    tree->vtable = CombatBehaviorTreeBow_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeBow_ctor

// @f4 0x141189fd0
namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_dtor {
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

PointerArray* BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(void* object);

void CombatBehaviorContext_CombatBehaviorContextBow_dtor(void* object) {
    PointerArray* children = BSTSingletonImplicit_QInstance_CombatBehaviorRangedBow(object);
    if (children->base.size != 0) {
        for (uint32_t index = 0; index < children->base.size; ++index) {
            ChildLink* child = static_cast<ChildLink**>(children->allocator.data)[index];
            child->Slot4(static_cast<char*>(object) + child->offset);
        }
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextBow_dtor

// @f4 0x14118b000
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Validate {
// CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Validate: whether the given object's 32-bit value at +0x20 is 1 (this object is not used).
// src: reasoned (name unknown)
struct Other {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint32_t value;  // 20
};

struct Object {
    uint64_t unk00;  // 00

    bool CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Validate(const Other* a_other);
};

bool Object::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Validate(const Other* a_other)
{
    return a_other->value == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextBow_Validate

// @f4 0x14118b010
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Validate {
class CombatBehaviorBowAttack;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorBowAttack>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBowAttack_Validate

// @f4 0x142abee80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedBow {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedBow();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedBow() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedBow);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedBow

// @f4 0x142abeeb0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorRangedBow {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorRangedBow()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorRangedBow

// @f4 0x142abeec0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow

// @f4 0x142abeed0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_2();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_2

// @f4 0x142abeee0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_3();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_3

// @f4 0x142abeef0
namespace ns_init_BowTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeBow {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeBow BowTree;
// vtable of CombatBehaviorTreeBow (src: RTTI)
extern const void* const CombatBehaviorTreeBow_vftable[];
// tree name "Bow"
extern const char string_137[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_BowTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "Bow": dynamic initializer of the global CombatBehaviorTreeBow
void InitCombatBehaviorTreeBow()
{
    CombatBehaviorTree_ctor(&BowTree, string_137);
    BowTree.vtable = CombatBehaviorTreeBow_vftable;
    atexit_atonexit(atexit_BowTree);
}
}   // namespace ns_init_BowTree

// @f4 0x142abef30
namespace ns_init_DEG_15_CombatBehaviorRangedBow {
extern float DEG_1_CombatBehaviorRangedBow;
extern float DEG_15_CombatBehaviorRangedBow;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorRangedBow()
{
    DEG_15_CombatBehaviorRangedBow = DEG_1_CombatBehaviorRangedBow * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorRangedBow

// @f4 0x142abef50
namespace ns_init_DEG_1_CombatBehaviorRangedBow {
extern float DEG_TO_RAD_CombatBehaviorRangedBow;
extern float DEG_1_CombatBehaviorRangedBow;

void init_DEG_1_CombatBehaviorRangedBow()
{
    DEG_1_CombatBehaviorRangedBow = DEG_TO_RAD_CombatBehaviorRangedBow;
}
}   // namespace ns_init_DEG_1_CombatBehaviorRangedBow

// @f4 0x142abef70
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorRangedBow {
extern unsigned char EmptyIdentifierSC_CombatBehaviorRangedBow[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorRangedBow()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatBehaviorRangedBow, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorRangedBow

// @f4 0x142abef80
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedBow {
extern float fHk2BSScaleSC_CombatBehaviorRangedBow;
extern float fBS2HkScaleSC_CombatBehaviorRangedBow;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedBow()
{
    fBS2HkScaleSC_CombatBehaviorRangedBow = 1.0f / fHk2BSScaleSC_CombatBehaviorRangedBow;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorRangedBow

// @f4 0x142abefa0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedBow {
extern float DEG_15_CombatBehaviorRangedBow;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorRangedBow;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedBow()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorRangedBow = DEG_15_CombatBehaviorRangedBow;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorRangedBow

// @f4 0x142abefc0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedBow {
extern float DEG_1_CombatBehaviorRangedBow;
extern float fSmallAngleS_CombatBehaviorRangedBow;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedBow()
{
    fSmallAngleS_CombatBehaviorRangedBow = DEG_1_CombatBehaviorRangedBow;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorRangedBow

// @f4 0x142abefe0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedBow {
extern float DEG_1_CombatBehaviorRangedBow;
extern float fSmallAngleSpeedS_CombatBehaviorRangedBow;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedBow()
{
    fSmallAngleSpeedS_CombatBehaviorRangedBow = DEG_1_CombatBehaviorRangedBow;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorRangedBow

// @f4 0x142abf000
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedBow {
extern float fBS2HkScaleSC_CombatBehaviorRangedBow;
extern float vBS2HkScaleSC_CombatBehaviorRangedBow;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorRangedBow;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorRangedBow;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedBow()
{
	vBS2HkScaleSC_CombatBehaviorRangedBow = fBS2HkScaleSC_CombatBehaviorRangedBow;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorRangedBow = fBS2HkScaleSC_CombatBehaviorRangedBow;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorRangedBow = fBS2HkScaleSC_CombatBehaviorRangedBow;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorRangedBow

// @f4 0x142abf030
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedBow {
extern float fHk2BSScaleSC_CombatBehaviorRangedBow;
extern float vHk2BSScaleSC_CombatBehaviorRangedBow;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorRangedBow;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorRangedBow;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedBow()
{
	vHk2BSScaleSC_CombatBehaviorRangedBow = fHk2BSScaleSC_CombatBehaviorRangedBow;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorRangedBow = fHk2BSScaleSC_CombatBehaviorRangedBow;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorRangedBow = fHk2BSScaleSC_CombatBehaviorRangedBow;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorRangedBow

// @f4 0x142bece60
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedBow {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedBow()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorRangedBow

// @f4 0x142becec0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow

// @f4 0x142beced0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_2

// @f4 0x142becee0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorRangedBow_3

// @f4 0x142becef0
namespace ns_atexit_BowTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BowTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_BowTree() { CombatBehaviorTree_dtor(&BowTree); }
}   // namespace ns_atexit_BowTree

// @f4 0x142becf00
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorRangedBow {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_38;
void BSTArray_DestructItems_CombatBehaviorChargingMovement_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorRangedBow()
{
    if (BSTSingletonImplicit_instance_38.heap.data) {
        BSTArray_DestructItems_CombatBehaviorChargingMovement_2(&BSTSingletonImplicit_instance_38, 0, BSTSingletonImplicit_instance_38.base.size);
        BSTSingletonImplicit_instance_38.heap.Deallocate();
        BSTSingletonImplicit_instance_38.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_38.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_38.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorRangedBow

// @f4 0x142becf60
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedBow {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_94;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedBow() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_94); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorRangedBow
