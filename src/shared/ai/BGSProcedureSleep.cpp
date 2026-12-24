// Functions of shared/ai/BGSProcedureSleep in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "Actor.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1406febf0
namespace ns_BGSProcedureSleep_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureSleep_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_BGSProcedureSleep_lambda_3763db3e_ctor

// @f4 0x1406fec10
namespace ns_BGSProcedureSleep_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureSleep_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BGSProcedureSleep_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_BGSProcedureSleep_lambda_3763db3e_operator_call

// @f4 0x1406fec50
namespace ns_BGSProcedureSleep_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureSleep_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_BGSProcedureSleep_lambda_3917b636_ctor

// @f4 0x1406fec60
namespace ns_BGSProcedureSleep_lambda_3917b636_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureSleep_lambda_3917b636_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureSleep_lambda_3917b636_operator_call

// @f4 0x1406fecb0
namespace ns_BGSProcedureSleep_lambda_4b841932_operator_call {
// A record whose top flag bits give its kind.
struct Record {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

// Receiver at 0x100 inside the dispatcher.
struct DispatchSink {
    uint32_t unk00;
};

// Global dispatcher; only the sink at 0x100 is used here.
struct Dispatcher {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

// Passes a record of kind 0x10000000 or 0x20000000 to the dispatcher's sink; always reports success.
bool BGSProcedureSleep_lambda_4b841932_operator_call(void* unused, Record** recordSlot)
{
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BGSProcedureSleep_lambda_4b841932_operator_call

// @f4 0x1406fed00
namespace ns_BGSProcedureSit_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureSit@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSit {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureSit_GetCanSucceed();  // vtable slot 21
    virtual bool BGSProcedureSit_GetContinueWhenDone();  // vtable slot 23
};

// Returns the constant 1 for this class.
uint32_t BGSProcedureSit::GetNumParamsExpected()
{
    return 1;
}
}   // namespace ns_BGSProcedureSit_GetNumParamsExpected

// @f4 0x1406fed10
namespace ns_BGSProcedureSit_GetCanSucceed {
class BGSProcedureSit;

bool BGSProcedureSit_GetCanSucceed(const BGSProcedureSit*)
{
    return true;
}
}   // namespace ns_BGSProcedureSit_GetCanSucceed

// @f4 0x1406fed20
namespace ns_BGSProcedureSit_CreateExecState {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class LocalBGSLoadGameBuffer;
class LocalIProcedureTreeExecState;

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

class LocalBSFixedString
{
public:
    LocalBSFixedString() { BSFixedString_ctor(this); }
    ~LocalBSFixedString() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class LocalIProcedureTreeExecState
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(LocalBGSLoadGameBuffer* apLoadGameBuffer, void* apCustomData) throw();
};

struct LocalIBSTCreator
{
    virtual void Unk00();
    virtual LocalIProcedureTreeExecState* Create() const throw();
};

struct FactoryEntry
{
    LocalBSFixedString key;
    LocalIBSTCreator* value;
    FactoryEntry* next;
};

class LocalBSTFactoryManager
{
public:
    const FactoryEntry* FindEntry(const LocalBSFixedString& arKey, unsigned int& uiHash) const
    {
        BSCRC32_GenerateCRC_uint64(uiHash, (unsigned __int64)arKey.m_pData, 0);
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
                        if (pEntry->key.m_pData == arKey.m_pData)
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

extern LocalBSFixedString BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;

struct LocalBGSProcedureLock { void* pad[7]; LocalIProcedureTreeExecState* BGSProcedureSit_CreateExecState(); };
LocalIProcedureTreeExecState* LocalBGSProcedureLock::BGSProcedureSit_CreateExecState()
{
    unsigned int uiHash;
    LocalIProcedureTreeExecState* pState = 0;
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

// @f4 0x1406fedc0
namespace ns_BGSProcedureSit_ValidateExecState {
struct Result
{
    void* unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Result* unknown028();
};

extern void* BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;

bool BGSProcedureSit_ValidateExecState(void* context, Object* object)
{
    Result* result = object->unknown028();
    return result->unknown000 == BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;
}
}   // namespace ns_BGSProcedureSit_ValidateExecState

// @f4 0x1406ff200
namespace ns_BGSProcedureSit_InitExecState {
class TESForm;
class TESFile;
class BGSPackageDataValidationContext;
class IAIWorldLocationHandle {
public:
    virtual ~IAIWorldLocationHandle();
};
class IPackageData {
public:
    virtual ~IPackageData();
    virtual void InitItem(TESForm* owner) = 0;
    virtual void Load(TESFile* file) = 0;
    virtual void CopyFrom(IPackageData* source) = 0;
    virtual bool Compare(const IPackageData* other) const = 0;
    virtual bool Validate(BGSPackageDataValidationContext& context) const = 0;
};
class IPackageDataAIWorldLocationHandle : public IAIWorldLocationHandle, public IPackageData {};
class IAITarget : public IPackageDataAIWorldLocationHandle {};
class BGSPackageDataList;

class TESPackage {
public:
    BGSPackageDataList* GetPackageData() const { return packageData; }
private:
    virtual ~TESPackage();
    uint32_t formFlags;
    uint32_t formID;
    BGSPackageDataList* packageData;
};

class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};

template <class T, class Base> class BGSTypedItem : public Base {};
template <class T, class RefCount> class BSTSmartPointer { T* object; };
struct BSTSmartPointerIntrusiveRefCount;
class BSPathingRequest;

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
    IProcedureTreeExecState* execState;
};

void* PackageDataArray_GetAt(void* parameters, unsigned int index, void* packageData);

class IProcedure {
public:
    virtual ~IProcedure();
};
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

struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSitParamTypes[];
template <class Base, const BGSProcedureParamInfo* Parameters> class BGSProcedureTyped : public Base {};
class BGSProcedureSit : public BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes> {
public:
    virtual void InitExecState(BGSProcessContext& context) const;
};

// src: PC_PDB_2019 0x1406ff200
void BGSProcedureSit::InitExecState(BGSProcessContext& context) const
{
    BGSProcedureSitSleepExecState& state = static_cast<BGSProcedureSitSleepExecState&>(*context.execState);
    if (!state.target) {
        state.target = GetParam<IAITarget>(context, 0);
        state.sleep = false;
    }
}
}   // namespace ns_BGSProcedureSit_InitExecState

// @f4 0x1406ff450
namespace ns_BGSProcedureSit_GetContinueWhenDone {
class BGSProcedureSit;

bool BGSProcedureSit_GetContinueWhenDone(const BGSProcedureSit*)
{
    return true;
}
}   // namespace ns_BGSProcedureSit_GetContinueWhenDone

// @f4 0x1406ff460
namespace ns_BGSProcedureSit_Process {
// BGSProcedureSit::Process  // src: PDB 1.10.155
// Resolves the furniture target once, then lets the sleep state's processing level do the work.

// src: PDB 1.10.155
struct IAIWorldLocationHandle
{
    void* __vftable;
};

// src: PDB 1.10.155
struct IPackageData
{
    void* __vftable;
};

// src: PDB 1.10.155
struct IPackageDataAIWorldLocationHandle : IAIWorldLocationHandle, IPackageData
{
};

// src: PDB 1.10.155
struct IAITarget : IPackageDataAIWorldLocationHandle
{
};

struct BGSProcedureActivateExecState;
struct BGSPackageDataList;
struct IProcedureTreeExecState;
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
struct BGSProcedureSitSleepExecState
{
    void* __vftable;
    IAITarget* pFurniture;
    BGSProcedureActivateExecState* pActivateExecState;
    void* spPathRequest;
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

    void Process(BGSProcessContext* arContext);
};

IPackageData* __fastcall BGSProcedureBase_ParameterArray_GetParam_2(ParameterArray* pParameters, unsigned int aiIndex,
                                       BGSPackageDataList* apPackageData); // BGSProcedureBase::ParameterArray::GetParam
PROCESS_TYPE __fastcall Actor_GetProcessLevel(Actor* apActor);                 // Actor::GetProcessLevel
void __fastcall BGSProcedureSitSleepExecState_ProcessHigh(BGSProcedureSitSleepExecState* rExecState,
                              BGSProcessContext* arContext);            // BGSProcedureSitSleepExecState::ProcessHigh
void __fastcall BGSProcedureSitSleepExecState_ProcessLow(BGSProcedureSitSleepExecState* rExecState,
                              BGSProcessContext* arContext);            // BGSProcedureSitSleepExecState::ProcessLow

void BGSProcedureSit::Process(BGSProcessContext* arContext)
{
    BGSProcedureSitSleepExecState* rExecState = (BGSProcedureSitSleepExecState*)arContext->rExecState;
    if (rExecState->pFurniture == nullptr)
    {
        BGSProcessParams* rParams = arContext->rParams;
        BGSPackageDataList* pPackageData = rParams->PackageData;
        IPackageData* pParam = BGSProcedureBase_ParameterArray_GetParam_2(&this->Parameters, 0, pPackageData);
        rExecState->pFurniture = pParam != nullptr ? (IAITarget*)pParam : nullptr;
        rExecState->bSleep = false;
    }

    Actor* rProcessingActor = arContext->rParams->rProcessingActor;
    if (rProcessingActor->pCurrentProcess != nullptr)
    {
        PROCESS_TYPE eProcessLevel = Actor_GetProcessLevel(rProcessingActor);
        if (eProcessLevel >= PROCESS_TYPE_HIGH)
        {
            if (eProcessLevel > PROCESS_TYPE_MIDDLE_HIGH)
            {
                if (eProcessLevel <= PROCESS_TYPE_LOW)
                    BGSProcedureSitSleepExecState_ProcessLow(rExecState, arContext);
            }
            else
            {
                BGSProcedureSitSleepExecState_ProcessHigh(rExecState, arContext);
            }
        }
    }
}
}   // namespace ns_BGSProcedureSit_Process

// @f4 0x1406ff4f0
namespace ns_BGSProcedureSit_InitSDM {
class BGSProcedureSit; // src: RTTI
class IProcedure;      // src: RTTI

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
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureSit, IProcedure>          ProcedureSitCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" const char    str_Sit[];
extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes;
extern "C" uint64_t      autoRegBGSProcedureSit;
extern "C" uint32_t      S14_BGSProcedureSleep;
extern "C" void          atexit_BGSProcedureSit_InitSDM_autoRegBGSProcedureSit();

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

void RegisterProcedureSitFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes.Assign( str_Sit );

    if ( ( S14_BGSProcedureSleep & 1 ) == 0 )
    {
        S14_BGSProcedureSleep |= 1;
        void* self = new ( &autoRegBGSProcedureSit )
            AutoRegisterFactory<ProcedureSitCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureSit ) AutoRegisterCreator<BGSProcedureSit, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureSit_InitSDM_autoRegBGSProcedureSit );
    }
}
}   // namespace ns_BGSProcedureSit_InitSDM

// @f4 0x1406ff620
namespace ns_BGSProcedureSleep_GetNumParamsExpected {
// src: RTTI .?AVBGSProcedureSleep@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSProcedureSleep {
public:
    virtual uint32_t GetNumParamsExpected();  // vtable slot 17
    virtual bool BGSProcedureSleep_GetCanSucceed();  // vtable slot 21
    virtual bool BGSProcedureSleep_GetContinueWhenDone();  // vtable slot 23
};

// Returns the constant 1 for this class.
uint32_t BGSProcedureSleep::GetNumParamsExpected()
{
    return 1;
}
}   // namespace ns_BGSProcedureSleep_GetNumParamsExpected

// @f4 0x1406ff630
namespace ns_BGSProcedureSleep_GetCanSucceed {
class BGSProcedureSleep;

bool BGSProcedureSleep_GetCanSucceed(const BGSProcedureSleep*)
{
    return true;
}
}   // namespace ns_BGSProcedureSleep_GetCanSucceed

// @f4 0x1406ff640
namespace ns_BGSProcedureSleep_CreateExecState {
// addr: 0x1406e8500
// src: public symbol name, PC_PDB_2019 0x1406e8500
// BGSProcedureLock::CreateExecState

class LocalBGSLoadGameBuffer;
class LocalIProcedureTreeExecState;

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

class LocalBSFixedString
{
public:
    LocalBSFixedString() { BSFixedString_ctor(this); }
    ~LocalBSFixedString() { BSFixedString_dtor(this); }

    const char* m_pData;
};

class LocalIProcedureTreeExecState
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void LoadGame(LocalBGSLoadGameBuffer* apLoadGameBuffer, void* apCustomData) throw();
};

struct LocalIBSTCreator
{
    virtual void Unk00();
    virtual LocalIProcedureTreeExecState* Create() const throw();
};

struct FactoryEntry
{
    LocalBSFixedString key;
    LocalIBSTCreator* value;
    FactoryEntry* next;
};

class LocalBSTFactoryManager
{
public:
    const FactoryEntry* FindEntry(const LocalBSFixedString& arKey, unsigned int& uiHash) const
    {
        BSCRC32_GenerateCRC_uint64(uiHash, (unsigned __int64)arKey.m_pData, 0);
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
                        if (pEntry->key.m_pData == arKey.m_pData)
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

extern LocalBSFixedString BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;

struct LocalBGSProcedureLock { void* pad[7]; LocalIProcedureTreeExecState* BGSProcedureSleep_CreateExecState(); };
LocalIProcedureTreeExecState* LocalBGSProcedureLock::BGSProcedureSleep_CreateExecState()
{
    unsigned int uiHash;
    LocalIProcedureTreeExecState* pState = 0;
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

// @f4 0x1406ff6e0
namespace ns_BGSProcedureSleep_ValidateExecState {
struct Result
{
    void* unknown000;
};

struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual Result* unknown028();
};

extern void* BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;

bool BGSProcedureSleep_ValidateExecState(void* context, Object* object)
{
    Result* result = object->unknown028();
    return result->unknown000 == BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;
}
}   // namespace ns_BGSProcedureSleep_ValidateExecState

// @f4 0x1406ffb30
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

struct ProcedureOwner {
    uint64_t unk00;
    uint64_t unk08;
    void* target;
};

struct ProcedureContext {
    ProcedureOwner* owner;
    ProcedureState* state;
};

// The sleep procedure.  src: RTTI (the class owning this virtual function)
class BGSProcedureSleep : public ProcedureHeader, public ProcedureTreeItem {
public:
    void InitExecState(ProcedureContext* context);
};

// Makes sure the context's state has its procedure instance: creates it for the owner's target when it is missing.
void BGSProcedureSleep::InitExecState(ProcedureContext* context)
{
    ProcedureState* state = context->state;
    if (!state->instance) {
        void* target = context->owner->target;
        state->instance = static_cast<BGSProcedureSleep*>(BGSProcedureBase_ParameterArray_GetParam_2(0, target));
        state->instanceCreated = true;
    }
}
}   // namespace ns_BGSProcedureSleep_InitExecState

// @f4 0x1406ffb80
namespace ns_BGSProcedureSleep_InitActorLocation {
extern "C" void* BGSProcedureBase_ParameterArray_GetParam_2(void* self, uint64_t key, void* arg);
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialTarget(void* self, void* arg);

extern "C" void BGSProcedureSleep_InitActorLocation(void* self, void* keyPtr, void* out)
{
    void* vtable = *reinterpret_cast<void**>(keyPtr);
    void* arg = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(vtable) + 0x10);
    void* result = BGSProcedureBase_ParameterArray_GetParam_2(reinterpret_cast<uint8_t*>(self) + 8, 0, arg);
    if (result != nullptr) {
        void* obj = reinterpret_cast<uint8_t*>(result) - 8;
        if (obj != nullptr) {
            BGSVisitProceduresInitActorLocation_SetInitialTarget(out, obj);
        }
    }
}
}   // namespace ns_BGSProcedureSleep_InitActorLocation

// @f4 0x1406ffbd0
namespace ns_BGSProcedureSleep_GetContinueWhenDone {
class BGSProcedureSleep;

bool BGSProcedureSleep_GetContinueWhenDone(const BGSProcedureSleep*)
{
    return true;
}
}   // namespace ns_BGSProcedureSleep_GetContinueWhenDone

// @f4 0x1406ffbe0
namespace ns_BGSProcedureSleep_Process {
// src: PC_PDB_2019 0x1406ffbe0 (declaration types; members are read and written at byte offsets)

uint64_t Actor_GetProcessLevel();
uint8_t* BGSProcedureBase_ParameterArray_GetParam_2(uint8_t*, uint32_t, uint8_t*);
void BGSProcedureSitSleepExecState_ProcessHigh(uint8_t*, uint8_t*);
void BGSProcedureSitSleepExecState_ProcessLow(uint8_t*, uint8_t*);

void BGSProcedureSleep_Process(uint8_t* self, uint8_t* a1)
{
    uint8_t* v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* r3;
    uint64_t r4;
    t0 = *(uint64_t*)(a1 + 0x8);
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) == (uint64_t)0)) {
        t1 = *(uint64_t*)(a1);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x10);
        r3 = BGSProcedureBase_ParameterArray_GetParam_2((uint8_t*)((uint64_t)self + (uint64_t)8), 0, (uint8_t*)t2);
        if (((uint64_t)r3 != (uint64_t)0)) {
            v0 = (uint8_t*)((uint64_t)r3 + 0xfffffffffffffff8ull);
        } else {
            v0 = 0;
        }
        *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x8) = (uint64_t)v0;
        *(uint8_t*)((uint8_t*)(uint8_t*)t0 + 0x20) = (uint8_t)0x1;
    }
    if ((*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a1)) + 0x300) != (uint64_t)0)) {
        r4 = Actor_GetProcessLevel();
        if (((int32_t)r4 >= 0)) {
            if (((int32_t)r4 > 1)) {
                if (((int32_t)r4 <= 3)) {
                    BGSProcedureSitSleepExecState_ProcessLow((uint8_t*)t0, a1);
                    return;
                } else {
                    return;
                }
            } else {
                BGSProcedureSitSleepExecState_ProcessHigh((uint8_t*)t0, a1);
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

// @f4 0x1406ffc70
namespace ns_BGSProcedureSleep_InitSDM {
class BGSProcedureSleep; // src: RTTI
class IProcedure;        // src: RTTI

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
    void*   entries;
};

template <class Key, class Base, unsigned int Capacity>
class BSTCreateFactoryManager // src: RTTI
{
public:
    uint64_t              headerWord00;
    ProcedureFactoryTable table;
};

typedef BSTCreateFactoryManager<BSFixedString, IProcedure, 256> ProcedureFactoryManager;
typedef BSTDerivedCreator<BGSProcedureSleep, IProcedure>        ProcedureSleepCreator;

extern "C" ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();

extern "C" BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes;
extern "C" uint64_t      autoRegBGSProcedureSleep;
extern "C" uint32_t      S18_BGSProcedureSleep;
extern "C" void          atexit_BGSProcedureSleep_InitSDM_autoRegBGSProcedureSleep();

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

void RegisterProcedureSleepFactory() // src: RTTI
{
    BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes.Assign( "Sleep" );

    if ( ( S18_BGSProcedureSleep & 1 ) == 0 )
    {
        S18_BGSProcedureSleep |= 1;
        void* self = new ( &autoRegBGSProcedureSleep )
            AutoRegisterFactory<ProcedureSleepCreator, ProcedureFactoryManager>();
        ProcedureFactoryTable* table = &BSTSingletonImplicit_QInstance_IProcedure()->table;
        uint32_t               crc;
        BSCRC32_GenerateCRC_uint64( &crc, BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes.data, 0 );
        uint32_t hash = crc;
        bool     existing;
        while ( !BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack( table, table->entries, hash, &BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes, &self, &existing ) )
        {
            BSTScatterTableBase_Rehash_IProcedure( table );
        }
        new ( &autoRegBGSProcedureSleep ) AutoRegisterCreator<BGSProcedureSleep, ProcedureFactoryManager>();
        atexit_atonexit( &atexit_BGSProcedureSleep_InitSDM_autoRegBGSProcedureSleep );
    }
}
}   // namespace ns_BGSProcedureSleep_InitSDM

// @f4 0x1406ffda0
namespace ns_BGSProcedureSitSleepExecState_ctor {
template<class T> struct W { T v; W() : v(0) {} W(T x) : v(x) {} };
// src: RTTI
struct BGSProcedureSitSleepExecState { virtual ~BGSProcedureSitSleepExecState(); W<unsigned __int64> m8; W<unsigned __int64> m10; W<unsigned __int64> m18; W<unsigned char> m20; W<unsigned char> m21; BGSProcedureSitSleepExecState(); };
// src: RTTI
BGSProcedureSitSleepExecState::BGSProcedureSitSleepExecState() : m8(0), m10(0), m18(0), m20(1), m21(0) {}
}   // namespace ns_BGSProcedureSitSleepExecState_ctor

// @f4 0x1406ffdd0
namespace ns_BGSProcedureSitSleepExecState_InitSit {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    Object2* m10; // +0x10
    Object4* m18; // +0x18
    uint8_t m20;
    uint8_t m20_hi; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void* vf5(void*);
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct Object4
{
    virtual void* vf0(int);
    int m8; // +0x8
};


Object3* BSTFactoryManager_GetFactory_IProcedureTreeExecState(void*, void*);
void* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();

void BGSProcedureSitSleepExecState_InitSit(Object* apArg1, void* apArg2)
{
    void* value6 = apArg1->m10;
    if (apArg1->m10 != 0)
    {
        void* value = apArg1->m10;
        void* result = apArg1->m10->vf5(apArg2);
        void* result2 = BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
        Object3* result3 = (Object3*)(BSTFactoryManager_GetFactory_IProcedureTreeExecState(result2, result));
        if (result3 != 0)
        {
            result3->vf2(value);
        }
        value6 = value;
    }
    apArg1->m8 = apArg2;
    (&apArg1->m10)[0] = 0;
    if (apArg1->m18 != 0)
    {
        Object4* value7 = apArg1->m18;
        apArg1->m18 = 0;
        if (_InterlockedDecrement((long*)&value7->m8) == 0)
        {
            value7->vf0(1);
            apArg1->m20 = 0x0; apArg1->m20_hi = 0x0;
            return;
        }
    }
    apArg1->m20 = 0x0; apArg1->m20_hi = 0x0;
}
}   // namespace ns_BGSProcedureSitSleepExecState_InitSit

// @f4 0x1406ffe80
namespace ns_BGSProcedureSitSleepExecState_InitSleep {
struct Owner;
void* ScatterTableFindValue(Owner* owner, const uint64_t& key);
Owner* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();

class KeyedObject
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual const uint64_t& GetKey();  // slot 5
};

class KeyedHandler
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Release(KeyedObject* object);  // slot 2
};

class RefCountedObject
{
public:
    virtual ~RefCountedObject();
    long refCount;  // 08
};

struct RefPointer
{
    RefCountedObject* object;

    void Reset()
    {
        RefCountedObject* current = object;
        if (current)
        {
            object = 0;
            if (_InterlockedDecrement(&current->refCount) == 0)
                delete current;
        }
    }
};

struct KeyedSlot
{
    void* unk00;              // 00
    void* owner;              // 08
    KeyedObject* object;      // 10
    RefPointer reference;     // 18
    bool unk20;               // 20
    bool unk21;               // 21

    void BGSProcedureSitSleepExecState_InitSleep(void* newOwner);
};

// Hands the held object back to its handler, then resets the slot for a new owner.
void KeyedSlot::BGSProcedureSitSleepExecState_InitSleep(void* newOwner)
{
    KeyedObject* current = object;
    if (current)
    {
        const uint64_t& key = current->GetKey();
        KeyedHandler* handler = static_cast<KeyedHandler*>(ScatterTableFindValue(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), key));
        if (handler)
            handler->Release(current);
    }
    owner = newOwner;
    object = 0;
    reference.Reset();
    unk20 = true;
    unk21 = false;
}
}   // namespace ns_BGSProcedureSitSleepExecState_InitSleep

// @f4 0x1406fff20
namespace ns_BGSProcedureSitSleepExecState_SetExternalTarget {
extern "C" void BGSProcedureActivateExecState_SetExternalTarget(void* self, void* arg);
extern "C" void* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
extern "C" void* BSTFactoryManager_GetFactory_IProcedureTreeExecState(void* a, void* b);

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BGSProcedureSitSleepExecState_SetExternalTarget(Cls* self, void* arg)
{
    void* rdi = self->unk10;
    self->unk08 = arg;
    if (rdi != nullptr) {
        if (arg != nullptr) {
            BGSProcedureActivateExecState_SetExternalTarget(rdi, arg);
            return;
        }
        void** vtbl = *reinterpret_cast<void***>(rdi);
        void* rbx = reinterpret_cast<void*(*)(void*)>(vtbl[5])(rdi);
        void* rax = BSTFactoryManager_GetFactory_IProcedureTreeExecState(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), rbx);
        if (rax != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(rax);
            reinterpret_cast<void(*)(void*, void*)>(vtbl2[2])(rax, rdi);
        }
        self->unk10 = nullptr;
    }
}
}   // namespace ns_BGSProcedureSitSleepExecState_SetExternalTarget

// @f4 0x1406fffa0
namespace ns_BGSProcedureSitSleepExecState_SetPathRequest {
class RefCounted {
public:
    virtual ~RefCounted();

    volatile long refCount;
};

template <class T>
struct SmartPointer {
    SmartPointer& operator=(const SmartPointer& other) {
        T* incoming = other.object;
        T* old = object;
        if (incoming != old) {
            if (incoming) {
                _InterlockedIncrement(&incoming->refCount);
            }
            object = incoming;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* object;
};

struct Listener;
void BGSProcedureActivateExecState_SetPathRequest(Listener* listener, const SmartPointer<RefCounted>* value);

struct Binding {
    void BGSProcedureSitSleepExecState_SetPathRequest(const SmartPointer<RefCounted>* value);

    uint8_t unk00[0x10];
    Listener* listener;
    SmartPointer<RefCounted> value;
};

// Stores value and notifies the listener.
void Binding::BGSProcedureSitSleepExecState_SetPathRequest(const SmartPointer<RefCounted>* incoming) {
    value = *incoming;
    if (listener) {
        BGSProcedureActivateExecState_SetPathRequest(listener, incoming);
    }
}
}   // namespace ns_BGSProcedureSitSleepExecState_SetPathRequest

// @f4 0x140700000
namespace ns_BGSProcedureSitSleepExecState_dtor {
// BGSProcedureSitSleepExecState_dtor: BGSProcedureSitSleepExecState destructor body. Stops the sit/sleep state,
// releases the furniture reference and unwinds to IProcedureTreeExecState.

class RefCountedObject
{
public:
    virtual ~RefCountedObject() throw();

    volatile long refCount;
};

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
    ObjectRef furniture;
};

void BGSProcedureSitSleepExecState::BGSProcedureSitSleepExecState_dtor()
{
    this->BGSProcedureSitSleepExecState::~BGSProcedureSitSleepExecState();
}
}   // namespace ns_BGSProcedureSitSleepExecState_dtor

// @f4 0x140700050
namespace ns_BGSProcedureSitSleepExecState_RecycleChildren {
// Object with a virtual table; slot 0x28 yields the lookup key.
struct KeyOwner;
struct KeyOwnerVtbl {
    char pad00[0x28];
    void* (*getKey)(KeyOwner* self);   // +0x28
};
struct KeyOwner {
    KeyOwnerVtbl* vtbl;   // +0x00
};

// Entry returned by the lookup; slot 0x10 finishes it with the owner.
struct Entry;
struct EntryVtbl {
    char pad00[0x10];
    void (*finish)(Entry* self, KeyOwner* owner);   // +0x10
};
struct Entry {
    EntryVtbl* vtbl;   // +0x00
};

// The manager whose current object is being dropped.  src: reasoned name
struct Manager {
    char     pad00[0x08];
    void*    field08;    // +0x08
    KeyOwner* current;   // +0x10
    char     pad18[0x08];
    uint8_t  field20;    // +0x20
};

void* BSTSingletonImplicit_QInstance_IProcedureTreeExecState();
Entry* BSTFactoryManager_GetFactory_IProcedureTreeExecState(void* map, void* key);

// Clears the manager's current object and unregisters it from the global
// table.  src: reasoned name
void BGSProcedureSitSleepExecState_RecycleChildren(Manager* self)
{
    KeyOwner* owner = self->current;
    self->field08 = NULL;
    self->field20 = 1;

    if (owner) {
        void* key = owner->vtbl->getKey(owner);
        Entry* entry = BSTFactoryManager_GetFactory_IProcedureTreeExecState(BSTSingletonImplicit_QInstance_IProcedureTreeExecState(), key);
        if (entry)
            entry->vtbl->finish(entry, owner);
    }

    self->current = NULL;
}
}   // namespace ns_BGSProcedureSitSleepExecState_RecycleChildren

// @f4 0x1407000e0
namespace ns_BGSProcedureSitSleepExecState_Process {
extern "C" int Actor_GetProcessLevel(void* self);
extern "C" void BGSProcedureSitSleepExecState_ProcessLow(void* self, void* arg);
extern "C" void BGSProcedureSitSleepExecState_ProcessHigh(void* self, void* arg);

extern "C" void BGSProcedureSitSleepExecState_Process(void* self, void* arg)
{
    void* vtable = *reinterpret_cast<void**>(arg);
    void* obj = *reinterpret_cast<void**>(vtable);
    if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(obj) + 0x300) == nullptr) {
        return;
    }
    int result = Actor_GetProcessLevel(obj);
    if (result < 0) {
        return;
    }
    if (result > 1) {
        if (result > 3) {
            return;
        }
        BGSProcedureSitSleepExecState_ProcessLow(self, arg);
        return;
    }
    BGSProcedureSitSleepExecState_ProcessHigh(self, arg);
}
}   // namespace ns_BGSProcedureSitSleepExecState_Process

// @f4 0x140700150
namespace ns_BGSProcedureSitSleepExecState_SaveGame {
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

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

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IAITarget ahead of its IPackageData part
class IAITargetBase
{
public:
    virtual ~IAITargetBase();
};

// src: RTTI (IAITarget)
class IAITarget : public IAITargetBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    uint8_t GetUIDForData(const IPackageData* data) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
};

class TESBoundObject : public TESForm
{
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
        const BGSPackageDataList& list = apCustomData->PackageData;
        uifurnDataUID = list.GetUIDForData(pFurniture);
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

// @f4 0x140700260
namespace ns_BGSProcedureSitSleepExecState_LoadGame {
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

class TESObjectREFR;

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
    void BGSLoadGameBuffer_LoadStringA_BSFixedString(BSFixedString& string);                     // loads a pooled string
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
};

// src: RTTI (IPackageData)
class IPackageData
{
public:
    virtual ~IPackageData();
};

// stand-in: the base of IPackageDataAIWorldLocationHandle ahead of its IPackageData part
class IPackageDataAIWorldLocationHandleBase
{
public:
    virtual ~IPackageDataAIWorldLocationHandleBase();
};

// src: RTTI (IPackageDataAIWorldLocationHandle)
class IPackageDataAIWorldLocationHandle : public IPackageDataAIWorldLocationHandleBase, public IPackageData
{
};

// stand-in: the base of IAITarget ahead of its IPackageData part
class IAITargetBase
{
public:
    virtual ~IAITargetBase();
};

// src: RTTI (IAITarget)
class IAITarget : public IAITargetBase, public IPackageData
{
};

// src: PC_PDB_2019 (BGSPackageDataList)
class BGSPackageDataList
{
public:
    IPackageData* GetByUID(uint8_t uid) const;

    uint8_t pad00[0x18];
};

// src: PC_PDB_2019 (CustomActorPackageData)
class CustomActorPackageData
{
public:
    void* m_vtable;                     // 00 (ActorPackageData)
    BGSPackageDataList PackageData;     // 08
    void* pProcedureExecState;          // 20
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
    virtual void vf17();
    virtual void vf18();
    // src: reasoned name (slot 25, reads the location back)
    virtual void LoadGame(BGSLoadFormBuffer* buffer);
};

// src: symbol map (IBSTCreator<IAIWorldLocation>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const;          // slot 1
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
    virtual void ReadRequest(BSTSmartPointer<BSPathingRequest>& request);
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

    float m_time;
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
    virtual void vf06();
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

// @f4 0x1407003c0
namespace ns_BGSProcedureSitSleepExecState_InitLoadGame {
// src: RTTI
__int64 BGSProcedureSitSleepExecState_SetExternalTarget(void*, void*);

// src: RTTI
class BGSProcedureSitSleepExecState
{
public:
    void* unk08;

    virtual __int64 InitLoadGame();
};

__int64 BGSProcedureSitSleepExecState::InitLoadGame()
{
    return BGSProcedureSitSleepExecState_SetExternalTarget(this, unk08);
}
}   // namespace ns_BGSProcedureSitSleepExecState_InitLoadGame

// @f4 0x140701000
namespace ns_BGSProcedureSleep_lambda_4ff4e78f_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureSleep_lambda_4ff4e78f_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSProcedureSleep_lambda_4ff4e78f_operator_call

// @f4 0x140701030
namespace ns_BGSProcedureSleep_lambda_5a40a908_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureSleep_lambda_5a40a908_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_BGSProcedureSleep_lambda_5a40a908_operator_call

// @f4 0x140701050
namespace ns_UnitTestBGSProcedureSitSleep {
// An object made by a factory (deleted through its virtual destructor).
class D1050Object {
public:
    virtual ~D1050Object();
};

// A factory filed in the registry: slot 1 makes an object.
class D1050Factory {
public:
    virtual void Unk00();
    virtual D1050Object* Create();  // 1
};

// One registry entry (24 bytes): its key, factory and chain link.
struct D1050Entry {
    const void* key;            // 00
    D1050Factory* factory;      // 08
    D1050Entry* next;           // 10
};

// The factory registry.
struct D1050Registry {
    char unk0000[0x0C];          // 0000
    uint32_t capacity;           // 000C
    char unk0010[0x08];          // 0010
    D1050Entry* sentinel;        // 0018
    char unk0020[0x1800];        // 0020
    D1050Entry* entries;         // 1820
};

extern void* BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes;   // the first registered type name (pooled text)
extern void* BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes;   // the second registered type name (pooled text)

D1050Registry* BSTSingletonImplicit_QInstance_IProcedure();                                        // the factory registry
void BSCRC32_GenerateCRC_uint64(uint32_t* result, const void* key, uint32_t seed);  // hashes a key

// The registry entry filed under a key, or NULL.
__forceinline D1050Entry* D1050Find(D1050Registry* registry, void* const& key)
{
    D1050Entry* found = NULL;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    D1050Entry* entries = registry->entries;
    if (entries) {
        D1050Entry* entry = &entries[hash & (registry->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != registry->sentinel);
        }
    }
    return found;
}

// Makes an object through the factory registered under a name, or returns NULL.
__forceinline D1050Object* D1050Make(D1050Registry* registry, void* const& name)
{
    D1050Object* object = NULL;
    D1050Entry* entry = D1050Find(registry, name);
    if (entry && entry->factory) {
        object = entry->factory->Create();
    }
    return object;
}

// src: reasoned name (touches two registered types; the real name is not known yet).
// Makes and at once deletes one object of each of the two registered types.
void UnitTestBGSProcedureSitSleep()
{
    delete D1050Make(BSTSingletonImplicit_QInstance_IProcedure(), BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes);
    delete D1050Make(BSTSingletonImplicit_QInstance_IProcedure(), BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes);
}
}   // namespace ns_UnitTestBGSProcedureSitSleep

// @f4 0x140701190
namespace ns_BGSProcedureSleep_lambda_2fcc54d8_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureSleep_lambda_2fcc54d8_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureSleep_lambda_2fcc54d8_operator_call

// @f4 0x140701210
namespace ns_BGSProcedureSleep_lambda_43f76067_operator_call {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureSleep_lambda_43f76067_operator_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureSleep_lambda_43f76067_operator_call

// @f4 0x1407012c0
namespace ns_BGSProcedureSleep_lambda_a4c30ab0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureSleep_lambda_a4c30ab0_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSProcedureSleep_lambda_a4c30ab0_operator_call

// @f4 0x1407012e0
namespace ns_BGSProcedureSleep_lambda_a4c30ab0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureSleep_lambda_a4c30ab0_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, item);
    return true;
}
}   // namespace ns_BGSProcedureSleep_lambda_a4c30ab0_helper_func_cdecl

// @f4 0x140701330
namespace ns_BGSProcedureSleep_lambda_c44ef9a0_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureSleep_lambda_c44ef9a0_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_BGSProcedureSleep_lambda_c44ef9a0_operator_call

// @f4 0x140701380
namespace ns_BGSProcedureSleep_lambda_c44ef9a0_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureSleep_lambda_c44ef9a0_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_BGSProcedureSleep_lambda_c44ef9a0_helper_func_cdecl

// @f4 0x140701440
namespace ns_BGSProcedureSleep_lambda_6e495837_operator_call {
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
int BGSProcedureSleep_lambda_6e495837_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSProcedureSleep_lambda_6e495837_operator_call

// @f4 0x140701480
namespace ns_BGSProcedureSleep_lambda_b0376677_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureSleep_lambda_b0376677_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_BGSProcedureSleep_lambda_b0376677_operator_call

// @f4 0x1407014c0
namespace ns_BGSProcedureSleep_lambda_42c335c2_operator_call {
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
int BGSProcedureSleep_lambda_42c335c2_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_BGSProcedureSleep_lambda_42c335c2_operator_call

// @f4 0x1407014f0
namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest_PathingRequestFlyLand {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** BSTSmartPointer_operator_assign_BSPathingRequest_PathingRequestFlyLand(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pNew)
		_InterlockedIncrement(&pNew->iRefCount);
	*apThis = pNew;
	if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
		pOld->Dtor(1);
	return apThis;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest_PathingRequestFlyLand

// @f4 0x140701530
namespace ns_AutoRegisterCreator_ctor_BGSProcedureSit {
class BGSProcedureSit;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureSit, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSit, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureSit

// @f4 0x140701580
namespace ns_AutoRegisterCreator_ctor_BGSProcedureSleep {
class BGSProcedureSleep;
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
class AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public BSTDerivedCreator<BGSProcedureSleep, IProcedure > {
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
class AutoRegisterCreator<BGSProcedureSleep, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > : public AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<BGSProcedureSleep, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<BGSProcedureSleep, IProcedure >, BSTCreateFactoryManager<BSFixedString, IProcedure, 256 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_BGSProcedureSleep

// @f4 0x1407015d0
namespace ns_AutoRegisterFactory_ctor_BGSProcedureSit {
// Constructs an auto-registering factory object: stores its vtable, runs the base
// initialiser, then registers the object's subobject with the manager passed in.
// Returns the object.

extern void* AutoRegisterFactory_vftable_BGSProcedureSit;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

struct AutoRegisterFactory {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_IProcedure(AutoRegisterFactory* object);
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(void* subobject, void* manager, AutoRegisterFactory** owner);

AutoRegisterFactory* AutoRegisterFactory_ctor_BGSProcedureSit(AutoRegisterFactory* object, void* manager) {
    object->vtable = &AutoRegisterFactory_vftable_BGSProcedureSit;
    AutoRegisterFactory* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_IProcedure(object);
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(&base->field_08, manager, &self);
    return object;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureSit

// @f4 0x140701620
namespace ns_AutoRegisterFactory_ctor_BGSProcedureSleep {
struct FixedString;
struct ProcedureFactoryTable;
struct SleepProcedureCreator;

struct ProcedureFactoryManager
{
    void* dispatch;

    ProcedureFactoryTable* Table()
    {
        return reinterpret_cast<ProcedureFactoryTable*>(this + 1);
    }
};

extern const void* AutoRegisterFactory_vftable_BGSProcedureSleep[];

ProcedureFactoryManager* BSTSingletonImplicit_QInstance_IProcedure();
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(ProcedureFactoryTable* table, const FixedString& name,
                   SleepProcedureCreator* const& creator);

struct SleepProcedureCreator
{
    const void* dispatch;
    SleepProcedureCreator* AutoRegisterFactory_ctor_BGSProcedureSleep(const FixedString& name);
};

SleepProcedureCreator* SleepProcedureCreator::AutoRegisterFactory_ctor_BGSProcedureSleep(const FixedString& name)
{
    dispatch = AutoRegisterFactory_vftable_BGSProcedureSleep;
    SleepProcedureCreator* creator = this;
    ProcedureFactoryManager* manager = BSTSingletonImplicit_QInstance_IProcedure();
    BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_IBSTCreator_BGSProcedureHeadtrack_2(manager->Table(), name, creator);
    return this;
}
}   // namespace ns_AutoRegisterFactory_ctor_BGSProcedureSleep

// @f4 0x140701670
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSitParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureSitParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSitParamTypes_ctor

// @f4 0x1407016c0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSleepParamTypes_ctor {
// The constructor of BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>: builds the procedure base
// (an empty parameter array, a cleared flag and two cleared fields), then sets its own vtable.
// src: RTTI (the two vtables it stores and the template arguments in their names)

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* a_allocator);  // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* a_base);                 // BSTArrayBase's constructor

struct BGSProcedureParamInfo;  // src: RTTI (the template argument's type)
extern const BGSProcedureParamInfo kProcedureSleepParamTypes[];  // src: RTTI (the template argument)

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

template BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::BGSProcedureTyped();
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSleepParamTypes_ctor

// @f4 0x140701760
namespace ns_BGSProcedureSit_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureSit)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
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
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureSit : public BGSProcedureBase
{
public:
    BGSProcedureSit();
};

BGSProcedureSit::BGSProcedureSit()
{
}
}   // namespace ns_BGSProcedureSit_ctor

// @f4 0x1407017b0
namespace ns_BGSProcedureSleep_ctor {
// src: RTTI (vtable names BGSProcedureBase and BGSProcedureSleep)

struct BGSProcedureParamInfo
{
    const char* name;
    uint32_t type;
};


void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct BGSProcedureBaseArray
{
    BGSProcedureBaseArray()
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
    BGSProcedureBase() : unknown20(false)
    {
    }
    virtual ~BGSProcedureBase();

    BGSProcedureBaseArray unknown08;
    bool unknown20;
    BGSProcedureBaseUnknown28 unknown28;
};

// src: RTTI
class BGSProcedureSleep : public BGSProcedureBase
{
public:
    BGSProcedureSleep();
};

BGSProcedureSleep::BGSProcedureSleep()
{
}
}   // namespace ns_BGSProcedureSleep_ctor

// @f4 0x1407018e0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureSit {
class IProcedure;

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
//   AutoRegisterCreator<BGSProcedureSit, BSTCreateFactoryManager<BSFixedString, IProcedure, 256>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* AutoRegisterCreator_BGSProcedureSit_BSTCreateFactoryManager_BSFixedString_IProcedure_256_ScalarDeletingDestructor(IBSTCreator<IProcedure>* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureSit

// @f4 0x140701930
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureSleep {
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
void* AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureSleep(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_BGSProcedureSleep

// @f4 0x140701980
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureSit {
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
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureSit(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureSit

// @f4 0x1407019d0
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureSleep {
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
void* AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureSleep(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_BGSProcedureSleep

// @f4 0x140701a20
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureSitParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureSitParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureSitParamTypes

// @f4 0x140701a80
namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureSleepParamTypes {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSProcedureBase_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSProcedureTyped_scalar_deleting_dtor_kProcedureSleepParamTypes(void* apArg1, int apArg2)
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
}   // namespace ns_BGSProcedureTyped_scalar_deleting_dtor_kProcedureSleepParamTypes

// @f4 0x140701ae0
namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureSitSleepExecState {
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
void* BGSTypedItem_scalar_deleting_dtor_BGSProcedureSitSleepExecState(PolymorphicObject* object, uint32_t flags)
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
}   // namespace ns_BGSTypedItem_scalar_deleting_dtor_BGSProcedureSitSleepExecState

// @f4 0x140701b30
namespace ns_BSTDerivedCreator_BGSProcedureSit_IProcedure_scalar_deleting_dtor {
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
//   BSTDerivedCreator<BGSProcedureSit, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureSit_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureSit_IProcedure_scalar_deleting_dtor

// @f4 0x140701b80
namespace ns_BSTDerivedCreator_BGSProcedureSleep_IProcedure_scalar_deleting_dtor {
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
//   BSTDerivedCreator<BGSProcedureSleep, IProcedure>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<IProcedure>* BSTDerivedCreator_BGSProcedureSleep_ScalarDeletingDestructor(IBSTCreator<IProcedure>* creator, uint32_t flags)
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
}   // namespace ns_BSTDerivedCreator_BGSProcedureSleep_IProcedure_scalar_deleting_dtor

// @f4 0x140701bd0
namespace ns_BGSProcedureSit_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureSit, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureSit
{
public:
	virtual ~BGSProcedureSit() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureSit_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureSit::BGSProcedureSit_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureSit::~BGSProcedureSit();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureSit_scalar_deleting_dtor

// @f4 0x140701c30
namespace ns_BGSProcedureSitSleepExecState_scalar_deleting_dtor {
extern "C" void BGSProcedureSitSleepExecState_RecycleChildren(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* BGSProcedureSitSleepExecState_vftable;
extern "C" void* IProcedureTreeExecState_vftable;
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" char MemoryManager_Instance_cbuffer;

struct RefCounted {
    void (__fastcall **vtable)(RefCounted*, uint32_t);
    volatile long refCount;
};

struct BGSProcedureSitSleepExecState {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    RefCounted* ref18;
};

extern "C" BGSProcedureSitSleepExecState* BGSProcedureSitSleepExecState_scalar_deleting_dtor(BGSProcedureSitSleepExecState* self, uint32_t flags)
{
    self->vtable = &BGSProcedureSitSleepExecState_vftable;
    BGSProcedureSitSleepExecState_RecycleChildren(self);
    RefCounted* ref = self->ref18;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            ref->vtable[0](ref, 1);
        }
    }
    self->vtable = &IProcedureTreeExecState_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BGSProcedureSitSleepExecState_scalar_deleting_dtor

// @f4 0x140701cc0
namespace ns_BGSProcedureSleep_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void BGSProcedureBase_dtor(void* object);

// src: RTTI (BGSProcedureSleep, vtable slot 0 is its scalar deleting destructor)
class BGSProcedureSleep
{
public:
	virtual ~BGSProcedureSleep() { BGSProcedureBase_dtor(this); }

	void* BGSProcedureSleep_scalar_deleting_dtor(unsigned int flags);
};

void* BGSProcedureSleep::BGSProcedureSleep_scalar_deleting_dtor(unsigned int flags)
{
	this->BGSProcedureSleep::~BGSProcedureSleep();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BGSProcedureSleep_scalar_deleting_dtor

// @f4 0x140701e70
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSProcedureSit_IProcedure_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_BGSProcedureSit_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureSit_IProcedure_Destroy
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140701e90
#pragma push_macro("IProcedure_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_BGSProcedureSleep_IProcedure_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef IProcedure_DESTRUCTOR_DECLARED
#define IProcedure_DESTRUCTOR_DECLARED
class IProcedure {
public:
    virtual ~IProcedure();
};
#endif

void BSTDerivedCreator_BGSProcedureSleep_IProcedure_Destroy(void*, IProcedure* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_BGSProcedureSleep_IProcedure_Destroy
#pragma pop_macro("IProcedure_DESTRUCTOR_DECLARED")

// @f4 0x140701eb0
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureSitParamTypes {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x17];
};

extern Entry kProcedureSitParamTypes_0_bRequired[];

uint8_t BGSProcedureTyped_GetParamRequired_kProcedureSitParamTypes(void* object, uint32_t index)
{
    return kProcedureSitParamTypes_0_bRequired[index].unknown000;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureSitParamTypes

// @f4 0x140701ed0
namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureSleepParamTypes {
struct Entry18b
{
	unsigned char ucValue;
	char acPad[23];
};
extern Entry18b kProcedureSleepParamTypes_0_bRequired[];

unsigned char BGSProcedureTyped_GetParamRequired_kProcedureSleepParamTypes(void* apThis, unsigned int auiIndex)
{
	return kProcedureSleepParamTypes_0_bRequired[auiIndex].ucValue;
}
}   // namespace ns_BGSProcedureTyped_GetParamRequired_kProcedureSleepParamTypes

// @f4 0x140701ef0
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureSitParamTypes {
// src: RTTI identifies the procedure parameter table element type.
struct BGSProcedureParamInfo {
    const char* name;
    const void* metadata;
    uint8_t type;
};

extern const BGSProcedureParamInfo kProcedureSitParamTypes_2[];

const char* BGSProcedureTyped_QExpectedParamName_kProcedureSitParamTypes(const void*, uint32_t index)
{
    return kProcedureSitParamTypes_2[index].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureSitParamTypes

// @f4 0x140701f10
namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureSleepParamTypes {
struct BGSProcedureParamInfo
{
    const char* name;    // 0x00
    uint64_t unk08;
    uint64_t unk10;
};

extern const BGSProcedureParamInfo kProcedureSleepParamTypes_2[];

// src: RTTI on the procedure parameter table, whose first entry is named "MinDistance".
// Looks up the parameter name stored in the table entry for the given index.
const char* BGSProcedureTyped_QExpectedParamName_kProcedureSleepParamTypes(const void* object, uint32_t index)
{
    return kProcedureSleepParamTypes_2[index].name;
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamName_kProcedureSleepParamTypes

// @f4 0x140701f30
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureSitParamTypes {
extern "C" {
    extern void* kProcedureSitParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureSitParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureSitParamTypes_0_pTypeCheck[index];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureSitParamTypes

// @f4 0x140701f50
namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureSleepParamTypes {
extern "C" {
    extern void* kProcedureSleepParamTypes_0_pTypeCheck[];
}

extern "C" void* BGSProcedureTyped_QExpectedParamType_kProcedureSleepParamTypes(void* unused_rcx, uint32_t edx) {
    uint64_t index = (uint64_t)edx * 3;
    return kProcedureSleepParamTypes_0_pTypeCheck[index];
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamType_kProcedureSleepParamTypes

// @f4 0x140701f70
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureSitParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureSitParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureSitParamTypes_0_pTypeCheck.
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

extern Entry kProcedureSitParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureSitParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureSitParamTypes(uint32_t a_index)
{
    kProcedureSitParamTypes_0_pTypeCheck[a_index].object->Unk01();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureSitParamTypes

// @f4 0x140701f90
namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureSleepParamTypes {
// BGSProcedureTyped_QExpectedParamTypeName_kProcedureSleepParamTypes: calls virtual function 1 of the object in entry a_index of the table kProcedureSleepParamTypes_0_pTypeCheck.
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

extern Entry kProcedureSleepParamTypes_0_pTypeCheck[];

struct Object {
    uint64_t unk00;  // 00

    void BGSProcedureTyped_QExpectedParamTypeName_kProcedureSleepParamTypes(uint32_t a_index);
};

void Object::BGSProcedureTyped_QExpectedParamTypeName_kProcedureSleepParamTypes(uint32_t a_index)
{
    kProcedureSleepParamTypes_0_pTypeCheck[a_index].object->Unk01();
}
}   // namespace ns_BGSProcedureTyped_QExpectedParamTypeName_kProcedureSleepParamTypes

// @f4 0x140701fb0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSitParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSitParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSitParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSitParamTypes_QType

// @f4 0x140701fc0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSleepParamTypes_QType {
class BSFixedString;
extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes;

class BGSProcedureBase;
struct BGSProcedureParamInfo;
extern const BGSProcedureParamInfo kProcedureSleepParamTypes[];

template <class Base, const BGSProcedureParamInfo* Params>
class BGSProcedureTyped;

template <>
class BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes> {
public:
    virtual const BSFixedString& QType() const;
};

const BSFixedString& BGSProcedureTyped<BGSProcedureBase, kProcedureSleepParamTypes>::QType() const
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSleepParamTypes_QType

// @f4 0x140701fd0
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

// @f4 0x140701fe0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSitParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureSitParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSitParamTypes_QTypeS

// @f4 0x140701ff0
namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSleepParamTypes_QTypeS {
// src: reasoned name

extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes[];

void* BGSProcedureTyped_BGSProcedureBase_kProcedureSleepParamTypes_QTypeS()
{
    return BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes;
}
}   // namespace ns_BGSProcedureTyped_BGSProcedureBase_kProcedureSleepParamTypes_QTypeS

// @f4 0x140702000
namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestFlyLand_Release {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTSmartPointerIntrusiveRefCount_PathingRequestFlyLand_Release(RefCounted* apObject)
{
	if (apObject && _InterlockedDecrement(&apObject->iRefCount) == 0)
		apObject->Dtor(1);
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_PathingRequestFlyLand_Release

// @f4 0x140702020
namespace ns_PathingRequestFlyLand_SetLandingRef {
struct Object
{
    void PathingRequestFlyLand_SetLandingRef(const uint32_t& value);

    uint8_t unk00[0x160];
    uint32_t value; // 0x160
};

// Sets the value.
void Object::PathingRequestFlyLand_SetLandingRef(const uint32_t& value)
{
    this->value = value;
}
}   // namespace ns_PathingRequestFlyLand_SetLandingRef

// @f4 0x140702030
namespace ns_PathingRequestFlyLand_SetLandingType {
struct Obj {
    char m_pad[0x170];
    int m_value;
};

void PathingRequestFlyLand_SetLandingType(Obj* self, int v) { self->m_value = v; }
}   // namespace ns_PathingRequestFlyLand_SetLandingType

// @f4 0x142a5f9a0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSleep {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSleep();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSleep() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSleep);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureSleep

// @f4 0x142a5f9d0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureSleep {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureSleep()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureSleep

// @f4 0x142a5f9e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSleep {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSleep();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSleep()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSleep);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSleep

// @f4 0x142a5f9f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep

// @f4 0x142a5fa00
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep

// @f4 0x142a5fa10
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep

// @f4 0x142a5fa20
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSleep {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSleep();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSleep()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSleep);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSleep

// @f4 0x142a5fa30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep

// @f4 0x142a5fa40
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureSleep {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureSleep();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureSleep);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureSleep

// @f4 0x142a5fa60
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSleep {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSleep();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSleep);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSleep

// @f4 0x142a5fa80
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSleep {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSleep();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSleep);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSleep

// @f4 0x142a5faa0
namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSleep {
extern unsigned char BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSleep();

void init_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes);
    atexit_atonexit(atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSleep);
}
}   // namespace ns_init_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSleep

// @f4 0x142a5fac0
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

// @f4 0x142a5fae0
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

// @f4 0x142a5fb00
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

// @f4 0x142a5fb20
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

// @f4 0x142a5fb40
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

// @f4 0x142a5fb60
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

// @f4 0x142a5fb80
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

// @f4 0x142a5fba0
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

// @f4 0x142a5fbc0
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

// @f4 0x142a5fbe0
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

// @f4 0x142a5fc00
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSleep {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSleep();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSleep()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSleep);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSleep

// @f4 0x142a5fc20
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

// @f4 0x142a5fc40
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

// @f4 0x142a5fc60
namespace ns_init_DEG_15_BGSProcedureSleep {
extern float DEG_1_BGSProcedureSleep;
extern float real_41700000;
extern float DEG_15_BGSProcedureSleep;

void init_DEG_15_BGSProcedureSleep()
{
	DEG_15_BGSProcedureSleep = real_41700000 * DEG_1_BGSProcedureSleep;
}
}   // namespace ns_init_DEG_15_BGSProcedureSleep

// @f4 0x142a5fc80
namespace ns_init_DEG_1_BGSProcedureSleep {
extern float DEG_TO_RAD_BGSProcedureSleep;
extern float DEG_1_BGSProcedureSleep;

void init_DEG_1_BGSProcedureSleep()
{
    DEG_1_BGSProcedureSleep = DEG_TO_RAD_BGSProcedureSleep;
}
}   // namespace ns_init_DEG_1_BGSProcedureSleep

// @f4 0x142a5fca0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureSleep {
extern unsigned char EmptyIdentifierSC_BGSProcedureSleep[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureSleep()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureSleep, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureSleep

// @f4 0x142a5fcb0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureSleep {
extern float fHk2BSScaleSC_BGSProcedureSleep;
extern float fBS2HkScaleSC_BGSProcedureSleep;

float init_bhkConvert_fBS2HkScaleSC_BGSProcedureSleep()
{
    fBS2HkScaleSC_BGSProcedureSleep = 1.0f / fHk2BSScaleSC_BGSProcedureSleep;
    return 1.0f / fHk2BSScaleSC_BGSProcedureSleep;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureSleep

// @f4 0x142a5fcd0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureSleep {
extern float DEG_15_BGSProcedureSleep;
extern float fMaxAngleToConsiderForwardC_BGSProcedureSleep;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureSleep()
{
    fMaxAngleToConsiderForwardC_BGSProcedureSleep = DEG_15_BGSProcedureSleep;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureSleep

// @f4 0x142a5fcf0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSleep {
extern float DEG_15_BGSProcedureSleep;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSleep;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSleep()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSleep = DEG_15_BGSProcedureSleep;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureSleep

// @f4 0x142a5fd10
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureSleep {
extern float DEG_1_BGSProcedureSleep;
extern float fSmallAngleS_BGSProcedureSleep;

void init_Movement_Constants_fSmallAngleS_BGSProcedureSleep()
{
    fSmallAngleS_BGSProcedureSleep = DEG_1_BGSProcedureSleep;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureSleep

// @f4 0x142a5fd30
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureSleep {
extern float DEG_1_BGSProcedureSleep;
extern float fSmallAngleSpeedS_BGSProcedureSleep;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureSleep()
{
    fSmallAngleSpeedS_BGSProcedureSleep = DEG_1_BGSProcedureSleep;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureSleep

// @f4 0x142a5fd50
namespace ns_init_kProcedureSitParamTypes {
extern int BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern unsigned char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable[];
extern unsigned char kProcedureSitParamTypes_0_bRequired;
extern void* kProcedureSitParamTypes_0_pTypeCheck;
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();

void* init_kProcedureSitParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef = BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef | 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureSitParamTypes_0_bRequired = 1;
    kProcedureSitParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    return &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
}
}   // namespace ns_init_kProcedureSitParamTypes

// @f4 0x142a5fda0
namespace ns_init_kProcedureSleepParamTypes {
extern int BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern unsigned char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable[];
extern unsigned char kProcedureSleepParamTypes_0_bRequired;
extern void* kProcedureSleepParamTypes_0_pTypeCheck;
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();

void* init_kProcedureSleepParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef = BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef | 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    kProcedureSleepParamTypes_0_bRequired = 1;
    kProcedureSleepParamTypes_0_pTypeCheck = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
    return &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
}
}   // namespace ns_init_kProcedureSleepParamTypes

// @f4 0x142a5fdf0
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

// @f4 0x142a5fe20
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
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSleep {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSleep()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureSleep

// @f4 0x142bbba80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSProcedureSleep

// @f4 0x142bbba90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureSleep

// @f4 0x142bbbaa0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureSleep

// @f4 0x142bbbab0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSleep {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSleep()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSProcedureSleep

// @f4 0x142bbbac0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureSleep

// @f4 0x142bbbad0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureSleep() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureActivateParamTypes_BGSProcedureSleep

// @f4 0x142bbbae0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSleep() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureDoneParamTypes_BGSProcedureSleep

// @f4 0x142bbbaf0
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSleep() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSitParamTypes_BGSProcedureSleep

// @f4 0x142bbbb00
namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes;
void BSFixedString_dtor(void *object);

void atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSleep() { BSFixedString_dtor(&BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes); }
}   // namespace ns_atexit_BGSProcedureTyped_ProcedureTypeName_kProcedureSleepParamTypes_BGSProcedureSleep

// @f4 0x142bbbb10
namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSAIWorldLocationPointRadius_BGSAIWorldLocation_TypeName_BGSProcedureSleep

// @f4 0x142bbbb20
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureActivateExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureActivateExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureActivateExecState_BGSProcedureSleep

// @f4 0x142bbbb30
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureSleep

// @f4 0x142bbbb40
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureSitSleepExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureSitSleepExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureSitSleepExecState_BGSProcedureSleep

// @f4 0x142bbbb50
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureSleep

// @f4 0x142bbbb60
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep

// @f4 0x142bbbb70
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureSleep

// @f4 0x142bbbb80
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep

// @f4 0x142bbbb90
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureSleep

// @f4 0x142bbbba0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureSleep

// @f4 0x142bbbbb0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureSleep

// @f4 0x142bbbbc0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureSleep

// @f4 0x142bbbbd0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSleep {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSleep() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureSleep

// @f4 0x142bbbbe0
namespace ns_atexit_BGSProcedureSit_InitSDM_autoRegBGSProcedureSit {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureSit;

void atexit_BGSProcedureSit_InitSDM_autoRegBGSProcedureSit()
{
    autoRegBGSProcedureSit = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureSit_InitSDM_autoRegBGSProcedureSit

// @f4 0x142bbbbf0
namespace ns_atexit_BGSProcedureSleep_InitSDM_autoRegBGSProcedureSleep {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_IProcedure_vftable;
extern void* autoRegBGSProcedureSleep;

void atexit_BGSProcedureSleep_InitSDM_autoRegBGSProcedureSleep()
{
    autoRegBGSProcedureSleep = &IBSTCreator_IProcedure_vftable;
}
}   // namespace ns_atexit_BGSProcedureSleep_InitSDM_autoRegBGSProcedureSleep
