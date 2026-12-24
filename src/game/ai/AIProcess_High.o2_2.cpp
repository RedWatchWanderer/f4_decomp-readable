// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include "Actor.h"
#include "BSTArray.h"
#include <stdint.h>
#include <windows.h>
#include "BSScrapArray.h"

// @f4 0x140e68130
namespace ns_BSTScatterTableKernel_GetAt_AIProcess_High {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt_AIProcess_High(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_AIProcess_High

// @f4 0x140e681c0
namespace ns_IsInArray_AIProcess_High {
int Find_AIProcess_High(void* self, void* arg0, int arg1, void* arg2);

bool IsInArray_AIProcess_High(void* self, void* arg0, void* arg2)
{
    return Find_AIProcess_High(self, arg0, 0, arg2) != -1;
}
}   // namespace ns_IsInArray_AIProcess_High

// @f4 0x140e68280
namespace ns_BSTScatterTableBase_KillTable_void_BGSKeyword_AITimeStamp_bool {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_void_BGSKeyword_AITimeStamp_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BGSKeyword_AITimeStamp_bool

// @f4 0x140e68340
namespace ns_BGSLoadGameBuffer_LoadFormID_BGSListForm {
// src: RTTI
class BGSListForm : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSListForm; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_BGSListForm(Reader* reader, BGSListForm** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSListForm*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace ns_BGSLoadGameBuffer_LoadFormID_BGSListForm

// @f4 0x140e683f0
namespace ns_QuickSort_AIProcess_High {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_AIProcess_High(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_AIProcess_High(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_AIProcess_High(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_AIProcess_High(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_AIProcess_High(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_AIProcess_High(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace ns_QuickSort_AIProcess_High

// @f4 0x140e68470
namespace ns_RequestLoadSubgraphChange {
// src: PC_PDB_2019 0x140e68470

class NiPoint3;

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_INVALID = 0
};

// The storage of a small array: the elements live in the inline buffer until they outgrow it.
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    uint32_t capacity;                      // 0x00 bit 31: the elements are in the inline buffer
    uint32_t pad;                           // 0x04
};

template <uint32_t Size>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    enum
    {
        InlineFlag = 0x80000000u
    };

    void* GetData()
    {
        return (capacity & InlineFlag) ? (void*)m_storage.buffer : m_storage.data;
    }

private:
    union Storage
    {
        void*   data;                       // 0x08 the heap block
        uint8_t buffer[Size];               // 0x08 the inline elements
    } m_storage;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

template <class T, int Count>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * Count> >
{
};

struct SubgraphIdentifier
{
    uint64_t value;
};

struct SubgraphHandle
{
    uint64_t value;
};

class TES
{
public:
    IO_TASK_PRIORITY GetCellPriority(TESObjectCELL const* pCell, NiPoint3* pPos);
};

namespace BGSAnimationSystemUtils
{
    void ReleaseSubGraph(Actor const& arActor, BSTSmallArray<SubgraphHandle, 2>& arSubGraphHandle, bool abFlag);
}

extern void* TESObjectREFR_pPlayerRefr;
extern TES*  tes_2;

bool RequestLoadSubgraphChange(Actor const& arActor,
                   bool (*const& arNeedChangeFunctor)(Actor const&, BSTSmallArray<SubgraphIdentifier, 2> const&),
                   bool (*const& arRequestFunctor)(Actor const&, IO_TASK_PRIORITY const&, BSTSmallArray<SubgraphHandle, 2>&, BSTSmallArray<SubgraphIdentifier, 2>&),
                   BSTSmallArray<SubgraphIdentifier, 2>& arCurrentSubGraphID,
                   BSTSmallArray<SubgraphIdentifier, 2>& arLoadingSubGraphID,
                   BSTSmallArray<SubgraphHandle, 2>& arLoadingSubGraphHandle)
{
    if (arNeedChangeFunctor(arActor, arCurrentSubGraphID))
    {
        if (arLoadingSubGraphHandle.size != 0)
        {
            if (!arNeedChangeFunctor(arActor, arLoadingSubGraphID))
                return true;

            BGSAnimationSystemUtils::ReleaseSubGraph(arActor, arLoadingSubGraphHandle, true);

            if (arLoadingSubGraphID.GetData() != 0)
            {
                arLoadingSubGraphID.Deallocate();
                arLoadingSubGraphID.size = 0;
            }
        }

        IO_TASK_PRIORITY epriority;
        if ((void*)&arActor == TESObjectREFR_pPlayerRefr)
            epriority = IO_TASK_PRIORITY_INVALID;
        else
            epriority = tes_2->GetCellPriority(arActor.pParentCell, 0);

        return arRequestFunctor(arActor, epriority, arLoadingSubGraphHandle, arLoadingSubGraphID);
    }

    return false;
}
}   // namespace ns_RequestLoadSubgraphChange

// @f4 0x140e68550
namespace ns_BSTScatterTableKernel_SetAt_AIProcess_High {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_AIProcess_High(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_AIProcess_High(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AIProcess_High(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_AIProcess_High

// @f4 0x140e686c0
namespace ns_BSTScatterTableBase_SetAtImpl_AIProcess_High {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_AIProcess_High(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_AIProcess_High(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_AIProcess_High(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_AIProcess_High(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_AIProcess_High(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_AIProcess_High

// @f4 0x140e68750
namespace ns_SortedFind_AIProcess_High {
class ActorKnowledge;

template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

typedef BSTTuple<unsigned int, NiPointer<ActorKnowledge> > ActorKnowledgeEntry;

namespace
{
    // Compares a target handle key against a sorted actor knowledge tuple.
    struct FindSortedActorKnowledgeFunctor
    {
        int operator()(const unsigned int& arValue, const ActorKnowledgeEntry& arEntry) const
        {
            return (arValue > arEntry.first) ? 1 : ((arValue < arEntry.first) ? -1 : 0);
        }
    };
}

template <class T, class Functor, class Allocator, class Key>
unsigned int SortedFind(const BSTArray<T, Allocator>& arArray, const Key& arValue, const Functor& arFunctor);

// Binary search over a sorted array of actor knowledge entries; returns the matching index or 0xFFFFFFFF.
// src: PC_PDB_2019 0x140e68750
template <>
unsigned int SortedFind<ActorKnowledgeEntry, FindSortedActorKnowledgeFunctor, BSTArrayHeapAllocator, unsigned int>(
    const BSTArray<ActorKnowledgeEntry, BSTArrayHeapAllocator>& arArray,
    const unsigned int& arValue,
    const FindSortedActorKnowledgeFunctor& arFunctor)
{
    bool bFound = false;
    unsigned int uiIndex = 0xFFFFFFFF;
    unsigned int uiCount = arArray.QSize();
    if (uiCount == 0)
    {
        uiIndex = 0;
    }
    else
    {
        int iLow = 0;
        int iHigh = uiCount - 1;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            unsigned int uiMid = ((iHigh - iLow) >> 1) + iLow;
            int iCmp = arFunctor(arValue, arArray[uiMid]);
            if (iCmp > 0)
            {
                iLow = uiMid + 1;
            }
            else if (iCmp < 0)
            {
                iHigh = uiMid - 1;
            }
            else
            {
                uiIndex = uiMid;
                bFound = true;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
        {
            uiIndex = iLow;
        }
    }
    return bFound ? uiIndex : 0xFFFFFFFF;
}
}   // namespace ns_SortedFind_AIProcess_High

// @f4 0x140e687e0
namespace ns_SortedInsert_AIProcess_High {
class SortedArray;
struct ArrayEntry;

extern int32_t FindFirstGreaterEqualSorted_AIProcess_High(const SortedArray* entries, const ArrayEntry& entry);
extern void BSTArray_Insert_u_int_BSTTuple_u_int_NiPointer_ActorKnowledge(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_AIProcess_High(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FindFirstGreaterEqualSorted_AIProcess_High(entries, entry);
    if (index != -1)
        BSTArray_Insert_u_int_BSTTuple_u_int_NiPointer_ActorKnowledge(entries, index, entry);
    return index;
}
}   // namespace ns_SortedInsert_AIProcess_High

// @f4 0x140e68820
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f0f7eb1d {
// BSVisit_TraverseScenegraphNPCollision_lambda_f0f7eb1d: walks a scene graph depth first from an object: an object whose collision object is a
// bhkNPCollisionObject has that collision object marked (bit 0x40 of its word at +0x18) by the visitor, which then
// asks to go on; a node's children (up to its array's free index) are walked in turn until a walk answers 1 (stop),
// and the last answer is returned. Slot names and member offsets after CommonLibF4 (NiObject.h, NiAVObject.h,
// NiNode.h, NiTArray.h, NiCollisionObject.h); private stand-ins until include/ has them.

class NiRTTI;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;

// Gamebryo's base object: its virtual slots 00-1F after CommonLibF4 NiObject.h and NiRefObject.h.
class NiObject
{
public:
    virtual ~NiObject();
    virtual void DeleteThis();
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual NiSwitchNode* IsSwitchNode();
    virtual BSFadeNode* IsFadeNode();
    virtual BSMultiBoundNode* IsMultiBoundNode();
    virtual BSGeometry* IsGeometry();
    virtual NiTriStrips* IsTriStrips();
    virtual BSTriShape* IsTriShape();
    virtual BSDynamicTriShape* IsDynamicTriShape();
    virtual BSSegmentedTriShape* IsSegmentedTriShape();
    virtual BSSubIndexTriShape* IsSubIndexTriShape();
    virtual NiGeometry* IsNiGeometry();
    virtual NiTriBasedGeom* IsNiTriBasedGeom();
    virtual NiTriShape* IsNiTriShape();
    virtual NiParticles* IsParticlesGeom();
    virtual NiParticleSystem* IsParticleSystem();
    virtual BSLines* IsLinesGeom();
    virtual NiLight* IsLight();
    virtual bhkNiCollisionObject* IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject* IsBhkBlendCollisionObject();
    virtual bhkRigidBody* IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint* IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject* IsbhkNPCollisionObject();
    virtual NiObject* CreateClone(NiCloningProcess& cloneData);
    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& stream);
    virtual bool RegisterStreamables(NiStream& stream);
    virtual void SaveBinary(NiStream& stream);
    virtual bool IsEqual(NiObject* object);

    unsigned char unknown008[0x8];
};

class NiAVObject;

// src: RTTI (class name); member after CommonLibF4 NiCollisionObject.h
class NiCollisionObject : public NiObject
{
public:
    NiAVObject* sceneObject;   // 10
    uint16_t unknown018;
};

// src: RTTI (class name); member after CommonLibF4 NiAVObject.h
class NiAVObject : public NiObject
{
public:
    uint8_t unknown010[0xf0];
    NiCollisionObject* collisionObject;   // 100
    uint8_t unknown108[0x18];
};

// The children array of a node, after CommonLibF4 NiTArray.h.
struct NiChildArray
{
    uint8_t unknown000[0x8];
    NiAVObject** _data;   // 08
    uint16_t _capacity;   // 10
    uint16_t _freeIdx;    // 12
    uint16_t _size;       // 14
    uint16_t _growthSize; // 16
};

// src: RTTI (class name); member after CommonLibF4 NiNode.h
class NiNode : public NiAVObject
{
public:
    NiChildArray children;   // 120
};

struct CollisionMarker
{
    // Marks the collision object and asks to go on.
    uint32_t operator()(NiCollisionObject* collision) const
    {
        collision->unknown018 |= 0x40;
        return 0;
    }
};

uint32_t BSVisit_TraverseScenegraphNPCollision_lambda_f0f7eb1d(NiAVObject* object, const CollisionMarker& visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiCollisionObject* collision = object->collisionObject;
        if (collision && collision->IsbhkNPCollisionObject())
            result = visitor(collision);
        if (result == 0)
        {
            NiNode* node = object->IsNode();
            if (node)
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_f0f7eb1d(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_f0f7eb1d

// @f4 0x140e68900
namespace ns_BSPathfindingTemporary_PathingRequestCover_ctor {
extern unsigned char BSPathfindingTemporary_PathingRequestCover_vftable[];

struct Object
{
    unsigned char* unknown000;
    long refCount;
};

void PathingRequestCover_ctor(void* object);

Object* BSPathfindingTemporary_PathingRequestCover_ctor(Object* object)
{
    PathingRequestCover_ctor(object);
    object->unknown000 = BSPathfindingTemporary_PathingRequestCover_vftable;
    InterlockedIncrement(&object->refCount);
    return object;
}
}   // namespace ns_BSPathfindingTemporary_PathingRequestCover_ctor

// @f4 0x140e68930
namespace ns_BSScrapArray_AttractData_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<`anonymous_namespace'::AttractData>: a BSTArray<`anonymous_namespace'::AttractData, BSScrapArrayAllocator>.
class Anonymous_namespace_AttractDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    Anonymous_namespace_AttractDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
Anonymous_namespace_AttractDataScrapArray* Anonymous_namespace_AttractDataScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 16  /* sizeof(`anonymous_namespace'::AttractData) */);
    return this;
}
}   // namespace ns_BSScrapArray_AttractData_ctor

// @f4 0x140e689a0
namespace ns_BSScrapArray_InteractionUtils_MarkerData_ctor_u_int {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<InteractionUtils::MarkerData>: a BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>.
class InteractionUtils_MarkerDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    InteractionUtils_MarkerDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
InteractionUtils_MarkerDataScrapArray* InteractionUtils_MarkerDataScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 40  /* sizeof(InteractionUtils::MarkerData) */);
    return this;
}
}   // namespace ns_BSScrapArray_InteractionUtils_MarkerData_ctor_u_int

// @f4 0x140e68a10
namespace ns_BSScrapArray_PathingCoverLocation_ctor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_PathingCoverLocation_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_PathingCoverLocation_ctor

// @f4 0x140e68a40
namespace ns_BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_ctor

// @f4 0x140e68a60
namespace ns_BSTArray_ctor_AIProcess_High {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_AIProcess_High(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_AIProcess_High

// @f4 0x140e68a80
namespace ns_BSTArray_ctor_AIProcess_High_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_AIProcess_High_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_AIProcess_High_2

// @f4 0x140e68aa0
namespace ns_BSTArray_AttractData_BSScrapArrayAllocator_ctor {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED initializes scrap-backed storage and reserves the requested element count.
uint8_t* InitializeScrapArrayFor10ByteEntries(uint8_t* fields, uint32_t count) {
    *reinterpret_cast<uint64_t*>(fields) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 0x10) = 0;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    BSTArrayBase_ctor(entries);
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    BSTArrayBase_InitialReserve(entries, callback, count, 0x10);
    return fields;
}
}   // namespace ns_BSTArray_AttractData_BSScrapArrayAllocator_ctor

// @f4 0x140e68b10
namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace ns_BSTArray_IDLE_REPLAY_DELAY_BSTSmallArrayHeapAllocator_16_ctor

// @f4 0x140e68b40
namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_ctor_u_int {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<InteractionUtils::MarkerData, BSScrapArrayAllocator>
class InteractionUtils_MarkerDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    InteractionUtils_MarkerDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
InteractionUtils_MarkerDataScrapBSTArray* InteractionUtils_MarkerDataScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 40  /* sizeof(InteractionUtils::MarkerData) */);
    return this;
}
}   // namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_ctor_u_int

// @f4 0x140e68bb0
namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_PathingCoverLocation_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_PathingCoverLocation_BSScrapArrayAllocator_ctor

// @f4 0x140e68be0
namespace ns_BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_ctor

// @f4 0x140e68db0
namespace ns_BSTSmallArray_IDLE_REPLAY_DELAY_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_IDLE_REPLAY_DELAY_1_ctor(void* apArg1)
{
    *reinterpret_cast<uint32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x18);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_IDLE_REPLAY_DELAY_1_ctor

// @f4 0x140e68de0
namespace ns_BSTSmallArray_DEFAULT_OBJECT_2_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_DEFAULT_OBJECT_2_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_DEFAULT_OBJECT_2_ctor

// @f4 0x140e68f20
namespace ns_AnimationSpeedInformationTypes_AnimationStateAdjustment_ctor_AnimationSpeedInformationTypes_AnimationStateAdjustment {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, const void* other);

struct BSFixedString {
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c;
    uint8_t unk0d;
};

extern "C" BSFixedString* AnimationSpeedInformationTypes_AnimationStateAdjustment_ctor_AnimationSpeedInformationTypes_AnimationStateAdjustment(BSFixedString* self, const BSFixedString* other)
{
    BSFixedString_ctor_BSFixedString(self, other);
    self->unk08 = other->unk08;
    self->unk0c = other->unk0c;
    self->unk0d = other->unk0d;
    return self;
}
}   // namespace ns_AnimationSpeedInformationTypes_AnimationStateAdjustment_ctor_AnimationSpeedInformationTypes_AnimationStateAdjustment
