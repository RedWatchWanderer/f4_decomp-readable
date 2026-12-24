// Functions of game/ai/combat/CombatGroup in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include <atomic>
#include "NiRefObject.h"
#include <string.h>

// @f4 0x14103b530
namespace ns_CombatBlackboardMember_DestroyObject_Actor {
void BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_Actor(void* object);

// src: reasoned — tail call on a sub-object at offset 8
void CombatBlackboardMember_DestroyObject_Actor(void* self, void* object)
{
    BSTScatterTableBase_dtor_BSTScatterTableTraits_BSPointerHandle_Actor((char*)object + 8);
}
}   // namespace ns_CombatBlackboardMember_DestroyObject_Actor

// @f4 0x14103b540
namespace ns_BSTScatterTableKernel_DestructEntry_BSPointerHandle_BSTSetKeyValuePolicy {
struct Self {
    void* f000;
    void* value;
};

// src: reasoned - field accessor at offset 0x8
void BSTScatterTableKernel_DestructEntry_BSPointerHandle_BSTSetKeyValuePolicy(Self* self)
{
    self->value = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSPointerHandle_BSTSetKeyValuePolicy

// @f4 0x14103b550
namespace ns_BSTArray_DestructItems_float_BGSWorldLocation {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_float_BGSWorldLocation()
{
}
}   // namespace ns_BSTArray_DestructItems_float_BGSWorldLocation

// @f4 0x14103b560
namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_ClusterMember_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_DestructItems

// @f4 0x14103b570
namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_DestructItems

// @f4 0x14103b580
namespace ns_BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_DestructItems

// @f4 0x14103b590
namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_DestructItems {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_DestructItems

// @f4 0x14103b5e0
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_DestructItems {
class CombatCluster {
public:
    virtual ~CombatCluster();
    virtual void DeleteThis();
    long refCount;
};

class CombatMember {
public:
    ~CombatMember() {
        CombatCluster* cluster = pCluster;
        if (cluster && _InterlockedDecrement(&cluster->refCount) == 0)
            cluster->DeleteThis();
    }
private:
    unsigned actorHandle;
    int iGroupStrategyAssignment;
    float fDamagePerSecond;
    float fCombatStrength;
    CombatCluster* pCluster;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x14103b5e0
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~T();
}

template void BSTArray<CombatMember, BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_DestructItems

// @f4 0x14103b7a0
namespace ns_BSTScatterTableBase_GetAtImpl_Actor_BSTSetKeyValuePolicy {
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_Actor_BSTSetKeyValuePolicy(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_Actor_BSTSetKeyValuePolicy

// @f4 0x14103b880
namespace ns_CombatCluster_GetClassType {
extern uint32_t CombatCluster_GetClassType_local_static_guard;
extern const char str_CombatCluster[];
extern uint32_t CombatCluster_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const void* argument);

uint32_t CombatCluster_GetClassType()
{
    if ((CombatCluster_GetClassType_local_static_guard & 1) == 0) {
        CombatCluster_GetClassType_local_static_guard |= 1;
        CombatCluster_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(str_CombatCluster);
    }
    return CombatCluster_GetClassType_uiclassType;
}
}   // namespace ns_CombatCluster_GetClassType

// @f4 0x14103b950
namespace ns_BSTSetBase_GetIsElement_Actor {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_2(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner {
    uint8_t pad0[0x8];
    Table table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Owner* table, const uint32_t& key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace ns_BSTSetBase_GetIsElement_Actor

// @f4 0x14103b9e0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSPointerHandle_Actor {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSPointerHandle_Actor(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_BSPointerHandle_Actor

// @f4 0x14103ba30
namespace ns_CombatBlackboardMember_GetObjectSize_Actor {
// Returns the fixed value 0x30; what the value means is not known yet.
int CombatBlackboardMember_GetObjectSize_Actor()
{
    return 0x30;
}
}   // namespace ns_CombatBlackboardMember_GetObjectSize_Actor

// @f4 0x14103ba40
namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle_Actor {
// BSTScatterTableKernel_GetOccupied_BSPointerHandle_Actor: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BSPointerHandle_Actor(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSPointerHandle_Actor

// @f4 0x14103ba60
namespace ns_BSPathingLOSGridMap_GetSeenPercent {
struct Self {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030;
    float value;
};

// src: reasoned - float accessor at offset 0x38
float BSPathingLOSGridMap_GetSeenPercent(Self* self)
{
    return self->value;
}
}   // namespace ns_BSPathingLOSGridMap_GetSeenPercent

// @f4 0x14103ba70
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup

// @f4 0x14103ba90
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2

// @f4 0x14103bab0
namespace ns_BSTScatterTableKernel_HashToIndex_CombatGroup {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_CombatGroup(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_CombatGroup

// @f4 0x14103bac0
namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_InitialReserve {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_ClusterMember_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_ClusterMember_BSScrapArrayAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace ns_BSTArray_ClusterMember_BSScrapArrayAllocator_InitialReserve

// @f4 0x14103bb00
namespace ns_BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_InitialReserve {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 24);
}
}   // namespace ns_BSTArray_CombatStrengthActorData_BSScrapArrayAllocator_InitialReserve

// @f4 0x14103bb60
namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Insert {
// BSTArray<BSTTuple<Actor *,float>,BSScrapArrayAllocator>::Insert  // src: PDB 1.10.155

class Actor;

// BSTTuple<Actor *,float>  // src: PDB 1.10.155
struct BSTTupleActorFloat
{
    Actor* First;
    float Second;
};

struct ScrapHeap;

extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;

    ScrapAllocatorFunctor(BSScrapArrayAllocator* allocator) : pAllocator(allocator), vftable(BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable) {}
};

// BSTArray<BSTTuple<Actor *,float>,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct BSTTupleActorFloatArray : BSScrapArrayAllocator, BSTArrayBase
{
    bool BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Insert(unsigned int aiIndex, const BSTTupleActorFloat& aValue);
};

extern "C" bool BSTArrayBase_InsertUninitialized(BSTArrayBase* apBase, BSTArrayBase::IAllocatorFunctor& arFunctor,
                              void* pBuffer, unsigned int uiAllocSize, unsigned int aiIndex,
                              unsigned int uiElementSize);

bool BSTTupleActorFloatArray::BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Insert(unsigned int aiIndex, const BSTTupleActorFloat& aValue)
{
    unsigned int uiAllocSize = this->capacity;
    void* pBuffer = this->data;
    ScrapAllocatorFunctor arFunctor(this);
    bool result = BSTArrayBase_InsertUninitialized(this, *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
                                pBuffer, uiAllocSize, aiIndex, 0x10u);
    if (result)
    {
        BSTTupleActorFloat* slot = (BSTTupleActorFloat*)this->data + aiIndex;
        if (slot != nullptr)
        {
            slot->First = aValue.First;
            slot->Second = aValue.Second;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_Insert

// @f4 0x14103bbe0
namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_InsertUninitialized {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_InsertUninitialized(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace ns_BSTArray_BSTTuple_Actor_float_BSScrapArrayAllocator_InsertUninitialized

// @f4 0x14103bc20
namespace ns_CombatBlackboardMember_LoadObject_Actor {
void CombatBlackboardUtilities_LoadObject_Actor(void *first, void *second);

void CombatBlackboardMember_LoadObject_Actor(void *, void *first, void *second) {
  CombatBlackboardUtilities_LoadObject_Actor(first, second);
}
}   // namespace ns_CombatBlackboardMember_LoadObject_Actor

// @f4 0x14103bc30
namespace ns_CombatBlackboardMember_MergeObjects_Actor {
struct CombatBlackboardActorSet;

struct CombatBlackboardSetMember {
	void* vtable;
	CombatBlackboardActorSet* set;
};

extern void BSTScatterTableBase_ForEachImpl_lambda_9fd29d7d(void* set, void* handleRef);

// Forwards the handle to the other member's actor set.
void CombatBlackboardMember_MergeObjects_Actor(CombatBlackboardSetMember* self, uint64_t value, CombatBlackboardSetMember* other)
{
	uint64_t handle = value;
	uint64_t* valuePtr = &handle;
	BSTScatterTableBase_ForEachImpl_lambda_9fd29d7d(&other->set, &valuePtr);
}
}   // namespace ns_CombatBlackboardMember_MergeObjects_Actor

// @f4 0x14103bc60
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_MoveItems {
struct CombatMember;  // CombatMember

// BSTArray<CombatMember, BSTArrayHeapAllocator>
struct CombatMemberArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatMemberArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(CombatMember) */);
}
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_MoveItems

// @f4 0x14103bc90
namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_MoveItems {
struct CombatSearchLocation;  // CombatSearchLocation

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatSearchLocationArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 48  /* sizeof(CombatSearchLocation) */);
}
}   // namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_MoveItems

// @f4 0x14103bcc0
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_MoveItems {
struct CombatTarget;  // CombatTarget

// BSTArray<CombatTarget, BSTArrayHeapAllocator>
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatTargetArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 208  /* sizeof(CombatTarget) */);
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_MoveItems

// @f4 0x14103bcf0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSPointerHandle_Actor {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSPointerHandle_Actor()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_BSPointerHandle_Actor

// @f4 0x14103bd00
namespace ns_BSTObjectArena_PageEnd_BSTTuple3 {
// BSTObjectArena_PageEnd_BSTTuple3: returns address 0x600 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* BSTObjectArena_PageEnd_BSTTuple3(void* self) { return (char*)self + 0x600; }
}   // namespace ns_BSTObjectArena_PageEnd_BSTTuple3

// @f4 0x14103bd10
namespace ns_BSTObjectArena_PageEnd_Actor {
void* BSTObjectArena_PageEnd_Actor(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace ns_BSTObjectArena_PageEnd_Actor

// @f4 0x14103bd20
namespace ns_BSTObjectArena_PageEndT_BSTTuple3 {
// BSTObjectArena_PageEndT_BSTTuple3: returns address 0x600 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* BSTObjectArena_PageEndT_BSTTuple3(void* self) { return (char*)self + 0x600; }
}   // namespace ns_BSTObjectArena_PageEndT_BSTTuple3

// @f4 0x14103bd30
namespace ns_BSTObjectArena_PageEndT_Actor {
void* BSTObjectArena_PageEndT_Actor(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace ns_BSTObjectArena_PageEndT_Actor

// @f4 0x14103c0a0
namespace ns_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* next;
};

struct Table_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(Table_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* table, Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* source);

void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor(Table_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* entries = (Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor

// @f4 0x14103c1f0
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_RemoveFast {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class CombatObject : public NiRefObject {};
class CombatCluster : public CombatObject {};

class CombatActor {
    unsigned hActor;
    float fWeightedDPS, fCombatStrength;
    int Flags;
};
class CombatMember : public CombatActor {
    NiPointer<CombatCluster> spCluster;
};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<CombatMember, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x14103c1f0
void BSTArray<CombatMember, BSTArrayHeapAllocator>::RemoveFast(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef CombatMember Item;
    const unsigned remaining = size - aiIndex - aiHowMany;
    const unsigned moved = remaining < aiHowMany ? remaining : aiHowMany;
    Item* item = static_cast<Item*>(data) + aiIndex;
    for (unsigned int i = 0; i < aiHowMany; ++i)
        item[i].~Item();
    MoveItems(data, aiIndex, size - moved, moved, sizeof(Item));
    size -= aiHowMany;
}
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14103c2a0
namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 48);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14103c300
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_CombatTarget_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 208);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_RemoveFast

// @f4 0x14103c360
namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple3 {
struct Block {
    uint64_t raw[0x600 / 8];
    Block* next;
};

struct BlockQueue {
    uint64_t unk00;
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    uint64_t unk28;
    Block* cur;

    void BSTObjectArenaScrapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_RemoveHeadPage_BSTTuple3(bool freeBlock);
};

// src: reasoned name (pop head block from queue and free or recycle)
void BlockQueue::BSTObjectArena_RemoveHeadPage_BSTTuple3(bool freeBlock) {
    Block* blk = head;
    Block* next = blk->next;
    if (blk == tail) {
        tailPtr = &head;
        unk28 = 0;
        cur = 0;
        tail = 0;
    } else {
        cur = next;
    }
    if (freeBlock) {
        BSTObjectArenaScrapAlloc_Deallocate(blk);
        head = next;
        return;
    }
    blk->next = freeList;
    freeList = head;
    head = next;
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSTTuple3

// @f4 0x14103c3e0
namespace ns_BSTObjectArena_RemoveHeadPage_CombatMember {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(Object* object, Node* node);

void BSTObjectArena_RemoveHeadPage_CombatMember(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        BSTObjectArenaScrapAlloc_Deallocate(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_CombatMember

// @f4 0x14103c460
namespace ns_BSTObjectArena_Reserve_BSTTuple3 {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x600];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_BSTTuple3(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x600) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x608);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0xc;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BSTTuple3

// @f4 0x14103c4f0
namespace ns_BSTObjectArena_Reserve_CombatMember {
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* BSTObjectArena_Reserve_CombatMember(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)BSTObjectArenaScrapAlloc_Allocate(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_CombatMember

// @f4 0x14103c580
namespace ns_CombatBlackboardMember_SaveObject_Actor {
// The save buffer.  src: traced callee header
class BGSSaveGameBuffer {
public:
    void SaveVariableSizedValue(unsigned int auiSize);
};

// Saves each element of the set.  src: traced callee
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_39929875(void* set, void* context);

class CombatBlackboardMemberBase {
};

// A blackboard member that serialises a set.  src: PC_PDB_2019 0x14103c580
class CombatBlackboardMember : public CombatBlackboardMemberBase {
public:
    virtual void SaveObject(BGSSaveGameBuffer* apSaveGameBuffer, void* apObject) const;
};

// Writes the element count and then each element through the functor.
void CombatBlackboardMember::SaveObject(BGSSaveGameBuffer* apSaveGameBuffer, void* apObject) const
{
    BGSSaveGameBuffer* pBuffer = apSaveGameBuffer;
    unsigned int size = apObject
        ? (*(unsigned int*)((char*)apObject + 0xc) - *(unsigned int*)((char*)apObject + 0x10))
        : 0;
    apSaveGameBuffer->SaveVariableSizedValue(size);

    BGSSaveGameBuffer** ppBuffer = &pBuffer;
    BGSSaveGameBuffer*** pppBuffer = &ppBuffer;
    BSTScatterTableBase_ForEachImpl_lambda_39929875((char*)apObject + 8, &pppBuffer);
}
}   // namespace ns_CombatBlackboardMember_SaveObject_Actor

// @f4 0x14103c5e0
namespace ns_BSTArray_float_BSScrapArrayAllocator_SetAllocSize {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_float_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_float_BSScrapArrayAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 4);
}
}   // namespace ns_BSTArray_float_BSScrapArrayAllocator_SetAllocSize

// @f4 0x14103c620
namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 12);
}
}   // namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14103c660
namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 48);
}
}   // namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14103c6a0
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_CombatTarget_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_CombatTarget_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 208);
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14103c6f0
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2

// @f4 0x14103c880
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2 {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BSTScatterTableTraits_BSPointerHandle_Actor(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSPointerHandle_Actor_CombatGroup_2

// @f4 0x14103c910
namespace ns_CombatMember_SetCluster {
struct Cluster
{
    virtual void vf0();
    virtual void DeleteThis();
    uint32_t refCount; // +0x8
};

struct CombatMember
{
    uint8_t pad0[0xc];
    uint32_t flags; // +0xc
    Cluster* spCluster; // +0x10
};

unsigned char CombatMember_SetCluster(CombatMember* apMember, Cluster* apCluster, unsigned char abActiveCluster)
{
    Cluster* oldCluster = apMember->spCluster;
    if (oldCluster != apCluster)
    {
        if (apCluster != nullptr)
            _InterlockedIncrement((long*)&apCluster->refCount);
        apMember->spCluster = apCluster;
        if (oldCluster != nullptr)
        {
            uint32_t newRefCount = _InterlockedDecrement((long*)&oldCluster->refCount);
            if (newRefCount == 0)
                oldCluster->DeleteThis();
        }
    }
    bool bActive = apMember->spCluster != nullptr && abActiveCluster != 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    if (bActive)
        apMember->flags |= 0x10000;
    else
        apMember->flags &= ~0x10000u;
    return bActive;
}
}   // namespace ns_CombatMember_SetCluster

// @f4 0x14103cbb0
namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetSize {
struct Position
{
    float x;
    float y;
    float z;
};

struct PositionArray
{
    Position* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    void Clear()
    {
        if (entries)
            count = 0;
    }

    bool BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetSize(uint32_t requested);
};

bool BSTArrayHeapAllocator_Allocate(PositionArray* array, uint32_t capacity, uint32_t entrySize);
bool BSTArrayHeapAllocator_Reallocate(PositionArray* array, uint32_t capacity, uint32_t count, uint32_t first, uint32_t skipped, uint32_t entrySize);
void BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_ConstructDefaultItems(PositionArray* array, uint32_t first, uint32_t count);

bool PositionArray::BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetSize(uint32_t requested)
{
    bool resized = true;
    if (!requested)
    {
        Clear();
    }
    else if (requested == count)
    {
        resized = true;
    }
    else if (requested > capacity)
    {
        resized = capacity == 0
            ? BSTArrayHeapAllocator_Allocate(this, requested, sizeof(Position))
            : BSTArrayHeapAllocator_Reallocate(this, requested, count, 0, 0, sizeof(Position));
        if (resized)
            BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_ConstructDefaultItems(this, count, requested - count);
    }
    else if (requested >= count)
    {
        BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_ConstructDefaultItems(this, count, requested - count);
    }

    if (resized)
        count = requested;
    return resized;
}
}   // namespace ns_BSTArray_CombatSearchDoor_BSTArrayHeapAllocator_SetSize

// @f4 0x14103cc50
namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x141b10ff0 (BSTArrayHeapAllocator::Allocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// src: PC_PDB_2019 0x141b11070 (BSTArrayHeapAllocator::Reallocate; the shared header does not declare it yet)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    NiPointer() : object(0) {}

    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class CombatCluster : public NiRefObject
{
};

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

private:
    // src: PC_PDB_2019
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T();
        }
    }
    // src: PC_PDB_2019
    void DestructItems(uint32_t index, uint32_t count);
};

// Sets the element count, growing the block and building or destroying elements as needed.
// src: PC_PDB_2019 0x14103cc50
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize < size) {
        DestructItems(newSize, size - newSize);
    } else {
        ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}

template bool BSTArray<NiPointer<CombatCluster> , BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_NiPointer_CombatCluster_BSTArrayHeapAllocator_SetSize

// @f4 0x14103cd80
namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_SetSize {
// A refcounted payload held by one combat member.  // src: PDB 1.10.155
struct CombatMemberRef
{
    virtual void OnZeroRefs() = 0;  // src: PDB 1.10.155
    virtual void Release() = 0;     // src: PDB 1.10.155
    long refCount;
};

// CombatMember  // src: PDB 1.10.155
struct CombatMember
{
    unsigned __int64 field0;
    unsigned __int64 field8;
    CombatMemberRef* object;
};

// BSTArray<CombatMember,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct CombatMemberArray : BSTArrayHeapAllocator, BSTArrayBase
{
    // BSTArray<CombatMember,BSTArrayHeapAllocator>::SetSize  // src: PDB 1.10.155
    bool BSTArray_CombatMember_BSTArrayHeapAllocator_SetSize(unsigned int aiNewSize);
};

extern "C" bool BSTArrayHeapAllocator_Allocate(CombatMemberArray* array, unsigned int count, unsigned int itemSize);
extern "C" bool BSTArrayHeapAllocator_Reallocate(CombatMemberArray* array, unsigned int minCount, unsigned int frontCount, unsigned int shiftCount, unsigned int backCount, unsigned int itemSize);
extern "C" void BSTArray_CombatMember_BSTArrayHeapAllocator_ConstructDefaultItems(CombatMemberArray* array, unsigned int index, unsigned int count);
extern "C" void BSTArray_CombatMember_BSTArrayHeapAllocator_DestructItems(CombatMemberArray* array, unsigned int index, unsigned int count);

// BSTArray<CombatMember,BSTArrayHeapAllocator>::SetSize  // src: PDB 1.10.155
bool CombatMemberArray::BSTArray_CombatMember_BSTArrayHeapAllocator_SetSize(unsigned int aiNewSize)
{
    CombatMemberArray* array = this;
    bool result = true;

    if (aiNewSize == 0)
    {
        if (array->data != nullptr)
        {
            unsigned int existingSize = array->size;
            if (existingSize != 0)
            {
                CombatMemberRef** slot = &((CombatMember*)array->data)->object;
                __int64 remaining = existingSize;
                do
                {
                    CombatMemberRef* object = *slot;
                    if (object != nullptr)
                    {
                        long newRefCount = _InterlockedDecrement(&object->refCount);
                        if (newRefCount == 0)
                            object->Release();
                    }
                    slot += 3;
                    --remaining;
                } while (remaining != 0);
            }
            array->size = 0;
        }
    }
    else
    {
        unsigned int current = array->size;
        if (aiNewSize == current)
        {
            result = true;
        }
        else
        {
            unsigned int capacity = array->capacity;
            if (aiNewSize > capacity)
            {
                bool allocated;
                if (capacity == 0)
                    allocated = BSTArrayHeapAllocator_Allocate(array, aiNewSize, capacity + 0x18);
                else
                    allocated = BSTArrayHeapAllocator_Reallocate(array, aiNewSize, current, 0, 0, 0x18);
                result = allocated;
                if (!allocated)
                    goto done;

                current = array->size;
                BSTArray_CombatMember_BSTArrayHeapAllocator_ConstructDefaultItems(array, current, aiNewSize - current);
            }
            else
            {
                if (aiNewSize < current)
                    BSTArray_CombatMember_BSTArrayHeapAllocator_DestructItems(array, aiNewSize, current - aiNewSize);
                else
                    BSTArray_CombatMember_BSTArrayHeapAllocator_ConstructDefaultItems(array, current, aiNewSize - current);
            }
        }
    }

    array->size = aiNewSize;
done:
    return result;
}
}   // namespace ns_BSTArray_CombatMember_BSTArrayHeapAllocator_SetSize

// @f4 0x14103ce70
namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_SetSize {
struct CombatSearchLocation;  // CombatSearchLocation
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_ConstructDefaultItems_CombatSearchLocation(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool CombatSearchLocationArray::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 48  /* sizeof(CombatSearchLocation) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 48  /* sizeof(CombatSearchLocation) */);
        }
        if (result) {
            BSTArray_ConstructDefaultItems_CombatSearchLocation(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_ConstructDefaultItems_CombatSearchLocation(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatSearchLocation_BSTArrayHeapAllocator_SetSize

// @f4 0x14103cf10
namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_SetSize {
// An array of 0xD0-byte elements: the heap block followed by the element count.
struct UnkD0Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
void BSTArray_CombatTarget_BSTArrayHeapAllocator_ConstructDefaultItems(UnkD0Array* array, uint32_t index, uint32_t count);

// Sets the element count, growing the block and initializing the new elements when needed.
bool BSTArray_CombatTarget_BSTArrayHeapAllocator_SetSize(UnkD0Array* array, uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (newSize == array->base.size) {
        result = true;
    } else if (newSize > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(&array->allocator, newSize, 0xD0);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(&array->allocator, newSize, array->base.size, 0, 0, 0xD0);
        }
        if (result) {
            BSTArray_CombatTarget_BSTArrayHeapAllocator_ConstructDefaultItems(array, array->base.size, newSize - array->base.size);
        }
    } else if (newSize >= array->base.size) {
        BSTArray_CombatTarget_BSTArrayHeapAllocator_ConstructDefaultItems(array, array->base.size, newSize - array->base.size);
    }
    if (result) {
        array->base.size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatTarget_BSTArrayHeapAllocator_SetSize

// @f4 0x14103cff0
namespace ns_BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_Swap {
struct Record {
    uint8_t unknown000[0x20];
};

struct RecordArray {
    uint8_t unknown000[8];
    Record* elements;
};

void BSTArrayInternal_SwapElements(Record* first, Record* second, Record* result, uint64_t size);

void BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_Swap(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record result;
    BSTArrayInternal_SwapElements(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record));
}
}   // namespace ns_BSTArray_BSTTuple_float_BGSWorldLocation_BSScrapArrayAllocator_Swap

// @f4 0x14103d030
namespace ns_BSTArrayInternal_SwapItems_BSTTuple_float_BGSWorldLocation_32_Swap {
struct Record
{
    uint8_t unknown000[0x20];
};

void BSTArrayInternal_SwapElements(void* object, void* source, Record* record, uint32_t size);

void BSTArrayInternal_SwapItems_BSTTuple_float_BGSWorldLocation_32_Swap(void* object, void* source)
{
    Record record;
    BSTArrayInternal_SwapElements(object, source, &record, sizeof(record));
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSTTuple_float_BGSWorldLocation_32_Swap

// @f4 0x14103d050
namespace ns_CombatStrengthActorData_UpdateCombatStrength {
template <class T>
class BSScrapArray {
public:
    void* m_allocator;
    T* m_data;
    unsigned int m_pad10;
    unsigned int m_allocSize;
    unsigned int m_size;
    unsigned int m_pad1c;

    const T* begin() const { const T* p = 0; if (m_size) p = m_data; return p; }
    const T* end() const { const T* p = 0; if (m_size) p = m_data + m_size; return p; }
};

class Actor {
public:
    float GetDamagePerSecond(Actor* apTarget);
};

class CombatActor {
public:
    int m_pad0;
    float m_fDPS;
    float m_fStrength;
    unsigned int m_flags;

    void SetFlag(unsigned int flag, bool set) {
        if (set) m_flags |= flag;
        else m_flags &= ~flag;
    }
};

struct CombatStrengthActorData {
    CombatActor* pCombatActor;
    Actor* pActor;
    float fHealth;

    bool UpdateCombatStrength(const BSScrapArray<CombatStrengthActorData>& arTargetArray, float afTotalHealth, bool abQueueUpdate) const;
};

// src: PC_PDB_2019 0x14103d050
bool CombatStrengthActorData::UpdateCombatStrength(const BSScrapArray<CombatStrengthActorData>& arTargetArray, float afTotalHealth, bool abQueueUpdate) const
{
    pCombatActor->SetFlag(1, abQueueUpdate && !(pCombatActor->m_fDPS < 0.0f));

    if ((pCombatActor->m_flags & 1) == 0) {
        pCombatActor->m_fDPS = 0.0f;
        const CombatStrengthActorData* it = arTargetArray.begin();
        const CombatStrengthActorData* end = arTargetArray.end();
        for (; it != end; ++it) {
            float fDamage = pActor->GetDamagePerSecond(it->pActor) * it->fHealth;
            pCombatActor->m_fDPS += fDamage;
        }
        pCombatActor->m_fDPS /= afTotalHealth;
        pCombatActor->m_fStrength = pCombatActor->m_fDPS * fHealth;
    }

    return (pCombatActor->m_flags & 1) != 0;
}
}   // namespace ns_CombatStrengthActorData_UpdateCombatStrength

// @f4 0x14103d260
namespace ns_BSTObjectArena_begin_BSTTuple3 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary600(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x600) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x600);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace ns_BSTObjectArena_begin_BSTTuple3

// @f4 0x14103d2d0
namespace ns_BSTObjectArena_begin_CombatMember {
// Returns a pair of pointers taken from the object's cursor fields.
struct CursorPair {
    void* first;
    void* second;

    CursorPair() {}
    CursorPair(void* firstValue, void* secondValue) : first(firstValue), second(secondValue) {}
};

struct CursorRange {
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;

    CursorPair BSTObjectArena_begin_Actor();
};

inline CursorPair CursorBeginPair(CursorRange* range) {
    void* cursor = range->field_28;
    if (range->field_18 != nullptr) {
        void* limit = static_cast<char*>(range->field_18) + 0x200;
        if (cursor >= limit) {
            void* link = *static_cast<void**>(limit);
            if (link != nullptr) {
                cursor = link;
            }
        }
    }
    return CursorPair(cursor, nullptr);
}

inline CursorPair CursorLinkPair(CursorRange* range) {
    void* first = range->field_08 != nullptr ? range->field_30 : nullptr;
    return CursorPair(first, range->field_08);
}

CursorPair CursorRange::BSTObjectArena_begin_Actor() {
    return field_30 == field_28 ? CursorBeginPair(this) : CursorLinkPair(this);
}
}   // namespace ns_BSTObjectArena_begin_CombatMember

// @f4 0x142ab8d00
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatGroup {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatGroup();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatGroup() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatGroup);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatGroup

// @f4 0x142ab8d30
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatGroup {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatGroup()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatGroup

// @f4 0x142ab8d40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatGroup {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatGroup();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatGroup()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatGroup);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatGroup

// @f4 0x142ab8d50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup

// @f4 0x142ab8d60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup

// @f4 0x142ab8d70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup

// @f4 0x142ab8d80
namespace ns_init_CombatEventT_CombatActorKilledEvent_uiEventID_CombatGroup {
extern uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern uint32_t CombatEventT_CombatActorKilledEvent_uiEventID;

void init_CombatEventT_CombatActorKilledEvent_uiEventID_CombatGroup() {
    const uint32_t nextId = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatActorKilledEvent_uiEventID = nextId;
    CombatEvent_GenerateEventID_uiEventTypeCounter = nextId + 1;
}
}   // namespace ns_init_CombatEventT_CombatActorKilledEvent_uiEventID_CombatGroup

// @f4 0x142ab8da0
namespace ns_init_CombatEventT_CombatGroupMergedEvent_uiEventID {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatGroupMergedEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatGroupMergedEvent_uiEventID()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatGroupMergedEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatGroupMergedEvent_uiEventID

// @f4 0x142ab8dc0
namespace ns_init_CombatGroupMemberKilledSetKey {
extern char str_CombatGroupMemberKilledSet;

struct KeyObject {
    void* vtable;
};

extern KeyObject CombatGroupMemberKilledSetKey;
extern char CombatBlackboardKey_vftable_Actor;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatGroupMemberKilledSetKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatGroupMemberKilledSetKey() {
    CombatBlackboardMemberBase_ctor(&CombatGroupMemberKilledSetKey, &str_CombatGroupMemberKilledSet);
    CombatGroupMemberKilledSetKey.vtable = &CombatBlackboardKey_vftable_Actor;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatGroupMemberKilledSetKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatGroupMemberKilledSetKey);
}
}   // namespace ns_init_CombatGroupMemberKilledSetKey

// @f4 0x142ab8e40
namespace ns_init_DEG_15_CombatGroup {
extern float DEG_1_CombatGroup;
extern float DEG_15_CombatGroup;

// Derives one global setting from another at startup.
void init_DEG_15_CombatGroup()
{
    DEG_15_CombatGroup = DEG_1_CombatGroup * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatGroup

// @f4 0x142ab8e60
namespace ns_init_DEG_180_CombatGroup {
extern float DEG_1_CombatGroup;
extern float DEG_180_CombatGroup;

// Derives one global setting from another at startup.
void init_DEG_180_CombatGroup()
{
    DEG_180_CombatGroup = DEG_1_CombatGroup * 180.0f;
}
}   // namespace ns_init_DEG_180_CombatGroup

// @f4 0x142ab8e80
namespace ns_init_DEG_1_CombatGroup {
extern float DEG_TO_RAD_CombatGroup;
extern float DEG_1_CombatGroup;

void init_DEG_1_CombatGroup()
{
    DEG_1_CombatGroup = DEG_TO_RAD_CombatGroup;
}
}   // namespace ns_init_DEG_1_CombatGroup

// @f4 0x142ab8ea0
namespace ns_init_DEG_360_CombatGroup {
extern float DEG_1_CombatGroup;
extern float DEG_360_CombatGroup;

// Derives one global setting from another at startup.
void init_DEG_360_CombatGroup()
{
    DEG_360_CombatGroup = DEG_1_CombatGroup * 360.0f;
}
}   // namespace ns_init_DEG_360_CombatGroup

// @f4 0x142ab8ec0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatGroup {
extern unsigned char EmptyIdentifierSC_CombatGroup[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatGroup()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatGroup, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatGroup

// @f4 0x142ab8ed0
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatGroup {
extern float fHk2BSScaleSC_CombatGroup;
extern float fBS2HkScaleSC_CombatGroup;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatGroup()
{
    fBS2HkScaleSC_CombatGroup = 1.0f / fHk2BSScaleSC_CombatGroup;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatGroup

// @f4 0x142ab8ef0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatGroup {
extern float DEG_15_CombatGroup;
extern float fMaxAngleToConsiderForwardC_CombatGroup;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatGroup()
{
    fMaxAngleToConsiderForwardC_CombatGroup = DEG_15_CombatGroup;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatGroup

// @f4 0x142ab8f10
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatGroup {
extern float DEG_15_CombatGroup;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatGroup;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatGroup()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatGroup = DEG_15_CombatGroup;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatGroup

// @f4 0x142ab8f30
namespace ns_init_Movement_Constants_fSmallAngleS_CombatGroup {
extern float DEG_1_CombatGroup;
extern float fSmallAngleS_CombatGroup;

void init_Movement_Constants_fSmallAngleS_CombatGroup()
{
    fSmallAngleS_CombatGroup = DEG_1_CombatGroup;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatGroup

// @f4 0x142ab8f50
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatGroup {
extern float DEG_1_CombatGroup;
extern float fSmallAngleSpeedS_CombatGroup;

void init_Movement_Constants_fSmallAngleSpeedS_CombatGroup()
{
    fSmallAngleSpeedS_CombatGroup = DEG_1_CombatGroup;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatGroup

// @f4 0x142ab8f70
namespace ns_init_registerCombatCluster {
struct CombatClusterRegistration;

extern CombatClusterRegistration registerCombatCluster;
void atexit_registerCombatCluster();

void AutoRegisterCombatObject_CombatCluster_ctor(CombatClusterRegistration* registration);
int atexit_atonexit(void (*cleanup)());

void init_registerCombatCluster()
{
    AutoRegisterCombatObject_CombatCluster_ctor(&registerCombatCluster);
    atexit_atonexit(&atexit_registerCombatCluster);
}
}   // namespace ns_init_registerCombatCluster

// @f4 0x142ab8f90
namespace ns_init_usCombatClusterShapeIDConst {
extern unsigned short usCombatClusterShapeIDConst;
unsigned short CombatObjectBase_GenerateClassType(const char*);

void init_usCombatClusterShapeIDConst()
{
    usCombatClusterShapeIDConst = CombatObjectBase_GenerateClassType("Combat Cluster Shape");
}
}   // namespace ns_init_usCombatClusterShapeIDConst

// @f4 0x142ab8fb0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatGroup {
extern float fBS2HkScaleSC_CombatGroup;
extern float vBS2HkScaleSC_CombatGroup;
extern float vBS2HkScaleSC_m128_f32_1_CombatGroup;
extern float vBS2HkScaleSC_m128_f32_2_CombatGroup;

void init_bhkConvert_vBS2HkScaleSC_CombatGroup()
{
	vBS2HkScaleSC_CombatGroup = fBS2HkScaleSC_CombatGroup;
	vBS2HkScaleSC_m128_f32_1_CombatGroup = fBS2HkScaleSC_CombatGroup;
	vBS2HkScaleSC_m128_f32_2_CombatGroup = fBS2HkScaleSC_CombatGroup;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatGroup

// @f4 0x142ab8fe0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatGroup {
extern float fHk2BSScaleSC_CombatGroup;
extern float vHk2BSScaleSC_CombatGroup;
extern float vHk2BSScaleSC_m128_f32_1_CombatGroup;
extern float vHk2BSScaleSC_m128_f32_2_CombatGroup;

void init_bhkConvert_vHk2BSScaleSC_CombatGroup()
{
	vHk2BSScaleSC_CombatGroup = fHk2BSScaleSC_CombatGroup;
	vHk2BSScaleSC_m128_f32_1_CombatGroup = fHk2BSScaleSC_CombatGroup;
	vHk2BSScaleSC_m128_f32_2_CombatGroup = fHk2BSScaleSC_CombatGroup;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatGroup

// @f4 0x142bea450
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatGroup {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatGroup

// @f4 0x142bea4b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatGroup {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatGroup()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatGroup

// @f4 0x142bea4c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatGroup

// @f4 0x142bea4d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatGroup

// @f4 0x142bea4e0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatGroup

// @f4 0x142bea4f0
namespace ns_atexit_CombatGroupMemberKilledSetKey {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatGroupMemberKilledSetKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatGroupMemberKilledSetKey() { CombatBlackboardMemberBase_dtor(&CombatGroupMemberKilledSetKey); }
}   // namespace ns_atexit_CombatGroupMemberKilledSetKey

// @f4 0x142bea500
namespace ns_atexit_registerCombatCluster {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_CombatObjectBase_vftable;
extern void* registerCombatCluster;

void atexit_registerCombatCluster()
{
    registerCombatCluster = &IBSTCreator_CombatObjectBase_vftable;
}
}   // namespace ns_atexit_registerCombatCluster
