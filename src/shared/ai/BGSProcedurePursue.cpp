// Functions of shared/ai/BGSProcedurePursue in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "shared/EntryManager.h"
#include "shared/Form.h"
#include "shared/IProcedure.h"
#include "shared/ManagedObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/BSTDerivedCreator.h"
#include "BSFixedString.h"
#include "enums/BSContainer.h"
#include "layout/BGSProcessContext.h"
#include "layout/BGSProcessParams.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_CpuBuffer.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "layout/HandleListHead_HandleList.h"
#include "NewOverloads.h"

// @f4 0x1406f2120  bsmain/BSModelDB.h:365
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* BGSProcedurePursue_lambda_3763db3e_ctor(PairB220* self, void* _ArHandle, void* _Pres)
{
    self->first = _ArHandle;
    self->second = _Pres;
    return self;
}

// @f4 0x1406f2140  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BGSProcedurePursue_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* arEntry);
};

bool HolderStub::BGSProcedurePursue_lambda_3763db3e_operator_call(layout::HandleListHead_HandleList* arEntry)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (arEntry->hHandle.pEntry == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = reinterpret_cast<void**>(arEntry);

    return *this->slot == 0;
}

// @f4 0x1406f2180  bsmain/BSQueuedResourceCollection.h:216
// Copies the tracked counter into this cell and returns the cell.
unsigned int* BGSProcedurePursue_lambda_3917b636_ctor(unsigned int* self, const unsigned int* _AeNewPriority)
{
    *self = *_AeNewPriority;
    return self;
}

// @f4 0x1406f2190  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedurePursue_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedurePursue_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BGSProcedurePursue_lambda_3917b636_operator_call

// @f4 0x1406f21e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePursue_lambda_4b841932_operator_call {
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
bool BGSProcedurePursue_lambda_4b841932_operator_call(void* unused, Record** aHandle)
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
}   // namespace ns_BGSProcedurePursue_lambda_4b841932_operator_call

// @f4 0x1406f2240  shared/ai/BGSProcedurePursue.cpp:85
namespace ns_BGSProcedurePursue_CreateExecState {
// addr: 0x1406f2240
// src: public symbol name, PC_PDB_2019 0x1406f2240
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

extern BSFixedString BGSTypedItem_TypeName_BGSProcedureFollowExecState;

struct BGSProcedurePursue { void* pad[7]; IProcedureTreeExecState* BGSProcedurePursue_CreateExecState(); };
IProcedureTreeExecState* BGSProcedurePursue::BGSProcedurePursue_CreateExecState()
{
    unsigned int uiHash;
    IProcedureTreeExecState* pState = 0;
    const FactoryEntry* pEntry = BSTSingletonImplicit_QInstance_IProcedureTreeExecState().FindEntry(BGSTypedItem_TypeName_BGSProcedureFollowExecState, uiHash);
    if (pEntry)
    {
        LocalIBSTCreator* pCreator = pEntry->value;
        if (pCreator)
            pState = pCreator->Create();
    }
    return pState;
}
}   // namespace ns_BGSProcedurePursue_CreateExecState

// @f4 0x1406f24b0  shared/ai/BGSProcedurePursue.cpp:182
extern "C" void* BGSProcedureBase_ParameterArray_GetParam_2(void* self, uint64_t key, void* arg);
extern "C" void BGSVisitProceduresInitActorLocation_SetInitialTarget(void* self, void* arg);

extern "C" void BGSProcedurePursue_InitActorLocation(void* self, layout::BGSProcessContext* arContext, void* arVisitor)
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

// @f4 0x1406f26f0  game/ai/AIProcess.h:1380
namespace ns_BGSProcedurePursue_lambda_c30c72ca_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedurePursue_lambda_c30c72ca_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePursue_lambda_c30c72ca_operator_call

// @f4 0x1406f2720  game/ai/AIProcess.h:1395
namespace ns_BGSProcedurePursue_lambda_3299a10c_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSProcedurePursue_lambda_3299a10c_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePursue_lambda_3299a10c_operator_call

// @f4 0x1406f2740  shared/ai/BGSProcedurePursue.cpp:234
namespace ns_UnitTestBGSProcedurePursue {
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
    extern BSFixedString BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes;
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
    const BSFixedString& k = BGSProcedureTyped_ProcedureTypeName_kProcedurePursueParamTypes;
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
}   // namespace ns_UnitTestBGSProcedurePursue

// @f4 0x1406f2800  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedurePursue_lambda_60bb6460_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, layout::BSResource_Entry_CpuBuffer* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedurePursue_lambda_60bb6460_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_CpuBuffer* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedurePursue_lambda_60bb6460_operator_call

// @f4 0x1406f2880  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSProcedurePursue_lambda_38e8263d_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSProcedurePursue_lambda_38e8263d_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSProcedurePursue_lambda_38e8263d_operator_call

// @f4 0x1406f2930  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePursue_lambda_36e75037_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSProcedurePursue_lambda_36e75037_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedurePursue_lambda_36e75037_operator_call

// @f4 0x1406f2950  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePursue_lambda_36e75037_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSProcedurePursue_lambda_36e75037_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSProcedurePursue_lambda_36e75037_helper_func_cdecl

// @f4 0x1406f29a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePursue_lambda_a94a8536_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t Ctrl;  // 0C
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSProcedurePursue_lambda_a94a8536_operator_call(void* context, Entry** aHandle)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *aHandle;
    uint32_t state = entry->Ctrl & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSProcedurePursue_lambda_a94a8536_operator_call

// @f4 0x1406f29f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSProcedurePursue_lambda_a94a8536_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSProcedurePursue_lambda_a94a8536_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSProcedurePursue_lambda_a94a8536_helper_func_cdecl

// @f4 0x1406f2a70  game/ai/AIProcess.h:1441
namespace ns_BGSProcedurePursue_lambda_ed03cadd_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedurePursue_lambda_ed03cadd_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePursue_lambda_ed03cadd_operator_call

// @f4 0x1406f2ab0  game/ai/AIProcess.h:1453
namespace ns_BGSProcedurePursue_lambda_6da1504d_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSProcedurePursue_lambda_6da1504d_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePursue_lambda_6da1504d_operator_call

// @f4 0x1406f2af0  game/ai/AIProcess.h:1441
namespace ns_BGSProcedurePursue_lambda_d7893c45_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSProcedurePursue_lambda_d7893c45_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSProcedurePursue_lambda_d7893c45_operator_call

// @f4 0x142a5e460  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePursue {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePursue();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePursue() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePursue);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSProcedurePursue

// @f4 0x142a5e490  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSProcedurePursue()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a5e4a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue

// @f4 0x142a5e4b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue

// @f4 0x142a5e4c0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue

// @f4 0x142a5e4d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue

// @f4 0x142a5e560  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePursue {
extern unsigned char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePursue();

void init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePursue

// @f4 0x142a5e580  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureFollowExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue();

void init_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureFollowExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue

// @f4 0x142a5e5a0  shared/ai/BGSTypedItem.h:57
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeProcedure[];
void BSFixedString_ctor(void* string);
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePursue();
int atexit_atonexit(void (*callback)());

// src: REASONED; Initializes the fixed string and registers its release.
void init_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePursue() {
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeProcedure);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePursue);
}

// @f4 0x142a5e5c0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue {
extern unsigned char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue();

void init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue

// @f4 0x142a5e5e0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue();

void init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue

// @f4 0x142a5e600  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue {
extern unsigned char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue();

void init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue

// @f4 0x142a5e620  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue

// @f4 0x142a5e640  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue

// @f4 0x142a5e660  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue();

void init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue

// @f4 0x142a5e680  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue {
extern unsigned char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue();

void init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName);
    atexit_atonexit(atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue

// @f4 0x142a5e6a0  shared/ai/BGSTypedItem.h:57
namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue {
extern unsigned char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState[];
void BSFixedString_ctor(void*);
void atexit_atonexit(void (*)());
void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue();

void init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue()
{
    BSFixedString_ctor(BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState);
    atexit_atonexit(atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue);
}
}   // namespace ns_init_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue

// @f4 0x142a5e6c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSProcedurePursue {
extern float DEG_1_BGSProcedurePursue;
extern float DEG_15_BGSProcedurePursue;

void init_DEG_15_BGSProcedurePursue()
{
	DEG_15_BGSProcedurePursue = 15.0f * DEG_1_BGSProcedurePursue;
}
}   // namespace ns_init_DEG_15_BGSProcedurePursue

// @f4 0x142a5e6e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSProcedurePursue {
extern float DEG_TO_RAD_BGSProcedurePursue;
extern float DEG_1_BGSProcedurePursue;

void init_DEG_1_BGSProcedurePursue()
{
    DEG_1_BGSProcedurePursue = DEG_TO_RAD_BGSProcedurePursue;
}
}   // namespace ns_init_DEG_1_BGSProcedurePursue

// @f4 0x142a5e700  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSProcedurePursue[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSProcedurePursue()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSProcedurePursue, 0);
}

// @f4 0x142a5e710  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedurePursue {
extern float       fHk2BSScaleSC_BGSProcedurePursue;
extern float       fBS2HkScaleSC_BGSProcedurePursue;

// Static initialiser: a constant divided by a setting's value.
void init_bhkConvert_fBS2HkScaleSC_BGSProcedurePursue()
{
    fBS2HkScaleSC_BGSProcedurePursue = 1.0f / fHk2BSScaleSC_BGSProcedurePursue;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSProcedurePursue

// @f4 0x142a5e730  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedurePursue {
extern float DEG_15_BGSProcedurePursue;
extern float fMaxAngleToConsiderForwardC_BGSProcedurePursue;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedurePursue()
{
    fMaxAngleToConsiderForwardC_BGSProcedurePursue = DEG_15_BGSProcedurePursue;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSProcedurePursue

// @f4 0x142a5e750  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePursue {
extern float DEG_15_BGSProcedurePursue;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePursue;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePursue()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePursue = DEG_15_BGSProcedurePursue;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSProcedurePursue

// @f4 0x142a5e770  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedurePursue {
extern float DEG_1_BGSProcedurePursue;
extern float fSmallAngleS_BGSProcedurePursue;

void init_Movement_Constants_fSmallAngleS_BGSProcedurePursue()
{
    fSmallAngleS_BGSProcedurePursue = DEG_1_BGSProcedurePursue;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSProcedurePursue

// @f4 0x142a5e790  bspathfinding/MovementDefines.h:208
extern float DEG_1_BGSProcedurePursue;
extern float fSmallAngleSpeedS_BGSProcedurePursue;

void init_Movement_Constants_fSmallAngleSpeedS_BGSProcedurePursue()
{
    fSmallAngleSpeedS_BGSProcedurePursue = DEG_1_BGSProcedurePursue;
}

// @f4 0x142a5e7b0  shared/ai/BGSProcedurePursue.cpp:57
namespace ns_init_kProcedurePursueParamTypes {
extern void* kProcedurePursueParamTypes_0_pTypeCheck;
extern void* kProcedurePursueParamTypes_1_pTypeCheck;
extern void* kProcedurePursueParamTypes_2_pTypeCheck;
extern void* kProcedurePursueParamTypes_3_pTypeCheck;
extern IPackageDataTypeCheck* pTypeCheckTarget;
extern IPackageDataTypeCheck* pTypeCheckLocation;
class IPackageDataTypeCheck;
extern IPackageDataTypeCheck* pTypeCheckBool;

void init_kProcedurePursueParamTypes()
{
    kProcedurePursueParamTypes_0_pTypeCheck = pTypeCheckTarget;
    kProcedurePursueParamTypes_1_pTypeCheck = pTypeCheckLocation;
    kProcedurePursueParamTypes_2_pTypeCheck = pTypeCheckLocation;
    kProcedurePursueParamTypes_3_pTypeCheck = pTypeCheckBool;
}
}   // namespace ns_init_kProcedurePursueParamTypes

// @f4 0x142a5e7f0  shared/ai/BGSProcedurePursue.cpp:53
namespace ns_init_pTypeCheckBool {
extern int BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool;
extern unsigned char BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable[];
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
extern void* pTypeCheckBool;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool();

void init_pTypeCheckBool()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_BGSPackageDataBool |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataBool = BGSPackageDataTypeCheck_BGSPackageDataBool_BGSPackageDataBool_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_BGSPackageDataBool);
    }
    pTypeCheckBool = &BGSPackageDataTypeCheck_Instance_BGSPackageDataBool;
}
}   // namespace ns_init_pTypeCheckBool

// @f4 0x142a5e840  shared/ai/BGSProcedurePursue.cpp:52
namespace ns_init_pTypeCheckLocation {
extern int BGSPackageDataTypeCheck_local_static_guard_IPackageDataAIWorldLocationHandle_BGSPackageDataRef;
extern unsigned char BGSPackageDataTypeCheck_vftable_BGSPackageDataRef[];
extern void* BGSPackageDataTypeCheck_Instance_BGSPackageDataRef;
extern void* pTypeCheckLocation;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_IPackageDataAIWorldLocationHandle_BGSPackageDataRef();

void init_pTypeCheckLocation()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_IPackageDataAIWorldLocationHandle_BGSPackageDataRef & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IPackageDataAIWorldLocationHandle_BGSPackageDataRef |= 1;
        BGSPackageDataTypeCheck_Instance_BGSPackageDataRef = BGSPackageDataTypeCheck_vftable_BGSPackageDataRef;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IPackageDataAIWorldLocationHandle_BGSPackageDataRef);
    }
    pTypeCheckLocation = &BGSPackageDataTypeCheck_Instance_BGSPackageDataRef;
}
}   // namespace ns_init_pTypeCheckLocation

// @f4 0x142a5e890  shared/ai/BGSProcedurePursue.cpp:51
namespace ns_init_pTypeCheckTarget {
extern int BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef;
extern unsigned char BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable[];
extern void* BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
extern void* pTypeCheckTarget;
void* atexit_atonexit(void (*)());
void atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef();

void init_pTypeCheckTarget()
{
    if ((BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef & 1) == 0)
    {
        BGSPackageDataTypeCheck_local_static_guard_IAITarget_BGSPackageDataRef |= 1;
        BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance = BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_vftable;
        atexit_atonexit(atexit_BGSPackageDataTypeCheck_Instance_IAITarget_BGSPackageDataRef);
    }
    pTypeCheckTarget = &BGSPackageDataTypeCheck_IAITarget_BGSPackageDataRef_QInstanceS_Instance;
}
}   // namespace ns_init_pTypeCheckTarget

// @f4 0x142a5e8e0  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedurePursue {
extern float fBS2HkScaleSC_BGSProcedurePursue;
extern float vBS2HkScaleSC_BGSProcedurePursue;
extern float vBS2HkScaleSC_m128_f32_1_BGSProcedurePursue;
extern float vBS2HkScaleSC_m128_f32_2_BGSProcedurePursue;

void init_bhkConvert_vBS2HkScaleSC_BGSProcedurePursue()
{
	vBS2HkScaleSC_BGSProcedurePursue = fBS2HkScaleSC_BGSProcedurePursue;
	vBS2HkScaleSC_m128_f32_1_BGSProcedurePursue = fBS2HkScaleSC_BGSProcedurePursue;
	vBS2HkScaleSC_m128_f32_2_BGSProcedurePursue = fBS2HkScaleSC_BGSProcedurePursue;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSProcedurePursue

// @f4 0x142a5e910  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedurePursue {
extern float fHk2BSScaleSC_BGSProcedurePursue;
extern float vHk2BSScaleSC_BGSProcedurePursue;
extern float vHk2BSScaleSC_m128_f32_1_BGSProcedurePursue;
extern float vHk2BSScaleSC_m128_f32_2_BGSProcedurePursue;

void init_bhkConvert_vHk2BSScaleSC_BGSProcedurePursue()
{
	vHk2BSScaleSC_BGSProcedurePursue = fHk2BSScaleSC_BGSProcedurePursue;
	vHk2BSScaleSC_m128_f32_1_BGSProcedurePursue = fHk2BSScaleSC_BGSProcedurePursue;
	vHk2BSScaleSC_m128_f32_2_BGSProcedurePursue = fHk2BSScaleSC_BGSProcedurePursue;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSProcedurePursue

// @f4 0x142bbb3a0
extern "C" extern NiPtrElem BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[1 << 21];

// Original: dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries'. src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = (1 << 21) - 1;
    NiPtrElem* p = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + (1 << 21);
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142bbb400
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSProcedurePursue

// @f4 0x142bbb410
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSProcedurePursue

// @f4 0x142bbb420
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSProcedurePursue

// @f4 0x142bbb430
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSProcedurePursue

// @f4 0x142bbb480
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureDoneExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureDoneExecState_IProcedureTreeExecState_TypeName); }

// @f4 0x142bbb490
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureFollowExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureFollowExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureFollowExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureFollowExecState_BGSProcedurePursue

// @f4 0x142bbb4a0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeProcedure,BGSProcedureTreeConditionalItem>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeProcedure;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeProcedure); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeProcedure_BGSProcedurePursue

// @f4 0x142bbb4b0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandom,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeRandom_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue

// @f4 0x142bbb4c0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeRandomExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeRandomExecState_BGSProcedurePursue

// @f4 0x142bbb4d0
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequence,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeSequence_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue

// @f4 0x142bbb4e0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSequenceExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSequenceExecState_BGSProcedurePursue

// @f4 0x142bbb4f0
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneous,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneous_BGSProcedurePursue

// @f4 0x142bbb500
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeSimultaneousExecState,IProcedureTreeExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeSimultaneousExecState_BGSProcedurePursue

// @f4 0x142bbb510
namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStacked,BGSProcedureTreeBranch>::TypeName'

extern char BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName); }
}   // namespace ns_atexit_BGSTypedItem_BGSProcedureTreeStacked_BGSProcedureTreeBranch_TypeName_BGSProcedurePursue

// @f4 0x142bbb520
namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSTypedItem<BGSProcedureTreeStackedExecState,BGSProcedureTreeOneChildExecState>::TypeName'

extern char BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState;
void BSFixedString_dtor(void *object);

void atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue() { BSFixedString_dtor(&BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState); }
}   // namespace ns_atexit_BGSTypedItem_TypeName_BGSProcedureTreeStackedExecState_BGSProcedurePursue
