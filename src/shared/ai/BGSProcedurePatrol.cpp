// Functions of shared/ai/BGSProcedurePatrol in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include <float.h>
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include "MemoryManager.h"
#include <type_traits>
#include <stdint.h>
#include "BSSpinLock.h"
#include <cstdint>
#include "BSScrapArray.h"
#include "shared/AutoRegisterFactory.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/BSTDerivedCreator.h"
#include "shared/FactoryBase.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/BGSPackageDataList.h"
#include "shared/HandleManager.h"
#include "shared/IProcedureTreeExecState.h"
#include "BSHandleRefObject.h"
#include "Actor.h"
#include "AIProcess.h"
#include "ActorPackage.h"
#include "fields/BGSProcedurePatrolExecState.h"
#include "types/PackageTarget.h"
#include "types/BGSProcedureUseIdleMarkerExecState.h"
#include "types/BGSVisitProceduresInitActorLocation.h"
#include "types/BSActorPathingMessageQueue.h"
#include "types/ScrapHeap.h"
#include "enums/BSContainer.h"
#include "enums/FLY_STATE.h"
#include "enums/PACK_TARG_TYPE.h"
#include "types/PatrolActorPackageData.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/HandleListHead_HandleList.h"
#include "BSTArray.inl"
#include "shared/IBSTCreator.h"
class IProcedureTreeExecState;

// @f4 0x1406ebe90  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedurePatrol_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1406ebeb0  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedurePatrol_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item);
};

bool HolderStub::BGSProcedurePatrol_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (item->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(item);

    return *this->slot == 0;
}

// @f4 0x1406ebef0  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedurePatrol_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1406ebf00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedurePatrol_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedurePatrol_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BGSProcedurePatrol_lambda_3917b636_operator_call

// @f4 0x1406ebf50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePatrol_lambda_4b841932_operator_call {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};



extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool BGSProcedurePatrol_lambda_4b841932_operator_call(void* unused, Record** aHandle)
{
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSProcedurePatrol_lambda_4b841932_operator_call

// @f4 0x1406ebfb0  game/ai/AIProcess.h:1380
namespace ns_BGSProcedurePatrol_lambda_abd6c73b_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedurePatrol_lambda_abd6c73b_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePatrol_lambda_abd6c73b_operator_call

// @f4 0x1406ebfe0  game/ai/AIProcess.h:1395
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedurePatrol_lambda_c834030c_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x1406ec000  shared/ai/BGSProcedurePatrol.cpp:159
namespace ns_BGSProcedurePatrol_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedurePatrol@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedurePatrol {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 7 for this class.
uint32_t BGSProcedurePatrol::GetNumParamsExpected()
{
    return 7;
}
}   // namespace ns_BGSProcedurePatrol_GetNumParamsExpected

// @f4 0x1406ec220  shared/ai/BGSProcedurePatrol.cpp:285
namespace ns_BGSProcedurePatrol_InitActorLocation {
// A form; bit 13 of its flags is tested here.
class TESForm {
public:
    virtual void Unk00() throw();

    bool IsDisabled() const throw() { return (iFormFlags >> 13) & 1; }

    uint64_t SourceFiles_pArray;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint64_t unk18;
};

// The counted part of an object that handles can refer to; the low ten bits of the count are the holders.
class BSHandleRefObject {
public:
    virtual void Unk00() throw();
    virtual void DeleteThis() throw();

    void DecRef() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

// src: RTTI
class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

// A handle to a reference.
struct BSPointerHandle_TESObjectREFR {
    BSPointerHandle_TESObjectREFR() throw() {}
    BSPointerHandle_TESObjectREFR(const BSPointerHandle_TESObjectREFR& other) throw() : iBits(other.iBits) {}

    uint32_t iBits;
};

// What a patrol is walking.
struct PatrolTarget {
    bool PatrolActorPackageData_QHasPatrolPoints() throw();
    BSPointerHandle_TESObjectREFR PatrolActorPackageData_GetCurrentReference() throw();
};

struct PatrolState {
    uint64_t unk00;
    uint64_t unk08;
    PatrolTarget* target;
};

struct BGSProcessContext {
    uint64_t rParams;
    PatrolState* rExecState;
};

// Where the procedure reports what it will act on.
struct BGSVisitProceduresInitActorLocation {
    void BGSVisitProceduresInitActorLocation_SetInitialRef(BSPointerHandle_TESObjectREFR handle) throw();

    uint64_t unk00;
    uint64_t pInitialLocation;
    uint64_t pInitialTarget;
    uint64_t unk18;
    bool bAllowMovingToSafePos;
};

bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const BSPointerHandle_TESObjectREFR* handle, TESObjectREFR** reference) throw();

// The reference a handle stands for, with one count taken on it; null when it is gone.
inline TESObjectREFR* Resolve(const BSPointerHandle_TESObjectREFR& handle) throw()
{
    TESObjectREFR* reference = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &reference);
    return reference;
}
bool TESObjectREFR_IsMarker(TESObjectREFR* reference) throw();

// src: RTTI
class BGSProcedurePatrol {
public:
    virtual void Slot00() throw();
    virtual void Copy() throw();
    virtual void Compare() throw();
    virtual void Save() throw();
    virtual void Load() throw();
    virtual void InitItem() throw();
    virtual void Validate() throw();
    virtual void ValidateExecState() throw();
    virtual void CreateExecState() throw();
    virtual void Prepare(BGSProcessContext* data) throw();
    virtual void InitActorLocation(BGSProcessContext* data, BGSVisitProceduresInitActorLocation* result) throw();
};

// Reports the reference the patrol is at; it counts as unusable when it is disabled.
void BGSProcedurePatrol::InitActorLocation(BGSProcessContext* data, BGSVisitProceduresInitActorLocation* arVisitor) throw()
{
    PatrolState* rexecState = data->rExecState;
    if (!rexecState->target->PatrolActorPackageData_QHasPatrolPoints()) {
        Prepare(data);
    }
    BSPointerHandle_TESObjectREFR handle = rexecState->target->PatrolActorPackageData_GetCurrentReference();
    TESObjectREFR* reference = Resolve(handle);
    if (reference) {
        arVisitor->BGSVisitProceduresInitActorLocation_SetInitialRef(handle);
        if (TESObjectREFR_IsMarker(reference) && reference->IsDisabled()) {
            arVisitor->bAllowMovingToSafePos = false;
        }
        reference->DecRef();
    }
}
}   // namespace ns_BGSProcedurePatrol_InitActorLocation

// @f4 0x1406ec2e0  shared/ai/BGSProcedurePatrol.cpp:323
namespace ns_BGSProcedurePatrol_InitActorAnimPose {
class Actor;
class BGSProcessContext;
class TESObjectCELL : public TESForm {
public:
  bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};
class TESFurniture : public TESForm {
public:
  bool CanSleepOn();
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x88];
  TESObjectCELL *pParentCell;
  char transform[0x20];
  TESForm *pObjectReference;
  bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
  bool IsMarker() const;
  bool IsFurniture() const;
  unsigned SetFirstFreeMarkerUsed(Actor &, bool);
};
template <int I, int A> class BSUntypedPointerHandle {};
template <class T, class Base = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle(const BSPointerHandle &rhs) : value(rhs.value) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(const RefHandle &handle);
  ~NiPointer() {
    if (m_pObject)
      m_pObject->Release();
  }
  void reset() {
    if (m_pObject) {
      NiPointer previous;
      previous.m_pObject = m_pObject;
      m_pObject = 0;
    }
  }
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }
  NiPointer &operator=(T *apObject) {
    T *pold = m_pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pold)
        pold->Release();
    }
    return *this;
  }
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// @f4-second-body 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.value;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) !=
            iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut.reset();
  }
  return spSmartPointerOut.m_pObject != 0;
}
template <>
inline NiPointer<TESObjectREFR>::NiPointer(const RefHandle &handle) : m_pObject(0) {
  BSPointerHandleManagerInterface<TESObjectREFR,
                                  HandleManager>::GetSmartPointer(handle,
                                                                  *this);
}
class AIProcess {
public:
  RefHandle GetCurrentFurniture() const;
};
extern bool BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_IsValid(const RefHandle &);
enum FLY_STATE { kFlyCruising = 2 };
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0xe8];
  AIProcess *pCurrentProcess;
  bool CanUseMount() const;
  void FindHorsetoRideOnLoad();
  void StartFlight(FLY_STATE);
  void UseFurniture(TESObjectREFR *furniture, unsigned index) {
    struct Methods {
      void *preceding[205];
      void (*useFurniture)(Actor *, TESObjectREFR *, unsigned);
    };
    (*reinterpret_cast<Methods **>(this))->useFurniture(this, furniture, index);
  }
};
extern bool Actor_DoesFly(const Actor *);
extern bool Actor_IsPathing(const Actor *);
class PatrolActorPackageData {
public:
  RefHandle GetCurrentReference();
  bool QHasPatrolPoints() const;
};
class IAITarget {
public:
  char policy[0x18];
  PackageTarget *Pointer;
};
extern void PackageTarget_SetTargType(PackageTarget *, int);
extern void PackageTarget_SetTargReference(PackageTarget *, TESObjectREFR *);
class BGSProcedureSitSleepExecState : public IProcedureTreeExecState {
public:
  void InitSleep(IAITarget *);
  void InitSit(IAITarget *);
};
extern void BGSProcedureTreeExecStateFactory_DestroySafe(IProcedureTreeExecState *);
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
struct ExecStateCreator {
  virtual void dummy();
  virtual IProcedureTreeExecState *Create();
};

template <class T> struct Entry {
  BSStringPool::Entry *key;
  T *value;
  Entry *next;
};
template <class T, unsigned N> struct FactoryManager {
  char pad0[0xc];
  unsigned capacity;
  char pad10[8];
  Entry<T> *sentinel;
  Entry<T> local[N];
  Entry<T> *entries;

  __forceinline Entry<T> *Find(const BSFixedString &name) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, (unsigned __int64)name.pData, 0);
    Entry<T> *found = 0;
    if (entries) {
      Entry<T> *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key == name.pData) {
            found = e;
            break;
          }
          e = e->next;
          if (!e)
            break;
        } while (e != sentinel);
      }
    }
    return found;
  }
};
extern FactoryManager<ExecStateCreator, 256> &BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;
struct BGSProcedurePatrolExecState {
  char treeState[0x10];
  PatrolActorPackageData *pPatrolData;
  BGSProcedureUseIdleMarkerExecState* pUseIdleMarkerExecState;
  BGSProcedureSitSleepExecState *pSitSleepExecState;
  IAITarget FurnTarget;
  char travelState[0x32];
  bool bInitInFlight;
};
class TESQuest;
struct BGSProcessParams {
  Actor *rProcessingActor;
  TESQuest* pQuest;
  BGSPackageDataList *PackageData;
  char processState[0x1c];
  bool bLoadIntoFurniture;
};
class BGSProcessContext {
public:
  BGSProcessParams *pData;
  BGSProcedurePatrolExecState *rExecState;
  Actor &GetActor() const { return *pData->rProcessingActor; }
  BGSPackageDataList &GetPackageDataList() const {
    return *pData->PackageData;
  }
};
struct IPackageData {
  virtual ~IPackageData();
  bool bInitialized : 1;
  bool bValue : 1;
};
class BGSProcedureBase {
public:
  class ParameterArray {
  public:
    void *pParams;
  };
  virtual ~BGSProcedureBase();
  virtual void procVf1();
  virtual void procVf2();
  virtual void procVf3();
  virtual void procVf4();
  virtual void procVf5();
  virtual void procVf6();
  virtual void procVf7();
  virtual void procVf8();
  virtual void StartProcedure(BGSProcessContext &arContext) const;
  ParameterArray Params;
};
extern IPackageData *BGSProcedureBase_ParameterArray_GetParam_2(const BGSProcedureBase::ParameterArray *,
                                   unsigned, BGSPackageDataList &);
class BGSProcedurePatrol : public BGSProcedureBase {
public:
  virtual void InitActorAnimPose(BGSProcessContext &) const throw();
};

// src: PC_PDB_2019 0x1406ec2e0
void BGSProcedurePatrol::InitActorAnimPose(BGSProcessContext &arContext) const
    throw() {
  BGSProcedurePatrolExecState *rexecState = arContext.rExecState;
  Actor *ractor = arContext.pData->rProcessingActor;
  if (!arContext.pData->bLoadIntoFurniture)
    return;
  if (!rexecState->pPatrolData->QHasPatrolPoints())
    StartProcedure(arContext);
  IPackageData *ride =
      BGSProcedureBase_ParameterArray_GetParam_2(&Params, 4, arContext.GetPackageDataList());
  if ((ride ? ride->bValue : false) && ractor->CanUseMount())
    ractor->FindHorsetoRideOnLoad();
  rexecState->bInitInFlight = false;
  NiPointer<TESObjectREFR> sppatrolDestination(
      rexecState->pPatrolData->GetCurrentReference());
  if (sppatrolDestination.m_pObject) {
    TESObjectREFR *destination = sppatrolDestination.m_pObject;
    TESObjectCELL *pcell = ractor->pParentCell;
    AIProcess *pproc = ractor->pCurrentProcess;
    bool skyCell = Actor_DoesFly(ractor) && pcell ? pcell->TestFlag(13) : false;
    bool balreadyOnPerch = Actor_DoesFly(ractor) && pproc
                           ? BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_IsValid(pproc->GetCurrentFurniture())
                           : false;
    if ((destination->IsMarker() && destination->TestFlag(13)) ||
        (skyCell && !balreadyOnPerch)) {
      rexecState->bInitInFlight = true;
      ractor->StartFlight(kFlyCruising);
    } else if (destination->IsFurniture() && !Actor_IsPathing(ractor)) {
      unsigned iindex =
          destination->SetFirstFreeMarkerUsed(arContext.GetActor(), true);
      if (iindex != ~0u) {
        BGSProcedureTreeExecStateFactory_DestroySafe(rexecState->pSitSleepExecState);
        TESFurniture *pfurn =
            static_cast<TESFurniture *>(destination->pObjectReference);
        IProcedureTreeExecState *newState = 0;
        Entry<ExecStateCreator> *entry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().Find(BGSTypedItem_TypeName_BGSProcedureSitSleepExecState);
        if (entry && entry->value)
          newState = entry->value->Create();
        rexecState->pSitSleepExecState =
            static_cast<BGSProcedureSitSleepExecState *>(newState);
        PackageTarget *ptarg = rexecState->FurnTarget.Pointer;
        PackageTarget_SetTargType(ptarg, PTT_REFERENCE);
        PackageTarget_SetTargReference(ptarg, destination);
        if (pfurn->CanSleepOn())
          rexecState->pSitSleepExecState->InitSleep(&rexecState->FurnTarget);
        else
          rexecState->pSitSleepExecState->InitSit(&rexecState->FurnTarget);
        arContext.pData->rProcessingActor->UseFurniture(destination, iindex);
      }
    }
  }
}
}   // namespace ns_BGSProcedurePatrol_InitActorAnimPose

// @f4 0x1406ec590  shared/ai/BGSProcedurePatrol.cpp:411
namespace ns_BGSProcedurePatrol_Process {
struct Result
{
    uint64_t unk00;
    uint8_t flags;
};


struct BGSProcessParams
{
    Actor* rProcessingActor;
    uint8_t unk08[8];
    void* PackageData;
};

struct Other
{
    uint8_t unk00[0x79];
    uint8_t flag79;
};

struct BGSProcessContext
{
    BGSProcessParams* rParams;
    Other* rExecState;
};

struct BGSProcedurePatrol
{
    uint64_t unk00;
    uint64_t Parameters_ParametersA_pBuffer;
};

extern "C" Result* BGSProcedureBase_ParameterArray_GetParam_2(void* buffer, int type, void* selector);
extern "C" int Actor_GetProcessLevel(Actor* worker);
extern "C" void BGSProcedurePatrol_ProcessLow(BGSProcedurePatrol* source, BGSProcessContext* context);
extern "C" void BGSProcedurePatrol_ProcessHigh(BGSProcedurePatrol* source, BGSProcessContext* context);
extern "C" void BGSProcedurePatrol_ProcessStaticPath(BGSProcedurePatrol* source, BGSProcessContext* context);

// src: PC_PDB_2019 0x1406ec590
void BGSProcedurePatrol_Process(BGSProcedurePatrol* source, BGSProcessContext* arContext)
{
    BGSProcessParams* inner = arContext->rParams;
    void* selector = inner->PackageData;
    Actor* ractor = inner->rProcessingActor;

    Result* result = BGSProcedureBase_ParameterArray_GetParam_2(&source->Parameters_ParametersA_pBuffer, 5, selector);
    uint8_t flag;
    if (result != 0)
        flag = (result->flags >> 1) & 1;
    else
        flag = 0;

    Other* rexecState = arContext->rExecState;
    if (flag == 0) {
        if (ractor->pCurrentProcess == 0)
            return;
        int kind = Actor_GetProcessLevel(ractor);
        if (kind < 0)
            return;
        if (kind > 1) {
            if (kind > 3)
                return;
            if (rexecState->flag79 != 0)
                return;
            BGSProcedurePatrol_ProcessLow(source, arContext);
        } else {
            BGSProcedurePatrol_ProcessHigh(source, arContext);
        }
    } else {
        if (rexecState->flag79 != 0)
            return;
        BGSProcedurePatrol_ProcessStaticPath(source, arContext);
    }
}
}   // namespace ns_BGSProcedurePatrol_Process

// @f4 0x1406ec650  shared/ai/BGSProcedurePatrol.cpp:164
namespace ns_BGSProcedurePatrol_InitSDM {
class BGSProcedurePatrol; // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_uint64( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_IProcedure( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   pTable;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedurePatrol, IProcedure>       ProcedurePatrolCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes;
extern "C" uint64_t      autoRegBGSProcedurePatrol;
extern "C" uint32_t      S17_BGSProcedurePatrol;
extern "C" void          atexit_BGSProcedurePatrol_InitSDM_autoRegBGSProcedurePatrol();

template <class Creator, class FactoryManager>
class AutoRegisterFactory // src: RTTI
{
public:
    AutoRegisterFactory() {}
    virtual void Create() {}
};

template <class Product, class FactoryManager>
class AutoRegisterCreator // src: RTTI
    : public AutoRegisterFactory<BSTDerivedCreator<Product, IProcedure>, FactoryManager>
{
public:
    AutoRegisterCreator() {}
};

void RegisterProcedurePatrolFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes.Assign( "Patrol" );

    if ( ( S17_BGSProcedurePatrol & 1 ) == 0 )
    {
        S17_BGSProcedurePatrol |= 1;
        void* self = new ( &autoRegBGSProcedurePatrol )
            AutoRegisterFactory<ProcedurePatrolCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->pTable, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedurePatrol ) AutoRegisterCreator<BGSProcedurePatrol, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedurePatrol_InitSDM_autoRegBGSProcedurePatrol );
    }
}
}   // namespace ns_BGSProcedurePatrol_InitSDM

// @f4 0x1406edda0  shared/ai/BGSProcedurePatrol.cpp:1334
namespace ns_BGSProcedurePatrol_BuildAppropriatePathingRequest {
class BGSProcedurePatrol;
extern __declspec(thread) int etMemContextS;   // thread-local memory context tag
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

struct Actor;
struct TESObjectREFR;

// src: PDB 1.10.155
struct BGSProcessParams { Actor* rProcessingActor; };
// src: PDB 1.10.155
struct BGSProcessContext { BGSProcessParams* rParams; };

// src: PDB 1.10.155
struct Actor {
    void** vtable;                  // 0x00
    char pad0[0x130 - 8];
    uint32_t nFlyState;             // 0x130
};

// src: PDB 1.10.155
class TESObjectCELL;
struct TESObjectREFR {
    void** vtable;                  // 0x00
    char pad0[0xb8 - 8];
    TESObjectCELL* pParentCell;              // 0xb8
    char pad1[0xd0 - 0xc0];
    struct NiPoint3 { float x, y, z; } Location;  // 0xd0
};

// src: PDB 1.10.155
struct PathingRequest {
    void** vtable;                  // 0x00
    volatile long refCount;         // 0x08
    char pad0[0x83 - 0xc];
    uint8_t goalFlags;              // 0x83
};
// src: PDB 1.10.155
struct PathingRequestFly {
    void** vtable;                  // 0x00
    volatile long uiRefCount;         // 0x08
    char pad0[0x140 - 0xc];
    uint32_t hRef;                  // 0x140
};

// BSTSmartPointer<PathingRequest,BSTSmartPointerIntrusiveRefCount>  // src: PDB 1.10.155
struct PathingRequestPtr { PathingRequest* pPtr; };

// The vtable tail holding the DoesFloat virtual.  // src: reasoned
struct ActorVTable {
    char pad0[0x2d0];
    bool (*DoesFloat)(void*);
};

typedef void (__fastcall* RequestDtor)(PathingRequest*, int);

extern void MemoryManager_UpdateInitState(void* pool, void* fence);          // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void* MemoryManager_Allocate(void* pool, uint64_t size, unsigned align, bool clear);  // MemoryManager::Allocate  // src: PDB 1.10.155
extern void* PathingRequestFly_ctor(void* mem);                       // PathingRequestFly::PathingRequestFly  // src: PDB 1.10.155
extern void* PathingRequest_ctor(void* mem);                       // PathingRequest::PathingRequest  // src: PDB 1.10.155
extern void* TESObjectREFR_GetHandle(void* actor, void* out);          // TESObjectREFR::GetHandle  // src: PDB 1.10.155
extern void* TESObjectREFR_GetWorldSpace(TESObjectREFR* refr);             // TESObjectREFR::GetWorldspace  // src: PDB 1.10.155
extern void Actor_BuildRequest_TESObjectCELL(Actor* actor, PathingRequestPtr* request, void* location,
                          void* cell, void* world, float radius, void* avoid, bool flag);  // Actor::BuildRequest  // src: PDB 1.10.155
extern bool TESObjectREFR_IsMarker(TESObjectREFR* refr);              // TESObjectREFR::IsMarker  // src: PDB 1.10.155

void BGSProcedurePatrol_BuildAppropriatePathingRequest(const BGSProcedurePatrol* self, const BGSProcessContext& context, TESObjectREFR* arRefrToPathToC,
                   float patrolRadius, PathingRequestPtr* spRequest)
{
    struct TagSave { int value; } savedTag;
    savedTag.value = etMemContextS;
    etMemContextS = 0x4a;
    float fradius = patrolRadius;
    Actor* ractor = context.rParams->rProcessingActor;
    PathingRequestPtr* sp = spRequest;

    unsigned flyState = (ractor->nFlyState >> 14) & 7;
    if (flyState != 0 && flyState != 5)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x160, 0, false);
        PathingRequestFly* fly;
        if (mem != nullptr)
        {
            fly = (PathingRequestFly*)PathingRequestFly_ctor(mem);
            if (fly != nullptr)
                _InterlockedIncrement(&fly->uiRefCount);
        }
        else
            fly = nullptr;

        uint32_t handleBits;
        uint32_t* handle = (uint32_t*)TESObjectREFR_GetHandle(ractor, &handleBits);
        fly->hRef = *handle;

        PathingRequest* previous = sp->pPtr;
        _InterlockedIncrement(&fly->uiRefCount);
        sp->pPtr = (PathingRequest*)fly;
        if (previous != nullptr && _InterlockedDecrement(&previous->refCount) == 0)
            ((RequestDtor)previous->vtable[0])(previous, 1);

        int remaining = _InterlockedDecrement(&fly->uiRefCount);
        fradius = FLT_MAX;
        if (remaining == 0)
            ((RequestDtor)fly->vtable[0])((PathingRequest*)fly, 1);
    }
    else
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* mem = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x140, 0, false);
        PathingRequest* request;
        if (mem != nullptr)
            request = (PathingRequest*)PathingRequest_ctor(mem);
        else
            request = nullptr;

        PathingRequest* previous = sp->pPtr;
        if (request != previous)
        {
            if (request != nullptr)
                _InterlockedIncrement(&request->refCount);
            sp->pPtr = request;
            if (previous != nullptr && _InterlockedDecrement(&previous->refCount) == 0)
                ((RequestDtor)previous->vtable[0])(previous, 1);
        }
    }

    PathingRequestPtr local;
    local.pPtr = sp->pPtr;
    if (local.pPtr != nullptr)
        _InterlockedIncrement(&local.pPtr->refCount);

    void* parentCell = arRefrToPathToC->pParentCell;
    void* worldSpace = TESObjectREFR_GetWorldSpace(arRefrToPathToC);
    Actor_BuildRequest_TESObjectCELL(ractor, &local, &arRefrToPathToC->Location, parentCell, worldSpace, fradius, nullptr, false);

    PathingRequest* localRequest = local.pPtr;
    if (localRequest != nullptr && _InterlockedDecrement(&localRequest->refCount) == 0)
        ((RequestDtor)localRequest->vtable[0])(localRequest, 1);

    PathingRequest* finalRequest = sp->pPtr;
    bool isMarker = TESObjectREFR_IsMarker(arRefrToPathToC);
    finalRequest->goalFlags &= 0xfc;
    finalRequest->goalFlags |= isMarker ? 1 : 2;

    ActorVTable* actorVt = *(ActorVTable**)ractor;
    if (actorVt->DoesFloat(ractor))
    {
        ActorVTable* refrVt = *(ActorVTable**)arRefrToPathToC;
        if (refrVt->DoesFloat(arRefrToPathToC))
            sp->pPtr->goalFlags |= 0x10;
    }

    etMemContextS = savedTag.value;
}
}   // namespace ns_BGSProcedurePatrol_BuildAppropriatePathingRequest

// @f4 0x1406eed00  shared/ai/BGSProcedurePatrol.cpp:1512
namespace ns_BGSProcedurePatrol_ClearBuildQueueAndRequests {
struct BGSProcessContext;
struct Type1_8;
struct BSPathingSolution;
class PathingRequest;
class Type4_60;
class Type5_68;
struct BSActorPathingMessageQueue;

struct BGSProcessContext
{
	char pad00[0x8];
	Type1_8* rExecState;
};

struct Type1_8
{
	char pad00[0x50];
	PathingRequest* p50;
	BSPathingSolution* p58;
	Type4_60* p60;
	Type5_68* p68;
	BSActorPathingMessageQueue* p70;
};

struct BSPathingSolution
{
	volatile long uiRefCount;
};

class PathingRequest
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type4_60
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

class Type5_68
{

public:
	virtual void V0(unsigned int);
	volatile long u8;
};

struct BSActorPathingMessageQueue
{
	volatile long uiRefCount;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void BSPathingSolution_dtor(BSPathingSolution*);
void MemoryManager_UpdateInitState(void*, void*);
void BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue*, unsigned int);

void BGSProcedurePatrol_ClearBuildQueueAndRequests(void*, BGSProcessContext* arContext)
{
	Type1_8* rexecState = arContext->rExecState;
	BSPathingSolution* p582 = rexecState->p58;
	if (p582)
	{
	rexecState->p58 = 0;
	if (!_InterlockedDecrement(&p582->uiRefCount))
	{
	BSPathingSolution_dtor(p582);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(p582, false);
	}
	}
	PathingRequest* p502 = rexecState->p50;
	if (p502)
	{
	rexecState->p50 = 0;
	if (!_InterlockedDecrement(&p502->u8))
	{
	p502->V0(1);
	}
	}
	Type4_60* p602 = rexecState->p60;
	if (p602)
	{
	rexecState->p60 = 0;
	if (!_InterlockedDecrement(&p602->u8))
	{
	p602->V0(1);
	}
	}
	Type5_68* p682 = rexecState->p68;
	if (p682)
	{
	rexecState->p68 = 0;
	if (!_InterlockedDecrement(&p682->u8))
	{
	p682->V0(1);
	}
	}
	BSActorPathingMessageQueue* p702 = rexecState->p70;
	if (p702)
	{
	rexecState->p70 = 0;
	if (!_InterlockedDecrement(&p702->uiRefCount))
	{
	BSActorPathingMessageQueue_scalar_deleting_dtor(p702, 1);
	}
	}
}
}   // namespace ns_BGSProcedurePatrol_ClearBuildQueueAndRequests

// @f4 0x1406ef080  shared/ai/BGSProcedurePatrol.cpp:1573
namespace ns_BGSProcedurePatrol_ProcessLow {
class TESObjectREFR;
class BGSProcessContext;
class TESFile;


class TESObjectREFR {
public:
    bool IsSkyMarker() const;

    bool IsDeleted() const { return deleted; }

    std::aligned_storage<0x10, 8>::type formHeader;
    uint32_t : 5;
    uint32_t deleted : 1; // src: modding community (TESForm deleted flag)
    uint32_t : 26;
    std::aligned_storage<0xc, 4>::type formData;
    BSHandleRefObject handleRefObject;
    std::aligned_storage<0xe0, 8>::type referenceData;
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}

    T* get() const { return m_pObject; }

private:
    T* m_pObject;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& result);
};


// src: modding community (flight states)
enum FLY_STATE {
    kNotFlying = 0,
    kCruising = 2,
    kPerching = 5,
};

class Actor : public TESObjectREFR {
public:
    void StartFlight(FLY_STATE state);
    void StopFlight(bool immediate);

    std::aligned_storage<0x20, 8>::type actorInterfaces;
    uint32_t actorState;
    std::aligned_storage<0x1cc, 4>::type actorData;
    AIProcess* pCurrentProcess;
};

bool Actor_DoesFly(Actor* actor);

class PlayerCharacter {
public:
    bool IsSleepingorResting();

    std::aligned_storage<0xb6c, 4>::type playerData;
    uint32_t uiSleepSeconds;
};

extern PlayerCharacter* pPlayer;

// src: reasoned names for the stages of the low patrol procedure.
enum PatrolStage {
    kInit,
    kStartTravel,
    kTraveling,
    kAtReference,
};

class PatrolActorPackageData {
public:
    bool QHasPatrolPoints() const;

    virtual ~PatrolActorPackageData();
    PatrolStage eState;
};

BSPointerHandle<TESObjectREFR>* PatrolActorPackageData_GetCurrentReference(PatrolActorPackageData* patrolData, BSPointerHandle<TESObjectREFR>* handle);

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
    void* parentState;
};

class BGSProcedurePatrolExecState : public IProcedureTreeExecState {
public:
    PatrolActorPackageData* patrolData;
    std::aligned_storage<0x58, 8>::type patrolState;
    BSActorPathingMessageQueue* buildQueue;
};

class BGSProcessParams {
public:
    Actor* actor;
    AIProcess* process;
    BGSPackageDataList* packageData;
};

// src: PC_PDB_2019
class BGSProcessContext {
public:
    void SetNodeFailed();

    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

class BGSPackageDataBool {
public:
    virtual ~BGSPackageDataBool();
    uint8_t : 1;
    uint8_t value : 1;
    uint8_t : 6;
};

class BGSProcedureBase {
public:
    struct ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {};

    virtual ~BGSProcedureBase();
    virtual void Load(TESFile* file);
    virtual void Save(TESFile* file);
    virtual void InitLoadGame(BGSProcessContext& context) const;
    virtual IProcedureTreeExecState* CreateExecState() const;
    virtual void Process(BGSProcessContext& context) const;
    virtual void InitActorLocation(BGSProcessContext& context, BGSVisitProceduresInitActorLocation& visiter) const;
    virtual void InitActorAnimPose(BGSProcessContext& context) const;
    virtual void Finish(BGSProcessContext& context) const;
    virtual void InitExecState(BGSProcessContext& context) const;

protected:
    ParameterArray parameters;
};

void* PackageDataArray_GetAt(void* parameters, unsigned int index, void* packageData);

class BGSProcedurePatrol : public BGSProcedureBase {
protected:
    void ProcessLow(BGSProcessContext& arContext) const;
    void ClearBuildQueueAndRequests(BGSProcessContext& context) const;
    void StartTravelToRefLow(BGSProcessContext& context, bool patrolOption) const;
    float TravelingToNextRefLow(BGSProcessContext& context, bool patrolOption, float elapsed) const;
    float AtRefLow(BGSProcessContext& context, bool patrolOption, float elapsed) const;
};

// src: PC_PDB_2019 0x1406ef080
void BGSProcedurePatrol::ProcessLow(BGSProcessContext& arContext) const
{
    BGSProcedurePatrolExecState& rexecState = static_cast<BGSProcedurePatrolExecState&>(arContext.rExecState);
    Actor* ractor = arContext.rParams.actor;
    if (rexecState.buildQueue)
        ClearBuildQueueAndRequests(arContext);

    PatrolActorPackageData* pdata = rexecState.patrolData;
    if (!pdata)
        return arContext.SetNodeFailed();

    const BGSProcessParams& params = arContext.rParams;
    BGSPackageDataList* packageData = params.packageData;
    AIProcess* process = ractor->pCurrentProcess;
    const BGSPackageDataBool* option = static_cast<const BGSPackageDataBool*>(
        PackageDataArray_GetAt(const_cast<ParameterArray*>(&parameters), 4, packageData));
    const bool patrolOption = option ? option->value : false;

    float ftimeRemaining = process->GetTimeDelta();
    if (!pPlayer->IsSleepingorResting() ||
        static_cast<int32_t>((pPlayer->uiSleepSeconds + 3599u) / 3600u) <= 24) {
        while (ftimeRemaining > 0.0f) {
            switch (pdata->eState) {
            case kAtReference:
                ftimeRemaining = AtRefLow(arContext, patrolOption, ftimeRemaining);
                break;
            case kTraveling:
                ftimeRemaining = TravelingToNextRefLow(arContext, patrolOption, ftimeRemaining);
                break;
            case kInit:
                InitExecState(arContext);
                // Fall through to begin travel.
            case kStartTravel:
                if (!rexecState.patrolData->QHasPatrolPoints())
                    goto updateFlight;
                StartTravelToRefLow(arContext, patrolOption);
                if (arContext.bNodeDone)
                    goto updateFlight;
                break;
            default:
                goto updateFlight;
            }
        }
    }

updateFlight:
    if (!ractor->IsDeleted() && Actor_DoesFly(ractor)) {
        BSPointerHandle<TESObjectREFR> handle;
        const BSPointerHandle<TESObjectREFR>* destinationHandle = PatrolActorPackageData_GetCurrentReference(rexecState.patrolData, &handle);
        NiPointer<TESObjectREFR> sppatrolDestination;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(
            *destinationHandle, sppatrolDestination);
        TESObjectREFR* destination = sppatrolDestination.get();
        const bool skyMarker = destination && destination->IsSkyMarker();
        const uint32_t flyState = (ractor->actorState >> 14) & 7;
        const bool flying = flyState != kNotFlying && flyState != kPerching;

        if (skyMarker) {
            if (!flying)
                ractor->StartFlight(kCruising);
        } else if (flying) {
            ractor->StopFlight(true);
        }
        if (destination)
            destination->handleRefObject.DecRefCount();
    }
}
}   // namespace ns_BGSProcedurePatrol_ProcessLow

// @f4 0x1406f00a0  shared/ai/BGSProcedurePatrol.cpp:173
namespace ns_BGSProcedurePatrol_GetWaitTimeForPatrolPoint {
struct PatrolRefData { float fTimeAtRef; };   // the members used here

struct BGSPackageDataList;
struct ValueEntry {
    uint64_t unk00;
    uint64_t unk08;
    float value;
};
struct ValueTable;
ValueEntry* BGSProcedureBase_ParameterArray_GetParam(ValueTable* table, uint32_t kind, BGSPackageDataList* key);

struct ActorData;
struct CheckedActor;
PatrolRefData* ExtraDataList_GetPatrolRefData(ActorData* data);
bool TESObjectREFR_IsFurniture(CheckedActor* actor);
struct ActorRace;
bool TESFurniture_IsSpecial(ActorRace* race);

inline ActorData* GetData(CheckedActor* actor) {
    return *reinterpret_cast<ActorData**>(reinterpret_cast<char*>(actor) + 0x100);
}
inline ActorRace* GetRace(CheckedActor* actor) {
    return *reinterpret_cast<ActorRace**>(reinterpret_cast<char*>(actor) + 0xE0);
}

extern float fAIPatrolMinSecondsAtNormalFurniture_uValue_str;

struct BGSProcedurePatrol {
    uint64_t unk00;
    ValueTable* Parameters_ParametersA_pBuffer;
    float GetWaitTimeForPatrolPoint(BGSPackageDataList* key, CheckedActor* actor);
};
inline ValueTable* Table(BGSProcedurePatrol* source) {
    return reinterpret_cast<ValueTable*>(reinterpret_cast<char*>(source) + 8);
}

// The actor's value: its own (clamped to 0), else the table entry for key, else a default for eligible actors.
float BGSProcedurePatrol::GetWaitTimeForPatrolPoint(BGSPackageDataList* arPackageDataList, CheckedActor* apRef) {
    float result = 0.0f;
    if (apRef) {
        PatrolRefData* own = ExtraDataList_GetPatrolRefData(GetData(apRef));
        if (own) {
            if (own->fTimeAtRef >= result) {
                result = own->fTimeAtRef;
            }
        } else {
            ValueEntry* entry = BGSProcedureBase_ParameterArray_GetParam(Table(this), 6, arPackageDataList);
            if (entry) {
                result = entry->value;
            } else if (TESObjectREFR_IsFurniture(apRef) && GetRace(apRef) && !TESFurniture_IsSpecial(GetRace(apRef))) {
                result = fAIPatrolMinSecondsAtNormalFurniture_uValue_str;
            }
        }
    }
    return result;
}
}   // namespace ns_BGSProcedurePatrol_GetWaitTimeForPatrolPoint

// @f4 0x1406f0260  shared/ai/BGSProcedurePatrol.cpp:2258
namespace ns_BGSProcedurePatrolExecState_dtor {
struct BGSProcedurePatrolExecState;
struct BSActorPathingMessageQueue;
class PathingRequest;
class Type3_60;
struct BSPathingSolution;
class Type5_50;
class Type6_48;

struct BGSPackageDataRef
{
	char data[0x20];
};

struct BGSProcedurePatrolExecState
{
	void** pVtable;
	char pad08[0x20];
	BGSPackageDataRef FurnTarget;
	Type6_48* spPathRequest;
	Type5_50* spNextPathRequest;
	BSPathingSolution* spNextPath;
	Type3_60* spToOneAheadMarkerPathRequest;
	PathingRequest* spOneToTwoAheadMarkerPathRequest;
	BSActorPathingMessageQueue* spBuildingNextPathQueue;
};

struct BSActorPathingMessageQueue
{
	volatile long uiRefCount;
};

class PathingRequest
{

public:
	virtual ~PathingRequest();
	volatile long uiRefCount;
};

class Type3_60
{

public:
	virtual ~Type3_60();
	volatile long uiRefCount;
};

struct BSPathingSolution
{
	volatile long uiRefCount;
};

class Type5_50
{

public:
	virtual ~Type5_50();
	volatile long uiRefCount;
};

class Type6_48
{

public:
	virtual ~Type6_48();
	volatile long uiRefCount;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* BGSProcedurePatrolExecState_vftable[];
extern void* IProcedureTreeExecState_vftable[];
void BGSProcedurePatrolExecState_RecycleChildren();
void BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue*, unsigned int);
void BSPathingSolution_dtor(BSPathingSolution*);
void MemoryManager_UpdateInitState(void*, void*);
void BGSPackageDataPointerTemplate_dtor_IAITarget(void*);

void BGSProcedurePatrolExecState_dtor(BGSProcedurePatrolExecState* apThis)
{
	apThis->pVtable = BGSProcedurePatrolExecState_vftable;
	BGSProcedurePatrolExecState_RecycleChildren();
	BSActorPathingMessageQueue* p702 = apThis->spBuildingNextPathQueue;
	if (p702)
	{
	if (!_InterlockedDecrement(&p702->uiRefCount))
	{
	BSActorPathingMessageQueue_scalar_deleting_dtor(p702, 1);
	}
	}
	PathingRequest* p682 = apThis->spOneToTwoAheadMarkerPathRequest;
	if (p682)
	{
	if (!_InterlockedDecrement(&p682->uiRefCount))
	{
	delete p682;
	}
	}
	Type3_60* p602 = apThis->spToOneAheadMarkerPathRequest;
	if (p602)
	{
	if (!_InterlockedDecrement(&p602->uiRefCount))
	{
	delete p602;
	}
	}
	BSPathingSolution* p582 = apThis->spNextPath;
	if (p582)
	{
	if (!_InterlockedDecrement(&p582->uiRefCount))
	{
	BSPathingSolution_dtor(p582);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate(p582, false);
	}
	}
	Type5_50* p502 = apThis->spNextPathRequest;
	if (p502)
	{
	if (!_InterlockedDecrement(&p502->uiRefCount))
	{
	delete p502;
	}
	}
	Type6_48* p482 = apThis->spPathRequest;
	if (p482)
	{
	if (!_InterlockedDecrement(&p482->uiRefCount))
	{
	delete p482;
	}
	}
	BGSPackageDataPointerTemplate_dtor_IAITarget(&apThis->FurnTarget);
	apThis->pVtable = IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedurePatrolExecState_dtor

// @f4 0x1406f0370  shared/ai/BGSProcedurePatrol.cpp:2264
namespace ns_BGSProcedurePatrolExecState_RecycleChildren {
typedef void (*StoredCallback3)(uint64_t, uint64_t);
typedef void (*StoredCallback5)(uint64_t, uint64_t);
uint64_t BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
uint64_t BSTFactoryManager_GetFactory_IProcedureTreeExecState(uint64_t, uint64_t);

void BGSProcedurePatrolExecState_RecycleChildren(int64_t self)

{

  uint64_t *pPatrolData2;

  int64_t *value2;

  uint64_t value3;

  uint64_t iProcedureTreeExecState;

  int64_t *iProcedureTreeExecState2;

  pPatrolData2 = *(uint64_t * *)&((fields::BGSProcedurePatrolExecState *)self)->pPatrolData;

  if (pPatrolData2 != (uint64_t *)0x0) {

    delete reinterpret_cast<PatrolActorPackageData*>(pPatrolData2);

  }

  value2 = *(int64_t * *)&((fields::BGSProcedurePatrolExecState *)self)->pUseIdleMarkerExecState;

  *(uint64_t *)&((fields::BGSProcedurePatrolExecState *)self)->pPatrolData = 0;

  if (value2 != (int64_t *)0x0) {

    value3 = reinterpret_cast<uint64_t>(&reinterpret_cast<IProcedureTreeExecState*>(value2)->QType());

    iProcedureTreeExecState = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();

    iProcedureTreeExecState2 = (int64_t *)BSTFactoryManager_GetFactory_IProcedureTreeExecState((uint64_t)(iProcedureTreeExecState),(uint64_t)(value3));

    if (iProcedureTreeExecState2 != (int64_t *)0x0) {

      reinterpret_cast<IBSTCreator<IProcedureTreeExecState>*>(iProcedureTreeExecState2)->Destroy(reinterpret_cast<const IProcedureTreeExecState*>(value2));

    }

  }

  value2 = *(int64_t * *)&((fields::BGSProcedurePatrolExecState *)self)->pSitSleepExecState;

  *(uint64_t *)&((fields::BGSProcedurePatrolExecState *)self)->pUseIdleMarkerExecState = 0;

  if (value2 != (int64_t *)0x0) {

    value3 = reinterpret_cast<uint64_t>(&reinterpret_cast<IProcedureTreeExecState*>(value2)->QType());

    iProcedureTreeExecState = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();

    iProcedureTreeExecState2 = (int64_t *)BSTFactoryManager_GetFactory_IProcedureTreeExecState((uint64_t)(iProcedureTreeExecState),(uint64_t)(value3));

    if (iProcedureTreeExecState2 != (int64_t *)0x0) {

      reinterpret_cast<IBSTCreator<IProcedureTreeExecState>*>(iProcedureTreeExecState2)->Destroy(reinterpret_cast<const IProcedureTreeExecState*>(value2));

    }

  }

  *(uint64_t *)&((fields::BGSProcedurePatrolExecState *)self)->pSitSleepExecState = 0;

  return;

}
}   // namespace ns_BGSProcedurePatrolExecState_RecycleChildren

// @f4 0x1406f0450  shared/ai/BGSProcedurePatrol.cpp:2235
namespace ns_BGSProcedurePatrolExecState_CleanUp {
uint64_t Actor_DoesFly(uint64_t);
uint64_t Actor_StartFlight(uint64_t, uint32_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class PathingRequest {
public:

    virtual ~PathingRequest();
};

void BGSProcedurePatrolExecState_CleanUp(uint64_t self, uint64_t arCleanUpContext)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arCleanUpContext);
    const uint64_t callResult191 = Actor_DoesFly(value101);
    if (!(static_cast<uint8_t>(callResult191) == 0)) {
        const uint8_t value281 = *reinterpret_cast<const uint8_t*>(self + 0x7a);
        if (!(value281 == 0)) {
            const uint64_t callResult401 = reinterpret_cast<uint64_t>(reinterpret_cast<Actor*>(value101)->Get3D());
            if (!(callResult401 == 0)) {
                *reinterpret_cast<uint8_t*>(self + 0x7a) = 0;
                Actor_StartFlight(value101, FLY_STATE_CRUISING);
                const uint64_t value681 = *reinterpret_cast<const uint64_t*>(self + 0x48);
                if (!(value681 == 0)) {
                    *reinterpret_cast<uint64_t*>(self + 0x48) = 0;
                    const uint32_t atomicValue851 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value681)->value));
                    if (!(atomicValue851 != 0)) {
                        const uint64_t value911 = *reinterpret_cast<const uint64_t*>(value681);
                        delete reinterpret_cast<PathingRequest*>(value681);
                    }
                }
            }
        }
    }
}
}   // namespace ns_BGSProcedurePatrolExecState_CleanUp

// @f4 0x1406f04d0  shared/ai/BGSProcedurePatrol.cpp:2095
class BGSSaveGameBuffer;
extern void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer *, unsigned);
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *Buffer;
  unsigned iBufferSize, iBufferPosition;
  void BGSSaveGameBuffer_SaveDataEndian(const void *source, unsigned bytes, unsigned elementSize,
                     unsigned flags);
  template <class T>
  void SaveData(const T *source, unsigned bytes, unsigned flags = 0) {
    if (bytes == sizeof(T)) {
      T value = *source;
      unsigned end = iBufferPosition + sizeof(T);
      if (end > iBufferSize)
        BGSSaveGameBuffer_ExpandBuffer(this, end);
      *reinterpret_cast<T *>(Buffer + iBufferPosition) = value;
      iBufferPosition = end;
    } else {
      BGSSaveGameBuffer_SaveDataEndian(source, bytes, sizeof(T), flags);
    }
  }
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

struct SavedPath {
  virtual ~SavedPath();
  long uiRefCount;
  static void release(SavedPath *p) {
    if (p && !_InterlockedDecrement(&p->uiRefCount))
      delete p;
  }
};
struct PathingStreamSaveGame {
  struct Methods {
    void *baseMethods[12];
    void (*DoWritePathingRequest)(PathingStreamSaveGame *, SavedPath **);
    void (*DoWritePathingSolution)(PathingStreamSaveGame *, const void *);
  } *methods;
  BGSSaveFormBuffer *apSaveGameBuffer;
};
extern void PathingStreamSaveGame_ctor(PathingStreamSaveGame *, BGSSaveFormBuffer *);
extern void PathingStreamSaveGame_dtor(PathingStreamSaveGame *);

struct ProcedurePart {
  struct Methods {
    void *baseMethods[5];
    void (*SaveGame)(ProcedurePart *, BGSSaveFormBuffer *);
    void (*saveState)(ProcedurePart *, BGSSaveFormBuffer *, void *);
  } *methods;
};

struct BGSProcedurePatrolExecState {
  void *methods;
  float fStandardPatrolPointRadius;
  ProcedurePart *pPatrolData, *pUseIdleMarkerExecState, *pSitSleepExecState;
  char FurnTarget[32];
  SavedPath *spPathRequest, *spNextPathRequest;
  void *spNextPath;
  SavedPath *spToOneAheadMarkerPathRequest, *spOneToTwoAheadMarkerPathRequest;
  unsigned __int64 spBuildingNextPathQueue;
  bool flags[3];
};

void BGSProcedurePatrolExecState_SaveGame(const BGSProcedurePatrolExecState *state, BGSSaveFormBuffer *out, void *context) {
  bool hasTarget = state->pUseIdleMarkerExecState != 0;
  bool hasDestination = state->pSitSleepExecState != 0;
  out->SaveData(&state->fStandardPatrolPointRadius, sizeof(state->fStandardPatrolPointRadius));
  state->pPatrolData->methods->SaveGame(state->pPatrolData, out);
  out->SaveData(&hasTarget, sizeof(hasTarget));
  if (state->pUseIdleMarkerExecState)
    state->pUseIdleMarkerExecState->methods->saveState(state->pUseIdleMarkerExecState, out, context);
  out->SaveData(&hasDestination, sizeof(hasDestination));
  if (hasDestination)
    state->pSitSleepExecState->methods->saveState(state->pSitSleepExecState, out, context);
  PathingStreamSaveGame stream;
  PathingStreamSaveGame_ctor(&stream, out);
  SavedPath *path = state->spPathRequest;
  if (path)
    _InterlockedIncrement(&path->uiRefCount);
  stream.methods->DoWritePathingRequest(&stream, &path);
  out->SaveData(&state->flags[0], sizeof(bool));
  out->SaveData(&state->flags[1], sizeof(bool));
  out->SaveData(&state->flags[2], sizeof(bool));
  {
    SavedPath *next = state->spNextPathRequest;
    SavedPath *old = path;
    if (next)
      _InterlockedIncrement(&next->uiRefCount);
    path = next;
    SavedPath::release(old);
    stream.methods->DoWritePathingRequest(&stream, &path);
  }
  stream.methods->DoWritePathingSolution(&stream, &state->spNextPath);
  {
    SavedPath *next = state->spToOneAheadMarkerPathRequest;
    SavedPath *old = path;
    if (next)
      _InterlockedIncrement(&next->uiRefCount);
    path = next;
    SavedPath::release(old);
    stream.methods->DoWritePathingRequest(&stream, &path);
  }
  {
    SavedPath *next = state->spOneToTwoAheadMarkerPathRequest;
    SavedPath *old = path;
    if (next)
      _InterlockedIncrement(&next->uiRefCount);
    path = next;
    SavedPath::release(old);
    stream.methods->DoWritePathingRequest(&stream, &path);
  }
  SavedPath::release(path);
  PathingStreamSaveGame_dtor(&stream);
}

// @f4 0x1406f0e00  shared/ai/BGSProcedurePatrol.cpp:2205
namespace ns_BGSProcedurePatrolExecState_InitLoadGame {
class BGSLoadFormBuffer;
struct Handle { uint32_t iBits; };

struct ActorPackageLoadFormBuffer {
    uint64_t pBuffer;
    uint64_t pPackage;
};

struct PatrolActorPackageData {
    virtual void unk00();
    virtual void GetPackageType();
    virtual void GetProcedureExecState();
    virtual void SetProcedureExecState();
    virtual void ClearProcedureExecState();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame(ActorPackageLoadFormBuffer* buffer);
    struct Handle* PatrolActorPackageData_GetCurrentReference(struct Handle* out);
};

struct NiRefObject {
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct Result {
    uint64_t unk00;
    uint64_t SourceFiles;
    uint64_t unk10;
    uint64_t unk18;
    NiRefObject counter;
};

struct BSPointerHandleSmartPointer {
    Result* m_pObject;
    BSPointerHandleSmartPointer() : m_pObject(0) {}
};

struct BGSProcedureSitSleepExecState {
    virtual void unk00();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void* QType();
};

struct Match {
    virtual void unk00();
    virtual void unk08();
    virtual void Destroy(BGSProcedureSitSleepExecState* link);
};

class PackageTarget;
struct BGSProcedurePatrolExecState {
    uint64_t unk00;
    uint64_t unk08;
    PatrolActorPackageData* pPatrolData;
    uint64_t pUseIdleMarkerExecState;
    BGSProcedureSitSleepExecState* pSitSleepExecState;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t FurnTarget_NameAndFlags;
    PackageTarget* FurnTarget_Pointer;
};

void ActorPackageLoadFormBuffer_ctor_TESPackage(ActorPackageLoadFormBuffer* buffer, void* arg, bool flag);


void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle& handle, BSPointerHandleSmartPointer& out);
bool TESObjectREFR_IsFurniture(Result* result);
void PackageTarget_SetTargType(void* controller, int value);
void PackageTarget_SetTargReference_BSPointerHandle(void* controller, const Handle& value);
void BGSProcedureSitSleepExecState_SetExternalTarget(BGSProcedureSitSleepExecState* link, uint64_t* field);
void* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
void* BSTFactoryManager_GetFactory_IProcedureTreeExecState(void* manager, void* key);

void BGSProcedurePatrolExecState_InitLoadGame(BGSProcedurePatrolExecState* task, BGSLoadFormBuffer* apLoadGameBuffer)
{
    ActorPackageLoadFormBuffer loadBuffer;
    ActorPackageLoadFormBuffer_ctor_TESPackage(&loadBuffer, apLoadGameBuffer, false);
    task->pPatrolData->InitLoadGame(&loadBuffer);

    if (task->pSitSleepExecState != 0)
    {

        Handle first;
        const Handle* handle = task->pPatrolData->PatrolActorPackageData_GetCurrentReference(&first);
        BSPointerHandleSmartPointer sppatrolDestination;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(*handle, sppatrolDestination);
        BSPointerHandleSmartPointer held = sppatrolDestination;

        if (held.m_pObject != 0 && TESObjectREFR_IsFurniture(held.m_pObject))
        {
            PackageTarget* ppackTarget = task->FurnTarget_Pointer;
            PackageTarget_SetTargType(ppackTarget, PTT_REFERENCE);
            Handle second;
            PackageTarget_SetTargReference_BSPointerHandle(ppackTarget, *task->pPatrolData->PatrolActorPackageData_GetCurrentReference(&second));
            BGSProcedureSitSleepExecState_SetExternalTarget(task->pSitSleepExecState, &task->unk28);
        }
        else
        {
            BGSProcedureSitSleepExecState* link = task->pSitSleepExecState;
            if (link != 0)
            {
                void* key = link->QType();
                void* manager = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
                void* match = BSTFactoryManager_GetFactory_IProcedureTreeExecState(manager, key);
                if (match != 0)
                    ((Match*)match)->Destroy(link);
            }
            task->pSitSleepExecState = 0;
        }

        if (held.m_pObject != 0)
        {
            NiRefObject* counter = &held.m_pObject->counter;
            if ((_InterlockedDecrement(&counter->m_uiRefCount) & 0x3ff) == 0)
                counter->DeleteThis();
        }
    }
}
}   // namespace ns_BGSProcedurePatrolExecState_InitLoadGame

// @f4 0x1406f0fe0  shared/ai/BGSProcedurePatrol.cpp:807
namespace ns_SetDesiredMoveModeAndPathingSpeed_AIProcess {



// src: PDB 1.10.155
struct PathingRequest {
    char pad0[0x90];
    float fNormalizedSpeedAtGoal;
};

extern "C" ActorPackage* AIProcess_GetActorPackageThatIsRunning(AIProcess* arProcess);
extern "C" int AIProcess_CalculateMoveMode(AIProcess* arProcess, Actor* arActor, float afCurrentDistanceSqrC, float afRadiusSquared, float afScaledRadius, bool aUnused1, bool aUnused2);
extern "C" void AIProcess_SetActorsAnimation(AIProcess* arProcess, Actor* arActor, int aMoveMode, bool aFlag);
extern "C" float Actor_GetNormalizedSpeedFromMoveMode(Actor* arActor, bool aUnused1, bool aUnused2);

// src: PDB 1.10.155 `anonymous namespace'::SetDesiredMoveModeAndPathingSpeed
void SetDesiredMoveModeAndPathingSpeed_AIProcess(Actor* arActor, AIProcess* arProcess, PathingRequest* apRequest, float afCurrentDistanceSqrC, float afPatrolPointRadiusC)
{
    int emoveMode = 65;

    ActorPackage* pactorPack = AIProcess_GetActorPackageThatIsRunning(arProcess);
    bool modified = pactorPack != nullptr ? (unsigned char)((pactorPack->iModifiedPackageFlag >> 13) & 1) != 0 : false;
    bool bcouldRun = false;
    if (modified)
    {
        bcouldRun = afCurrentDistanceSqrC > 4096.0f;
        if (bcouldRun)
        {
            float fdistanceSq = afPatrolPointRadiusC * afPatrolPointRadiusC;
            float scaledRadius = fdistanceSq * 4.0f;
            emoveMode = AIProcess_CalculateMoveMode(arProcess, arActor, afCurrentDistanceSqrC, fdistanceSq, scaledRadius, false, false);
        }
    }

    AIProcess_SetActorsAnimation(arProcess, arActor, emoveMode, bcouldRun);

    if (apRequest != nullptr)
        apRequest->fNormalizedSpeedAtGoal = Actor_GetNormalizedSpeedFromMoveMode(arActor, false, false);
}
}   // namespace ns_SetDesiredMoveModeAndPathingSpeed_AIProcess

// @f4 0x1406f10e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedurePatrol_lambda_399255c9_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedurePatrol_lambda_399255c9_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedurePatrol_lambda_399255c9_operator_call

// @f4 0x1406f1160  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedurePatrol_lambda_719c0740_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedurePatrol_lambda_719c0740_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedurePatrol_lambda_719c0740_operator_call

// @f4 0x1406f1210  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePatrol_lambda_d6fa3775_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedurePatrol_lambda_d6fa3775_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSProcedurePatrol_lambda_d6fa3775_operator_call

// @f4 0x1406f1260  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedurePatrol_lambda_d6fa3775_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1406f12e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePatrol_lambda_ea10e5a9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedurePatrol_lambda_ea10e5a9_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedurePatrol_lambda_ea10e5a9_operator_call

// @f4 0x1406f1300  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePatrol_lambda_ea10e5a9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedurePatrol_lambda_ea10e5a9_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedurePatrol_lambda_ea10e5a9_helper_func_cdecl

// @f4 0x1406f1390  game/ai/AIProcess.h:1441
namespace ns_BGSProcedurePatrol_lambda_d783daf5_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedurePatrol_lambda_d783daf5_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePatrol_lambda_d783daf5_operator_call

// @f4 0x1406f13d0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedurePatrol_lambda_46b2fccb_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedurePatrol_lambda_46b2fccb_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePatrol_lambda_46b2fccb_operator_call

// @f4 0x1406f1410  game/ai/AIProcess.h:1441
namespace ns_BGSProcedurePatrol_lambda_e1aab458_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedurePatrol_lambda_e1aab458_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePatrol_lambda_e1aab458_operator_call

// @f4 0x1406f1460  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSPathingLocation_BSScrapArrayAllocator {
void BSPathingLocation_ctor_2(void* item, void* context);

struct Item
{
    uint8_t unk00[0x30];
};

struct BSTArray_BSPathingLocation_BSScrapArrayAllocator
{
    uint8_t unk00[8];
    Item* pBuffer;
};

void BSTArray_ConstructItems_BSPathingLocation_BSScrapArrayAllocator(BSTArray_BSPathingLocation_BSScrapArrayAllocator* owner, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    uint64_t wideIndex = aiStartIndex;
    BSPathingLocation* ploc = (BSPathingLocation*)((uint8_t*)owner->pBuffer + (wideIndex * 3) * 16);
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (ploc)
            BSPathingLocation_ctor_2(ploc, aP0);
        ploc = (BSPathingLocation*)((uint8_t*)ploc + 0x30);
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSPathingLocation_BSScrapArrayAllocator

// @f4 0x1406f14c0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BuildPathingLocationArrayFromRefs {
// Predicate applied to one array element; returns 1 on success.
extern int BuildPathingLocationArrayFromRefs_operator_call(void* context, int32_t* item);

// The game's dynamic array: heap allocator block followed by the base count.
struct ItemArray
{
    BSTArrayHeapAllocator allocator;  // data @ 0x00, capacity @ 0x08
    BSTArrayBase base;                // size @ 0x10

    int32_t* begin() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data); }
    int32_t* end() const { return base.size == 0 ? 0 : static_cast<int32_t*>(allocator.data) + base.size; }
};

// BSTArray_ForEach_BuildPathingLocationArrayFromRefs: walks the array until the predicate reports a failure.
int BSTArray_ForEach_BuildPathingLocationArrayFromRefs(ItemArray* items, void* functor)
{
    int32_t* it = items->begin();
    int32_t* end = items->end();
    int result = 1;
    while (it != end && (result = BuildPathingLocationArrayFromRefs_operator_call(functor, it)) == 1)
        ++it;
    return result;
}
}   // namespace ns_BSTArray_ForEach_BuildPathingLocationArrayFromRefs

// @f4 0x1406f1540  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedurePatrol {
struct FixedString;
struct ProcedureFactoryTable;
struct PatrolProcedureCreator;

struct ProcedureFactoryManager
{
    void* dispatch;
    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const void* AutoRegisterFactory_vftable_BGSProcedurePatrol[];
extern const void* AutoRegisterCreator_vftable_BGSProcedurePatrol[];

ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(ProcedureFactoryTable* table, const FixedString& name,
                   PatrolProcedureCreator* const& creator);

struct PatrolProcedureCreator
{
    const void* dispatch;
    PatrolProcedureCreator* AutoRegisterCreator_ctor_BGSProcedurePatrol(const FixedString& name);
};

PatrolProcedureCreator* PatrolProcedureCreator::AutoRegisterCreator_ctor_BGSProcedurePatrol(const FixedString& arIdentifier)
{
    dispatch = AutoRegisterFactory_vftable_BGSProcedurePatrol;
    PatrolProcedureCreator* creator = this;
    ProcedureFactoryManager* manager = BSTSingletonImplicit_QInstance_IProcedure();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(manager->Table(), arIdentifier, creator);
    dispatch = AutoRegisterCreator_vftable_BGSProcedurePatrol;
    return this;
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedurePatrol

// @f4 0x1406f1590  bssystem/bstfactory.h:205
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedurePatrol;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedurePatrol(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedurePatrol;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, manager, &self);
    return object;
}

// @f4 0x1406f15e0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePatrolParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedurePatrolParamTypes[];  // src: RTTI (the template argument)

// One BSTArray: its heap block, then its count.
struct ParamArray {
    ParamArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~ParamArray();

    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase          base;       // 10
};

// The procedure's parameters and whether they are set.
struct ParameterArray {
    ParameterArray() { bPointerMode = false; }

    ParamArray ParametersA;  // 00
    bool                 bPointerMode;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : uiFlags(0), pFlagOverrides(0) {}
    virtual ~BGSProcedureBase();

    ParameterArray  Parameters;  // 08
    uint32_t             uiFlags;   // 28
    uint64_t             pFlagOverrides;   // 30
};

// A procedure with a fixed table of parameter types.  src: RTTI
template <class Base, const BGSProcedureParamInfo* PARAMS>
class BGSProcedureTyped : public Base {
public:
    BGSProcedureTyped();
    virtual ~BGSProcedureTyped();
};

template <class Base, const BGSProcedureParamInfo* PARAMS>
BGSProcedureTyped<Base, PARAMS>::BGSProcedureTyped()
{
}

template BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePatrolParamTypes_ctor

// @f4 0x1406f1640  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSPathingLocation_ctor {
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct BSScrapArrayAllocator {
    uint64_t pScrapHeap;
    uint64_t pBuffer;
    uint32_t uiAllocSize;
    uint32_t unk14;
    BSTArrayBase array;
};

struct Functor {
    void* vtable;
    void* allocator;
};

extern "C" BSScrapArrayAllocator* BSScrapArray_BSPathingLocation_ctor(BSScrapArrayAllocator* self, uint32_t auiReserveSize)
{
    self->pScrapHeap = 0;
    self->pBuffer = 0;
    self->uiAllocSize = 0;
    BSTArrayBase_ctor(&self->array);
    Functor functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->array, &functor, auiReserveSize, 0x30);
    return self;
}
}   // namespace ns_BSScrapArray_BSPathingLocation_ctor

// @f4 0x1406f16b0  bscore/BSTArray.inl:56
namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_ctor {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* heap;
    void* storage;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<T, BSScrapArrayAllocator> for elements of 0x30 bytes.
struct ScrapRecordArray : BSScrapArrayAllocator, BSTArrayBase
{
};

BSTArrayBase* BSTArrayBase_ctor(BSTArrayBase* size);
bool BSTArrayBase_InitialReserve(BSTArrayBase* size, BSTArrayBase::IAllocatorFunctor* allocator,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array with room for initialCapacity elements.
ScrapRecordArray* BSTArray_BSPathingLocation_BSScrapArrayAllocator_ctor(ScrapRecordArray* array, uint32_t aiReserveSize)
{
    array->heap = 0;
    array->storage = 0;
    array->capacity = 0;
    BSTArrayBase_ctor(array);
    ScrapAllocatorFunctor allocator(array);
    const uint32_t elementSize = 0x30;
    BSTArrayBase_InitialReserve(array, &allocator, aiReserveSize, elementSize);
    return array;
}
}   // namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_ctor

// @f4 0x1406f1730  shared/ai/BGSProcedurePatrol.h:59
namespace ns_BGSProcedurePatrol_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedurePatrol)



void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct ParameterArray
{
    ParameterArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BGSProcedureBaseUnknown28
{
    BGSProcedureBaseUnknown28() : count(0), data(0) {}

    uint32_t count;
    void* data;
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : Parameters_bPointerMode(false)
    {
    }
    virtual ~BGSProcedureBase();

    ParameterArray unknown08;
    bool Parameters_bPointerMode;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedurePatrol : public BGSProcedureBase
{
public:
    BGSProcedurePatrol();
};

BGSProcedurePatrol::BGSProcedurePatrol()
{
}
}   // namespace ns_BGSProcedurePatrol_ctor

// @f4 0x1406f17d0
namespace ns_BSScrapArray_BSPathingLocation_dtor {
void BSPathingLocation_dtor(void* item);
void BSScrapArrayAllocator_Deallocate(void* owner);
void BSTArrayBase_dtor(void* base);

struct Item {
    char data[0x30];
};

struct BSScrapArray_BSPathingLocation {
    char unk00[8];
    Item* pBuffer;
    char unk10[8];
    uint32_t iSize;
};

// BSScrapArray_BSPathingLocation_dtor: release the owned element array and clear the base.
void BSScrapArray_BSPathingLocation_dtor(BSScrapArray_BSPathingLocation* self)
{
    Item* item = self->pBuffer;
    if (item) {
        uint32_t count = self->iSize;
        if (count) {
            size_t remaining = count;
            do {
                BSPathingLocation_dtor(item);
                ++item;
            } while (--remaining);
        }
        BSScrapArrayAllocator_Deallocate(self);
        self->iSize = 0;
    }
    BSTArrayBase_dtor(&self->iSize);
}
}   // namespace ns_BSScrapArray_BSPathingLocation_dtor

// @f4 0x1406f1830  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_dtor {
extern void BSPathingLocation_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSTArray_BSPathingLocation_BSScrapArrayAllocator_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingLocation_dtor(data);
                data += 0x30;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_dtor

// @f4 0x1406f18c0  shared/ai/BGSProcedurePatrol.cpp:90
namespace ns_BuildPathingLocationArrayFromRefs_operator_call {
struct BuildPathingLocationArrayFromRefs;
struct BSScrapArray_BSPathingLocation;
struct Object3;
struct NiRefObject;

struct BuildPathingLocationArrayFromRefs
{
    BSScrapArray_BSPathingLocation* rLocationsA;
};

struct BSScrapArray_BSPathingLocation
{
    uint8_t pad0[0x8];
    void* pBuffer;
    int uiAllocSize;
    uint8_t pad14[0x4];
    int iSize;
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20;
};

struct NiRefObject
{
    virtual void vf0();
    virtual void DeleteThis();
    int m_uiRefCount;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable;
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_Pathing;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* Pathing_MakePathingLocation_TESObjectREFR(void*, void*, void*);
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void* BSPathingLocation_ctor_2(void*, void*);
void* BSPathingLocation_dtor(void*);

int BuildPathingLocationArrayFromRefs_operator_call(BuildPathingLocationArrayFromRefs* apThis, void* ahRef)
{
    void* spref;
    unsigned char loc[48];
    StackObj20 tmp3;
    unsigned char rloc[48];
    spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahRef, &spref);
    void* value15 = spref;
    if (spref != 0)
    {
        Object3* value2 = (Object3*)spref;
        Pathing_MakePathingLocation_TESObjectREFR(BSTSingletonSDMBase_pinstanceS_Pathing, loc, spref);
        BSScrapArray_BSPathingLocation* value4 = apThis->rLocationsA;
        int value5 = apThis->rLocationsA->uiAllocSize;
        void* value6 = &apThis->rLocationsA->iSize;
        tmp3.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        tmp3.m8 = value4;
        int result3 = BSTArrayBase_AddUninitialized(value6, &tmp3, value5, 0x30);
        tmp3.m0 = &BSTArrayBase_IAllocatorFunctor_vftable;
        if (result3 != -1)
        {
            if (((uint8_t*)value4->pBuffer + ((uint64_t)(uint32_t)result3 * 48)) != 0)
            {
                BSPathingLocation_ctor_2((uint8_t*)value4->pBuffer + ((uint64_t)(uint32_t)result3 * 48), loc);
            }
        }
        BSPathingLocation_ctor_2(rloc, (uint8_t*)apThis->rLocationsA->pBuffer + ((((unsigned __int64)(unsigned int)(apThis->rLocationsA->iSize - 1)) * 3) << 4));
        BSPathingLocation_dtor(rloc);
        BSPathingLocation_dtor(loc);
        NiRefObject* sub = (NiRefObject*)&value2->m20;
        long result8 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result8 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value15 = value2;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BuildPathingLocationArrayFromRefs_operator_call

// @f4 0x1406f19e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedurePatrol {

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   AutoRegisterCreator<BGSProcedurePatrol, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedurePatrol_BSTCreateFactoryManager_BSFixedString_IProcedure_256_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
{
    object->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedurePatrol

// @f4 0x1406f1a30
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedurePatrol {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedurePatrol(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IBSTCreator_IProcedure_vftable;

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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedurePatrol

// @f4 0x1406f1a80
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedurePatrolParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedurePatrolParamTypes(void* apArg1, int apArg2)
{
    BGSProcedureBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedurePatrolParamTypes

// @f4 0x1406f1ae0
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedurePatrolExecState(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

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

// @f4 0x1406f1b30
namespace ns_BSTDerivedCreator_BGSProcedurePatrol_IProcedure_scalar_deleting_dtor {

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
//   BSTDerivedCreator<BGSProcedurePatrol, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedurePatrol_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
{
    creator->IBSTCreator<IProcedure>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedurePatrol_IProcedure_scalar_deleting_dtor

// @f4 0x1406f1b80
namespace ns_BGSProcedurePatrol_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedurePatrol, vtable slot 0 is its scalar deleting destructor)
class BGSProcedurePatrol
{
public:
	virtual ~BGSProcedurePatrol() { BGSProcedureBase_dtor(this); }

	void* BGSProcedurePatrol_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedurePatrol::BGSProcedurePatrol_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedurePatrol::~BGSProcedurePatrol();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedurePatrol_scalar_deleting_dtor

// @f4 0x1406f1be0
namespace ns_BGSProcedurePatrolExecState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedurePatrolExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedurePatrolExecState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedurePatrolExecState_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedurePatrolExecState_scalar_deleting_dtor

// @f4 0x1406f1c40
namespace ns_BSPathingLocation_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLocation_dtor(void*, int);

void* BSPathingLocation_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPathingLocation_dtor(apArg1, apArg2);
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
}   // namespace ns_BSPathingLocation_scalar_deleting_dtor

// @f4 0x1406f1ca0  bscore/BSTArray.inl:602
namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_Add_BGSProcedurePatrol {
extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
extern void* BSTArrayBase_IAllocatorFunctor_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* a_base, void* a_functor, uint32_t a_capacity, uint32_t a_elemSize);
extern void BSPathingLocation_ctor_2(void* a_elem, const void* a_src);

struct Functor {
    void* vftable;
    void* m_allocator;
};

struct BSTArray_BSPathingLocation_BSScrapArrayAllocator {
    uint64_t pScrapHeap;
    uint8_t* pBuffer;
    uint32_t uiAllocSize;
    uint32_t m_o14;
    uint8_t m_o18[8];
};

uint32_t BSTArray_BSPathingLocation_BSScrapArrayAllocator_Add_BGSProcedurePatrol(BSTArray_BSPathingLocation_BSScrapArrayAllocator* a_this, const void* amValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.m_allocator = a_this;
    uint32_t iindex = BSTArrayBase_AddUninitialized(a_this->m_o18, &functor, a_this->uiAllocSize, 0x30);
    functor.vftable = &BSTArrayBase_IAllocatorFunctor_vftable;
    uint8_t* elem = a_this->pBuffer + (static_cast<uint64_t>(iindex) * 0x30);
    if (elem) {
        BSPathingLocation_ctor_2(elem, amValue);
    }
    return iindex;
}
}   // namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_Add_BGSProcedurePatrol

// @f4 0x1406f1da0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_AddUninitialized {
struct BSPathingLocation {
    uint64_t f[6];   // size 0x30
};
}   // namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_AddUninitialized
template unsigned int BSTArray<ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_AddUninitialized::BSPathingLocation, BSScrapArrayAllocator>::AddUninitialized();

// @f4 0x1406f1de0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_Clear {
extern "C" void BSPathingLocation_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t pNavMesh;
    uint64_t pNavMeshes;
    uint64_t spCell;
    uint64_t v5;
};
struct BSTArray_BSPathingLocation_BSScrapArrayAllocator {
    uint64_t pScrapHeap;
    Elem* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unk14;
    uint32_t iSize;
};
void BSTArray_BSPathingLocation_BSScrapArrayAllocator_Clear(BSTArray_BSPathingLocation_BSScrapArrayAllocator* arr, bool abFreeMemory) {
    Elem* p = arr->pBuffer;
    if (p) {
        uint32_t n = arr->iSize;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPathingLocation_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->iSize = 0;
    }
}
}   // namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_Clear

// @f4 0x1406f1f20  bssystem/bstcreatefactory.h:111
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
#endif

void BSTDerivedCreator_BGSProcedurePatrol_IProcedure_Destroy(void*, IProcedure* apCreatedObject)
{
    delete apCreatedObject;
}
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406f1f40  bscore/BSTArray.inl:1452
namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_DestructItems {
void BSPathingLocation_dtor(void* element);

struct Element48
{
    uint8_t unk00[0x30];
};

struct BSTArray_BSPathingLocation_BSScrapArrayAllocator
{
    void* pScrapHeap;
    Element48* pBuffer;
};

void BSTArray_BSPathingLocation_BSScrapArrayAllocator_DestructItems(BSTArray_BSPathingLocation_BSScrapArrayAllocator* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    Element48* ploc = &owner->pBuffer[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        BSPathingLocation_dtor(ploc);
        ++ploc;
    }
}
}   // namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_DestructItems

// @f4 0x1406f1fb0  shared/ai/BGSProcedure.h:354
extern const BGSProcedureParamInfo kProcedurePatrolParamTypes[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedurePatrolParamTypes(const void*, uint32_t index)
{
    return kProcedurePatrolParamTypes[index].type;
}

// @f4 0x1406f1fd0  bssystem/BSTSmartPointer.h:74
namespace ns_GetPtr_PathingRequest {
struct Object
{
    uint64_t pPtr; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t GetPtr_PathingRequest(const Object* aPtr)
{
    return aPtr->pPtr;
}
}   // namespace ns_GetPtr_PathingRequest

// @f4 0x1406f1fe0  shared/ai/PackageDataPatrol.h:100
struct PatrolRefData {
    float fTimeAtRef;
    float GetTimeAtRef();
};

float PatrolRefData::GetTimeAtRef() {
    return fTimeAtRef;
}

// @f4 0x1406f1ff0  bscore/BSTArray.inl:1486
namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_InitialReserve {
struct BSPathingLocation {
    uint64_t f[6];   // size 0x30
};
}   // namespace ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_InitialReserve
template bool BSTArray<ns_BSTArray_BSPathingLocation_BSScrapArrayAllocator_InitialReserve::BSPathingLocation, BSScrapArrayAllocator>::InitialReserve(unsigned int);

// @f4 0x1406f2030  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedurePatrolParamTypes {
extern const BGSProcedureParamInfo kProcedurePatrolParamTypes[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedurePatrolParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedurePatrolParamTypes[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedurePatrolParamTypes

// @f4 0x1406f2050  shared/ai/BGSProcedure.h:336
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedurePatrolParamTypes {

extern const BGSProcedureParamInfo kProcedurePatrolParamTypes_0_pTypeCheck[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* BGSProcedureTyped_QExpectedParamType_kProcedurePatrolParamTypes(const void* object, uint32_t iparamIndex)
{
    return kProcedurePatrolParamTypes_0_pTypeCheck[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedurePatrolParamTypes

// @f4 0x1406f2070  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedurePatrolParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedurePatrolParamTypes: calls GetTypeName of the object in entry a_index of the table kProcedurePatrolParamTypes_0_pTypeCheck.
// src: reasoned (name unknown)
class IPackageDataTypeCheck {
public:
    virtual void Unk00();
    virtual void GetTypeName();  // 08
};

struct Entry {
    IPackageDataTypeCheck* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry kProcedurePatrolParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedurePatrolParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedurePatrolParamTypes(uint32_t iparamIndex)
{
    kProcedurePatrolParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedurePatrolParamTypes

// @f4 0x1406f2090  shared/ai/BGSProcessContext.h:273
namespace ns_BGSProcessContext_QLoadIntoFurniture {
class TESQuest;
struct BGSProcessParams {
    void* rProcessingActor;
    TESQuest* pQuest;
    void* PackageData;
    void* rActorPackage;
    void* rVisitor;
    void* unk28;
    uint32_t unk30;
    uint8_t bLoadIntoFurniture;
};

struct BGSProcessContext {
    BGSProcessParams* rParams;
    uint8_t QLoadIntoFurniture() const;
};

uint8_t BGSProcessContext::QLoadIntoFurniture() const
{
    return rParams->bLoadIntoFurniture;
}
}   // namespace ns_BGSProcessContext_QLoadIntoFurniture

// @f4 0x1406f20a0  shared/ai/BGSProcessContext.h:187
struct BGSProcessParams {
    uint64_t rProcessingActor;
    uint64_t pQuest;
    uint64_t PackageData;
    uint64_t rActorPackage;
    uint64_t rVisitor;
    uint64_t unk28;
    uint32_t unk30;
    uint8_t bLoadIntoFurniture;
    unsigned int QLoadIntoFurniture();
};

unsigned int BGSProcessParams::QLoadIntoFurniture() {
    return bLoadIntoFurniture;
}

// @f4 0x1406f20b0  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePatrolParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedurePatrolParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedurePatrolParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePatrolParamTypes_QType

// @f4 0x1406f20c0  shared/ai/BGSTypedItem.h:46
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedurePatrolExecState;

class BGSProcedurePatrolExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedurePatrolExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedurePatrolExecState;
}

// @f4 0x1406f20d0  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePatrolParamTypes_QTypeS {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes;

const char* BGSProcedureTyped_BGSProcedureBase_kProcedurePatrolParamTypes_QTypeS()
{
    return &BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedurePatrolParamTypes_QTypeS

// @f4 0x1406f20e0  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_QTypeS_kProcedureUseIdleMarkerParamTypes {
// Returns the address of the static data object bound at this address.
extern "C" const char BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes;

const char* BGSProcedureTyped_QTypeS_kProcedureUseIdleMarkerParamTypes()
{
    return &BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes;
}
}   // namespace ns_BGSProcedureTyped_QTypeS_kProcedureUseIdleMarkerParamTypes

// @f4 0x1406f20f0  bspathfinding/BSPathingLocation.h:128
struct Self {
    void* unk00;
    void* unk08;
    void* pNavMesh;
    void* pNavMeshes;
    void* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
};

bool BSPathingLocation_QUnused(const Self* self)
{
    return (self->uiFlags & 2) > 0;
}

// @f4 0x1406f2100  shared/ai/BGSProcessContext.h:286
struct BGSProcessContext {
  char *rParams;
};

void BGSProcessContext_SetProcedureControlsSpeedAtPathEnd(BGSProcessContext *object) {
  char *target = object->rParams;
  target[0x33] = 1;
}

// @f4 0x1406f2110  shared/ai/BGSProcessContext.h:196
namespace ns_BGSProcessParams_SetProcedureControlsSpeedAtPathEnd {
struct BGSProcessParams {
    uint64_t rProcessingActor;
    uint64_t pQuest;
    uint64_t PackageData;
    uint64_t rActorPackage;
    uint64_t rVisitor;
    uint64_t unk28;
    uint16_t unk30;
    uint8_t bContinueProcessing;
    uint8_t bProcedureControlsSpeedAtPathEnd;
    void SetProcedureControlsSpeedAtPathEnd();
};

void BGSProcessParams::SetProcedureControlsSpeedAtPathEnd() {
    bProcedureControlsSpeedAtPathEnd = 1;
}
}   // namespace ns_BGSProcessParams_SetProcedureControlsSpeedAtPathEnd

// @f4 0x142a5dde0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePatrol {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePatrol();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePatrol() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePatrol);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePatrol

// @f4 0x142a5de10  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedurePatrol()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a5de20  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePatrol {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePatrol();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePatrol()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePatrol);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePatrol

// @f4 0x142a5de30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedurePatrol {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedurePatrol();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedurePatrol()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedurePatrol);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedurePatrol

// @f4 0x142a5de40  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePatrol {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePatrol();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePatrol()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePatrol);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePatrol

// @f4 0x142a5de50  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePatrol();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePatrol()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePatrol);
}

// @f4 0x142a5de60  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedurePatrol {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedurePatrol();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedurePatrol()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedurePatrol);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedurePatrol

// @f4 0x142a5de70  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePatrol {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePatrol();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePatrol()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePatrol);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePatrol

// @f4 0x142a5de80  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePatrol {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePatrol();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePatrol);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePatrol

// @f4 0x142a5dea0  shared/ai/BGSProcedure.h:361
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes_BGSProcedurePatrol();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes_BGSProcedurePatrol);
}

// @f4 0x142a5dec0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedurePatrol {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedurePatrol();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedurePatrol);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedurePatrol

// @f4 0x142a5dee0  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedurePatrol {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedurePatrol();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedurePatrol);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedurePatrol

// @f4 0x142a5df00  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedurePatrol {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedurePatrol();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedurePatrol);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedurePatrol

// @f4 0x142a5df20  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedurePatrol();

void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedurePatrol);
}

// @f4 0x142a5df40  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePatrol {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePatrol();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePatrol);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePatrol

// @f4 0x142a5df60  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSProcedurePatrol {
extern unsigned char BGSTypedItem_TypeName_BGSProcedurePatrolExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSProcedurePatrol();

void init_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedurePatrolExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSProcedurePatrol);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSProcedurePatrol

// @f4 0x142a5df80  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedurePatrol {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureSitSleepExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedurePatrol();

void init_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureSitSleepExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedurePatrol);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedurePatrol

// @f4 0x142a5dfa0  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePatrol();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePatrol);
}

// @f4 0x142a5dfc0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol

// @f4 0x142a5dfe0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePatrol {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePatrol();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePatrol);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePatrol

// @f4 0x142a5e000  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol

// @f4 0x142a5e020  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePatrol();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePatrol);
}

// @f4 0x142a5e040  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePatrol {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePatrol();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePatrol);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePatrol

// @f4 0x142a5e060  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePatrol {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePatrol();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePatrol);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePatrol

// @f4 0x142a5e080  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol

// @f4 0x142a5e0a0  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePatrol();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePatrol);
}

// @f4 0x142a5e0c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedurePatrol {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedurePatrol();

void init_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedurePatrol()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedurePatrol);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedurePatrol

// @f4 0x142a5e0e0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedurePatrol {
extern float DEG_1_BGSProcedurePatrol;
extern float DEG_15_BGSProcedurePatrol;

void init_DEG_15_BGSProcedurePatrol()
{
	DEG_15_BGSProcedurePatrol = 15.0f * DEG_1_BGSProcedurePatrol;
}
}   // namespace ns_init_DEG_15_BGSProcedurePatrol

// @f4 0x142a5e100  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedurePatrol {
extern float DEG_TO_RAD_BGSProcedurePatrol;
extern float DEG_1_BGSProcedurePatrol;

void init_DEG_1_BGSProcedurePatrol()
{
    DEG_1_BGSProcedurePatrol = DEG_TO_RAD_BGSProcedurePatrol;
}
}   // namespace ns_init_DEG_1_BGSProcedurePatrol

// @f4 0x142a5e120  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedurePatrol[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedurePatrol()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedurePatrol, 0);
}

// @f4 0x142a5e130  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedurePatrol {
extern float fHk2BSScaleSC_BGSProcedurePatrol;
extern float fBS2HkScaleSC_BGSProcedurePatrol;

void init_bhkConvert_fBS2HkScaleSC_BGSProcedurePatrol()
{
    fBS2HkScaleSC_BGSProcedurePatrol = 1.0f / fHk2BSScaleSC_BGSProcedurePatrol;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedurePatrol

// @f4 0x142a5e150  shared/ai/BGSProcedurePatrol.cpp:72
namespace ns_init_fMaxAngleToBlendPathTangentsSC {
extern float DEG_TO_RAD_BGSProcedurePatrol;
extern float fMaxAngleToBlendPathTangentsSC;

void init_fMaxAngleToBlendPathTangentsSC()
{
	fMaxAngleToBlendPathTangentsSC = 115.0f * DEG_TO_RAD_BGSProcedurePatrol;
}
}   // namespace ns_init_fMaxAngleToBlendPathTangentsSC

// @f4 0x142a5e170  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedurePatrol {
extern float DEG_15_BGSProcedurePatrol;
extern float fMaxAngleToConsiderForwardC_BGSProcedurePatrol;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedurePatrol()
{
    fMaxAngleToConsiderForwardC_BGSProcedurePatrol = DEG_15_BGSProcedurePatrol;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedurePatrol

// @f4 0x142a5e190  bsanimation/AnimationSpeedInformation.h:148
extern float DEG_15_BGSProcedurePatrol;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePatrol;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePatrol()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePatrol = DEG_15_BGSProcedurePatrol;
}

// @f4 0x142a5e1b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedurePatrol {
extern float DEG_1_BGSProcedurePatrol;
extern float fSmallAngleS_BGSProcedurePatrol;

void init_Movement_Constants_fSmallAngleS_BGSProcedurePatrol()
{
    fSmallAngleS_BGSProcedurePatrol = DEG_1_BGSProcedurePatrol;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedurePatrol

// @f4 0x142a5e1d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedurePatrol {
extern float DEG_1_BGSProcedurePatrol;
extern float fSmallAngleSpeedS_BGSProcedurePatrol;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedurePatrol()
{
    fSmallAngleSpeedS_BGSProcedurePatrol = DEG_1_BGSProcedurePatrol;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedurePatrol

// @f4 0x142a5e1f0  shared/ai/BGSProcedurePatrol.cpp:149
namespace ns_init_kProcedurePatrolParamTypes {
class BGSPackageDataBool;
class BGSPackageDataFloat;
class BGSPackageDataRef;
class IAITarget;


class PackageTypeInfo;
class IPackageDataTypeCheck {
public:
    virtual ~IPackageDataTypeCheck();
    virtual const PackageTypeInfo* GetInputType() const = 0;
    virtual const PackageTypeInfo* GetStorageType() const = 0;
};

template<class Input, class Storage>
class BGSPackageDataTypeCheck : public IPackageDataTypeCheck {
public:
    virtual const PackageTypeInfo* GetInputType() const;
    virtual const PackageTypeInfo* GetStorageType() const;
};

struct PackageParameter {
    const char* name;
    const IPackageDataTypeCheck* checker;
    bool required;
};

extern int atexit_atonexit(void (*cleanup)());
extern PackageParameter kProcedurePatrolParamTypes[];

typedef BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef> RefTypeCheck;
extern RefTypeCheck BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();

typedef BGSPackageDataTypeCheck<BGSPackageDataFloat, BGSPackageDataFloat> FloatTypeCheck;
extern FloatTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();

typedef BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BoolTypeCheck;
extern BoolTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern unsigned BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();

void init_kProcedurePatrolParamTypes()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef |= 1;
        new (&BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance) RefTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedurePatrolParamTypes[0].checker = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedurePatrolParamTypes[0].required = true;

    kProcedurePatrolParamTypes[1].name = "PointRadius";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat) FloatTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedurePatrolParamTypes[1].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedurePatrolParamTypes[1].required = true;

    kProcedurePatrolParamTypes[2].name = "Repeatable";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedurePatrolParamTypes[2].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedurePatrolParamTypes[2].required = true;

    kProcedurePatrolParamTypes[3].name = "StartAtNearestPoint";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedurePatrolParamTypes[3].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedurePatrolParamTypes[3].required = false;

    kProcedurePatrolParamTypes[4].name = "RideHorseIfPossible";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedurePatrolParamTypes[4].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedurePatrolParamTypes[4].required = false;

    kProcedurePatrolParamTypes[5].name = "StaticPathing";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataBool) BoolTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedurePatrolParamTypes[5].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedurePatrolParamTypes[5].required = false;

    kProcedurePatrolParamTypes[6].name = "DefaultWaitTime";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat) FloatTypeCheck;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedurePatrolParamTypes[6].checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedurePatrolParamTypes[6].required = false;
}
}   // namespace ns_init_kProcedurePatrolParamTypes

// @f4 0x142a5e400  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedurePatrol {
extern float fBS2HkScaleSC_BGSProcedurePatrol;
extern float vBS2HkScaleSC_BGSProcedurePatrol;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedurePatrol;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedurePatrol;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedurePatrol()
{
	vBS2HkScaleSC_BGSProcedurePatrol = fBS2HkScaleSC_BGSProcedurePatrol;
	vBS2HkScaleSC_m128_f32_1_BGSProcedurePatrol = fBS2HkScaleSC_BGSProcedurePatrol;
	vBS2HkScaleSC_m128_f32_2_BGSProcedurePatrol = fBS2HkScaleSC_BGSProcedurePatrol;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedurePatrol

// @f4 0x142a5e430  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BGSProcedurePatrol;
extern float vHk2BSScaleSC_BGSProcedurePatrol;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedurePatrol;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedurePatrol;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedurePatrol()
{
	vHk2BSScaleSC_BGSProcedurePatrol = fHk2BSScaleSC_BGSProcedurePatrol;
	vHk2BSScaleSC_m128_f32_1_BGSProcedurePatrol = fHk2BSScaleSC_BGSProcedurePatrol;
	vHk2BSScaleSC_m128_f32_2_BGSProcedurePatrol = fHk2BSScaleSC_BGSProcedurePatrol;
}

// @f4 0x142bbb1a0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePatrol {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePatrol()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePatrol

// @f4 0x142bbb200
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePatrol {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePatrol()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePatrol

// @f4 0x142bbb210
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedurePatrol {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedurePatrol()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedurePatrol

// @f4 0x142bbb220
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePatrol()
{
}

// @f4 0x142bbb230
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePatrol {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePatrol()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePatrol

// @f4 0x142bbb240
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedurePatrol {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedurePatrol()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedurePatrol

// @f4 0x142bbb250
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePatrol {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePatrol()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePatrol

// @f4 0x142bbb260
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedurePatrol() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }

// @f4 0x142bbb270
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes_BGSProcedurePatrol {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedurePatrolParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes_BGSProcedurePatrol() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedurePatrolParamTypes_BGSProcedurePatrol

// @f4 0x142bbb280
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedurePatrol {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSitParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedurePatrol() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedurePatrol

// @f4 0x142bbb290
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedurePatrol {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureSleepParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedurePatrol() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedurePatrol

// @f4 0x142bbb2a0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureUseIdleMarkerParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes_BGSProcedurePatrol() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureUseIdleMarkerParamTypes); }

// @f4 0x142bbb2b0
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedurePatrol {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationRefRadius,BGSAIWorldLocation>::TypeName'

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedurePatrol() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedurePatrol

// @f4 0x142bbb2c0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePatrol {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePatrol() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePatrol

// @f4 0x142bbb2d0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSProcedurePatrol {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedurePatrolExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedurePatrolExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSProcedurePatrol() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedurePatrolExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedurePatrolExecState_BGSProcedurePatrol

// @f4 0x142bbb2e0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedurePatrol() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureSitSleepExecState); }

// @f4 0x142bbb2f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePatrol {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePatrol() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePatrol

// @f4 0x142bbb300
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol

// @f4 0x142bbb310
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePatrol {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePatrol() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePatrol

// @f4 0x142bbb320
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }

// @f4 0x142bbb330
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePatrol {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePatrol() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePatrol

// @f4 0x142bbb340
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePatrol {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePatrol() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePatrol

// @f4 0x142bbb350
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePatrol {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePatrol() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePatrol

// @f4 0x142bbb360
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePatrol() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }

// @f4 0x142bbb370
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePatrol {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePatrol() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePatrol

// @f4 0x142bbb380
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedurePatrol {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureUseIdleMarkerExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedurePatrol() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureUseIdleMarkerExecState_BGSProcedurePatrol

// @f4 0x142bbb390
namespace ns_atexit_BGSProcedurePatrol_InitSDM_autoRegBGSProcedurePatrol {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'BGSProcedurePatrol::InitSDM::autoRegBGSProcedurePatrol'

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedurePatrol;

void atexit_BGSProcedurePatrol_InitSDM_autoRegBGSProcedurePatrol()
{
    autoRegBGSProcedurePatrol = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedurePatrol_InitSDM_autoRegBGSProcedurePatrol
