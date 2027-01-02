// Functions of shared/ai/BGSProcedureEscort in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/ActorHandle.h"
#include "shared/AutoRegisterFactory.h"
#include "shared/BGSProcedureParamInfo.h"
#include "shared/FactoryBase.h"
#include "shared/Form.h"
#include "shared/IPackageData.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/RefObject.h"
#include "BSFixedString.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/BGSPackageDataList.h"
#include "TESForm.h"
#include "shared/IProcedureTreeExecState.h"
#include "Actor.h"
#include "shared/IBSTCreator.h"
#include "types/CustomActorPackageData.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "types/BGSDeferredPathHelper.h"
#include "types/BSActorPathingMessageQueue.h"
#include "AIProcess.h"
#include "shared/IAIWorldLocation.h"
#include "enums/BSContainer.h"
#include "enums/PROCESS_TYPE.h"
#include "shared/BSPathingSearchParameters.h"
#include "shared/BSPathingActorAttributes.h"
#include "types/BSPathingGoal.h"
#include "layout/BSPathingRequest.h"
#include "layout/BSPointerHandle_TESObjectREFR.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/HandleListHead_HandleList.h"
#include "BSTArray.inl"
#include "BSTCreateFactory.h"

template <class L, class R> struct ArrayEqualFunctor;

// @f4 0x1406cd2f0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureEscort_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}

// @f4 0x1406cd310  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureEscort_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item);
};

bool HolderStub::BGSProcedureEscort_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (item->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(item);

    return *this->slot == 0;
}

// @f4 0x1406cd350  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureEscort_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}

// @f4 0x1406cd360  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureEscort_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureEscort_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BGSProcedureEscort_lambda_3917b636_operator_call

// @f4 0x1406cd3b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureEscort_lambda_4b841932_operator_call {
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
bool BGSProcedureEscort_lambda_4b841932_operator_call(void* unused, Record** aHandle)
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
}   // namespace ns_BGSProcedureEscort_lambda_4b841932_operator_call

// @f4 0x1406cd400  shared/ai/BGSProcedureEscort.cpp:110
namespace ns_BGSProcedureEscort_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureEscort@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureEscort {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
};

// Returns the constant 17 for this class.
uint32_t BGSProcedureEscort::GetNumParamsExpected()
{
    return 17;
}
}   // namespace ns_BGSProcedureEscort_GetNumParamsExpected

// @f4 0x1406cd410  shared/ai/BGSProcedureEscort.cpp:128
namespace ns_BGSProcedureEscort_InitExecState {
class BGSProcedureEscort;

// The escort target as checked here: virtual slot 19 (vtable offset 0x98) says whether it can still be escorted.
class IAIWorldLocation {
public:
    virtual void Unk00();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual bool IsUsable();  // 19
};

// What runs a procedure: the actor at +0x00 and the package data at +0x10.
class TESQuest;
struct BGSProcessParams {
    Actor* rProcessingActor;      // 00
    TESQuest* pQuest;       // 08
    void* PackageData;     // 10
};

// The escort procedure's running state.
struct EscortExecState {
    void* unk00;                     // 00
    IAIWorldLocation* target;  // 08
    char unk10[0x10];                // 10
    uint32_t waypointCount;          // 20
    char unk24[0x54];                // 24
    bool started;                    // 78
    bool unk79;                      // 79
};

// The procedure's execution context.
struct BGSProcessContext {
    BGSProcessParams* rParams;  // 00
    EscortExecState* rExecState;       // 08
};

// A package data entry: its flag bits at +0x08.
struct EscortPackageData {
    void* unk00;                 // 00
    bool unkFlag0 : 1;           // 08 bit 0
    bool waitForTarget : 1;      // 08 bit 1
};

// Finds a target for the procedure.
void BGSProcedureBase_AllocateLocation(BGSProcedureEscort* procedure, BGSProcessContext* context, uint32_t kind,
                   IAIWorldLocation** target);
EscortPackageData* BGSProcedureBase_ParameterArray_GetParam_2(void* data, uint32_t index, void* package);  // a package data entry, or NULL
void BGSProcedureEscort_InitFollowers(BGSProcedureEscort* procedure, BGSProcessContext* context);  // starts the escort
void BGSProcessContext_SetNodeFailed(BGSProcessContext* context);                                 // ends the procedure
bool Actor_IsPathingComplete(Actor* actor);                                                    // whether the actor is moving
void Actor_StopMoving(Actor* actor, float delay);                                       // makes the actor wait

// src: RTTI .?AVBGSProcedureEscort@@, virtual function slot 9; the real name is not known yet.
// Starts an escort once: finds the target when there is no usable one (ending the procedure and making the actor
// wait when there still is none), reads whether to wait for the target from the package data, starts the escort and
// ends the procedure at once when there are no waypoints.
void BGSProcedureEscort_InitExecState(BGSProcedureEscort* procedure, BGSProcessContext* arContext)
{
    Actor* ractor = arContext->rParams->rProcessingActor;
    if (!ractor->pCurrentProcess) {
        return;
    }
    EscortExecState* rexecState = arContext->rExecState;
    if (rexecState->started) {
        return;
    }
    if (!rexecState->target || !rexecState->target->IsUsable()) {
        BGSProcedureBase_AllocateLocation(procedure, arContext, 2, &rexecState->target);
        if (!rexecState->target || !rexecState->target->IsUsable()) {
            BGSProcessContext_SetNodeFailed(arContext);
            if (!Actor_IsPathingComplete(ractor)) {
                Actor_StopMoving(ractor, 1.0f);
            }
            return;
        }
    }
    void* package = arContext->rParams->PackageData;
    EscortPackageData* data = BGSProcedureBase_ParameterArray_GetParam_2(reinterpret_cast<char*>(procedure) + 8, 7, package);
    rexecState->unk79 = data ? data->waitForTarget : true;
    BGSProcedureEscort_InitFollowers(procedure, arContext);
    rexecState->started = true;
    if (!rexecState->waypointCount) {
        BGSProcessContext_SetNodeFailed(arContext);
    }
}
}   // namespace ns_BGSProcedureEscort_InitExecState

// @f4 0x1406cd520  shared/ai/BGSProcedureEscort.cpp:190
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialLocation(void* self, void* arg);

struct Cls_Inner {
    void* vtable;
    void* unk08;
};

struct Cls_Arg {
    uint64_t rParams;
    Cls_Inner* rExecState;
};

extern "C" void BGSProcedureEscort_InitActorLocation(void* self, Cls_Arg* arContext, void* arVisitor)
{
    Cls_Inner* rexecState = arContext->rExecState;
    void* obj = rexecState->unk08;
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef bool (*Fn98)(void*);
        if (reinterpret_cast<Fn98>(vt[0x98 / 8])(obj)) {
            goto skip;
        }
    }
    {
        void** vt = *reinterpret_cast<void***>(self);
        typedef void (*Fn48)(void*, Cls_Arg*);
        reinterpret_cast<Fn48>(vt[0x48 / 8])(self, arContext);
    }
skip:
    obj = rexecState->unk08;
    if (obj != nullptr) {
        void** vt = *reinterpret_cast<void***>(obj);
        typedef bool (*Fn98)(void*);
        if (reinterpret_cast<Fn98>(vt[0x98 / 8])(obj)) {
            BGSVisitProceduresInitActorLocation_SetInitialLocation(arVisitor, rexecState->unk08);
        }
    }
}

// @f4 0x1406cd5a0  shared/ai/BGSProcedureEscort.cpp:218
namespace ns_BGSProcedureEscort_InitActorAnimPose {
struct BGSProcessParams
{
    void* rProcessingActor;
    unsigned int unk08;
    unsigned int unk0c;
    void* PackageData;
};

struct BGSProcessContext
{
    BGSProcessParams& rParams;
    void* rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

struct EscortParamEntry
{
    void* VFT;
    volatile unsigned char flag0 : 1;
    volatile unsigned char bCanMount : 1;
};

extern "C" void* BGSProcedureBase_ParameterArray_GetParam_2(void* array, unsigned int index, void* paramTypes);
extern "C" bool Actor_CanUseMount(void* actor);
extern "C" void Actor_FindHorsetoRideOnLoad(void* actor);

class BGSProcedureEscort
{
public:
    void* Parameters;
    // src: PC_PDB_2019 0x1406cd5a0
    virtual void InitActorAnimPose(BGSProcessContext& arContext) const;
};

unsigned char EscortCanMount(const EscortParamEntry& entry)
{
    unsigned char v = entry.bCanMount;
    return v;
}

void BGSProcedureEscort::InitActorAnimPose(BGSProcessContext& arContext) const
{
    void* packageData = arContext.rParams.PackageData;
    EscortParamEntry* param = (EscortParamEntry*)BGSProcedureBase_ParameterArray_GetParam_2((void*)&this->Parameters, 6, packageData);
    if (!param)
        return;
    unsigned char canMount = EscortCanMount(*param);
    if (canMount == 0)
        return;
    void* ractor = arContext.rParams.rProcessingActor;
    if (!Actor_CanUseMount(ractor))
        return;
    Actor_FindHorsetoRideOnLoad(ractor);
}
}   // namespace ns_BGSProcedureEscort_InitActorAnimPose

// @f4 0x1406cd600  shared/ai/BGSProcedureEscort.cpp:241
namespace ns_BGSProcedureEscort_Process {
struct BGSProcessParams
{
    void* rProcessingActor;
    void* GetActor() const { return rProcessingActor; }
};

struct ProcedureEscortState
{
    char unk00[0x7c];
    bool done;
};

struct BGSProcessContext
{
    BGSProcessParams* rParams;
    ProcedureEscortState* rExecState;
};

void BGSProcessContext_SetNodeSucceeded(BGSProcessContext* context);
int Actor_GetProcessLevel(void* actor);

class BGSProcedureEscort
{
public:
    void ProcessHigh(BGSProcessContext* context);
    void ProcessLow(BGSProcessContext* context);
    void Process(BGSProcessContext& context);
};

// src: RTTI BGSProcedureEscort, virtual slot 12
void BGSProcedureEscort::Process(BGSProcessContext& arContext)
{
    if (arContext.rExecState->done) {
        BGSProcessContext_SetNodeSucceeded(&arContext);
        return;
    }
    switch (Actor_GetProcessLevel(arContext.rParams->GetActor())) {
    case PROCESS_TYPE_HIGH:
        ProcessHigh(&arContext);
        break;
    case PROCESS_TYPE_MIDDLE_HIGH:
    case PROCESS_TYPE_MIDDLE_LOW:
    case PROCESS_TYPE_LOW:
        ProcessLow(&arContext);
        break;
    }
}
}   // namespace ns_BGSProcedureEscort_Process

// @f4 0x1406cd680  shared/ai/BGSProcedureEscort.cpp:179
namespace ns_BGSProcedureEscort_GetEscortTargets {
struct BGSProcessContext
{
    unsigned __int64 rParams;
    unsigned char* rExecState;
};

// src: reasoned - returns the data pointer past its 16-byte prefix.
unsigned char* GetDataAfterPrefix(const void*, const BGSProcessContext* arContext)
{
    return arContext->rExecState + 16;
}
}   // namespace ns_BGSProcedureEscort_GetEscortTargets

// @f4 0x1406cd690  shared/ai/BGSProcedureEscort.cpp:117
namespace ns_BGSProcedureEscort_InitSDM {
template <class Derived, class Base> struct BSTDerivedCreator {};
class BGSProcedureEscort; // src: RTTI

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
typedef BSTDerivedCreator<BGSProcedureEscort, IProcedure>       ProcedureEscortCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes;
extern "C" uint64_t      autoRegBGSProcedureEscort;
extern "C" uint32_t      S14_BGSProcedureEscort;
extern "C" void          atexit_BGSProcedureEscort_InitSDM_autoRegBGSProcedureEscort();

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

void RegisterProcedureEscortFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes.Assign( "Escort" );

    if ( ( S14_BGSProcedureEscort & 1 ) == 0 )
    {
        S14_BGSProcedureEscort |= 1;
        void* self = new ( &autoRegBGSProcedureEscort )
            AutoRegisterFactory<ProcedureEscortCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->pTable, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureEscort ) AutoRegisterCreator<BGSProcedureEscort, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureEscort_InitSDM_autoRegBGSProcedureEscort );
    }
}
}   // namespace ns_BGSProcedureEscort_InitSDM

// @f4 0x1406cf170  shared/ai/BGSProcedureEscort.cpp:902
namespace ns_BGSProcedureEscort_InitFollowers {
class Actor;
class TESPackage;
class AIProcess;
class TESObjectREFR;
class IPackageDataAIWorldLocationHandle;
class ObjectListIterInterface;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
  bool operator==(const BSUntypedPointerHandle &rhs) const {
    return value == rhs.value;
  }
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;

class TESObjectREFR {
public:
  struct Methods {
    void *formMethods[249];
    void (*GetUp)(Actor *);
  } *methods;
  char SourceFiles[8];
  unsigned iFormFlags;
  char formID[6];
  unsigned char cFormType;
  char formTail[5];
  BSHandleRefObject handle;
  bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
};
class Actor;
static inline Actor *AsActor(TESObjectREFR *ref);
class ActorState {
public:
  struct Methods {
    void *stateMethods[35];
    void (*SetSitSleepState)(ActorState *, int);
    int (*GetSitSleepState)(ActorState *);
  } *methods;
};
class Actor : public TESObjectREFR {
public:
  char refState[0x128 - sizeof(TESObjectREFR)];
  ActorState actorState;
  char characterData[0x300 - 0x128 - sizeof(ActorState)];
  AIProcess *pCurrentProcess;
  ActorHandle GetActorHandle() throw();
};
static inline Actor *AsActor(TESObjectREFR *ref) {
  return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0;
}
extern bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(ObjectHandle &, TESObjectREFR *&) throw();
class BSPointerHandleSmartPointer {
public:
  TESObjectREFR *m_pObject;
  explicit BSPointerHandleSmartPointer(ObjectHandle &h) throw() {
    TESObjectREFR *resolved = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(h, resolved);
    m_pObject = resolved;
  }
  ~BSPointerHandleSmartPointer() throw() {
    if (m_pObject)
      m_pObject->handle.DecRefCount();
  }
};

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
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual void TargetMethod8();
  virtual void TargetMethod9();
  virtual void TargetMethod10();
  virtual ObjectListIterInterface *GetObjectList() throw();
};
class ObjectListItem : public IAITarget {
public:
  char itemData[40];
};
template <class T> class BSTArrayIterator {
public:
  T *pCurrent;
};
template <class T> class BSTArrayConstIterator {
public:
  const T *pCurrent;
};
class ObjectListIterInterface {
public:
  BSTArrayIterator<ObjectListItem> Begin() throw();
  BSTArrayConstIterator<ObjectListItem> End() const throw();
};

class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
  bool Boolean() const { return ((flags >> 1) & 1) != 0; }
};
class TargetData : public IAITarget, public IPackageData {};
class IPackageDataAIWorldLocationHandle : public IAITarget,
                                          public IPackageData {};
class DistanceData : public IPackageData {
public:
  float value;
};
class CountData : public IPackageData {
public:
  int value;
};

struct IAIWorldLocation {
  struct Methods {
    void *locationMethods[11];
    float (*GetRadius)(const IAIWorldLocation *);
  } *methods;
};
class EscortedActorArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  __forceinline unsigned Find(const ObjectHandle &handle,
                              unsigned startIndex = 0) const {
    unsigned found = ~0u;
    for (unsigned i = startIndex; i < size && found == ~0u; ++i) {
      if (static_cast<ActorHandle *>(data)[i].value == handle.value)
        found = i;
    }
    return found;
  }
};
struct BGSProcedureEscortExecState {
  void *methods;
  const IAIWorldLocation *pDestination;
  EscortedActorArray EscortedActorsA;
};
struct BGSProcessParams {
  Actor *rProcessingActor;
  TESPackage *package;
  BGSPackageDataList *PackageData;
};
class BGSProcessContext {
public:
  BGSProcessParams *rParams;
  BGSProcedureEscortExecState *rExecState;
  BGSPackageDataList &Data() const { return *rParams->PackageData; }
};
class BGSProcedureBase {
public:
  struct ParameterArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    bool bPointerMode;
    IPackageData *GetParam(unsigned, BGSPackageDataList &) const throw();
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
};
extern int Actor_GetProcessLevel(const Actor *) throw();
extern bool Actor_IsInSittingSleepingState(Actor *, bool) throw();
extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *) throw();
extern void AIProcess_SetEscortingPlayer(AIProcess *, bool) throw();
extern unsigned BSTArray_Add_BGSProcedureEscort(EscortedActorArray *, ActorHandle &&) throw();
class AIProcess {
public:
  void SetTarget(Actor *, ObjectHandle) throw();
};
extern const ObjectHandle BSUntypedPointerHandle_21_5_hNull;
extern TESObjectREFR *pPlayer;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

class BGSProcedureEscort : public BGSProcedureBase {
  IPackageData *Param(const BGSProcessContext &context, unsigned index) const
      throw() {
    return Parameters.GetParam(index, context.Data());
  }

protected:
  void CreateFollower(Actor &, Actor &, IPackageDataAIWorldLocationHandle *,
                      TESPackage *, float, float, bool) const throw();
  void InitFollowers(BGSProcessContext &) const throw();
};

// src: PC_PDB_2019 0x1406cf170
void BGSProcedureEscort::InitFollowers(BGSProcessContext &arContext) const
    throw() {
  Actor &ractor = *arContext.rParams->rProcessingActor;
  if (Actor_GetProcessLevel(&ractor) <= 1) {
    int state = ractor.actorState.methods->GetSitSleepState(&ractor.actorState);
    if (Actor_IsInSittingSleepingState(&ractor, false))
      ractor.methods->GetUp(&ractor);
    else if (state != 0)
      return;
  } else {
    ractor.actorState.methods->SetSitSleepState(&ractor.actorState, 0);
  }
  AIProcess *pproc = ractor.pCurrentProcess;
  if (!pproc)
    return;
  TESPackage *ppack = AIProcess_GetPackageThatIsRunning_2(pproc);
  BGSProcedureEscortExecState *state = arContext.rExecState;
  TargetData *target = static_cast<TargetData *>(Param(arContext, 0));
  CountData *count = static_cast<CountData *>(Param(arContext, 1));
  DistanceData *minData = static_cast<DistanceData *>(Param(arContext, 4));
  float ffollowMinDist =
      minData ? minData->value
              : state->pDestination->methods->GetRadius(state->pDestination);
  DistanceData *maxData = static_cast<DistanceData *>(Param(arContext, 5));
  float ffollowMaxDist =
      maxData ? maxData->value
              : state->pDestination->methods->GetRadius(state->pDestination) +
                    100.0f;
  int ifollowersNeeded = (count ? count->value : 1) - state->EscortedActorsA.size;
  ObjectHandle preferred = BSUntypedPointerHandle_21_5_hNull;
  TargetContext targContext(ractor, arContext.rParams->package);
  ObjectListIterInterface *list = target->GetObjectList();
  if (list) {
    BSTArrayIterator<ObjectListItem> iter = list->Begin();
    BSTArrayConstIterator<ObjectListItem> end = list->End();
    for (; iter.pCurrent != end.pCurrent && ifollowersNeeded > 0; ++iter.pCurrent) {
      ObjectHandle htarget = iter.pCurrent->GetTarget(targContext);
      BSPointerHandleSmartPointer sptarget(htarget);
      if (!sptarget.m_pObject)
        continue;
      Actor *pescortedActor = AsActor(sptarget.m_pObject);
      if (!pescortedActor || pescortedActor->TestFlag(11) || pescortedActor->TestFlag(5) ||
          pescortedActor == &ractor || state->EscortedActorsA.Find(htarget) != ~0u)
        continue;
      BSTArray_Add_BGSProcedureEscort(&state->EscortedActorsA, pescortedActor->GetActorHandle());
      --ifollowersNeeded;
      if (sptarget.m_pObject == pPlayer) {
        preferred = htarget;
        AIProcess_SetEscortingPlayer(pproc, true);
      } else {
        IPackageDataAIWorldLocationHandle *destination =
            static_cast<IPackageDataAIWorldLocationHandle *>(
                Param(arContext, 2));
        IPackageData *ride = Param(arContext, 6);
        CreateFollower(*pescortedActor, ractor, destination, ppack, ffollowMinDist,
                       ffollowMaxDist, ride ? ride->Boolean() : false);
        if (preferred == BSUntypedPointerHandle_21_5_hNull)
          preferred = htarget;
      }
    }
  } else {
    TargetContext targContext2(ractor, arContext.rParams->package);
    ObjectHandle href = target->GetTarget(targContext2);
    BSPointerHandleSmartPointer spref(href);
    if (!spref.m_pObject)
      return;
    Actor *follower = AsActor(spref.m_pObject);
    if (follower) {
      BSTArray_Add_BGSProcedureEscort(&state->EscortedActorsA, follower->GetActorHandle());
      pproc->SetTarget(&ractor, href);
      if (follower == TESObjectREFR_pPlayerRefr)
        AIProcess_SetEscortingPlayer(pproc, true);
    }
  }
}
}   // namespace ns_BGSProcedureEscort_InitFollowers

// @f4 0x1406d0070  shared/ai/BGSProcedureEscort.cpp:1049
namespace ns_BGSProcedureEscort_CreateFollower {
struct Actor;
struct TESPackage;
struct IPackageDataAIWorldLocationHandle;
struct BGSProcedureEscort;

extern void* TESObjectREFR_pPlayerRefr;

extern bool Actor_IsInSittingSleepingState(Actor* actor, bool value);
extern TESPackage* Actor_InitiateEscortFollowerPackage(Actor* actor, Actor& arLeader, const IPackageDataAIWorldLocationHandle* apDestination, TESPackage* apEscortPack, float afMinRadius, float afMaxRadius, bool abRideHorse, bool value);

struct ActorVtable
{
    void* pad00[0x7c8 / 8];
    void (*InitiateGetUpPackage)(Actor* actor);
};

struct BGSProcedureEscort
{
    void CreateFollower(Actor& arFollower, Actor& arLeader, IPackageDataAIWorldLocationHandle* apDestination, TESPackage* apEscortPack, float afMinRadius, float afMaxRadius, bool abRideHorse) const;
};

// src: PC_PDB_2019 0x1406d0070
void BGSProcedureEscort::CreateFollower(Actor& arFollower, Actor& arLeader, IPackageDataAIWorldLocationHandle* apDestination, TESPackage* apEscortPack, float afMinRadius, float afMaxRadius, bool abRideHorse) const
{
    Actor* follower = &arFollower;
    IPackageDataAIWorldLocationHandle* destination = apDestination;
    TESPackage* escortPack = apEscortPack;

    if (follower != TESObjectREFR_pPlayerRefr)
    {
        if (Actor_IsInSittingSleepingState(follower, false))
        {
            ((ActorVtable*)*(void**)follower)->InitiateGetUpPackage(follower);
            return;
        }
        Actor_InitiateEscortFollowerPackage(follower, arLeader, destination, escortPack, afMinRadius, afMaxRadius, abRideHorse, false);
    }
}
}   // namespace ns_BGSProcedureEscort_CreateFollower

// @f4 0x1406d0190  shared/ai/BGSProcedureEscort.cpp:1487
namespace ns_BGSProcedureEscortExecState_dtor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct BGSProcedureEscortExecState;
struct Object3;
struct BSPathingRequest;
struct Object5;
struct Object6;
struct Object7;
struct PathingRequest;

struct BGSProcedureEscortExecState
{
    ~BGSProcedureEscortExecState();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* EscortedActorsA_pBuffer; // +0x10
    uint8_t pad18[0x8];
    int EscortedActorsA_iSize; // +0x20
    uint8_t pad24[0x4];
    PathingRequest* spPathRequest_pPtr; // +0x28
    Object7* DeferredPathHelper_spMessageQueue_pPtr; // +0x30
    Object6* DeferredPathHelper_spRequest_pPtr; // +0x38
    uint8_t pad40[0x8];
    Object5* spMeToGoalRequest_pPtr; // +0x48
    BSPathingRequest* spEscortedToGoalRequest_pPtr; // +0x50
    Object3* spMeToGoalMessageQueue_pPtr; // +0x58
    BSActorPathingMessageQueue* spEscortedToGoalMessageQueue_pPtr; // +0x60
};


struct Object3
{
    int uiRefCount; // +0x0
};

struct BSPathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};

struct Object5
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};

struct Object6
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};

struct Object7
{
    int uiRefCount; // +0x0
};

struct PathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern unsigned char IProcedureTreeExecState_vftable[];
extern unsigned char BGSProcedureEscortExecState_vftable[];
void* BSActorPathingMessageQueue_scalar_deleting_dtor(void*, int);
void* BGSProcedureEscortExecState_RecycleChildren(BGSProcedureEscortExecState*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

// src: PC_PDB_2019 0x1406d0190
BGSProcedureEscortExecState::~BGSProcedureEscortExecState()
{
    this->m0 = BGSProcedureEscortExecState_vftable;
    BGSProcedureEscortExecState_RecycleChildren(this);
    if (this->spEscortedToGoalMessageQueue_pPtr != 0)
    {
        void* value2 = this->spEscortedToGoalMessageQueue_pPtr;
        if (_InterlockedDecrement((long*)&this->spEscortedToGoalMessageQueue_pPtr->uiRefCount) == 0)
        {
            BSActorPathingMessageQueue_scalar_deleting_dtor(value2, 1);
        }
    }
    if (this->spMeToGoalMessageQueue_pPtr != 0)
    {
        void* value4 = this->spMeToGoalMessageQueue_pPtr;
        if (_InterlockedDecrement((long*)&this->spMeToGoalMessageQueue_pPtr->uiRefCount) == 0)
        {
            BSActorPathingMessageQueue_scalar_deleting_dtor(value4, 1);
        }
    }
    if (this->spEscortedToGoalRequest_pPtr != 0)
    {
        BSPathingRequest* value6 = this->spEscortedToGoalRequest_pPtr;
        if (_InterlockedDecrement((long*)&this->spEscortedToGoalRequest_pPtr->uiRefCount) == 0)
        {
            value6->vf0(1);
        }
    }
    if (this->spMeToGoalRequest_pPtr != 0)
    {
        Object5* value8 = this->spMeToGoalRequest_pPtr;
        if (_InterlockedDecrement((long*)&this->spMeToGoalRequest_pPtr->uiRefCount) == 0)
        {
            value8->vf0(1);
        }
    }
    if (this->DeferredPathHelper_spRequest_pPtr != 0)
    {
        Object6* value10 = this->DeferredPathHelper_spRequest_pPtr;
        if (_InterlockedDecrement((long*)&this->DeferredPathHelper_spRequest_pPtr->uiRefCount) == 0)
        {
            value10->vf0(1);
        }
    }
    if (this->DeferredPathHelper_spMessageQueue_pPtr != 0)
    {
        void* value12 = this->DeferredPathHelper_spMessageQueue_pPtr;
        if (_InterlockedDecrement((long*)&this->DeferredPathHelper_spMessageQueue_pPtr->uiRefCount) == 0)
        {
            BSActorPathingMessageQueue_scalar_deleting_dtor(value12, 1);
        }
    }
    if (this->spPathRequest_pPtr != 0)
    {
        PathingRequest* value14 = this->spPathRequest_pPtr;
        if (_InterlockedDecrement((long*)&this->spPathRequest_pPtr->uiRefCount) == 0)
        {
            value14->vf0(1);
        }
    }
    if (this->EscortedActorsA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&this->EscortedActorsA_pBuffer);
        this->EscortedActorsA_iSize = 0;
    }
    BSTArrayBase_dtor(&this->EscortedActorsA_iSize);
    BSTArrayHeapAllocator_dtor(&this->EscortedActorsA_pBuffer);
    this->m0 = IProcedureTreeExecState_vftable;
}
}   // namespace ns_BGSProcedureEscortExecState_dtor

// @f4 0x1406d02a0  shared/ai/BGSProcedureEscort.cpp:1532
namespace ns_BGSProcedureEscortExecState_RecycleChildren {
// The object the procedure state tracks: a reference-counted target whose
// name (interface slot 23, +0xB8) keys the manager's lookup table.
// src: reasoned name (the virtual slot the state calls)
struct IAIWorldLocation {
    virtual void v00();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void IsAirborne();
    virtual void GetHeight();
    virtual void SetRadius();
    virtual void* QType();
};

// The manager's table entry: removal is interface slot 2 (+0x10).
// src: reasoned name (the slot called with the target)
struct TargetEntry {
    virtual void e0();
    virtual void e1();
    virtual void Destroy(IAIWorldLocation* target);
};

// The manager singleton and its table lookup.  src: traced callees
extern "C" void* BSTSingletonImplicit_QInstance_IAIWorldLocation();
extern "C" void* BSTFactoryManager_GetFactory_IAIWorldLocation(void* map, void* key);

// The escort procedure's execution state: the tracked target sits at +0x08.
// src: RTTI (BGSProcedureEscortExecState)
struct BGSProcedureEscortExecState {
    void* pad00;     // 0x00
    IAIWorldLocation* pDestination;  // 0x08

    void ClearTarget();  // src: reasoned name (vtable slot 2)
};

// Removes the tracked target from the manager's table, then clears the slot.
// src: reasoned name (the state's target clearing)
void BGSProcedureEscortExecState::ClearTarget()
{
    IAIWorldLocation* t = pDestination;
    if (t)
    {
        void* name = t->QType();
        void* mgr = BSTSingletonImplicit_QInstance_IAIWorldLocation();
        TargetEntry* entry = static_cast<TargetEntry*>(BSTFactoryManager_GetFactory_IAIWorldLocation(mgr, name));
        if (entry)
            entry->Destroy(t);
    }
    pDestination = NULL;
}
}   // namespace ns_BGSProcedureEscortExecState_RecycleChildren

// @f4 0x1406d0320  shared/ai/BGSProcedureEscort.cpp:1364
namespace ns_BGSProcedureEscortExecState_SaveGame {
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    void Destroy() { delete this; }
    volatile long m_refCount;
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

// src: symbol map (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    void SaveString(const char* string, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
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



// src: RTTI (PathingRequest)
class PathingRequest : public BSPathingRequest
{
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

    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U>& other) : m_pointer(other.m_pointer)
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
    virtual void DoWriteNumericID();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual bool DoWritePathingRequest(const BSTSmartPointer<BSPathingRequest>& request);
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
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void IsAirborne();
    virtual void GetHeight();
    virtual void SetRadius();
    // src: reasoned name (slot 23, the type name saved before the location)
    virtual const BSFixedString& GetSaveTypeName() const;
    virtual void SaveGame(BGSSaveFormBuffer* buffer) const;       // slot 24
};

// src: symbol map (BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator>)
class ActorHandleArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ActorHandle& operator[](uint32_t index) const { return static_cast<ActorHandle*>(data)[index]; }
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void SaveGame(BGSSaveGameBuffer* buffer) const;

    float fTimeStamp;
};


// src: PC_PDB_2019 (BGSProcedureEscortExecState)
class BGSProcedureEscortExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*);

    const IAIWorldLocation* pDestination;                       // 08
    ActorHandleArray EscortedActorsA;                           // 10
    BSTSmartPointer<PathingRequest> spPathRequest;              // 28
    uint8_t DeferredPathHelper[0x48 - 0x30];                    // 30
    void* spMeToGoalRequest;                                    // 48
    void* spEscortedToGoalRequest;                              // 50
    void* spMeToGoalMessageQueue;                               // 58
    void* spEscortedToGoalMessageQueue;                         // 60
    float fStartStopDelay;                                      // 68
    AITimeStamp WaitEventTime;                                  // 6c
    float fDistEscorterToGoal;                                  // 70
    float fDistEscortedToGoal;                                  // 74
    bool bInitialized;                                          // 78
    bool bPreferPreferredPath;                                  // 79
    bool bWaitingForEscortedActors;                             // 7a
    bool bEscorterArrived;                                      // 7b
    bool bSucceeded;                                            // 7c
};

// src: PC_PDB_2019 0x1406d0320
void BGSProcedureEscortExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData*)
{
    bool bhasDestination = pDestination != 0;
    apSaveGameBuffer->Write(bhasDestination);
    if (bhasDestination) {
        apSaveGameBuffer->SaveString(pDestination->GetSaveTypeName().QString(), 0);
        pDestination->SaveGame(apSaveGameBuffer);
    }
    const ActorHandleArray* actors = &EscortedActorsA;
    const uint32_t count = actors ? EscortedActorsA.size : 0;
    apSaveGameBuffer->SaveVariableSizedValue(count);
    for (uint32_t i = 0; i < count; ++i) {
        ActorPointer actor = LookupActor((*actors)[i]);
        apSaveGameBuffer->SaveFormID(actor.m_pointer, 0);
        if (actor.m_pointer)
            actor.m_pointer->DecRefHandle();
    }
    apSaveGameBuffer->Write(bInitialized);
    apSaveGameBuffer->Write(bPreferPreferredPath);
    PathingStreamSaveGame stream;
    stream.PathingStreamSaveGame_ctor(apSaveGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest(spPathRequest);
    stream.Stream().DoWritePathingRequest(sprequest);
    apSaveGameBuffer->Write(fStartStopDelay);
    WaitEventTime.SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->Write(bWaitingForEscortedActors);
    apSaveGameBuffer->Write(bEscorterArrived);
    apSaveGameBuffer->Write(bSucceeded);
    apSaveGameBuffer->Write(fDistEscorterToGoal);
    apSaveGameBuffer->Write(fDistEscortedToGoal);
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamSaveGame_dtor();
}
}   // namespace ns_BGSProcedureEscortExecState_SaveGame

// @f4 0x1406d0620  shared/ai/BGSProcedureEscort.cpp:1399
namespace ns_BGSProcedureEscortExecState_LoadGame {
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    void Destroy() { delete this; }
    volatile long m_refCount;
};
// src: symbol map (BSFixedString); constructor and destructor are out of line
class BSFixedString
{
public:
    void BSFixedString_ctor();       // constructor (empty string)
    void BSFixedString_dtor();       // destructor

    const char* m_data;
};

// src: symbol map (BSCRC32::GenerateCRC)
namespace BSCRC32
{
    void GenerateCRC(uint32_t& crc, uint64_t key, uint32_t seed);
}

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};


// src: symbol map (BSTArray<T, BSTArrayHeapAllocator>::SetSize)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t size);

    T& operator[](uint32_t index) const { return static_cast<T*>(data)[index]; }
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    virtual ~BGSLoadGameBuffer();
    // src: reasoned name (slot 1, the save version being loaded)
    virtual uint8_t GetVersion() const;

    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    uint32_t LoadVariableSizedValue();
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);
    void LoadStringA(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};




// src: RTTI (IAIWorldLocation)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual void Clone();
    virtual void RecycleChildren();
    virtual void IsInSameSpaceAs();
    virtual void GetRefDistanceSqFrom();
    virtual void IsRefAt();
    virtual void GetOrientation();
    virtual void GetLocationCoord();
    virtual void GetParentCell();
    virtual void GetWorldSpace();
    virtual void GetOuterBoundRadius();
    virtual void GetRadius();
    virtual void IsMobile();
    virtual void GetPathingShouldOrientAtEnd();
    virtual void GetPreferSoftPathing();
    virtual void GetPathingOrientAtEndTolerance();
    virtual void GetWorldLocation();
    virtual void IsSpherical();
    virtual void GetAsRef();
    virtual void IsValid();
    virtual void IsAirborne();
    virtual void GetHeight();
    virtual void SetRadius();
    virtual void QType();
    virtual void SaveGame();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};


// src: symbol map (BSTFactoryManager<BSFixedString, IBSTCreator<T>, 16, BSTSingletonImplicit>)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    // src: reasoned name (an entry of the creator table)
    struct Entry
    {
        Key key;            // 00
        Creator* value;     // 08
        Entry* next;        // 10
    };

    // src: reasoned name (finds the entry of a key in the creator table)
    Entry* Find(const Key& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key.m_data, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.m_data == key.m_data) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != m_sentinel);
            }
        }
        return result;
    }

    // src: reasoned name (the creator registered for a type name)
    Creator* GetCreator(const Key& key) const
    {
        Entry* entry = Find(key);
        return entry ? entry->value : 0;
    }

    uint8_t pad00[0x0c];
    uint32_t m_capacity;        // 0c
    uint8_t pad10[0x18 - 0x10];
    Entry* m_sentinel;          // 18
    Entry m_storage[N];         // 20
    Entry* m_entries;           // 1a0
};

// src: symbol map (BSTSingletonImplicit<T>::QInstance)
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IAIWorldLocation>, 16, BSTSingletonImplicit> AIWorldLocationFactory;


// src: symbol map (BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>)
template <class T>
struct BSTSmartPointer
{
    BSTSmartPointer() : m_pointer(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* pointer = other.m_pointer;
        T* old = m_pointer;
        if (pointer != old) {
            if (pointer)
                _InterlockedIncrement(&pointer->m_refCount);
            m_pointer = pointer;
            if (old && _InterlockedDecrement(&old->m_refCount) == 0)
                delete old;
        }
        return *this;
    }

    T* m_pointer;
};

// src: RTTI (BSPathingStreamRead)
class BSPathingStreamRead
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
    virtual void vf0c();
    // src: reasoned name (slot 13, reads a pathing request smart pointer)
    virtual bool DoReadPathingRequest(BSTSmartPointer<BSPathingRequest>& request);
};

// src: symbol map (PathingStreamLoadGame); constructor and destructor are out of line
struct PathingStreamLoadGame
{
    void PathingStreamLoadGame_ctor(BGSLoadGameBuffer* buffer);                // constructor
    void PathingStreamLoadGame_dtor();                                         // destructor

    BSPathingStreamRead& Stream() { return *reinterpret_cast<BSPathingStreamRead*>(this); }

    void* m_vtable;                 // 00
    BGSLoadGameBuffer* m_buffer;    // 08
};

// src: PC_PDB_2019 (AITimeStamp)
struct AITimeStamp
{
    void LoadGame(BGSLoadGameBuffer* buffer);

    float fTimeStamp;
};




// src: PC_PDB_2019 (BGSProcedureEscortExecState)
class BGSProcedureEscortExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    const IAIWorldLocation* pDestination;                                       // 08
    BSTArray<BSPointerHandle<Actor>, BSTArrayHeapAllocator> EscortedActorsA;    // 10
    BSTSmartPointer<BSPathingRequest> spPathRequest;                            // 28
    BGSDeferredPathHelper DeferredPathHelper;                                   // 30
    BSTSmartPointer<BSPathingRequest> spMeToGoalRequest;                        // 48
    BSTSmartPointer<BSPathingRequest> spEscortedToGoalRequest;                  // 50
    BSActorPathingMessageQueue* spMeToGoalMessageQueue;                         // 58
    BSActorPathingMessageQueue* spEscortedToGoalMessageQueue;                   // 60
    float fStartStopDelay;                                                      // 68
    AITimeStamp WaitEventTime;                                                  // 6c
    float fDistEscorterToGoal;                                                  // 70
    float fDistEscortedToGoal;                                                  // 74
    bool bInitialized;                                                          // 78
    bool bPreferPreferredPath;                                                  // 79
    bool bWaitingForEscortedActors;                                             // 7a
    bool bEscorterArrived;                                                      // 7b
    bool bSucceeded;                                                            // 7c
};

// src: PC_PDB_2019 0x1406d0620
void BGSProcedureEscortExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData*)
{
    bool bhasDestination;
    apLoadGameBuffer->LoadDataEndian(&bhasDestination, sizeof(bhasDestination), sizeof(bhasDestination));
    if (bhasDestination) {
        BSFixedString string;
        string.BSFixedString_ctor();
        apLoadGameBuffer->LoadStringA(string);
        IAIWorldLocation* location = 0;
        IBSTCreator<IAIWorldLocation>* creator = BSTSingletonImplicit<AIWorldLocationFactory>::QInstance().GetCreator(string);
        if (creator)
            location = creator->Create();
        location->LoadGame(apLoadGameBuffer);
        pDestination = location;
        string.BSFixedString_dtor();
    }
    const uint32_t count = apLoadGameBuffer->LoadVariableSizedValue();
    EscortedActorsA.SetSize(count);
    for (uint32_t i = 0; i < count; ++i)
        apLoadGameBuffer->LoadFormID(EscortedActorsA[i]);
    apLoadGameBuffer->LoadDataEndian(&bInitialized, sizeof(bInitialized), sizeof(bInitialized));
    apLoadGameBuffer->LoadDataEndian(&bPreferPreferredPath, sizeof(bPreferPreferredPath), sizeof(bPreferPreferredPath));
    PathingStreamLoadGame stream;
    stream.PathingStreamLoadGame_ctor(apLoadGameBuffer);
    BSTSmartPointer<BSPathingRequest> sprequest;
    stream.Stream().DoReadPathingRequest(sprequest);
    spPathRequest = sprequest;
    apLoadGameBuffer->LoadDataEndian(&fStartStopDelay, sizeof(fStartStopDelay), sizeof(fStartStopDelay));
    WaitEventTime.LoadGame(apLoadGameBuffer);
    apLoadGameBuffer->LoadDataEndian(&bWaitingForEscortedActors, sizeof(bWaitingForEscortedActors), sizeof(bWaitingForEscortedActors));
    if (apLoadGameBuffer->GetVersion() >= 0x25)
        apLoadGameBuffer->LoadDataEndian(&bEscorterArrived, sizeof(bEscorterArrived), sizeof(bEscorterArrived));
    apLoadGameBuffer->LoadDataEndian(&bSucceeded, sizeof(bSucceeded), sizeof(bSucceeded));
    apLoadGameBuffer->LoadDataEndian(&fDistEscorterToGoal, sizeof(fDistEscorterToGoal), sizeof(fDistEscorterToGoal));
    apLoadGameBuffer->LoadDataEndian(&fDistEscortedToGoal, sizeof(fDistEscortedToGoal), sizeof(fDistEscortedToGoal));
    if (apLoadGameBuffer->GetVersion() < 0x17 && bSucceeded) {
        bSucceeded = false;
        bInitialized = false;
    }
    BSPathingRequest* request = sprequest.m_pointer;
    if (request && _InterlockedDecrement(&request->m_refCount) == 0)
        delete request;
    stream.PathingStreamLoadGame_dtor();
}
}   // namespace ns_BGSProcedureEscortExecState_LoadGame

// @f4 0x1406d08c0  shared/ai/BGSProcedureEscort.cpp:1450
namespace ns_BGSProcedureEscortExecState_InitLoadGame {
struct BGSLoadFormData {
    Actor* GetActor();
};

class BGSLoadFormBuffer {
public:
    bool IsFlag5() const {
        return ((usFlags >> 5) & 1) != 0;
    }

    char pad00[0x28];
    BGSLoadFormData formData;
    char pad28[0x20 - sizeof(BGSLoadFormData)];
    uint16_t usFlags;
};

struct BSPointerHandle {
    uint32_t handle;
    bool operator==(const BSPointerHandle& rhs) const {
        return handle == rhs.handle;
    }
};

template <class T>
class EscortArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t find(const T& item) const {
        uint32_t found = (uint32_t)-1;
        for (uint32_t i = 0; i < size && found == (uint32_t)-1; ++i) {
            if (((const T*)data)[i] == item) {
                found = i;
            }
        }
        return found;
    }
};

class BGSProcedureEscortExecState {
public:
    IAIWorldLocation* pDestination;
    EscortArray<BSPointerHandle> EscortedActorsA;

    // src: PC_PDB_2019 0x1406d08c0
    virtual void InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer);
};

extern BSPointerHandle hPlayer;

void BGSProcedureEscortExecState::InitLoadGame(BGSLoadFormBuffer* apLoadGameBuffer) {
    if (!apLoadGameBuffer->IsFlag5()) {
        Actor* pactor = apLoadGameBuffer->formData.GetActor();
        if (pactor && pactor->pCurrentProcess) {
            pactor->pCurrentProcess->SetUpdateEditorDeadActorModel(EscortedActorsA.find(hPlayer) != (uint32_t)-1);
        }
    }
    if (pDestination) {
        pDestination->InitLoadGame((::BGSLoadFormBuffer *)apLoadGameBuffer);
    }
}
}   // namespace ns_BGSProcedureEscortExecState_InitLoadGame

// @f4 0x1406d0b10  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureEscort_lambda_4c7af0c0_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureEscort_lambda_4c7af0c0_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureEscort_lambda_4c7af0c0_operator_call

// @f4 0x1406d0b40  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureEscort_lambda_1fd49def_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureEscort_lambda_1fd49def_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureEscort_lambda_1fd49def_operator_call

// @f4 0x1406d0b60  shared/ai/BGSProcedureEscort.cpp:1541
namespace ns_UnitTestBGSProcedureEscort {
struct BSFixedString {
    const char* data;
};

struct Obj {
    void** vtbl;
    void Destroy() {
        typedef void (__fastcall *Fn)(void*, int);
        ((Fn)vtbl[0])(this, 1);
    }
};

struct Val {
    void** vtbl;
    Obj* GetObj() {
        typedef Obj* (__fastcall *Fn)(void*);
        return ((Fn)vtbl[1])(this);
    }
};

struct BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr {
    const char* Key;
    Val* Value;
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* pNext;
};

extern "C" {
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes;
    void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, const char* key, uint32_t seed);
}

struct BSTFactoryManager {
    uint8_t unk00[0x0c];
    uint32_t Factories_uiSize;
    uint32_t Factories_uiFree;
    uint32_t Factories_uiLastFree;
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* Factories_pTerminator;
    uint8_t unk20[0x1820 - 0x20];
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* Factories_pTable;

    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* Find(uint32_t h, const BSFixedString& key) {
        BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* res = 0;
        if (Factories_pTable) {
            BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* cur = &Factories_pTable[h & (Factories_uiSize - 1)];
            if (cur && cur->pNext) {
                do {
                    if (cur->Key == key.data) {
                        res = cur;
                        break;
                    }
                    cur = cur->pNext;
                } while (cur && cur != Factories_pTerminator);
            }
        }
        return res;
    }
};

extern "C" BSTFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

// Looks up a named entry in the scatter table and destroys its bound object.
// src: reasoned name
void DestroyNamedEntry() {
    BSTFactoryManager* tbl = BSTSingletonImplicit_QInstance_IProcedure();
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes;
    uint32_t h;
    BSCRC32_GenerateCRC_uint64(&h, k.data, 0);
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* found = tbl->Find(h, k);
    if (found && found->Value) {
        Obj* obj = found->Value->GetObj();
        if (obj) {
            obj->Destroy();
        }
    }
}
}   // namespace ns_UnitTestBGSProcedureEscort

// @f4 0x1406d0c20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureEscort_lambda_4d3c038f_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureEscort_lambda_4d3c038f_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureEscort_lambda_4d3c038f_operator_call

// @f4 0x1406d0ca0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureEscort_lambda_1644cde4_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureEscort_lambda_1644cde4_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureEscort_lambda_1644cde4_operator_call

// @f4 0x1406d0d50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureEscort_lambda_1e52f358_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureEscort_lambda_1e52f358_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureEscort_lambda_1e52f358_operator_call

// @f4 0x1406d0da0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureEscort_lambda_1e52f358_helper_func_cdecl(ManagedObject* const& object)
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

// @f4 0x1406d0e20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureEscort_lambda_8c8f41a7_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureEscort_lambda_8c8f41a7_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureEscort_lambda_8c8f41a7_operator_call

// @f4 0x1406d0e40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureEscort_lambda_8c8f41a7_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureEscort_lambda_8c8f41a7_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureEscort_lambda_8c8f41a7_helper_func_cdecl

// @f4 0x1406d0ed0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureEscort_lambda_986f30ce_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureEscort_lambda_986f30ce_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureEscort_lambda_986f30ce_operator_call

// @f4 0x1406d0f10  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureEscort_lambda_66e53e5e_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureEscort_lambda_66e53e5e_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureEscort_lambda_66e53e5e_operator_call

// @f4 0x1406d0f50  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureEscort_lambda_043292d7_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureEscort_lambda_043292d7_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureEscort_lambda_043292d7_operator_call

// @f4 0x1406d1010  bscore/bstarrayalg.h:197
namespace ns_Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_TESObjectREFR {
// Linear search of a dynamic array for a 32-bit key, returning its index or -1.
// src: reasoned name (shape found on 530 template instantiations)

struct Arr : BSTArrayHeapAllocator, BSTArrayBase {};

int Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_TESObjectREFR(const Arr* arArray, const uint32_t* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >,BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >& arFunctor)
{
    int index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->size && index == -1; ++i) {
        if (((const uint32_t*)arArray->data)[i] == *arValue)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_TESObjectREFR

// @f4 0x1406d1060  bscore/bstarrayalg.h:305
namespace ns_IsInArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_TESObjectREFR {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4(const BSTArrayHeapAllocator* arArray, const uint32_t* arValue) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *arValue) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace ns_IsInArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_ArrayEqualFunctor_TESObjectREFR

// @f4 0x1406d10c0  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_TESObjectREFR {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4(const BSTArrayHeapAllocator* arArray, const layout::BSPointerHandle_TESObjectREFR* arValue) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(arArray + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(arArray->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == arValue->iBits) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace ns_IsInArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_TESObjectREFR

// @f4 0x1406d1120  bssystem/bstcreatefactory.h:124
namespace ns_AutoRegisterCreator_ctor_BGSProcedureEscort {
class BGSProcedureEscort;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;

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
    bool BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(BSFixedString& key, IBSTCreator<IProcedure>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscort, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureEscort, IProcedure > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<IProcedure>* creator = this;
        BSTSingletonImplicit_QInstance_IProcedure()->creators.BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<BGSProcedureEscort, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscort, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureEscort, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureEscort, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureEscort

// @f4 0x1406d1170  bssystem/bstfactory.h:205
namespace ns_AutoRegisterFactory_ctor_BGSProcedureEscort {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureEscort;

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureEscort(AutoRegisterFactory* object, void* aIdentifier) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureEscort;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, aIdentifier, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureEscort

// @f4 0x1406d11c0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureEscortParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureEscortParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureEscortParamTypes_ctor

// @f4 0x1406d1280  shared/ai/BGSProcedureEscort.h:67
namespace ns_BGSProcedureEscort_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureEscort)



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
class BGSProcedureEscort : public BGSProcedureBase
{
public:
    BGSProcedureEscort();
};

BGSProcedureEscort::BGSProcedureEscort()
{
}
}   // namespace ns_BGSProcedureEscort_ctor

// @f4 0x1406d1360  bssystem/BSTSmartPointer.h:194
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual ~RefCounted();
    long refCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* pPtr;

    SmartPointer* BSTSmartPointer_operator_assign_PathingRequest_BSTSmartPointerIntrusiveRefCount_BGSProcedureEscort(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_PathingRequest_BSTSmartPointerIntrusiveRefCount_BGSProcedureEscort(const SmartPointer& other)
{
    RefCounted* newObject = other.pPtr;
    RefCounted* ptmp = pPtr;
    if (newObject != ptmp)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->refCount);
        }
        pPtr = newObject;
        if (ptmp != NULL && _InterlockedDecrement(&ptmp->refCount) == 0)
        {
            delete ptmp;
        }
    }
    return this;
}

// @f4 0x1406d13a0  bssystem/BSTSmartPointer.h:175
// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* pPtr;

    RefPtr* BSTSmartPointer_operator_assign_PathingRequest_BSTSmartPointerIntrusiveRefCount_BGSProcedureEscort_2(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_PathingRequest_BSTSmartPointerIntrusiveRefCount_BGSProcedureEscort_2(RefObject* other)
{
    RefObject* ptmp = pPtr;
    if (other != ptmp) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        pPtr = other;
        if (ptmp && _InterlockedDecrement(&ptmp->refCount) == 0)
            delete ptmp;
    }
    return this;
}

// @f4 0x1406d1450
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureEscort {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureEscort(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureEscort

// @f4 0x1406d14a0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureEscort {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IBSTCreator_IProcedure_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureEscort(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureEscort

// @f4 0x1406d14f0
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureEscortParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureEscortParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureEscortParamTypes

// @f4 0x1406d1550
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char IProcedureTreeExecState_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureEscortExecState(PolymorphicObject* object, uint32_t flags)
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

// @f4 0x1406d15a0
namespace ns_BSTDerivedCreator_BGSProcedureEscort_IProcedure_scalar_deleting_dtor {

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
//   BSTDerivedCreator<BGSProcedureEscort, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureEscort_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureEscort_IProcedure_scalar_deleting_dtor

// @f4 0x1406d15f0
namespace ns_BGSProcedureEscort_scalar_deleting_dtor {
extern const unsigned char BGSProcedureEscort_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void BGSProcedureBase_dtor(void* object);
extern "C" void MemoryManager_UpdateInitState(unsigned char* buffer, unsigned* initState);
extern "C" void MemoryManager_Deallocate(unsigned char* manager, void* object, bool release);

struct BGSProcedureEscort {
    const void* __vftable;
};

// src: PDB 1.10.155 BGSProcedureEscort::`scalar deleting destructor'
BGSProcedureEscort* BGSProcedureEscort_scalar_deleting_dtor(BGSProcedureEscort* object, int flags) {
    object->__vftable = BGSProcedureEscort_vftable;
    BGSProcedureBase_dtor(object);
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2u)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BGSProcedureEscort_scalar_deleting_dtor

// @f4 0x1406d1650
namespace ns_BGSProcedureEscortExecState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureEscortExecState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureEscortExecState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSProcedureEscortExecState_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSProcedureEscortExecState_scalar_deleting_dtor

// @f4 0x1406d16c0  bscore/BSTArray.inl:602
template unsigned int BSTArray<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>, BSTArrayHeapAllocator>::Add(BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>&&);

// @f4 0x1406d17e0  bssystem/bstcreatefactory.h:111
class BGSProcedureEscort;
template void BSTDerivedCreator<BGSProcedureEscort, IProcedure>::Destroy(const IProcedure*) const;

// @f4 0x1406d1800  shared/ai/BGSProcedure.h:354
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureEscortParamTypes {
extern const BGSProcedureParamInfo kProcedureEscortParamTypes[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureEscortParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureEscortParamTypes[iparamIndex].type;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureEscortParamTypes

// @f4 0x1406d1820  bssystem/BSTSmartPointer.h:76
// An object that hands out the pointer it keeps at offset 0.  src: reasoned from the field read
struct Holder
{
    void* pPtr;   // 00
};

void* BSTSmartPointer_PathingRequest_BSTSmartPointerIntrusiveRefCount_GetPtr(Holder* holder)
{
    return holder->pPtr;
}

// @f4 0x1406d1830  shared/ai/BGSProcessContext.h:266
namespace ns_BGSProcessContext_QActorPackage {
struct BGSProcessParams
{
    uint8_t unk00[0x18];
    void* rActorPackage; // 0x18
};

struct BGSProcessContext
{
    void* BGSProcessContext_QActorPackage() const;

    BGSProcessParams* rParams; // 0x00
};

// Returns the inner object's value.
void* BGSProcessContext::BGSProcessContext_QActorPackage() const
{
    return rParams->rActorPackage;
}
}   // namespace ns_BGSProcessContext_QActorPackage

// @f4 0x1406d1840  shared/ai/BGSProcessContext.h:181
struct BGSProcessParams {
    uint64_t rProcessingActor;
    uint64_t pQuest;
    uint64_t PackageData;
    void* rActorPackage;
};

void* BGSProcessParams_QActorPackage(BGSProcessParams* self) {
    return self->rActorPackage;
}

// @f4 0x1406d1850  shared/ai/BGSProcedure.h:342
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureEscortParamTypes {
extern const BGSProcedureParamInfo kProcedureEscortParamTypes[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureEscortParamTypes(const void*, uint32_t iparamIndex)
{
    return kProcedureEscortParamTypes[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureEscortParamTypes

// @f4 0x1406d1870  shared/ai/BGSProcedure.h:336
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureEscortParamTypes {

extern const BGSProcedureParamInfo kProcedureEscortParamTypes_0_pTypeCheck[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* BGSProcedureTyped_QExpectedParamType_kProcedureEscortParamTypes(const void* object, uint32_t iparamIndex)
{
    return kProcedureEscortParamTypes_0_pTypeCheck[iparamIndex].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureEscortParamTypes

// @f4 0x1406d1890  shared/ai/BGSProcedure.h:348
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureEscortParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureEscortParamTypes: calls GetTypeName of the object in entry a_index of the table kProcedureEscortParamTypes_0_pTypeCheck.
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

extern Entry kProcedureEscortParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureEscortParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureEscortParamTypes(uint32_t iparamIndex)
{
    kProcedureEscortParamTypes_0_pTypeCheck[iparamIndex].object->GetTypeName();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureEscortParamTypes

// @f4 0x1406d18b0  bspathfinding/BSPathingGoal.h:158
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long Location_pNavMesh;
    long long Location_pNavMeshes;
    long long Location_spCell;
    long long unk38;
    long long unk40;
    float fNormalizedSpeedAtGoal;
};

float BSPathingGoal_QNormalizedSpeedAtGoal(C* self)
{
    return self->fNormalizedSpeedAtGoal;
}

// @f4 0x1406d18c0  bspathfinding/BSPathingRequest.h:178
// src: reasoned name (a small helper whose real name is not known yet). Returns the float member at offset 0x90.
float BSPathingRequest_QNormalizedSpeedAtGoal(layout::BSPathingRequest* object)
{
    return object->Goal.fNormalizedSpeedAtGoal;
}

// @f4 0x1406d18d0  shared/ai/BGSProcedure.h:313
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureEscortParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureEscortParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureEscortParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureEscortParamTypes_QType

// @f4 0x1406d18e0  shared/ai/BGSTypedItem.h:46
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureEscortExecState;

class BGSProcedureEscortExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureEscortExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureEscortExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureEscortExecState;
}

// @f4 0x1406d18f0  shared/ai/BGSProcedure.h:314
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureEscortParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureEscortParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureEscortParamTypes_QTypeS

// @f4 0x1406d1900  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequest_Release {
extern "C" long _InterlockedDecrement(long* value);

struct PathingRequest
{
    virtual void unknown000(int value);
    long uiRefCount;
};

void BSTSmartPointerIntrusiveRefCount_PathingRequest_Release(PathingRequest* apPtr)
{
    if (apPtr != NULL)
    {
        if (_InterlockedDecrement(&apPtr->uiRefCount) == 0)
            apPtr->unknown000(1);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequest_Release

// @f4 0x1406d1920  bspathfinding/BSPathingRequest.h:144
void BSPathingRequest_SetActorRadius(layout::BSPathingRequest* self, float value)
{
    self->ActorAttributes.fRadius = value;
}

// @f4 0x1406d1930  bspathfinding/BSPathingActorAttributes.h:166
// Sets the flags the object keeps at offset 0x18; no other part of the type is visible here.
void BSPathingActorAttributes_SetFlag(BSPathingActorAttributes* object, uint32_t aeFlag)
{
    object->uiData |= aeFlag;
}

// @f4 0x1406d1960  bspathfinding/BSPathingRequest.h:242
namespace ns_BSPathingRequest_SetIgnoreSmoothingIfFails {
// An object with 16-bit flags at +0xba.  src: reasoned name
struct BSPathingRequest {
    char unknown000[0xba];
    uint16_t SearchParameters_uiFlags;

    void BSPathingRequest_SetIgnoreSmoothingIfFails(bool on);
};

// Turns flag 0x4 on or off.
void BSPathingRequest::BSPathingRequest_SetIgnoreSmoothingIfFails(bool abIgnoreSmoothingIfFails)
{
    if (abIgnoreSmoothingIfFails)
        SearchParameters_uiFlags |= BSPathingSearchParameters::IGNORE_SMOOTHING_IF_FAILS;
    else
        SearchParameters_uiFlags &= ~BSPathingSearchParameters::IGNORE_SMOOTHING_IF_FAILS;
}
}   // namespace ns_BSPathingRequest_SetIgnoreSmoothingIfFails

// @f4 0x1406d1980  bspathfinding/BSPathingRequest.h:327
void BSPathingRequest_SetPathAsLargeCreature(void *object, bool abLarge) {
  uint8_t *flag =
      reinterpret_cast<uint8_t *>(static_cast<char *>(object) + 0xdc);
  if (abLarge) {
    *flag |= 0x10;
  } else {
    *flag &= 0xef;
  }
}

// @f4 0x1406d19a0  bspathfinding/BSPathingActorAttributes.h:150
// Stores a float through the pointer the caller passes in.
void BSPathingActorAttributes_SetRadius(BSPathingActorAttributes* target, float value)
{
    target->fRadius = value;
}

// @f4 0x1406d19e0  bspathfinding/BSPathingActorAttributes.h:172
// Adds the bits the object keeps at offset 0x1c; no other part of the type is visible here.
void BSPathingActorAttributes_SetTraversalFlag(BSPathingActorAttributes* object, uint8_t aeFlag)
{
    object->ucTraversalFlags |= aeFlag;
}

// @f4 0x1406d19f0  bspathfinding/BSPathingActorAttributes.h:170
// Stores the byte the object keeps at offset 0x1c; no other part of the type is visible here.
void BSPathingActorAttributes_SetTraversalFlags(BSPathingActorAttributes* object, uint8_t aucTraversalFlags)
{
    object->ucTraversalFlags = aucTraversalFlags;
}

// @f4 0x1406d1a00  bspathfinding/BSPathingRequest.h:189
namespace ns_BSPathingRequest_SetTraversalFlags {
struct BSPathingRequest {
    char m_pad[0xdc];
    unsigned char ActorAttributes_ucTraversalFlags;
    void SetTraversalFlags(unsigned char v);
};

void BSPathingRequest::SetTraversalFlags(unsigned char aucTraversalFlags) { ActorAttributes_ucTraversalFlags = aucTraversalFlags; }
}   // namespace ns_BSPathingRequest_SetTraversalFlags

// @f4 0x1406d1a10  bspathfinding/BSPathingRequest.h:195
namespace ns_BSPathingRequest_SetUsePreferredPath {
// An object with 16-bit flags at +0xba.  src: reasoned name
struct BSPathingRequest {
    char unknown000[0xba];
    uint16_t SearchParameters_uiFlags;

    void BSPathingRequest_SetUsePreferredPath(bool on);
};

// Turns flag 0x8 on or off.
void BSPathingRequest::BSPathingRequest_SetUsePreferredPath(bool abUsePreferredPath)
{
    if (abUsePreferredPath)
        SearchParameters_uiFlags |= BSPathingSearchParameters::USE_PREFERRED_PATH;
    else
        SearchParameters_uiFlags &= ~BSPathingSearchParameters::USE_PREFERRED_PATH;
}
}   // namespace ns_BSPathingRequest_SetUsePreferredPath

// @f4 0x1406d1a30  bspathfinding/BSPathingRequest.h:228
// src: PDB 1.10.155 name BSPathingRequest::SetWaitIfPlayerWaits; description (ours): sets or clears one field bit according to the requested state.
void BSPathingRequest_SetWaitIfPlayerWaits(uint32_t* fields, bool abAbort) {
    if (abAbort) {
        fields[54] |= 0x80;
    } else {
        fields[54] &= ~0x80;
    }
}

// @f4 0x142a594d0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureEscort {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureEscort();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureEscort() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureEscort);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureEscort

// @f4 0x142a59500  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureEscort(void) {
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a59510  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEscort {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEscort;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEscort(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEscort);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEscort

// @f4 0x142a59520  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureEscort {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureEscort;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureEscort(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureEscort);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureEscort

// @f4 0x142a59530  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEscort {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEscort;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEscort(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEscort);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEscort

// @f4 0x142a59540  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEscort {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEscort;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEscort(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEscort);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEscort

// @f4 0x142a59550  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureEscort {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureEscort;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureEscort(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureEscort);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureEscort

// @f4 0x142a59560  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureEscort;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureEscort(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureEscort);
}

// @f4 0x142a59570  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureEscort {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureEscort();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureEscort()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureEscort);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureEscort

// @f4 0x142a59590  shared/ai/BGSProcedure.h:361
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSProcedureEscort {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSProcedureEscort();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSProcedureEscort()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSProcedureEscort);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSProcedureEscort

// @f4 0x142a595b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEscort {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEscort();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEscort()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEscort);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEscort

// @f4 0x142a595d0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSProcedureEscort {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureEscortExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSProcedureEscort();

void init_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSProcedureEscort()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureEscortExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSProcedureEscort);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSProcedureEscort

// @f4 0x142a595f0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEscort {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEscort();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEscort()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEscort);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEscort

// @f4 0x142a59610  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort

// @f4 0x142a59630  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEscort {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEscort();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEscort()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEscort);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEscort

// @f4 0x142a59650  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort);
}

// @f4 0x142a59670  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureEscort {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureEscort();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureEscort()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureEscort);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureEscort

// @f4 0x142a59690  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEscort {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEscort();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEscort()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEscort);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEscort

// @f4 0x142a596b0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEscort {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEscort();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEscort()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEscort);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEscort

// @f4 0x142a596d0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort

// @f4 0x142a596f0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEscort {
struct FixedString;
extern FixedString BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;

void BSFixedString_ctor(FixedString* string);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEscort();
int atexit_atonexit(void (*cleanup)());

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEscort()
{
    BSFixedString_ctor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEscort);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEscort

// @f4 0x142a59710  shared/ai/BGSProcedureEscort.cpp:55
namespace ns_init_ActionEscortWaitDO_SC {
extern unsigned char ActionEscortWaitDO_SC[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_atonexit(void (*)());
void atexit_ActionEscortWaitDO_SC();

void init_ActionEscortWaitDO_SC()
{
    BGSDefaultObject_ctor(ActionEscortWaitDO_SC, "ActionEscortWait_DO", 6, "Action for an escorting actor who is waiting for its follower(s) to catch up.");
    atexit_atonexit(atexit_ActionEscortWaitDO_SC);
}
}   // namespace ns_init_ActionEscortWaitDO_SC

// @f4 0x142a59750  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureEscort {
extern float DEG_1_BGSProcedureEscort;
extern float DEG_15_BGSProcedureEscort;

void init_DEG_15_BGSProcedureEscort()
{
	DEG_15_BGSProcedureEscort = 15.0f * DEG_1_BGSProcedureEscort;
}
}   // namespace ns_init_DEG_15_BGSProcedureEscort

// @f4 0x142a59770  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BGSProcedureEscort;
extern float DEG_1_BGSProcedureEscort;

void init_DEG_1_BGSProcedureEscort()
{
    DEG_1_BGSProcedureEscort = DEG_TO_RAD_BGSProcedureEscort;
}

// @f4 0x142a59790  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureEscort[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureEscort()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureEscort, 0);
}

// @f4 0x142a597a0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureEscort {
extern float fHk2BSScaleSC_BGSProcedureEscort;
extern float fBS2HkScaleSC_BGSProcedureEscort;

void init_bhkConvert_fBS2HkScaleSC_BGSProcedureEscort()
{
    fBS2HkScaleSC_BGSProcedureEscort = 1.0f / fHk2BSScaleSC_BGSProcedureEscort;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureEscort

// @f4 0x142a597c0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureEscort {
extern float DEG_15_BGSProcedureEscort;
extern float fMaxAngleToConsiderForwardC_BGSProcedureEscort;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureEscort()
{
    fMaxAngleToConsiderForwardC_BGSProcedureEscort = DEG_15_BGSProcedureEscort;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureEscort

// @f4 0x142a597e0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureEscort {
extern float DEG_15_BGSProcedureEscort;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureEscort;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureEscort()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureEscort = DEG_15_BGSProcedureEscort;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureEscort

// @f4 0x142a59800  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureEscort {
extern float DEG_1_BGSProcedureEscort;
extern float fSmallAngleS_BGSProcedureEscort;

void init_Movement_Constants_fSmallAngleS_BGSProcedureEscort()
{
    fSmallAngleS_BGSProcedureEscort = DEG_1_BGSProcedureEscort;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureEscort

// @f4 0x142a59820  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureEscort {
extern float DEG_1_BGSProcedureEscort;
extern float fSmallAngleSpeedS_BGSProcedureEscort;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureEscort()
{
    fSmallAngleSpeedS_BGSProcedureEscort = DEG_1_BGSProcedureEscort;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureEscort

// @f4 0x142a59840  shared/ai/BGSProcedureEscort.cpp:88
namespace ns_init_kProcedureEscortParamTypes {
// Fills the parameter table of a package procedure (NumberToEscort, Destination, EscortWaitDist, ...): each entry pairs a
// parameter name with the shared type check for its data type (a function-local static, constructed
// once and destroyed at exit).

// The type check of one package data type (BGSPackageDataTypeCheck<T>).  src: RTTI
struct PackageDataTypeCheck
{
    const void* vtable;
};

// One parameter of the table.
struct PackageDataParam
{
    const char* name;                    // 0x00
    PackageDataTypeCheck* typeCheck;     // 0x08
    bool unk10;                          // 0x10
};

extern const char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;   // BGSPackageDataTypeCheck<BGSPackageDataBool> vtable  src: RTTI
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();
extern const char BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;   // BGSPackageDataTypeCheck<BGSPackageDataFloat> vtable  src: RTTI
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat;
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat();
extern const char BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_vftable;   // BGSPackageDataTypeCheck<BGSPackageDataInt> vtable  src: RTTI
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt;
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt();
extern const char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataObjectList_vftable;   // BGSPackageDataTypeCheck<IAITarget> vtable  src: RTTI
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_IAITarget;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataObjectList;
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataObjectList();
extern const char BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;   // BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle> vtable  src: RTTI
extern PackageDataTypeCheck BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();
extern PackageDataParam kProcedureEscortParamTypes[17];

int atexit_atonexit(void (*function)());

void init_kProcedureEscortParamTypes()
{
    if (!(BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataObjectList & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataObjectList |= 1;
        BGSPackageDataTypeCheck_Instance_IAITarget.vtable = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataObjectList_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataObjectList);
    }
    kProcedureEscortParamTypes[0].typeCheck = &BGSPackageDataTypeCheck_Instance_IAITarget;
    kProcedureEscortParamTypes[0].unk10 = true;
    kProcedureEscortParamTypes[1].name = "NumberToEscort";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataInt |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataInt.vtable = &BGSPackageDataTypeCheck_BGSPackageDataInt_BGSPackageDataInt_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataInt);
    }
    kProcedureEscortParamTypes[1].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataInt;
    kProcedureEscortParamTypes[1].unk10 = true;
    kProcedureEscortParamTypes[2].name = "Destination";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation.vtable = &BGSPackageDataTypeCheck_vftable_BGSPackageDataLocation;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureEscortParamTypes[2].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureEscortParamTypes[2].unk10 = true;
    kProcedureEscortParamTypes[3].name = "EscortWaitDist";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureEscortParamTypes[3].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureEscortParamTypes[3].unk10 = true;
    kProcedureEscortParamTypes[4].name = "FollowMinDist";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureEscortParamTypes[4].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureEscortParamTypes[4].unk10 = true;
    kProcedureEscortParamTypes[5].name = "FollowMaxDist";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureEscortParamTypes[5].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureEscortParamTypes[5].unk10 = true;
    kProcedureEscortParamTypes[6].name = "RideHorseIfPossible";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureEscortParamTypes[6].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureEscortParamTypes[6].unk10 = false;
    kProcedureEscortParamTypes[7].name = "PreferPreferredPath";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureEscortParamTypes[7].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureEscortParamTypes[7].unk10 = false;
    kProcedureEscortParamTypes[8].name = "RunIfBehindDist";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureEscortParamTypes[8].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureEscortParamTypes[8].unk10 = false;
    kProcedureEscortParamTypes[9].name = "Meander";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool.vtable = &BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    kProcedureEscortParamTypes[9].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
    kProcedureEscortParamTypes[9].unk10 = false;
    kProcedureEscortParamTypes[10].name = "MeanderMinAmplitude";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureEscortParamTypes[10].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureEscortParamTypes[10].unk10 = false;
    kProcedureEscortParamTypes[11].name = "MeanderMaxAmplitude";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureEscortParamTypes[11].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureEscortParamTypes[11].unk10 = false;
    kProcedureEscortParamTypes[12].name = "MeanderMinWavelength";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureEscortParamTypes[12].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureEscortParamTypes[12].unk10 = false;
    kProcedureEscortParamTypes[13].name = "MeanderMaxWavelength";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureEscortParamTypes[13].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureEscortParamTypes[13].unk10 = false;
    kProcedureEscortParamTypes[14].name = "SlowDownDist";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureEscortParamTypes[14].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureEscortParamTypes[14].unk10 = false;
    kProcedureEscortParamTypes[15].name = "WaitAnimRepeatDelayMin";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureEscortParamTypes[15].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureEscortParamTypes[15].unk10 = false;
    kProcedureEscortParamTypes[16].name = "WaitAnimRepeatDelayMax";
    if (!(BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat & 1))
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataFloat |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat.vtable = &BGSPackageDataTypeCheck_BGSPackageDataFloat_BGSPackageDataFloat_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat);
    }
    kProcedureEscortParamTypes[16].typeCheck = &BGSPackageDataTypeCheck_Instance_BGSPackageDataFloat;
    kProcedureEscortParamTypes[16].unk10 = false;
}
}   // namespace ns_init_kProcedureEscortParamTypes

// @f4 0x142a59d20  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureEscort {
extern float fBS2HkScaleSC_BGSProcedureEscort;
extern float vBS2HkScaleSC_BGSProcedureEscort;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureEscort;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureEscort;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureEscort()
{
	vBS2HkScaleSC_BGSProcedureEscort = fBS2HkScaleSC_BGSProcedureEscort;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureEscort = fBS2HkScaleSC_BGSProcedureEscort;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureEscort = fBS2HkScaleSC_BGSProcedureEscort;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureEscort

// @f4 0x142a59d50  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BGSProcedureEscort;
extern float vHk2BSScaleSC_BGSProcedureEscort;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureEscort;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureEscort;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureEscort()
{
	vHk2BSScaleSC_BGSProcedureEscort = fHk2BSScaleSC_BGSProcedureEscort;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureEscort = fHk2BSScaleSC_BGSProcedureEscort;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureEscort = fHk2BSScaleSC_BGSProcedureEscort;
}

// @f4 0x142bb9a40
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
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

// @f4 0x142bb9aa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEscort {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEscort()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureEscort

// @f4 0x142bb9ab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureEscort {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureEscort()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureEscort

// @f4 0x142bb9ac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEscort {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEscort()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureEscort

// @f4 0x142bb9ad0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEscort {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEscort()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureEscort

// @f4 0x142bb9ae0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureEscort {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureEscort()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureEscort

// @f4 0x142bb9af0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureEscort {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureEscort()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureEscort

// @f4 0x142bb9b00
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureDoneParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureEscort() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }

// @f4 0x142bb9b10
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSProcedureEscort {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSProcedureTyped<BGSProcedureBase,&kProcedureEscortParamTypes>::ProcedureTypeName'

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSProcedureEscort() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureEscortParamTypes_BGSProcedureEscort

// @f4 0x142bb9b20
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEscort {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEscort() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureEscort

// @f4 0x142bb9b30
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSProcedureEscort {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureEscortExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureEscortExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSProcedureEscort() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureEscortExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureEscortExecState_BGSProcedureEscort

// @f4 0x142bb9b40
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEscort {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEscort() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureEscort

// @f4 0x142bb9b50
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort

// @f4 0x142bb9b60
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEscort {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEscort() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureEscort

// @f4 0x142bb9b70
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort

// @f4 0x142bb9b80
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureEscort() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }

// @f4 0x142bb9b90
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEscort {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEscort() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureEscort

// @f4 0x142bb9ba0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEscort {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEscort() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureEscort

// @f4 0x142bb9bb0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureEscort

// @f4 0x142bb9bc0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEscort {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEscort() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureEscort

// @f4 0x142bb9bd0
namespace ns_atexit_ActionEscortWaitDO_SC {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'ActionEscortWaitDO_SC'

extern char ActionEscortWaitDO_SC;
void BGSDefaultObject_dtor(void *object);

void atexit_ActionEscortWaitDO_SC() { BGSDefaultObject_dtor(&ActionEscortWaitDO_SC); }
}   // namespace ns_atexit_ActionEscortWaitDO_SC

// @f4 0x142bb9be0
namespace ns_atexit_BGSProcedureEscort_InitSDM_autoRegBGSProcedureEscort {
// Same code as 0x141b0f540 (matched). Original: dynamic atexit destructor for 'BGSProcedureEscort::InitSDM::autoRegBGSProcedureEscort'

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureEscort;

void atexit_BGSProcedureEscort_InitSDM_autoRegBGSProcedureEscort()
{
    autoRegBGSProcedureEscort = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureEscort_InitSDM_autoRegBGSProcedureEscort
