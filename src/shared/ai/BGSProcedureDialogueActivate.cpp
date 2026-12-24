// Functions of shared/ai/BGSProcedureDialogueActivate in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <new>
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include "BSTArray.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406c9460
namespace ns_lambda_3763db3e_ctor_BGSProcedureDialogueActivate {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_BGSProcedureDialogueActivate(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_BGSProcedureDialogueActivate

// @f4 0x1406c9480
namespace ns_lambda_3763db3e_operator_call_BGSProcedureDialogueActivate {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_BGSProcedureDialogueActivate(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_BGSProcedureDialogueActivate(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_BGSProcedureDialogueActivate

// @f4 0x1406c94c0
namespace ns_lambda_3917b636_ctor_BGSProcedureDialogueActivate {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_BGSProcedureDialogueActivate(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_BGSProcedureDialogueActivate

// @f4 0x1406c94d0
namespace ns_lambda_3917b636_operator_call_BGSProcedureDialogueActivate {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_BGSProcedureDialogueActivate(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSProcedureDialogueActivate

// @f4 0x1406c9520
namespace ns_lambda_4b841932_operator_call_BGSProcedureDialogueActivate {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_4b841932_operator_call_BGSProcedureDialogueActivate(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSProcedureDialogueActivate

// @f4 0x1406c9570
namespace ns_BGSProcedureDialogueActivate_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureDialogueActivate@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogueActivate {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 3 for this class.
uint32_t BGSProcedureDialogueActivate::GetNumParamsExpected()
{
    return 3;
}
}   // namespace ns_BGSProcedureDialogueActivate_GetNumParamsExpected

// @f4 0x1406c9580
namespace ns_BGSProcedureDialogueActivate_InitExecState {
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned id) : previous(etMemContextS_2) {
    etMemContextS_2 = id;
  }
  ~MemoryContext() throw() { etMemContextS_2 = previous; }
};

class BSHandleRefObject : public NiRefObject {
public:
  void DecRefCount() throw() {
    unsigned refs =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(refs & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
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
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  IsValid(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle) {
    const unsigned int iIndex = aHandle.iBits & 0x1fffff;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    bool bValid = false;
    if ((rEntry.iHandleEntryBits & 0x4000000) &&
        (rEntry.iHandleEntryBits & 0x3e00000) == (aHandle.iBits & 0x3e00000))
      bValid = (rEntry.spPointer.m_pObject->m_uiRefCount >> 11) == iIndex;
    return bValid;
  }
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefrHandles;

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class AIProcess;
class Actor : public TESObjectREFR {
public:
  char refAndActorState[0x300 - 0x30];
  AIProcess *pCurrentProcess;
  ActorHandle GetActorHandle() throw();
};
class TESPackage;
class BGSPackageDataList;
struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor &actor, TESPackage *package)
      : actor(&actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &) throw();
};
class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};

class IAIWorldLocation {
public:
  struct Methods {
    void *slots[19];
    bool (*IsValid)(const IAIWorldLocation *);
  } *methods;
  bool IsValid() const throw() { return methods->IsValid(this); }
};

class BGSAIWorldLocationRefRadius : public IAIWorldLocation {
public:
  static BGSAIWorldLocationRefRadius *
  Allocate(const NiPointer<TESObjectREFR> &aspRef, float afRadius) throw();
};

class BGSAIWorldLocationFactory {
public:
  static void DestroySafe(const IAIWorldLocation *) throw();
};
class BGSProcedureDialogueActivateExecState {
public:
  virtual ~BGSProcedureDialogueActivateExecState();
  const IAIWorldLocation *pWaitLocation;
  const IAIWorldLocation *pTargetTriggerLocation;
  void *spPathRequest;
  ActorHandle hActorToSpeakTo;
  float fEventWaitTimer;
  unsigned __int64 TopicSelection;
  void *pDialogueExecState;
  bool bHeadTrackTarget;
  ActorHandle GetActorToSpeakTo() const { return hActorToSpeakTo; }
};
struct PackageContext {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *data;
};
class BGSProcessContext {
public:
  PackageContext *package;
  BGSProcedureDialogueActivateExecState *state;
  BGSPackageDataList &Data() const { return *package->data; }
};
class IPackageDataAIWorldLocationHandle;
class BGSProcedureBase {
public:
  struct ParameterArray {
    void *entries;
    unsigned capacity;
    unsigned size;
    bool bPointerMode;
    IPackageData *GetParam(unsigned, BGSPackageDataList &) const throw();
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
  IPackageDataAIWorldLocationHandle *
  AllocateLocation(BGSProcessContext &, unsigned,
                   const IAIWorldLocation *&) const throw();
  bool GetBool(const BGSProcessContext &context, unsigned index) const {
    IPackageData *pParam = Parameters.GetParam(index, context.Data());
    return pParam ? pParam->Boolean() : true;
  }
};

class BGSProcedureDialogueActivate : public BGSProcedureBase {
public:
  virtual void InitExecState(BGSProcessContext &arContext) const throw();
};
// src: PC_PDB_2019 0x1406c9580
void BGSProcedureDialogueActivate::InitExecState(
    BGSProcessContext &arContext) const throw() {
  Actor *actor = arContext.package->actor;
  if (!actor->pCurrentProcess)
    return;
  BGSProcedureDialogueActivateExecState *state = arContext.state;
  if (BSPointerHandleManagerInterface<Actor, HandleManager>::IsValid(
          state->GetActorToSpeakTo()))
    return;
  TargetData *target =
      static_cast<TargetData *>(Parameters.GetParam(0, arContext.Data()));
  TargetContext targContext(*actor, arContext.package->package);
  ObjectHandle htarget =
      target ? ObjectHandle(target->GetTarget(targContext)) : ObjectHandle();
  NiPointer<TESObjectREFR> sptarget;
  RefrHandles::GetSmartPointer(htarget, sptarget);
  if (sptarget) {
    Actor *targetActor = sptarget.m_pObject->cFormType == 0x41
                             ? static_cast<Actor *>(sptarget.m_pObject)
                             : 0;
    if (targetActor)
      state->hActorToSpeakTo = targetActor->GetActorHandle();
    if (!state->pWaitLocation || !state->pWaitLocation->IsValid()) {
      AllocateLocation(arContext, 1, state->pWaitLocation);
      if (!state->pWaitLocation || !state->pWaitLocation->IsValid()) {
        MemoryContext context(0x70);
        BGSAIWorldLocationFactory::DestroySafe(state->pWaitLocation);
        state->pWaitLocation =
            BGSAIWorldLocationRefRadius::Allocate(sptarget, 128.0f);
      }
    }
    state->bHeadTrackTarget = GetBool(arContext, 2);
  }
}
}   // namespace ns_BGSProcedureDialogueActivate_InitExecState

// @f4 0x1406c97c0
namespace ns_BGSProcedureDialogueActivate_InitActorLocation {
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialLocation(void* self, void* ptr);

struct VTable {
    uint64_t unk_field_1[9];
    void* (__fastcall* func48)(void* self);
};

struct Obj {
    VTable* vtable;
};

struct Inner {
    uint64_t unk_field_2;
    void* ptr;
};

struct Arg {
    uint64_t unk_field_3;
    Inner* inner;
};

extern "C" void BGSProcedureDialogueActivate_InitActorLocation(Obj* self, Arg* arg, void* out)
{
    Inner* inner = arg->inner;
    if (inner->ptr == nullptr) {
        self->vtable->func48(self);
    }
    void* ptr = inner->ptr;
    if (ptr != nullptr) {
        BGSVisitProceduresInitActorLocation_SetInitialLocation(out, ptr);
    }
}
}   // namespace ns_BGSProcedureDialogueActivate_InitActorLocation

// @f4 0x1406c99d0
namespace ns_BGSProcedureDialogueActivate_InitSDM {
class BGSProcedureDialogueActivate; // src: RTTI
class IProcedure;                   // src: RTTI

class BSFixedString // src: RTTI
{
public:
    uint64_t data;

    void Assign( const char* text );
};

template <class Derived, class Base>
struct BSTDerivedCreator {}; // src: RTTI

struct ProcedureFactoryTable; // src: reasoned

extern "C" BSFixedString* BSFixedString_ctor_char( BSFixedString* outStr, const char* text );
extern "C" void           BSFixedString_operator_assign_BSFixedString_2( BSFixedString* dst, const BSFixedString* src );
extern "C" void           BSFixedString_dtor( BSFixedString* str );
extern "C" void           BSCRC32_GenerateCRC_u_int_u_int64_u_int( uint32_t* outHash, uint64_t key, uint32_t seed );
extern "C" bool           BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack(
    ProcedureFactoryTable* table,
    void*                  entries,
    uint32_t               hash,
    const BSFixedString*   key,
    void* const*           value,
    bool*                  existingOut );
extern "C" void BSTScatterTableBase_Rehash_BGSProcedureHeadtrack( ProcedureFactoryTable* table );
extern "C" int  atexit_atonexit( void ( *func )() );

inline void BSFixedString::Assign( const char* text )
{
    BSFixedString temp;
    BSFixedString_operator_assign_BSFixedString_2( this, BSFixedString_ctor_char( &temp, text ) );
    BSFixedString_dtor( &temp );
}

struct ProcedureFactoryTable // src: reasoned
{
    uint8_t headerBytes[0x1818];
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256>     ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure> ProcedureDialogueActivateCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_11;
extern "C" uint64_t      autoRegBGSProcedureDialogueActivate;
extern "C" uint32_t      S14_BGSProcedureDialogueActivate;
extern "C" void          atexit_BGSProcedureDialogueActivate_InitSDM_autoRegBGSProcedureDialogueActivate();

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

void RegisterProcedureDialogueActivateFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_11.Assign( "DialogueActivate" );

    if ( ( S14_BGSProcedureDialogueActivate & 1 ) == 0 )
    {
        S14_BGSProcedureDialogueActivate |= 1;
        void* self = new ( &autoRegBGSProcedureDialogueActivate )
            AutoRegisterFactory<ProcedureDialogueActivateCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int( &crc, BGSProcedureTyped_ProcedureTypeName_11.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_11, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_BGSProcedureHeadtrack( table );
        }
        new ( &autoRegBGSProcedureDialogueActivate )
            AutoRegisterCreator<BGSProcedureDialogueActivate, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureDialogueActivate_InitSDM_autoRegBGSProcedureDialogueActivate );
    }
}
}   // namespace ns_BGSProcedureDialogueActivate_InitSDM

// @f4 0x1406c9b00
namespace ns_BGSProcedureDialogueActivateExecState_ctor {
extern uint8_t BGSProcedureDialogueActivateExecState_vftable[];
void BGSTopicSubtypeUnion_ctor(uint64_t);

uint64_t * BGSProcedureDialogueActivateExecState_ctor(uint64_t *argument1)

{
  *argument1 = (uint64_t)BGSProcedureDialogueActivateExecState_vftable;
  argument1[1] = 0;
  argument1[2] = 0;
  argument1[3] = 0;
  *(uint32_t *)(argument1 + 4) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x24) = 0xbf800000;
  BGSTopicSubtypeUnion_ctor((uint64_t)(argument1 + 5));
  argument1[6] = 0;
  *(uint16_t *)(argument1 + 7) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x3a) = 0;
  return argument1;
}
}   // namespace ns_BGSProcedureDialogueActivateExecState_ctor

// @f4 0x1406c9c60
namespace ns_BGSProcedureDialogueActivateExecState_dtor {
uint64_t BGSProcedureDialogueActivateExecState_RecycleChildren();
uint64_t BGSTopicSubtypeUnion_dtor(uint64_t);
class DispatchInterface_38 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char BGSProcedureDialogueActivateExecState_vftable[];
extern unsigned char IProcedureTreeExecState_vftable[];

uint64_t BGSProcedureDialogueActivateExecState_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BGSProcedureDialogueActivateExecState_vftable);
    BGSProcedureDialogueActivateExecState_RecycleChildren();
    BGSTopicSubtypeUnion_dtor(arg1 + 0x28);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value4 == 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
        return reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
    }
    const uint32_t atomicValue5 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value4 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue5 != 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
        return reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
    }
    reinterpret_cast<DispatchInterface_38*>(value4)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
    return reinterpret_cast<uintptr_t>(IProcedureTreeExecState_vftable);
}
}   // namespace ns_BGSProcedureDialogueActivateExecState_dtor

// @f4 0x1406c9e10
namespace ns_BGSProcedureDialogueActivateExecState_CleanUp {
// src: RTTI .?AVBGSProcedureDialogueActivateExecState@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureDialogueActivateExecState {
public:
    virtual void CleanUp();  // vtable slot 1
};

// Does nothing in this class.
void BGSProcedureDialogueActivateExecState::CleanUp()
{
}
}   // namespace ns_BGSProcedureDialogueActivateExecState_CleanUp

// @f4 0x1406c9e20
namespace ns_BGSProcedureDialogueActivateExecState_Process {
extern "C" int Actor_GetProcessLevel(void* self);
extern "C" void BGSProcedureDialogueActivateExecState_ProcessLow(void* self, void* arg);
extern "C" void BGSProcedureDialogueActivateExecState_ProcessHigh(void* self, void* arg);

extern "C" void BGSProcedureDialogueActivateExecState_Process(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    int result = Actor_GetProcessLevel(obj);
    if (result < 0) {
        return;
    }
    if (result > 1) {
        if (result > 3) {
            return;
        }
        BGSProcedureDialogueActivateExecState_ProcessLow(self, arg);
        return;
    }
    BGSProcedureDialogueActivateExecState_ProcessHigh(self, arg);
}
}   // namespace ns_BGSProcedureDialogueActivateExecState_Process

// @f4 0x1406c9e80
namespace ns_BGSProcedureDialogueActivateExecState_SaveGame {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// src: RTTI (Actor)
class Actor : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSPointerHandle<Actor>)
struct ActorHandle
{
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(ActorHandle& handle, Actor*& actor);

// src: reasoned name (counted actor pointer returned by a handle lookup)
struct ActorPointer
{
    Actor* m_pointer;
};

// src: reasoned name (resolves an actor handle to a counted pointer)
inline ActorPointer LookupActor(const ActorHandle& h)
{
    ActorHandle handle = h;
    ActorPointer actor;
    actor.m_pointer = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(handle, actor.m_pointer);
    return actor;
}

// src: symbol map (BSFixedString)
class BSFixedString
{
public:
    const char* QString() const;

    const char* m_data;
};

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 8 bytes go through SaveDataEndian
    template <class T>
    void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 8) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                const T copy = value;
                const uint32_t size = m_size + sizeof(T);
                if (size > m_capacity)
                    ExpandBuffer(size);
                *(T*)(m_buffer + m_size) = copy;
                m_size = size;
            }
        }
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t pad18[0x30 - 0x18];
};

class CustomActorPackageData;

// src: RTTI (BSPathingRequest)
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    volatile long m_refCount;   // 08
};

// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer(const BSTSmartPointer& other) : m_pointer(other.m_pointer)
    {
        if (m_pointer)
            _InterlockedIncrement(&m_pointer->m_refCount);
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamWrite)
class BSPathingStreamWrite
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamSaveGame); constructor and destructor are out of line
struct PathingStreamSaveGame
{
    void PathingStreamSaveGame_ctor(BGSSaveGameBuffer* buffer);                // constructor
    void PathingStreamSaveGame_dtor();                                         // destructor

    BSPathingStreamWrite& Stream() { return *reinterpret_cast<BSPathingStreamWrite*>(this); }

    void* m_vtable;                 // 00
    BGSSaveGameBuffer* m_buffer;    // 08
};

// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0a();
    virtual void vf0b();
    virtual void vf0c();
    virtual void vf0d();
    virtual void vf0e();
    virtual void vf0f();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: PC_PDB_2019 (BGSTopicSubtypeUnion)
class BGSTopicSubtypeUnion
{
public:
    void SaveGame(BGSSaveFormBuffer* buffer);

    uint8_t pad00[0x8];
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

class BGSProcedureDialogueExecState : public IProcedureTreeExecState
{
};

// src: PC_PDB_2019 (BGSProcedureDialogueActivateExecState)
class BGSProcedureDialogueActivateExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pWaitLocation;                  // 08
    const IAIWorldLocation* pTargetTriggerLocation;         // 10
    BSTSmartPointer<BSPathingRequest> spPathRequest;        // 18
    ActorHandle hActorToSpeakTo;                            // 20
    float fEventWaitTimer;                                  // 24
    BGSTopicSubtypeUnion TopicSelection;                    // 28
    BGSProcedureDialogueExecState* pDialogueExecState;      // 30
    bool bHeadTrackTarget;                                  // 38
    bool bSceneRequested;                                   // 39
    bool bScenePlaying;                                     // 3a
};

// src: PC_PDB_2019 0x1406c9e80
void BGSProcedureDialogueActivateExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    bool bhasWaitLocation = pWaitLocation != 0;
    bool bhasTargetTriggerLocation = pTargetTriggerLocation != 0;
    bool bhasDialogueExecState = pDialogueExecState != 0;
    apSaveGameBuffer->Write(bhasWaitLocation);
    if (bhasWaitLocation) {
        apSaveGameBuffer->SaveString(pWaitLocation->GetSaveTypeName().QString(), 0);
        pWaitLocation->SaveGame(apSaveGameBuffer);
    }
    apSaveGameBuffer->Write(bhasTargetTriggerLocation);
    if (bhasTargetTriggerLocation) {
        apSaveGameBuffer->SaveString(pTargetTriggerLocation->GetSaveTypeName().QString(), 0);
        pTargetTriggerLocation->SaveGame(apSaveGameBuffer);
    }
    ActorPointer actor = LookupActor(hActorToSpeakTo);
    apSaveGameBuffer->SaveFormID(actor.m_pointer, 0);
    if (actor.m_pointer)
        actor.m_pointer->DecRefHandle();
    TopicSelection.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bhasDialogueExecState);
    if (bhasDialogueExecState)
        pDialogueExecState->SaveGame(apSaveGameBuffer, apCustomData);
    apSaveGameBuffer->Write(bHeadTrackTarget);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().WriteRequest(sprequest);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_BGSProcedureDialogueActivateExecState_SaveGame

// @f4 0x1406ca410
namespace ns_BGSProcedureDialogueActivateExecState_InitLoadGame {
struct BGSProcedureDialogueActivateExecState_InitLoadGame_Sub {
    void* vtable;
};

struct BGSProcedureDialogueActivateExecState_InitLoadGame_Obj {
    uint64_t unk00;
    BGSProcedureDialogueActivateExecState_InitLoadGame_Sub* unk08;
    BGSProcedureDialogueActivateExecState_InitLoadGame_Sub* unk10;
};

extern "C" void BGSProcedureDialogueActivateExecState_InitLoadGame(BGSProcedureDialogueActivateExecState_InitLoadGame_Obj* self, void* arg)
{
    BGSProcedureDialogueActivateExecState_InitLoadGame_Sub* a = self->unk08;
    if (a != nullptr) {
        void** vt = *reinterpret_cast<void***>(a);
        reinterpret_cast<void(*)(BGSProcedureDialogueActivateExecState_InitLoadGame_Sub*)>(vt[0x1A])(a);
    }
    BGSProcedureDialogueActivateExecState_InitLoadGame_Sub* b = self->unk10;
    if (b != nullptr) {
        void** vt = *reinterpret_cast<void***>(b);
        reinterpret_cast<void(*)(BGSProcedureDialogueActivateExecState_InitLoadGame_Sub*, void*)>(vt[0x1A])(b, arg);
    }
}
}   // namespace ns_BGSProcedureDialogueActivateExecState_InitLoadGame

// @f4 0x1406caf10
namespace ns_lambda_4fc2d153_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_4fc2d153_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_4fc2d153_operator_call

// @f4 0x1406caf40
namespace ns_lambda_6583f6ab_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_6583f6ab_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_6583f6ab_operator_call

// @f4 0x1406caf60
namespace ns_UnitTestBGSProcedureDialogueActivate {
struct BSFixedString {
    const char* data;
};

struct _Obj_1406caf60 {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct _Val_1406caf60 {
    void** vtbl;
    _Obj_1406caf60* GetObj() {
        typedef _Obj_1406caf60* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct _Entry_1406caf60 {
    const char* key;
    _Val_1406caf60* val;
    _Entry_1406caf60* next;
};

extern "C" {
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_11;
    void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, const char* key, uint32_t seed);
}

struct _Table_1406caf60 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t sentinelIdx;
    _Entry_1406caf60* sentinel;
    uint8_t unk20[0x1820 - 0x20];
    _Entry_1406caf60* entries;

    _Entry_1406caf60* Find(uint32_t h, const BSFixedString& key) {
        _Entry_1406caf60* res = 0;
        if (entries) {
            _Entry_1406caf60* cur = &entries[h & (capacity - 1)];
            if (cur && cur->next) {
                do {
                    if (cur->key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->next;
                } while (cur && cur != sentinel);
            }
        }
        return res;
    }
};

extern "C" _Table_1406caf60* BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry() {
    _Table_1406caf60* tbl = BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_11;
    uint32_t h;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, k.data, 0);
    _Entry_1406caf60* found = tbl->Find(h, k);
    if (found && found->val) {
        _Obj_1406caf60* obj = found->val->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace ns_UnitTestBGSProcedureDialogueActivate

// @f4 0x1406cb020
namespace ns_lambda_91fb3ca8_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_91fb3ca8_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(&BSTSingletonSDMBase_pinstanceS->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_91fb3ca8_operator_call

// @f4 0x1406cb0a0
namespace ns_lambda_2d5e5648_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2d5e5648_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(&BSTSingletonSDMBase_pinstanceS_2->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_2d5e5648_operator_call

// @f4 0x1406cb150
namespace ns_lambda_40ae85dd_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(DispatchSink* sink, Record* record);

bool lambda_40ae85dd_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_40ae85dd_operator_call

// @f4 0x1406cb1a0
namespace ns_lambda_40ae85dd_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_40ae85dd_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_40ae85dd_helper_func_cdecl

// @f4 0x1406cb220
namespace ns_lambda_51631390_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_51631390_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_51631390_operator_call

// @f4 0x1406cb240
namespace ns_lambda_51631390_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_51631390_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_51631390_helper_func_cdecl

// @f4 0x1406cb290
namespace ns_lambda_0464432c_operator_call {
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
int lambda_0464432c_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_0464432c_operator_call

// @f4 0x1406cb2d0
namespace ns_lambda_59cf8b06_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int lambda_59cf8b06_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_lambda_59cf8b06_operator_call

// @f4 0x1406cb310
namespace ns_lambda_f2c7aff5_operator_call {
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
int lambda_f2c7aff5_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_lambda_f2c7aff5_operator_call

// @f4 0x1406cb360
namespace ns_AutoRegisterCreator_ctor_BGSProcedureDialogueActivate {
class BGSProcedureDialogueActivate;
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class IProcedure;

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
    bool BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack()->creators.BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureDialogueActivate

// @f4 0x1406cb3b0
namespace ns_AutoRegisterFactory_ctor_BGSProcedureDialogueActivate {
extern const unsigned char AutoRegisterFactory_vftable_76[];

struct AutoRegisterFactory // src: PDB 1.10.155
{
    const void* vftable; // src: PDB 1.10.155
};

struct BSTFactoryManager // src: PDB 1.10.155
{
    char padding[8];
    void* factories; // src: PDB 1.10.155 (scatter table)
};

extern BSTFactoryManager* BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack(); // src: PDB 1.10.155 (QInstance)
extern void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(void* aTable, const void* aIdentifier, const void** aCreator); // src: PDB 1.10.155 (SetAtImpl)

// AutoRegisterFactory<BSTDerivedCreator<BGSProcedureDialogueActivate,IProcedure>,...>::AutoRegisterFactory  // src: PDB 1.10.155
AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureDialogueActivate(AutoRegisterFactory* aThis, const void* aIdentifier)
{
    aThis->vftable = AutoRegisterFactory_vftable_76;
    const void* registered = aThis;
    BSTFactoryManager* manager = BSTSingletonImplicit_QInstance_BGSProcedureHeadtrack();
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IProcedure(&manager->factories, aIdentifier, &registered);
    return aThis;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureDialogueActivate

// @f4 0x1406cb410
namespace ns_BGSProcedureTyped_ctor_BGSProcedureDialogueActivate {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureDialogueActivateParamTypes[];  // src: RTTI (the template argument)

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
struct ParamList {
    ParamList() { flag = false; }

    ParamArray array;  // 00
    bool                 flag;   // 18
};

// The base of every AI procedure.  src: RTTI
class BGSProcedureBase {
public:
    BGSProcedureBase() : unk28(0), unk30(0) {}
    virtual ~BGSProcedureBase();

    ParamList  params;  // 08
    uint32_t             unk28;   // 28
    uint64_t             unk30;   // 30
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

template BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_ctor_BGSProcedureDialogueActivate

// @f4 0x1406cb4a0
namespace ns_BGSProcedureDialogueActivate_ctor {
struct ProcedureCondition;
struct ConditionArrayStorage
{
    ProcedureCondition* entries;
    uint32_t capacity;
    uint32_t count;
};

ConditionArrayStorage* BSTArrayHeapAllocator_ctor(ConditionArrayStorage* storage);
uint32_t* BSTArrayBase_ctor(uint32_t* count);

struct ConditionArray
{
    ConditionArrayStorage storage;
    uint32_t count;
};

struct ProcedureConditions
{
    ConditionArray array;
    bool active;

    ProcedureConditions()
    {
        BSTArrayHeapAllocator_ctor(&array.storage);
        BSTArrayBase_ctor(&array.count);
        active = false;
    }
};

class BGSProcedureBase
{
public:
    BGSProcedureBase() : procedureFlags(0), parent(0) {}

    virtual void Execute();

    ProcedureConditions conditions;
    uint32_t procedureFlags;
    BGSProcedureBase* parent;
};

class BGSProcedureDialogueActivate : public BGSProcedureBase
{
public:
    BGSProcedureDialogueActivate() {}
    BGSProcedureDialogueActivate* BGSProcedureDialogueActivate_ctor();
};

BGSProcedureDialogueActivate* BGSProcedureDialogueActivate::BGSProcedureDialogueActivate_ctor()
{
    this->BGSProcedureDialogueActivate::BGSProcedureDialogueActivate();
    return this;
}
}   // namespace ns_BGSProcedureDialogueActivate_ctor

// @f4 0x1406cb560
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureDialogueActivate {
class IProcedure;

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
//   AutoRegisterCreator<BGSProcedureDialogueActivate, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureDialogueActivate_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureDialogueActivate

// @f4 0x1406cb5b0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureDialogueActivate {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureDialogueActivate(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureDialogueActivate

// @f4 0x1406cb600
namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSProcedureDialogueActivate {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IPackageDataTypeCheck_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSProcedureDialogueActivate(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IPackageDataTypeCheck_vftable;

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
}   // namespace ns_BGSPackageDataTypeCheck_scalar_deleting_dtor_BGSProcedureDialogueActivate

// @f4 0x1406cb650
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_BGSProcedureDialogueActivate {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_BGSProcedureDialogueActivate(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_BGSProcedureDialogueActivate

// @f4 0x1406cb6b0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureDialogueActivate {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureDialogueActivate(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureDialogueActivate

// @f4 0x1406cb700
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSProcedureDialogueActivate {
class IProcedure;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template <class Product>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}

    IBSTCreator* BSTDerivedCreator_scalar_deleting_dtor_BGSProcedureDialogueActivate(uint32_t deletionFlags)
    {
        this->IBSTCreator::~IBSTCreator();
        if (deletionFlags & 1)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
        }
        return this;
    }
};

template class IBSTCreator<IProcedure>;
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_BGSProcedureDialogueActivate

// @f4 0x1406cb750
namespace ns_BGSProcedureDialogueActivate_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureDialogueActivate, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureDialogueActivate
{
public:
	virtual ~BGSProcedureDialogueActivate() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureDialogueActivate_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureDialogueActivate::BGSProcedureDialogueActivate_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureDialogueActivate::~BGSProcedureDialogueActivate();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureDialogueActivate_scalar_deleting_dtor

// @f4 0x1406cb7b0
namespace ns_BGSProcedureDialogueActivateExecState_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    Object2* m18; // +0x18
    uint8_t pad20[0x8];
    unsigned char m28; // +0x28
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IProcedureTreeExecState_vftable[];
extern unsigned char BGSProcedureDialogueActivateExecState_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* BGSTopicSubtypeUnion_dtor(void*);
void* BGSProcedureDialogueActivateExecState_RecycleChildren(Object*, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureDialogueActivateExecState_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BGSProcedureDialogueActivateExecState_vftable;
    BGSProcedureDialogueActivateExecState_RecycleChildren(apArg1, apArg2);
    BGSTopicSubtypeUnion_dtor(&apArg1->m28);
    if (apArg1->m18 != 0)
    {
        Object2* value3 = apArg1->m18;
        if (_InterlockedDecrement((long*)&apArg1->m18->m8) == 0)
        {
            value3->vf0(1);
        }
    }
    apArg1->m0 = IProcedureTreeExecState_vftable;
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
}   // namespace ns_BGSProcedureDialogueActivateExecState_scalar_deleting_dtor

// @f4 0x1406cb8e0
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSProcedureDialogueActivate_IProcedure_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_BGSProcedureDialogueActivate_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureDialogueActivate_IProcedure_Destroy
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x1406cb900
namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSProcedureDialogueActivate {
// src: reasoned name

extern unsigned char kPackageDataLocationTypeName_2[];

void* BGSPackageDataTypeCheck_GetDefaultTypeName_BGSProcedureDialogueActivate()
{
    return kPackageDataLocationTypeName_2;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetDefaultTypeName_BGSProcedureDialogueActivate

// @f4 0x1406cb910
namespace ns_BGSProcedureDialogueActivateExecState_GetDialogueTopicSelection {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void* BGSProcedureDialogueActivateExecState_GetDialogueTopicSelection(UnkObject* self) {
    return &self->unk28;
}
}   // namespace ns_BGSProcedureDialogueActivateExecState_GetDialogueTopicSelection

// @f4 0x1406cb920
namespace ns_TESPackage_GetDialogueWait {
struct Record
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned int flags;
};
unsigned char TESPackage_GetDialogueWait(const Record* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace ns_TESPackage_GetDialogueWait

// @f4 0x1406cb930
namespace ns_BGSProcedureTyped_GetParamRequired_BGSProcedureDialogueActivate {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureDialogueActivateParamTypes_2[];

uint8_t BGSProcedureTyped_GetParamRequired_BGSProcedureDialogueActivate(const void*, uint32_t index)
{
    return kProcedureDialogueActivateParamTypes_2[index].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_BGSProcedureDialogueActivate

// @f4 0x1406cb950
namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSProcedureDialogueActivate {
extern int IAIWorldLocationHandle_QTypeS_local_static_guard;
extern unsigned char IAIWorldLocationHandle_QTypeS_str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_IAIWorldLocationHandle_QTypeS_str();

void* BGSPackageDataTypeCheck_GetTypeName_BGSProcedureDialogueActivate()
{
    if ((IAIWorldLocationHandle_QTypeS_local_static_guard & 1) == 0)
    {
        IAIWorldLocationHandle_QTypeS_local_static_guard = IAIWorldLocationHandle_QTypeS_local_static_guard | 1;
        BSFixedString_ctor_char(IAIWorldLocationHandle_QTypeS_str, "Location");
        atexit_atonexit(atexit_IAIWorldLocationHandle_QTypeS_str);
    }
    return IAIWorldLocationHandle_QTypeS_str;
}
}   // namespace ns_BGSPackageDataTypeCheck_GetTypeName_BGSProcedureDialogueActivate

// @f4 0x1406cb9b0
namespace ns_BGSProcedureTyped_QExpectedParamName_BGSProcedureDialogueActivate {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureDialogueActivateParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_BGSProcedureDialogueActivate(const void*, uint32_t index)
{
    return kProcedureDialogueActivateParamTypes_2[index].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_BGSProcedureDialogueActivate

// @f4 0x1406cb9d0
namespace ns_BGSProcedureTyped_QExpectedParamType_BGSProcedureDialogueActivate {
extern "C" {
    extern void* kProcedureDialogueActivateParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_BGSProcedureDialogueActivate(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureDialogueActivateParamTypes_0_pTypeCheck[index];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_BGSProcedureDialogueActivate

// @f4 0x1406cb9f0
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_BGSProcedureDialogueActivate {
// BGSProcedureTyped_QExpectedParamTypeName_BGSProcedureDialogueActivate: calls virtual function 1 of the object in entry a_index of the table kProcedureDialogueActivateParamTypes_0_pTypeCheck.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Entry {
    Inner* object;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

extern Entry kProcedureDialogueActivateParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_BGSProcedureDialogueActivate(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_BGSProcedureDialogueActivate(uint32_t a_index)
{
    kProcedureDialogueActivateParamTypes_0_pTypeCheck[a_index].object->Unk01();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_BGSProcedureDialogueActivate

// @f4 0x1406cba10
namespace ns_BSTSingletonSDM_QInstance_BGSProcedureDialogueActivate {
extern void* BSTSingletonSDMBase_pinstanceS_92;

void* BSTSingletonSDM_QInstance_BGSProcedureDialogueActivate()
{
    return BSTSingletonSDMBase_pinstanceS_92;
}
}   // namespace ns_BSTSingletonSDM_QInstance_BGSProcedureDialogueActivate

// @f4 0x1406cba20
namespace ns_BSTSingletonSDMBase_QInstance_BGSProcedureDialogueActivate {
extern void* BSTSingletonSDMBase_pinstanceS_92;

void* BSTSingletonSDMBase_QInstance_BGSProcedureDialogueActivate()
{
    return BSTSingletonSDMBase_pinstanceS_92;
}
}   // namespace ns_BSTSingletonSDMBase_QInstance_BGSProcedureDialogueActivate

// @f4 0x1406cba30
namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSProcedureDialogueActivate {
extern "C" void* BGSPackageDataTypeCheck_vftable_2;
extern "C" void* atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureDialogueActivate;
extern "C" uint32_t BGSPackageDataTypeCheck_local_static_guard_8;
extern "C" void* BGSPackageDataTypeCheck_Instance_7;
extern "C" void atexit_atonexit(void* self);

extern "C" void* BGSPackageDataTypeCheck_QInstanceS_BGSProcedureDialogueActivate()
{
    uint32_t flags = BGSPackageDataTypeCheck_local_static_guard_8;
    if ((flags & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_8 = flags | 1;
        BGSPackageDataTypeCheck_Instance_7 = &BGSPackageDataTypeCheck_vftable_2;
        atexit_atonexit(&atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureDialogueActivate);
    }
    return &BGSPackageDataTypeCheck_Instance_7;
}
}   // namespace ns_BGSPackageDataTypeCheck_QInstanceS_BGSProcedureDialogueActivate

// @f4 0x1406cba70
namespace ns_BGSProcedureTyped_QType_BGSProcedureDialogueActivate {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_11;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureDialogueActivateParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureDialogueActivateParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_11;
}
}   // namespace ns_BGSProcedureTyped_QType_BGSProcedureDialogueActivate

// @f4 0x1406cba80
namespace ns_BGSTypedItem_QType_BGSProcedureDialogueActivate {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_15;

class BGSProcedureDialogueActivateExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureDialogueActivateExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_15;
}
}   // namespace ns_BGSTypedItem_QType_BGSProcedureDialogueActivate

// @f4 0x1406cba90
namespace ns_BGSProcedureTyped_QTypeS_BGSProcedureDialogueActivate {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_11[];

void* BGSProcedureTyped_QTypeS_BGSProcedureDialogueActivate()
{
    return BGSProcedureTyped_ProcedureTypeName_11;
}
}   // namespace ns_BGSProcedureTyped_QTypeS_BGSProcedureDialogueActivate

// @f4 0x1406cbaa0
namespace ns_IAIWorldLocationHandle_QTypeS {
extern int IAIWorldLocationHandle_QTypeS_local_static_guard;
extern unsigned char IAIWorldLocationHandle_QTypeS_str[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_IAIWorldLocationHandle_QTypeS_str();

void* IAIWorldLocationHandle_QTypeS()
{
    if ((IAIWorldLocationHandle_QTypeS_local_static_guard & 1) == 0)
    {
        IAIWorldLocationHandle_QTypeS_local_static_guard = IAIWorldLocationHandle_QTypeS_local_static_guard | 1;
        BSFixedString_ctor_char(IAIWorldLocationHandle_QTypeS_str, "Location");
        atexit_atonexit(atexit_IAIWorldLocationHandle_QTypeS_str);
    }
    return IAIWorldLocationHandle_QTypeS_str;
}
}   // namespace ns_IAIWorldLocationHandle_QTypeS

// @f4 0x142a58ba0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogueActivate {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogueActivate();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogueActivate() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogueActivate

// @f4 0x142a58bd0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureDialogueActivate {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureDialogueActivate(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureDialogueActivate

// @f4 0x142a58be0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate

// @f4 0x142a58bf0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_2

// @f4 0x142a58c00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_3

// @f4 0x142a58c10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_4 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_4;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_4(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_4);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_4

// @f4 0x142a58c20
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_11;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate() {
    BSFixedString_ctor_void(&BGSProcedureTyped_ProcedureTypeName_11);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate

// @f4 0x142a58c40
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_2 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_2();
extern uint64_t BGSProcedureTyped_ProcedureTypeName_10;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_2() {
    BSFixedString_ctor_void(&BGSProcedureTyped_ProcedureTypeName_10);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_2);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_2

// @f4 0x142a58c60
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_3 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_3();
extern uint64_t BGSProcedureTyped_ProcedureTypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_3() {
    BSFixedString_ctor_void(&BGSProcedureTyped_ProcedureTypeName);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_3);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_3

// @f4 0x142a58c80
namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate

// @f4 0x142a58ca0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_TypeName_15;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_15);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate

// @f4 0x142a58cc0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_2 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_2();
extern uint64_t BGSTypedItem_TypeName_14;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_2() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_14);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_2);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_2

// @f4 0x142a58ce0
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate

// @f4 0x142a58d00
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_3 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_3();
extern uint64_t BGSTypedItem_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_3() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_3);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_3

// @f4 0x142a58d20
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate

// @f4 0x142a58d40
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_4 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_4();
extern uint64_t BGSTypedItem_TypeName_6;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_4() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_6);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_4);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_4

// @f4 0x142a58d60
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate

// @f4 0x142a58d80
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_5 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_5();
extern uint64_t BGSTypedItem_TypeName_2;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_5() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_2);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_5);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_5

// @f4 0x142a58da0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_6 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_6();
extern uint64_t BGSTypedItem_TypeName_4;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_6() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_4);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_6);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_6

// @f4 0x142a58dc0
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_7 {
// One of a table of startup thunks: each builds its global helper object and
// then hands the associated table entry to the shared check routine.

extern uint32_t BGSTypedItem_TypeName_5;
extern uint32_t atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_7;

void BSFixedString_ctor_void(void* helper);
int atexit_atonexit(void* entry);

int init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_7() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_5);
    return atexit_atonexit(&atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_7);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_7

// @f4 0x142a58de0
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate();
extern uint64_t BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate() {
    BSFixedString_ctor_void(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate

// @f4 0x142a58e00
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_8 {
void BSFixedString_ctor_void(void* object);
void atexit_atonexit(void (*callback)());
void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_8();
extern uint64_t BGSTypedItem_TypeName_3;

// Runs the setup routine on the static object, then hands the completion
// callback to the registrar.
void init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_8() {
    BSFixedString_ctor_void(&BGSTypedItem_TypeName_3);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_8);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_8

// @f4 0x142a58e20
namespace ns_init_DEG_15_BGSProcedureDialogueActivate {
extern float DEG_1_BGSProcedureDialogueActivate;
extern float real_41700000;
extern float DEG_15_BGSProcedureDialogueActivate;

void init_DEG_15_BGSProcedureDialogueActivate()
{
	DEG_15_BGSProcedureDialogueActivate = real_41700000 * DEG_1_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_DEG_15_BGSProcedureDialogueActivate

// @f4 0x142a58e40
namespace ns_init_DEG_1_BGSProcedureDialogueActivate {
extern float DEG_TO_RAD_BGSProcedureDialogueActivate;
extern float DEG_1_BGSProcedureDialogueActivate;

void init_DEG_1_BGSProcedureDialogueActivate()
{
    DEG_1_BGSProcedureDialogueActivate = DEG_TO_RAD_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_DEG_1_BGSProcedureDialogueActivate

// @f4 0x142a58e60
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureDialogueActivate {
extern unsigned char EmptyIdentifierSC_BGSProcedureDialogueActivate[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureDialogueActivate()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSProcedureDialogueActivate, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureDialogueActivate

// @f4 0x142a58e70
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureDialogueActivate {
extern float fHk2BSScaleSC_BGSProcedureDialogueActivate;
extern float fBS2HkScaleSC_BGSProcedureDialogueActivate;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureDialogueActivate()
{
    fBS2HkScaleSC_BGSProcedureDialogueActivate = 1.0f / fHk2BSScaleSC_BGSProcedureDialogueActivate;
    return 1.0f / fHk2BSScaleSC_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureDialogueActivate

// @f4 0x142a58e90
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureDialogueActivate {
extern float DEG_15_BGSProcedureDialogueActivate;
extern float fMaxAngleToConsiderForwardC_BGSProcedureDialogueActivate;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureDialogueActivate()
{
    fMaxAngleToConsiderForwardC_BGSProcedureDialogueActivate = DEG_15_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureDialogueActivate

// @f4 0x142a58eb0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureDialogueActivate {
extern float DEG_15_BGSProcedureDialogueActivate;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureDialogueActivate;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureDialogueActivate()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureDialogueActivate = DEG_15_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureDialogueActivate

// @f4 0x142a58ed0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureDialogueActivate {
extern float DEG_1_BGSProcedureDialogueActivate;
extern float fSmallAngleS_BGSProcedureDialogueActivate;

void init_Movement_Constants_fSmallAngleS_BGSProcedureDialogueActivate()
{
    fSmallAngleS_BGSProcedureDialogueActivate = DEG_1_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureDialogueActivate

// @f4 0x142a58ef0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureDialogueActivate {
extern float DEG_1_BGSProcedureDialogueActivate;
extern float fSmallAngleSpeedS_BGSProcedureDialogueActivate;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureDialogueActivate()
{
    fSmallAngleSpeedS_BGSProcedureDialogueActivate = DEG_1_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureDialogueActivate

// @f4 0x142a58f10
namespace ns_init_kProcedureDialogueActivateParamTypes {
// init_kProcedureDialogueActivateParamTypes: static initialiser for a package procedure's parameter table: three entries
// ("Location", "LookAtTarget" and an unnamed bool), each pointing at its shared type-check object,
// which is built on first use and destroyed at exit.

class IAITarget;
class BGSPackageDataRef;
class IPackageDataAIWorldLocationHandle;
class BGSPackageDataLocation;
class BGSPackageDataBool;

template <class Interface, class Data>
class BGSPackageDataTypeCheck
{
public:
    virtual bool Check(void* a_data);
};

struct ParamEntry
{
    void* typeCheck;
    bool required;
    const char* name;
};

extern uint32_t BGSPackageDataTypeCheck_local_static_guard;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_8;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_2;
extern BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef> BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> BGSPackageDataTypeCheck_Instance_7;
extern BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool> BGSPackageDataTypeCheck_Instance;
extern ParamEntry kProcedureDialogueActivateParamTypes_0_pTypeCheck;
extern ParamEntry kProcedureDialogueActivateParamTypes_1_pTypeCheck;
extern ParamEntry kProcedureDialogueActivateParamTypes_2_pTypeCheck;

void atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_3_address();
void atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureDialogueActivate();
void atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_address();
int atexit_atonexit(void (*a_function)());

void init_kProcedureDialogueActivateParamTypes()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard & 1)) {
        BGSPackageDataTypeCheck_local_static_guard |= 1;
        new (&BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance) BGSPackageDataTypeCheck<IAITarget, BGSPackageDataRef>;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_3_address);
    }
    kProcedureDialogueActivateParamTypes_0_pTypeCheck.required = true;
    kProcedureDialogueActivateParamTypes_0_pTypeCheck.typeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    kProcedureDialogueActivateParamTypes_0_pTypeCheck.name = "Location";
    if (!(BGSPackageDataTypeCheck_local_static_guard_8 & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_8 |= 1;
        new (&BGSPackageDataTypeCheck_Instance_7) BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation>;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureDialogueActivate);
    }
    kProcedureDialogueActivateParamTypes_1_pTypeCheck.required = true;
    kProcedureDialogueActivateParamTypes_1_pTypeCheck.typeCheck = &BGSPackageDataTypeCheck_Instance_7;
    kProcedureDialogueActivateParamTypes_1_pTypeCheck.name = "LookAtTarget";
    if (!(BGSPackageDataTypeCheck_local_static_guard_2 & 1)) {
        BGSPackageDataTypeCheck_local_static_guard_2 |= 1;
        new (&BGSPackageDataTypeCheck_Instance) BGSPackageDataTypeCheck<BGSPackageDataBool, BGSPackageDataBool>;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureHeadtrack_address);
    }
    kProcedureDialogueActivateParamTypes_2_pTypeCheck.required = true;
    kProcedureDialogueActivateParamTypes_2_pTypeCheck.typeCheck = &BGSPackageDataTypeCheck_Instance;
}
}   // namespace ns_init_kProcedureDialogueActivateParamTypes

// @f4 0x142a59000
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureDialogueActivate {
extern float fBS2HkScaleSC_BGSProcedureDialogueActivate;
extern float vBS2HkScaleSC_BGSProcedureDialogueActivate;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureDialogueActivate;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureDialogueActivate;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureDialogueActivate()
{
	vBS2HkScaleSC_BGSProcedureDialogueActivate = fBS2HkScaleSC_BGSProcedureDialogueActivate;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureDialogueActivate = fBS2HkScaleSC_BGSProcedureDialogueActivate;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureDialogueActivate = fBS2HkScaleSC_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureDialogueActivate

// @f4 0x142a59030
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureDialogueActivate {
extern float fHk2BSScaleSC_BGSProcedureDialogueActivate;
extern float vHk2BSScaleSC_BGSProcedureDialogueActivate;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureDialogueActivate;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureDialogueActivate;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureDialogueActivate()
{
	vHk2BSScaleSC_BGSProcedureDialogueActivate = fHk2BSScaleSC_BGSProcedureDialogueActivate;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureDialogueActivate = fHk2BSScaleSC_BGSProcedureDialogueActivate;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureDialogueActivate = fHk2BSScaleSC_BGSProcedureDialogueActivate;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureDialogueActivate

// @f4 0x142bb96c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogueActivate {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureDialogueActivate

// @f4 0x142bb9720
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate

// @f4 0x142bb9730
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_2

// @f4 0x142bb9740
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_3

// @f4 0x142bb9750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_4 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_4()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSProcedureDialogueActivate_4

// @f4 0x142bb9760
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_11;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_11); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate

// @f4 0x142bb9770
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_10;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_2() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_10); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_2

// @f4 0x142bb9780
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_3() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_BGSProcedureDialogueActivate_3

// @f4 0x142bb9790
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationRefRadius_BGSAIWorldLocation_TypeName_BGSProcedureDialogueActivate

// @f4 0x142bb97a0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_15;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_TypeName_15); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate

// @f4 0x142bb97b0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_14;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_2() { BSFixedString_dtor(&BGSTypedItem_TypeName_14); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_2

// @f4 0x142bb97c0
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureDialogueActivate

// @f4 0x142bb97d0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_3 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_3() { BSFixedString_dtor(&BGSTypedItem_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_3

// @f4 0x142bb97e0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate

// @f4 0x142bb97f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_4 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_6;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_4() { BSFixedString_dtor(&BGSTypedItem_TypeName_6); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_4

// @f4 0x142bb9800
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate

// @f4 0x142bb9810
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_5 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_2;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_5() { BSFixedString_dtor(&BGSTypedItem_TypeName_2); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_5

// @f4 0x142bb9820
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_6 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_4;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_6() { BSFixedString_dtor(&BGSTypedItem_TypeName_4); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_6

// @f4 0x142bb9830
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_7 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_5;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_7() { BSFixedString_dtor(&BGSTypedItem_TypeName_5); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_7

// @f4 0x142bb9840
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureDialogueActivate

// @f4 0x142bb9850
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_8 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_3;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_8() { BSFixedString_dtor(&BGSTypedItem_TypeName_3); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivate_8

// @f4 0x142bb9860
namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureDialogueActivate {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPackageDataTypeCheck_vftable;
extern void* BGSPackageDataTypeCheck_Instance_7;

void atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureDialogueActivate()
{
    BGSPackageDataTypeCheck_Instance_7 = &IPackageDataTypeCheck_vftable;
}
}   // namespace ns_atexit_BGSPackageDataTypeCheck_Instance_BGSProcedureDialogueActivate

// @f4 0x142bb9870
namespace ns_atexit_BGSProcedureDialogueActivate_InitSDM_autoRegBGSProcedureDialogueActivate {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureDialogueActivate;

void atexit_BGSProcedureDialogueActivate_InitSDM_autoRegBGSProcedureDialogueActivate()
{
    autoRegBGSProcedureDialogueActivate = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureDialogueActivate_InitSDM_autoRegBGSProcedureDialogueActivate

// @f4 0x142bb9880
namespace ns_atexit_IAIWorldLocationHandle_QTypeS_str {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IAIWorldLocationHandle_QTypeS_str;
void BSFixedString_dtor(void *object);

void atexit_IAIWorldLocationHandle_QTypeS_str() { BSFixedString_dtor(&IAIWorldLocationHandle_QTypeS_str); }
}   // namespace ns_atexit_IAIWorldLocationHandle_QTypeS_str
