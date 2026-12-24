// Functions of shared/animation/BGSSynchronizedAnimationManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <atomic>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSScrapArray.h"
#include <stdlib.h>
#include "MemoryManager.h"
#include <string.h>
#include <emmintrin.h>
#include <type_traits>

// @f4 0x14080bea0
namespace ns_lambda_3917b636_operator_call_BGSSynchronizedAnimationManager {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_BGSSynchronizedAnimationManager(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSSynchronizedAnimationManager

// @f4 0x14080bef0
namespace ns_lambda_4b841932_operator_call_BGSSynchronizedAnimationManager {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSSynchronizedAnimationManager(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_BGSSynchronizedAnimationManager

// @f4 0x14080dc60
namespace ns_BGSSynchronizedAnimationInstance_Revert {
class AIProcess;
class Actor;

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  volatile long uiRefCount;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x30];
  AIProcess *currentProcess;
};

template <class T> class NiPointer {
public:
  NiPointer() throw() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  T *operator->() const throw() { return m_pObject; }
  operator T *() const throw() { return m_pObject; }
  T *m_pObject;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}


extern void AIProcess_ResetDeferredKillStatus(AIProcess *self) throw();
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void *self) throw();

struct CharacterData {
  char pad[0x108];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;
  char pad10c[0x142 - 0x10c];
  bool bInScene;
  char pad143[0x150 - 0x143];
};

template <class T> struct SceneArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *entries() const { return static_cast<T *>(data); }
  T *begin() const {
    if (!size)
      return 0;
    return entries();
  }
  T *end() const {
    if (!size)
      return 0;
    return entries() + size;
  }
};

struct HandleSmallArray {
  unsigned capacity;
  unsigned pad4;
  void *data;
  unsigned size;
  void Clear() throw() {
    void *items = (capacity & 0x80000000u) ? static_cast<void *>(&data) : data;
    if (items) {
      BSTSmallArrayHeapAllocatorCore_Deallocate(this);
      size = 0;
    }
  }
};

class BGSSynchronizedAnimationInstance {
public:
  void Revert();
  void RevertActorForSyncAnim(Actor &arActor) throw();

  void *vtable;
  void *refCount;
  SceneArray<CharacterData> CurSceneCharactersA;
  HandleSmallArray AllSceneCharactersA;
  char pad[0xa0 - 0x40];
  unsigned uiCurrentNumCharactersInScene;
};

// src: PC_PDB_2019 0x14080dc60
void BGSSynchronizedAnimationInstance::Revert() {
  CharacterData *current = CurSceneCharactersA.begin();
  CharacterData *end = CurSceneCharactersA.end();
  for (; current != end; ++current) {
    if (current->bInScene) {
      NiPointer<TESObjectREFR> spRef;
      BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(current->hRef, spRef);
      if (spRef) {
        Actor *pActor = spRef->formType == 0x41 ? static_cast<Actor *>(spRef.m_pObject) : 0;
        if (pActor) {
          if (pActor->currentProcess)
            AIProcess_ResetDeferredKillStatus(pActor->currentProcess);
          RevertActorForSyncAnim(*pActor);
        }
      }
    }
  }
  if (uiCurrentNumCharactersInScene) {
    unsigned long long n = uiCurrentNumCharactersInScene;
    do {
      if (uiCurrentNumCharactersInScene)
        --uiCurrentNumCharactersInScene;
      --n;
    } while (n);
  }
  AllSceneCharactersA.Clear();
}
}   // namespace ns_BGSSynchronizedAnimationInstance_Revert

// @f4 0x14080f970
namespace ns_BGSSynchronizedAnimationInstance_RevertActorForSyncAnim {
class TESObjectREFR;
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
  public:
    unsigned uiHandle;
};
template <class T, class H> class BSPointerHandle {
  public:
    H handle;
    BSPointerHandle(const BSPointerHandle &rhs) : handle(rhs.handle) {}
    bool operator==(const BSPointerHandle &rhs) const { return handle.uiHandle == rhs.handle.uiHandle; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
class BSReadWriteLock {
  public:
    unsigned writer, state;
    void LockForWrite() throw();
    void UnlockWrite();
};
template <class T> struct WritePolicy {
    static void Lock(T &lock) { lock.LockForWrite(); }
    static void Unlock(T &lock) { lock.UnlockWrite(); }
};
struct SourceArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear() throw() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
struct __declspec(align(16)) CharacterData {
    float transforms[4][16];
    BSFixedString sEventName;
    ObjectRefHandle hRefr;
    SourceArray DeltaTransformSourceA;
    BSFixedString AnimationName;
    float LastFrameZTranslation, LastFrameZDelta;
    unsigned uiStoredCollisionGroup, CharacterStateType;
    bool bMarkComputed, bLead, bAddedToScene, bRemovedEarly, bFlaggedForEarlyRemoval, bForcedTo3rdPerson;
};
struct SceneArray {
    CharacterData *data;
    unsigned capacity, allocatorState, size;
};
class Actor;
class BGSSynchronizedAnimationInstance {
  public:
    char ownership[16];
    SceneArray CurSceneCharactersA;
    char AllSceneCharactersA[24];
    BSReadWriteLock CharacterALock;
    void RevertActorForSyncAnim(Actor &) throw();
};
struct ChangeRegistrationForTransformDelta {
    BGSSynchronizedAnimationInstance *instance;
    Actor *actor;
    bool add;
};
namespace AnimationSystemUtils {
template <class F> struct VisithkbGraphFunctor {
    F &functor;
};
} // namespace AnimationSystemUtils
class BSAnimationGraphManager {
  public:
    virtual ~BSAnimationGraphManager() throw();
    long refCount;
    template <class F> void ForEachAnimationGraph(F &) throw();
};
struct ManagerPtr {
    BSAnimationGraphManager *ptr;
    ManagerPtr() throw() : ptr(0) {}
    ~ManagerPtr() throw() {
        BSAnimationGraphManager *manager = ptr;
        if (manager && _InterlockedDecrement(&manager->refCount) == 0)
            delete manager;
    }
};
class IAnimationGraphManagerHolder {
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual bool GetAnimationGraphManagerImpl(ManagerPtr &) const throw();
    bool GetAnimationGraphManager(ManagerPtr &out) const throw() { return GetAnimationGraphManagerImpl(out); }
};
class hknpBSWorld;
class CFilter {
  public:
    unsigned uiFilter;
};
class bhkNPCollisionObject {
  public:
    struct VTable {
        void *baseMethods[48];
        void (*SetCollisionFilterInfo)(bhkNPCollisionObject *, unsigned) throw();
    };
    VTable *vtable;
    void SetFilter(unsigned filter) throw() { vtable->SetCollisionFilterInfo(this, filter); }
    CFilter GetCollisionFilterInfo() const throw();
};
class bhkCharacterController : public bhkNPCollisionObject {
  public:
    char controllerState[0x300 - sizeof(bhkNPCollisionObject)];
    unsigned iFlags, eWantState;
    bool HasFlag(unsigned bit) const { return (static_cast<unsigned char>(iFlags >> bit) & 1) != 0; }
    char movementState[0x334 - 0x308];
    float fPitchAngle, fRollAngle;
};
class TESRace {
  public:
    char raceForm[0x1a0];
    unsigned flags;
    bool HasFlag(unsigned bit) const { return (static_cast<unsigned char>(flags >> bit) & 1) != 0; }
};
class AIProcess {
  public:
    unsigned char QCodeWeaponCulled() const throw();
    void SetProcessingForceEquip(bool) throw();
};
class TESObjectREFR {
  public:
    struct VTable {
        void *baseMethods[90];
        bool (*IsPlayerRef)(TESObjectREFR *) throw();
    };
    VTable *vtable;
    char referenceBases[0x48 - 8];
    IAnimationGraphManagerHolder animHolder;
    bool IsPlayerRef() throw() { return vtable->IsPlayerRef(this); }
    ObjectRefHandle GetHandle() throw();
};
class Actor : public TESObjectREFR {
  public:
    char referenceState[0x134 - sizeof(TESObjectREFR)];
    unsigned actorFlags;
    char actorState[0x300 - 0x138];
    AIProcess *currentProcess;
    char raceState[0x418 - 0x308];
    TESRace *race;
    void SetRagdollInstant(bool) throw();
    bhkCharacterController *GetCharController() const throw();
};
class PlayerCamera {
  public:
    void StopTempForced3rdPerson() throw();
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern Actor *pPlayer_2;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_6;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void Actor_EndDeferredKill(Actor *, bool) throw();
extern hknpBSWorld *bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject *) throw();
extern void hknpBSWorld_markForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForWrite(const hknpBSWorld *) throw();
extern void hknpBSWorld_unmarkForRead(const hknpBSWorld *) throw();
struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld *world;
    Mode mode;
    WorldLock(hknpBSWorld *p) throw() : world(p), mode(Write) {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock() throw() {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

// src: PC_PDB_2019 0x14080f970
void BGSSynchronizedAnimationInstance::RevertActorForSyncAnim(Actor &arActor) throw() {
    BSAutoLock<BSReadWriteLock, WritePolicy> guard(CharacterALock);
    CharacterData *character = 0;
    for (unsigned i = 0; i < CurSceneCharactersA.size; ++i) {
        character = &CurSceneCharactersA.data[i];
        if (arActor.GetHandle() == character->hRefr)
            break;
    }
    arActor.SetRagdollInstant(false);
    if (character && character->bAddedToScene) {
        character->bAddedToScene = false;
        Actor_EndDeferredKill(&arActor, false);
        ChangeRegistrationForTransformDelta unregisterMoveFunctor = {this, &arActor, false};
        AnimationSystemUtils::VisithkbGraphFunctor<ChangeRegistrationForTransformDelta> hkbgraphVisitor = {
            unregisterMoveFunctor};
        {
            ManagerPtr manager;
            if (arActor.animHolder.GetAnimationGraphManager(manager))
                manager.ptr->ForEachAnimationGraph(hkbgraphVisitor);
        }
        character->DeltaTransformSourceA.Clear();
        if (bhkCharacterController *controller = arActor.GetCharController()) {
            WorldLock lock(bhkNPCollisionObject_GetWorld(controller));
            CFilter cfilter = controller->GetCollisionFilterInfo();
            cfilter.uiFilter = (cfilter.uiFilter & 0xffff) | (character->uiStoredCollisionGroup << 16);
            controller->SetFilter(cfilter.uiFilter);
            controller->eWantState = arActor.IsPlayerRef() ? 6 : 0;
            if (TESRace *race = arActor.race) {
                if (race->HasFlag(3))
                    controller->iFlags |= 1u << 25;
                else
                    controller->iFlags &= ~(1u << 25);
                if (race->HasFlag(4))
                    controller->iFlags |= 1u << 26;
                else
                    controller->iFlags &= ~(1u << 26);
            }
            if (!controller->HasFlag(25))
                controller->fPitchAngle = 0;
            if (!controller->HasFlag(26))
                controller->fRollAngle = 0;
        }
        if (&arActor == TESObjectREFR_pPlayerRefr) {
            if (character->bForcedTo3rdPerson)
                BSTSingletonSDMBase_pinstanceS_6->StopTempForced3rdPerson();
            AIProcess *process = pPlayer_2->currentProcess;
            if (process && (process->QCodeWeaponCulled() & 2))
                process->SetProcessingForceEquip(true);
        }
        arActor.actorFlags &= ~(1u << 21);
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_RevertActorForSyncAnim

// @f4 0x14080fc60
namespace ns_BGSSynchronizedAnimationInstance_PrepareActorForSyncAnim {
class DispatchInterface_41 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_6f {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(uint64_t, uint64_t);

void BGSSynchronizedAnimationInstance_PrepareActorForSyncAnim(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        uint8_t value3;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    uint64_t localState3;
    *reinterpret_cast<uint32_t*>(arg2 + 0x43c) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x43c) | 0x800000);
    localState1.value1 = arg1;
    localState1.value2 = arg2;
    localState3 = reinterpret_cast<uintptr_t>(&localState1);
    localState1.value3 = 1;
    localState2 = 0;
    const uint64_t callResult651 = reinterpret_cast<DispatchInterface_41*>(arg2 + 0x48)->Invoke(reinterpret_cast<uintptr_t>(&localState2));
    if (!(static_cast<uint8_t>(callResult651) == 0)) {
        const uint64_t value721 = localState2;
        BSAnimationGraphManager_ForEachAnimationGraph_BGSSynchronizedAnimationManager(value721, reinterpret_cast<uintptr_t>(&localState3));
    }
    const uint64_t value871 = localState2;
    if (!(value871 == 0)) {
        const uint32_t atomicValue971 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value871 + 0x8)->fetch_sub(1) - 1);
        if (!(atomicValue971 != 0)) {
            const uint64_t value1031 = *reinterpret_cast<const uint64_t*>(value871);
            reinterpret_cast<DispatchInterface_6f*>(value871)->Invoke(1);
        }
    }
    *reinterpret_cast<uint32_t*>(arg2 + 0x134) = (*reinterpret_cast<const uint32_t*>(arg2 + 0x134) | 0x200000);
}
}   // namespace ns_BGSSynchronizedAnimationInstance_PrepareActorForSyncAnim

// @f4 0x14080ff70
namespace ns_BGSSynchronizedAnimationInstance_FlagActorForEarlyExit {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t m_uiHandle;
};

// A handle to a reference of a given class.
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    template <class U>
    bool operator==(const BSPointerHandle<U, Handle>& akOther) const { return this->m_uiHandle == akOther.m_uiHandle; }
};

class TESObjectREFR {
public:
    BSPointerHandle<TESObjectREFR> GetHandle();
};

class Actor : public TESObjectREFR {
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T* begin()
    {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data);
        }
        return pResult;
    }
    T* end()
    {
        T* pResult = 0;
        if (size) {
            pResult = static_cast<T*>(data) + size;
        }
        return pResult;
    }
};

// A set of actors playing one synchronized animation.
class BGSSynchronizedAnimationInstance {
public:
    // One actor taking part.
    struct ActorSyncInfo {
        char unk000[0x108];
        BSPointerHandle<Actor> hActor;
        char unk10C[0x38];
        bool bEarlyExit;
        char unk145[0xB];
    };

    void FlagActorForEarlyExit(Actor& arActor);

    uint64_t unk00;
    uint64_t unk08;
    BSTArray<ActorSyncInfo> m_Actors;
};

// src: PC_PDB_2019 0x14080ff70
void BGSSynchronizedAnimationInstance::FlagActorForEarlyExit(Actor& arActor)
{
    ActorSyncInfo* pIter = m_Actors.begin();
    ActorSyncInfo* pEnd = m_Actors.end();
    for (; pIter != pEnd; ++pIter) {
        if (arActor.GetHandle() == pIter->hActor) {
            pIter->bEarlyExit = true;
            break;
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_FlagActorForEarlyExit

// @f4 0x140810000
namespace ns_BGSSynchronizedAnimationInstance_IsActorFlaggedforEarlyExit {
// addr: 0x140810000
// src: reasoned from disassembly, names from PC_PDB_2019 0x140810000
// BGSSynchronizedAnimationInstance::IsActorFlaggedforEarlyExit(arActor)

class TESObjectREFR_140810000;

struct ActorHandle {
    uint32_t handle;
};

ActorHandle* TESObjectREFR_GetHandle(TESObjectREFR_140810000* ref, ActorHandle* out);

// One synchronized actor record.
struct SyncActor {
    char pad0[0x108];
    ActorHandle actorHandle;
    char pad10c[0x144 - 0x10c];
    bool earlyExit;
    char pad145[0x150 - 0x145];
};

struct BGSSynchronizedAnimationInstance_140810000 {
    char pad0[0x10];
    SyncActor* actorsData;
    uint32_t actorsCapacity;
    char pad1c[4];
    uint32_t actorsSize;
};

// Finds the record of arActor and returns its early-exit flag; false if absent.
bool BGSSynchronizedAnimationInstance_IsActorFlaggedforEarlyExit(BGSSynchronizedAnimationInstance_140810000* self, TESObjectREFR_140810000* arActor)
{
    SyncActor* last = 0;
    SyncActor* it = 0;
    uint32_t count = self->actorsSize;
    if (count) {
        it = self->actorsData;
        last = it + count;
    }
    bool result = false;
    for (; it != last; ++it) {
        ActorHandle handle;
        if (TESObjectREFR_GetHandle(arActor, &handle)->handle == it->actorHandle.handle) {
            result = it->earlyExit;
            break;
        }
    }
    return result;
}
}   // namespace ns_BGSSynchronizedAnimationInstance_IsActorFlaggedforEarlyExit

// @f4 0x140810200
namespace ns_BGSSynchronizedAnimationInstance_characterFailedSceneImpl {
struct BSReadWriteLock
{
    void BSReadWriteLock_LockForRead() throw();     // LockForWrite
    void BSReadWriteLock_UnlockRead() throw();     // UnlockWrite

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->BSReadWriteLock_LockForRead(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }

    BSReadWriteLock* lock;
};

struct Entry
{
    char pad00[0x108];
    uint32_t key;                     // 0x108
    char pad10c[0x150 - 0x10c];
};

struct State
{
    char pad00[0x40];
    uint32_t flag;                    // 0x40
};

void Actor_SetAttackState(void* a, uint32_t b, int c) throw();
void VATS_QuitVATSPlayback(void* a, int b, int c, int d) throw();

extern uint32_t hPlayer_2;
extern State* BSTSingletonSDMBase_pinstanceS_57;
extern uint32_t BGSEquipIndex_DEFAULT;
extern void* pPlayer_2;

struct Owner
{
    char pad00[0x10];
    Entry* entries;         // 0x10
    char pad18[8];
    uint32_t count;                   // 0x20
    char pad24[0x40 - 0x24];
    BSReadWriteLock lock;   // 0x40

    Entry* begin() const { return count == 0 ? 0 : entries; }
    Entry* end() const { return count == 0 ? 0 : entries + count; }
    void BGSSynchronizedAnimationInstance_characterFailedSceneImpl();
};

void Owner::BGSSynchronizedAnimationInstance_characterFailedSceneImpl()
{
    BSAutoWriteLock guard(&lock);
    Entry* it = begin();
    Entry* last = end();
    for (; it != last; ++it)
    {
        if (it->key == hPlayer_2 && BSTSingletonSDMBase_pinstanceS_57->flag != 0)
        {
            Actor_SetAttackState(pPlayer_2, BGSEquipIndex_DEFAULT, 0);
            VATS_QuitVATSPlayback(BSTSingletonSDMBase_pinstanceS_57, 0, 0, 0);
            break;
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationInstance_characterFailedSceneImpl

// @f4 0x140810ef0
namespace ns_BGSSynchronizedAnimationManager_InspectAction {
// src: PC_PDB_2019 0x140810ef0
class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString& operator=(const BSFixedString& o) throw();
    ~BSFixedString() throw();
    unsigned int QLength() const throw();
    const char* pData;
};
struct VATS_x { char pad[0x40]; int f40; };
extern VATS_x* BSTSingletonSDMBase_pinstanceS_57;           // src: reasoned
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;    // src: reasoned
bool GetMatchingSyncEvent(const TESObjectREFR* a, const BSFixedString& b, const TESObjectREFR* c, BSFixedString& out) throw();
class ActionInput_x {
public:
    void* pad0;
    TESObjectREFR* akSource;
    TESObjectREFR* akTarget;
    char pad1[0x28 - 0x18];
    BSFixedString name28;
    BSFixedString name30;
};
class BGSActionData : public ActionInput_x {
public:
    bool BGSSynchronizedAnimationManager_InspectAction();
};
bool BGSSynchronizedAnimationManager_InspectAction(void* self, BGSActionData* arData)
{
    bool ok = true;
    TESObjectREFR* t = arData->akTarget;
    if (t) {
        TESObjectREFR* ref = t->cFormType == 0x41 ? t : 0;
        if (ref) {
            if (!arData->name30.QLength()) {
                if (arData->name28.QLength()) {
                    if ((BSTSingletonSDMBase_pinstanceS_57 && BSTSingletonSDMBase_pinstanceS_57->f40 == 0) || arData->akTarget != TESObjectREFR_pPlayerRefr) {
                        BSFixedString eventFoundName;
                        if (GetMatchingSyncEvent(arData->akSource, arData->name28, arData->akTarget, eventFoundName)) {
                            if (!eventFoundName.QLength())
                                ok = false;
                        }
                        arData->name30 = eventFoundName;
                    }
                }
            }
        }
    }
    return ok;
}
}   // namespace ns_BGSSynchronizedAnimationManager_InspectAction

// @f4 0x1408113d0
namespace ns_BGSSynchronizedAnimationManager_PostEvaluateAction {
// src: RTTI
class BSHandleRefObject : public NiRefObject
{
public:
    bool HasReferences() const
    {
        const unsigned int refCountMask = 0x3ff;
        return (GetRefCount() & refCountMask) != 0;
    }
};

// src: modding community
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019, handle types in the CreateHandle signature
template <unsigned int IndexBits, unsigned int AgeShift>
class BSUntypedPointerHandle
{
public:
    unsigned int iHandle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

extern unsigned int BSUntypedPointerHandle_21_5_hNull;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static ObjectRefHandle CreateHandle(T* reference);

    static ObjectRefHandle GetHandle(T* reference)
    {
        ObjectRefHandle handle;
        if (reference && !reference->HasReferences())
        {
            handle.iHandle = BSUntypedPointerHandle_21_5_hNull;
        }
        else
        {
            ObjectRefHandle created = CreateHandle(reference);
            handle.iHandle = created.iHandle;
        }
        return handle;
    }
};

// src: PC_PDB_2019 0x14080ce90 and 0x14080fe60
class BGSSynchronizedAnimationInstance
{
public:
    // Q14: These entry points receive an indirect handle copy. Keep the search copy across calls.
    bool BGSSynchronizedAnimationInstance_ContainsCharacterRefr(const ObjectRefHandle& character, bool includeTarget);
    void SwitchPlayerPerspective(const ObjectRefHandle& character);
};

// src: PC_PDB_2019, CurrentSynchAnimA element type
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

// src: RTTI for ActionInput, reasoned name for the acting reference
class ActionInput
{
public:
    virtual ~ActionInput();

    TESObjectREFR* source;
};

// src: PC_PDB_2019, first base of BGSActionData
class BGSActionData : public ActionInput
{
};

// src: PC_PDB_2019, iterator type and array bases
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator() {}
    explicit BSTArrayIterator(T* item) : item(item) {}
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }
    void operator++() { ++item; }
    T& operator*() const { return *item; }

    T* item;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(data));
    }

    iterator end()
    {
        return iterator(size == 0 ? 0 : static_cast<T*>(data) + size);
    }
};

// src: PC_PDB_2019, manager bases
class AnimationDataSetupEvent;
class AnimationDataCleanupEvent;

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

class BSTSingletonSDMOpStaticBuffer;

template <class T, class SingletonPolicy>
class BSTSingletonSDM
{
    bool initialized;
};

// src: PC_PDB_2019, manager layout
class BGSSynchronizedAnimationManager :
    public BSTEventSink<AnimationDataSetupEvent>,
    public BSTEventSink<AnimationDataCleanupEvent>,
    public BSTSingletonSDM<BGSSynchronizedAnimationManager, BSTSingletonSDMOpStaticBuffer>
{
public:
    void PostEvaluateAction(BGSActionData& arData, bool aTargetEventSucceeded);

private:
    typedef BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>,
        BSTArrayHeapAllocator> AnimationArray;
    AnimationArray CurrentSynchAnimA;
};

// src: PC_PDB_2019 0x1408113d0
void BGSSynchronizedAnimationManager::PostEvaluateAction(BGSActionData& arData, bool aTargetEventSucceeded)
{
    if (!aTargetEventSucceeded)
    {
        ObjectRefHandle href =
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(arData.source);
        AnimationArray::iterator animation = CurrentSynchAnimA.begin(), end = CurrentSynchAnimA.end();
        if (animation != end)
        {
            ObjectRefHandle character(href);
            do
            {
                if ((*animation)->BGSSynchronizedAnimationInstance_ContainsCharacterRefr(character, false))
                {
                    // Q14: Refresh the argument copy for SwitchPlayerPerspective.
                    (*animation)->SwitchPlayerPerspective(character = href);
                    break;
                }
                ++animation;
            } while (animation != end);
        }
    }
}
}   // namespace ns_BGSSynchronizedAnimationManager_PostEvaluateAction

// @f4 0x140811870
namespace ns_BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene {
struct TableLock {
    void BSReadWriteLock_LockForRead();
    void BSReadWriteLock_UnlockRead();
};

struct TableLockGuard {
    TableLockGuard(TableLock* l) : lock(l) { lock->BSReadWriteLock_LockForRead(); }
    void Release()
    {
        if (lock)
            lock->BSReadWriteLock_UnlockRead();
    }
    TableLock* lock;
};

struct Child {
};

struct Key {
    Key(uint32_t v) : value(v) {}
    uint32_t value;
};

bool BGSSynchronizedAnimationInstance_ContainsCharacterRefr(Child* child, const Key& key, bool flag);

template <class T>
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        T** ptr;
        iterator(T** p) : ptr(p) {}
        T* operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T**>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T**>(data) + size); }
};

class Owner {
public:
    bool BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(const uint32_t* wanted);

    uint8_t unk00[0x18];
    PtrArray<Child> children;
    TableLock lock;
};

bool Owner::BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene(const uint32_t* wanted)
{
    TableLockGuard guard(&lock);
    bool found = false;
    PtrArray<Child>::iterator it = children.begin();
    PtrArray<Child>::iterator last = children.end();
    for (; it != last; ++it) {
        Key key(*wanted);
        found = BGSSynchronizedAnimationInstance_ContainsCharacterRefr(*it, key, false);
        if (found)
            break;
    }
    guard.Release();
    return found;
}
}   // namespace ns_BGSSynchronizedAnimationManager_IsReferenceInSynchronizedScene

// @f4 0x140811b00
namespace ns_BGSSynchronizedAnimationManager_AreReferencesInSameScene {
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

struct IDScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    uint32_t* GetData() const { return static_cast<uint32_t*>(allocator.data); }
};

struct LinkedIDSource
{
    void BGSSynchronizedAnimationManager_FindSceneCharacters(const uint32_t& key, IDScrapArray& results);
    bool BGSSynchronizedAnimationManager_AreReferencesInSameScene(const uint32_t& key, const uint32_t& value);
};

bool LinkedIDSource::BGSSynchronizedAnimationManager_AreReferencesInSameScene(const uint32_t& key, const uint32_t& value)
{
    IDScrapArray results;
    results.allocator.heap = 0;
    results.allocator.data = 0;
    results.allocator.capacity = 0;
    BSTArrayBase_ctor(&results.base);
    uint32_t id = key;
    BGSSynchronizedAnimationManager_FindSceneCharacters(id, results);
    uint32_t index = 0xFFFFFFFF;
    uint32_t count = results.base.size;
    for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i)
    {
        if (results.GetData()[i] == value)
            index = i;
    }
    bool found = index != 0xFFFFFFFF;
    if (results.allocator.data)
    {
        results.allocator.Deallocate();
        results.base.size = 0;
    }
    BSTArrayBase_dtor(&results.base);
    return found;
}
}   // namespace ns_BGSSynchronizedAnimationManager_AreReferencesInSameScene

// @f4 0x140813450
namespace ns_ReadSyncAnimData {
class BSResourceNiBinaryStream {
public:
    virtual ~BSResourceNiBinaryStream();
    virtual operator bool() const;
    unsigned int GetLine(char* buffer, unsigned int capacity, int delimiter);
};

namespace BSStringUtilities {
char* Rstrip(char* string);
}

class SyncData;
SyncData* ReadSyncAnimDataForSubgraph(BSResourceNiBinaryStream& stream, unsigned int version,
                                     bool hasSubgraphs);

// src: PC_PDB_2019 0x140813450
SyncData* ReadSyncAnimData(BSResourceNiBinaryStream& stream)
{
    SyncData* result = nullptr;
    if (stream) {
        char line[1024];
        stream.GetLine(line, sizeof(line), '\n');
        BSStringUtilities::Rstrip(line);
        const unsigned short version = static_cast<unsigned short>(atoi(line + 1));
        unsigned int subgraphCount = 1;
        if (version > 1) {
            stream.GetLine(line, sizeof(line), '\n');
            BSStringUtilities::Rstrip(line);
            subgraphCount = static_cast<unsigned int>(_strtoui64(line, nullptr, 10));
        }

        for (unsigned int i = 0; i != subgraphCount; ++i)
            result = ReadSyncAnimDataForSubgraph(stream, version, version > 1);
    }
    return result;
}
}   // namespace ns_ReadSyncAnimData

// @f4 0x140813bf0
namespace ns_GetSynchronizedEventData {
// GetSynchronizedEventData (0x140813bf0): looks up the scene event data a synchronized animation graph gives an event.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

struct SubgraphIdentifier
{
    unsigned __int64 ulIdentifier;
};

template <>
struct BSTScatterTableDefaultHashPolicy<SubgraphIdentifier>
{
    unsigned int operator()(const SubgraphIdentifier& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey.ulIdentifier, 0);
        return uiHash;
    }
};

inline bool operator==(const SubgraphIdentifier& arLhs, const SubgraphIdentifier& arRhs) { return arLhs.ulIdentifier == arRhs.ulIdentifier; }

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

class NiTransform
{
public:
    float m[16];
};

namespace BGSSynchronizedAnimationManager
{
    struct SceneEventData
    {
        NiTransform Offset;                 // 00
        unsigned int uiLinkCRC;             // 40
        BSFixedString BehaviorGraphName;    // 48
    };
}

// The scene event data of one synchronized graph, by event name.
class SceneEventDataMap
{
public:
    bool BSTScatterTableBase_GetAtImpl_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData(const BSFixedString& akKey, BGSSynchronizedAnimationManager::SceneEventData& arValue) const;   // GetAtImpl
};

// What a synchronized graph knows about its scene.
struct SynchronizedGraphData
{
    char cPad00[0x40];
    SceneEventDataMap kSceneEvents;     // 40
};

// the synchronized graphs, by subgraph
extern BSTHashMap<SubgraphIdentifier, SynchronizedGraphData*> SyncAnimData_2;

// src: PC_PDB_2019 0x140813bf0
bool GetSynchronizedEventData(const SubgraphIdentifier& arGraphIdentifier, const BSFixedString& arEventName, BGSSynchronizedAnimationManager::SceneEventData& arSceneData)
{
    const SubgraphIdentifier* const& rpId = &arGraphIdentifier;
    SynchronizedGraphData* pData;
    return SyncAnimData_2.GetValue(*rpId, pData) && pData && pData->kSceneEvents.BSTScatterTableBase_GetAtImpl_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData(arEventName, arSceneData);
}
}   // namespace ns_GetSynchronizedEventData

// @f4 0x140813cc0
namespace ns_IsSyncEvent {
struct Entry
{
	void* key;
	void* value;
	Entry* next;
};

struct ScatterTable
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	Entry* sentinel;
	char pad20[0x8];
	Entry* entries;
};

extern ScatterTable SyncAnimData_2;
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int*, void*, unsigned int);
bool SyncData_ContainsEvent(void*, void*);

struct Iter
{
	Entry* entry;
	bool operator!=(const Iter& aOther) const { return entry != aOther.entry; }
	Entry* operator->() const { return entry; }
};

inline Iter End()
{
	Iter it = { 0 };
	return it;
}

inline Iter Find(ScatterTable& aTable, void* const& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, arKey, 0);
	Entry* result = 0;
	if (aTable.entries)
	{
		Entry* e = &aTable.entries[hash & (aTable.capacity - 1)];
		if (e && e->next)
		{
			do
			{
				if (e->key == arKey)
				{
					result = e;
					break;
				}
				e = e->next;
			} while (e && e != aTable.sentinel);
		}
	}
	Iter it = { result };
	return it;
}

inline bool Get(ScatterTable& aTable, void* const& arKey, void*& arOut)
{
	Iter it = Find(aTable, arKey);
	const bool found = it != End();
	if (found)
		arOut = it->value;
	return found;
}

bool IsSyncEvent_SubgraphIdentifier_BSFixedString(void** apThis, void* apArg1)
{
	void* v;
	return Get(SyncAnimData_2, *apThis, v) && SyncData_ContainsEvent(v, apArg1);
}
}   // namespace ns_IsSyncEvent

// @f4 0x140813fd0
namespace ns_lambda_78923bfc_operator_call {
struct Object
{
    char pad00[8];
    volatile long refCount;     // 0x08
    char pad0c[0x94];
    int count;                  // 0xa0
};

extern BSTArrayHeapAllocator DeferredSceneRemovalA_2;
extern BSTArrayBase DeferredSceneRemovalA_iSize;

void BGSSynchronizedAnimationInstance_MoveActorsPostPhysics(Object* object);

int lambda_78923bfc_operator_call(void* unused, Object** slot, bool* empty)
{
    *empty = (*slot)->count == 0;
    if (!*empty)
    {
        BGSSynchronizedAnimationInstance_MoveActorsPostPhysics(*slot);
        return 1;
    }
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DeferredSceneRemovalA_2);
    uint32_t capacity = DeferredSceneRemovalA_2.capacity;
    uint32_t index = DeferredSceneRemovalA_iSize.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        Object** entry = (Object**)DeferredSceneRemovalA_2.data + index;
        if (entry)
        {
            *entry = *slot;
            if (*slot)
                _InterlockedIncrement(&(*slot)->refCount);
        }
    }
    return 1;
}
}   // namespace ns_lambda_78923bfc_operator_call

// @f4 0x1408140c0
namespace ns_lambda_418f8121_operator_call {
// A reference-counted object that keeps a pending count at +0xa0.
struct CountedObject {
    void* vtable;
    long refCount;
    char pad0C[0xa0 - 0x0c];
    uint32_t pendingCount;
};

// A counted pointer to such an object; copying it takes a reference.
struct ObjectPointer {
    ObjectPointer(const ObjectPointer& other) : object(other.object)
    {
        if (other.object)
            _InterlockedIncrement(&other.object->refCount);
    }

    CountedObject* object;
};

struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
};

extern ObjectArray DeferredSceneRemovalA_2;

bool BGSSynchronizedAnimationInstance_ContainsCharacterRefr(CountedObject* object, const uint32_t& key, int flags);
void BGSSynchronizedAnimationInstance_RevertActorForSyncAnim(CountedObject* object, void* other);
bool BGSSynchronizedAnimationInstance_IsActorFlaggedforEarlyExit(CountedObject* object, void* other);

// The state a visitor carries: a key to look up and a second object to link.
struct ObjectVisitor {
    const uint32_t* key;
    void** other;

    int lambda_418f8121_operator_call(ObjectPointer& pointer, bool& added);
};

// Visits one object: if it accepts the key, lowers its pending count, links the second object to it and,
// unless it already holds that object, appends it to the global list and reports it as added.
int ObjectVisitor::lambda_418f8121_operator_call(ObjectPointer& pointer, bool& added)
{
    added = false;
    if (pointer.object) {
        uint32_t lookupKey = *key;
        if (BGSSynchronizedAnimationInstance_ContainsCharacterRefr(pointer.object, lookupKey, 0)) {
            if (pointer.object->pendingCount)
                --pointer.object->pendingCount;
            if (*other)
                BGSSynchronizedAnimationInstance_RevertActorForSyncAnim(pointer.object, *other);
            if (!*other || !BGSSynchronizedAnimationInstance_IsActorFlaggedforEarlyExit(pointer.object, *other)) {
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&DeferredSceneRemovalA_2);
                uint32_t index = DeferredSceneRemovalA_2.AddUninitialized(functor, DeferredSceneRemovalA_2.capacity, sizeof(ObjectPointer));
                if (index != 0xFFFFFFFF)
                    new (static_cast<ObjectPointer*>(DeferredSceneRemovalA_2.data) + index) ObjectPointer(pointer);
                added = true;
            }
        }
    }
    return 1;
}
}   // namespace ns_lambda_418f8121_operator_call

// @f4 0x1408141f0
namespace ns_lambda_f37ef498_operator_call {
struct Object;
struct Type1_8;
struct Arg1;
struct Type3_0;
struct Type4_0;

struct Object
{
	Type3_0* p0;
	Type1_8* p8;
};

struct Type1_8
{
	int u0;
};

struct Member10_Arg1
{
	char data[0x40];
};

struct Arg1
{
	char pad00[0x10];
	Member10_Arg1 k10;
	unsigned int u50;
};

struct Type3_0
{
	Type4_0* p0;
};

struct Type4_0
{
	unsigned int a0[1];
};

void BSCRC32_GenerateCRC_u_int_void_u_int_u_int(Type4_0*, void*, unsigned int, unsigned int);

unsigned int lambda_f37ef498_operator_call(Object* apThis, Arg1* apArg1)
{
	apThis->p0->p0->a0[apThis->p8->u0] = apArg1->u50;
	++apThis->p8->u0;
	Type4_0* v0 = &apThis->p0->p0[apThis->p8->u0];
	apThis->p8->u0 = (unsigned int)apThis->p8->u0 + 1;
	BSCRC32_GenerateCRC_u_int_void_u_int_u_int(v0, &apArg1->k10, 0x40, 0);
	return 1;
}
}   // namespace ns_lambda_f37ef498_operator_call

// @f4 0x140814260
namespace ns_lambda_7be37b06_operator_call {
struct IdPair
{
    uint32_t low;  // +0x0
    uint32_t high; // +0x4
};

struct Holder
{
    IdPair* id; // +0x0
};

struct StreamVTable
{
    void (*reserved0)(void*);
    void (*reserved1)(void*);
    void (*release)(void*);
};

struct StreamObject
{
    StreamVTable* vtable; // +0x0
    uint32_t reserved;    // +0x8
    volatile long flags;  // +0xc
};

struct SyncOwner
{
    StreamObject* data; // +0x0
};

void ReadSyncAnimData_BSResourceNiBinaryStream(void*);
void BSResourceNiBinaryStream_ctor_BSResourceNiBinaryStream(void*, void*, uint8_t, uint8_t);
void BSResourceNiBinaryStream_dtor(void*);

int lambda_7be37b06_operator_call(Holder* holder, IdPair* id, SyncOwner* owner)
{
    struct { __int64 q[6]; } lframe;
    uint8_t resolvedSyncFile = 1;

    IdPair* otherId = holder->id;
    uint32_t lowB = id->low;
    uint32_t highB = id->high;
    uint32_t highA = otherId->high;
    uint64_t shiftedB = (uint64_t)highB << 32;
    SyncOwner* savedOwner = owner;
    uint64_t idB = shiftedB | lowB;
    uint32_t lowA = otherId->low;
    uint64_t shiftedA = (uint64_t)highA << 32;
    uint64_t idA = shiftedA | lowA;
    if (idB != idA)
    {
        BSResourceNiBinaryStream_ctor_BSResourceNiBinaryStream(&lframe, savedOwner, resolvedSyncFile, resolvedSyncFile);
        ReadSyncAnimData_BSResourceNiBinaryStream(&lframe);
        StreamObject* syncData = savedOwner->data;
        long oldFlags;
        long newFlags;
        do
        {
            oldFlags = syncData->flags;
            newFlags = oldFlags & (long)0xfffffff1;
        } while (_InterlockedCompareExchange(&syncData->flags, newFlags, oldFlags) != oldFlags);
        syncData->vtable->release(syncData);
        BSResourceNiBinaryStream_dtor(&lframe);
    }
    return 1;
}
}   // namespace ns_lambda_7be37b06_operator_call

// @f4 0x140814300
namespace ns_lambda_45a9deeb_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_2;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_45a9deeb_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_45a9deeb_operator_call

// @f4 0x140814380
namespace ns_lambda_0bb2ccd4_operator_call {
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

extern RegistryHost* BSTSingletonSDMBase_pinstanceS;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_0bb2ccd4_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_0bb2ccd4_operator_call

// @f4 0x140814410
namespace ns_lambda_5ed2a777_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_5ed2a777_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_5ed2a777_operator_call

// @f4 0x140814430
namespace ns_lambda_5ed2a777_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_5ed2a777_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_5ed2a777_helper_func_cdecl

// @f4 0x140814480
namespace ns_lambda_85f37cfc_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_85f37cfc_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_85f37cfc_operator_call

// @f4 0x1408144d0
namespace ns_lambda_85f37cfc_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_85f37cfc_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_85f37cfc_helper_func_cdecl

// @f4 0x1408145b0
namespace ns_lambda_977fa0c9_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_977fa0c9_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_977fa0c9_operator_call

// @f4 0x1408145f0
namespace ns_lambda_8736ed3c_operator_call {
class VisitedItem;

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(VisitedItem* item);  // handles one item

// src: reasoned name (one instance of a visitor template). Hands the item its holder points at to the handler and
// asks for the next.
uint32_t lambda_8736ed3c_operator_call(VisitedItem* const* const& holder)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*holder);
    return 1;
}
}   // namespace ns_lambda_8736ed3c_operator_call

// @f4 0x140814630
namespace ns_lambda_17f6302a_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_17f6302a_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_17f6302a_operator_call

// @f4 0x140814660
namespace ns_AddUnique_BGSSynchronizedAnimationManager {
// A small array of 32-bit values: two kept inline (flag bit 31 of the first word), more on the heap.
struct SmallValueArray
{
	unsigned int m_capacityAndFlags;
	unsigned int m_pad04;
	union
	{
		unsigned int* m_heap;
		unsigned int m_inline[2];
	};
	unsigned int m_size;

	unsigned int Find(const unsigned int& a_value)
	{
		unsigned int size = m_size;
		unsigned int index = 0xFFFFFFFF;
		for (unsigned int i = 0; i < size && index == 0xFFFFFFFF; ++i)
		{
			unsigned int* items = (m_capacityAndFlags & 0x80000000) ? m_inline : m_heap;
			if (items[i] == a_value)
				index = i;
		}
		return index;
	}

	unsigned int BSTArray_Add_BGSSynchronizedAnimationManager(const unsigned int& a_value);
	unsigned int AddUnique_BGSSynchronizedAnimationManager(const unsigned int& a_value);
};

// Returns the index of the value, appending it first when the array does not hold it yet.
unsigned int SmallValueArray::AddUnique_BGSSynchronizedAnimationManager(const unsigned int& a_value)
{
	unsigned int index = Find(a_value);
	if (index == 0xFFFFFFFF)
		index = BSTArray_Add_BGSSynchronizedAnimationManager(a_value);
	return index;
}
}   // namespace ns_AddUnique_BGSSynchronizedAnimationManager

// @f4 0x1408146d0
namespace ns_BSCRC32_CRC_SubgraphIdentifier_SubgraphIdentifier_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_SubgraphIdentifier_SubgraphIdentifier_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_SubgraphIdentifier_SubgraphIdentifier_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_SubgraphIdentifier_SubgraphIdentifier_u_int

// @f4 0x1408146f0
namespace ns_BSCRC32_CRC_SubgraphIdentifier_SubgraphIdentifier_u_int_BSIntToType_8 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_SubgraphIdentifier_SubgraphIdentifier_u_int_BSIntToType_8(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, flags);
    return handle.value;
}
}   // namespace ns_BSCRC32_CRC_SubgraphIdentifier_SubgraphIdentifier_u_int_BSIntToType_8

// @f4 0x140814750
namespace ns_BSTArray_ConditionalRemove_lambda_418f8121_bool {
// src: RTTI. The instance is destroyed when its last intrusive reference is released.
class BGSSynchronizedAnimationInstance {
public:
    virtual ~BGSSynchronizedAnimationInstance();

    volatile long refCount;
};

// src: PC_PDB_2019 0x14081ae10
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
};

// src: PC_PDB_2019 0x14081ae10
template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    ~BSTSmartPointer() { RefCountPolicy::Release(object); }

private:
    T* object;
};

// src: PC_PDB_2019 0x14081af00
template <class T>
class BSTArrayIterator {
public:
    template <class Array>
    BSTArrayIterator(Array& array, uint32_t index)
    {
        if (array.size == 0) {
            element = nullptr;
        } else {
            element = static_cast<T*>(array.data) + index;
        }
    }
    ~BSTArrayIterator() {}

    T& operator*() const { return *element; }
    bool operator!=(const BSTArrayIterator& other) const { return element != other.element; }
    BSTArrayIterator& operator++()
    {
        ++element;
        return *this;
    }

private:
    T* element;
};

namespace BSContainer {
// src: PC_PDB_2019 and the predicate's continuation test.
enum ForEachResult { kStop, kContinue };
}

// src: PC_PDB_2019 0x140814750
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(uint32_t index, uint32_t count);

    template <class Functor>
    void ConditionalRemove(const Functor& aFunctor, bool abRemoveFast);

private:
    typedef BSTArrayIterator<T> Iterator;

    T* Elements() { return static_cast<T*>(this->data); }
};

typedef BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount> AnimationInstancePtr;
class RemoveAnimationPredicate;  // src: PC_PDB_2019 0x1408140c0

BSContainer::ForEachResult lambda_418f8121_operator_call(const RemoveAnimationPredicate& predicate,
                                        const AnimationInstancePtr& instance, bool& shouldDelete);

// src: PC_PDB_2019 0x140814750
template <>
template <>
void BSTArray<AnimationInstancePtr, BSTArrayHeapAllocator>::ConditionalRemove(
    const RemoveAnimationPredicate& aFunctor, bool abRemoveFast)
{
    Iterator&& curr = Iterator(*this, 0);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (curr != Iterator(*this, size) && result == BSContainer::kContinue) {
        bool bshouldDelete = false;
        result = lambda_418f8121_operator_call(aFunctor, *curr, bshouldDelete);
        if (bshouldDelete) {
            if (abRemoveFast) {
                AnimationInstancePtr* elements = Elements();
                const uint32_t index = static_cast<uint32_t>(&*curr - elements);
                const uint32_t remaining = size - index - 1;
                const uint32_t moveCount = remaining < 1 ? remaining : 1;
                elements[index].~AnimationInstancePtr();
                MoveItems(Elements(), index, size - moveCount, moveCount, sizeof(AnimationInstancePtr));
                --size;
                const Iterator& next = Iterator(*this, index);
                curr = next;
            } else {
                const uint32_t index = static_cast<uint32_t>(&*curr - Elements());
                Remove(index, 1);
                const Iterator& next = Iterator(*this, index);
                curr = next;
            }
        } else {
            ++curr;
        }
    }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_418f8121_bool

// @f4 0x140814e10
namespace ns_BSResource_EntryDBBase_DirectoryForEachStream_u_int_lambda_7be37b06 {
struct FileID
{
    FileID* BSResource_FileID_ctor_u_int_u_int(uint32_t first, uint32_t second);

    uint32_t low;
    uint32_t high;
};

struct EntryID
{
    EntryID()
    {
        fileId.low = 0;
        fileId.high = 0;
        type = 0;
    }
    explicit EntryID(uint32_t entryType)
    {
        fileId.BSResource_FileID_ctor_u_int_u_int(0, 0);
        type = entryType;
    }

    FileID fileId;
    uint32_t type;
};

struct StreamObject
{
    virtual ~StreamObject();
    virtual void unk08();
    virtual void unk10();

    uint32_t unk08Value;
    long refCountAndFlags;

    void ClearFlag()
    {
        for (;;)
        {
            long oldValue = refCountAndFlags;
            long newValue = oldValue & 0xFFFFFFF1;
            if (_InterlockedCompareExchange(&refCountAndFlags, newValue, oldValue) == oldValue)
                break;
        }
        unk10();
    }

    void DecRef()
    {
        long current = refCountAndFlags;
        long expected;
        long nextValue;
        do
        {
            expected = current;
            nextValue = expected - 0x1000;
            current = _InterlockedCompareExchange(&refCountAndFlags, nextValue, expected);
        } while (current != expected);
        if ((nextValue & 0xFFFFF000) == 0)
            delete this;
    }
};

struct BinaryStream
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct Database
{
    void BSResource_SDirectory2_Goto(const EntryID* id);
    bool BSResource_SDirectory2_Next_BSResourceArchive2(EntryID* id, StreamObject** stream);
    void BSResource_SDirectory2_HandlePolicy_ReleaseReader();
};

void BSResource_SDirectory2_GetReader(Database** database);
void BSResourceNiBinaryStream_ctor_BSResourceNiBinaryStream(BinaryStream* stream, StreamObject** source, bool flag1, bool flag2);
void* ReadSyncAnimData_BSResourceNiBinaryStream(BinaryStream* stream);
void BSResourceNiBinaryStream_dtor(BinaryStream* stream);

struct Query;

uint32_t BSResource_EntryDBBase_DirectoryForEachStream_u_int_lambda_7be37b06(Query* query, uint32_t type, FileID** target)
{
    EntryID id;
    StreamObject* stream = 0;
    Database* database;
    BSResource_SDirectory2_GetReader(&database);

    uint32_t result = 1;
    EntryID start(type);
    database->BSResource_SDirectory2_Goto(&start);

    while (database->BSResource_SDirectory2_Next_BSResourceArchive2(&id, &stream) && id.type == type)
    {
        uint64_t currentId = ((uint64_t)id.fileId.high << 32) | id.fileId.low;
        uint64_t targetId = ((uint64_t)(*target)->high << 32) | (*target)->low;
        if (currentId != targetId)
        {
            BinaryStream fileStream;
            BSResourceNiBinaryStream_ctor_BSResourceNiBinaryStream(&fileStream, &stream, true, true);
            ReadSyncAnimData_BSResourceNiBinaryStream(&fileStream);
            stream->ClearFlag();
            BSResourceNiBinaryStream_dtor(&fileStream);
        }
        result = 0;
    }
    database->BSResource_SDirectory2_HandlePolicy_ReleaseReader();
    if (stream)
        stream->DecRef();
    return result;
}
}   // namespace ns_BSResource_EntryDBBase_DirectoryForEachStream_u_int_lambda_7be37b06

// @f4 0x140814f70
namespace ns_Find_BGSSynchronizedAnimationManager {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item at or
// after start equal to item, or -1.
int32_t Find_BGSSynchronizedAnimationManager(const PointerArray* array, void* const& item, uint32_t start)
{
    int32_t index = -1;
    for (uint32_t i = start; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSSynchronizedAnimationManager

// @f4 0x140814fc0
namespace ns_Find_BGSSynchronizedAnimationManager_2 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray find, one instance of the template). Returns the index of the first item equal to
// item, or -1.
int32_t Find_BGSSynchronizedAnimationManager_2(const PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (static_cast<void* const*>(array->data)[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSSynchronizedAnimationManager_2

// @f4 0x140818030
namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSSynchronizedAnimationManager_2 {
struct UnkTyped
{
    void* type;  // 00
};

struct UnkOwner
{
    void* handler;  // 00
};

extern void* BShkbAnimationGraph_GraphTypeName;

UnkTyped* BShkbAnimationGraph_GetGraphTypeImpl(void* object);
int GetAnimTimeFunctor_operator_call(void* handler, void* object, UnkTyped* typed);
int AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSSynchronizedAnimationManager_2(UnkOwner* owner, void** object)
{
    int result = 1;
    if (*object)
    {
        UnkTyped* typed = BShkbAnimationGraph_GetGraphTypeImpl(*object);
        if (typed->type == BShkbAnimationGraph_GraphTypeName)
        {
            result = GetAnimTimeFunctor_operator_call(owner->handler, *object, typed);
        }
    }
    return result;
}
}   // namespace ns_AnimationSystemUtils_VisithkbGraphFunctor_operator_call_BGSSynchronizedAnimationManager_2

// @f4 0x140818090
namespace ns_ChangeRegistrationForTransformDelta_operator_call {
// Link endpoint embedded in the objects being connected.
struct LinkEndpoint
{
    uint8_t endpointData[0x10];

    void BSTEventSource_BSTransformDeltaEvent_UnregisterSink(LinkEndpoint* first);
    void BSTEventSource_BSTransformDeltaEvent_RegisterSink(LinkEndpoint* second);
};

// Data in front of the endpoint of a source object.
struct SourceHeader
{
    uint8_t headerData[0x140];
};

// Source object; its endpoint sits at 0x140.
struct SourceObject : SourceHeader, LinkEndpoint
{
};

// Data in front of the endpoint of a target object.
struct TargetHeader
{
    uint8_t headerData[0x170];
};

// Target object; its endpoint sits at 0x170.
struct TargetObject : TargetHeader, LinkEndpoint
{
};

void BGSSynchronizedAnimationInstance_SetTransformDeltaSource(LinkEndpoint* endpoint, SourceObject* source, LinkEndpoint* target);

// Connection between an endpoint and a source, in either direction.
struct LinkRequest
{
    LinkEndpoint* endpoint;
    SourceObject* source;  // 0x08
    bool reversed;         // 0x10

    int ChangeRegistrationForTransformDelta_operator_call(TargetObject* target);
};

// Links the target's endpoint to the request's endpoint and source in the requested order; always returns 1.
int LinkRequest::ChangeRegistrationForTransformDelta_operator_call(TargetObject* target)
{
    if (reversed)
    {
        target->BSTEventSource_BSTransformDeltaEvent_UnregisterSink(source);
        target->BSTEventSource_BSTransformDeltaEvent_RegisterSink(endpoint);
        BGSSynchronizedAnimationInstance_SetTransformDeltaSource(endpoint, source, target);
    }
    else
    {
        target->BSTEventSource_BSTransformDeltaEvent_UnregisterSink(endpoint);
        target->BSTEventSource_BSTransformDeltaEvent_RegisterSink(source);
    }
    return 1;
}
}   // namespace ns_ChangeRegistrationForTransformDelta_operator_call

// @f4 0x140818150
namespace ns_GetAnimTimeFunctor_operator_call {
struct Localm68;
struct Arg1;
struct Localm98;
struct Object;

struct Localm68
{
	char pad00[0x60];
};

struct Member1c8_Arg1
{
	char data[0x8];
};

struct Arg1
{
	char pad00[0x1c8];
	Member1c8_Arg1 k1c8;
};

struct Localm98
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
	void* p20;
	unsigned __int64 u28;
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

extern void* ClipTimeVisitor_vftable[];
void hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(void*, void*, unsigned int, unsigned int);
void BShkbAnimationGraph_VisitGraph(Arg1*, void*);
void BSAnimGraphVisit_BShkbVisitor_dtor(void*);
void hkbContext_dtor(void*);

unsigned int GetAnimTimeFunctor_operator_call(Object* apThis, Arg1* apArg1)
{
	Localm98 kLocalm98;
	Localm68 kLocalm68;
	hkbContext_ctor_hkbCharacter_hkbPhysicsInterface_hkbAttachmentManager(&kLocalm68, &apArg1->k1c8, 0, 0);
	kLocalm98.pVtable = ClipTimeVisitor_vftable;
	kLocalm98.u18 = apThis->u0;
	kLocalm98.u8 = 0;
	kLocalm98.p20 = &kLocalm68;
	unsigned __int64 v0 = apThis->u8;
	kLocalm98.u10 = 1;
	kLocalm98.u28 = v0;
	BShkbAnimationGraph_VisitGraph(apArg1, &kLocalm98);
	BSAnimGraphVisit_BShkbVisitor_dtor(&kLocalm98);
	hkbContext_dtor(&kLocalm68);
	return 0;
}
}   // namespace ns_GetAnimTimeFunctor_operator_call

// @f4 0x140818200
namespace ns_BSTEventSink_BSTransformDeltaEvent_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTEventSink_BSTransformDeltaEvent_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_BSTransformDeltaEvent_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTEventSink_BSTransformDeltaEvent_vftable;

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
}   // namespace ns_BSTEventSink_BSTransformDeltaEvent_scalar_deleting_dtor

// @f4 0x140818250
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSynchronizedAnimationManager {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Heap object whose destructor clears the reference at 0x10.
struct ClearedReference
{
    uint8_t pad00[0x10];
    void* target;  // 0x10

    ~ClearedReference() { target = 0; }

    ClearedReference* BSTScatterTableEntry_scalar_deleting_dtor_BGSSynchronizedAnimationManager(uint32_t flags);
};

// Deleting destructor: destroys the object and frees it when asked to.
ClearedReference* ClearedReference::BSTScatterTableEntry_scalar_deleting_dtor_BGSSynchronizedAnimationManager(uint32_t flags)
{
    this->~ClearedReference();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSynchronizedAnimationManager

// @f4 0x1408182a0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSynchronizedAnimationManager_2 {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_BGSSynchronizedAnimationManager_2(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_BGSSynchronizedAnimationManager_2(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSynchronizedAnimationManager_2

// @f4 0x1408182f0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSynchronizedAnimationManager_3 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSSynchronizedAnimationManager_3(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSSynchronizedAnimationManager_3

// @f4 0x140818350
namespace ns_BSTSmartPointer_scalar_deleting_dtor_BGSSynchronizedAnimationManager {
// src: modding community (BSIntrusiveRefCounted: a reference count at +8 of an object deleted through its virtual
// destructor when the count reaches zero)
class IntrusiveCountedObject {
public:
    virtual ~IntrusiveCountedObject();

    long refCount;  // 08
};

// src: modding community (BSTSmartPointer with the intrusive reference count: one counted reference)
struct IntrusiveCountedPointer {
    IntrusiveCountedObject* object;
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one intrusively counted
// reference, written out). Drops the reference, deleting the object when it was the last, and returns the holder's
// memory to the engine heap when bit 0 of flags is set.
IntrusiveCountedPointer* BSTSmartPointer_scalar_deleting_dtor_BGSSynchronizedAnimationManager(IntrusiveCountedPointer* holder, uint32_t flags)
{
    IntrusiveCountedObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_BGSSynchronizedAnimationManager

// @f4 0x1408183c0
namespace ns_BSTTuple_scalar_deleting_dtor_BGSSynchronizedAnimationManager {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

// src: reasoned name. An object seen only as the parts its destructor destroys.
struct DeletedObject {
    char unk000[0x58];
    char part058[8];  // 58
};

void BSFixedString_dtor(void* part);  // destroys a member

// src: reasoned name (a scalar deleting destructor, written out). Destroys the member at +0x58,
// then returns the memory to the engine heap when bit 0 of flags is set.
void* BSTTuple_scalar_deleting_dtor_BGSSynchronizedAnimationManager(DeletedObject* object, unsigned int flags)
{
    BSFixedString_dtor(object->part058);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BGSSynchronizedAnimationManager

// @f4 0x140818420
namespace ns_BSTTuple_scalar_deleting_dtor_BGSSynchronizedAnimationManager_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSFixedString_dtor(void* string);  // BSFixedString's destructor (releases the handle)

// src: reasoned name. A heap object holding BSFixedStrings at +0 and +0x58.
struct TwoStringHolder58 {
    void* first;          // 00 (a BSFixedString)
    char unk08[0x50];
    void* second;         // 58 (a BSFixedString)
};

// src: reasoned name (the scalar deleting destructor of such an object, written out). Releases the strings
// (second first) and returns the memory to the engine heap when bit 0 of flags is set.
TwoStringHolder58* BSTTuple_scalar_deleting_dtor_BGSSynchronizedAnimationManager_2(TwoStringHolder58* holder, uint32_t flags)
{
    BSFixedString_dtor(&holder->second);
    BSFixedString_dtor(&holder->first);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace ns_BSTTuple_scalar_deleting_dtor_BGSSynchronizedAnimationManager_2

// @f4 0x140818490
namespace ns_BGSSynchronizedAnimationInstance_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSSynchronizedAnimationInstance_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSynchronizedAnimationInstance_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSSynchronizedAnimationInstance_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSSynchronizedAnimationInstance_scalar_deleting_dtor

// @f4 0x1408184f0
namespace ns_BGSSynchronizedAnimationManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSSynchronizedAnimationManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSSynchronizedAnimationManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSSynchronizedAnimationManager_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSSynchronizedAnimationManager_scalar_deleting_dtor

// @f4 0x140818550
namespace ns_CharacterData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void CharacterData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* CharacterData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    CharacterData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_CharacterData_scalar_deleting_dtor

// @f4 0x1408185b0
namespace ns_ClipTimeVisitor_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSAnimGraphVisit_BShkbVisitor_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* ClipTimeVisitor_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSAnimGraphVisit_BShkbVisitor_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_ClipTimeVisitor_scalar_deleting_dtor

// @f4 0x140818610
namespace ns_ISynchronizedAnimationSingleton_scalar_deleting_dtor {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char ISynchronizedAnimationSingleton_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* ISynchronizedAnimationSingleton_scalar_deleting_dtor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &ISynchronizedAnimationSingleton_vftable;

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
}   // namespace ns_ISynchronizedAnimationSingleton_scalar_deleting_dtor

// @f4 0x140818660
namespace ns_SyncData_scalar_deleting_dtor {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct Member
{
    void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_3(); // destructor

    uint8_t unk00[8];
};

struct Object
{
    Object* SyncData_scalar_deleting_dtor(uint32_t flags);
    void              BSTObjectArena_Clear_BGSSynchronizedAnimationManager(bool full); // base class destructor

    uint8_t          unk00[0x40];
    Member member; // 0x40
};

// Deleting destructor: destroys the member and the base, and frees the object when bit 0 is set.
Object* Object::SyncData_scalar_deleting_dtor(uint32_t flags)
{
    member.BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_3();
    BSTObjectArena_Clear_BGSSynchronizedAnimationManager(true);
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_SyncData_scalar_deleting_dtor

// @f4 0x1408186d0
namespace ns_SynchronizedAnimationSingleton_scalar_deleting_dtor {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, unsigned int*);

class SynchronizedAnimationSingleton;
extern SynchronizedAnimationSingleton* BSTSingletonSDMBase_pinstanceS_105;

// src: RTTI
class ISynchronizedAnimationSingleton {
public:
    virtual ~ISynchronizedAnimationSingleton() {}
};

class SynchronizedAnimationSingleton : public ISynchronizedAnimationSingleton {
public:
    ~SynchronizedAnimationSingleton() { BSTSingletonSDMBase_pinstanceS_105 = NULL; }
    void* SynchronizedAnimationSingleton_scalar_deleting_dtor(unsigned int flags);

    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
    }
};

void* SynchronizedAnimationSingleton::SynchronizedAnimationSingleton_scalar_deleting_dtor(unsigned int flags)
{
    this->SynchronizedAnimationSingleton::~SynchronizedAnimationSingleton();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_SynchronizedAnimationSingleton_scalar_deleting_dtor

// @f4 0x140818740
namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_Add

// @f4 0x1408187a0
namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSource_BSTransformDeltaEvent_BSTArrayHeapAllocator_Add

// @f4 0x140818800
namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Add {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;  // 10
};

// src: reasoned name. One 0x150-byte item of the array.
struct ArrayItem150 {
    char unk[0x150];
};

void BSTArray_ConstructItems_u_int_u_int_CharacterData(AlignedHeapArrayParts* array, uint32_t index, uint32_t count, const ArrayItem150& value);  // constructs items

// src: reasoned name (BSTArray<T, A>::push_back, one instance of the template). Makes room for one 0x150-byte item
// through the allocator functor and copies the value in; returns its index, or -1.
uint32_t BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Add(AlignedHeapArrayParts* array, const ArrayItem150& value)
{
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(&array->allocator);
    uint32_t index = array->base.AddUninitialized(allocator, array->allocator.capacity, 0x150);
    if (index != 0xffffffff) {
        BSTArray_ConstructItems_u_int_u_int_CharacterData(array, index, 1, value);
    }
    return index;
}
}   // namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Add

// @f4 0x140818870
namespace ns_BSTArray_Add_BGSSynchronizedAnimationManager {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
struct SmallArray { uint32_t capacity; uint32_t padding; union { uint32_t* heap; uint32_t inlineData[2]; }; uint32_t count; };
struct Allocator { void* vtable; SmallArray* array; };
uint32_t BSTArrayBase_AddUninitialized(uint32_t*, Allocator*, uint32_t, uint32_t);
uint32_t BSTArray_Add_BGSSynchronizedAnimationManager(SmallArray* array, const uint32_t* value) {
 Allocator allocator = { BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable, array };
 uint32_t index = BSTArrayBase_AddUninitialized(&array->count, &allocator, array->capacity & 0x7fffffff, 4);
 if (index != uint32_t(-1)) { uint32_t* data = (array->capacity & 0x80000000) ? array->inlineData : array->heap; uint32_t* slot = data + index; if (slot) *slot = *value; }
 return index;
}
}   // namespace ns_BSTArray_Add_BGSSynchronizedAnimationManager

// @f4 0x1408188f0
namespace ns_BSTArray_Add_BGSSynchronizedAnimationManager_2 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// An object with an intrusive reference count at +8.
struct RefCountedEntry8 {
    void* m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer8 {
    RefCountedEntry8* m_object;

    EntryPointer8(const EntryPointer8& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A scrap array of smart pointers.
struct EntryPointerScrapArray : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t BSTArray_Add_BGSSynchronizedAnimationManager_2(const EntryPointer8& a_item);
};

// Appends a copy of a_item; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t EntryPointerScrapArray::BSTArray_Add_BGSSynchronizedAnimationManager_2(const EntryPointer8& a_item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(EntryPointer8));
    if (index != 0xFFFFFFFF)
        new (&static_cast<EntryPointer8*>(data)[index]) EntryPointer8(a_item);
    return index;
}
}   // namespace ns_BSTArray_Add_BGSSynchronizedAnimationManager_2

// @f4 0x140818960
namespace ns_BSTArray_Add_BGSSynchronizedAnimationManager_3 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_BGSSynchronizedAnimationManager_3(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BGSSynchronizedAnimationManager_3

// @f4 0x140818ac0
namespace ns_BSTObjectArena_Add_BGSSynchronizedAnimationManager_3 {
extern "C" void* BSTObjectArena_Reserve_BGSSynchronizedAnimationManager_2(void* self);
extern "C" void BSFixedString_ctor_BSFixedString(void* a, void* b);

struct Cls {
    uint8_t unk00[0x10];
    uint8_t unk10[0x30];
    uint8_t unk40[0x0c];
    float f4c;
    uint8_t unk50[0x08];
    uint8_t unk58[0x08];
};

extern "C" uint32_t BSTObjectArena_Add_BGSSynchronizedAnimationManager(Cls* self, Cls* src)
{
    Cls* obj = static_cast<Cls*>(BSTObjectArena_Reserve_BGSSynchronizedAnimationManager_2(self));
    if (obj != nullptr) {
        BSFixedString_ctor_BSFixedString(obj, src);
        __m128 xmm0 = _mm_load_ps(reinterpret_cast<const float*>(src->unk10));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk10), xmm0);
        xmm0 = _mm_load_ps(reinterpret_cast<const float*>(src->unk10 + 0x10));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk10 + 0x10), xmm0);
        xmm0 = _mm_load_ps(reinterpret_cast<const float*>(src->unk10 + 0x20));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk10 + 0x20), xmm0);
        obj->f4c = 1.0f;
        xmm0 = _mm_load_ps(reinterpret_cast<const float*>(src->unk40));
        _mm_store_ps(reinterpret_cast<float*>(obj->unk40), xmm0);
        *reinterpret_cast<uint32_t*>(obj->unk50) = *reinterpret_cast<const uint32_t*>(src->unk50);
        BSFixedString_ctor_BSFixedString(obj->unk58, src->unk58);
    }
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x30) - 1;
}
}   // namespace ns_BSTObjectArena_Add_BGSSynchronizedAnimationManager_3

// @f4 0x140818bc0
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Add {
// src: reasoned name. A container whose item count is at +0x38.
struct PushContainerBC0 {
    char unk00[0x38];
    uint32_t count;  // 38
};

void* BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(PushContainerBC0* container);  // makes room for one more item
void CharacterData_ctor(void* item, const void* value);  // constructs the item from the value

// src: reasoned name (one instance of a push template). Appends a copy of the value and returns the new item's
// index.
uint32_t BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Add(PushContainerBC0* container, const void* value)
{
    void* slot = BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(container);
    if (slot) {
        CharacterData_ctor(slot, value);
    }
    return container->count - 1;
}
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Add

// @f4 0x140818c00
namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BGSSynchronizedAnimationManager(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager

// @f4 0x140818c40
namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_2 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_2(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_2

// @f4 0x140818c80
namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_3 {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray on 16-byte aligned heap blocks, seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;                           // 10
};

// src: reasoned name (BSTArray<T, BSTAlignedHeapArrayAllocator<16>>::AddUninitialized, one instance of the
// template). Makes room for one more 0x150-byte item and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_3(AlignedHeapArrayParts* array)
{
    uint32_t capacity = array->allocator.capacity;
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(&array->allocator);
    return array->base.AddUninitialized(allocator, capacity, 0x150);
}
}   // namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_3

// @f4 0x140818cc0
namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_4 {
// The small-block allocator of a 32-bit-handle array. Its first word holds the capacity
// with the top bit set when the sole element is stored inline instead of on the heap.
// include/ does not model this allocator type yet.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlags;
    uint32_t pad0C;
    union {
        uint32_t* heapData;
        uint32_t inlineData;
    };
};

// The array object: its allocator first, then the shared element-count base.
struct HandleArray {
    BSTSmallArrayHeapAllocator<8> allocator;
    BSTArrayBase base;
};

// Adds one uninitialized 32-bit handle to the array and returns its index.
uint32_t BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_4(HandleArray* self)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> functor(&self->allocator);
    return self->base.AddUninitialized(functor, self->allocator.capacityAndFlags & 0x7FFFFFFF, sizeof(uint32_t));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_4

// @f4 0x140818d00
namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_5 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_5(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_5

// @f4 0x140818d40
namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_6 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_6(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_AddUninitialized_BGSSynchronizedAnimationManager_6

// @f4 0x140818d80
namespace ns_BSTObjectArenaHeapAlignAlloc_16_Allocate {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTObjectArenaHeapAlignAlloc_16_Allocate(void*, uint32_t bytes)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 16, true);
}
}   // namespace ns_BSTObjectArenaHeapAlignAlloc_16_Allocate

// @f4 0x140818dd0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSynchronizedAnimationManager {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSynchronizedAnimationManager(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSynchronizedAnimationManager

// @f4 0x140818e20
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSynchronizedAnimationManager_2 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSynchronizedAnimationManager_2(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSynchronizedAnimationManager_2

// @f4 0x140818e70
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSynchronizedAnimationManager_3 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSSynchronizedAnimationManager_3(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSSynchronizedAnimationManager_3

// @f4 0x140818ec0
namespace ns_BSTObjectArena_Begin_BGSSynchronizedAnimationManager {
struct StreamChunk
{
    uint8_t payload[0xc00];
    uint8_t* nextPayload;
};

struct StreamIterator
{
    uint8_t* position;
    StreamChunk* chunk;

    StreamIterator(uint8_t* position, StreamChunk* chunk) : position(position), chunk(chunk) {}
    StreamIterator(const StreamIterator& other) : position(other.position), chunk(other.chunk) {}
};

struct ChunkStream
{
    size_t length;
    StreamChunk* firstChunk;
    StreamChunk* lastChunk;
    StreamChunk* writeChunk;
    size_t capacity;
    uint8_t* readPosition;
    uint8_t* writePosition;

    StreamIterator BSTObjectArena_Begin_BGSSynchronizedAnimationManager() const;
};

inline uint8_t* NextReadablePosition(uint8_t* position, StreamChunk* chunk)
{
    if (chunk && position >= chunk->payload + sizeof(chunk->payload))
    {
        uint8_t* next = chunk->nextPayload;
        if (next)
            position = next;
    }
    return position;
}

StreamIterator ChunkStream::BSTObjectArena_Begin_BGSSynchronizedAnimationManager() const
{
    uint8_t* end = writePosition;
    uint8_t* position = readPosition;
    return end == position
        ? StreamIterator(NextReadablePosition(position, writeChunk), 0)
        : StreamIterator(firstChunk ? end : 0, firstChunk);
}
}   // namespace ns_BSTObjectArena_Begin_BGSSynchronizedAnimationManager

// @f4 0x140818f30
namespace ns_BSTObjectArena_Begin_BGSSynchronizedAnimationManager_2 {
// A position in the queue: the current item and the queue that owns it (null for the end).
struct QueueIterator {
    QueueIterator(char* item, void* owner) : item(item), owner(owner) {}
    char* item;
    void* owner;
};

// A block queue: items live in 0xc00-byte blocks; the link to the next block follows each block.
struct BlockQueue {
    void* owner;      // 00
    char pad08[8];
    char* block;      // 10
    char pad18[8];
    char* readPos;    // 20
    char* writePos;   // 28

    // The read position, moved to the next block when it is at the end of the current one.
    char* ReadItem() const
    {
        char* item = readPos;
        if (block != NULL)
        {
            char* const* link = reinterpret_cast<char* const*>(block + 0xc00);
            if (item >= reinterpret_cast<const char*>(link) && *link != NULL)
            {
                item = *link;
            }
        }
        return item;
    }

    QueueIterator BSTObjectArena_Begin_BGSSynchronizedAnimationManager_2() const;
};

// begin(): the first unread item, or the end iterator when the queue is empty.
QueueIterator BlockQueue::BSTObjectArena_Begin_BGSSynchronizedAnimationManager_2() const
{
    return writePos == readPos ? QueueIterator(ReadItem(), NULL)
                               : QueueIterator(owner ? writePos : NULL, owner);
}
}   // namespace ns_BSTObjectArena_Begin_BGSSynchronizedAnimationManager_2

// @f4 0x140818fa0
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Begin_void {
// src: reasoned name. A block of a chunked queue: 0x2a00 bytes of items, then the link to the next block.
struct QueueBlock2A00 {
    char items[0x2a00];    // 000
    QueueBlock2A00* next;  // 2a00
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition2A00 {
    QueuePosition2A00(char* item, QueueBlock2A00* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock2A00* block;  // 08
};

// src: reasoned name. A chunked queue of 0x2a00-byte blocks.
struct ChunkedQueue2A00 {
    void* unk00;           // 00
    QueueBlock2A00* first;  // 08
    void* unk10;           // 10
    QueueBlock2A00* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue2A00Reader : public ChunkedQueue2A00 {
public:
    QueuePosition2A00 BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Begin_void();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition2A00 ChunkedQueue2A00Reader::BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Begin_void()
{
    return writePosition == readPosition ? QueuePosition2A00(ReadStart(), 0)
                                         : QueuePosition2A00(first ? writePosition : 0, first);
}
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Begin_void

// @f4 0x140819010
namespace ns_BSTArray_Clear_BGSSynchronizedAnimationManager {
struct BSTEventSourceBSTransformDeltaEvent;  // BSTEventSource<BSTransformDeltaEvent>

// BSTArray<BSTEventSource<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSourceBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSourceBSTransformDeltaEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSSynchronizedAnimationManager

// @f4 0x140819040
namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Clear {
// An eight-byte interned string: only the text pointer is stored here. // src: PDB 1.10.155
struct FixedString
{
    const char* text;
};

// One synchronized-animation character record. // src: PDB 1.10.155
struct CharacterData
{
    char reserved0[0x100];           // +0x000
    FixedString name;                // +0x100
    char reserved1[8];               // +0x108
    BSTArrayHeapAllocator allocator; // +0x110
    BSTArrayBase base;               // +0x120
    char reserved2[4];               // +0x124
    FixedString sceneName;           // +0x128
    char reserved3[0x20];            // +0x130
};

// BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator> // src: PDB 1.10.155
struct CharacterArray
{
    CharacterData* pBuffer;        // +0x00
    unsigned __int64 reserved;     // +0x08
    unsigned int iSize;            // +0x10
};

extern "C" {
void BSTArrayBase_dtor(void* base);          // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_Deallocate(void* allocator);     // BSTArrayHeapAllocator::Deallocate
void BSTArrayHeapAllocator_dtor(void* allocator);     // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);         // BSTAlignedHeapArrayAllocatorBase::Deallocate
void BSFixedString_dtor(void* str);           // FixedString::~FixedString
}

// BSTArray<CharacterData, BSTAlignedHeapArrayAllocator<16>::Allocator>::Clear // src: PDB 1.10.155
void BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Clear(CharacterArray* this_, bool abFreeMemory)
{
    CharacterData* element = this_->pBuffer;
    if (element != nullptr)
    {
        unsigned int count = this_->iSize;
        if (count != 0)
        {
            unsigned __int64 remaining = count;
            CharacterData* cursor = element;
        loop_top:
            BSFixedString_dtor(&cursor->sceneName);
            if (cursor->allocator.data != nullptr)
            {
                BSTArrayHeapAllocator_Deallocate(&cursor->allocator);
                cursor->base.size = 0;
            }
            BSTArrayBase_dtor(&cursor->base);
            BSTArrayHeapAllocator_dtor(&cursor->allocator);
            BSFixedString_dtor(&cursor->name);
            ++cursor;
            if (--remaining)
                goto loop_top;
        }
        if (abFreeMemory)
            BSTAlignedHeapArrayAllocatorBase_Deallocate(this_);
        this_->iSize = 0;
    }
}
}   // namespace ns_BSTArray_CharacterData_BSTAlignedHeapArrayAllocator_16_Allocator_Clear

// @f4 0x1408190f0
namespace ns_BSTArray_Clear_BGSSynchronizedAnimationManager_2 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x8 bytes inline (count after the inline space).
struct SmallArray8 : public BSTSmallArrayHeapAllocator<0x8>, public BSTArrayBase {
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);  // frees the heap block of a small array

// src: reasoned name (BSTSmallArray<T>::clear, one instance of the template, written out as a free function; the
// items need no destructor). Empties the array, freeing the heap block when asked to.
void BSTArray_Clear_BGSSynchronizedAnimationManager(SmallArray8* array, bool freeMemory)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? array->inlineData : array->heapData;
    if (data) {
        if (freeMemory) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        }
        array->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSSynchronizedAnimationManager_2

// @f4 0x140819130
namespace ns_BSTArray_Clear_BGSSynchronizedAnimationManager_3 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_BGSSynchronizedAnimationManager_2(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BGSSynchronizedAnimationManager_3

// @f4 0x1408191f0
namespace ns_BSTObjectArena_Clear_BGSSynchronizedAnimationManager {
// Pool block deallocator and the string destructor, by placeholder address.
extern "C" {
void ScrapHeap_Deallocate(void* alloc, void* page);
void BSFixedString_dtor(void* str);
}

struct FixedStr {
    void* str;

    ~FixedStr() { BSFixedString_dtor(this); }
};

struct Item {
    uint8_t pad00[0x58];
    FixedStr str;
};

// One queue page: a full run of items, chained at +0xC00.
struct Page {
    Item items[32];
    Page* next;
};

// Chunked FIFO queue over pool-allocated pages.
struct ChunkQueue {
    void* alloc;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            ScrapHeap_Deallocate(alloc, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destructs every queued item, then unlinks every remaining page and, when
// freePages is set, returns the whole free list to the pool.
// src: reasoned name
void ChunkQueue::Clear(bool freePages)
{
    while (count != 0) {
        curItem->str.~FixedStr();
        Page* cur = head;
        ++curItem;
        if (curItem >= cur->items + 32) {
            Page* next = cur->next;
            if (cur == tail) {
                headPtr = NULL;
                curItem = NULL;
                tailNext = &head;
                tail = NULL;
            } else {
                curItem = next->items;
            }
            if (freePages) {
                ScrapHeap_Deallocate(alloc, cur);
            } else {
                cur->next = freeList;
                freeList = head;
            }
            head = next;
        }
        --count;
    }

    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }

    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;

    if (freePages) {
        while (freeList != NULL) {
            Page* next = freeList->next;
            ScrapHeap_Deallocate(alloc, freeList);
            freeList = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BGSSynchronizedAnimationManager

// @f4 0x140819340
namespace ns_BSTObjectArena_Clear_BGSSynchronizedAnimationManager_2 {
// src: reasoned name. Empties a block-chunked queue of 0x60-byte entries (two BSFixedStrings each): destroys the
// queued entries front to back, pops every block, resets the bookkeeping and, when asked, also frees the spare
// blocks kept for reuse.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    void* data;
};

extern int MemoryManager_Instance_uiinitFence;               // MemoryManager singleton init state
extern MemoryManager MemoryManager_Instance_cbuffer;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

struct QueuedEntry
{
    BSFixedString name;          // 00
    char unk08[0x58 - 0x08];
    BSFixedString extra;         // 58
};

struct QueueBlock
{
    ~QueueBlock() {}

    QueuedEntry* End() { return (QueuedEntry*)(storage + sizeof(storage)); }

    char storage[32 * sizeof(QueuedEntry)];   // 000: raw room for 32 entries, constructed in place
    QueueBlock* next;                         // c00

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(block, true);
    }
};

struct BlockQueue
{
    void Clear(bool freeSpareBlocks);

    QueueBlock* frontBlock;      // 00
    BlockQueue* self;            // 08
    void* unk10;                 // 10
    QueueBlock* spareBlocks;     // 18
    void* unk20;                 // 20
    QueuedEntry* front;          // 28
    uint32_t count;              // 30
};

void BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_2(BlockQueue* queue, bool freeBlock);

void BlockQueue::Clear(bool freeSpareBlocks)
{
    while (count) {
        front->~QueuedEntry();
        ++front;
        if (front >= frontBlock->End())
            BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_2(this, freeSpareBlocks);
        --count;
    }
    while (frontBlock)
        BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_2(this, freeSpareBlocks);
    self = this;
    unk10 = 0;
    unk20 = 0;
    front = 0;
    if (freeSpareBlocks) {
        while (spareBlocks) {
            QueueBlock* block = spareBlocks;
            QueueBlock* next = spareBlocks->next;
            delete block;
            spareBlocks = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BGSSynchronizedAnimationManager_2

// @f4 0x140819590
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Clear {
// src: PC_PDB_2019
class ScrapHeap {
public:
    void Deallocate(void* block);
};

// src: PC_PDB_2019
class BSFixedString {
    const char* text;
};

void BSFixedString_dtor(BSFixedString* string);
void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: reasoned name for the array members destroyed with CharacterData.
struct CharacterAnimationArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }
};

// src: PC_PDB_2019
struct __declspec(align(16)) CharacterData {
    std::aligned_storage<0x100, 16>::type animationData;
    BSFixedString characterName;
    std::aligned_storage<8, 8>::type characterState;
    CharacterAnimationArray animations;
    BSFixedString eventName;
    std::aligned_storage<0x18, 8>::type playbackData;

    ~CharacterData()
    {
        BSFixedString_dtor(&eventName);
        animations.Destroy();
        BSFixedString_dtor(&characterName);
    }
};

// src: PC_PDB_2019
template <int Alignment>
struct BSTObjectArenaScrapAlignAlloc {
    ScrapHeap* pHeap;

    void Deallocate(void* page) { pHeap->Deallocate(page); }
};

// src: PC_PDB_2019
template <class T, class Allocator, int PageSize>
class BSTObjectArena : private Allocator {
public:
    void Clear(bool abFreeMemory);

private:
    struct Page {
        T objects[PageSize];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    void RemoveHeadPage(bool abFreeMemory, Page* page, Page*& nextLink)
    {
        Page* next = nextLink;
        if (page == pCurr) {
            pCurrAddPos = nullptr;
            pCurrHeadPos = nullptr;
            ppTail = &pHead;
            pCurr = nullptr;
        } else {
            pCurrHeadPos = reinterpret_cast<char*>(next);
        }

        if (abFreeMemory) {
            this->Deallocate(page);
        } else {
            nextLink = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }
};

// src: PC_PDB_2019 0x140819590
template <>
void BSTObjectArena<CharacterData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool abFreeMemory)
{
    while (Size) {
        reinterpret_cast<CharacterData*>(pCurrHeadPos)->~CharacterData();
        Page* page = pHead;
        Page*& nextLink = page->pNext;
        pCurrHeadPos += sizeof(CharacterData);
        if (pCurrHeadPos >= reinterpret_cast<char*>(&nextLink)) {
            RemoveHeadPage(abFreeMemory, page, nextLink);
        }
        --Size;
    }

    while (pHead) {
        Page* page = pHead;
        Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = nullptr;
            pCurrHeadPos = nullptr;
            ppTail = &pHead;
            pCurr = nullptr;
        } else {
            pCurrHeadPos = reinterpret_cast<char*>(next);
        }

        if (abFreeMemory) {
            this->Deallocate(pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    pCurr = nullptr;
    pCurrAddPos = nullptr;
    pCurrHeadPos = nullptr;
    ppTail = &pHead;

    if (abFreeMemory) {
        while (pAvail) {
            Page* next = pAvail->pNext;
            this->Deallocate(pAvail);
            pAvail = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Clear

// @f4 0x140819740
namespace ns_BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager {
// One page of the arena: 32 tuples of 96 bytes, then the link that chains pages together.  // src: CommonLibF4
struct SceneEventPage {
	char buffer[0xC00];        // 32 * sizeof(BSTTuple<SubgraphIdentifier, SceneEventData>)
	SceneEventPage* pNext;     // src: PDB 1.10.155
};

// BSTObjectArena<BSTTuple<SubgraphIdentifier, BGSSynchronizedAnimationManager::SceneEventData>,
//                BSTObjectArenaScrapAlignAlloc<16>, 32>  // src: PDB 1.10.155
struct SceneEventTupleArena {
	void ClearFront(bool abFreeMemory);  // src: PDB 1.10.155

	char pad_00[0x08];         // BSTObjectArenaScrapAlignAlloc<16>: scrap heap pointer  // src: CommonLibF4
	SceneEventPage* pHead;     // 08 // src: PDB 1.10.155
	char pad_10[0x20];         // next-link tail, page tail, free list, end-of-lifetime pointer
	char* pCurrHeadPos;        // 30 // src: PDB 1.10.155
	int Size;                  // 38 // src: PDB 1.10.155
};

// BSTObjectArena<...>::RemoveHeadPage  // src: PDB 1.10.155
void BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager(SceneEventTupleArena* pArena, bool abFreeMemory);

// BSFixedString::~BSFixedString  // src: PDB 1.10.155
void BSFixedString_dtor(char* pString);

// Frees the front element of the arena: runs the tuple's BSFixedString destructor, steps over the
// 96-byte tuple and returns the page once its last element is consumed.
void SceneEventTupleArena::ClearFront(bool abFreeMemory)
{
	BSFixedString_dtor(pCurrHeadPos + 88);
	SceneEventPage* pHead = this->pHead;
	this->pCurrHeadPos += 96;
	if (this->pCurrHeadPos >= (char*)&pHead->pNext)
		BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager(this, abFreeMemory);
	--Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager

// @f4 0x140819790
namespace ns_BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager_2 {
// src: modding community (BSFixedString: one pooled string handle).
struct PooledStringHandle {
    void* handle;  // 00
};

void BSFixedString_dtor(PooledStringHandle* string);  // BSFixedString's destructor

// src: reasoned name. One 0x60-byte entry of the stack: two names at +0x58 and +0x0.
struct NamedStackEntry60 {
    PooledStringHandle name00;  // 00
    char unk08[0x50];
    PooledStringHandle name58;  // 58
};

// src: reasoned name. A stack of entries kept in 0xc00-byte blocks: the block at +0x0, the top at +0x28 and
// the count at +0x30.
struct NamedEntryStack60 {
    char* block;  // 00
    char unk08[0x20];
    NamedStackEntry60* top;  // 28
    uint32_t count;  // 30
};

void BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_2(NamedEntryStack60* stack, bool flag);  // moves to the next block

// src: reasoned name (one instance of a pop template). Destroys the top entry's names, steps past it (moving to the
// next block at the end of this one) and counts one entry less.
void BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager(NamedEntryStack60* stack, bool flag)
{
    NamedStackEntry60* entry = stack->top;
    BSFixedString_dtor(&entry->name58);
    BSFixedString_dtor(&entry->name00);
    stack->top = reinterpret_cast<NamedStackEntry60*>(reinterpret_cast<char*>(stack->top) + 0x60);
    if (reinterpret_cast<char*>(stack->top) >= stack->block + 0xc00) {
        BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_2(stack, flag);
    }
    --stack->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager_2

// @f4 0x1408197f0
namespace ns_BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager_3 {
struct StringHandle;
void BSFixedString_dtor(StringHandle** string); // releases a string handle

// One queued entry, 0x60 bytes.
struct QueueEntry
{
    StringHandle* first;  // 0x00
    uint64_t      unk08[10];
    StringHandle* second; // 0x58
};

// A block of 32 entries.
struct QueueBlock
{
    QueueEntry entries[32];
};

struct BlockQueue
{
    void BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager_2(bool release);

    uint64_t    unk00;
    QueueBlock* frontBlock; // 0x08
    uint64_t    unk10[4];
    QueueEntry* front;      // 0x30
    uint32_t    count;      // 0x38
};

void BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_3(BlockQueue* queue, bool release); // moves on to the next block

// Destroys the front entry and removes it from the queue.
void BlockQueue::BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager_2(bool release)
{
    QueueEntry* entry = front;
    BSFixedString_dtor(&entry->second);
    BSFixedString_dtor(&entry->first);
    ++front;
    if (front >= frontBlock->entries + 32)
        BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_3(this, release);
    --count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager_3

// @f4 0x140819850
namespace ns_BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager_4 {
extern "C" void CharacterData_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_4(void* self, uint8_t flag);

struct BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager_3_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager_3(BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager_3_Struct* self, uint8_t flag)
{
    CharacterData_dtor((void*)self->unk30);
    uint64_t limit = self->unk08 + 0x2a00;
    self->unk30 += 0x150;
    if (self->unk30 >= limit) {
        BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_4(self, flag);
    }
    --self->unk38;
}
}   // namespace ns_BSTObjectArena_ClearFront_BGSSynchronizedAnimationManager_4

// @f4 0x140819900
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSSynchronizedAnimationManager {
void BSFixedString_ctor_BSFixedString(void* string, const char* text);  // BSFixedString's constructor from text

// src: reasoned name. A name and two values.
struct NamedPair {
    void* name;    // 00
    void* second;  // 08
    void* first;   // 10
};

// src: reasoned name (a constructor in place, written out). Builds the entry, if there is memory for it.
void BSTScatterTableKernel_ConstructEntry_BGSSynchronizedAnimationManager(NamedPair* entry, void* first, const char* name, void* second)
{
    if (entry) {
        BSFixedString_ctor_BSFixedString(&entry->name, name);
        entry->first = first;
        entry->second = second;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSSynchronizedAnimationManager

// @f4 0x140819940
namespace ns_SyncData_ContainsEvent {
// src: PC_PDB_2019 (class key; an empty aligned heap allocator)
template <unsigned int ALIGN>
struct BSTObjectArenaHeapAlignAlloc
{
};

// src: PC_PDB_2019 (class key)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

// src: PC_PDB_2019 (class key, 0x58 bytes; its members are not read here)
namespace BGSSynchronizedAnimationManager
{
    struct SceneEventData
    {
        uint64_t uiData[11];
    };
}

// src: PC_PDB_2019 (class key; a paged arena with a (current, page) iterator)
template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(const T* apCurrent, const Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++()
        {
            const T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrent; }
        const T* operator->() const { return pCurrent; }
        const T* pCurrent;
        const Page* pPage;
    };

    // Moves a position that has run off the end of its page to the start of the next page.
    static const T* Normalize(const T* apCurrent, const Page* apPage)
    {
        if (apPage && apCurrent >= apPage->aItems + N) {
            apPage = apPage->pNext;   // Q14: the page argument is advanced in place
            if (apPage)
                apCurrent = apPage->aItems;
        }
        return apCurrent;
    }

    const_iterator end() const
    {
        return const_iterator(Normalize(reinterpret_cast<const T*>(pCurrAddPos), pCurr), 0);
    }

    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    Page* pHead;          // +00
    Page** ppTail;        // +08
    Page* pCurr;          // +10
    Page* pAvail;         // +18
    char* pCurrAddPos;    // +20
    char* pCurrHeadPos;   // +28
    unsigned int Size;    // +30
};

// src: PC_PDB_2019 (layout; the lookup map at +0x38 is not used here)
class SyncData
{
public:
    bool ContainsEvent(const BSFixedString& arEventName) const;

    BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaHeapAlignAlloc<16>, 32> EventToSceneDataM;   // 00
    uint64_t EventToSceneDataLookup[6];     // 38
    unsigned int EventToSceneCRC;           // 68
};

// src: PC_PDB_2019 0x140819940
bool SyncData::ContainsEvent(const BSFixedString& arEventName) const
{
    typedef BSTObjectArena<BSTTuple<BSFixedString, BGSSynchronizedAnimationManager::SceneEventData>, BSTObjectArenaHeapAlignAlloc<16>, 32> Arena;
    bool bFound = false;
    Arena::const_iterator kIter = EventToSceneDataM.begin();
    while (kIter != EventToSceneDataM.end() && !bFound)
    {
        bFound = (*kIter).first.pData == arEventName.pData;
        ++kIter;
    }
    return bFound;
}
}   // namespace ns_SyncData_ContainsEvent

// @f4 0x140819a10
namespace ns_BSTObjectArenaHeapAlignAlloc_16_Deallocate {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_Deallocate(void*, void*, bool);
void MemoryManager_UpdateInitState(void*, void*);

void BSTObjectArenaHeapAlignAlloc_16_Deallocate(void*, void* object)
{
    if (object != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, true);
    }
}
}   // namespace ns_BSTObjectArenaHeapAlignAlloc_16_Deallocate

// @f4 0x140819a60
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSynchronizedAnimationManager {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSynchronizedAnimationManager(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSynchronizedAnimationManager

// @f4 0x140819aa0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSynchronizedAnimationManager_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSynchronizedAnimationManager_2(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSynchronizedAnimationManager_2

// @f4 0x140819ae0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSynchronizedAnimationManager_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSSynchronizedAnimationManager_3(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSSynchronizedAnimationManager_3

// @f4 0x140819c20
namespace ns_BSTArray_DestructItems_BGSSynchronizedAnimationManager_2 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** data;  // 00
};

void BSTArray_DestructItems_BGSSynchronizedAnimationManager(RefObjectPtrArray* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace ns_BSTArray_DestructItems_BGSSynchronizedAnimationManager_2

// @f4 0x140819d60
namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_5 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_5(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_5(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_5

// @f4 0x140819dc0
namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_6 {
// One bucket entry of the scatter table: an 8-byte key, its value and the chain link.
struct ScatterEntry {
    uint64_t key;
    void* value;
    ScatterEntry* next;
};

// Hash table with chained buckets ending at a sentinel.
struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterEntry* sentinel;

    ScatterEntry* BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_6(ScatterEntry* entries, uint32_t hash, const uint64_t& key);
};

// Finds the entry for the key in the bucket chain the hash selects.
ScatterEntry* ScatterTable::BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_6(ScatterEntry* entries, uint32_t hash, const uint64_t& key)
{
    ScatterEntry* found = 0;
    if (entries) {
        size_t index = hash;
        ScatterEntry* entry = &entries[index & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_6

// @f4 0x140819e20
namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_7 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_7(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_7(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSSynchronizedAnimationManager_7

// @f4 0x140819e80
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_SyncData {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);  // the CRC32 of a four-byte key

// src: modding community (BSTScatterTable entry: key, value, next link).
struct ScatterEntryU32 {
    uint32_t key;            // 00
    uint32_t pad04;          // 04
    void* value;             // 08
    ScatterEntryU32* next;   // 10  null for an empty slot
};

// src: modding community (BSTScatterTable / BSTHashMap with four-byte keys and pointer values).
struct ScatterTableU32 {
    uint32_t unk00;              // 00
    uint32_t capacity;           // 04  a power of two
    uint32_t free;               // 08
    uint32_t unk0C;              // 0C
    ScatterEntryU32* sentinel;   // 10  ends every chain
    void* unk18;                 // 18
    ScatterEntryU32* entries;    // 20
};

// src: modding community (BSTScatterTable::find with the value copied out, one instance of the template). Looks
// the key up; when it is there, copies its value out and returns true.
bool BSTScatterTableBase_GetAtImpl_u_int_SyncData(ScatterTableU32* table, const uint32_t* key, void** value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    ScatterEntryU32* found = 0;
    if (table->entries) {
        ScatterEntryU32* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        *value = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_SyncData

// @f4 0x140819f10
namespace ns_BSTScatterTableBase_GetAtImpl_SubgraphIdentifier_SyncData {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_SubgraphIdentifier_SyncData(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_SubgraphIdentifier_SyncData

// @f4 0x140819fb0
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t key, uint32_t seed);
extern "C" void BGSSynchronizedAnimationManager_SceneEventData_operator_assign(void* out, void* value);

// A node of the chained hash table.  src: reasoned name
struct Node
{
    uint64_t m_uKey;    // 0x00
    void* m_pValue;     // 0x08
    Node* m_pNext;      // 0x10
};

// The chained hash table.  src: reasoned name
struct Map
{
    uint32_t m_uField00;  // 0x00
    uint32_t m_uCount;    // 0x04
    uint8_t m_auGap08[8];
    Node* m_pEnd;         // 0x10
    uint8_t m_auGap18[8];
    Node* m_pBuckets;     // 0x20
};

// src: reasoned name — finds the key and copies its value to the output.
bool BSTScatterTableBase_GetAtImpl_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData(Map* self, uint64_t* keyPtr, void* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *keyPtr, 0);

    Node* node = NULL;
    Node* bucket = self->m_pBuckets ? &self->m_pBuckets[hash & (self->m_uCount - 1)] : NULL;
    if (bucket && bucket->m_pNext)
    {
        uint64_t key = *keyPtr;
        do
        {
            if (bucket->m_uKey == key)
            {
                node = bucket;
                break;
            }
            bucket = bucket->m_pNext;
            if (!bucket)
                break;
        } while (bucket != self->m_pEnd);
    }

    bool found = node != NULL;
    if (found)
        BGSSynchronizedAnimationManager_SceneEventData_operator_assign(out, node->m_pValue);
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData

// @f4 0x14081a0a0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager {
struct Entry
{
    char value[0x10];
    Entry* next;          // 0x10: null = slot free
};

// BSTScatterTable bookkeeping.
struct ScatterTable
{
    Entry* BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager(Entry* entries);

    uint32_t pad00;
    uint32_t capacity;              // 0x04
    uint32_t freeCount;             // 0x08
    uint32_t freeIndex;             // 0x0C
};

// Finds a free slot, walking down from the last free index; null when none are free.
Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager(Entry* entries)
{
    Entry* result = 0;
    if (freeCount)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* entry = &entries[freeIndex];
            if (!entry->next)
                result = entry;
        } while (!result);
        --freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager

// @f4 0x14081a100
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_2 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_2(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_2(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_2

// @f4 0x14081a160
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_3 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_3(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_3(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_3

// @f4 0x14081a2c0
namespace ns_BSTScatterTableDefaultHashPolicy_SubgraphIdentifier_Hash {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_SubgraphIdentifier_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&handle, *key, 0);
    return handle.value;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_SubgraphIdentifier_Hash

// @f4 0x14081a3d0
namespace ns_BSTArray_InitialReserve_BGSSynchronizedAnimationManager {
// A BSTArray on the engine heap, seen as its allocator and base parts.
struct HeapArrayParts {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T>::reserve, one instance of the template). Makes room for count items of 0x8 bytes
// through a temporary heap-allocator functor.
void BSTArray_InitialReserve_BGSSynchronizedAnimationManager(HeapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), count, 0x8);
}
}   // namespace ns_BSTArray_InitialReserve_BGSSynchronizedAnimationManager

// @f4 0x14081a410
namespace ns_BSTArray_InitialReserve_BGSSynchronizedAnimationManager_2 {
// src: RTTI (BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor): an array allocator for 16-byte aligned heap
// blocks, with its functor.
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator {
public:
    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(BSTAlignedHeapArrayAllocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        BSTAlignedHeapArrayAllocator* allocator;
    };

    void* data;         // 00
    uint32_t capacity;  // 08
};

// A BSTArray on 16-byte aligned heap blocks, seen as its allocator and base parts.
struct AlignedHeapArrayParts {
    BSTAlignedHeapArrayAllocator<16> allocator;  // 00
    BSTArrayBase base;                           // 10
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSTArray<T, BSTAlignedHeapArrayAllocator<16>>::reserve, one instance of the template). Makes
// room for count items of 0x150 bytes through a temporary allocator functor.
void BSTArray_InitialReserve_BGSSynchronizedAnimationManager_2(AlignedHeapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor(&array->allocator), count, 0x150);
}
}   // namespace ns_BSTArray_InitialReserve_BGSSynchronizedAnimationManager_2

// @f4 0x14081a4c0
namespace ns_BSTSingletonSDM_KillSDM_BGSSynchronizedAnimationManager {
// SynchronizedAnimationSingleton: the singleton object (destroyed through its virtual destructor).
class SynchronizedAnimationSingleton {
public:
    virtual ~SynchronizedAnimationSingleton();
};

extern SynchronizedAnimationSingleton* BSTSingletonSDMBase_pinstanceS_105;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<SynchronizedAnimationSingleton,BSTSingletonSDMOpStaticBuffer>
struct SynchronizedAnimationSingletonSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void SynchronizedAnimationSingletonSingleton::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_105) {
        BSTSingletonSDMBase_pinstanceS_105->~SynchronizedAnimationSingleton();
        BSTSingletonSDMBase_pinstanceS_105 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSSynchronizedAnimationManager

// @f4 0x14081a4f0
namespace ns_BSTSingletonSDMBase_KillSDM_BGSSynchronizedAnimationManager {
// SynchronizedAnimationSingleton: the singleton object (destroyed through its virtual destructor).
class SynchronizedAnimationSingleton {
public:
    virtual ~SynchronizedAnimationSingleton();
};

extern SynchronizedAnimationSingleton* BSTSingletonSDMBase_pinstanceS_105;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<SynchronizedAnimationSingleton,BSTSingletonSDMOpStaticBuffer<SynchronizedAnimationSingleton>>>
struct SynchronizedAnimationSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void SynchronizedAnimationSingletonSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_105) {
        BSTSingletonSDMBase_pinstanceS_105->~SynchronizedAnimationSingleton();
        BSTSingletonSDMBase_pinstanceS_105 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSSynchronizedAnimationManager

// @f4 0x14081a530
namespace ns_BSTArray_MoveItems_BGSSynchronizedAnimationManager {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BGSSynchronizedAnimationManager(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BGSSynchronizedAnimationManager

// @f4 0x14081a560
namespace ns_BSTArray_MoveItems_BGSSynchronizedAnimationManager_2 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_MoveItems_BGSSynchronizedAnimationManager_2(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace ns_BSTArray_MoveItems_BGSSynchronizedAnimationManager_2

// @f4 0x14081a590
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_SyncData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_SyncData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_SyncData

// @f4 0x14081a5a0
namespace ns_BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_SubgraphIdentifier_SyncData

// @f4 0x14081a5b0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData

// @f4 0x14081a5c0
namespace ns_BSTObjectArena_PageEnd_BGSSynchronizedAnimationManager {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_BGSSynchronizedAnimationManager(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace ns_BSTObjectArena_PageEnd_BGSSynchronizedAnimationManager

// @f4 0x14081a5d0
namespace ns_BSTObjectArena_PageEnd_BGSSynchronizedAnimationManager_2 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_BGSSynchronizedAnimationManager_2(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace ns_BSTObjectArena_PageEnd_BGSSynchronizedAnimationManager_2

// @f4 0x14081a5e0
namespace ns_BSTObjectArena_PageEnd_BGSSynchronizedAnimationManager_3 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_BGSSynchronizedAnimationManager_3(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace ns_BSTObjectArena_PageEnd_BGSSynchronizedAnimationManager_3

// @f4 0x14081a5f0
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd {
// src: reasoned name. An owner with an embedded member at +0x2a00.
struct MemberOwner2a00 {
    char unk00[0x2a00];
    char member[1];  // 2a00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd(MemberOwner2a00* owner)
{
    return owner->member;
}
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_PageEnd

// @f4 0x14081a600
namespace ns_BSTObjectArena_PageEndT_BGSSynchronizedAnimationManager {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_BGSSynchronizedAnimationManager(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace ns_BSTObjectArena_PageEndT_BGSSynchronizedAnimationManager

// @f4 0x14081a610
namespace ns_BSTObjectArena_PageEndT_BGSSynchronizedAnimationManager_2 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_BGSSynchronizedAnimationManager_2(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace ns_BSTObjectArena_PageEndT_BGSSynchronizedAnimationManager_2

// @f4 0x14081a620
namespace ns_BSTObjectArena_PageEndT_BGSSynchronizedAnimationManager_3 {
// src: reasoned name. An owner with an embedded member at +0xc00.
struct MemberOwnerc00 {
    char unk00[0xc00];
    char member[1];  // c00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_BGSSynchronizedAnimationManager_3(MemberOwnerc00* owner)
{
    return owner->member;
}
}   // namespace ns_BSTObjectArena_PageEndT_BGSSynchronizedAnimationManager_3

// @f4 0x14081a630
namespace ns_BSTObjectArena_PageEndT_BGSSynchronizedAnimationManager_4 {
// src: reasoned name. An owner with an embedded member at +0x2a00.
struct MemberOwner2a00 {
    char unk00[0x2a00];
    char member[1];  // 2a00
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEndT_BGSSynchronizedAnimationManager_4(MemberOwner2a00* owner)
{
    return owner->member;
}
}   // namespace ns_BSTObjectArena_PageEndT_BGSSynchronizedAnimationManager_4

// @f4 0x14081a640
namespace ns_BoundAnimationData_QAnimationFilepath {
// src: reasoned name. An owner with an embedded member at +0x28.
struct MemberOwner28 {
    char unk00[0x28];
    char member[1];  // 28
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BoundAnimationData_QAnimationFilepath(MemberOwner28* owner)
{
    return owner->member;
}
}   // namespace ns_BoundAnimationData_QAnimationFilepath

// @f4 0x14081a650
namespace ns_BSTHashMapBase_QContainsKey_BGSSynchronizedAnimationManager {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BGSSynchronizedAnimationManager(void*);

void BSTHashMapBase_QContainsKey_BGSSynchronizedAnimationManager(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BGSSynchronizedAnimationManager(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BGSSynchronizedAnimationManager

// @f4 0x14081a660
namespace ns_BSTScatterTableKernel_QContainsKey_BGSSynchronizedAnimationManager {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_BGSSynchronizedAnimationManager(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BGSSynchronizedAnimationManager

// @f4 0x14081a6d0
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BGSSynchronizedAnimationManager {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	bool BSTScatterTableBase_QContainsKeyImpl_BGSSynchronizedAnimationManager(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable::BSTScatterTableBase_QContainsKeyImpl_BGSSynchronizedAnimationManager(const unsigned __int64& a_key) const
{
	unsigned int hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	ScatterEntry* found = 0;
	if (m_entries)
	{
		ScatterEntry* entry = &m_entries[hash & (m_capacity - 1)];
		if (entry && entry->m_next)
		{
			do
			{
				if (entry->m_key == a_key)
				{
					found = entry;
					break;
				}
				entry = entry->m_next;
				if (!entry)
					break;
			} while (entry != m_sentinel);
		}
	}
	return found ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BGSSynchronizedAnimationManager

// @f4 0x14081a910
namespace ns_BSTEventSource_BSTransformDeltaEvent_RegisterSink {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void BSTEventSource_BSTransformDeltaEvent_RegisterSink(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	BSSpinLock_Lock(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace ns_BSTEventSource_BSTransformDeltaEvent_RegisterSink

// @f4 0x14081aac0
namespace ns_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    Entry_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager* entries;
};

void BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_4(Table_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager* table, Entry_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager* source);

void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager(Table_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager* entries = (Entry_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_4(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager

// @f4 0x14081abd0
namespace ns_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_2 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_5(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_2();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_2() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_5(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_2

// @f4 0x14081ace0
namespace ns_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_3 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager MemoryManager_Instance_cbuffer;
// src: reasoned
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return &MemoryManager_Instance_cbuffer;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_6(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_3() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_6(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_3

// @f4 0x14081ae10
namespace ns_BSTArray_Remove_BGSSynchronizedAnimationManager {
struct RefCounted {
    virtual void* Destroy(uint32_t flags) = 0;
    uint32_t refCount;
};

struct RefArray {
    RefCounted** data;
    uint32_t capacity;
    uint32_t pad_0c;
    BSTArrayBase base;
};

static inline void Release(RefCounted* object)
{
    if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0)
        object->Destroy(1);
}

// Removes a run of reference-counted elements from an array, releasing them.
void BSTArray_Remove_BGSSynchronizedAnimationManager(RefArray* array, uint32_t index, uint32_t count)
{
    if (count == array->base.size) {
        RefCounted** item = array->data;
        if (item) {
            if (array->base.size != 0) {
                for (uint64_t remaining = array->base.size; remaining != 0; ++item, --remaining)
                    Release(*item);
            }
            array->base.size = 0;
        }
    } else {
        RefCounted** item = array->data + index;
        if (count != 0) {
            for (uint64_t remaining = count; remaining != 0; ++item, --remaining)
                Release(*item);
        }
        array->base.MoveItems(array->data, index, index + count, array->base.size - index - count, 8);
        array->base.size -= count;
    }
}
}   // namespace ns_BSTArray_Remove_BGSSynchronizedAnimationManager

// @f4 0x14081af00
namespace ns_BSTArray_RemoveAt_BGSSynchronizedAnimationManager {
class BGSSynchronizedAnimationInstance;

struct BSTSmartPointerIntrusiveRefCount;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14081af00
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount> > BSTArray<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<BSTSmartPointer<BGSSynchronizedAnimationInstance, BSTSmartPointerIntrusiveRefCount> >);
}   // namespace ns_BSTArray_RemoveAt_BGSSynchronizedAnimationManager

// @f4 0x14081af70
namespace ns_BSTArray_RemoveFast_BGSSynchronizedAnimationManager {
void BSTArray_RemoveFast_BGSSynchronizedAnimationManager(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BGSSynchronizedAnimationManager

// @f4 0x14081afd0
namespace ns_BSTArray_RemoveFast_BGSSynchronizedAnimationManager_2 {
// One entry of the synchronized-animation array: an intrusive smart pointer.  // src: PDB 1.10.155
struct SyncAnimationRef
{
    void* pPtr;
};

// Points at the element to remove.  // src: PDB 1.10.155
template <class T>
struct BSTArrayIterator
{
    T* pCurrent;
};

// The byte distance from the buffer, narrowed when passed to the element helpers.  // src: PDB 1.10.155
struct ArrayIndex
{
    __int64 value;
    ArrayIndex(__int64 v) : value(v) {}
    operator uint32_t() const { return (uint32_t)value; }
};

// The array keeps the allocator block then the element count.  // src: PDB 1.10.155
struct SyncAnimArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

// Removes a run of elements beginning at the given index.  // src: PDB 1.10.155
void BSTArray_RemoveFast_BGSSynchronizedAnimationManager_3(void* self, uint32_t index, uint32_t count);

// Remove the element at aWhere and return an iterator for the next element.  // src: PC_PDB_2019 0x14081afd0
BSTArrayIterator<SyncAnimationRef>* BSTArray_RemoveFast_BGSSynchronizedAnimationManager_2(SyncAnimArray* arr,
                                                  BSTArrayIterator<SyncAnimationRef>* result,
                                                  const BSTArrayIterator<SyncAnimationRef>& where)
{
    SyncAnimationRef* items = (SyncAnimationRef*)arr->data;
    ArrayIndex index = ((__int64)where.pCurrent - (__int64)items) >> 3;

    BSTArray_RemoveFast_BGSSynchronizedAnimationManager_3(arr, (uint32_t)index, 1);

    if (arr->size == 0)
        result->pCurrent = nullptr;
    else
        result->pCurrent = (SyncAnimationRef*)arr->data + (uint32_t)index;
    return result;
}
}   // namespace ns_BSTArray_RemoveFast_BGSSynchronizedAnimationManager_2

// @f4 0x14081b040
namespace ns_BSTArray_RemoveFast_BGSSynchronizedAnimationManager_3 {
struct _14081b040_Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct _14081b040_Ptr {
    _14081b040_Ref* p;
    ~_14081b040_Ptr() {
        _14081b040_Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct _14081b040_Arr {
    _14081b040_Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall _14081b040_Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    _14081b040_Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~_14081b040_Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_BGSSynchronizedAnimationManager_3

// @f4 0x14081b100
namespace ns_BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BSTTuple<SubgraphIdentifier,BGSSynchronizedAnimationManager::SceneEventData> (96 bytes, read from the page size).  src: reasoned
struct BSTTupleSubgraphIdentifierBGSSynchronizedAnimationManager_SceneEventDataItem {
    uint8_t bytes[0x60];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleSubgraphIdentifierBGSSynchronizedAnimationManager_SceneEventDataItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager

// @f4 0x14081b180
namespace ns_BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_2 {
// addr: 0x14081b180

class MemoryManager
{
protected:
    static void MemoryManager_UpdateInitState(char* apInstance, unsigned int* apState);
public:
    void MemoryManager_Deallocate(void* apMemory, bool abAligned);
    static void FreeAligned(void* apMemory)
    {
        if (apMemory)
        {
            extern unsigned int MemoryManager_Instance_uiinitFence;
            extern MemoryManager MemoryManager_Instance_cbuffer;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.MemoryManager_Deallocate(apMemory, true);
        }
    }
};

struct SceneEventPage
{
    char data[0xc00];
    SceneEventPage* pNext;
};

class SceneEventArena
{
public:
    void BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_2(bool abFreeMemory);

    SceneEventPage* pHead;
    SceneEventPage** ppTail;
    SceneEventPage* pCurr;
    SceneEventPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

// src: Fallout object arena page removal (PC_PDB_2019 0x14081b180)
void SceneEventArena::BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_2(bool abFreeMemory)
{
    SceneEventPage* head = pHead;
    SceneEventPage* next = pHead->pNext;
    if (head == pCurr)
    {
        ppTail = &pHead;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        pCurr = 0;
    }
    else
    {
        pCurrHeadPos = (char*)next;
    }
    if (abFreeMemory)
    {
        MemoryManager::FreeAligned(head);
    }
    else
    {
        head->pNext = pAvail;
        pAvail = pHead;
    }
    pHead = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_2

// @f4 0x14081b230
namespace ns_BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_3 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// A stand-in for BSTTuple<BSFixedString,BGSSynchronizedAnimationManager::SceneEventData> (96 bytes, read from the page size).  src: reasoned
struct BSTTupleBSFixedStringBGSSynchronizedAnimationManager_SceneEventDataItem {
    uint8_t bytes[0x60];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleBSFixedStringBGSSynchronizedAnimationManager_SceneEventDataItem, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_3

// @f4 0x14081b2b0
namespace ns_BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_4 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: modding community (Buffout 4 PDB)
    void Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: modding community (Buffout 4 PDB)
template <uint32_t ALIGN>
class BSTObjectArenaScrapAlignAlloc {
public:
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// class key unknown (no RTTI)
class CharacterData {
public:
    uint8_t bytes[0x150];  // src: reasoned (the page holds 32 items)
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<CharacterData, BSTObjectArenaScrapAlignAlloc<16>, 32>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BGSSynchronizedAnimationManager_4

// @f4 0x14081b330
namespace ns_BSTObjectArena_Reserve_BGSSynchronizedAnimationManager {
// src: reasoned name. The heap the pool takes its blocks from; 0x141b13f70 is its Allocate(size, alignment).
class PoolHeap {
public:
    void* ScrapHeap_Allocate_u_int64_u_int64(size_t size, uint32_t alignment);
};

// src: reasoned name. One pool block: 32 items of 0x60 bytes, then the link to the next block.
struct PoolBlock60 {
    char items[0xc00];  // 000
    PoolBlock60* next;  // c00
};

// src: reasoned name. A pool of 0x60-byte items carved out of linked blocks.
struct ItemPool60 {
    PoolHeap* heap;            // 00
    void* unk08;               // 08
    PoolBlock60** tail;        // 10  link field of the last block
    PoolBlock60* current;      // 18  block items are taken from
    PoolBlock60* freeBlocks;   // 20  blocks to reuse
    char* cursor;              // 28  next free item in the current block
    PoolBlock60* first;        // 30
    uint32_t count;            // 38
};

// src: reasoned name. Returns room for one more item, starting a new block (reused or from the heap) when the
// current one is full.
void* BSTObjectArena_Reserve_BGSSynchronizedAnimationManager(ItemPool60* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0xc00) {
        PoolBlock60* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock60*>(pool->heap->ScrapHeap_Allocate_u_int64_u_int64(sizeof(PoolBlock60), 0x10));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 0x60;
    return item;
}
}   // namespace ns_BSTObjectArena_Reserve_BGSSynchronizedAnimationManager

// @f4 0x14081b3c0
namespace ns_BSTObjectArena_Reserve_BGSSynchronizedAnimationManager_2 {
struct MemoryManager;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// src: reasoned name (the global memory manager and its init state)
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name
struct Item {
    char unknown000[0x60];
};

// 32 items plus a link to the next block.  src: reasoned name
struct Block {
    Item items[32];
    Block* next;
};

// src: reasoned name
struct ItemPool {
    void* unknown000;
    Block** tail;
    Block* current;
    Block* free;
    Item* next;
    Block* first;
    uint32_t count;
};

// Hands out the next item, taking a new block when the current one is full.  src: reasoned name
Item* BSTObjectArena_Reserve_BGSSynchronizedAnimationManager_2(ItemPool* pool)
{
    if (!pool->current || pool->next == (Item*)&pool->current->next) {
        Block* block = pool->free;
        if (block) {
            pool->free = block->next;
        } else {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            block = (Block*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(Block), 0x10, true);
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->next = (Item*)block;
        if (!pool->first)
            pool->first = block;
    }
    Item* item = pool->next;
    ++pool->count;
    pool->next = item + 1;
    return item;
}
}   // namespace ns_BSTObjectArena_Reserve_BGSSynchronizedAnimationManager_2

// @f4 0x14081b480
namespace ns_BSTObjectArena_Reserve_BGSSynchronizedAnimationManager_3 {
// src: reasoned name. The heap the pool takes its blocks from; 0x141b13f70 is its Allocate(size, alignment).
class PoolHeap {
public:
    void* ScrapHeap_Allocate_u_int64_u_int64(size_t size, uint32_t alignment);
};

// src: reasoned name. One pool block: 32 items of 0x60 bytes, then the link to the next block.
struct PoolBlock60 {
    char items[0xc00];  // 000
    PoolBlock60* next;  // c00
};

// src: reasoned name. A pool of 0x60-byte items carved out of linked blocks.
struct ItemPool60 {
    PoolHeap* heap;            // 00
    void* unk08;               // 08
    PoolBlock60** tail;        // 10  link field of the last block
    PoolBlock60* current;      // 18  block items are taken from
    PoolBlock60* freeBlocks;   // 20  blocks to reuse
    char* cursor;              // 28  next free item in the current block
    PoolBlock60* first;        // 30
    uint32_t count;            // 38
};

// src: reasoned name. Returns room for one more item, starting a new block (reused or from the heap) when the
// current one is full.
void* BSTObjectArena_Reserve_BGSSynchronizedAnimationManager_3(ItemPool60* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 0xc00) {
        PoolBlock60* block = pool->freeBlocks;
        if (block) {
            pool->freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock60*>(pool->heap->ScrapHeap_Allocate_u_int64_u_int64(sizeof(PoolBlock60), 0x10));
        }
        if (block) {
            block->next = 0;
            *pool->tail = block;
            pool->tail = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    char* item = pool->cursor;
    ++pool->count;
    pool->cursor = item + 0x60;
    return item;
}
}   // namespace ns_BSTObjectArena_Reserve_BGSSynchronizedAnimationManager_3

// @f4 0x14081b510
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Reserve {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    Object6* m10; // +0x10
    Object2* m18; // +0x18
    Object3* m20; // +0x20
    Object7* m28; // +0x28
    void* m30; // +0x30
    int m38; // +0x38
};

struct Object2
{
    uint8_t pad0[0x2a00];
    unsigned char m2a00; // +0x2a00
};

struct Object3
{
    uint8_t pad0[0x2a00];
    void* m2a00; // +0x2a00
};

struct Object4
{
    uint8_t pad0[0x2a00];
    unsigned char m2a00; // +0x2a00
};

struct Object5
{
    void* m0; // +0x0
};

struct Object6
{
    void* m0; // +0x0
};

struct Object7
{
    uint8_t pad0[0x150];
    unsigned char m150; // +0x150
};

void* ScrapHeap_Allocate_u_int64_u_int64(void*, int, int);

void* BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Reserve(Object* apArg1)
{
    void* value;
    void* result;
    Object5* sub;
    void* value6;
    Object7* value8;
    if (apArg1->m18 != 0)
    {
        if ((void*)apArg1->m28 != (void*)&apArg1->m18->m2a00)
        {
            goto L_7b;
        }
    }
    Object4* value3;
    void* value4;
    if (apArg1->m20 != 0)
    {
        value = apArg1->m20;
        apArg1->m20 = (Object3*)apArg1->m20->m2a00;
        value3 = (Object4*)value;
        value4 = apArg1->m20->m2a00;
    }
    else
    {
        result = ScrapHeap_Allocate_u_int64_u_int64(apArg1->m0, 0x2a08, 0x10);
        value3 = (Object4*)result;
        value4 = result;
    }
    if (value3 != 0)
    {
        sub = (Object5*)&value3->m2a00;
        sub->m0 = 0;
        value6 = apArg1->m10;
        apArg1->m10->m0 = value3;
        apArg1->m10 = (Object6*)sub;
    }
    apArg1->m18 = (Object2*)value3;
    apArg1->m28 = (Object7*)value3;
    if (apArg1->m30 == 0)
    {
        apArg1->m30 = value3;
    }
    L_7b: ;
    value8 = apArg1->m28;
    ++apArg1->m38;
    apArg1->m28 = (Object7*)&value8->m150;
    return value8;
}
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_Reserve

// @f4 0x14081b5b0
namespace ns_BSTArray_SetAllocSize_BGSSynchronizedAnimationManager {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t count, uint32_t itemSize);  // sets the capacity for count items

// src: reasoned name (one instance of a BSTArray template). Passes the current capacity and the wanted count of
// 0x8-byte items to 0x141b10f40 with a heap-allocator functor.
void BSTArray_SetAllocSize_BGSSynchronizedAnimationManager(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_SetAllocSize(&static_cast<BSTArrayBase&>(*array), allocator, capacity, count, 0x8);
}
}   // namespace ns_BSTArray_SetAllocSize_BGSSynchronizedAnimationManager

// @f4 0x14081b620
namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_4 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_4(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_4

// @f4 0x14081b770
namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_5 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_5(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_2(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_5(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_2(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_5

// @f4 0x14081b8c0
namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_6 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_6(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_3(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_6(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_BGSSynchronizedAnimationManager_3(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_6

// @f4 0x14081ba10
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_SyncData {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_SyncData(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_SyncData

// @f4 0x14081baa0
namespace ns_BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SyncData {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SyncData(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_SubgraphIdentifier_SyncData

// @f4 0x14081bb30
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_3(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSSynchronizedAnimationManager_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSSynchronizedAnimationManager_3(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BGSSynchronizedAnimationManager_SceneEventData

// @f4 0x14081bd00
namespace ns_BSTEventSource_BSTransformDeltaEvent_UnregisterSink {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSTArray_RemoveFast_BGSSynchronizedAnimationManager(ListedObjectArray* array, uint32_t index, uint32_t count);

void BSTEventSource_BSTransformDeltaEvent_UnregisterSink(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    BSSpinLock_Lock(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            BSTArray_RemoveFast_BGSSynchronizedAnimationManager(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BSTransformDeltaEvent_UnregisterSink

// @f4 0x14081c080
namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_begin_BGSSynchronizedAnimationManager {
// src: reasoned name. A block of a chunked queue: 0x2a00 bytes of items, then the link to the next block.
struct QueueBlock2A00 {
    char items[0x2a00];    // 000
    QueueBlock2A00* next;  // 2a00
};

// src: reasoned name. A position in a chunked queue: the item pointer and the block it lies in (null for "at the
// read position").
struct QueuePosition2A00 {
    QueuePosition2A00(char* item, QueueBlock2A00* block) : item(item), block(block) {}

    char* item;            // 00
    QueueBlock2A00* block;  // 08
};

// src: reasoned name. A chunked queue of 0x2a00-byte blocks.
struct ChunkedQueue2A00 {
    void* unk00;           // 00
    QueueBlock2A00* first;  // 08
    void* unk10;           // 10
    QueueBlock2A00* last;   // 18
    void* unk20;           // 20
    char* readPosition;    // 28
    char* writePosition;   // 30
};

class ChunkedQueue2A00Reader : public ChunkedQueue2A00 {
public:
    QueuePosition2A00 BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_begin_BGSSynchronizedAnimationManager();

    // The read position, moved on to the next block when it sits at the end of the last one.
    char* ReadStart() const
    {
        char* item = readPosition;
        if (last) {
            char* end = last->items + sizeof(last->items);
            if (item >= end && last->next) {
                item = reinterpret_cast<char*>(last->next);
            }
        }
        return item;
    }
};

// src: reasoned name (one instance of a chunked-queue template; the class exists only to make it a member). The
// position to start reading from: when nothing is queued it is the read position, moved on to the next block when
// it sits at the end of the last one; otherwise the write position in the first block.
QueuePosition2A00 ChunkedQueue2A00Reader::BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_begin_BGSSynchronizedAnimationManager()
{
    return writePosition == readPosition ? QueuePosition2A00(ReadStart(), 0)
                                         : QueuePosition2A00(first ? writePosition : 0, first);
}
}   // namespace ns_BSTObjectArena_CharacterData_BSTObjectArenaScrapAlignAlloc_16_32_begin_BGSSynchronizedAnimationManager

// @f4 0x142a6c580
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager

// @f4 0x142a6c5b0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSynchronizedAnimationManager {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSynchronizedAnimationManager(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSSynchronizedAnimationManager

// @f4 0x142a6c5c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager

// @f4 0x142a6c5d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_2

// @f4 0x142a6c5e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_3

// @f4 0x142a6c5f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_4

// @f4 0x142a6c600
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_5 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_5;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_5(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_5);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_5

// @f4 0x142a6c610
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_6 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_6;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_6(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_6);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_6

// @f4 0x142a6c620
namespace ns_init_DEG_15_BGSSynchronizedAnimationManager {
extern float DEG_1_BGSSynchronizedAnimationManager;
extern float DEG_15_BGSSynchronizedAnimationManager;

// Derives one global setting from another at startup.
void init_DEG_15_BGSSynchronizedAnimationManager()
{
    DEG_15_BGSSynchronizedAnimationManager = DEG_1_BGSSynchronizedAnimationManager * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSSynchronizedAnimationManager

// @f4 0x142a6c640
namespace ns_init_DEG_1_BGSSynchronizedAnimationManager {
extern float DEG_TO_RAD_BGSSynchronizedAnimationManager;
extern float DEG_1_BGSSynchronizedAnimationManager;

void init_DEG_1_BGSSynchronizedAnimationManager()
{
    DEG_1_BGSSynchronizedAnimationManager = DEG_TO_RAD_BGSSynchronizedAnimationManager;
}
}   // namespace ns_init_DEG_1_BGSSynchronizedAnimationManager

// @f4 0x142a6c660
namespace ns_init_DeferredSceneRemovalA {
// dynamic initializer for 'DeferredSceneRemovalA'  // src: PDB 1.10.155

extern unsigned char DeferredSceneRemovalA_2[];
extern unsigned char DeferredSceneRemovalA_iSize[];

void BSTArrayBase_ctor(__int64);    // BSTArrayBase::BSTArrayBase
void BSTArrayHeapAllocator_ctor(__int64);    // BSTArrayHeapAllocator::BSTArrayHeapAllocator
__int64 atexit_atonexit(__int64); // register an atexit callback
void atexit_DeferredSceneRemovalA();           // dynamic atexit destructor for 'DeferredSceneRemovalA'

__int64 init_DeferredSceneRemovalA()
{
    BSTArrayHeapAllocator_ctor((__int64)DeferredSceneRemovalA_2);
    BSTArrayBase_ctor((__int64)DeferredSceneRemovalA_iSize);
    return atexit_atonexit((__int64)atexit_DeferredSceneRemovalA);
}
}   // namespace ns_init_DeferredSceneRemovalA

// @f4 0x142a6c690
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSynchronizedAnimationManager {
extern unsigned char EmptyIdentifierSC_BGSSynchronizedAnimationManager[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSSynchronizedAnimationManager()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSSynchronizedAnimationManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSSynchronizedAnimationManager

// @f4 0x142a6c6a0
namespace ns_init_SyncAnimData {
extern uint8_t atexit_SyncAnimData;
void* atexit_atonexit(void*);

void* init_SyncAnimData(void) {
    return atexit_atonexit(&atexit_SyncAnimData);
}
}   // namespace ns_init_SyncAnimData

// @f4 0x142a6c6b0
namespace ns_init_SyncDataA {
extern uint8_t atexit_SyncDataA;
void* atexit_atonexit(void*);

void* init_SyncDataA(void) {
    return atexit_atonexit(&atexit_SyncDataA);
}
}   // namespace ns_init_SyncDataA

// @f4 0x142a6c720
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSynchronizedAnimationManager {
extern float fHk2BSScaleSC_BGSSynchronizedAnimationManager;
extern float fBS2HkScaleSC_BGSSynchronizedAnimationManager;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSSynchronizedAnimationManager()
{
    fBS2HkScaleSC_BGSSynchronizedAnimationManager = 1.0f / fHk2BSScaleSC_BGSSynchronizedAnimationManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSSynchronizedAnimationManager

// @f4 0x142a6c740
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSynchronizedAnimationManager {
extern float DEG_15_BGSSynchronizedAnimationManager;
extern float fMaxAngleToConsiderForwardC_BGSSynchronizedAnimationManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSynchronizedAnimationManager()
{
    fMaxAngleToConsiderForwardC_BGSSynchronizedAnimationManager = DEG_15_BGSSynchronizedAnimationManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSSynchronizedAnimationManager

// @f4 0x142a6c760
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSynchronizedAnimationManager {
extern float DEG_15_BGSSynchronizedAnimationManager;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSynchronizedAnimationManager;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSynchronizedAnimationManager()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSynchronizedAnimationManager = DEG_15_BGSSynchronizedAnimationManager;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSSynchronizedAnimationManager

// @f4 0x142a6c7f0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSSynchronizedAnimationManager {
extern float DEG_1_BGSSynchronizedAnimationManager;
extern float fSmallAngleS_BGSSynchronizedAnimationManager;

void init_Movement_Constants_fSmallAngleS_BGSSynchronizedAnimationManager()
{
    fSmallAngleS_BGSSynchronizedAnimationManager = DEG_1_BGSSynchronizedAnimationManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSSynchronizedAnimationManager

// @f4 0x142a6c810
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSynchronizedAnimationManager {
extern float DEG_1_BGSSynchronizedAnimationManager;
extern float fSmallAngleSpeedS_BGSSynchronizedAnimationManager;

void init_Movement_Constants_fSmallAngleSpeedS_BGSSynchronizedAnimationManager()
{
    fSmallAngleSpeedS_BGSSynchronizedAnimationManager = DEG_1_BGSSynchronizedAnimationManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSSynchronizedAnimationManager

// @f4 0x142a6c830
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSynchronizedAnimationManager {
extern float fBS2HkScaleSC_BGSSynchronizedAnimationManager;
extern float vBS2HkScaleSC_BGSSynchronizedAnimationManager;
extern float vBS2HkScaleSC_m128_f32_1_BGSSynchronizedAnimationManager;
extern float vBS2HkScaleSC_m128_f32_2_BGSSynchronizedAnimationManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSSynchronizedAnimationManager()
{
    vBS2HkScaleSC_BGSSynchronizedAnimationManager = fBS2HkScaleSC_BGSSynchronizedAnimationManager;
    vBS2HkScaleSC_m128_f32_1_BGSSynchronizedAnimationManager = fBS2HkScaleSC_BGSSynchronizedAnimationManager;
    vBS2HkScaleSC_m128_f32_2_BGSSynchronizedAnimationManager = fBS2HkScaleSC_BGSSynchronizedAnimationManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSSynchronizedAnimationManager

// @f4 0x142a6c860
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSynchronizedAnimationManager {
extern float fHk2BSScaleSC_BGSSynchronizedAnimationManager;
extern float vHk2BSScaleSC_BGSSynchronizedAnimationManager;
extern float vHk2BSScaleSC_m128_f32_1_BGSSynchronizedAnimationManager;
extern float vHk2BSScaleSC_m128_f32_2_BGSSynchronizedAnimationManager;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSSynchronizedAnimationManager()
{
    vHk2BSScaleSC_BGSSynchronizedAnimationManager = fHk2BSScaleSC_BGSSynchronizedAnimationManager;
    vHk2BSScaleSC_m128_f32_1_BGSSynchronizedAnimationManager = fHk2BSScaleSC_BGSSynchronizedAnimationManager;
    vHk2BSScaleSC_m128_f32_2_BGSSynchronizedAnimationManager = fHk2BSScaleSC_BGSSynchronizedAnimationManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSSynchronizedAnimationManager

// @f4 0x142bc2860
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager {
// Stand-in for a ref-counted object: the count's low 10 bits are the references, slot 1 frees it.
struct RefCountedObj
{
	virtual void Unk00();
	virtual void DeleteThis();
	long refCount;
};

// One 16-byte slot of a large static table; only the object pointer is used here.
struct RefSlot
{
	RefCountedObj* obj;
	void* unk08;
};

// One past the last slot of the table (0x200000 slots).
extern RefSlot BSTSingletonSDMBase_pinstanceS_3;

// Exit-time destructor for the table: releases every slot from the last to the first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager()
{
	int i = 0x1fffff;
	RefSlot* slot = &BSTSingletonSDMBase_pinstanceS_3;
	do
	{
		--slot;
		RefCountedObj* obj = slot->obj;
		if (obj && (_InterlockedDecrement(&obj->refCount) & 0x3ff) == 0)
			obj->DeleteThis();
	} while (--i >= 0);
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSSynchronizedAnimationManager

// @f4 0x142bc28c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager

// @f4 0x142bc28d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_2

// @f4 0x142bc28e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_3

// @f4 0x142bc28f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_4

// @f4 0x142bc2900
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_5 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_5()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_5

// @f4 0x142bc2910
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_6 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_6()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSSynchronizedAnimationManager_6

// @f4 0x142bc2920
namespace ns_atexit_DeferredSceneRemovalA {
extern "C" {
extern BSTArrayHeapAllocator DeferredSceneRemovalA_2;
extern uint32_t DeferredSceneRemovalA_iSize;
void BSTArrayBase_dtor(void* ptr);
void BSTArrayHeapAllocator_dtor(void* ptr);
}

// A reference-counted element held by the global array. The virtual release
// routine is the first entry of its vtable; the count sits just after it.
struct RefCounted {
    virtual void Release(uint32_t arg) = 0;
    volatile long refCount;
};

void atexit_DeferredSceneRemovalA() {
    if (DeferredSceneRemovalA_2.data) {
        uint32_t count = DeferredSceneRemovalA_iSize;
        if (count) {
            RefCounted** elements = static_cast<RefCounted**>(DeferredSceneRemovalA_2.data);
            for (uint32_t i = 0; i < count; ++i) {
                RefCounted* element = elements[i];
                if (element) {
                    if (_InterlockedDecrement(&element->refCount) == 0) {
                        element->Release(1);
                    }
                }
            }
        }
        DeferredSceneRemovalA_2.Deallocate();
        DeferredSceneRemovalA_iSize = 0;
    }
    BSTArrayBase_dtor(&DeferredSceneRemovalA_iSize);
    BSTArrayHeapAllocator_dtor(&DeferredSceneRemovalA_2);
}
}   // namespace ns_atexit_DeferredSceneRemovalA

// @f4 0x142bc29a0
namespace ns_atexit_SyncAnimData {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SyncAnimData_at_8;
void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_2(void *object);

void atexit_SyncAnimData() { BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager_2(&SyncAnimData_at_8); }
}   // namespace ns_atexit_SyncAnimData

// @f4 0x142bc29b0
namespace ns_atexit_SyncDataA {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char SyncDataA_at_8;
void BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager(void *object);

void atexit_SyncDataA() { BSTScatterTableBase_dtor_BGSSynchronizedAnimationManager(&SyncDataA_at_8); }
}   // namespace ns_atexit_SyncDataA
