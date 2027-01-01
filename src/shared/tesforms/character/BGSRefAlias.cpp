// Functions of shared/tesforms/character/BGSRefAlias in the original source (src: PDB 1.10.155).
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYNOTHROW_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "TESForm.h"
#include <atomic>
#include "BSHandleRefObject.h"
#include "NiPointer.h"
#include "shared/BucketNode.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/HashMapCtl.h"
#include "shared/ManagedObject.h"
#include "shared/MapEntry.h"
#include "shared/OwnedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/HashEntry.h"
#include "shared/HashTable.h"
#include "shared/KeyObject.h"
#include "shared/ScatterTableEntry.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include "shared/TESCondition.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "shared/ScatterEntry.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"
#include "types/BGSMessage.h"
#include "types/TESFaction.h"
#include "types/QueuedPromoteQuestTask.h"
#include "enums/BSContainer.h"
#include "layout/BGSRefAlias.h"
#include "layout/BGSRefAlias_GenericFillData.h"
#include "layout/BSResource_RHandleType_Entry_BSAnimationDBData.h"
#include "layout/BSResource_RHandleType_Entry_NiNode.h"
#include "BSTArray.inl"
#include "shared/BSTTuple.h"
#include "BSTScatterTable.h"
#include "BSTHashMap.h"

// @f4 0x140579de0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSRefAlias_lambda_3917b636_operator_call {
struct lambda_3917b636 { int aeNewPriority; };   // the members used here

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSRefAlias_lambda_3917b636_operator_call(lambda_3917b636* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, key->aeNewPriority);
    }
    return false;
}
}   // namespace ns_BGSRefAlias_lambda_3917b636_operator_call

// @f4 0x140579e30  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefAlias_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSRefAlias_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSRefAlias_lambda_4b841932_operator_call

// @f4 0x140579e80  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int BGSRefAlias_lambda_3606ad33_operator_call(void* self, Closable21e* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x140579eb0  shared/tesforms/character/BGSBaseAlias.h:166
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void UpdateFromExternalAlias();          // 0x30
};

// Closes the object when it exists; always reports success.
int BGSRefAlias_lambda_3606ad33_helper_func_cdecl(Closable221* apAlias)
{
    if (apAlias != NULL) {
        apAlias->UpdateFromExternalAlias();
    }
    return 1;
}

// @f4 0x140579ee0  shared/tesforms/character/BGSRefAlias.cpp:93
namespace ns_BGSRefAlias_ctor {
class BSFixedString {
public:
    BSFixedString(const char* string);

    const char* data;
};

class BGSBaseAlias {
public:
    __forceinline BGSBaseAlias() : name(0) {}
    virtual ~BGSBaseAlias();

    BSFixedString name;
    struct Data {
        __forceinline Data() : owner(0), aliasID(0xffffffff), flags(0), fillType(0) {}

        void* owner;
        uint32_t aliasID;
        uint32_t flags;
        uint16_t fillType;
    } data;
};

class BGSRefAlias : public BGSBaseAlias {
public:
    __forceinline BGSRefAlias() {}
    virtual ~BGSRefAlias();

    BGSRefAlias* BGSRefAlias_ctor();

    struct Data {
        __forceinline Data() : unk00(0), unk08(0), unk10(0) {}

        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
    } FillData;
    struct Tail {
        __forceinline Tail() : value(0) {}

        uint64_t value;
    } pConditions;
};

// Constructs the reference alias in place.
BGSRefAlias* BGSRefAlias::BGSRefAlias_ctor() {
    this->BGSRefAlias::BGSRefAlias();
    return this;
}
}   // namespace ns_BGSRefAlias_ctor

// @f4 0x140579f40  shared/tesforms/character/BGSRefAlias.cpp:121
namespace ns_BGSRefAlias_ctor_TESQuest_uint {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);

    const char* data;
};

class TESQuest;

// What every quest alias has.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSBaseAlias {
public:
    BGSBaseAlias(TESQuest* quest, uint32_t aliasID) : name(0), owningQuest(quest),
        aliasID(aliasID), flags(0), fillType(0) {}
    BGSBaseAlias(TESQuest* quest, uint32_t aliasID, BSFixedString& name) : name(name), owningQuest(quest),
        aliasID(aliasID), flags(0), fillType(0) {}
    virtual ~BGSBaseAlias();

    BSFixedString name;
    TESQuest* owningQuest;
    uint32_t aliasID;
    uint32_t flags;
    uint16_t fillType;
};

// A pointer that starts empty.  src: reasoned
template <class T>
struct EmptyPointer {
    EmptyPointer() : object(0) {}

    T* object;
};

// A quest alias that holds a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSRefAlias : public BGSBaseAlias {
public:
    BGSRefAlias(TESQuest* quest, uint32_t aliasID);

    ~BGSRefAlias();
    EmptyPointer<void> fillData0;
    EmptyPointer<void> fillData1;
    EmptyPointer<void> fillData2;
    EmptyPointer<void> conditions;
};

// src: modding community (Buffout 4 PDB)
BGSRefAlias::BGSRefAlias(TESQuest* apQuest, uint32_t aiID) : BGSBaseAlias(apQuest, aiID)
{
}
}   // namespace ns_BGSRefAlias_ctor_TESQuest_uint

// @f4 0x140579fb0  shared/tesforms/character/BGSRefAlias.cpp:149
namespace ns_BGSRefAlias_ctor_BSFixedString {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);


// A string kept once in the engine's string table.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BSFixedString {
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);

    const char* pData;
};

class TESQuest;

// What every quest alias has.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSBaseAlias {
public:
    BGSBaseAlias(TESQuest* quest, uint32_t aliasID) : name(0), owningQuest(quest),
        aliasID(aliasID), flags(0), fillType(0) {}
    BGSBaseAlias(TESQuest* quest, uint32_t aliasID, BSFixedString& name) : name(name), owningQuest(quest),
        aliasID(aliasID), flags(0), fillType(0) {}
    virtual ~BGSBaseAlias();

    BSFixedString name;
    TESQuest* owningQuest;
    uint32_t aliasID;
    uint32_t flags;
    uint16_t fillType;
};

// A pointer that starts empty.  src: reasoned
template <class T>
struct EmptyPointer {
    EmptyPointer() : object(0) {}

    T* object;
};

// A quest alias that holds a reference.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class BGSRefAlias : public BGSBaseAlias {
public:
    BGSRefAlias(TESQuest* quest, uint32_t aliasID, BSFixedString& name);

    ~BGSRefAlias();
    EmptyPointer<void> fillData0;
    EmptyPointer<void> fillData1;
    EmptyPointer<void> fillData2;
    EmptyPointer<void> conditions;
};

// src: modding community (Buffout 4 PDB)
BGSRefAlias::BGSRefAlias(TESQuest* apQuest, uint32_t aiID, BSFixedString& aName) : BGSBaseAlias(apQuest, aiID, aName)
{
}
}   // namespace ns_BGSRefAlias_ctor_BSFixedString

// @f4 0x14057aaf0  shared/tesforms/character/BGSRefAlias.cpp:232
namespace ns_BGSRefAlias_KillSDM {

struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0c;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
    uint64_t m_arrayPart;
};

struct LocalMemoryManager;
extern LocalMemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(LocalMemoryManager* manager, int* state);
void MemoryManager_Deallocate(LocalMemoryManager* manager, void* memory, bool aligned);  // src: symbol map (MemoryManager::Deallocate)

void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESContainer(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_SpellItem(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESFaction(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_TESPackage(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeywordForm(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSMessage(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSOverridePackCollection(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeyword(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSBaseAlias_uint(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESLevItem(void* key, void* value);
void BSTScatterTableKernel_NoOpFunctor_BGSVoiceType(void* key, void* value);
void BSTScatterTableBase_KillTable_BGSBaseAlias_BSTArray(HashTable* table, void* unused, bool freeEntries);

extern HashTable BGSBaseAlias_AllForceIntoMap_at_8;
extern HashTable BGSBaseAlias_AllLinkedExternalMap_at_8;
extern HashTable BGSRefAlias_AllContainersMap_at_8;
extern HashTable BGSRefAlias_AllSpellArraysMap_at_8;
extern HashTable BGSRefAlias_AllFactionArraysMap_at_8;
extern HashTable BGSRefAlias_AllPackageArraysMap_at_8;
extern HashTable BGSRefAlias_AllKeywordDataMap_at_8;
extern HashTable BGSRefAlias_AllDisplayNamesMap_at_8;
extern HashTable BGSRefAlias_AllOverridePacksMap_at_8;
extern HashTable BGSRefAlias_AllLinkedAliasAMap_at_8;
extern HashTable AllDeathItemMap_at_8;
extern HashTable AllForcedVoiceMap_at_8;

template <void (*DestroyEntry)(void*, void*)>
__forceinline void Clear(HashTable* table)
{
    HashEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                DestroyEntry(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        entry = table->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entry, false);
        table->capacity = 0;
        table->entries = 0;
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->unk0c = table->capacity;
}

// Empties every lookup table of the set and frees their entry arrays.
void BGSRefAlias_KillSDM()
{
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESContainer>(&BGSRefAlias_AllContainersMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_SpellItem>(&BGSRefAlias_AllSpellArraysMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESFaction>(&BGSRefAlias_AllFactionArraysMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_TESPackage>(&BGSRefAlias_AllPackageArraysMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeywordForm>(&BGSRefAlias_AllKeywordDataMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSMessage>(&BGSRefAlias_AllDisplayNamesMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSOverridePackCollection>(&BGSRefAlias_AllOverridePacksMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_BGSKeyword>(&BGSRefAlias_AllLinkedAliasAMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSBaseAlias_uint>(&BGSBaseAlias_AllForceIntoMap_at_8);
    uint32_t unused;
    BSTScatterTableBase_KillTable_BGSBaseAlias_BSTArray(&BGSBaseAlias_AllLinkedExternalMap_at_8, &unused, true);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSRefAlias_TESLevItem>(&AllDeathItemMap_at_8);
    Clear<BSTScatterTableKernel_NoOpFunctor_BGSVoiceType>(&AllForcedVoiceMap_at_8);
}
}   // namespace ns_BGSRefAlias_KillSDM

// @f4 0x14057b8d0  shared/tesforms/character/BGSRefAlias.cpp:426
namespace ns_BGSRefAlias_GetLinkedRef {
class TESQuest;
class BGSRefAlias;

template <uint32_t IndexBits, uint32_t GenerationBits>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(uint32_t auiBits) : iBits(auiBits) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arOther) : iBits(arOther.iBits) {}

    uint32_t iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() {}
    BSPointerHandle(uint32_t auiBits) : H(auiBits) {}
    BSPointerHandle(const BSPointerHandle& arOther) : H(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct LinkedRefEntry
{
    BGSKeyword* pKeyword;
    uint32_t uiAliasID;
};

struct LinkedRefArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
    int32_t FindKeyword(const BGSKeyword* const& arKeyword) const
    {
        int32_t iResult = -1;
        for (uint32_t i = 0; i < size && iResult == -1; ++i)
        {
            if (arKeyword == static_cast<LinkedRefEntry*>(data)[i].pKeyword)
                iResult = static_cast<int32_t>(i);
        }
        return iResult;
    }
};

struct AliasLinkedRefNode
{
    const BGSRefAlias* pKey;
    LinkedRefArray* pValue;
    AliasLinkedRefNode* pNext;
};

struct AliasLinkedRefMap
{
    uint32_t uiReserved00;
    uint32_t uiReserved04;
    uint32_t uiReserved08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    AliasLinkedRefNode* pTerminator;
    uint64_t uiReserved20;
    AliasLinkedRefNode* pEntries;

    static size_t CalcHash(const BGSRefAlias* const& arKey)
    {
        return static_cast<size_t>(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(arKey) >> 3));
    }

    AliasLinkedRefNode* FindEntry(const BGSRefAlias* const& arKey) const
    {
        if (!pEntries)
            return 0;

        AliasLinkedRefNode* pEntry = &pEntries[CalcHash(arKey) & static_cast<size_t>(uiCapacity - 1)];
        AliasLinkedRefNode* pResult = 0;
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->pKey == arKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry != 0 && pEntry != pTerminator);
        }
        return pResult;
    }

    bool GetAt(const BGSRefAlias* const& arKey, LinkedRefArray*& arValue) const
    {
        AliasLinkedRefNode* pEntry = FindEntry(arKey);
        if (pEntry)
        {
            arValue = pEntry->pValue;
            return true;
        }
        return false;
    }
};

class TESQuest
{
public:
    ObjectRefHandle GetAliasedRef(uint32_t auiAliasID) const;
};

class BGSBaseAlias
{
public:
    virtual ~BGSBaseAlias();

    const char* AliasName;
    TESQuest* pOwningQuest;
    uint32_t uiAliasID;
    uint32_t uiFlags;
};

class BGSRefAlias : public BGSBaseAlias
{
public:
    uint64_t uiFillTypeAndPad;
    uint64_t FillData_iData1;
    uint64_t FillData_iData2;
    uint64_t FillData_iData3;
    TESCondition* pConditions;

    ObjectRefHandle GetLinkedRef(BGSKeyword* apKeyword) const;
};

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern AliasLinkedRefMap BGSRefAlias_AllLinkedAliasAMap;

// src: PC_PDB_2019 0x14057b8d0
ObjectRefHandle BGSRefAlias::GetLinkedRef(BGSKeyword* apKeyword) const
{
    ObjectRefHandle hResult(BSUntypedPointerHandle_21_5_hNull);
    LinkedRefArray* pLinkedRefs = 0;
    if (BGSRefAlias_AllLinkedAliasAMap.GetAt(this, pLinkedRefs) && pLinkedRefs)
    {
        int32_t iFoundIndex = pLinkedRefs->FindKeyword(apKeyword);
        if (iFoundIndex != -1)
        {
            const LinkedRefEntry* pEntries = static_cast<const LinkedRefEntry*>(pLinkedRefs->data);
            TESQuest* pQuest = pOwningQuest;
            hResult = pQuest->GetAliasedRef(pEntries[static_cast<uint32_t>(iFoundIndex)].uiAliasID);
        }
    }
    return hResult;
}
}   // namespace ns_BGSRefAlias_GetLinkedRef

// @f4 0x14057d2f0  shared/tesforms/character/BGSRefAlias.cpp:898
namespace ns_BGSRefAlias_InitItem {
class TESForm;
class TESQuest;
class BGSRefAlias;
struct BoundFormMethods {
    void *baseOperations[0x2e];
    bool (*IsBoundObject)(const TESForm *);
};
class TESFileArray;
class TESForm {
  public:
    enum Type { Enchantment = 0x18, Package = 0x52 };
    virtual ~TESForm();
    const TESFileArray* SourceFiles;
    unsigned iFormFlags, iFormID;
    bool isInitialized() const { return ((iFormFlags >> 3) & 1) != 0; }
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
    bool isBoundObject() const {
        return (*reinterpret_cast<BoundFormMethods *const *>(this))->IsBoundObject(this);
    }
};
class TESQuest : public TESForm {};
class TESBoundObject : public TESForm {};
class TESNPC : public TESForm {
  public:
    char actorData[0x70 - sizeof(TESForm)];
    unsigned actorFlags;
    bool isUnique() const { return ((actorFlags >> 5) & 1) != 0; }
};
class TESPackage : public TESForm {
  public:
    char packageData[0x70 - sizeof(TESForm)];
    TESQuest *ownerQuest;
    unsigned resolvedOwnerID();
};
class SpellItem : public TESForm {};
class TESLevItem : public TESForm {};
class BGSVoiceType : public TESForm {};

struct TESFile;
extern TESFile *TESForm_GetFile(TESForm *, int);
extern void TESForm_AddCompileIndex(unsigned &, TESFile *);
extern TESForm *TESForm_GetFormByNumericID(unsigned);
extern bool TESContainer_ContainerCanHoldType(unsigned);
inline unsigned TESPackage::resolvedOwnerID() {
    unsigned ownerID = static_cast<unsigned>(reinterpret_cast<uintptr_t>(ownerQuest));
    TESForm_AddCompileIndex(ownerID, TESForm_GetFile(this, -1));
    return ownerID;
}
extern void TESCondition_InitItem(TESCondition *, TESQuest *);

template <class T> static inline void resolve(T *&value, TESForm *context, unsigned &id) {
    id = static_cast<unsigned>(reinterpret_cast<uintptr_t>(value));
    if (id && context) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(context, -1));
        value = dynamic_cast<T *>(TESForm_GetFormByNumericID(id));
    }
}
struct AliasComponent {
    void **vtable;
    void link(TESQuest *quest) {
        typedef void (*Link)(AliasComponent *, TESQuest *);
        reinterpret_cast<Link>(vtable[4])(this, quest);
    }
};
extern void BGSOverridePackCollection_ValidateDataForQuest(AliasComponent *, TESQuest *);
struct KeywordEntry {
    BGSKeyword *keyword;
    void *data;
};
template <class T> struct AliasArray : BSTArrayHeapAllocator, BSTArrayBase {
    T &at(unsigned index) const { return static_cast<T *>(data)[index]; }
};
template <class T> struct AliasMap {
    struct Entry {
        BGSRefAlias *key;
        T value;
        Entry *next;
        void assign(BGSRefAlias *source, T data, Entry *link) {
            key = source;
            value = data;
            next = link;
        }
    };
    unsigned metadata, capacity, freeCount, freeIndex;
    Entry *sentinel;
    void *allocator;
    Entry *entries;
    unsigned bucketMask() const { return capacity - 1; }
    Entry *bucketFromHash(unsigned hash, unsigned mask) const {
        return entries + (static_cast<size_t>(hash) & mask);
    }
    Entry *bucket(BGSRefAlias *key) const {
        unsigned hash = static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
        return entries + (static_cast<size_t>(hash) & (capacity - 1));
    }
    Entry *find(BGSRefAlias *key) const {
        if (!entries)
            return 0;
        Entry *entry = bucket(key);
        if (!entry || !entry->next)
            return 0;
        while (entry) {
            if (entry->key == key)
                break;
            entry = entry->next;
            if (entry && entry == sentinel)
                return 0;
        }
        return entry;
    }
    bool updateExisting(Entry *entry, BGSRefAlias *key, T value) {
        do {
            if (entry->key == key) {
                entry->value = value;
                return true;
            }
            entry = entry->next;
        } while (entry != sentinel);
        return false;
    }
    T get(BGSRefAlias *key) const {
        T value = 0;
        Entry *entry = find(key);
        if (entry)
            value = entry->value;
        return value;
    }
};
extern void BSTScatterTableBase_Rehash_BGSMessage(AliasMap<BGSMessage *> *);
extern AliasMap<BGSMessage *> BGSRefAlias_AllDisplayNamesMap_at_8;
extern AliasMap<AliasComponent *> BGSRefAlias_AllKeywordDataMap_at_8, BGSRefAlias_AllContainersMap_at_8, BGSRefAlias_AllOverridePacksMap_at_8;
extern AliasMap<AliasArray<KeywordEntry> *> BGSRefAlias_AllLinkedAliasAMap_at_8;
extern AliasMap<AliasArray<SpellItem *> *> BGSRefAlias_AllSpellArraysMap_at_8;
extern AliasMap<AliasArray<TESFaction *> *> BGSRefAlias_AllFactionArraysMap_at_8;
extern AliasMap<AliasArray<TESPackage *> *> BGSRefAlias_AllPackageArraysMap_at_8;
extern AliasMap<TESLevItem *> AllDeathItemMap_at_8;
extern AliasMap<BGSVoiceType *> AllForcedVoiceMap_at_8;
extern void BGSRefAlias_SetDeathItem(BGSRefAlias *, TESLevItem *);
extern void BGSRefAlias_SetForcedVoiceType(BGSRefAlias *, BGSVoiceType *);

class BGSRefAlias {
  public:
    virtual ~BGSRefAlias();
    virtual bool Load();
    // src: RTTI BGSRefAlias and BGSRefCollectionAlias, public BGSBaseAlias virtual slot 2.
    virtual void InitItem(TESQuest *quest);
    virtual const void *QType() const;
    virtual TESQuest *QExternalQuest() const;
    const char *AliasName;
    TESQuest *pOwningQuest;
    unsigned uiAliasID, uiFlags;
    enum FillType { FromAlias = 2, Created = 4, External = 5, UniqueActor = 6 };
    unsigned short fillType;
    struct CreatedData {
        TESBoundObject *object;
        unsigned level;
    };
    union FillData {
        struct {
            uintptr_t alias;
            BGSLocationRefType *type;
        } fromAlias;
        CreatedData created;
        TESNPC *actor;
        TESQuest *quest;
        uintptr_t raw[3];
    } fill;
    TESCondition *pConditions;
    CreatedData *created() { return fillType == Created ? &fill.created : 0; }
};
void BGSRefAlias::InitItem(TESQuest *apOwner) {
    if (pConditions)
        TESCondition_InitItem(pConditions, apOwner);
    unsigned uitempint = 0;
    if (fillType == FromAlias && fill.fromAlias.type)
        resolve(fill.fromAlias.type, apOwner, uitempint);
    if (fillType == Created && fill.created.object)
        resolve(fill.created.object, apOwner, uitempint);
    if (fillType == Created && fill.created.object &&
        (!fill.created.object->isBoundObject() ||
         (fillType == Created ? fill.created.object : 0)->cFormType == TESForm::Enchantment))
        created()->object = 0;
    if (fillType == Created) {
        CreatedData &creation = *created();
        if (creation.level != ~0u && static_cast<int>(creation.level) < 0 && creation.object &&
            !TESContainer_ContainerCanHoldType(creation.object->cFormType))
            created()->object = 0;
    }
    if (fillType == UniqueActor && fill.actor)
        resolve(fill.actor, apOwner, uitempint);
    if (fillType == UniqueActor && fill.actor && !fill.actor->isUnique())
        fill.actor = 0;
    if (QExternalQuest()) {
        TESQuest **external = fillType == External ? &fill.quest : 0;
        resolve(*external, apOwner, uitempint);
    }
    BGSMessage *message = BGSRefAlias_AllDisplayNamesMap_at_8.get(this);
    resolve(message, apOwner, uitempint);
    AliasMap<BGSMessage *> &messages = BGSRefAlias_AllDisplayNamesMap_at_8;
    typedef AliasMap<BGSMessage *>::Entry Entry;
    if (message) {
        const unsigned hash = static_cast<unsigned>(reinterpret_cast<uintptr_t>(this) >> 3);

        for (;;) {
            if (messages.entries) {
                const unsigned mask = messages.capacity - 1;
                Entry *entry = messages.bucketFromHash(hash, messages.bucketMask());
                if (!entry->next) {
                    entry->assign(this, message, messages.sentinel);
                    --messages.freeCount;
                    break;
                }
                if (messages.updateExisting(entry, this, message))
                    break;
                Entry *slot = 0;
                if (messages.freeCount) {
                    do {
                        --messages.freeIndex;
                        messages.freeIndex &= mask;
                        if (!messages.entries[messages.freeIndex].next)
                            slot = messages.entries + messages.freeIndex;
                    } while (!slot);
                    --messages.freeCount;
                    Entry *home = messages.bucket(entry->key);
                    if (entry == home) {
                        slot->assign(this, message, entry->next);
                        entry->next = slot;
                    } else {
                        while (home->next != entry)
                            home = home->next;
                        memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
                        home->next = slot;
                        entry->next = messages.sentinel;
                        entry->key = this;
                        entry->value = message;
                    }

                    break;
                }
            }
            BSTScatterTableBase_Rehash_BGSMessage(&messages);
        }
    } else if (messages.entries) {

        Entry *entry = messages.bucket(this);
        if (entry->next) {
            Entry *previous = 0;
            do {
                if (entry->key == this) {
                    Entry *next = entry->next;
                    if (next == messages.sentinel) {
                        if (previous)
                            previous->next = messages.sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                        next->next = 0;
                    }
                    ++messages.freeCount;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != messages.sentinel);
        }
    }
    AliasComponent *first = BGSRefAlias_AllKeywordDataMap_at_8.get(this);
    AliasComponent *second = BGSRefAlias_AllContainersMap_at_8.get(this);
    AliasComponent *third = BGSRefAlias_AllOverridePacksMap_at_8.get(this);
    AliasArray<KeywordEntry> *keywords = BGSRefAlias_AllLinkedAliasAMap_at_8.get(this);
    AliasArray<SpellItem *> *spells = BGSRefAlias_AllSpellArraysMap_at_8.get(this);
    AliasArray<TESFaction *> *factions = BGSRefAlias_AllFactionArraysMap_at_8.get(this);
    AliasArray<TESPackage *> *packages = BGSRefAlias_AllPackageArraysMap_at_8.get(this);
    if (first)
        first->link(apOwner);
    if (second)
        second->link(apOwner);
    if (third) {
        third->link(apOwner);
        BGSOverridePackCollection_ValidateDataForQuest(third, apOwner);
    }
    if (keywords) {
        unsigned count = keywords->size;
        for (unsigned index = 0; index < count; ++index) {
            uitempint = 0;
            KeywordEntry &entry = keywords->at(index);
            uitempint = static_cast<unsigned>(reinterpret_cast<uintptr_t>(entry.keyword));
            if (uitempint && apOwner) {
                TESForm_AddCompileIndex(uitempint, TESForm_GetFile(apOwner, -1));
                entry.keyword = dynamic_cast<BGSKeyword *>(TESForm_GetFormByNumericID(uitempint));
                if (!entry.keyword) {
                    if (keywords->size == 1) {
                        if (keywords->data)
                            keywords->size = 0;
                    } else {
                        keywords->MoveItems(keywords->data, index, index + 1, keywords->size - index - 1,
                                            sizeof(KeywordEntry));
                        --keywords->size;
                    }
                    --index;
                    --count;
                }
            }
        }
    }
    if (spells) {
        unsigned count = spells->size;
        for (unsigned index = 0; index < count; ++index) {
            SpellItem *item = spells->at(index);
            if (item) {
                resolve(item, apOwner, uitempint);
                if (item)
                    spells->at(index) = item;
                else {
                    if (spells->size == 1) {
                        if (spells->data)
                            spells->size = 0;
                    } else {
                        spells->MoveItems(spells->data, index, index + 1, spells->size - index - 1,
                                          sizeof(SpellItem *));
                        --spells->size;
                    }
                    --index;
                    --count;
                }
            }
        }
    }
    if (factions) {
        unsigned count = factions->size;
        for (unsigned index = 0; index < count; ++index) {
            TESFaction *item = factions->at(index);
            if (item) {
                resolve(item, apOwner, uitempint);
                if (item)
                    factions->at(index) = item;
                else {
                    if (factions->size == 1) {
                        if (factions->data)
                            factions->size = 0;
                    } else {
                        factions->MoveItems(factions->data, index, index + 1, factions->size - index - 1,
                                            sizeof(TESFaction *));
                        --factions->size;
                    }
                    --index;
                    --count;
                }
            }
        }
    }
    if (packages) {
        unsigned icount = packages->size;
        for (unsigned i = 0; i < icount; ++i) {
            unsigned itempint = static_cast<unsigned>(reinterpret_cast<uintptr_t>(packages->at(i)));
            if (!itempint)
                continue;
            TESForm_AddCompileIndex(itempint, TESForm_GetFile(apOwner, -1));
            TESForm *form = TESForm_GetFormByNumericID(itempint);
            TESPackage *package =
                form && form->cFormType == TESForm::Package ? static_cast<TESPackage *>(form) : 0;
            bool valid = true;
            if (package && package->ownerQuest && package->ownerQuest != apOwner) {
                if (package->isInitialized())
                    valid = false;
                else if (package->resolvedOwnerID() != apOwner->iFormID)
                    valid = false;
            }
            valid = package && valid;
            if (valid)
                packages->at(i) = package;
            else {
                if (packages->size == 1) {
                    if (packages->data)
                        packages->size = 0;
                } else {
                    packages->MoveItems(packages->data, i, i + 1, packages->size - i - 1,
                                        sizeof(TESPackage *));
                    --packages->size;
                }
                --i;
                --icount;
            }
        }
    }
    TESLevItem *item = AllDeathItemMap_at_8.get(this);
    if (item) {
        resolve(item, apOwner, uitempint);
        BGSRefAlias_SetDeathItem(this, item);
    }
    BGSVoiceType *voice = AllForcedVoiceMap_at_8.get(this);
    if (voice) {
        resolve(voice, apOwner, uitempint);
        BGSRefAlias_SetForcedVoiceType(this, voice);
    }
}
}   // namespace ns_BGSRefAlias_InitItem

// @f4 0x14057e010  shared/tesforms/character/BGSRefAlias.cpp:1192
namespace ns_BGSRefAlias_GetDeathItem {
struct Entry
{
    uint64_t key;                     // 0x00
    void* value;                      // 0x08
    Entry* next;            // 0x10: null when the slot is empty
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    uint32_t free;                    // 0x08
    uint32_t pad0c;
    Entry* sentinel;        // 0x10
    uint64_t pad18;
    Entry* entries;         // 0x20
};

extern Table AllDeathItemMap_at_8;

inline Entry* Find(Table* table, Entry* entries, uint32_t hash, const uint64_t* key)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

inline bool Get(Table* table, const uint64_t& key, void*& out)
{
    uint32_t hash = (uint32_t)(key >> 3);
    Entry* found = Find(table, table->entries, hash, &key);
    if (found)
    {
        out = found->value;
        return true;
    }
    return false;
}

void* BGSRefAlias_GetDeathItem(uint64_t key)
{
    void* value = 0;
    Get(&AllDeathItemMap_at_8, key, value);
    return value;
}
}   // namespace ns_BGSRefAlias_GetDeathItem

// @f4 0x14057e080  shared/tesforms/character/BGSRefAlias.cpp:1209
namespace ns_BGSRefAlias_GetForcedVoiceType {
class BGSRefAlias;
struct PointerMapEntry
{
    const void* key;
    void* value;
    PointerMapEntry* next;
};

struct PointerMap
{
    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeOffset;
    uint32_t pad14;
    PointerMapEntry* sentinel;
    void* allocator;
    PointerMapEntry* entries;

    PointerMapEntry* Find(const void* key) const
    {
        PointerMapEntry* result = 0;
        if (entries) {
            PointerMapEntry* e = &entries[static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3) & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        result = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }

    bool Get(const void* const& key, void*& out) const
    {
        PointerMapEntry* result = Find(key);
        bool found = result != 0;
        if (found) {
            out = result->value;
        }
        return found;
    }
};

extern PointerMap AllForcedVoiceMap;

// Looks up the value stored for a pointer key in the global map.
void* BGSRefAlias_GetForcedVoiceType(const BGSRefAlias* key)
{
    void* value = 0;
    AllForcedVoiceMap.Get(key, value);
    return value;
}
}   // namespace ns_BGSRefAlias_GetForcedVoiceType

// @f4 0x14057e0f0  shared/tesforms/character/BGSRefAlias.cpp:1239
namespace ns_BGSRefAlias_UpdateFromExternalAlias {
// PC_PDB_2019: Shared/TESForms/Character/BGSRefAlias.cpp

class TESQuest;
class BGSRefAlias;
extern "C" unsigned int BSUntypedPointerHandle_21_5_hNull;

class TESObjectREFR {
public:
    struct RefObject { void** vtable; volatile long m_uiRefCount; };
    void** vtable;
    char pad08[0x18];
    RefObject ref;
};

template <unsigned int I, unsigned int G> class BSUntypedPointerHandle { public: unsigned int value; };
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RefHandle;

template <class T> class NiPointer {
public:
    T* m_pObject;
    NiPointer() throw() : m_pObject(0) {}
    ~NiPointer() throw() {}
    operator T*() const throw() { return m_pObject; }
};

template <class T, class M> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(RefHandle& h, NiPointer<T>& out) throw();
};

class TESQuest {
public:
    char pad00[0xf4];
    unsigned char flags;
    char padf5[0x1db];
    QueuedPromoteQuestTask* spPromoteTask;
    RefHandle GetAliasedRef(unsigned int id) const throw();
    void ClearRefAlias(BGSRefAlias const* a) throw();
    void ForceRefIntoAlias(unsigned int id, TESObjectREFR* r) throw();
};

class BGSRefAlias {
    char pad08[8];
    TESQuest* pOwningQuest;
    unsigned int uiAliasID;
    char pad1c[4];
    unsigned short eFillType;
    char pad22[0xe];
    unsigned int externalAliasID;
public:
    virtual void v0() const throw();
    virtual void Load() const throw();
    virtual void InitItem() const throw();
    virtual void QType() const throw();
    virtual TESQuest* GetOwningQuest() const throw();
    virtual void ClearExternalQuest() const throw();
    virtual void UpdateFromExternalAlias() const throw();
};

static __forceinline void releaseRef(TESObjectREFR* p) throw() {
    TESObjectREFR::RefObject* rc = &p->ref;
    long previous = _InterlockedExchangeAdd(&rc->m_uiRefCount, -1);
    if (((previous - 1) & 0x3ff) == 0)
        ((void (*)(TESObjectREFR::RefObject*))rc->vtable[1])(rc);
}

// src: PC_PDB_2019 0x14057e0f0
void BGSRefAlias::UpdateFromExternalAlias() const throw() {
    if (!pOwningQuest || !(pOwningQuest->flags & 1)) return;
    TESQuest* ptargetquest = GetOwningQuest();
    if (!ptargetquest) return;

    struct KeyBox { unsigned int key; } kb;
    RefHandle hnewref;

    if (ptargetquest->flags & 1) {
        hnewref.value = BSUntypedPointerHandle_21_5_hNull;
        kb.key = hnewref.value;
        if (ptargetquest->spPromoteTask == 0) {
            unsigned int id = (eFillType == 5) ? externalAliasID : 0xffffffff;
            hnewref = ptargetquest->GetAliasedRef(id);
            kb.key = hnewref.value;
        }
    } else {
        hnewref.value = BSUntypedPointerHandle_21_5_hNull;
        kb.key = hnewref.value;
    }

    RefHandle hcurrref = pOwningQuest->GetAliasedRef(uiAliasID);
    if (hcurrref.value == kb.key) return;

    NiPointer<TESObjectREFR> spnew;
    TESObjectREFR* pObj;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hnewref, spnew);
    if (spnew.m_pObject) {
        pObj = spnew.m_pObject;
        pOwningQuest->ForceRefIntoAlias(uiAliasID, pObj);
    } else {
        NiPointer<TESObjectREFR> spcurr;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hcurrref, spcurr);
        pObj = spcurr.m_pObject;
        if (!pObj) return;
        pOwningQuest->ClearRefAlias(this);
    }
    releaseRef(pObj);
}
}   // namespace ns_BGSRefAlias_UpdateFromExternalAlias

// @f4 0x14057e210  shared/tesforms/character/BGSRefAlias.cpp:1227
namespace ns_BGSRefAlias_GetLinkedAlias {
struct Target
{
	void TESQuest_GetAlias_uint(int32_t a_index);
};

class BGSRefAlias
{
public:
	virtual void Unk00();
	virtual void Load();
	virtual void InitItem();
	virtual void QType();
	virtual Target* GetTarget();  // 20

	void BGSRefAlias_GetLinkedAlias();

	uint8_t  unk08[0x18];
	uint16_t eFillType;   // 20
	uint8_t  unk22[0xE];
	int32_t  index;  // 30
};

void BGSRefAlias::BGSRefAlias_GetLinkedAlias()
{
	Target* ptargetquest = GetTarget();
	if (ptargetquest) {
		ptargetquest->TESQuest_GetAlias_uint(eFillType == 5 ? index : -1);
	}
}
}   // namespace ns_BGSRefAlias_GetLinkedAlias

// @f4 0x14057e260  shared/tesforms/character/BGSRefAlias.cpp:1200
namespace ns_BGSRefAlias_SetDeathItem {
struct BGSRefAlias;
struct TESLevItem;
template <class T> struct PointerMap {
  struct Payload {
    BGSRefAlias *key;
    T value;
  };
  struct Entry : Payload {
    Entry *next;
    Entry(BGSRefAlias *source, T data, Entry *link) : Payload(), next(link) {
      this->key = source;
      this->value = data;
    }
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned bucketMask() const { return capacity - 1; }
  Entry *bucketFromHash(unsigned hash, unsigned mask) const {
    return entries + (static_cast<size_t>(hash) & mask);
  }
  Entry *bucket(BGSRefAlias *key) const {
    unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
    return entries + (static_cast<size_t>(hash) & (capacity - 1));
  }
  bool updateExisting(Entry *entry, BGSRefAlias *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};
extern PointerMap<TESLevItem *> AllDeathItemMap_at_8;
extern void BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem(PointerMap<TESLevItem *> *);

void BGSRefAlias_SetDeathItem(BGSRefAlias *key, TESLevItem *apItem) {
  PointerMap<TESLevItem *> &table = AllDeathItemMap_at_8;
  typedef PointerMap<TESLevItem *>::Entry Entry;
  if (apItem) {
    const unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);

    for (;;) {
      if (table.entries) {
        const unsigned mask = table.capacity - 1;
        Entry *entry = table.bucketFromHash(hash, table.bucketMask());
        if (!entry->next) {
          new (entry) Entry(key, apItem, table.sentinel);
          --table.freeCount;
          break;
        }
        if (table.updateExisting(entry, key, apItem))
          break;
        Entry *slot = 0;
        if (table.freeCount) {
            do {
              --table.freeIndex;
              table.freeIndex &= mask;
              if (!table.entries[table.freeIndex].next)
                slot = table.entries + table.freeIndex;
            } while (!slot);
            --table.freeCount;
            Entry *home = table.bucket(entry->key);
            if (entry == home) {
              new (slot) Entry(key, apItem, entry->next);
              entry->next = slot;
            } else {
              while (home->next != entry)
                home = home->next;
              memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
              home->next = slot;
              entry->next = table.sentinel;
              entry->key = key;
              entry->value = apItem;
            }

            break;
        }
      }
      BSTScatterTableBase_Rehash_BGSRefAlias_TESLevItem(&table);
    }
  } else if (table.entries) {

    Entry *entry = table.bucket(key);
    if (entry->next) {
      Entry *previous = 0;
      do {
        if (entry->key == key) {
          Entry *next = entry->next;
          if (next == table.sentinel) {
            if (previous)
              previous->next = table.sentinel;
            entry->next = 0;
          } else {
            entry->next = 0;
            memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
            next->next = 0;
          }
          ++table.freeCount;
          break;
        }
        previous = entry;
        entry = entry->next;
      } while (entry != table.sentinel);
    }
  }
}
}   // namespace ns_BGSRefAlias_SetDeathItem

// @f4 0x14057e4a0  shared/tesforms/character/BGSRefAlias.cpp:1217
namespace ns_BGSRefAlias_SetForcedVoiceType {
class BGSRefAlias;
class BGSVoiceType;
template <class T> struct AliasMap {
  struct Payload {
    BGSRefAlias *key;
    T value;
  };
  struct Entry : Payload {
    Entry *next;
    Entry(BGSRefAlias *source, T data, Entry *link) : Payload(), next(link) {
      this->key = source;
      this->value = data;
    }
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned bucketMask() const { return capacity - 1; }
  Entry *bucketFromHash(unsigned hash, unsigned mask) const {
    return entries + (static_cast<size_t>(hash) & mask);
  }
  Entry *bucket(BGSRefAlias *key) const {
    unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);
    return entries + (static_cast<size_t>(hash) & (capacity - 1));
  }
  bool updateExisting(Entry *entry, BGSRefAlias *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};
extern AliasMap<BGSVoiceType *> AllForcedVoiceMap_at_8;
extern void BSTScatterTableBase_Rehash_BGSVoiceType(AliasMap<BGSVoiceType *> *);

void BGSRefAlias_SetForcedVoiceType(BGSRefAlias *key, BGSVoiceType *apVoice) {
  AliasMap<BGSVoiceType *> &table = AllForcedVoiceMap_at_8;
  typedef AliasMap<BGSVoiceType *>::Entry Entry;
  if (apVoice) {
    const unsigned hash =
        static_cast<unsigned>(reinterpret_cast<uintptr_t>(key) >> 3);

    for (;;) {
      if (table.entries) {
        const unsigned mask = table.capacity - 1;
        Entry *entry = table.bucketFromHash(hash, table.bucketMask());
        if (!entry->next) {
          new (entry) Entry(key, apVoice, table.sentinel);
          --table.freeCount;
          break;
        }
        if (table.updateExisting(entry, key, apVoice))
          break;
        Entry *slot = 0;
        if (table.freeCount) {
          do {
            --table.freeIndex;
            table.freeIndex &= mask;
            if (!table.entries[table.freeIndex].next)
              slot = table.entries + table.freeIndex;
          } while (!slot);
          --table.freeCount;
          Entry *home = table.bucket(entry->key);
          if (entry == home) {
            new (slot) Entry(key, apVoice, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            entry->next = table.sentinel;
            entry->key = key;
            entry->value = apVoice;
          }

          break;
        }
      }
      BSTScatterTableBase_Rehash_BGSVoiceType(&table);
    }
  } else {
    if (table.entries) {

      Entry *entry = table.bucket(key);
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == key) {
            Entry *next = entry->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++table.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != table.sentinel);
      }
    }
  }
}
}   // namespace ns_BGSRefAlias_SetForcedVoiceType

// @f4 0x14057e720  game/ai/AIProcess.h:1380
namespace ns_BGSRefAlias_lambda_2d907275_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSRefAlias_lambda_2d907275_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSRefAlias_lambda_2d907275_operator_call

// @f4 0x14057e750  game/ai/AIProcess.h:1395
namespace ns_BGSRefAlias_lambda_7d53ac54_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BGSRefAlias_lambda_7d53ac54_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BGSRefAlias_lambda_7d53ac54_operator_call

// @f4 0x14057e780  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSRefAlias_lambda_4f7e8fc3_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool BGSRefAlias_lambda_4f7e8fc3_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_BGSRefAlias_lambda_4f7e8fc3_operator_call

// @f4 0x14057e800  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSRefAlias_lambda_8a25ed20_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, layout::BSResource_Entry_BSAnimationDBData* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSRefAlias_lambda_8a25ed20_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_BSAnimationDBData* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSRefAlias_lambda_8a25ed20_operator_call

// @f4 0x14057e880  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BGSRefAlias_lambda_e7a2ef35_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, layout::BSResource_Entry_NiNode* value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BGSRefAlias_lambda_e7a2ef35_operator_call(uint32_t* key, layout::BSResource_RHandleType_Entry_NiNode* aHandle) {
    if (aHandle->pEntry != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, aHandle->pEntry, *key);
    }
    return false;
}
}   // namespace ns_BGSRefAlias_lambda_e7a2ef35_operator_call

// @f4 0x14057e910  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefAlias_lambda_592563e0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BGSRefAlias_lambda_592563e0_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSRefAlias_lambda_592563e0_operator_call

// @f4 0x14057e930  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefAlias_lambda_592563e0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BGSRefAlias_lambda_592563e0_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BGSRefAlias_lambda_592563e0_helper_func_cdecl

// @f4 0x14057e980  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefAlias_lambda_40535f32_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BGSRefAlias_lambda_40535f32_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSRefAlias_lambda_40535f32_operator_call

// @f4 0x14057e9d0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefAlias_lambda_40535f32_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSRefAlias_lambda_40535f32_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BGSRefAlias_lambda_40535f32_helper_func_cdecl

// @f4 0x14057ea90  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefAlias_lambda_5b1ac4fd_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t NameID_uiFile;
    uint32_t NameID_uiExt;
    uint32_t NameID_uiDir;
    volatile uint32_t Ctrl;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BGSRefAlias_lambda_5b1ac4fd_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->Ctrl & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->Ctrl;
    }
    return true;
}
}   // namespace ns_BGSRefAlias_lambda_5b1ac4fd_operator_call

// @f4 0x14057eae0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BGSRefAlias_lambda_5b1ac4fd_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSRefAlias_lambda_5b1ac4fd_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSRefAlias_lambda_5b1ac4fd_helper_func_cdecl

// @f4 0x14057eb60  game/ai/AIProcess.h:1441
namespace ns_BGSRefAlias_lambda_dfb4ff7c_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BGSRefAlias_lambda_dfb4ff7c_operator_call

// @f4 0x14057eba0  game/ai/AIProcess.h:1453
namespace ns_BGSRefAlias_lambda_3fece20b_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BGSRefAlias_lambda_3fece20b_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BGSRefAlias_lambda_3fece20b_operator_call

// @f4 0x14057ebe0  game/ai/AIProcess.h:1441
namespace ns_BGSRefAlias_lambda_112c6151_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BGSRefAlias_lambda_112c6151_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BGSRefAlias_lambda_112c6151_operator_call

// @f4 0x14057ec50  bscore/BSTScatterTable.h:606
class SpellItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x14057ed20  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x14057edf0  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x14057eec0  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x14057ef90  bscore/BSTScatterTable.h:606
class BGSKeywordForm;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x14057f060  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x14057f130  bscore/BSTScatterTable.h:606
class BGSOverridePackCollection;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x14057f200  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x14057f2d0  bscore/BSTScatterTable.h:606
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x14057f3a0  bscore/BSTScatterTable.h:606
class TESLevItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableKernel::ConditionalRemoveAt(BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableKernel::AlwaysMatchFunctor&);

// @f4 0x14057f470  bscore/BSTScatterTable.h:342
class SpellItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTArray<SpellItem*, BSTArrayHeapAllocator>*&) const;

// @f4 0x14057f4e0  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTArray<TESFaction*, BSTArrayHeapAllocator>*&) const;

// @f4 0x14057f550  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*&) const;

// @f4 0x14057f5c0  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BGSVoiceType*&) const;

// @f4 0x14057f630  bscore/BSTScatterTable.h:342
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableEntry*, unsigned int, const BGSRefAlias* const&, TESContainer*&) const;

// @f4 0x14057f6a0  bscore/BSTScatterTable.h:342
class TESLevItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableEntry*, unsigned int, const BGSRefAlias* const&, TESLevItem*&) const;

// @f4 0x14057f720  shared/formcomponents/TESForm.h:1165
namespace ns_TESForm_InitItemTT_BGSVoiceType {

class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int aIndex);
    static void AddCompileIndex(unsigned int& aFormID, TESFile* apFile);
};

class BGSVoiceType : public TESForm
{
public:
    virtual ~BGSVoiceType();
};

TESForm* TESForm_GetFormByNumericID(unsigned int aFormID);

bool TESForm_InitItemTT_BGSVoiceType(BGSVoiceType** apData, unsigned int& auiID, TESForm* apOwner)
{
    auiID = *reinterpret_cast<unsigned int*>(apData);
    if (auiID && apOwner) {
        TESForm::AddCompileIndex(auiID, apOwner->GetFile(-1));
        TESForm* pForm = TESForm_GetFormByNumericID(auiID);
        *apData = dynamic_cast<BGSVoiceType*>(pForm);
        return *apData ? true : false;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_BGSVoiceType

// @f4 0x14057f7a0  bscore/BSTScatterTable.h:962
class BGSBaseAlias;
template void BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableBase::KillTable(void (&)(const BGSBaseAlias* const&, const unsigned int&), bool);

// @f4 0x14057f860  bscore/BSTScatterTable.h:962
class BGSBaseAlias;
template void BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableBase::KillTable(void (&)(const BGSBaseAlias* const&, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>* const&), bool);

// @f4 0x14057f920  bscore/BSTScatterTable.h:962
class SpellItem;
template void BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableBase::KillTable(void (&)(const BGSRefAlias* const&, BSTArray<SpellItem*, BSTArrayHeapAllocator>* const&), bool);

// @f4 0x14057f9e0  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableBase::KillTable(void (&)(const BGSRefAlias* const&, BSTArray<TESFaction*, BSTArrayHeapAllocator>* const&), bool);

// @f4 0x14057faa0  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableBase::KillTable(void (&)(const BGSRefAlias* const&, BSTArray<TESPackage*, BSTArrayHeapAllocator>* const&), bool);

// @f4 0x14057fb60  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableBase::KillTable(void (&)(const BGSRefAlias* const&, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>* const&), bool);

// @f4 0x14057fc20  bscore/BSTScatterTable.h:962
class BGSKeywordForm;
template void BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableBase::KillTable(void (&)(const BGSRefAlias* const&, BGSKeywordForm* const&), bool);

// @f4 0x14057fce0  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableBase::KillTable(void (&)(const BGSRefAlias* const&, BGSMessage* const&), bool);

// @f4 0x14057fda0  bscore/BSTScatterTable.h:962
class BGSOverridePackCollection;
template void BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableBase::KillTable(void (&)(const BGSRefAlias* const&, BGSOverridePackCollection* const&), bool);

// @f4 0x14057fe60  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableBase::KillTable(void (&)(const BGSRefAlias* const&, BGSVoiceType* const&), bool);

// @f4 0x14057ff20  bscore/BSTScatterTable.h:962
template void BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableBase::KillTable(void (&)(const BGSRefAlias* const&, TESContainer* const&), bool);

// @f4 0x14057ffe0  bscore/BSTScatterTable.h:962
class TESLevItem;
template void BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableBase::KillTable(void (&)(const BGSRefAlias* const&, TESLevItem* const&), bool);

// @f4 0x1405800a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSBaseAlias_BSTArray_BSContainer {

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct ArrayHolder {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct BSTScatterTableEntry {
    uint64_t Key;
    ArrayHolder* Value;
    void* pNext;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

// Releases the arrays owned by the table's entries and optionally the entry storage.
void BSTScatterTableBase_KillTable_BGSBaseAlias_BSTArray(BSTScatterTableBase* table, int aFunctor, bool abFreeMemory) {
    BSTScatterTableEntry* entries = table->pTable;
    if (entries) {
        uint32_t uisize = table->uiSize;
        if (uisize != 0) {
            BSTScatterTableEntry* entry = entries;
            do {
                --uisize;
                if (entry->pNext) {
                    ArrayHolder* holder = entry->Value;
                    if (holder) {
                        if (holder->allocator.data) {
                            holder->allocator.Deallocate();
                            holder->base.size = 0;
                        }
                        BSTArrayBase_dtor(&holder->base);
                        BSTArrayHeapAllocator_dtor(&holder->allocator);
                        if (MemoryManager_Instance_uiinitFence != 2)
                            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, holder, false);
                    }
                    entry->pNext = 0;
                }
                ++entry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* memory = table->pTable;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
            table->uiSize = 0;
            table->pTable = 0;
        }
    } else {
        table->uiSize = 0;
    }
    table->uiFree = table->uiSize;
    table->uiLastFree = table->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSBaseAlias_BSTArray_BSContainer

// @f4 0x1405801c0  bscore/BSTScatterTable.h:438
class SpellItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTArray<SpellItem*, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140580340  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTArray<TESFaction*, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1405804c0  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTArray<TESPackage*, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140580640  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1405807c0  bscore/BSTScatterTable.h:438
class BGSKeywordForm;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BGSKeywordForm* const&, BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140580940  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BGSMessage* const&, BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140580ac0  bscore/BSTScatterTable.h:438
class BGSOverridePackCollection;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BGSOverridePackCollection* const&, BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140580c40  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableEntry*, unsigned int, const BGSRefAlias* const&, BGSVoiceType* const&, BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140580dc0  bscore/BSTScatterTable.h:438
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableEntry*, unsigned int, const BGSRefAlias* const&, TESContainer* const&, BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140580f40  bscore/BSTScatterTable.h:438
class TESLevItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableEntry*, unsigned int, const BGSRefAlias* const&, TESLevItem* const&, BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1405810c0  bscore/BSTScatterTable.h:1058
class SpellItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BSTArray<SpellItem*, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140581160  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BSTArray<TESFaction*, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140581200  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BSTArray<TESPackage*, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1405812a0  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>* const&, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140581340  bscore/BSTScatterTable.h:1058
class BGSKeywordForm;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BGSKeywordForm* const&, BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1405813e0  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BGSMessage* const&, BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140581480  bscore/BSTScatterTable.h:1058
class BGSOverridePackCollection;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BGSOverridePackCollection* const&, BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140581520  bscore/BSTScatterTable.h:1058
extern bool BSTScatterTableKernel_SetAt_BGSRefAlias_BGSVoiceType_NoOpPreviousValueFunctor(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void BSTScatterTableBase_Rehash_BGSVoiceType(void* table);
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BGSVoiceType* const&, BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x1405815c0  bscore/BSTScatterTable.h:1058
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableBase::SetAtImpl(const BGSRefAlias* const&, TESContainer* const&, BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140581660  bscore/BSTScatterTable.h:1058
class TESLevItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableBase::SetAtImpl(const BGSRefAlias* const&, TESLevItem* const&, BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableKernel::NoOpPreviousValueFunctor&);

// @f4 0x140581730  bscore/BSTArray.inl:43
class SpellItem;
template BSTArray<SpellItem*, BSTArrayHeapAllocator>::BSTArray();

// @f4 0x140581750  bscore/BSTArray.inl:43
template BSTArray<TESFaction*, BSTArrayHeapAllocator>::BSTArray();

// @f4 0x140581770  bscore/BSTArray.inl:43
template BSTArray<TESPackage*, BSTArrayHeapAllocator>::BSTArray();

// @f4 0x140582410  bscore/BSTArray.inl:155
class SpellItem;
template BSTArray<SpellItem*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140582450  bscore/BSTArray.inl:155
template BSTArray<TESFaction*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x140582490  bscore/BSTArray.inl:155
template BSTArray<TESPackage*, BSTArrayHeapAllocator>::~BSTArray();

// @f4 0x1405827d0  bscore/BSTScatterTable.h:1024
class BGSBaseAlias;
template BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableBase::~BSTScatterTableBase();

// @f4 0x140582890  bscore/BSTScatterTable.h:1024
class BGSBaseAlias;
template BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableBase::~BSTScatterTableBase();

// @f4 0x140582950  bscore/BSTScatterTable.h:1024
class SpellItem;
template BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableBase::~BSTScatterTableBase();

// @f4 0x140582a10  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableBase::~BSTScatterTableBase();

// @f4 0x140582ad0  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableBase::~BSTScatterTableBase();

// @f4 0x140582b90  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableBase::~BSTScatterTableBase();

// @f4 0x140582c50  bscore/BSTScatterTable.h:1024
class BGSKeywordForm;
template BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableBase::~BSTScatterTableBase();

// @f4 0x140582d10  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableBase::~BSTScatterTableBase();

// @f4 0x140582dd0  bscore/BSTScatterTable.h:1024
class BGSOverridePackCollection;
template BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableBase::~BSTScatterTableBase();

// @f4 0x140582e90  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableBase::~BSTScatterTableBase();

// @f4 0x140582f50  bscore/BSTScatterTable.h:1024
template BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableBase::~BSTScatterTableBase();

// @f4 0x140583010  bscore/BSTScatterTable.h:1024
class TESLevItem;
template BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableBase::~BSTScatterTableBase();

// @f4 0x1405833c0  shared/formcomponents/TESForm.h:1147
namespace ns_TESForm_DefaultFormIDResolver_BGSVoiceType_operator_call {
// src: RTTI
class BGSVoiceType : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSVoiceType.
BGSVoiceType* TESForm_DefaultFormIDResolver_BGSVoiceType_operator_call(Context* context, const uint32_t* auiID)
{
    return dynamic_cast<BGSVoiceType*>(TESForm_GetFormByNumericID(*auiID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSVoiceType_operator_call

// @f4 0x1405833f0  bscore/bsthashmaputils.h:36
namespace ns_BSContainer_HashMapDeleter_operator_call_BGSBaseAlias {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Alloc {
    void* pBuffer;
    uint32_t iAllocSize;
    uint32_t pad0c;
    BSTArrayBase base;
    uint32_t unk14;
};

extern "C" int BSContainer_HashMapDeleter_operator_call_BGSBaseAlias(Alloc* self, void* unused, Alloc* apItem)
{
    if (apItem != nullptr) {
        if (apItem->pBuffer != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(apItem));
            *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(apItem) + 0x10) = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(apItem) + 0x10);
        BSTArrayHeapAllocator_dtor(apItem);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apItem, false);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BGSBaseAlias

// @f4 0x140583500
namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct BSTArray_SpellItem_ptr {
    BSTArrayHeapAllocator allocator;
    uint32_t iSize;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_SpellItem_BSTArrayHeapAllocator_scalar_deleting_dtor(BSTArray_SpellItem_ptr* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->iSize = 0;
    }
    BSTArrayBase_dtor(&object->iSize);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_SpellItem_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x140583580
namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct BSTArray_TESFaction_ptr {
    BSTArrayHeapAllocator allocator;
    uint32_t iSize;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_TESFaction_BSTArrayHeapAllocator_scalar_deleting_dtor(BSTArray_TESFaction_ptr* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->iSize = 0;
    }
    BSTArrayBase_dtor(&object->iSize);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArray_TESFaction_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x140583600
namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_scalar_deleting_dtor {
class BSTArray_TESPackage_ptr;
struct MemoryManager;
struct BSTArrayBase
{
    uint32_t iSize;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void BSTArrayHeapAllocator_Deallocate(BSTArray_TESPackage_ptr* owner);
void BSTArrayBase_dtor(BSTArrayBase* record);
void BSTArrayHeapAllocator_dtor(BSTArray_TESPackage_ptr* owner);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, uint32_t options);

inline void ReleaseMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

class BSTArray_TESPackage_ptr
{
public:
    void* pBuffer;
    uint64_t unk08;
    BSTArrayBase inner;

    // Releases the owned buffer and the inner record, then the object's memory when the delete flag is set. Returns this.
    BSTArray_TESPackage_ptr* BSTArray_TESPackage_BSTArrayHeapAllocator_scalar_deleting_dtor(uint32_t deleteFlags);
};

BSTArray_TESPackage_ptr* BSTArray_TESPackage_ptr::BSTArray_TESPackage_BSTArrayHeapAllocator_scalar_deleting_dtor(uint32_t deleteFlags)
{
    if (pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(this);
        inner.iSize = 0;
    }
    BSTArrayBase_dtor(&inner);
    BSTArrayHeapAllocator_dtor(this);
    if (deleteFlags & 1)
    {
        ReleaseMemory(this);
    }
    return this;
}
}   // namespace ns_BSTArray_TESPackage_BSTArrayHeapAllocator_scalar_deleting_dtor

// @f4 0x140583680
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SpellItem {
struct BSTScatterTableEntry { char pad00[0x10]; BSTScatterTableEntry* pNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_SpellItem(BSTScatterTableEntry* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_SpellItem

// @f4 0x1405836d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESFaction {
struct BSTScatterTableEntry { char pad00[0x10]; BSTScatterTableEntry* pNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESFaction(BSTScatterTableEntry* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESFaction

// @f4 0x140583720
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESPackage {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_TESPackage(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_TESPackage

// @f4 0x140583770
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_BGSKeyword {
struct BSTScatterTableEntry { char pad00[0x10]; BSTScatterTableEntry* pNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_BGSKeyword(BSTScatterTableEntry* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_BGSKeyword

// @f4 0x1405837c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_BGSKeywordForm {
struct BSTScatterTableEntry_BGSRefAlias_ptr_BGSKeywordForm_ptr { char pad00[0x10]; BSTScatterTableEntry_BGSRefAlias_ptr_BGSKeywordForm_ptr* pNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_BGSKeywordForm(BSTScatterTableEntry_BGSRefAlias_ptr_BGSKeywordForm_ptr* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_BGSKeywordForm

// @f4 0x140583810
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMessage {
struct BSTScatterTableEntry_BGSRefAlias_ptr_BGSMessage_ptr { char pad00[0x10]; BSTScatterTableEntry_BGSRefAlias_ptr_BGSMessage_ptr* pNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSMessage(BSTScatterTableEntry_BGSRefAlias_ptr_BGSMessage_ptr* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSMessage

// @f4 0x140583860
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSOverridePackCollection {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct BSTScatterTableEntry {
    void* Key;  // 00
    char pad08[8];
    void* pNext;     // 10

    BSTScatterTableEntry* BSTScatterTableEntry_scalar_deleting_dtor_BGSOverridePackCollection(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
BSTScatterTableEntry* BSTScatterTableEntry::BSTScatterTableEntry_scalar_deleting_dtor_BGSOverridePackCollection(uint32_t flags)
{
    pNext = NULL;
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSOverridePackCollection

// @f4 0x1405838b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSVoiceType {
struct BSTScatterTableEntry_BGSRefAlias_ptr_BGSVoiceType_ptr { char pad00[0x10]; BSTScatterTableEntry_BGSRefAlias_ptr_BGSVoiceType_ptr* pNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSVoiceType(BSTScatterTableEntry_BGSRefAlias_ptr_BGSVoiceType_ptr* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSVoiceType

// @f4 0x140583900
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESContainer {
struct BSTScatterTableEntry_BGSRefAlias_ptr_TESContainer_ptr { char pad00[0x10]; BSTScatterTableEntry_BGSRefAlias_ptr_TESContainer_ptr* pNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESContainer(BSTScatterTableEntry_BGSRefAlias_ptr_TESContainer_ptr* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESContainer

// @f4 0x140583950
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESLevItem {
struct BSTScatterTableEntry_BGSRefAlias_ptr_TESLevItem_ptr { char pad00[0x10]; BSTScatterTableEntry_BGSRefAlias_ptr_TESLevItem_ptr* pNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESLevItem(BSTScatterTableEntry_BGSRefAlias_ptr_TESLevItem_ptr* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSRefAlias_TESLevItem

// @f4 0x1405839a0
namespace ns_BGSRefAlias_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BGSRefAlias_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSRefAlias_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BGSRefAlias_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BGSRefAlias_scalar_deleting_dtor

// @f4 0x140583a00  bscore/BSTArray.inl:602
class SpellItem;
template unsigned int BSTArray<SpellItem*, BSTArrayHeapAllocator>::Add(SpellItem*&&);

// @f4 0x140583a60  bscore/BSTArray.inl:602
template unsigned int BSTArray<TESFaction*, BSTArrayHeapAllocator>::Add(TESFaction*&&);

// @f4 0x140583ac0  bscore/BSTArray.inl:602
template unsigned int BSTArray<TESPackage*, BSTArrayHeapAllocator>::Add(TESPackage*&&);

// @f4 0x140583b20  bscore/BSTArray.inl:731
class SpellItem;
template unsigned int BSTArray<SpellItem*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140583b60  bscore/BSTArray.inl:731
template unsigned int BSTArray<TESFaction*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140583ba0  bscore/BSTArray.inl:731
template unsigned int BSTArray<TESPackage*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140583be0  bscore/BSTScatterTable.h:1665
class SpellItem;
template BSTScatterTableEntry<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140583c30  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140583c80  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140583cd0  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);
template BSTScatterTableEntry<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140583d20  bscore/BSTScatterTable.h:1665
class BGSKeywordForm;
template BSTScatterTableEntry<BGSRefAlias const*, BGSKeywordForm*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BGSKeywordForm*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140583d70  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BGSRefAlias const*, BGSMessage*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BGSMessage*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140583dc0  bscore/BSTScatterTable.h:1665
class BGSOverridePackCollection;
template BSTScatterTableEntry<BGSRefAlias const*, BGSOverridePackCollection*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BGSOverridePackCollection*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140583e10  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BGSRefAlias const*, BGSVoiceType*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BGSVoiceType*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140583e60  bscore/BSTScatterTable.h:1665
template BSTScatterTableEntry<BGSRefAlias const*, TESContainer*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, TESContainer*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140583eb0  bscore/BSTScatterTable.h:1665
class TESLevItem;
template BSTScatterTableEntry<BGSRefAlias const*, TESLevItem*, BSTScatterTableDefaultKVStorage>* BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, TESLevItem*, BSTScatterTableDefaultKVStorage>>::Allocate(unsigned int) const;

// @f4 0x140583f00  bscore/BSTArray.inl:1188
class SpellItem;
template void BSTArray<SpellItem*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140583f30  bscore/BSTArray.inl:1188
template void BSTArray<TESFaction*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140583f60  bscore/BSTArray.inl:1188
template void BSTArray<TESPackage*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x1405842e0  bscore/BSTScatterTable.h:1666
class BGSBaseAlias;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140584320  bscore/BSTScatterTable.h:1666
class SpellItem;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140584360  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1405843a0  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1405843e0  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140584420  bscore/BSTScatterTable.h:1666
class BGSKeywordForm;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BGSKeywordForm*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSRefAlias const*, BGSKeywordForm*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140584460  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BGSMessage*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSRefAlias const*, BGSMessage*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1405844a0  bscore/BSTScatterTable.h:1666
class BGSOverridePackCollection;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BGSOverridePackCollection*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSRefAlias const*, BGSOverridePackCollection*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1405844e0  bscore/BSTScatterTable.h:1666
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, BGSVoiceType*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSRefAlias const*, BGSVoiceType*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140584520  bscore/BSTScatterTable.h:1666
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, TESContainer*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSRefAlias const*, TESContainer*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x140584560  bscore/BSTScatterTable.h:1666
class TESLevItem;
template void BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSRefAlias const*, TESLevItem*, BSTScatterTableDefaultKVStorage>>::Deallocate(BSTScatterTableEntry<BGSRefAlias const*, TESLevItem*, BSTScatterTableDefaultKVStorage>*) const;

// @f4 0x1405848d0  bscore/BSTScatterTable.h:301
class SpellItem;
template const BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&) const;

// @f4 0x140584930  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&) const;

// @f4 0x140584990  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&) const;

// @f4 0x1405849f0  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableEntry*, unsigned int, const BGSRefAlias* const&) const;

// @f4 0x140584a50  bscore/BSTScatterTable.h:301
template const BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableEntry*, unsigned int, const BGSRefAlias* const&) const;

// @f4 0x140584ab0  bscore/BSTScatterTable.h:301
class TESLevItem;
template const BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableKernel::GetAt(const BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableEntry*, unsigned int, const BGSRefAlias* const&) const;

// @f4 0x140584d50  bscore/BSTScatterTable.h:236
class SpellItem;
template BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableEntry*);

// @f4 0x140584db0  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableEntry*);

// @f4 0x140584e10  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableEntry*);

// @f4 0x140584e70  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableEntry*);

// @f4 0x140584ed0  bscore/BSTScatterTable.h:236
class BGSKeywordForm;
template BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableEntry*);

// @f4 0x140584f30  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableEntry*);

// @f4 0x140584f90  bscore/BSTScatterTable.h:236
class BGSOverridePackCollection;
template BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableEntry*);

// @f4 0x140584ff0  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableEntry*);

// @f4 0x140585050  bscore/BSTScatterTable.h:236
template BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableEntry*);

// @f4 0x1405850b0  bscore/BSTScatterTable.h:236
class TESLevItem;
template BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableKernel::GetNewEntry(BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableEntry*);

// @f4 0x1405854d0  bscore/BSTArray.inl:1478
class SpellItem;
template void BSTArray<SpellItem*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140585500  bscore/BSTArray.inl:1478
template void BSTArray<TESFaction*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140585530  bscore/BSTArray.inl:1478
template void BSTArray<TESPackage*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140585560  bscore/BSTScatterTable.h:148
class BGSBaseAlias;
template void BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableKernel::NoOpFunctor(const BGSBaseAlias* const&, const unsigned int&);

// @f4 0x140585570  bscore/BSTScatterTable.h:148
class BGSBaseAlias;
template void BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableKernel::NoOpFunctor(const BGSBaseAlias* const&, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>* const&);

// @f4 0x140585580  bscore/BSTScatterTable.h:148
class SpellItem;
template void BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableKernel::NoOpFunctor(const BGSRefAlias* const&, BSTArray<SpellItem*, BSTArrayHeapAllocator>* const&);

// @f4 0x140585590  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableKernel::NoOpFunctor(const BGSRefAlias* const&, BSTArray<TESFaction*, BSTArrayHeapAllocator>* const&);

// @f4 0x1405855a0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableKernel::NoOpFunctor(const BGSRefAlias* const&, BSTArray<TESPackage*, BSTArrayHeapAllocator>* const&);

// @f4 0x1405855b0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableKernel::NoOpFunctor(const BGSRefAlias* const&, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>* const&);

// @f4 0x1405855c0  bscore/BSTScatterTable.h:148
class BGSKeywordForm;
template void BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableKernel::NoOpFunctor(const BGSRefAlias* const&, BGSKeywordForm* const&);

// @f4 0x1405855d0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableKernel::NoOpFunctor(const BGSRefAlias* const&, BGSMessage* const&);

// @f4 0x1405855e0  bscore/BSTScatterTable.h:148
class BGSOverridePackCollection;
template void BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableKernel::NoOpFunctor(const BGSRefAlias* const&, BGSOverridePackCollection* const&);

// @f4 0x1405855f0  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableKernel::NoOpFunctor(const BGSRefAlias* const&, BGSVoiceType* const&);

// @f4 0x140585600  bscore/BSTScatterTable.h:148
template void BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableKernel::NoOpFunctor(const BGSRefAlias* const&, TESContainer* const&);

// @f4 0x140585610  bscore/BSTScatterTable.h:148
class TESLevItem;
template void BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableKernel::NoOpFunctor(const BGSRefAlias* const&, TESLevItem* const&);

// @f4 0x140585620  shared/tesforms/character/BGSRefAlias.h:461
// src: PDB 1.10.155 name BGSRefAlias::QConditionalFillData; description (ours): returns the field address only when the tag has the expected value.
uint16_t* BGSRefAlias_QConditionalFillData(layout::BGSRefAlias* fields) {
    if (fields->eFillType == 0x0) {
        return reinterpret_cast<uint16_t*>(&fields->FillData);
    }
    return nullptr;
}

// @f4 0x140585630  shared/tesforms/character/BGSRefAlias.h:190
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x30 for type 4, else -1.
struct BGSRefAlias_QCreateAtAliasRaw_Value
{
    int32_t BGSRefAlias_QCreateAtAliasRaw() const;

    uint8_t  unk00[0x20];
    uint16_t eFillType;  // 0x20
    uint8_t  unk22[0xe];
    int32_t  value; // 0x30
};

int32_t BGSRefAlias_QCreateAtAliasRaw_Value::BGSRefAlias_QCreateAtAliasRaw() const
{
    return eFillType == 4 ? value : -1;
}

// @f4 0x140585640  shared/tesforms/character/BGSRefAlias.h:198
namespace ns_BGSRefAlias_QCreateInFlag {
// addr: 0x140585640
// src: reasoned name

struct BGSRefAlias {
    char pad[0x20];
    uint16_t eFillType;
    char pad2[0xe];
    int32_t field30;
    bool QCreateInFlag();
};

bool BGSRefAlias::QCreateInFlag()
{
    if (eFillType != 4) return false;
    switch (field30) { case -1: return false; default: break; }
    if (field30 >= 0) return false;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    return true;
}
}   // namespace ns_BGSRefAlias_QCreateInFlag

// @f4 0x140585660  shared/tesforms/character/BGSRefAlias.h:186
namespace ns_BGSRefAlias_QCreateObject {
class TESBoundObject;
struct BGSRefAlias {
    char m_pad_0x0[0x20];
    unsigned short eFillType;
    char m_pad_0x22[0x6];
    void* FillData_iData1;
    void* QCreateObject();
};

void* BGSRefAlias::QCreateObject() { return eFillType == 4 ? FillData_iData1 : 0; }
}   // namespace ns_BGSRefAlias_QCreateObject

// @f4 0x140585670  shared/tesforms/character/BGSRefAlias.h:421
namespace ns_BGSRefAlias_QCreatedFillData {
struct BGSRefAlias
{
    char pad00[0x20];
    uint16_t eFillType;          // 0x20
    char pad22[6];
    char FillData_iData1[8];        // 0x28

    void* BGSRefAlias_QCreatedFillData();
};

void* BGSRefAlias::BGSRefAlias_QCreatedFillData()
{
    if (eFillType == 4)
        return FillData_iData1;
    return 0;
}
}   // namespace ns_BGSRefAlias_QCreatedFillData

// @f4 0x140585680  shared/tesforms/character/BGSRefAlias.h:425
// src: PDB 1.10.155 name BGSRefAlias::QCreatedFillData; description (ours): returns the field address only when the tag has the expected value.
uint16_t* BGSRefAlias_QCreatedFillData_2(layout::BGSRefAlias* fields) {
    if (fields->eFillType == 0x4) {
        return reinterpret_cast<uint16_t*>(&fields->FillData);
    }
    return nullptr;
}

// @f4 0x140585690  shared/tesforms/character/BGSRefAlias.h:178
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x30 for type 3, else -1.
struct BGSRefAlias_QForcedEventData_Value
{
    int32_t BGSRefAlias_QForcedEventData() const;

    uint8_t  unk00[0x20];
    uint16_t eFillType;  // 0x20
    uint8_t  unk22[0xe];
    int32_t  value; // 0x30
};

int32_t BGSRefAlias_QForcedEventData_Value::BGSRefAlias_QForcedEventData() const
{
    return eFillType == 3 ? value : -1;
}

// @f4 0x1405856a0  shared/tesforms/character/BGSRefAlias.h:358
// src: PDB 1.10.155 name BGSRefAlias::QForcedFillData; description (ours): returns the field address only when the tag has the expected value.
uint16_t* BGSRefAlias_QForcedFillData(layout::BGSRefAlias* fields) {
    if (fields->eFillType == 0x1) {
        return reinterpret_cast<uint16_t*>(&fields->FillData);
    }
    return nullptr;
}

// @f4 0x1405856b0  shared/tesforms/character/BGSRefAlias.h:162
// Reasoned: a typed value (16-bit type at 0x20); the payload at 0x28 for type 3, else -1.
struct BGSRefAlias_QForcedFromEvent_Value
{
    int32_t BGSRefAlias_QForcedFromEvent() const;

    uint8_t  unk00[0x20];
    uint16_t eFillType;  // 0x20
    uint8_t  unk22[6];
    int32_t  value; // 0x28
};

int32_t BGSRefAlias_QForcedFromEvent_Value::BGSRefAlias_QForcedFromEvent() const
{
    return eFillType == 3 ? value : -1;
}

// @f4 0x1405856c0  shared/tesforms/character/BGSRefAlias.h:158
namespace ns_BGSRefAlias_QForcedRefType {
class BGSLocationRefType;
struct BGSRefAlias {
    char m_pad_0x0[0x20];
    unsigned short eFillType;
    char m_pad_0x22[0xe];
    void* FillData_iData2;
    void* QForcedRefType();
};

void* BGSRefAlias::QForcedRefType() { return eFillType == 2 ? FillData_iData2 : 0; }
}   // namespace ns_BGSRefAlias_QForcedRefType

// @f4 0x1405856d0  shared/tesforms/character/BGSRefAlias.h:372
namespace ns_BGSRefAlias_QFromAliasFillData {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals2(layout::BGSRefAlias* fields) {
    if (fields->eFillType == 0x2) {
        return reinterpret_cast<uint16_t*>(&fields->FillData);
    }
    return nullptr;
}
}   // namespace ns_BGSRefAlias_QFromAliasFillData

// @f4 0x1405856e0  shared/tesforms/character/BGSRefAlias.h:376
namespace ns_BGSRefAlias_QFromAliasFillData_2 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals2(layout::BGSRefAlias* fields) {
    if (fields->eFillType == 0x2) {
        return reinterpret_cast<uint16_t*>(&fields->FillData);
    }
    return nullptr;
}
}   // namespace ns_BGSRefAlias_QFromAliasFillData_2

// @f4 0x1405856f0  shared/tesforms/character/BGSRefAlias.h:406
namespace ns_BGSRefAlias_QFromEventFillData {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals3(layout::BGSRefAlias* fields) {
    if (fields->eFillType == 0x3) {
        return reinterpret_cast<uint16_t*>(&fields->FillData);
    }
    return nullptr;
}
}   // namespace ns_BGSRefAlias_QFromEventFillData

// @f4 0x140585700  shared/tesforms/character/BGSRefAlias.h:410
namespace ns_BGSRefAlias_QFromEventFillData_2 {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals3(layout::BGSRefAlias* fields) {
    if (fields->eFillType == 0x3) {
        return reinterpret_cast<uint16_t*>(&fields->FillData);
    }
    return nullptr;
}
}   // namespace ns_BGSRefAlias_QFromEventFillData_2

// @f4 0x140585710  bscore/BSTScatterTable.h:1615
class SpellItem;
template const BGSRefAlias* const& BSTScatterTableDefaultKVStorage<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::QKey() const;

// @f4 0x140585720  bscore/BSTScatterTable.h:1615
template const BGSRefAlias* const& BSTScatterTableDefaultKVStorage<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::QKey() const;

// @f4 0x140585730  bscore/BSTScatterTable.h:1615
template const BGSRefAlias* const& BSTScatterTableDefaultKVStorage<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::QKey() const;

// @f4 0x140585740  bscore/BSTScatterTable.h:1615
template const BGSRefAlias* const& BSTScatterTableDefaultKVStorage<BGSRefAlias const*, BGSVoiceType*>::QKey() const;

// @f4 0x140585750  bscore/BSTScatterTable.h:1615
template const BGSRefAlias* const& BSTScatterTableDefaultKVStorage<BGSRefAlias const*, TESContainer*>::QKey() const;

// @f4 0x140585760  bscore/BSTScatterTable.h:1615
class TESLevItem;
template const BGSRefAlias* const& BSTScatterTableDefaultKVStorage<BGSRefAlias const*, TESLevItem*>::QKey() const;

// @f4 0x140585770  bscore/BSTScatterTable.h:77
class SpellItem;
template const BGSRefAlias* const& BSTScatterTableEntry<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x140585780  bscore/BSTScatterTable.h:77
template const BGSRefAlias* const& BSTScatterTableEntry<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x140585790  bscore/BSTScatterTable.h:77
template const BGSRefAlias* const& BSTScatterTableEntry<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x1405857a0  bscore/BSTScatterTable.h:77
template const BGSRefAlias* const& BSTScatterTableEntry<BGSRefAlias const*, BGSVoiceType*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x1405857b0  bscore/BSTScatterTable.h:77
template const BGSRefAlias* const& BSTScatterTableEntry<BGSRefAlias const*, TESContainer*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x1405857c0  bscore/BSTScatterTable.h:77
class TESLevItem;
template const BGSRefAlias* const& BSTScatterTableEntry<BGSRefAlias const*, TESLevItem*, BSTScatterTableDefaultKVStorage>::QKey() const;

// @f4 0x1405857d0  shared/tesforms/character/BGSRefAlias.h:286
namespace ns_BGSRefAlias_QLinkedAliasArray {
// Anonymous-namespace hash map lookup: opens with a bucket scan.
// src: string in the executable (staging neighbours) + verified twin 0x1400dabf0


struct HashMap
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeOffset;
    HashEntry* eolPtr;
    unsigned long long unk20;
    HashEntry* entries;

    HashEntry* Find(unsigned long long key)
    {
        if (!entries)
            return 0;
        HashEntry* entry = &entries[(unsigned int)(key >> 3) & (capacity - 1)];
        if (!entry || !entry->next)
            return 0;
        HashEntry* result = 0;
        do
        {
            if (entry->key == key)
            {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != eolPtr);
        return result;
    }

    bool GetAt(unsigned long long key, unsigned long long& value)
    {
        HashEntry* entry = Find(key);
        if (!entry)
            return false;
        value = entry->value;
        return true;
    }
};

extern HashMap BGSRefAlias_AllLinkedAliasAMap;

unsigned long long BGSRefAlias_QLinkedAliasArray(unsigned long long key)
{
    unsigned long long value = 0;
    BGSRefAlias_AllLinkedAliasAMap.GetAt(key, value);
    return value;
}
}   // namespace ns_BGSRefAlias_QLinkedAliasArray

// @f4 0x140585830  shared/tesforms/character/BGSRefAlias.h:392
// src: PDB 1.10.155 name BGSRefAlias::QNearAliasFillData; description (ours): returns the field address only when the tag has the expected value.
uint16_t* BGSRefAlias_QNearAliasFillData(layout::BGSRefAlias* fields) {
    if (fields->eFillType == 0x7) {
        return reinterpret_cast<uint16_t*>(&fields->FillData);
    }
    return nullptr;
}

// @f4 0x140585840  shared/tesforms/character/BGSRefAlias.h:182
// Reasoned: whether the value (0x30, only for kind 3 at 0x20) is the unset marker 0x7fffffff.
struct BGSRefAlias_QRunOnAllEventRefs_Object
{
    bool BGSRefAlias_QRunOnAllEventRefs() const;
    int32_t GetValue() const { return kind == 3 ? value : -1; }

    uint8_t  unk00[0x20];
    uint16_t kind;  // 0x20
    uint8_t  unk22[0xe];
    int32_t  value; // 0x30
};

bool BGSRefAlias_QRunOnAllEventRefs_Object::BGSRefAlias_QRunOnAllEventRefs() const
{
    return GetValue() == 0x7fffffff;
}

// @f4 0x140585870  bscore/BSTScatterTable.h:163
class BGSBaseAlias;
template BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableEntry* BSTDefaultScatterTable<BGSBaseAlias const*, unsigned int>::TableKernel::QTerminatorAddr();

// @f4 0x140585880  bscore/BSTScatterTable.h:163
class BGSBaseAlias;
template BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<BGSBaseAlias const*, BSTArray<BGSBaseAlias*, BSTArrayHeapAllocator>*>::TableKernel::QTerminatorAddr();

// @f4 0x140585890  bscore/BSTScatterTable.h:163
class SpellItem;
template BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableKernel::QTerminatorAddr();

// @f4 0x1405858a0  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableKernel::QTerminatorAddr();

// @f4 0x1405858b0  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableKernel::QTerminatorAddr();

// @f4 0x1405858c0  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableKernel::QTerminatorAddr();

// @f4 0x1405858d0  bscore/BSTScatterTable.h:163
class BGSKeywordForm;
template BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableKernel::QTerminatorAddr();

// @f4 0x1405858e0  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableKernel::QTerminatorAddr();

// @f4 0x1405858f0  bscore/BSTScatterTable.h:163
class BGSOverridePackCollection;
template BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableKernel::QTerminatorAddr();

// @f4 0x140585900  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableKernel::QTerminatorAddr();

// @f4 0x140585910  bscore/BSTScatterTable.h:163
template BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableKernel::QTerminatorAddr();

// @f4 0x140585920  bscore/BSTScatterTable.h:163
class TESLevItem;
template BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableEntry* BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableKernel::QTerminatorAddr();

// @f4 0x140585930  shared/tesforms/character/BGSRefAlias.h:234
namespace ns_BGSRefAlias_QType {
class BSFixedString;
class BGSRefAlias;
extern const BSFixedString BGSRefAlias_Type;

// src: RTTI identifies BGSRefAlias at BGSRefAlias_QType_2. The public BGSBaseAlias declaration names slot 3.
const BSFixedString& BGSRefAlias_QType(const BGSRefAlias*)
{
    return BGSRefAlias_Type;
}
}   // namespace ns_BGSRefAlias_QType

// @f4 0x140585940  shared/tesforms/character/BGSRefAlias.h:220
class TESNPC;
struct BGSRefAlias {
    char m_pad_0x0[0x20];
    unsigned short eFillType;
    char m_pad_0x22[0x6];
    void* FillData_iData1;
    void* QUniqueActor();
};

void* BGSRefAlias::QUniqueActor() { return eFillType == 6 ? FillData_iData1 : 0; }

// @f4 0x140585950  shared/tesforms/character/BGSRefAlias.h:448
namespace ns_BGSRefAlias_QUniqueActorFillData {
// src: REASONED returns the field address only when the tag has the expected value.
uint16_t* GetOffset28IfWordAt20Equals6(layout::BGSRefAlias* fields) {
    if (fields->eFillType == 0x6) {
        return reinterpret_cast<uint16_t*>(&fields->FillData);
    }
    return nullptr;
}
}   // namespace ns_BGSRefAlias_QUniqueActorFillData

// @f4 0x140585960  shared/tesforms/character/BGSRefAlias.h:452
// src: PDB 1.10.155 name BGSRefAlias::QUniqueActorFillData; description (ours): returns the field address only when the tag has the expected value.
uint16_t* BGSRefAlias_QUniqueActorFillData(uint16_t* fields) {
    if (reinterpret_cast<BGSRefAlias*>(fields)->eFillType == 0x6) {
        return fields + 20;
    }
    return nullptr;
}

// @f4 0x140585970  shared/tesforms/character/BGSBaseAlias.h:92
namespace ns_BGSBaseAlias_QUsesNames {
struct BGSBaseAlias
{
    uint32_t BGSBaseAlias_QUsesNames() const;

    uint8_t unk00[0x1C];
    uint32_t unkBits : 14; // 0x1C
    uint32_t flag : 1;    // bit 14
};

// Returns flag bit 14.
uint32_t BGSBaseAlias::BGSBaseAlias_QUsesNames() const
{
    return flag;
}
}   // namespace ns_BGSBaseAlias_QUsesNames

// @f4 0x140585980  bscore/BSTScatterTable.h:1616
class SpellItem;
template BSTArray<SpellItem*, BSTArrayHeapAllocator>* const& BSTScatterTableDefaultKVStorage<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::QValue() const;

// @f4 0x140585990  bscore/BSTScatterTable.h:1616
template BSTArray<TESFaction*, BSTArrayHeapAllocator>* const& BSTScatterTableDefaultKVStorage<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::QValue() const;

// @f4 0x1405859a0  bscore/BSTScatterTable.h:1616
template BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>* const& BSTScatterTableDefaultKVStorage<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::QValue() const;

// @f4 0x1405859b0  bscore/BSTScatterTable.h:1616
template BGSVoiceType* const& BSTScatterTableDefaultKVStorage<BGSRefAlias const*, BGSVoiceType*>::QValue() const;

// @f4 0x1405859c0  bscore/BSTScatterTable.h:1616
template TESContainer* const& BSTScatterTableDefaultKVStorage<BGSRefAlias const*, TESContainer*>::QValue() const;

// @f4 0x1405859d0  bscore/BSTScatterTable.h:1616
class TESLevItem;
template TESLevItem* const& BSTScatterTableDefaultKVStorage<BGSRefAlias const*, TESLevItem*>::QValue() const;

// @f4 0x1405859e0  bscore/BSTScatterTable.h:78
class SpellItem;
template BSTArray<SpellItem*, BSTArrayHeapAllocator>* const& BSTScatterTableEntry<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x1405859f0  bscore/BSTScatterTable.h:78
template BSTArray<TESFaction*, BSTArrayHeapAllocator>* const& BSTScatterTableEntry<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140585a00  bscore/BSTScatterTable.h:78
template BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>* const& BSTScatterTableEntry<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140585a10  bscore/BSTScatterTable.h:78
template BGSVoiceType* const& BSTScatterTableEntry<BGSRefAlias const*, BGSVoiceType*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140585a20  bscore/BSTScatterTable.h:78
template TESContainer* const& BSTScatterTableEntry<BGSRefAlias const*, TESContainer*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140585a30  bscore/BSTScatterTable.h:78
class TESLevItem;
template TESLevItem* const& BSTScatterTableEntry<BGSRefAlias const*, TESLevItem*, BSTScatterTableDefaultKVStorage>::QValue() const;

// @f4 0x140585a40  bscore/BSTScatterTable.h:916
class SpellItem;
template void BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableBase::Rehash();

// @f4 0x140585b50  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableBase::Rehash();

// @f4 0x140585c60  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableBase::Rehash();

// @f4 0x140585d70  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableBase::Rehash();

// @f4 0x140585e80  bscore/BSTScatterTable.h:916
class BGSKeywordForm;
template void BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableBase::Rehash();

// @f4 0x140585f90  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableBase::Rehash();

// @f4 0x1405860a0  bscore/BSTScatterTable.h:916
class BGSOverridePackCollection;
template void BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableBase::Rehash();

// @f4 0x1405861b0  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableBase::Rehash();

// @f4 0x1405862c0  bscore/BSTScatterTable.h:916
template void BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableBase::Rehash();

// @f4 0x1405863d0  bscore/BSTScatterTable.h:916
class TESLevItem;
template void BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableBase::Rehash();

// @f4 0x1405864e0  bscore/BSTArray.inl:1040
class SpellItem;
template void BSTArray<SpellItem*, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);

// @f4 0x140586540  bscore/BSTArray.inl:1040
template void BSTArray<TESFaction*, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);

// @f4 0x1405865a0  bscore/BSTArray.inl:1040
template void BSTArray<TESPackage*, BSTArrayHeapAllocator>::Remove(unsigned int, unsigned int);

// @f4 0x140586600  bscore/bsthashmap.h:238
class SpellItem;
template bool BSTHashMap<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::MapBase::Remove(const BGSRefAlias* const&);

// @f4 0x140586630  bscore/bsthashmap.h:238
template bool BSTHashMap<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::MapBase::Remove(const BGSRefAlias* const&);

// @f4 0x140586660  bscore/bsthashmap.h:238
template bool BSTHashMap<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::MapBase::Remove(const BGSRefAlias* const&);

// @f4 0x140586690  bscore/bsthashmap.h:238
template bool BSTHashMap<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::MapBase::Remove(const BGSRefAlias* const&);

// @f4 0x1405866c0  bscore/bsthashmap.h:238
class BGSKeywordForm;
template bool BSTHashMap<BGSRefAlias const*, BGSKeywordForm*>::MapBase::Remove(const BGSRefAlias* const&);

// @f4 0x1405866f0  bscore/bsthashmap.h:238
template bool BSTHashMap<BGSRefAlias const*, BGSMessage*>::MapBase::Remove(const BGSRefAlias* const&);

// @f4 0x140586720  bscore/bsthashmap.h:238
class BGSOverridePackCollection;
template bool BSTHashMap<BGSRefAlias const*, BGSOverridePackCollection*>::MapBase::Remove(const BGSRefAlias* const&);

// @f4 0x140586750  bscore/bsthashmap.h:238
template bool BSTHashMap<BGSRefAlias const*, BGSVoiceType*>::MapBase::Remove(const BGSRefAlias* const&);

// @f4 0x140586780  bscore/bsthashmap.h:238
template bool BSTHashMap<BGSRefAlias const*, TESContainer*>::MapBase::Remove(const BGSRefAlias* const&);

// @f4 0x1405867b0  bscore/bsthashmap.h:238
class TESLevItem;
template bool BSTHashMap<BGSRefAlias const*, TESLevItem*>::MapBase::Remove(const BGSRefAlias* const&);

// @f4 0x1405867e0  bscore/BSTScatterTable.h:691
class SpellItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableKernel::Remove(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&);

// @f4 0x140586800  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableKernel::Remove(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&);

// @f4 0x140586820  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableKernel::Remove(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&);

// @f4 0x140586840  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableKernel::Remove(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, const BGSRefAlias* const&);

// @f4 0x140586860  bscore/BSTScatterTable.h:691
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSRefAlias_BGSKeywordForm(void* self, void* a, void* b, void* c, void* scratch);
class BGSKeywordForm;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableKernel::Remove(BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableEntry*, unsigned int, const BGSRefAlias* const&);

// @f4 0x140586880  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableKernel::Remove(BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableEntry*, unsigned int, const BGSRefAlias* const&);

// @f4 0x1405868a0  bscore/BSTScatterTable.h:691
class BGSOverridePackCollection;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableKernel::Remove(BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableEntry*, unsigned int, const BGSRefAlias* const&);

// @f4 0x1405868c0  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableKernel::Remove(BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableEntry*, unsigned int, const BGSRefAlias* const&);

// @f4 0x1405868e0  bscore/BSTScatterTable.h:691
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableKernel::Remove(BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableEntry*, unsigned int, const BGSRefAlias* const&);

// @f4 0x140586900  bscore/BSTScatterTable.h:691
class TESLevItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableKernel::Remove(BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableEntry*, unsigned int, const BGSRefAlias* const&);

// @f4 0x140586920  bscore/BSTScatterTable.h:1159
class SpellItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableBase::RemoveImpl(const BGSRefAlias* const&);

// @f4 0x140586950  bscore/BSTScatterTable.h:1159
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableBase::RemoveImpl(const BGSRefAlias* const&);

// @f4 0x140586980  bscore/BSTScatterTable.h:1159
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableBase::RemoveImpl(const BGSRefAlias* const&);

// @f4 0x1405869b0  bscore/BSTScatterTable.h:1159
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableBase::RemoveImpl(const BGSRefAlias* const&);

// @f4 0x1405869e0  bscore/BSTScatterTable.h:1159
class BGSKeywordForm;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableBase::RemoveImpl(const BGSRefAlias* const&);

// @f4 0x140586a10  bscore/BSTScatterTable.h:1159
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableBase::RemoveImpl(const BGSRefAlias* const&);

// @f4 0x140586a40  bscore/BSTScatterTable.h:1159
class BGSOverridePackCollection;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableBase::RemoveImpl(const BGSRefAlias* const&);

// @f4 0x140586a70  bscore/BSTScatterTable.h:1159
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableBase::RemoveImpl(const BGSRefAlias* const&);

// @f4 0x140586aa0  bscore/BSTScatterTable.h:1159
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableBase::RemoveImpl(const BGSRefAlias* const&);

// @f4 0x140586ad0  bscore/BSTScatterTable.h:1159
class TESLevItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableBase::RemoveImpl(const BGSRefAlias* const&);

// @f4 0x140586b00  bscore/BSTArray.inl:451
template bool BSTArray<BSTTuple<BGSKeyword*,unsigned int>, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);

// @f4 0x140586c10  bscore/BSTScatterTable.h:370
class SpellItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableEntry*);

// @f4 0x140586d60  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableEntry*);

// @f4 0x140586eb0  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableEntry*);

// @f4 0x140587000  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableEntry*);

// @f4 0x140587150  bscore/BSTScatterTable.h:370
class BGSKeywordForm;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableEntry*);

// @f4 0x1405872a0  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableEntry*);

// @f4 0x1405873f0  bscore/BSTScatterTable.h:370
class BGSOverridePackCollection;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableEntry*);

// @f4 0x140587540  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableEntry*);

// @f4 0x140587690  bscore/BSTScatterTable.h:370
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableEntry*);

// @f4 0x1405877e0  bscore/BSTScatterTable.h:370
class TESLevItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableKernel::SetAt(BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableEntry*, unsigned int, BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableEntry*);

// @f4 0x140587930  bscore/BSTScatterTable.h:1077
class SpellItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<SpellItem*, BSTArrayHeapAllocator>*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BSTArray<SpellItem*, BSTArrayHeapAllocator>* const&);

// @f4 0x1405879c0  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESFaction*, BSTArrayHeapAllocator>*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BSTArray<TESFaction*, BSTArrayHeapAllocator>* const&);

// @f4 0x140587a50  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<TESPackage*, BSTArrayHeapAllocator>*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BSTArray<TESPackage*, BSTArrayHeapAllocator>* const&);

// @f4 0x140587ae0  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BGSRefAlias const*, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BSTArray<BSTTuple<BGSKeyword*, unsigned int>, BSTArrayHeapAllocator>* const&);

// @f4 0x140587b70  bscore/BSTScatterTable.h:1077
class BGSKeywordForm;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSKeywordForm*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BGSKeywordForm* const&);

// @f4 0x140587c00  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSMessage*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BGSMessage* const&);

// @f4 0x140587c90  bscore/BSTScatterTable.h:1077
class BGSOverridePackCollection;
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSOverridePackCollection*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BGSOverridePackCollection* const&);

// @f4 0x140587d20  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BGSRefAlias const*, BGSVoiceType*>::TableBase::SetAtImpl(const BGSRefAlias* const&, BGSVoiceType* const&);

// @f4 0x140587db0  bscore/BSTScatterTable.h:1077
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESContainer*>::TableBase::SetAtImpl(const BGSRefAlias* const&, TESContainer* const&);

// @f4 0x140587e40  bscore/BSTScatterTable.h:1077
class TESLevItem;
template bool BSTDefaultScatterTable<BGSRefAlias const*, TESLevItem*>::TableBase::SetAtImpl(const BGSRefAlias* const&, TESLevItem* const&);

// @f4 0x1429d46a0  shared/tesforms/character/BGSRefAlias.cpp:58
extern uint8_t atexit_BGSRefAlias_AllContainersMap;
void* atexit_atonexit(void*);

void init_BGSRefAlias_AllContainersMap(void) {
    atexit_atonexit(&atexit_BGSRefAlias_AllContainersMap);
}

// @f4 0x1429d46b0  shared/tesforms/character/BGSRefAlias.cpp:63
namespace ns_init_BGSRefAlias_AllDisplayNamesMap {
extern uint8_t atexit_BGSRefAlias_AllDisplayNamesMap;
void* atexit_atonexit(void*);

void init_BGSRefAlias_AllDisplayNamesMap(void) {
    atexit_atonexit(&atexit_BGSRefAlias_AllDisplayNamesMap);
}
}   // namespace ns_init_BGSRefAlias_AllDisplayNamesMap

// @f4 0x1429d46c0  shared/tesforms/character/BGSRefAlias.cpp:60
namespace ns_init_BGSRefAlias_AllFactionArraysMap {
extern uint8_t atexit_BGSRefAlias_AllFactionArraysMap;
void* atexit_atonexit(void*);

void init_BGSRefAlias_AllFactionArraysMap(void) {
    atexit_atonexit(&atexit_BGSRefAlias_AllFactionArraysMap);
}
}   // namespace ns_init_BGSRefAlias_AllFactionArraysMap

// @f4 0x1429d46d0  shared/tesforms/character/BGSRefAlias.cpp:69
namespace ns_init_BGSBaseAlias_AllForceIntoMap {
extern uint8_t atexit_BGSBaseAlias_AllForceIntoMap;
void* atexit_atonexit(void*);

void init_BGSBaseAlias_AllForceIntoMap(void) {
    atexit_atonexit(&atexit_BGSBaseAlias_AllForceIntoMap);
}
}   // namespace ns_init_BGSBaseAlias_AllForceIntoMap

// @f4 0x1429d46e0  shared/tesforms/character/BGSRefAlias.cpp:62
namespace ns_init_BGSRefAlias_AllKeywordDataMap {
extern uint8_t atexit_BGSRefAlias_AllKeywordDataMap;
void* atexit_atonexit(void*);

void init_BGSRefAlias_AllKeywordDataMap(void) {
    atexit_atonexit(&atexit_BGSRefAlias_AllKeywordDataMap);
}
}   // namespace ns_init_BGSRefAlias_AllKeywordDataMap

// @f4 0x1429d46f0  shared/tesforms/character/BGSRefAlias.cpp:65
namespace ns_init_BGSRefAlias_AllLinkedAliasAMap {
extern uint8_t atexit_BGSRefAlias_AllLinkedAliasAMap;
void* atexit_atonexit(void*);

void init_BGSRefAlias_AllLinkedAliasAMap(void) {
    atexit_atonexit(&atexit_BGSRefAlias_AllLinkedAliasAMap);
}
}   // namespace ns_init_BGSRefAlias_AllLinkedAliasAMap

// @f4 0x1429d4700  shared/tesforms/character/BGSRefAlias.cpp:66
namespace ns_init_BGSBaseAlias_AllLinkedExternalMap {
extern uint8_t atexit_BGSBaseAlias_AllLinkedExternalMap;
void* atexit_atonexit(void*);

void init_BGSBaseAlias_AllLinkedExternalMap(void) {
    atexit_atonexit(&atexit_BGSBaseAlias_AllLinkedExternalMap);
}
}   // namespace ns_init_BGSBaseAlias_AllLinkedExternalMap

// @f4 0x1429d4710  shared/tesforms/character/BGSRefAlias.cpp:64
namespace ns_init_BGSRefAlias_AllOverridePacksMap {
extern uint8_t atexit_BGSRefAlias_AllOverridePacksMap;
void* atexit_atonexit(void*);

void init_BGSRefAlias_AllOverridePacksMap(void) {
    atexit_atonexit(&atexit_BGSRefAlias_AllOverridePacksMap);
}
}   // namespace ns_init_BGSRefAlias_AllOverridePacksMap

// @f4 0x1429d4720  shared/tesforms/character/BGSRefAlias.cpp:61
namespace ns_init_BGSRefAlias_AllPackageArraysMap {
extern uint8_t atexit_BGSRefAlias_AllPackageArraysMap;
void* atexit_atonexit(void*);

void init_BGSRefAlias_AllPackageArraysMap(void) {
    atexit_atonexit(&atexit_BGSRefAlias_AllPackageArraysMap);
}
}   // namespace ns_init_BGSRefAlias_AllPackageArraysMap

// @f4 0x1429d4730  shared/tesforms/character/BGSRefAlias.cpp:59
namespace ns_init_BGSRefAlias_AllSpellArraysMap {
extern uint8_t atexit_BGSRefAlias_AllSpellArraysMap;
void* atexit_atonexit(void*);

void init_BGSRefAlias_AllSpellArraysMap(void) {
    atexit_atonexit(&atexit_BGSRefAlias_AllSpellArraysMap);
}
}   // namespace ns_init_BGSRefAlias_AllSpellArraysMap

// @f4 0x1429d4740  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias

// @f4 0x1429d4770  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSRefAlias(void) {
    BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x1429d4780  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias

// @f4 0x1429d4790  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias

// @f4 0x1429d47a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias

// @f4 0x1429d47b0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias

// @f4 0x1429d47c0  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSRefAlias;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSRefAlias(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSRefAlias);
}

// @f4 0x1429d47d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias;
void* atexit_atonexit(void*);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias(void) {
    atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias

// @f4 0x1429d47e0  shared/tesforms/character/BGSRefAlias.cpp:55
namespace ns_init_BGSRefAlias_Type {
extern unsigned char BGSRefAlias_Type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BGSRefAlias_Type();

void init_BGSRefAlias_Type()
{
    BSFixedString_ctor_char(BGSRefAlias_Type, "Ref");
    atexit_atonexit(atexit_BGSRefAlias_Type);
}
}   // namespace ns_init_BGSRefAlias_Type

// @f4 0x1429d4810  shared/tesforms/character/BGSRefAlias.cpp:73
namespace ns_init_AllDeathItemMap {
extern uint8_t atexit_AllDeathItemMap;
void* atexit_atonexit(void*);

void init_AllDeathItemMap(void) {
    atexit_atonexit(&atexit_AllDeathItemMap);
}
}   // namespace ns_init_AllDeathItemMap

// @f4 0x1429d4820  shared/tesforms/character/BGSRefAlias.cpp:74
namespace ns_init_AllForcedVoiceMap {
extern uint8_t atexit_AllForcedVoiceMap;
void* atexit_atonexit(void*);

void init_AllForcedVoiceMap(void) {
    atexit_atonexit(&atexit_AllForcedVoiceMap);
}
}   // namespace ns_init_AllForcedVoiceMap

// @f4 0x1429d4830  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BGSRefAlias {
extern float DEG_1_BGSRefAlias;
extern float DEG_15_BGSRefAlias;

void init_DEG_15_BGSRefAlias()
{
	DEG_15_BGSRefAlias = 15.0f * DEG_1_BGSRefAlias;
}
}   // namespace ns_init_DEG_15_BGSRefAlias

// @f4 0x1429d4850  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BGSRefAlias {
extern float DEG_TO_RAD_BGSRefAlias;
extern float DEG_1_BGSRefAlias;

void init_DEG_1_BGSRefAlias()
{
    DEG_1_BGSRefAlias = DEG_TO_RAD_BGSRefAlias;
}
}   // namespace ns_init_DEG_1_BGSRefAlias

// @f4 0x1429d4870  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BGSRefAlias[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSRefAlias()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BGSRefAlias, 0);
}

// @f4 0x1429d4880  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSRefAlias {
extern float fHk2BSScaleSC_BGSRefAlias;
extern float fBS2HkScaleSC_BGSRefAlias;

void init_bhkConvert_fBS2HkScaleSC_BGSRefAlias()
{
    fBS2HkScaleSC_BGSRefAlias = 1.0f / fHk2BSScaleSC_BGSRefAlias;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSRefAlias

// @f4 0x1429d48a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSRefAlias {
extern float DEG_15_BGSRefAlias;
extern float fMaxAngleToConsiderForwardC_BGSRefAlias;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSRefAlias()
{
    fMaxAngleToConsiderForwardC_BGSRefAlias = DEG_15_BGSRefAlias;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSRefAlias

// @f4 0x1429d48c0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSRefAlias {
extern float DEG_15_BGSRefAlias;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSRefAlias;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSRefAlias()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSRefAlias = DEG_15_BGSRefAlias;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BGSRefAlias

// @f4 0x1429d48e0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BGSRefAlias {
extern float DEG_1_BGSRefAlias;
extern float fSmallAngleS_BGSRefAlias;

void init_Movement_Constants_fSmallAngleS_BGSRefAlias()
{
    fSmallAngleS_BGSRefAlias = DEG_1_BGSRefAlias;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSRefAlias

// @f4 0x1429d4900  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSRefAlias {
extern float DEG_1_BGSRefAlias;
extern float fSmallAngleSpeedS_BGSRefAlias;

void init_Movement_Constants_fSmallAngleSpeedS_BGSRefAlias()
{
    fSmallAngleSpeedS_BGSRefAlias = DEG_1_BGSRefAlias;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSRefAlias

// @f4 0x1429d4920  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSRefAlias {
extern float fBS2HkScaleSC_BGSRefAlias;
extern float vBS2HkScaleSC_BGSRefAlias;
extern float vBS2HkScaleSC_m128_f32_1_BGSRefAlias;
extern float vBS2HkScaleSC_m128_f32_2_BGSRefAlias;

void init_bhkConvert_vBS2HkScaleSC_BGSRefAlias()
{
	vBS2HkScaleSC_BGSRefAlias = fBS2HkScaleSC_BGSRefAlias;
	vBS2HkScaleSC_m128_f32_1_BGSRefAlias = fBS2HkScaleSC_BGSRefAlias;
	vBS2HkScaleSC_m128_f32_2_BGSRefAlias = fBS2HkScaleSC_BGSRefAlias;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSRefAlias

// @f4 0x1429d4950  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSRefAlias {
extern float fHk2BSScaleSC_BGSRefAlias;
extern float vHk2BSScaleSC_BGSRefAlias;
extern float vHk2BSScaleSC_m128_f32_1_BGSRefAlias;
extern float vHk2BSScaleSC_m128_f32_2_BGSRefAlias;

void init_bhkConvert_vHk2BSScaleSC_BGSRefAlias()
{
	vHk2BSScaleSC_BGSRefAlias = fHk2BSScaleSC_BGSRefAlias;
	vHk2BSScaleSC_m128_f32_1_BGSRefAlias = fHk2BSScaleSC_BGSRefAlias;
	vHk2BSScaleSC_m128_f32_2_BGSRefAlias = fHk2BSScaleSC_BGSRefAlias;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSRefAlias

// @f4 0x142b6da60
namespace ns_atexit_BGSRefAlias_AllContainersMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSRefAlias::AllContainersMap'

extern char BGSRefAlias_AllContainersMap_at_8;
void BSTScatterTableBase_dtor_BGSRefAlias_TESContainer(void *object);

void atexit_BGSRefAlias_AllContainersMap() { BSTScatterTableBase_dtor_BGSRefAlias_TESContainer(&BGSRefAlias_AllContainersMap_at_8); }
}   // namespace ns_atexit_BGSRefAlias_AllContainersMap

// @f4 0x142b6da70
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSRefAlias::AllDisplayNamesMap'

extern char BGSRefAlias_AllDisplayNamesMap_at_8;
void BSTScatterTableBase_dtor_BGSMessage(void *object);

void atexit_BGSRefAlias_AllDisplayNamesMap() { BSTScatterTableBase_dtor_BGSMessage(&BGSRefAlias_AllDisplayNamesMap_at_8); }

// @f4 0x142b6da80
namespace ns_atexit_BGSRefAlias_AllFactionArraysMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSRefAlias::AllFactionArraysMap'

extern char BGSRefAlias_AllFactionArraysMap_at_8;
void BSTScatterTableBase_dtor_BGSRefAlias_TESFaction(void *object);

void atexit_BGSRefAlias_AllFactionArraysMap() { BSTScatterTableBase_dtor_BGSRefAlias_TESFaction(&BGSRefAlias_AllFactionArraysMap_at_8); }
}   // namespace ns_atexit_BGSRefAlias_AllFactionArraysMap

// @f4 0x142b6da90
namespace ns_atexit_BGSBaseAlias_AllForceIntoMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSBaseAlias::AllForceIntoMap'

extern char BGSBaseAlias_AllForceIntoMap_at_8;
void BSTScatterTableBase_dtor_BGSBaseAlias_uint(void *object);

void atexit_BGSBaseAlias_AllForceIntoMap() { BSTScatterTableBase_dtor_BGSBaseAlias_uint(&BGSBaseAlias_AllForceIntoMap_at_8); }
}   // namespace ns_atexit_BGSBaseAlias_AllForceIntoMap

// @f4 0x142b6daa0
namespace ns_atexit_BGSRefAlias_AllKeywordDataMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSRefAlias::AllKeywordDataMap'

extern char BGSRefAlias_AllKeywordDataMap_at_8;
void BSTScatterTableBase_dtor_BGSRefAlias_BGSKeywordForm(void *object);

void atexit_BGSRefAlias_AllKeywordDataMap() { BSTScatterTableBase_dtor_BGSRefAlias_BGSKeywordForm(&BGSRefAlias_AllKeywordDataMap_at_8); }
}   // namespace ns_atexit_BGSRefAlias_AllKeywordDataMap

// @f4 0x142b6dab0
namespace ns_atexit_BGSRefAlias_AllLinkedAliasAMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSRefAlias::AllLinkedAliasAMap'

extern char BGSRefAlias_AllLinkedAliasAMap_at_8;
void BSTScatterTableBase_dtor_BGSRefAlias_BGSKeyword(void *object);

void atexit_BGSRefAlias_AllLinkedAliasAMap() { BSTScatterTableBase_dtor_BGSRefAlias_BGSKeyword(&BGSRefAlias_AllLinkedAliasAMap_at_8); }
}   // namespace ns_atexit_BGSRefAlias_AllLinkedAliasAMap

// @f4 0x142b6dac0
namespace ns_atexit_BGSBaseAlias_AllLinkedExternalMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSBaseAlias::AllLinkedExternalMap'

extern char BGSBaseAlias_AllLinkedExternalMap_at_8;
void BSTScatterTableBase_dtor_BGSBaseAlias_BSTArray(void *object);

void atexit_BGSBaseAlias_AllLinkedExternalMap() { BSTScatterTableBase_dtor_BGSBaseAlias_BSTArray(&BGSBaseAlias_AllLinkedExternalMap_at_8); }
}   // namespace ns_atexit_BGSBaseAlias_AllLinkedExternalMap

// @f4 0x142b6dad0
namespace ns_atexit_BGSRefAlias_AllOverridePacksMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSRefAlias::AllOverridePacksMap'

extern char BGSRefAlias_AllOverridePacksMap_at_8;
void BSTScatterTableBase_dtor_BGSOverridePackCollection(void *object);

void atexit_BGSRefAlias_AllOverridePacksMap() { BSTScatterTableBase_dtor_BGSOverridePackCollection(&BGSRefAlias_AllOverridePacksMap_at_8); }
}   // namespace ns_atexit_BGSRefAlias_AllOverridePacksMap

// @f4 0x142b6dae0
namespace ns_atexit_BGSRefAlias_AllPackageArraysMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSRefAlias::AllPackageArraysMap'

extern char BGSRefAlias_AllPackageArraysMap_at_8;
void BSTScatterTableBase_dtor_TESPackage(void *object);

void atexit_BGSRefAlias_AllPackageArraysMap() { BSTScatterTableBase_dtor_TESPackage(&BGSRefAlias_AllPackageArraysMap_at_8); }
}   // namespace ns_atexit_BGSRefAlias_AllPackageArraysMap

// @f4 0x142b6daf0
namespace ns_atexit_BGSRefAlias_AllSpellArraysMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSRefAlias::AllSpellArraysMap'

extern char BGSRefAlias_AllSpellArraysMap_at_8;
void BSTScatterTableBase_dtor_SpellItem(void *object);

void atexit_BGSRefAlias_AllSpellArraysMap() { BSTScatterTableBase_dtor_SpellItem(&BGSRefAlias_AllSpellArraysMap_at_8); }
}   // namespace ns_atexit_BGSRefAlias_AllSpellArraysMap

// @f4 0x142b6db00
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSRefAlias

// @f4 0x142b6db60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::Entr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BGSRefAlias

// @f4 0x142b6db70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTr...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BGSRefAlias

// @f4 0x142b6db80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BS...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BGSRefAlias

// @f4 0x142b6db90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSync...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BGSRefAlias

// @f4 0x142b6dba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSRefAlias {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVis...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSRefAlias()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BGSRefAlias

// @f4 0x142b6dbb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias {
// Same code as 0x140043a30 (matched). Original: dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSMo...'

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BGSRefAlias

// @f4 0x142b6dbc0
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BGSRefAlias::Type'

extern char BGSRefAlias_Type;
void BSFixedString_dtor(void *object);

void atexit_BGSRefAlias_Type() { BSFixedString_dtor(&BGSRefAlias_Type); }

// @f4 0x142b6dbd0
namespace ns_atexit_AllDeathItemMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::AllDeathItemMap'

extern char AllDeathItemMap_at_8;
void BSTScatterTableBase_dtor_BGSRefAlias_TESLevItem(void *object);

void atexit_AllDeathItemMap() { BSTScatterTableBase_dtor_BGSRefAlias_TESLevItem(&AllDeathItemMap_at_8); }
}   // namespace ns_atexit_AllDeathItemMap

// @f4 0x142b6dbe0
namespace ns_atexit_AllForcedVoiceMap {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for '(anonymous namespace)::AllForcedVoiceMap'

extern char AllForcedVoiceMap_at_8;
void BSTScatterTableBase_dtor_BGSVoiceType(void *object);

void atexit_AllForcedVoiceMap() { BSTScatterTableBase_dtor_BGSVoiceType(&AllForcedVoiceMap_at_8); }
}   // namespace ns_atexit_AllForcedVoiceMap
