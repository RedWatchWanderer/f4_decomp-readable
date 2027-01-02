// Functions of shared/ai/BGSProcedureForceGreet in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "BSHandleRefObject.h"
#include "shared/IAIWorldLocation.h"
#include "shared/IProcedureTreeExecState.h"
#include "BSFixedString.h"
#include "AIProcess.h"
#include "types/TESPackage.h"
#include "types/IPackageDataAIWorldLocationHandle.h"
#include "shared/HandleTarget.h"
#include "Actor.h"
#include "enums/BSContainer.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/HandleListHead_HandleList.h"
#include "NewOverloads.h"

// @f4 0x1406e0c10  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedureForceGreet_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}

// @f4 0x1406e0c30  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedureForceGreet_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* arEntry);
};

bool HolderStub::BGSProcedureForceGreet_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* arEntry)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (arEntry->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(arEntry);

    return *this->slot == 0;
}

// @f4 0x1406e0c70  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedureForceGreet_lambda_3917b636_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}

// @f4 0x1406e0c80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureForceGreet_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureForceGreet_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_3917b636_operator_call

// @f4 0x1406e0cd0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureForceGreet_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedureForceGreet_lambda_4b841932_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_4b841932_operator_call

// @f4 0x1406e0d30  shared/ai/BGSProcedureForceGreet.cpp:81
namespace ns_BGSProcedureForceGreet_CreateExecState {
// addr: 0x1406e0d30
// src: public symbol name, PC_PDB_2019 0x1406e0d30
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

extern BSFixedString BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;

struct BGSProcedureForceGreet { void* pad[7]; IProcedureTreeExecState* BGSProcedureForceGreet_CreateExecState(); };
IProcedureTreeExecState* BGSProcedureForceGreet::BGSProcedureForceGreet_CreateExecState()
{
    unsigned int uiHash;
    IProcedureTreeExecState* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().FindEntry(BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState, uiHash);
    if (pEntry)
    {
        LocalIBSTCreator* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace ns_BGSProcedureForceGreet_CreateExecState

// @f4 0x1406e0dd0  shared/ai/BGSProcedureForceGreet.cpp:90
namespace ns_BGSProcedureForceGreet_ValidateExecState {
class BGSProcedureForceGreet;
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

extern void* BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;

bool BGSProcedureForceGreet_ValidateExecState(const BGSProcedureForceGreet* context, IProcedureTreeExecState* arState)
{
    Result* result = arState->QType();
    return result->unknown000 == BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;
}
}   // namespace ns_BGSProcedureForceGreet_ValidateExecState

// @f4 0x1406e0e00  shared/ai/BGSProcedureForceGreet.cpp:101
namespace ns_BGSProcedureForceGreet_InitExecState {

class Actor
{
public:
    uint8_t unk00[0x20];
    BSHandleRefObject handleRef; // 0x20
    uint8_t pDialogueExecState[0x300 - 0x30];
    AIProcess* currentProcess; // 0x300
};

template <class T>
struct NiPointerHolder
{
    T* ptr;

    void Release()
    {
        ptr->handleRef.DecRefCount();
    }
};

struct BGSProcessParams
{
    Actor* actor;        // 0x00
    uint64_t pQuest;      // 0x08
    TESPackage* package; // 0x10
};

class BGSProcessContext
{
public:
    BGSProcessParams& rParams;
    IProcedureTreeExecState& rExecState;
    bool bNodeDone;
    bool bNodeSucceeded;
    bool bSuccessCompletesPackage;

    TESPackage* GetPackage() const { return rParams.package; }
};

struct BGSProcedureDialogueActivateExecState : IProcedureTreeExecState
{
    const IAIWorldLocation* loc1; // 0x08
    const IAIWorldLocation* loc2; // 0x10
    uint64_t spPathRequest_pPtr;               // 0x18
    uint32_t targetHandle;        // 0x20
    uint32_t pad24;
    void* topic;                  // 0x28
    uint64_t pDialogueExecState;               // 0x30
    bool active;                  // 0x38

    void Process(BGSProcessContext& arContext);
};

struct TopicParam
{
    uint64_t unk00;
    uint64_t unk08;
    void* topic; // 0x10
};

struct MenuTopicManager
{
    uint8_t unk00[0x5a];
    bool forceGreet; // 0x5a
};

extern uint32_t hPlayer;
extern MenuTopicManager* BSTSingletonSDMBase_pinstanceS_MenuTopicManager;

bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint32_t& handle, Actor*& outActor);
TopicParam* BGSProcedureBase_ParameterArray_GetParam_2(const void* paramArray, uint32_t index, TESPackage* package);

class BGSProcedureBase
{
public:
    virtual ~BGSProcedureBase();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState(BGSProcessContext& arContext) const;

    IPackageDataAIWorldLocationHandle* AllocateLocation(
        BGSProcessContext& arContext,
        uint32_t paramIndex,
        const IAIWorldLocation*& outLocation) const;

    uint64_t paramArray[6]; // +0x08
};

class BGSProcedureForceGreet : public BGSProcedureBase
{
public:
    virtual void InitExecState(BGSProcessContext& arContext) const;
};

// src: PC_PDB_2019 0x1406e0e00
void BGSProcedureForceGreet::InitExecState(BGSProcessContext& arContext) const
{
    if (arContext.rParams.actor->currentProcess)
    {
        BGSProcedureDialogueActivateExecState& rexecState =
            static_cast<BGSProcedureDialogueActivateExecState&>(arContext.rExecState);

        Actor* sptarget = 0;
        BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(rexecState.targetHandle, sptarget);
        NiPointerHolder<Actor> target = { sptarget };
        if (target.ptr)
        {
            rexecState.Process(arContext);
            target.Release();
        }
        else
        {
            rexecState.targetHandle = hPlayer;
            AllocateLocation(arContext, 1, rexecState.loc1);
            AllocateLocation(arContext, 2, rexecState.loc2);
            rexecState.active = true;
            TopicParam* param = BGSProcedureBase_ParameterArray_GetParam_2(&paramArray, 0, arContext.GetPackage());
            rexecState.topic = param->topic;
            BSTSingletonSDMBase_pinstanceS_MenuTopicManager->forceGreet = true;
        }
    }
}
}   // namespace ns_BGSProcedureForceGreet_InitExecState

// @f4 0x1406e0f00  shared/ai/BGSProcedureForceGreet.cpp:150
namespace ns_BGSProcedureForceGreet_InitActorLocation {
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialLocation(void* self, void* ptr);

struct VTable {
    uint64_t unk_field_1[9];
    void* (__fastcall* InitExecState)(void* self);
};

struct BGSProcedureForceGreet {
    VTable* vtable;
};

struct Inner {
    uint64_t unk_field_2;
    void* ptr;
};

struct BGSProcessContext {
    uint64_t rParams;
    Inner* rExecState;
};

extern "C" void BGSProcedureForceGreet_InitActorLocation(BGSProcedureForceGreet* self, BGSProcessContext& arContext, void* arVisitor)
{
    Inner* rexecState = arContext.rExecState;
    if (rexecState->ptr == nullptr) {
        self->vtable->InitExecState(self);
    }
    void* ptr = rexecState->ptr;
    if (ptr != nullptr) {
        BGSVisitProceduresInitActorLocation_SetInitialLocation(arVisitor, ptr);
    }
}
}   // namespace ns_BGSProcedureForceGreet_InitActorLocation

// @f4 0x1406e0f40  shared/ai/BGSProcedureForceGreet.cpp:179
namespace ns_BGSProcedureForceGreet_Process {
// addr: 0x1406e0f40
// src: reasoned name, force greet procedure process from PC_PDB_2019 0x1406e0f40

struct HandleObject
{
    void* vtbl;
    unsigned int uiHandleBits;
};

struct HandleEntry
{
    unsigned int uiBits;
    unsigned int uiPad;
    HandleObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct BSPointerHandle_Actor
{
    unsigned int iBits;
    bool IsValid() const
    {
        unsigned int idx = iBits & 0x1fffff;
        HandleEntry& e = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[idx];
        unsigned int bits = e.uiBits;
        if ((bits & 0x4000000) && !((iBits ^ bits) & 0x3e00000))
            return (e.pObject->uiHandleBits >> 11) == idx;
        return false;
    }
};

class BGSProcessContext;

class BGSProcedureDialogueActivateExecState
{
public:
    char pad00[0x20];
    BSPointerHandle_Actor hActorToSpeakTo;  // 0x20
};

void BGSProcedureDialogueActivateExecState_Process(BGSProcedureDialogueActivateExecState* pState, BGSProcessContext& arContext);

struct BGSProcessParams
{
    Actor* rProcessingActor;
};

class BGSProcessContext
{
public:
    BGSProcessParams* rParams;
    BGSProcedureDialogueActivateExecState* rExecState;
};

class BGSProcedureForceGreet
{
public:
    virtual void V0();
    virtual void Copy();
    virtual void Compare();
    virtual void Save();
    virtual void Load();
    virtual void InitItem();
    virtual void Validate();
    virtual void ValidateExecState();
    virtual void CreateExecState();
    virtual void InitExecState(BGSProcessContext& arContext);
    void BGSProcedureForceGreet_Process(BGSProcessContext& arContext);
};

void BGSProcedureForceGreet::BGSProcedureForceGreet_Process(BGSProcessContext& arContext)
{
    if (arContext.rParams->rProcessingActor->pCurrentProcess)
    {
        BGSProcedureDialogueActivateExecState* rexecState = arContext.rExecState;
        if (rexecState->hActorToSpeakTo.IsValid())
        {
            BGSProcedureDialogueActivateExecState_Process(rexecState, arContext);
            return;
        }
        InitExecState(arContext);
        if (rexecState->hActorToSpeakTo.IsValid())
            BGSProcedureDialogueActivateExecState_Process(rexecState, arContext);
    }
}
}   // namespace ns_BGSProcedureForceGreet_Process

// @f4 0x1406e1160  game/ai/AIProcess.h:1380
namespace ns_BGSProcedureForceGreet_lambda_d1445dc6_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureForceGreet_lambda_d1445dc6_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_d1445dc6_operator_call

// @f4 0x1406e1190  game/ai/AIProcess.h:1395
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedureForceGreet_lambda_011dd629_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}

// @f4 0x1406e11b0  shared/ai/BGSProcedureForceGreet.cpp:211
namespace ns_UnitTestBGSProcedureForceGreet {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedureForceGreetParamTypes;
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
}   // namespace ns_UnitTestBGSProcedureForceGreet

// @f4 0x1406e1270  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureForceGreet_lambda_ef457517_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureForceGreet_lambda_ef457517_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_ef457517_operator_call

// @f4 0x1406e12f0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedureForceGreet_lambda_354d1bf3_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedureForceGreet_lambda_354d1bf3_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_354d1bf3_operator_call

// @f4 0x1406e13a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureForceGreet_lambda_035f0817_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedureForceGreet_lambda_035f0817_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_035f0817_operator_call

// @f4 0x1406e13c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureForceGreet_lambda_035f0817_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedureForceGreet_lambda_035f0817_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_035f0817_helper_func_cdecl

// @f4 0x1406e1410  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureForceGreet_lambda_749864dd_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureForceGreet_lambda_749864dd_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureForceGreet_lambda_749864dd_operator_call

// @f4 0x1406e1460  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedureForceGreet_lambda_749864dd_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedureForceGreet_lambda_749864dd_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedureForceGreet_lambda_749864dd_helper_func_cdecl

// @f4 0x1406e14e0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureForceGreet_lambda_9e5c0428_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureForceGreet_lambda_9e5c0428_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_9e5c0428_operator_call

// @f4 0x1406e1520  game/ai/AIProcess.h:1453
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedureForceGreet_lambda_245c9307_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}

// @f4 0x1406e1560  game/ai/AIProcess.h:1441
namespace ns_BGSProcedureForceGreet_lambda_37d78912_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedureForceGreet_lambda_37d78912_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedureForceGreet_lambda_37d78912_operator_call

// @f4 0x1406e19e0  shared/ai/BGSPackageDataTopic.h:65
struct BGSPackageDataTopic {
    uint64_t unk00;
    uint64_t NameAndFlags;
    unsigned char Data[0x8];
};

void* BGSPackageDataTopic_QData(BGSPackageDataTopic* self) {
    return self->Data;
}

// @f4 0x1406e1a70  game/dialogue/MenuTopic.h:145
// An object with a byte field at 0x5a; the words below it are not read here.
struct FlagSetter
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t pInputLayer;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint16_t unk58;
    uint8_t bForceCameraRotationonStart;   // 0x5a
};

// Stores a byte into the object's field at 0x5a.
void MenuTopicManager_SetForceCameraRotation(FlagSetter* target, uint8_t abFlag)
{
    target->bForceCameraRotationonStart = abFlag;
}

// @f4 0x142a5bbc0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet {

struct HandleEntry {
    HandleTarget* target;
    uint32_t generation;
    uint32_t state;
};

enum { kHandleCount = 0x200000 };
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[kHandleCount];

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet();
int atexit_atonexit(void (*cleanup)());

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet()
{
    int remaining = kHandleCount - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject;
    do {
        --remaining;
        entry->target = 0;
        ++entry;
    } while (remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet

// @f4 0x142a5bbf0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedureForceGreet(void) {
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a5bc00  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet

// @f4 0x142a5bc10  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureForceGreet {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureForceGreet;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureForceGreet(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureForceGreet);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureForceGreet

// @f4 0x142a5bc20  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureForceGreet;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureForceGreet(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureForceGreet);
}

// @f4 0x142a5bc30  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet

// @f4 0x142a5bca0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet();

void init_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet

// @f4 0x142a5bcc0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet

// @f4 0x142a5bce0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureForceGreet();

void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureForceGreet

// @f4 0x142a5bd00  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet);
}

// @f4 0x142a5bd20  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet

// @f4 0x142a5bd40  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet

// @f4 0x142a5bd60  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureForceGreet();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureForceGreet

// @f4 0x142a5bd80  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureForceGreet();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureForceGreet);
}

// @f4 0x142a5bda0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet

// @f4 0x142a5bdc0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet

// @f4 0x142a5bde0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureForceGreet {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureForceGreet();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureForceGreet()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureForceGreet);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureForceGreet

// @f4 0x142a5be00  bscore/bscoremath.h:47
extern float DEG_1_BGSProcedureForceGreet;
extern float DEG_15_BGSProcedureForceGreet;

void init_DEG_15_BGSProcedureForceGreet()
{
	DEG_15_BGSProcedureForceGreet = 15.0f * DEG_1_BGSProcedureForceGreet;
}

// @f4 0x142a5be20  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedureForceGreet {
extern float DEG_TO_RAD_BGSProcedureForceGreet;
extern float DEG_1_BGSProcedureForceGreet;

void init_DEG_1_BGSProcedureForceGreet()
{
    DEG_1_BGSProcedureForceGreet = DEG_TO_RAD_BGSProcedureForceGreet;
}
}   // namespace ns_init_DEG_1_BGSProcedureForceGreet

// @f4 0x142a5be40  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedureForceGreet[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedureForceGreet()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedureForceGreet, 0);
}

// @f4 0x142a5be50  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureForceGreet {
extern float fHk2BSScaleSC_BGSProcedureForceGreet;
extern float fBS2HkScaleSC_BGSProcedureForceGreet;

void init_bhkConvert_fBS2HkScaleSC_BGSProcedureForceGreet()
{
    fBS2HkScaleSC_BGSProcedureForceGreet = 1.0f / fHk2BSScaleSC_BGSProcedureForceGreet;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedureForceGreet

// @f4 0x142a5be70  bspathfinding/MovementDefines.h:247
extern float DEG_15_BGSProcedureForceGreet;
extern float fMaxAngleToConsiderForwardC_BGSProcedureForceGreet;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedureForceGreet()
{
    fMaxAngleToConsiderForwardC_BGSProcedureForceGreet = DEG_15_BGSProcedureForceGreet;
}

// @f4 0x142a5be90  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureForceGreet {
extern float DEG_15_BGSProcedureForceGreet;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureForceGreet;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureForceGreet()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureForceGreet = DEG_15_BGSProcedureForceGreet;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedureForceGreet

// @f4 0x142a5beb0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureForceGreet {
extern float DEG_1_BGSProcedureForceGreet;
extern float fSmallAngleS_BGSProcedureForceGreet;

void init_Movement_Constants_fSmallAngleS_BGSProcedureForceGreet()
{
    fSmallAngleS_BGSProcedureForceGreet = DEG_1_BGSProcedureForceGreet;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedureForceGreet

// @f4 0x142a5bed0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureForceGreet {
extern float DEG_1_BGSProcedureForceGreet;
extern float fSmallAngleSpeedS_BGSProcedureForceGreet;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureForceGreet()
{
    fSmallAngleSpeedS_BGSProcedureForceGreet = DEG_1_BGSProcedureForceGreet;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSProcedureForceGreet

// @f4 0x142a5bef0  shared/ai/BGSProcedureForceGreet.cpp:54
namespace ns_init_kProcedureForceGreetParamTypes {
class BGSPackageDataTopic;
class IPackageDataAIWorldLocationHandle;
class BGSPackageDataLocation;

// src: RTTI
template <class Handle, class Data>
struct BGSPackageDataTypeCheck {
    virtual ~BGSPackageDataTypeCheck() {}
};

struct PackageDataType {
    void* checker;
    bool enabled;
    const char* name;
};

extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic;
extern BGSPackageDataTypeCheck<BGSPackageDataTopic, BGSPackageDataTopic> BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic;
extern uint32_t BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation;
extern BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation> BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
extern PackageDataType kProcedureForceGreetParamTypes_0_pTypeCheck;
extern PackageDataType kProcedureForceGreetParamTypes_1_pTypeCheck;
extern PackageDataType kProcedureForceGreetParamTypes_2_pTypeCheck;
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic();
extern void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation();

int atexit_atonexit(void (*callback)());

void init_kProcedureForceGreetParamTypes()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataTopic |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic) BGSPackageDataTypeCheck<BGSPackageDataTopic, BGSPackageDataTopic>;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic);
    }
    kProcedureForceGreetParamTypes_0_pTypeCheck.checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataTopic;
    kProcedureForceGreetParamTypes_0_pTypeCheck.enabled = true;
    kProcedureForceGreetParamTypes_0_pTypeCheck.name = "NpcWaitLocation";

    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation) BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation>;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureForceGreetParamTypes_1_pTypeCheck.checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureForceGreetParamTypes_1_pTypeCheck.enabled = true;
    kProcedureForceGreetParamTypes_1_pTypeCheck.name = "TargetTriggerLocation";

    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation & 1) == 0) {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataLocation |= 1;
        new (&BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation) BGSPackageDataTypeCheck<IPackageDataAIWorldLocationHandle, BGSPackageDataLocation>;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation);
    }
    kProcedureForceGreetParamTypes_2_pTypeCheck.checker = &BGSPackageDataTypeCheck_Instance_BGSPackageDataLocation;
    kProcedureForceGreetParamTypes_2_pTypeCheck.enabled = true;
}
}   // namespace ns_init_kProcedureForceGreetParamTypes

// @f4 0x142a5bfe0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BGSProcedureForceGreet;
extern float vBS2HkScaleSC_BGSProcedureForceGreet;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedureForceGreet;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedureForceGreet;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedureForceGreet()
{
	vBS2HkScaleSC_BGSProcedureForceGreet = fBS2HkScaleSC_BGSProcedureForceGreet;
	vBS2HkScaleSC_m128_f32_1_BGSProcedureForceGreet = fBS2HkScaleSC_BGSProcedureForceGreet;
	vBS2HkScaleSC_m128_f32_2_BGSProcedureForceGreet = fBS2HkScaleSC_BGSProcedureForceGreet;
}

// @f4 0x142a5c010  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureForceGreet {
extern float fHk2BSScaleSC_BGSProcedureForceGreet;
extern float vHk2BSScaleSC_BGSProcedureForceGreet;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedureForceGreet;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedureForceGreet;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedureForceGreet()
{
	vHk2BSScaleSC_BGSProcedureForceGreet = fHk2BSScaleSC_BGSProcedureForceGreet;
	vHk2BSScaleSC_m128_f32_1_BGSProcedureForceGreet = fHk2BSScaleSC_BGSProcedureForceGreet;
	vHk2BSScaleSC_m128_f32_2_BGSProcedureForceGreet = fHk2BSScaleSC_BGSProcedureForceGreet;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedureForceGreet

// @f4 0x142bba640
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedureForceGreet

// @f4 0x142bba6a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedureForceGreet

// @f4 0x142bba6b0
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedureForceGreet()
{
}

// @f4 0x142bba6c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureForceGreet {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureForceGreet()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedureForceGreet

// @f4 0x142bba6d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedureForceGreet

// @f4 0x142bba710
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDialogueActivateExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureDialogueActivateExecState_BGSProcedureForceGreet

// @f4 0x142bba720
namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedureForceGreet

// @f4 0x142bba730
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }

// @f4 0x142bba740
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet

// @f4 0x142bba750
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedureForceGreet

// @f4 0x142bba760
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet

// @f4 0x142bba770
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }

// @f4 0x142bba780
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedureForceGreet

// @f4 0x142bba790
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedureForceGreet

// @f4 0x142bba7a0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedureForceGreet

// @f4 0x142bba7b0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedureForceGreet() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
