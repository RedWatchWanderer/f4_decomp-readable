// Functions of shared/ai/BGSProcedureSleep in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDCTOR_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include "Actor.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include "shared/BGSProcedureParamInfo.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/IAIWorldLocationHandle.h"
#include "shared/IPackageData.h"
#include "shared/IProcedure.h"
#include "shared/IProcedureTreeExecState.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "BSFixedString.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "TESForm.h"
#include "shared/BGSPackageDataList.h"
#include "shared/BGSTypedItem.h"
#include "shared/RefCountedObject.h"
#include "shared/IAIWorldLocation.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "shared/IBSTCreator.h"
#include "AITimeStamp.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "types/IAITarget.h"
#include "TESObjectREFR.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/PathingStreamLoadGame.h"
#include "enums/BSContainer.h"
#include "types/BGSProcedureActivateExecState.h"
#include "AIProcess.h"
#include "layout/BGSProcessContext.h"
#include "layout/BGSProcessParams.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/HandleListHead_HandleList.h"
#include "BSTCreateFactory.h"
#include "NewOverloads.h"
#include "MemoryManager.h"
#include "BSTSmartPointer.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x1406febf0  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureSleep_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}

// @f4 0x1406fec10  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureSleep_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* arEntry);
};

bool HolderStub::BGSProcedureSleep_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* arEntry)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (arEntry->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(arEntry);

    return *this->slot == 0;
}

// @f4 0x1406fec50  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureSleep_lambda_3917b636_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}

// @f4 0x1406fec60  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureSleep_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureSleep_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BGSProcedureSleep_lambda_3917b636_operator_call

// @f4 0x1406fecb0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureSleep_lambda_4b841932_operator_call {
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
bool BGSProcedureSleep_lambda_4b841932_operator_call(void* unused, Record** aHandle)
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
}   // namespace ns_BGSProcedureSleep_lambda_4b841932_operator_call

// @f4 0x1406fed20  shared/ai/BGSProcedureSleep.cpp:95
namespace ns_BGSProcedureSit_CreateExecState {
// addr: 0x1406fed20
// src: public symbol name, PC_PDB_2019 0x1406fed20
// BGSProcedureLock::CreateExecState

class LocalBGSLoadGameBuffer;
class IProcedureTreeExecState;

// BSFixedString::BSFixedString
void BSFixedString_ctor(void* apString) throw();
// BSFixedString::~BSFixedString
void BSFixedString_dtor(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(LocalBGSLoadGameBuffer* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void BGSLoadGameBuffer_LoadStringA_BSFixedString(LocalBGSLoadGameBuffer* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void BSCRC32_GenerateCRC_uint64(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

struct LocalIBSTCreator
{
    virtual void Unk00();
    virtual IProcedureTreeExecState* Create() const throw();
};

struct FactoryEntry
{
    BSFixedString key;
    LocalIBSTCreator* value;
    FactoryEntry* next;
};

class LocalBSTFactoryManager
{
public:
    const FactoryEntry* FindEntry(const BSFixedString& arKey, unsigned int& uiHash) const
    {
        BSCRC32_GenerateCRC_uint64(uiHash, (unsigned __int64)arKey.pData, 0);
        const FactoryEntry* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.pData == arKey.pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IProcedureTreeExecState() throw();

extern BSFixedString BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;

struct BGSProcedureSit { void* pad[7]; IProcedureTreeExecState* BGSProcedureSit_CreateExecState(); };
IProcedureTreeExecState* BGSProcedureSit::BGSProcedureSit_CreateExecState()
{
    unsigned int uiHash;
    IProcedureTreeExecState* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().FindEntry(BGSTypedItem_TypeName_BGSProcedureSitSleepExecState, uiHash);
    if (pEntry)
    {
        LocalIBSTCreator* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace ns_BGSProcedureSit_CreateExecState

// @f4 0x1406fedc0  shared/ai/BGSProcedureSleep.cpp:104
namespace ns_BGSProcedureSit_ValidateExecState {
class BGSProcedureSit;
struct Result
{
    void* unknown000;
};

struct IProcedureTreeExecState
{
    virtual void unknown000();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual Result* QType();
};

extern void* BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;

bool BGSProcedureSit_ValidateExecState(const BGSProcedureSit* context, IProcedureTreeExecState* arState)
{
    Result* result = arState->QType();
    return result->unknown000 == BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;
}
}   // namespace ns_BGSProcedureSit_ValidateExecState

// @f4 0x1406ff200  shared/ai/BGSProcedureSleep.cpp:115
namespace ns_BGSProcedureSit_InitExecState {
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    void Destroy() { delete this; }
    volatile long m_refCount;
};
class TESFile;
class BGSPackageDataValidationContext;

class TESPackage {
public:
    BGSPackageDataList* GetPackageData() const { return packageData; }
private:
    virtual ~TESPackage();
    uint32_t formFlags;
    uint32_t formID;
    BGSPackageDataList* packageData;
};

template <class T, class RefCount> class BSTSmartPointer { T* object; };
struct BSTSmartPointerIntrusiveRefCount;

class BGSProcedureSitSleepExecState : public BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState> {
public:
    IAITarget* target;
    IProcedureTreeExecState* subProcedureState;
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount> pathRequest;
    bool sleep;
};

class BGSProcessContext {
public:
    TESPackage* package;
    IProcedureTreeExecState* rExecState;
};

void* PackageDataArray_GetAt(void* parameters, unsigned int index, void* packageData);

class BGSProcedureBase : public IProcedure {
protected:
    template <class T> T* GetParam(BGSProcessContext& context, unsigned int index) const
    {
        return static_cast<T*>(static_cast<IPackageData*>(PackageDataArray_GetAt(
            const_cast<ParameterArray*>(&parameters), index, context.package->GetPackageData())));
    }

private:
    class ParameterArray : private BSTArrayHeapAllocator, private BSTArrayBase {
        bool usesPackageDataIDs;
    };
    ParameterArray parameters;
};

extern const BGSProcedureParamInfo kProcedureSitParamTypes[];
template <class Base, const BGSProcedureParamInfo* Parameters> class BGSProcedureTyped : public Base {};
class BGSProcedureSit : public BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes> {
public:
    virtual void InitExecState(BGSProcessContext& context) const;
};

// src: PC_PDB_2019 0x1406ff200
void BGSProcedureSit::InitExecState(BGSProcessContext& arContext) const
{
    BGSProcedureSitSleepExecState& state = static_cast<BGSProcedureSitSleepExecState&>(*arContext.rExecState);
    if (!state.target) {
        state.target = GetParam<IAITarget>(arContext, 0);
        state.sleep = false;
    }
}
}   // namespace ns_BGSProcedureSit_InitExecState

// @f4 0x1406ff460  shared/ai/BGSProcedureSleep.cpp:356
namespace ns_BGSProcedureSit_Process {
// BGSProcedureSit::Process  // src: PDB 1.10.155
// Resolves the furniture target once, then lets the sleep state's processing level do the work.

struct BGSProcedureActivateExecState;
struct TESQuest;

// src: PDB 1.10.155
struct BGSProcessParams
{
    Actor* rProcessingActor;
    TESQuest* pQuest;
    BGSPackageDataList* PackageData;
};

// src: PDB 1.10.155
struct BGSProcessContext
{
    BGSProcessParams* rParams;
    IProcedureTreeExecState* rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;
};

// src: PDB 1.10.155
class BSPathingRequest;
struct BGSProcedureSitSleepExecState
{
    void* __vftable;
    IAITarget* pFurniture;
    BGSProcedureActivateExecState* pActivateExecState;
    BSPathingRequest* spPathRequest;
    bool bSleep;
    bool bIgnoreReservations;
};

// src: PDB 1.10.155
struct ParameterArray
{
    void* pArray;
};

// src: PDB 1.10.155
enum PROCESS_TYPE
{
    PROCESS_TYPE_NONE = -1,
    PROCESS_TYPE_HIGH = 0,
    PROCESS_TYPE_MIDDLE_HIGH = 1,
    PROCESS_TYPE_MIDDLE_LOW = 2,
    PROCESS_TYPE_LOW = 3,
    PROCESS_TYPE_COUNT = 4
};

// The procedure; only its embedded parameter array is used here.  src: PDB 1.10.155
struct BGSProcedureSit
{
    void* __vftable;
    ParameterArray Parameters;

    void Process(BGSProcessContext& arContext);
};

IPackageData* __fastcall BGSProcedureBase_ParameterArray_GetParam_2(ParameterArray* pParameters, unsigned int aiIndex,
                                       BGSPackageDataList* apPackageData); // BGSProcedureBase::ParameterArray::GetParam
PROCESS_TYPE __fastcall Actor_GetProcessLevel(Actor* apActor);                 // Actor::GetProcessLevel
void __fastcall BGSProcedureSitSleepExecState_ProcessHigh(BGSProcedureSitSleepExecState* rExecState,
                              BGSProcessContext* arContext);            // BGSProcedureSitSleepExecState::ProcessHigh
void __fastcall BGSProcedureSitSleepExecState_ProcessLow(BGSProcedureSitSleepExecState* rExecState,
                              BGSProcessContext* arContext);            // BGSProcedureSitSleepExecState::ProcessLow

void BGSProcedureSit::Process(BGSProcessContext& arContext)
{
    BGSProcedureSitSleepExecState* rsitSleepExecState = (BGSProcedureSitSleepExecState*)arContext.rExecState;
    if (rsitSleepExecState->pFurniture == nullptr)
    {
        BGSProcessParams* rParams = arContext.rParams;
        BGSPackageDataList* pPackageData = rParams->PackageData;
        IPackageData* pParam = BGSProcedureBase_ParameterArray_GetParam_2(&this->Parameters, 0, pPackageData);
        rsitSleepExecState->pFurniture = pParam != nullptr ? (IAITarget*)pParam : nullptr;
        rsitSleepExecState->bSleep = false;
    }

    Actor* rProcessingActor = arContext.rParams->rProcessingActor;
    if (rProcessingActor->pCurrentProcess != nullptr)
    {
        PROCESS_TYPE eProcessLevel = Actor_GetProcessLevel(rProcessingActor);
        if (eProcessLevel >= PROCESS_TYPE_HIGH)
        {
            if (eProcessLevel > PROCESS_TYPE_MIDDLE_HIGH)
            {
                if (eProcessLevel <= PROCESS_TYPE_LOW)
                    BGSProcedureSitSleepExecState_ProcessLow(rsitSleepExecState, &arContext);
            }
            else
            {
                BGSProcedureSitSleepExecState_ProcessHigh(rsitSleepExecState, &arContext);
            }
        }
    }
}
}   // namespace ns_BGSProcedureSit_Process

// @f4 0x1406ff640  shared/ai/BGSProcedureSleep.cpp:429
namespace ns_BGSProcedureSleep_CreateExecState {
// addr: 0x1406ff640
// src: public symbol name, PC_PDB_2019 0x1406ff640
// BGSProcedureLock::CreateExecState

class LocalBGSLoadGameBuffer;
class IProcedureTreeExecState;

// BSFixedString::BSFixedString
void BSFixedString_ctor(void* apString) throw();
// BSFixedString::~BSFixedString
void BSFixedString_dtor(void* apString) throw();
// BGSLoadGameBuffer::LoadDataEndian
void BGSLoadGameBuffer_LoadDataEndian(LocalBGSLoadGameBuffer* apBuffer, void* apData, unsigned int auiSize, unsigned int auiElementSize) throw();
// Reads a string from the save buffer.
void BGSLoadGameBuffer_LoadStringA_BSFixedString(LocalBGSLoadGameBuffer* apBuffer, void* apString) throw();
// BSCRC32::GenerateCRC
void BSCRC32_GenerateCRC_uint64(unsigned int& arHash, unsigned __int64 auiData, unsigned int auiSeed) throw();

struct LocalIBSTCreator
{
    virtual void Unk00();
    virtual IProcedureTreeExecState* Create() const throw();
};

struct FactoryEntry
{
    BSFixedString key;
    LocalIBSTCreator* value;
    FactoryEntry* next;
};

class LocalBSTFactoryManager
{
public:
    const FactoryEntry* FindEntry(const BSFixedString& arKey, unsigned int& uiHash) const
    {
        BSCRC32_GenerateCRC_uint64(uiHash, (unsigned __int64)arKey.pData, 0);
        const FactoryEntry* pEntry = 0;
        if (m_pTable)
        {
            pEntry = &m_pTable[uiHash & (m_uiCapacity - 1)];
            if (pEntry)
            {
                if (pEntry->next)
                {
                    do
                    {
                        if (pEntry->key.pData == arKey.pData)
                            return pEntry;
                        pEntry = pEntry->next;
                    }
                    while (pEntry && pEntry != m_pSentinel);
                    pEntry = 0;
                }
                else
                {
                    pEntry = 0;
                }
            }
        }
        return pEntry;
    }

    void* m_pUnk00;                         // +0x00
    unsigned int m_uiUnk08;                 // +0x08
    unsigned int m_uiCapacity;              // +0x0c
    void* m_pUnk10;                         // +0x10
    FactoryEntry* m_pSentinel;    // +0x18
    char m_Entries[0x1800];                 // +0x20
    FactoryEntry* m_pTable;       // +0x1820
};

// BSTSingletonImplicit<BSTFactoryManager<BSFixedString,IBSTCreator<IProcedureTreeExecState>,256,BSTSingletonImplicit>>::QInstance
LocalBSTFactoryManager& BSTSingletonImplicit_QInstance_IProcedureTreeExecState() throw();

extern BSFixedString BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;

struct BGSProcedureSleep { void* pad[7]; IProcedureTreeExecState* BGSProcedureSleep_CreateExecState(); };
IProcedureTreeExecState* BGSProcedureSleep::BGSProcedureSleep_CreateExecState()
{
    unsigned int uiHash;
    IProcedureTreeExecState* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().FindEntry(BGSTypedItem_TypeName_BGSProcedureSitSleepExecState, uiHash);
    if (pEntry)
    {
        LocalIBSTCreator* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace ns_BGSProcedureSleep_CreateExecState

// @f4 0x1406ff6e0  shared/ai/BGSProcedureSleep.cpp:438
namespace ns_BGSProcedureSleep_ValidateExecState {
class BGSProcedureSleep;
struct Result
{
    void* unknown000;
};

struct IProcedureTreeExecState
{
    virtual void unknown000();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual Result* QType();
};

extern void* BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;

bool BGSProcedureSleep_ValidateExecState(const BGSProcedureSleep* context, IProcedureTreeExecState* arState)
{
    Result* result = arState->QType();
    return result->unknown000 == BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;
}
}   // namespace ns_BGSProcedureSleep_ValidateExecState

// @f4 0x1406ffb30  shared/ai/BGSProcedureSleep.cpp:449
namespace ns_BGSProcedureSleep_InitExecState {
// The first base of a procedure object.
struct ProcedureHeader {
    uint64_t unk00;
};

// The tree part of a procedure object, which can produce its counterpart for a target.
struct ProcedureTreeItem {
    ProcedureTreeItem* BGSProcedureBase_ParameterArray_GetParam_2(void* parent, void* target);
};

class BGSProcedureSleep;

struct ProcedureState {
    uint64_t unk00;
    BGSProcedureSleep* instance;
    uint64_t unk10;
    uint64_t unk18;
    bool instanceCreated;
};

struct BGSProcessParams {
    uint64_t rProcessingActor;
    uint64_t pQuest;
    void* PackageData;
};

struct BGSProcessContext {
    BGSProcessParams* rParams;
    ProcedureState* rExecState;
};

// The sleep procedure.  src: RTTI (the class owning this virtual function)
class BGSProcedureSleep : public ProcedureHeader, public ProcedureTreeItem {
public:
    void InitExecState(BGSProcessContext& context);
};

// Makes sure the context's state has its procedure instance: creates it for the owner's target when it is missing.
void BGSProcedureSleep::InitExecState(BGSProcessContext& arContext)
{
    ProcedureState* rsitSleepExecState = arContext.rExecState;
    if (!rsitSleepExecState->instance) {
        void* target = arContext.rParams->PackageData;
        rsitSleepExecState->instance = static_cast<BGSProcedureSleep*>(BGSProcedureBase_ParameterArray_GetParam_2(0, target));
        rsitSleepExecState->instanceCreated = true;
    }
}
}   // namespace ns_BGSProcedureSleep_InitExecState

// @f4 0x1406ffb80  shared/ai/BGSProcedureSleep.cpp:473
namespace ns_BGSProcedureSleep_InitActorLocation {
class BGSProcedureSleep;
extern "C" void* BGSProcedureBase_ParameterArray_GetParam_2(void* self, uint64_t key, void* arg);
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialTarget(void* self, void* arg);

extern "C" void BGSProcedureSleep_InitActorLocation(void* self, layout::BGSProcessContext* arContext, void* arVisitor)
{
    layout::BGSProcessParams* vtable = reinterpret_cast<layout::BGSProcessParams*>(arContext->rParams);
    void* arg = vtable->PackageData;
    void* result = BGSProcedureBase_ParameterArray_GetParam_2(reinterpret_cast<uint8_t*>(self) + 8, 0, arg);
    if (result != nullptr) {
        void* obj = reinterpret_cast<uint8_t*>(result) - 8;
        if (obj != nullptr) {
            BGSVisitProceduresInitActorLocation_SetInitialTarget(arVisitor, obj);
        }
    }
}
}   // namespace ns_BGSProcedureSleep_InitActorLocation

// @f4 0x1406ffbe0  shared/ai/BGSProcedureSleep.cpp:644
namespace ns_BGSProcedureSleep_Process {
// src: PC_PDB_2019 0x1406ffbe0 (declaration types; members are read and written at byte offsets)

uint64_t Actor_GetProcessLevel();
uint8_t* BGSProcedureBase_ParameterArray_GetParam_2(uint8_t*, uint32_t, uint8_t*);
void BGSProcedureSitSleepExecState_ProcessHigh(uint8_t*, layout::BGSProcessContext*);
void BGSProcedureSitSleepExecState_ProcessLow(uint8_t*, layout::BGSProcessContext*);

void BGSProcedureSleep_Process(uint8_t* self, layout::BGSProcessContext* arContext)
{
    uint8_t* v0;
    layout::BGSProcessParams* t1;
    BGSPackageDataList* t2;
    uint8_t* param;
    uint64_t processLevel;
    IProcedureTreeExecState* t0 = arContext->rExecState;
    if (*(uint64_t*)((uint8_t*)t0 + 0x8) == (uint64_t)0) {
        t1 = reinterpret_cast<layout::BGSProcessParams*>(arContext->rParams);
        t2 = t1->PackageData;
        param = BGSProcedureBase_ParameterArray_GetParam_2((uint8_t*)((uint64_t)self + (uint64_t)8), 0, (uint8_t*)t2);
        if ((uint64_t)param != (uint64_t)0) {
            v0 = (uint8_t*)((uint64_t)param + 0xfffffffffffffff8ull);
        } else {
            v0 = 0;
        }
        *(uint64_t*)((uint8_t*)t0 + 0x8) = (uint64_t)v0;
        *((uint8_t*)t0 + 0x20) = (uint8_t)0x1;
    }
    if (reinterpret_cast<layout::BGSProcessParams*>(arContext->rParams)->rProcessingActor->pCurrentProcess != (uint64_t)0) {
        processLevel = Actor_GetProcessLevel();
        if ((int32_t)processLevel >= 0) {
            if ((int32_t)processLevel > 1) {
                if ((int32_t)processLevel <= 3) {
                    BGSProcedureSitSleepExecState_ProcessLow((uint8_t*)t0, arContext);
                    return;
                } else {
                    return;
                }
            } else {
                BGSProcedureSitSleepExecState_ProcessHigh((uint8_t*)t0, arContext);
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace ns_BGSProcedureSleep_Process

// @f4 0x1406ffda0  shared/ai/BGSProcedureSleep.cpp:1117
namespace ns_BGSProcedureSitSleepExecState_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct BGSProcedureSitSleepExecState { virtual ~BGSProcedureSitSleepExecState(); W<unsigned __int64> pFurniture; W<unsigned __int64> pActivateExecState; W<unsigned __int64> spPathRequest; W<unsigned char> bSleep; W<unsigned char> bIgnoreReservations; BGSProcedureSitSleepExecState(); };
// src: RTTI
BGSProcedureSitSleepExecState::BGSProcedureSitSleepExecState() : pFurniture(0), pActivateExecState(0), spPathRequest(0), bSleep(1), bIgnoreReservations(0) {}
}   // namespace ns_BGSProcedureSitSleepExecState_ctor

// @f4 0x1406ffdd0  shared/ai/BGSProcedureSleep.cpp:1122
namespace ns_BGSProcedureSitSleepExecState_InitSit {
class IAITarget;
struct BGSProcedureSitSleepExecState;
struct BGSProcedureActivateExecState;
struct Object3;
struct BSPathingRequest;

struct BGSProcedureSitSleepExecState
{
    uint8_t pad0[0x8];
    void* pFurniture; // +0x8
    BGSProcedureActivateExecState* pActivateExecState; // +0x10
    BSPathingRequest* spPathRequest; // +0x18
    uint8_t bSleep;
    uint8_t bIgnoreReservations; // +0x20
    void InitSit(IAITarget* apArg2);
};

struct BGSProcedureActivateExecState
{
    virtual void vf0();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void* QType(void*);
};

struct Object3
{
    virtual void vf0();
    virtual void Create();
    virtual void* Destroy(void*);
};

struct BSPathingRequest
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};

Object3* BSTFactoryManager_GetFactory_IProcedureTreeExecState(void*, void*);
void* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();

void BGSProcedureSitSleepExecState::InitSit(IAITarget* apFurniture)
{
    void* value6 = pActivateExecState;
    if (pActivateExecState != 0)
    {
        void* value = pActivateExecState;
        void* result = pActivateExecState->QType(apFurniture);
        void* result2 = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
        Object3* result3 = BSTFactoryManager_GetFactory_IProcedureTreeExecState(result2, result);
        if (result3 != 0)
        {
            result3->Destroy(value);
        }
        value6 = value;
    }
    pFurniture = apFurniture;
    (&pActivateExecState)[0] = 0;
    if (spPathRequest != 0)
    {
        BSPathingRequest* value7 = spPathRequest;
        spPathRequest = 0;
        if (_InterlockedDecrement((long*)&value7->uiRefCount) == 0)
        {
            value7->vf0(1);
            bSleep = 0x0; bIgnoreReservations = 0x0;
            return;
        }
    }
    bSleep = 0x0; bIgnoreReservations = 0x0;
}
}   // namespace ns_BGSProcedureSitSleepExecState_InitSit

// @f4 0x1406ffe80  shared/ai/BGSProcedureSleep.cpp:1135
namespace ns_BGSProcedureSitSleepExecState_InitSleep {
class IAITarget;
struct Owner;
void* ScatterTableFindValue(Owner* owner, const uint64_t& key);
Owner* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();

class BGSProcedureActivateExecState
{
public:
    virtual void Slot00();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual const uint64_t& QType();  // slot 5
};

class KeyedHandler
{
public:
    virtual void Slot00();
    virtual void Create();
    virtual void Destroy(BGSProcedureActivateExecState* object);  // slot 2
};

struct BSTSmartPointer_BSPathingRequest
{
    RefCountedObject* pPtr;

    void Reset()
    {
        RefCountedObject* current = pPtr;
        if (current)
        {
            pPtr = 0;
            if (_InterlockedDecrement(&current->refCount) == 0)
                delete current;
        }
    }
};

struct BGSProcedureSitSleepExecState
{
    void* unk00;              // 00
    void* pFurniture;              // 08
    BGSProcedureActivateExecState* pActivateExecState;      // 10
    BSTSmartPointer_BSPathingRequest spPathRequest;     // 18
    bool bSleep;               // 20
    bool bIgnoreReservations;               // 21

    void BGSProcedureSitSleepExecState_InitSleep(IAITarget* newOwner);
};

// Hands the held object back to its handler, then resets the slot for a new owner.
void BGSProcedureSitSleepExecState::BGSProcedureSitSleepExecState_InitSleep(IAITarget* apFurniture)
{
    BGSProcedureActivateExecState* current = pActivateExecState;
    if (current)
    {
        const uint64_t& key = current->QType();
        KeyedHandler* handler = static_cast<KeyedHandler*>(ScatterTableFindValue(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), key));
        if (handler)
            handler->Destroy(current);
    }
    pFurniture = apFurniture;
    pActivateExecState = 0;
    spPathRequest.Reset();
    bSleep = true;
    bIgnoreReservations = false;
}
}   // namespace ns_BGSProcedureSitSleepExecState_InitSleep

// @f4 0x1406fff20  shared/ai/BGSProcedureSleep.cpp:1151
namespace ns_BGSProcedureSitSleepExecState_SetExternalTarget {
class IAITarget;
extern "C" void BGSProcedureActivateExecState_SetExternalTarget(void* self, void* arg);
extern "C" void* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
extern "C" void* BSTFactoryManager_GetFactory_IProcedureTreeExecState(void* a, void* b);

struct BGSProcedureSitSleepExecState {
    uint8_t unk00[8];
    void* pFurniture;
    void* pActivateExecState;
};

extern "C" void BGSProcedureSitSleepExecState_SetExternalTarget(BGSProcedureSitSleepExecState* self, IAITarget* apFurniture)
{
    void* rdi = self->pActivateExecState;
    self->pFurniture = apFurniture;
    if (rdi != nullptr) {
        if (apFurniture != nullptr) {
            BGSProcedureActivateExecState_SetExternalTarget(rdi, apFurniture);
            return;
        }
        void* rbx = (void *)(&((BGSProcedureActivateExecState *)rdi)->QType());
        void* rax = BSTFactoryManager_GetFactory_IProcedureTreeExecState(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), rbx);
        if (rax != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(rax);
            reinterpret_cast<void(*)(void*, void*)>(vtbl2[2])(rax, rdi);
        }
        self->pActivateExecState = nullptr;
    }
}
}   // namespace ns_BGSProcedureSitSleepExecState_SetExternalTarget

// @f4 0x1406fffa0  shared/ai/BGSProcedureSleep.cpp:1176
namespace ns_BGSProcedureSitSleepExecState_SetPathRequest {
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();

    volatile long refCount;
};

template <class T>
struct SmartPointer {
    SmartPointer& operator=(const SmartPointer& other) {
        T* incoming = other.pPtr;
        T* old = pPtr;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            pPtr = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* pPtr;
};

struct Listener;
void BGSProcedureActivateExecState_SetPathRequest(Listener* listener, const SmartPointer<BSPathingRequest>* value);

struct BGSProcedureSitSleepExecState {
    void BGSProcedureSitSleepExecState_SetPathRequest(const SmartPointer<BSPathingRequest>* value);

    uint8_t unk00[0x10];
    Listener* pActivateExecState;
    SmartPointer<BSPathingRequest> spPathRequest;
};

// Stores value and notifies the listener.
void BGSProcedureSitSleepExecState::BGSProcedureSitSleepExecState_SetPathRequest(const SmartPointer<BSPathingRequest>* arNewPath) {
    spPathRequest = *arNewPath;
    if (pActivateExecState) {
        BGSProcedureActivateExecState_SetPathRequest(pActivateExecState, arNewPath);
    }
}
}   // namespace ns_BGSProcedureSitSleepExecState_SetPathRequest

// @f4 0x140700000  shared/ai/BGSProcedureSleep.cpp:1188
namespace ns_BGSProcedureSitSleepExecState_dtor {
// BGSProcedureSitSleepExecState_dtor: BGSProcedureSitSleepExecState destructor body. Stops the sit/sleep state,
// releases the furniture reference and unwinds to IProcedureTreeExecState.

struct ObjectRef
{
    ~ObjectRef() throw()
    {
        RefCountedObject* counted = object;
        if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
            delete counted;
        }
    }

    RefCountedObject* object;
};

class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState() throw() {}
};

class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    virtual ~BGSProcedureSitSleepExecState() throw()
    {
        BGSProcedureSitSleepExecState_RecycleChildren();
    }

    void BGSProcedureSitSleepExecState_RecycleChildren() throw();
    void BGSProcedureSitSleepExecState_dtor();

    unsigned char pad08[0x10];
    ObjectRef spPathRequest;
};

void BGSProcedureSitSleepExecState::BGSProcedureSitSleepExecState_dtor()
{
    this->BGSProcedureSitSleepExecState::~BGSProcedureSitSleepExecState();
}
}   // namespace ns_BGSProcedureSitSleepExecState_dtor

// @f4 0x140700050  shared/ai/BGSProcedureSleep.cpp:1198
namespace ns_BGSProcedureSitSleepExecState_RecycleChildren {
// Object with a virtual table; slot 0x28 yields the lookup key.
struct BGSProcedureActivateExecState;
struct KeyOwnerVtbl {
    char pad00[0x28];
    void* (*QType)(BGSProcedureActivateExecState* self);   // +0x28
};
struct BGSProcedureActivateExecState {
    KeyOwnerVtbl* vtbl;   // +0x00
};

// Entry returned by the lookup; slot 0x10 finishes it with the owner.
struct Entry;
struct EntryVtbl {
    char pad00[0x10];
    void (*Destroy)(Entry* self, BGSProcedureActivateExecState* owner);   // +0x10
};
struct Entry {
    EntryVtbl* vtbl;   // +0x00
};

// The manager whose current object is being dropped.  src: PDB 1.10.155 (name)
struct BGSProcedureSitSleepExecState {
    char     pad00[0x08];
    void*    pFurniture;    // +0x08
    BGSProcedureActivateExecState* pActivateExecState;   // +0x10
    char     pad18[0x08];
    uint8_t  bSleep;    // +0x20
};

void* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
Entry* BSTFactoryManager_GetFactory_IProcedureTreeExecState(void* map, void* key);

// Clears the manager's current object and unregisters it from the global
// table.  src: reasoned name
void BGSProcedureSitSleepExecState_RecycleChildren(BGSProcedureSitSleepExecState* self)
{
    BGSProcedureActivateExecState* owner = self->pActivateExecState;
    self->pFurniture = NULL;
    self->bSleep = 1;

    if (owner) {
        void* key = owner->vtbl->QType(owner);
        Entry* entry = BSTFactoryManager_GetFactory_IProcedureTreeExecState(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), key);
        if (entry)
            entry->vtbl->Destroy(entry, owner);
    }

    self->pActivateExecState = NULL;
}
}   // namespace ns_BGSProcedureSitSleepExecState_RecycleChildren

// @f4 0x1407000e0  shared/ai/BGSProcedureSleep.cpp:779
namespace ns_BGSProcedureSitSleepExecState_Process {
class BGSProcedureSitSleepExecState;
extern "C" int Actor_GetProcessLevel(void* self);
extern "C" void BGSProcedureSitSleepExecState_ProcessLow(void* self, void* arg);
extern "C" void BGSProcedureSitSleepExecState_ProcessHigh(void* self, void* arg);

extern "C" void BGSProcedureSitSleepExecState_Process(BGSProcedureSitSleepExecState* self, layout::BGSProcessContext* arContext)
{
    layout::BGSProcessParams* vtable = reinterpret_cast<layout::BGSProcessParams*>(arContext->rParams);
    Actor* ractor = vtable->rProcessingActor;
    if (ractor->pCurrentProcess == nullptr) {
        return;
    }
    int result = Actor_GetProcessLevel(ractor);
    if (result < 0) {
        return;
    }
    if (result > 1) {
        if (result > 3) {
            return;
        }
        BGSProcedureSitSleepExecState_ProcessLow(self, arContext);
        return;
    }
    BGSProcedureSitSleepExecState_ProcessHigh(self, arContext);
}
}   // namespace ns_BGSProcedureSitSleepExecState_Process

// @f4 0x140700150  shared/ai/BGSProcedureSleep.cpp:1055
namespace ns_BGSProcedureSitSleepExecState_SaveGame {
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    void Destroy() { delete this; }
    volatile long m_refCount;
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
    virtual void DoWriteNumericID();
    // src: reasoned name (slot 12, writes a pathing request smart pointer)
    virtual void WriteRequest(const BSTSmartPointer<BSPathingRequest>& request);
};

// stand-in: the base of IAITarget ahead of its IPackageData part
class IAITargetBase
{
public:
    virtual ~IAITargetBase();
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    IProcedureTreeExecState* pProcedureExecState;          // 20
};

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void QType();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);   // slot 6
};

// src: PC_PDB_2019 (BSTEventSink<AttachReference::Event>)
class AttachReferenceEventSink
{
public:
    virtual ~AttachReferenceEventSink();
};

// src: PC_PDB_2019 (BSTEventSink<TESFurnitureEvent>)
class TESFurnitureEventSink
{
public:
    virtual ~TESFurnitureEventSink();
};

// src: PC_PDB_2019 (BGSProcedureActivateExecState)
class BGSProcedureActivateExecState : public IProcedureTreeExecState, public AttachReferenceEventSink, public TESFurnitureEventSink
{
public:
    // src: PC_PDB_2019 (BGSProcedureActivateExecState::ActivationCompletionInfo)
    struct ActivationCompletionInfo
    {
        void SaveGame(BGSSaveFormBuffer* buffer);
    };

    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    uint8_t DeferredPathHelper[0x30 - 0x18];                // 18
    IAITarget* pActivateItem;                               // 30
    TESBoundObject* pActivateObject;                        // 38
    const IAIWorldLocation* pLocation;                      // 40
    BSTSmartPointer<BSPathingRequest> spRequest;            // 48
    ActivationCompletionInfo* pCompletionInfo;              // 50
    int32_t iNumToActivate;                                 // 58
    float fActivateAnimTimer;                               // 5c
    bool bActivateAnim;                                     // 60
    bool bLocationIsExactForFurniture;                      // 61
    bool bCheckedIfCanMaintainSpeedAtGoal;                  // 62
    bool bWalkingEnterFailed;                               // 63
    bool bFailedPathingToFurniture;                         // 64
};

// src: PC_PDB_2019 (BGSProcedureSitSleepExecState)
class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData);

    IAITarget* pFurniture;                                  // 08
    BGSProcedureActivateExecState* pActivateExecState;      // 10
    BSTSmartPointer<BSPathingRequest> spPathRequest;        // 18
    bool bSleep;                                            // 20
    bool bIgnoreReservations;                               // 21
};

// src: PC_PDB_2019 0x140700150
void BGSProcedureSitSleepExecState::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer, CustomActorPackageData* apCustomData)
{
    uint8_t uifurnDataUID = 0xff;
    if (apCustomData) {
        const BGSPackageDataList& rpackageData = apCustomData->PackageData;
        uifurnDataUID = rpackageData.GetUIDForData(pFurniture);
    }
    apSaveGameBuffer->Write(uifurnDataUID);
    apSaveGameBuffer->Write(bSleep);
    apSaveGameBuffer->Write(bIgnoreReservations);
    bool bactivateExecState = pActivateExecState != 0;
    apSaveGameBuffer->Write(bactivateExecState);
    if (bactivateExecState)
        pActivateExecState->SaveGame(apSaveGameBuffer, apCustomData);
}
}   // namespace ns_BGSProcedureSitSleepExecState_SaveGame

// @f4 0x140700260  shared/ai/BGSProcedureSleep.cpp:1077
namespace ns_BGSProcedureSitSleepExecState_LoadGame {
class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();
    void Destroy() { delete this; }
    volatile long m_refCount;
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

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// stand-in: the base of IAITarget ahead of its IPackageData part
class IAITargetBase
{
public:
    virtual ~IAITargetBase();
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    IProcedureTreeExecState* pProcedureExecState;          // 20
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
        BSCRC32::GenerateCRC(hash, (uint64_t)key.pData, 0);
        Entry* result = 0;
        if (m_entries) {
            Entry* entry = &m_entries[hash & (m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key.pData == key.pData) {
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

// src: PC_PDB_2019 (IProcedureTreeExecState)
class IProcedureTreeExecState
{
public:
    virtual ~IProcedureTreeExecState();
    virtual void CleanUp();
    virtual void RecycleChildren();
    virtual void GetDialogueTopicSelection();
    virtual void GetHoldPositionLocation();
    virtual void QType();
    virtual void SaveGame();
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);   // slot 7
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IProcedureTreeExecState>, 256, BSTSingletonImplicit> ProcedureTreeExecStateFactory;

extern const BSFixedString BGSTypedItem_TypeName_BGSProcedureActivateExecState;      // type name of the activate exec state

// src: RTTI (BGSProcedureActivateExecState)
class BGSProcedureActivateExecState : public IProcedureTreeExecState
{
};

// src: PC_PDB_2019 (BGSProcedureSitSleepExecState)
class BGSProcedureSitSleepExecState : public IProcedureTreeExecState
{
public:
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData);

    IAITarget* pFurniture;                                  // 08
    BGSProcedureActivateExecState* pActivateExecState;      // 10
    BSTSmartPointer<BSPathingRequest> spPathRequest;        // 18
    bool bSleep;                                            // 20
    bool bIgnoreReservations;                               // 21
};

// src: PC_PDB_2019 0x140700260
void BGSProcedureSitSleepExecState::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer, CustomActorPackageData* apCustomData)
{
    uint8_t uifurnDataUID = 0xff;
    apLoadGameBuffer->LoadDataEndian(&uifurnDataUID, sizeof(uifurnDataUID), sizeof(uifurnDataUID));
    pFurniture = 0;
    if (apCustomData)
        pFurniture = static_cast<IAITarget*>(apCustomData->PackageData.GetByUID(uifurnDataUID));
    apLoadGameBuffer->LoadDataEndian(&bSleep, sizeof(bSleep), sizeof(bSleep));
    if (apLoadGameBuffer->GetVersion() >= 0x29)
        apLoadGameBuffer->LoadDataEndian(&bIgnoreReservations, sizeof(bIgnoreReservations), sizeof(bIgnoreReservations));
    bool buseActivateExecState;
    apLoadGameBuffer->LoadDataEndian(&buseActivateExecState, sizeof(buseActivateExecState), sizeof(buseActivateExecState));
    if (buseActivateExecState) {
        IProcedureTreeExecState* state = 0;
        IBSTCreator<IProcedureTreeExecState>* creator = BSTSingletonImplicit<ProcedureTreeExecStateFactory>::QInstance().GetCreator(BGSTypedItem_TypeName_BGSProcedureActivateExecState);
        if (creator)
            state = creator->Create();
        pActivateExecState = static_cast<BGSProcedureActivateExecState*>(state);
        pActivateExecState->LoadGame(apLoadGameBuffer, apCustomData);
    }
}
}   // namespace ns_BGSProcedureSitSleepExecState_LoadGame

// @f4 0x1407003c0  shared/ai/BGSProcedureSleep.cpp:1105
// src: RTTI
__int64 BGSProcedureSitSleepExecState_SetExternalTarget(void*, void*);

// src: RTTI
class BGSProcedureSitSleepExecState
{
public:
    IAITarget* pFurniture;

    virtual __int64 InitLoadGame();
};

__int64 BGSProcedureSitSleepExecState::InitLoadGame()
{
    return BGSProcedureSitSleepExecState_SetExternalTarget(this, pFurniture);
}

// @f4 0x140701000  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureSleep_lambda_4ff4e78f_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureSleep_lambda_4ff4e78f_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSleep_lambda_4ff4e78f_operator_call

// @f4 0x140701030  game/ai/AIProcess.h:1395
namespace ns_BGSProcedureSleep_lambda_5a40a908_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureSleep_lambda_5a40a908_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSleep_lambda_5a40a908_operator_call

// @f4 0x140701050  shared/ai/BGSProcedureSleep.cpp:1210
namespace ns_UnitTestBGSProcedureSitSleep {
// An object made by a factory (deleted through its virtual destructor).
class IProcedure {
public:
    virtual ~IProcedure();
};

// A factory filed in the registry: slot 1 makes an object.
class D1050Factory {
public:
    virtual void Unk00();
    virtual IProcedure* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr {
    const void* Key;            // 00
    D1050Factory* Value;      // 08
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* pNext;           // 10
};

// The factory registry.
struct BSTFactoryManager {
    char unk0000[0x0C];          // 0000
    uint32_t Factories_uiSize;           // 000C
    char unk0010[0x08];          // 0010
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* Factories_pTerminator;        // 0018
    char unk0020[0x1800];        // 0020
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* Factories_pTable;         // 1820
};

extern void* BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes;   // the first registered type name (pooled text)
extern void* BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes;   // the second registered type name (pooled text)

BSTFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();                                        // the factory registry
void BSCRC32_GenerateCRC_uint64(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

// The registry entry filed under a key, or NULL.
__forceinline BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* D1050Find(BSTFactoryManager* registry, void* const& key)
{
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* entries = registry->Factories_pTable;
    if (entries) {
        BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* entry = &entries[hash & (registry->Factories_uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == key) {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != registry->Factories_pTerminator);
        }
    }
    return found;
}

// Makes an object through the factory registered under a name, or returns NULL.
__forceinline IProcedure* D1050Make(BSTFactoryManager* registry, void* const& name)
{
    IProcedure* object = NULL;
    BSTScatterTableEntry_BSFixedString_IBSTCreator_IProcedure__ptr* entry = D1050Find(registry, name);
    if (entry && entry->Value) {
        object = entry->Value->Create();
    }
    return object;
}

// src: PDB 1.10.155 (name) (touches two registered types).
// Makes and at once deletes one object of each of the two registered types.
void UnitTestBGSProcedureSitSleep()
{
    delete D1050Make(BSTSingletonImplicit_QInstance_IProcedure(), BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes);
    delete D1050Make(BSTSingletonImplicit_QInstance_IProcedure(), BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes);
}
}   // namespace ns_UnitTestBGSProcedureSitSleep

// @f4 0x140701190  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureSleep_lambda_2fcc54d8_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureSleep_lambda_2fcc54d8_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureSleep_lambda_2fcc54d8_operator_call

// @f4 0x140701210  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureSleep_lambda_43f76067_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureSleep_lambda_43f76067_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureSleep_lambda_43f76067_operator_call

// @f4 0x1407012c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureSleep_lambda_a4c30ab0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureSleep_lambda_a4c30ab0_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureSleep_lambda_a4c30ab0_operator_call

// @f4 0x1407012e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureSleep_lambda_a4c30ab0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureSleep_lambda_a4c30ab0_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureSleep_lambda_a4c30ab0_helper_func_cdecl

// @f4 0x140701330  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureSleep_lambda_c44ef9a0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureSleep_lambda_c44ef9a0_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureSleep_lambda_c44ef9a0_operator_call

// @f4 0x140701380  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureSleep_lambda_c44ef9a0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureSleep_lambda_c44ef9a0_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureSleep_lambda_c44ef9a0_helper_func_cdecl

// @f4 0x140701440  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureSleep_lambda_6e495837_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureSleep_lambda_6e495837_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSleep_lambda_6e495837_operator_call

// @f4 0x140701480  game/ai/AIProcess.h:1453
namespace ns_BGSProcedureSleep_lambda_b0376677_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureSleep_lambda_b0376677_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSleep_lambda_b0376677_operator_call

// @f4 0x1407014c0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureSleep_lambda_42c335c2_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureSleep_lambda_42c335c2_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureSleep_lambda_42c335c2_operator_call

// @f4 0x1407014f0  bssystem/BSTSmartPointer.h:224
namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest_PathingRequestFlyLand {
struct BSPathingRequest : public BSIntrusiveRefCounted
{
	virtual ~BSPathingRequest();
};

BSPathingRequest** BSTSmartPointer_operator_assign_BSPathingRequest_PathingRequestFlyLand(BSPathingRequest** apThis, BSPathingRequest* const* aRhs)
{
	BSPathingRequest* pNew = *aRhs;
	BSPathingRequest* ptmp = *apThis;
	*apThis = BSTSmartPointerIntrusiveRefCount<BSPathingRequest>::Acquire(pNew);
	if (ptmp && !ptmp->DecRef())
		delete ptmp;
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest_PathingRequestFlyLand

// @f4 0x140701ae0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureSitSleepExecState {
extern char IProcedureTreeExecState_vftable;

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureSitSleepExecState(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &IProcedureTreeExecState_vftable;

    if ((flags & 1) != 0)
    {
        operator delete(object);
    }

    return object;
}
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureSitSleepExecState

// @f4 0x140701c30
namespace ns_BGSProcedureSitSleepExecState_scalar_deleting_dtor {
extern "C" void BGSProcedureSitSleepExecState_RecycleChildren(void* self);
extern "C" void* BGSProcedureSitSleepExecState_vftable;
extern "C" void* IProcedureTreeExecState_vftable;

struct BSPathingRequest {
    void (__fastcall **vtable)(BSPathingRequest*, uint32_t);
    volatile long uiRefCount;
};

struct BGSProcedureSitSleepExecState {
    void* vtable;
    uint64_t pFurniture;
    uint64_t pActivateExecState;
    BSPathingRequest* spPathRequest;
};

extern "C" BGSProcedureSitSleepExecState* BGSProcedureSitSleepExecState_scalar_deleting_dtor(BGSProcedureSitSleepExecState* self, uint32_t flags)
{
    self->vtable = &BGSProcedureSitSleepExecState_vftable;
    BGSProcedureSitSleepExecState_RecycleChildren(self);
    BSPathingRequest* ref = self->spPathRequest;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->uiRefCount) == 0) {
            ref->vtable[0](ref, 1);
        }
    }
    self->vtable = &IProcedureTreeExecState_vftable;
    if (flags & 1) {
        operator delete(self);
    }
    return self;
}
}   // namespace ns_BGSProcedureSitSleepExecState_scalar_deleting_dtor

// @f4 0x140701fd0  shared/ai/BGSTypedItem.h:46
namespace ns_BGSTypedItem_BGSProcedureSitSleepExecState_IProcedureTreeExecState_QType {
class BSFixedString;
extern BSFixedString BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;

class BGSProcedureSitSleepExecState;
class IProcedureTreeExecState;

template <class Child, class Parent>
class BGSTypedItem;

template <>
class BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSTypedItem<BGSProcedureSitSleepExecState, IProcedureTreeExecState>::QType() const
{
    return BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;
}
}   // namespace ns_BGSTypedItem_BGSProcedureSitSleepExecState_IProcedureTreeExecState_QType

// @f4 0x140702000  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestFlyLand_Release {
struct PathingRequestFlyLand
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long uiRefCount;
};

void BSTSmartPointerIntrusiveRefCount_PathingRequestFlyLand_Release(PathingRequestFlyLand* apPtr)
{
	if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
		apPtr->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestFlyLand_Release

// @f4 0x140702020  shared/pathfinding/searches/PathingRequestFlyLand.h:108
namespace ns_PathingRequestFlyLand_SetLandingRef {
struct PathingRequestFlyLand
{
    void PathingRequestFlyLand_SetLandingRef(const uint32_t& value);

    uint8_t unk00[0x160];
    uint32_t hLandingRef; // 0x160
};

// Sets the value.
void PathingRequestFlyLand::PathingRequestFlyLand_SetLandingRef(const uint32_t& ahLandingRef)
{
    this->hLandingRef = ahLandingRef;
}
}   // namespace ns_PathingRequestFlyLand_SetLandingRef

// @f4 0x140702030  shared/pathfinding/searches/PathingRequestFlyLand.h:136
struct Obj {
    char m_pad[0x170];
    int eLandingType;
};

void PathingRequestFlyLand_SetLandingType(Obj* self, int aeLandingType) { self->eLandingType = aeLandingType; }

// @f4 0x142a5f9a0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSleep {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSleep();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSleep() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSleep);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSleep

// @f4 0x142a5f9d0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureSleep()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a5f9e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSleep {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSleep();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSleep()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSleep);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSleep

// @f4 0x142a5f9f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep

// @f4 0x142a5fa00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep

// @f4 0x142a5fa10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep

// @f4 0x142a5fa20  bsresource/bsresourcestreamer.h:162
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSleep();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSleep()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSleep);
}

// @f4 0x142a5fa30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep

// @f4 0x142a5fac0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureSleep {
extern unsigned char BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureSleep();

void init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureSleep);
}
}   // namespace ns_init_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureSleep

// @f4 0x142a5fae0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureSleep {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureActivateExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureSleep();

void init_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureActivateExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureSleep);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureSleep

// @f4 0x142a5fb00  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSleep {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSleep();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSleep);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSleep

// @f4 0x142a5fb20  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSleep {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureSitSleepExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSleep();

void init_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureSitSleepExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSleep);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSleep

// @f4 0x142a5fb40  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSleep {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSleep();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSleep);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSleep

// @f4 0x142a5fb60  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep

// @f4 0x142a5fb80  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSleep {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSleep();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSleep);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSleep

// @f4 0x142a5fba0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep

// @f4 0x142a5fbc0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSleep {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSleep();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSleep);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSleep

// @f4 0x142a5fbe0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSleep {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSleep();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSleep);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSleep

// @f4 0x142a5fc00  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSleep();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSleep);
}

// @f4 0x142a5fc20  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep

// @f4 0x142a5fc40  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSleep {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSleep();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSleep);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSleep

// @f4 0x142a5fc60  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedureSleep {
extern float DEG_1_BGSProcedureSleep;
extern float DEG_15_BGSProcedureSleep;

void init_DEG_15_BGSProcedureSleep()
{
	DEG_15_BGSProcedureSleep = 15.0f * DEG_1_BGSProcedureSleep;
}
}   // namespace ns_init_DEG_15_BGSProcedureSleep

// @f4 0x142a5fc80  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureSleep {
extern float DEG_TO_RAD_BGSProcedureSleep;
extern float DEG_1_BGSProcedureSleep;

void init_DEG_1_BGSProcedureSleep()
{
    DEG_1_BGSProcedureSleep = DEG_TO_RAD_BGSProcedureSleep;
}
}   // namespace ns_init_DEG_1_BGSProcedureSleep

// @f4 0x142a5fca0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureSleep[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureSleep()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureSleep, 0);
}

// @f4 0x142a5fcb0  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureSleep {
extern float fHk2BSScaleSC_BGSProcedureSleep;
extern float fBS2HkScaleSC_BGSProcedureSleep;

void init_bhkConvert_fBS2HkScaleSC_BGSProcedureSleep()
{
    fBS2HkScaleSC_BGSProcedureSleep = 1.0f / fHk2BSScaleSC_BGSProcedureSleep;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureSleep

// @f4 0x142a5fcd0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureSleep {
extern float DEG_15_BGSProcedureSleep;
extern float fMaxAngleToConsiderForwardC_BGSProcedureSleep;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureSleep()
{
    fMaxAngleToConsiderForwardC_BGSProcedureSleep = DEG_15_BGSProcedureSleep;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureSleep

// @f4 0x142a5fcf0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSleep {
extern float DEG_15_BGSProcedureSleep;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSleep;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSleep()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSleep = DEG_15_BGSProcedureSleep;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSleep

// @f4 0x142a5fd10  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureSleep {
extern float DEG_1_BGSProcedureSleep;
extern float fSmallAngleS_BGSProcedureSleep;

void init_Movement_Constants_fSmallAngleS_BGSProcedureSleep()
{
    fSmallAngleS_BGSProcedureSleep = DEG_1_BGSProcedureSleep;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureSleep

// @f4 0x142a5fd30  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureSleep {
extern float DEG_1_BGSProcedureSleep;
extern float fSmallAngleSpeedS_BGSProcedureSleep;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureSleep()
{
    fSmallAngleSpeedS_BGSProcedureSleep = DEG_1_BGSProcedureSleep;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureSleep

// @f4 0x142a5fd50  shared/ai/BGSProcedureSleep.cpp:59
namespace ns_init_kProcedureSitParamTypes {
extern int BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern unsigned char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable[];
extern unsigned char kProcedureSitParamTypes_0_bRequired;
extern void* kProcedureSitParamTypes_0_pTypeCheck;
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();

void init_kProcedureSitParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef |= 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureSitParamTypes_0_bRequired = 1;
    kProcedureSitParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
}
}   // namespace ns_init_kProcedureSitParamTypes

// @f4 0x142a5fda0  shared/ai/BGSProcedureSleep.cpp:393
namespace ns_init_kProcedureSleepParamTypes {
extern int BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern unsigned char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable[];
extern unsigned char kProcedureSleepParamTypes_0_bRequired;
extern void* kProcedureSleepParamTypes_0_pTypeCheck;
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();

void init_kProcedureSleepParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef |= 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureSleepParamTypes_0_bRequired = 1;
    kProcedureSleepParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
}
}   // namespace ns_init_kProcedureSleepParamTypes

// @f4 0x142a5fdf0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureSleep {
extern float fBS2HkScaleSC_BGSProcedureSleep;
extern float vBS2HkScaleSC_BGSProcedureSleep;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureSleep;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureSleep;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureSleep()
{
	vBS2HkScaleSC_BGSProcedureSleep = fBS2HkScaleSC_BGSProcedureSleep;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureSleep = fBS2HkScaleSC_BGSProcedureSleep;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureSleep = fBS2HkScaleSC_BGSProcedureSleep;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedureSleep

// @f4 0x142a5fe20  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureSleep {
extern float fHk2BSScaleSC_BGSProcedureSleep;
extern float vHk2BSScaleSC_BGSProcedureSleep;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureSleep;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureSleep;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureSleep()
{
	vHk2BSScaleSC_BGSProcedureSleep = fHk2BSScaleSC_BGSProcedureSleep;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureSleep = fHk2BSScaleSC_BGSProcedureSleep;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureSleep = fHk2BSScaleSC_BGSProcedureSleep;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureSleep

// @f4 0x142bbba10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSleep {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSleep()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSleep

// @f4 0x142bbba70
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSleep()
{
}

// @f4 0x142bbba80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep

// @f4 0x142bbba90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep

// @f4 0x142bbbaa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep

// @f4 0x142bbbab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSleep {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSleep()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSleep

// @f4 0x142bbbac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep

// @f4 0x142bbbb10
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSAIWorldLocationPointRadius,BGSAIWorldLocation>::TypeName'

extern char BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureSleep

// @f4 0x142bbbb20
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureActivateExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureActivateExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureActivateExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureSleep

// @f4 0x142bbbb30
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSleep

// @f4 0x142bbbb40
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureSitSleepExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureSitSleepExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSleep

// @f4 0x142bbbb50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSleep

// @f4 0x142bbbb60
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep

// @f4 0x142bbbb70
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }

// @f4 0x142bbbb80
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep

// @f4 0x142bbbb90
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSleep

// @f4 0x142bbbba0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSleep

// @f4 0x142bbbbb0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSleep

// @f4 0x142bbbbc0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep

// @f4 0x142bbbbd0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSleep
