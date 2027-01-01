// Functions of shared/pathfinding/obstacle/NavMeshObstacleCoverManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <stdint.h>
#include "shared/ChainNode.h"
#include "shared/ChainTable.h"
#include "shared/HashEntry.h"
#include "shared/HashMap.h"
#include "shared/HashTable.h"
#include "shared/InstancePool.h"
#include "shared/ManagedObject.h"
#include "shared/PoolState.h"
#include "shared/RefBase.h"
#include "shared/ScatterGrowSlot.h"
#include "shared/ScatterTable.h"
#include "shared/ScatterTableCounts.h"
#include "shared/TableEntry.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "TESForm.h"
#include "types/BSNavmeshObstacleCoverData.h"

// @f4 0x140286940  shared/pathfinding/obstacle/NavMeshObstacleCoverManager.cpp:33
namespace ns_NavMeshObstacleCoverManager_dtor {
extern "C" void* NavMeshObstacleCoverManager_vftable;
extern "C" float BSTScatterTableKernel_NoOpFunctor_BSNavmeshObstacleCoverDataArray;
extern "C" void BSTScatterTableBase_KillTable_BSNavmeshObstacleCoverDataArray(void* self, float* value, bool flag);
extern "C" void TESForm_dtor(void* self);

struct NavMeshObstacleCoverManager {
    void* vtable;
    uint8_t unk08[0x20];
    uint8_t unk28[0x28];
};

extern "C" void NavMeshObstacleCoverManager_dtor(NavMeshObstacleCoverManager* self)
{
    self->vtable = &NavMeshObstacleCoverManager_vftable;
    BSTScatterTableBase_KillTable_BSNavmeshObstacleCoverDataArray(&self->unk28[0], &BSTScatterTableKernel_NoOpFunctor_BSNavmeshObstacleCoverDataArray, false);
    BSTScatterTableBase_KillTable_BSNavmeshObstacleCoverDataArray(&self->unk28[0], &BSTScatterTableKernel_NoOpFunctor_BSNavmeshObstacleCoverDataArray, true);
    TESForm_dtor(self);
}
}   // namespace ns_NavMeshObstacleCoverManager_dtor

// @f4 0x1402869a0  shared/pathfinding/obstacle/NavMeshObstacleCoverManager.cpp:114
namespace ns_NavMeshObstacleCoverManager_IsObstacle {
// src: PC_PDB_2019 0x1402869a0 (NavMeshObstacleCoverManager::IsObstacle, Shared/Pathfinding/Obstacle/NavMeshObstacleCoverManager.cpp)
// An object is an obstacle if its form says so (virtual slot 34), or if it carries the "cut navmesh when landed"
// keyword or the power armor keyword.


// src: RTTI (IKeywordFormBase)
class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};


// src: RTTI (BGSKeywordForm: BaseFormComponent, IKeywordFormBase at +8)
class BGSKeywordForm
{
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);

    void* BaseFormComponentVtable;   // 00
    IKeywordFormBase KeywordFormBase;  // 08
};


class TESBoundObject : public TESForm
{
};

// InteractionUtils::GetCutNavmeshWhenLandedKeyword and PowerArmor::GetPipboyLightOverrideKeyword (src: PC_PDB_2019);
// not in the shared symbol map yet, so called by placeholder.
const BGSKeyword* InteractionUtils_GetCutNavmeshWhenLandedKeyword();
const BGSKeyword* PowerArmor_GetFurnitureKeyword();

// src: PC_PDB_2019 (NavMeshObstacleCoverManager)
class NavMeshObstacleCoverManager
{
public:
    bool IsObstacle(const TESBoundObject& arBoundObject);
};

bool NavMeshObstacleCoverManager::IsObstacle(const TESBoundObject& arBoundObject)
{
    bool bobstacle = arBoundObject.GetObstacle();
    if (!bobstacle)
    {
        const BGSKeywordForm* pkeywordForm = BGSKeywordForm::GetFormAsKeywordFormConst(&arBoundObject);
        if (pkeywordForm)
        {
            if (pkeywordForm->KeywordFormBase.HasKeyword(InteractionUtils_GetCutNavmeshWhenLandedKeyword(), 0)
                || pkeywordForm->KeywordFormBase.HasKeyword(PowerArmor_GetFurnitureKeyword(), 0))
                return true;
        }
        return false;
    }
    return bobstacle;
}
}   // namespace ns_NavMeshObstacleCoverManager_IsObstacle

// @f4 0x140286e70  shared/pathfinding/obstacle/NavMeshObstacleCoverManager.cpp:106
namespace ns_NavMeshObstacleCoverManager_ClearData {
extern char BSTScatterTableKernel_NoOpFunctor_BSNavmeshObstacleCoverDataArray[];
void BSTScatterTableBase_KillTable_BSNavmeshObstacleCoverDataArray(unsigned __int64, void*, unsigned int);

void NavMeshObstacleCoverManager_ClearData(unsigned __int64 auiArg0)
{
	BSTScatterTableBase_KillTable_BSNavmeshObstacleCoverDataArray(auiArg0 + 0x28, BSTScatterTableKernel_NoOpFunctor_BSNavmeshObstacleCoverDataArray, 0);
}
}   // namespace ns_NavMeshObstacleCoverManager_ClearData

// @f4 0x140287010  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMeshObstacleCoverManager_lambda_0401de1c_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool NavMeshObstacleCoverManager_lambda_0401de1c_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_NavMeshObstacleCoverManager_lambda_0401de1c_operator_call

// @f4 0x140287090  bsmain/BSQueuedResourceCollection.h:216
namespace ns_NavMeshObstacleCoverManager_lambda_250d9c28_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool NavMeshObstacleCoverManager_lambda_250d9c28_operator_call(const uint32_t& key, void* const& aHandle)
{
    if (aHandle) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, aHandle, key);
    }
    return false;
}
}   // namespace ns_NavMeshObstacleCoverManager_lambda_250d9c28_operator_call

// @f4 0x140287120  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshObstacleCoverManager_lambda_2a5fec15_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMeshObstacleCoverManager_lambda_2a5fec15_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_NavMeshObstacleCoverManager_lambda_2a5fec15_operator_call

// @f4 0x140287170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshObstacleCoverManager_lambda_2a5fec15_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool NavMeshObstacleCoverManager_lambda_2a5fec15_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_NavMeshObstacleCoverManager_lambda_2a5fec15_helper_func_cdecl

// @f4 0x1402871f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshObstacleCoverManager_lambda_231ed383_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NavMeshObstacleCoverManager_lambda_231ed383_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NavMeshObstacleCoverManager_lambda_231ed383_operator_call

// @f4 0x140287210  bsmain/BSQueuedResourceCollection.h:251
namespace ns_NavMeshObstacleCoverManager_lambda_231ed383_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool NavMeshObstacleCoverManager_lambda_231ed383_helper_func_cdecl(void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_NavMeshObstacleCoverManager_lambda_231ed383_helper_func_cdecl

// @f4 0x140287240  bscore/BSTArray.inl:629

struct RefPointer {
    RefPointer(BSNavmeshObstacleCoverData* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->m_uiRefCount));
        }
    }
    BSNavmeshObstacleCoverData* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSNavmeshObstacleCoverData(RefArray* array, BSNavmeshObstacleCoverData* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[iindex]) RefPointer(item);
    }
    return iindex;
}

// @f4 0x1402872e0  bscore/BSTScatterTable.h:342
void NiPointer_BSNavmeshObstacleCoverDataArray_operator_assign_NavMeshObstacleCoverManager(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager(ChainTable* table, ChainNode* buckets, uint32_t hash, const BSFixedString* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == reinterpret_cast<uint64_t>(key->pData)) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool result = found != 0;
    if (result) {
        NiPointer_BSNavmeshObstacleCoverDataArray_operator_assign_NavMeshObstacleCoverManager(context, &found->value);
    }
    return result;
}

// @f4 0x140287350  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSNavmeshObstacleCoverDataArray {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void Free(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

void BSFixedString_dtor(BSFixedString* string);

// Shared value stored in the table; released when its last reference goes away.
struct BSNavmeshObstacleCoverDataArray
{
    void* pBuffer;
    void* unknown08;
    void* unknown10;
    volatile long refCount;
};

void BSTArrayRefCounted_dtor(BSNavmeshObstacleCoverDataArray* value);

struct BSTScatterTableEntry
{
    BSFixedString key;
    BSNavmeshObstacleCoverDataArray* Value;
    BSTScatterTableEntry* pNext;
};

typedef void (*EntryVisitor)(BSFixedString* key, BSNavmeshObstacleCoverDataArray** value);

struct NamedValueTable
{
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    BSTScatterTableEntry* sentinel;
    void* allocator;
    BSTScatterTableEntry* entries;

    void BSTScatterTableBase_KillTable_BSNavmeshObstacleCoverDataArray(EntryVisitor visitor, bool releaseStorage);
};

// Passes every used entry to the visitor, then releases its value and key. Frees the entry storage on request.
void NamedValueTable::BSTScatterTableBase_KillTable_BSNavmeshObstacleCoverDataArray(EntryVisitor aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = entries;
    if (pentry)
    {
        uint32_t uisize = capacity;
        while (uisize)
        {
            --uisize;
            if (pentry->pNext)
            {
                aFunctor(&pentry->key, &pentry->Value);
                BSNavmeshObstacleCoverDataArray* value = pentry->Value;
                pentry->pNext = 0;
                if (value && _InterlockedDecrement(&value->refCount) == 0)
                {
                    BSTArrayRefCounted_dtor(value);
                    Free(value);
                }
                BSFixedString_dtor(&pentry->key);
            }
            ++pentry;
        }
        if (abFreeMemory)
        {
            Free(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeOffset = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSNavmeshObstacleCoverDataArray

// @f4 0x140287470  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager {
struct BSFixedString;
extern "C" void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);

struct BSFixedString {
    void* pData;
    __forceinline BSFixedString(const BSFixedString& o) { BSFixedString_ctor_2(this, &o); }
};

struct BSNavmeshObstacleCoverDataArray {
    uint64_t unk00[3];
    volatile long refCount;
};

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager* mm, uint32_t* state);
void BSTArrayRefCounted_dtor(BSNavmeshObstacleCoverDataArray* obj);
}

struct NiPointer_BSNavmeshObstacleCoverDataArray {
    BSNavmeshObstacleCoverDataArray* m_pObject;

    __forceinline NiPointer_BSNavmeshObstacleCoverDataArray& operator=(const NiPointer_BSNavmeshObstacleCoverDataArray& other) {
        BSNavmeshObstacleCoverDataArray* old = m_pObject;
        BSNavmeshObstacleCoverDataArray* p = other.m_pObject;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            m_pObject = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTArrayRefCounted_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Instance_cbuffer.Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline NiPointer_BSNavmeshObstacleCoverDataArray(const NiPointer_BSNavmeshObstacleCoverDataArray& other) : m_pObject(other.m_pObject) {
        BSNavmeshObstacleCoverDataArray* p = other.m_pObject;
        if (p) { _InterlockedIncrement(&p->refCount); }
        m_pObject = p;
    }
};

struct BSTScatterTableEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSNavmeshObstacleCoverDataArray(BSTScatterTableEntry* dst, BSTScatterTableEntry* next, const BSFixedString* key, const NiPointer_BSNavmeshObstacleCoverDataArray* value);

struct BSTScatterTableEntry {
    BSFixedString Key;
    NiPointer_BSNavmeshObstacleCoverDataArray Value;
    BSTScatterTableEntry* pNext;

    __forceinline BSTScatterTableEntry(BSTScatterTableEntry* nextEntry, const BSFixedString& newKey, const NiPointer_BSNavmeshObstacleCoverDataArray& newValue)
        : Key(newKey), Value(newValue), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSNavmeshObstacleCoverDataArray(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;
    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, const BSFixedString* key, const NiPointer_BSNavmeshObstacleCoverDataArray* value);
};

// src: PC_PDB_2019 0x140287470
bool ScatterTable::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSFixedString* aKey, const NiPointer_BSNavmeshObstacleCoverDataArray* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Key.pData == aKey->pData) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSNavmeshObstacleCoverDataArray(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, phead->Key.pData, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        BSTScatterTableKernel_ConstructEntry_BSNavmeshObstacleCoverDataArray(freeEntry, phead->pNext, aKey, aValue);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSNavmeshObstacleCoverDataArray(phead, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager

// @f4 0x140287650  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager {
void BSTScatterTableBase_Rehash_BSNavmeshObstacleCoverDataArray(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSNavmeshObstacleCoverDataArray(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager

// @f4 0x1402876e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_NiPointer_BSNavmeshObstacleCoverData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NiPointer_BSNavmeshObstacleCoverData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NiPointer_BSNavmeshObstacleCoverData_BSTArrayHeapAllocator_ctor

// @f4 0x140287700  bsmain/bstarrayptr.h:48
namespace ns_BSTArrayRefCounted_ctor {
struct Member10
{
	char data[0x8];
};

struct BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData
{
	char pad00[0x10];
	Member10 k10;
	unsigned int m_uiRefCount;
};
void BSTArrayHeapAllocator_ctor(BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData* apThis);
void BSTArrayBase_ctor(void* apThis);

BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData* BSTArrayRefCounted_ctor(BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->m_uiRefCount = 0;
	return apThis;
}
}   // namespace ns_BSTArrayRefCounted_ctor

// @f4 0x1402877d0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSNavmeshObstacleCoverDataArray {
class BSNavmeshObstacleCoverDataArray;
struct NiPointer_BSNavmeshObstacleCoverDataArray { BSNavmeshObstacleCoverDataArray* m_pObject; };   // the members used here

extern "C" void BSFixedString_ctor_2(void* self, const void* other);

struct BSTScatterTableDefaultKVStorage {
    void* Key;
    void* Value;
};

struct RefCounted {
    uint64_t pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    volatile long m_uiRefCount;
};

extern "C" BSTScatterTableDefaultKVStorage* BSTScatterTableDefaultKVStorage_ctor_BSNavmeshObstacleCoverDataArray(BSTScatterTableDefaultKVStorage* self, const void* aKey, NiPointer_BSNavmeshObstacleCoverDataArray* aValue)
{
    BSFixedString_ctor_2(self, aKey);
    RefCounted* p = reinterpret_cast<RefCounted*>(aValue->m_pObject);
    self->Value = aValue->m_pObject;
    RefCounted* q = reinterpret_cast<RefCounted*>(aValue->m_pObject);
    if (q != nullptr) {
        _InterlockedIncrement(&q->m_uiRefCount);
    }
    self->Value = q;
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSNavmeshObstacleCoverDataArray

// @f4 0x140287810  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSNavmeshObstacleCoverDataArray {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct BSNavmeshObstacleCoverDataArray {
    uint64_t pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    volatile long m_uiRefCount;
};

struct BSTScatterTableEntry {
    BSFixedString str;
    BSNavmeshObstacleCoverDataArray* Value;
    void* pNext;
};

extern "C" BSTScatterTableEntry* BSTScatterTableEntry_ctor_BSNavmeshObstacleCoverDataArray(BSTScatterTableEntry* self, void* apNext, const void* aKey, BSNavmeshObstacleCoverDataArray** aValue)
{
    BSFixedString_ctor_2(&self->str, aKey);
    BSNavmeshObstacleCoverDataArray* obj = *aValue;
    self->Value = obj;
    BSNavmeshObstacleCoverDataArray* obj2 = *aValue;
    if (obj2 != nullptr) {
        _InterlockedIncrement(&obj2->m_uiRefCount);
    }
    self->Value = obj2;
    self->pNext = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSNavmeshObstacleCoverDataArray

// @f4 0x140287940
namespace ns_BSNavmeshObstacleCoverDataArray_ctor {
struct Member10
{
	char data[0x8];
};

struct BSNavmeshObstacleCoverDataArray
{
	char pad00[0x10];
	Member10 k10;
	unsigned int m_uiRefCount;
};
void BSTArrayHeapAllocator_ctor(BSNavmeshObstacleCoverDataArray* apThis);
void BSTArrayBase_ctor(void* apThis);

BSNavmeshObstacleCoverDataArray* BSNavmeshObstacleCoverDataArray_ctor(BSNavmeshObstacleCoverDataArray* apThis)
{
	BSTArrayHeapAllocator_ctor(apThis);
	BSTArrayBase_ctor(&apThis->k10);
	apThis->m_uiRefCount = 0;
	return apThis;
}
}   // namespace ns_BSNavmeshObstacleCoverDataArray_ctor

// @f4 0x1402879a0  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSNavmeshObstacleCoverData_BSTArrayHeapAllocator_dtor {
struct NiPointer_BSNavmeshObstacleCoverData { RefBase* m_pObject; };

struct BSTArray_NiPointer_BSNavmeshObstacleCoverData {
    NiPointer_BSNavmeshObstacleCoverData* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSNavmeshObstacleCoverData_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void BSTArray_NiPointer_BSNavmeshObstacleCoverData::BSTArray_NiPointer_BSNavmeshObstacleCoverData_BSTArrayHeapAllocator_dtor() {
    NiPointer_BSNavmeshObstacleCoverData* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->m_pObject) {
                    p->m_pObject->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        iSize = 0;
    }
    BSTArrayBase_dtor(&iSize);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSNavmeshObstacleCoverData_BSTArrayHeapAllocator_dtor

// @f4 0x140287a10  bsmain/bstarrayptr.h:62
namespace ns_BSTArrayRefCounted_dtor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class BSNavmeshObstacleCoverData
{
public:
    virtual ~BSNavmeshObstacleCoverData();
    virtual void DeleteThis();
    volatile long refCount;     // 0x08
};

class NiPointer_BSNavmeshObstacleCoverData
{
public:
    ~NiPointer_BSNavmeshObstacleCoverData() throw()
    {
        BSNavmeshObstacleCoverData* p = object;
        if (p && AtomicDecrement(&p->refCount) == 0)
            p->DeleteThis();
    }
    BSNavmeshObstacleCoverData* object;
};

// Stand-in for the BSTArray base (destructor BSTArray_NiPointer_BSNavmeshObstacleCoverData_BSTArrayHeapAllocator_dtor).
class BSTArray_NiPointer_BSNavmeshObstacleCoverData_BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray_NiPointer_BSNavmeshObstacleCoverData_BSTArrayHeapAllocator_dtor_() throw();
};

class BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData : public BSTArray_NiPointer_BSNavmeshObstacleCoverData_BSTArrayHeapAllocator_dtor_
{
public:
    // src: PC_PDB_2019 0x140287a10
    ~BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData() throw();

    uint32_t m_uiRefCount;      // 0x18
};

BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData::~BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData() throw()
{
    NiPointer_BSNavmeshObstacleCoverData* data = (NiPointer_BSNavmeshObstacleCoverData*)this->data;
    if (data)
    {
        uint32_t count = size;
        NiPointer_BSNavmeshObstacleCoverData* it = data;
        if (count)
        {
            size_t n = count;
            do
            {
                it->~NiPointer_BSNavmeshObstacleCoverData();
                ++it;
                --n;
            } while (n);
        }
        Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArrayRefCounted_dtor

// @f4 0x140287af0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSNavmeshObstacleCoverDataArray {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Ref-counted block; the count word sits at +0x18.
struct BSNavmeshObstacleCoverDataArray
{
    uint64_t pBuffer;
    uint64_t unk08;
    uint64_t unk10;
    volatile long m_uiRefCount;
};

// Object holding the block pointer at +8.
struct BSTScatterTableDefaultKVStorage
{
    void* Key;
    BSNavmeshObstacleCoverDataArray* Value;
};

void BSTArrayRefCounted_dtor(BSNavmeshObstacleCoverDataArray* object);
void MemoryManager_UpdateInitState(void* allocator, int* lockState);
void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);
void BSFixedString_dtor(void* field);

// Drops the held block, then destroys the string field the holder starts with.
void BSTScatterTableDefaultKVStorage_dtor_BSNavmeshObstacleCoverDataArray(BSTScatterTableDefaultKVStorage* holder)
{
    {
        BSNavmeshObstacleCoverDataArray* object = holder->Value;
        if (object != nullptr && _InterlockedDecrement(&object->m_uiRefCount) == 0)
        {
            BSTArrayRefCounted_dtor(object);

            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
        }
    }

    BSFixedString_dtor(holder);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSNavmeshObstacleCoverDataArray

// @f4 0x140287b60  bscore/BSTScatterTable.h:73
namespace ns_BSTScatterTableEntry_dtor_BSNavmeshObstacleCoverDataArray {
extern "C" void BSTArrayRefCounted_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSNavmeshObstacleCoverDataArray {
    uint8_t unk00[0x18];
    volatile long m_uiRefCount;
};

struct BSTScatterTableEntry {
    uint8_t unk00[8];
    BSNavmeshObstacleCoverDataArray* Value;
    uint64_t pNext;
};

extern "C" void BSTScatterTableEntry_dtor_BSNavmeshObstacleCoverDataArray(BSTScatterTableEntry* self)
{
    BSNavmeshObstacleCoverDataArray* rbx = self->Value;
    self->pNext = 0;
    if (rbx != nullptr) {
        if (_InterlockedDecrement(&rbx->m_uiRefCount) == 0) {
            BSTArrayRefCounted_dtor(rbx);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
        }
    }
    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSNavmeshObstacleCoverDataArray

// @f4 0x140287c20  gamebryo/corelibs/nimain/nismartpointer.h:119
namespace ns_NiPointer_BSNavmeshObstacleCoverDataArray_dtor {
extern "C" void BSTArrayRefCounted_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct NiPointer_BSNavmeshObstacleCoverDataArray {
    void* m_pObject;
};

struct RefCounted {
    uint8_t unk00[0x18];
    volatile long m_uiRefCount;
};

extern "C" void NiPointer_BSNavmeshObstacleCoverDataArray_dtor(NiPointer_BSNavmeshObstacleCoverDataArray* self)
{
    RefCounted* obj = static_cast<RefCounted*>(self->m_pObject);
    if (obj == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&obj->m_uiRefCount) != 0) {
        return;
    }
    BSTArrayRefCounted_dtor(obj);
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
}
}   // namespace ns_NiPointer_BSNavmeshObstacleCoverDataArray_dtor

// @f4 0x140287ca0  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_BSNavmeshObstacleCoverDataArray_operator_assign_NavMeshObstacleCoverManager {
extern "C" void BSTArrayRefCounted_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct NiPointer_BSNavmeshObstacleCoverDataArray {
    void* m_pObject;
};

struct BSNavmeshObstacleCoverDataArray {
    uint8_t unk00[0x18];
    volatile long m_uiRefCount;
};

extern "C" NiPointer_BSNavmeshObstacleCoverDataArray* NiPointer_BSNavmeshObstacleCoverDataArray_operator_assign_NavMeshObstacleCoverManager(NiPointer_BSNavmeshObstacleCoverDataArray* self, NiPointer_BSNavmeshObstacleCoverDataArray* arPtr)
{
    BSNavmeshObstacleCoverDataArray* ptmp = static_cast<BSNavmeshObstacleCoverDataArray*>(self->m_pObject);
    BSNavmeshObstacleCoverDataArray* newPtr = static_cast<BSNavmeshObstacleCoverDataArray*>(arPtr->m_pObject);
    if (ptmp != newPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->m_uiRefCount);
        }
        self->m_pObject = newPtr;
        if (ptmp != nullptr) {
            if (_InterlockedDecrement(&ptmp->m_uiRefCount) == 0) {
                BSTArrayRefCounted_dtor(ptmp);
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptmp, false);
            }
        }
    }
    return self;
}
}   // namespace ns_NiPointer_BSNavmeshObstacleCoverDataArray_operator_assign_NavMeshObstacleCoverManager

// @f4 0x140287d20  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSNavmeshObstacleCoverDataArray_operator_assign_NavMeshObstacleCoverManager_2 {
struct ArrayItem;
struct ItemArray
{
    ArrayItem** entries;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;
};

struct BSNavmeshObstacleCoverDataArray : ItemArray
{
    long m_uiRefCount;
};

struct ArrayPointer
{
    BSNavmeshObstacleCoverDataArray* array;

    ArrayPointer& NiPointer_BSNavmeshObstacleCoverDataArray_operator_assign_NavMeshObstacleCoverManager_2(BSNavmeshObstacleCoverDataArray* replacement);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTArrayRefCounted_dtor(BSNavmeshObstacleCoverDataArray* array);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

ArrayPointer& ArrayPointer::NiPointer_BSNavmeshObstacleCoverDataArray_operator_assign_NavMeshObstacleCoverManager_2(BSNavmeshObstacleCoverDataArray* apObject)
{
    BSNavmeshObstacleCoverDataArray* ptmp = array;
    if (ptmp != apObject)
    {
        if (apObject)
            _InterlockedIncrement(&apObject->m_uiRefCount);
        array = apObject;
        if (ptmp && _InterlockedDecrement(&ptmp->m_uiRefCount) == 0)
        {
            BSTArrayRefCounted_dtor(ptmp);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptmp, false);
        }
    }
    return *this;
}
}   // namespace ns_NiPointer_BSNavmeshObstacleCoverDataArray_operator_assign_NavMeshObstacleCoverManager_2

// @f4 0x140287dd0
namespace ns_BSTArrayRefCounted_scalar_deleting_dtor_NiPointer {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTArrayRefCounted_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSTArrayRefCounted_scalar_deleting_dtor_NiPointer(void* object, uint32_t flags)
{
    BSTArrayRefCounted_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTArrayRefCounted_scalar_deleting_dtor_NiPointer

// @f4 0x140287e30
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSNavmeshObstacleCoverDataArray {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableEntry_dtor_BSNavmeshObstacleCoverDataArray(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSTScatterTableEntry_scalar_deleting_dtor_BSNavmeshObstacleCoverDataArray(void* object, uint32_t flags)
{
    BSTScatterTableEntry_dtor_BSNavmeshObstacleCoverDataArray(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSNavmeshObstacleCoverDataArray

// @f4 0x140287e90
#pragma push_macro("NI_REF_OBJECT_DECLARED")
namespace ns_NiPointer_BSNavmeshObstacleCoverData_scalar_deleting_dtor {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef NI_REF_OBJECT_DECLARED
#define NI_REF_OBJECT_DECLARED
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long m_uiRefCount;
};
#endif

NiRefObject** NiPointer_BSNavmeshObstacleCoverData_scalar_deleting_dtor(NiRefObject** object, unsigned int flags)
{
    NiRefObject* referenced = *object;
    if (referenced && _InterlockedDecrement(&referenced->m_uiRefCount) == 0) {
        referenced->DeleteThis();
    }
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_NiPointer_BSNavmeshObstacleCoverData_scalar_deleting_dtor
#pragma pop_macro("NI_REF_OBJECT_DECLARED")

// @f4 0x140287f00
namespace ns_BSPathingStreamRead_scalar_deleting_dtor {
struct BSPathingStreamReadVTable;
struct BSPathingStreamRead
{
    const BSPathingStreamReadVTable* vtable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const BSPathingStreamReadVTable BSPathingStreamRead_vftable;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

BSPathingStreamRead* BSPathingStreamRead_scalar_deleting_dtor(BSPathingStreamRead* object, uint32_t deletionFlags)
{
    object->vtable = &BSPathingStreamRead_vftable;
    const uint32_t freeStorage = 1;
    if (deletionFlags & freeStorage)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSPathingStreamRead_scalar_deleting_dtor

// @f4 0x140287f50
namespace ns_NavMeshObstacleCoverManager_scalar_deleting_dtor {
struct NavMeshObstacleCoverManager;

struct NavMeshObstacleCoverManager
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    unsigned char m28; // +0x28
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NavMeshObstacleCoverManager_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* TESForm_dtor(void*);
void* BSTScatterTableBase_KillTable_BSNavmeshObstacleCoverDataArray(void*, void (*)(), unsigned char);
void BSTScatterTableKernel_NoOpFunctor_BSNavmeshObstacleCoverDataArray();
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* NavMeshObstacleCoverManager_scalar_deleting_dtor(NavMeshObstacleCoverManager* apArg1, int apArg2)
{
    apArg1->m0 = NavMeshObstacleCoverManager_vftable;
    BSTScatterTableBase_KillTable_BSNavmeshObstacleCoverDataArray(&apArg1->m28, BSTScatterTableKernel_NoOpFunctor_BSNavmeshObstacleCoverDataArray, 0);
    BSTScatterTableBase_KillTable_BSNavmeshObstacleCoverDataArray(&apArg1->m28, BSTScatterTableKernel_NoOpFunctor_BSNavmeshObstacleCoverDataArray, 1);
    TESForm_dtor(apArg1);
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
}   // namespace ns_NavMeshObstacleCoverManager_scalar_deleting_dtor

// @f4 0x140287ff0
namespace ns_PathingStreamMasterFileRead_scalar_deleting_dtor {
// PathingStreamMasterFileRead_scalar_deleting_dtor: PathingStreamMasterFileRead, virtual function slot 16 (the deleting
// destructor). Unwinds to the BSPathingStreamRead base, then returns the object to its pool
// when bit 0 of a_flags asks for it, setting the pool up first if needed.

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
void MemoryManager_Deallocate(InstancePool* a_pool, void* a_block, int a_unk);

class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead() {}
};

class PathingStreamMasterFileRead : public BSPathingStreamRead
{
public:
    PathingStreamMasterFileRead* PathingStreamMasterFileRead_scalar_deleting_dtor(unsigned int a_flags);
};

PathingStreamMasterFileRead* PathingStreamMasterFileRead::PathingStreamMasterFileRead_scalar_deleting_dtor(unsigned int a_flags)
{
    this->BSPathingStreamRead::~BSPathingStreamRead();
    if (a_flags & 1) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_PathingStreamMasterFileRead_scalar_deleting_dtor

// @f4 0x140288060  bscore/BSTArray.inl:731
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_BSNavmeshObstacleCoverData(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}

// @f4 0x1402880a0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSNavmeshObstacleCoverDataArray {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* MemoryManager_Allocate(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager MemoryManager_Instance_cbuffer_global;  // the MemoryManager singleton
extern uint32_t MemoryManager_Instance_uiinitFence_global;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence_global != 2) {
        MemoryManager::MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer_global), &MemoryManager_Instance_uiinitFence_global);
    }
    return MemoryManager_Instance_cbuffer_global;
}

// BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>: one slot of the hash table.
struct BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry {
    void* key;
    void* value;
    BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>>
struct BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSTScatterTableHeapAllocator_Allocate_BSNavmeshObstacleCoverDataArray(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntryAllocator::BSTScatterTableHeapAllocator_Allocate_BSNavmeshObstacleCoverDataArray(uint32_t auiCount)
{
    return GetMemoryManager().MemoryManager_Allocate(auiCount * sizeof(BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry), 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSNavmeshObstacleCoverDataArray

// @f4 0x1402880f0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSNavmeshObstacleCoverData {
struct NiPointer_BSNavmeshObstacleCoverData {
    RefBase* m_pObject;
};
struct Elem16 {
    RefBase* obj;
    uint64_t unk08;
};

struct BSTArray_NiPointer_BSNavmeshObstacleCoverData {
    NiPointer_BSNavmeshObstacleCoverData* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_BSNavmeshObstacleCoverData(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void BSTArray_NiPointer_BSNavmeshObstacleCoverData::BSTArray_Clear_BSNavmeshObstacleCoverData(bool abFreeMemory) {
    NiPointer_BSNavmeshObstacleCoverData* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->m_pObject) {
                    p->m_pObject->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (abFreeMemory) {
            BSTArrayHeapAllocator_Deallocate();
        }
        iSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSNavmeshObstacleCoverData

// @f4 0x140288200  bscore/BSTScatterTable.h:1666
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSNavmeshObstacleCoverDataArray(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}

// @f4 0x140288240  bsmain/bstarrayptr.h:95
namespace ns_BSTArrayRefCounted_DecRefCount {
extern "C" void BSTArrayRefCounted_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData {
    uint8_t unk00[0x18];
    volatile long m_uiRefCount;
};

extern "C" void BSTArrayRefCounted_DecRefCount(BSTArrayRefCounted_NiPointer_BSNavmeshObstacleCoverData* self)
{
    if (_InterlockedDecrement(&self->m_uiRefCount) == 0 && self != nullptr) {
        BSTArrayRefCounted_dtor(self);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
}
}   // namespace ns_BSTArrayRefCounted_DecRefCount

// @f4 0x1402882b0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_BSNavmeshObstacleCoverData {
struct NiRefObject
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long m_uiRefCount;
};

void BSTArray_DestructItems_BSNavmeshObstacleCoverData(NiRefObject*** apThis, unsigned int aiStartIndex, unsigned int aiCount)
{
	NiRefObject** ppEntry = *apThis + aiStartIndex;
	for (unsigned int i = 0; i < aiCount; ++i)
	{
		NiRefObject* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->m_uiRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_DestructItems_BSNavmeshObstacleCoverData

// @f4 0x140288320  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager_2

// @f4 0x140288380  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSNavmeshObstacleCoverDataArray {
struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint64_t m_next;
    HashEntry* pTerminator;
    uint64_t field_18;
    HashEntry* pTable;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void NiPointer_BSNavmeshObstacleCoverDataArray_operator_assign_NavMeshObstacleCoverManager(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BSNavmeshObstacleCoverDataArray(BSTScatterTableBase* table, BSFixedString* aKey, void* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, reinterpret_cast<uint64_t>(aKey->pData), 0);

    HashEntry* found = 0;
    if (table->pTable) {
        HashEntry* entry = &table->pTable[hash & (table->uiSize - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == reinterpret_cast<uint64_t>(aKey->pData)) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->pTerminator);
        }
    }

    bool result = found != 0;
    if (result)
        NiPointer_BSNavmeshObstacleCoverDataArray_operator_assign_NavMeshObstacleCoverManager(aValue, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSNavmeshObstacleCoverDataArray

// @f4 0x140288430  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_BSNavmeshObstacleCoverDataArray {
// BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>: one slot of the hash table.
struct BSTScatterTableEntry {
    void* Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableKernel for keys BSFixedString and values NiPointer<BSNavmeshObstacleCoverDataArray>: the counts of a hash table.
struct BSTScatterTableKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_BSNavmeshObstacleCoverDataArray(BSTScatterTableEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetNewEntry_BSNavmeshObstacleCoverDataArray(BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSNavmeshObstacleCoverDataArray

// @f4 0x140288510  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSNavmeshObstacleCoverDataArray {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSTScatterTableKernel_NoOpFunctor_BSNavmeshObstacleCoverDataArray()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSNavmeshObstacleCoverDataArray

// @f4 0x140288570  bscore/BSTScatterTable.h:916
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_Rehash_BSNavmeshObstacleCoverDataArray {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager_2(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
#endif

void BSTScatterTableBase_Rehash_BSNavmeshObstacleCoverDataArray(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* poldTable = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Slot* allocated = static_cast<Slot*>(MemoryManager_Allocate(MemoryManager_Instance_cbuffer, sizeof(Slot) * uinewsize, 0, false));
    counts.capacity = uinewsize;
    counts.freeCount = uinewsize;
    entries = allocated;
    counts.freeOffset = uinewsize;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = uinewsize; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (poldTable) {
        Slot* slot = poldTable;
        for (uint32_t uioldsize = oldCapacity; uioldsize--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                BSCRC32_GenerateCRC_uint64(&hash, slot->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager_2(table, entries, hash, slot->item);
            }
        }
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSNavmeshObstacleCoverDataArray
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402886a0  gamebryo/corelibs/nimain/nismartpointer.h:82
namespace ns_NiPointer_BSNavmeshObstacleCoverDataArray_Release {
struct MemoryManager;
struct ObjectCollection;
struct ReferencedObject;
struct ObjectArray
{
    ReferencedObject** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t size;
};
struct BSNavmeshObstacleCoverDataArray
{
    ObjectArray objects;
    long m_uiRefCount;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSTArrayRefCounted_dtor(BSNavmeshObstacleCoverDataArray* array);

void NiPointer_BSNavmeshObstacleCoverDataArray_Release(ObjectCollection* collection, BSNavmeshObstacleCoverDataArray* apObject)
{
    if (apObject && _InterlockedDecrement(&apObject->m_uiRefCount) == 0)
    {
        BSTArrayRefCounted_dtor(apObject);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apObject, false);
    }
}
}   // namespace ns_NiPointer_BSNavmeshObstacleCoverDataArray_Release

// @f4 0x140288700  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager_2 {
extern HashEntry* BSTScatterTableKernel_GetNewEntry_BSNavmeshObstacleCoverDataArray(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager_2(HashTable* table, HashEntry* entries, uint32_t auiHashValue, const HashEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* phead = &entries[size_t(auiHashValue) & (table->capacity - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSNavmeshObstacleCoverDataArray(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            HashEntry* pcoll = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead)
                    pcoll = pcoll->next;
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager_2

// @f4 0x140288850  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager_2 {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSNavmeshObstacleCoverDataArray(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager_2(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSNavmeshObstacleCoverDataArray(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager_2

// @f4 0x1429bf400  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleCoverManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleCoverManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleCoverManager);
}

// @f4 0x1429bf410  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleCoverManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleCoverManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleCoverManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleCoverManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleCoverManager

// @f4 0x1429bf420  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_NavMeshObstacleCoverManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_NavMeshObstacleCoverManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_NavMeshObstacleCoverManager, 0);
}

// @f4 0x1429bf430  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_NavMeshObstacleCoverManager {
extern float fHk2BSScaleSC_NavMeshObstacleCoverManager;
extern float fBS2HkScaleSC_NavMeshObstacleCoverManager;

float init_bhkConvert_fBS2HkScaleSC_NavMeshObstacleCoverManager()
{
    fBS2HkScaleSC_NavMeshObstacleCoverManager = 1.0f / fHk2BSScaleSC_NavMeshObstacleCoverManager;
    return 1.0f / fHk2BSScaleSC_NavMeshObstacleCoverManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_NavMeshObstacleCoverManager

// @f4 0x1429bf450  bshavok/bhkconvert.h:61
extern "C" float fBS2HkScaleSC_NavMeshObstacleCoverManager;
extern "C" float vBS2HkScaleSC_NavMeshObstacleCoverManager;
extern "C" float vBS2HkScaleSC_m128_f32_1_NavMeshObstacleCoverManager;
extern "C" float vBS2HkScaleSC_m128_f32_2_NavMeshObstacleCoverManager;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_NavMeshObstacleCoverManager()
{
    float v = fBS2HkScaleSC_NavMeshObstacleCoverManager;
    vBS2HkScaleSC_NavMeshObstacleCoverManager = v;
    vBS2HkScaleSC_m128_f32_1_NavMeshObstacleCoverManager = v;
    vBS2HkScaleSC_m128_f32_2_NavMeshObstacleCoverManager = v;
}

// @f4 0x1429bf480  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_NavMeshObstacleCoverManager {
extern "C" float fHk2BSScaleSC_NavMeshObstacleCoverManager;
extern "C" float vHk2BSScaleSC_NavMeshObstacleCoverManager;
extern "C" float vHk2BSScaleSC_m128_f32_1_NavMeshObstacleCoverManager;
extern "C" float vHk2BSScaleSC_m128_f32_2_NavMeshObstacleCoverManager;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vHk2BSScaleSC_NavMeshObstacleCoverManager()
{
    float v = fHk2BSScaleSC_NavMeshObstacleCoverManager;
    vHk2BSScaleSC_NavMeshObstacleCoverManager = v;
    vHk2BSScaleSC_m128_f32_1_NavMeshObstacleCoverManager = v;
    vHk2BSScaleSC_m128_f32_2_NavMeshObstacleCoverManager = v;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_NavMeshObstacleCoverManager

// @f4 0x142b61be0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleCoverManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleCoverManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_NavMeshObstacleCoverManager

// @f4 0x142b61bf0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleCoverManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleCoverManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_NavMeshObstacleCoverManager
