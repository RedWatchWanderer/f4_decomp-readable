// Functions of bsscript/BSScriptObjectBindPolicy in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stddef.h>
#include <new>
#include <stdlib.h>

// @f4 0x1426ea270
namespace ns_BSTScatterTableKernel_ConstructEntry_MergedBoundScript {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);
struct InterlockedWord4At0 {
    volatile long value;
};

void BSTScatterTableKernel_ConstructEntry_MergedBoundScript(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        BSFixedString_ctor_2(arg1, arg3);
        const uint64_t value371 = *reinterpret_cast<const uint64_t*>(arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value371;
        const uint64_t value441 = *reinterpret_cast<const uint64_t*>(arg4);
        if (!(value441 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value441)->value);
        }
        const uint64_t value551 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = value551;
        const uint64_t value631 = *reinterpret_cast<const uint64_t*>(arg4 + 0x8);
        if (!(value631 == 0)) {
            _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value631)->value);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg2;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_MergedBoundScript

// @f4 0x1426ea2d0
namespace ns_BSTScatterTableKernel_ConstructEntry_SimpleValue {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);
extern "C" void BSScript_BoundScript_SimpleValue_ctor_BSScriptBoundScript(void* self, void* arg);

extern "C" void BSTScatterTableKernel_ConstructEntry_SimpleValue(void* self, void* a2, void* a3, void* a4)
{
    if (self == nullptr)
        return;
    BSFixedString_ctor_2(self, a3);
    BSScript_BoundScript_SimpleValue_ctor_BSScriptBoundScript(reinterpret_cast<uint8_t*>(self) + 8, a4);
    *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20) = a2;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_SimpleValue

// @f4 0x1426ea320
namespace ns_BSTScatterTableKernel_ConstructEntry_BSTSmallSharedArray_BoundScript {
struct RefCounted
{
    long refCount;
};

struct Source
{
    uint32_t kind;
    uint32_t unk04;
    RefCounted* ptr;
};

struct Dest
{
    uint64_t unk00;
    uint32_t kind;
    uint32_t unk0c;
    RefCounted* ptr;
    void* extra;
};

void BSTScatterTableKernel_ConstructEntry_BSTSmallSharedArray_BoundScript(Dest* dest, void* arg, uint64_t* srcA, Source* srcB)
{
    if (!dest)
        return;

    dest->unk00 = *srcA;
    dest->kind = srcB->kind;

    if (dest->kind == 1)
    {
        RefCounted** slot = &dest->ptr;
        if (slot != 0)
        {
            *slot = srcB->ptr;
            if (srcB->ptr != 0)
                _InterlockedIncrement(&srcB->ptr->refCount);
        }
    }
    else
    {
        dest->ptr = srcB->ptr;
    }

    dest->extra = arg;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSTSmallSharedArray_BoundScript

// @f4 0x1426ea370
namespace ns_BSTScatterTableScrapAllocator_Deallocate_BSTSmartPointer {
void ScrapHeap_Deallocate(void*);

void BSTScatterTableScrapAllocator_Deallocate_BSTSmartPointer(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
}   // namespace ns_BSTScatterTableScrapAllocator_Deallocate_BSTSmartPointer

// @f4 0x1426ea380
namespace ns_BSTScatterTableScrapAllocator_Deallocate_MergedBoundScript {
void ScrapHeap_Deallocate(void*);

void BSTScatterTableScrapAllocator_Deallocate_MergedBoundScript(void* apArg1)
{
    ScrapHeap_Deallocate(*(void**)apArg1);
}
}   // namespace ns_BSTScatterTableScrapAllocator_Deallocate_MergedBoundScript

// @f4 0x1426ea390
namespace ns_BSTScatterTableKernel_DestructEntry_BSScript_BoundScript {
void BSTScatterTableDefaultKVStorage_dtor_BSScript_BoundScript(void*);

class TESObjectREFR {
public:
    void ClearExtraDataList();
};

void TESObjectREFR::ClearExtraDataList()
{
    *reinterpret_cast<void**>(reinterpret_cast<char*>(this) + 0x10) = nullptr;
    BSTScatterTableDefaultKVStorage_dtor_BSScript_BoundScript(this);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSScript_BoundScript

// @f4 0x1426ea3a0
namespace ns_BSTScatterTableKernel_DestructEntry_MergedBoundScript {
extern "C" {
    void BSScript_MergedBoundScript_dtor(void* param);
    void BSFixedString_dtor(void* self);
}

struct BSFixedStringTarget {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint64_t unk_field_10;
    uint64_t unk_field_18;
};

void BSTScatterTableKernel_DestructEntry_MergedBoundScript(BSFixedStringTarget* self) {
    self->unk_field_18 = 0;

    void* arg_rcx = static_cast<void*>(reinterpret_cast<uint8_t*>(self) + 0x8);
    BSScript_MergedBoundScript_dtor(arg_rcx);

    BSFixedString_dtor(self);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_MergedBoundScript

// @f4 0x1426ea450
namespace ns_BSTScatterTableKernel_GetAt_BSScriptObjectBindPolicy_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptObjectBindPolicy_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptObjectBindPolicy_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptObjectBindPolicy_2

// @f4 0x1426ea500
namespace ns_BSTScatterTableBase_GetAtImpl_BSScript_BoundScript_BSTScatterTableScrapAllocator {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BSScript_BoundScript_BSTScatterTableScrapAllocator(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScript_BoundScript_BSTScatterTableScrapAllocator

// @f4 0x1426ea5a0
namespace ns_BSTScatterTableBase_GetAtImpl_BSTSmallSharedArray_BoundScript {
extern "C" void BSCRC32_GenerateCRC_uint64(void* out, void* data, uint32_t len);
extern "C" void BSTSmallSharedArray_operator_assign_BSTSmartPointer(void* self, void* value);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08[0x8];
    void* unk10;
    uint8_t unk18[0x8];
    void* unk20;
};

struct Node {
    void* key;
    uint8_t unk08[0x10];
    Node* next;
};

extern "C" bool BSTScatterTableBase_GetAtImpl_BSTSmallSharedArray_BoundScript(Cls* self, void** keyPtr, void* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    Node* found = nullptr;
    void* table = self->unk20;
    if (table != nullptr) {
        uint32_t mask = self->unk04 - 1;
        Node* node = reinterpret_cast<Node*>(
            reinterpret_cast<uint8_t*>(table) + (static_cast<uint64_t>(mask & hash) << 5));
        if (node != nullptr && node->next != nullptr) {
            void* key = *keyPtr;
            do {
                if (node->key == key) {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr) {
                    break;
                }
            } while (node != self->unk10);
        }
    }
    bool result = found != nullptr;
    if (result) {
        BSTSmallSharedArray_operator_assign_BSTSmartPointer(out, reinterpret_cast<uint8_t*>(found) + 8);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTSmallSharedArray_BoundScript

// @f4 0x1426ea640
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScript_BoundScript_BSTScatterTableScrapAllocator {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::BoundScript,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSScript_BoundScriptBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScript_BoundScript_BSTScatterTableScrapAllocator

// @f4 0x1426ea6a0
namespace ns_BSTScatterTableKernel_GetNewEntry_MergedBoundScript {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_MergedBoundScript(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_MergedBoundScript

// @f4 0x1426ea6f0
namespace ns_BSTScatterTableKernel_GetNewEntry_SimpleValue {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_SimpleValue(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_SimpleValue(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_SimpleValue

// @f4 0x1426ea750
namespace ns_BSTScatterTableKernel_GetNewEntry_BSTSmallSharedArray_BoundScript {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSTSmallSharedArray_BoundScript(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSTSmallSharedArray_BoundScript

// @f4 0x1426ea7a0
namespace ns_BSTScatterTableKernel_GetOccupied_MergedBoundScript {
// BSTScatterTableKernel_GetOccupied_MergedBoundScript: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_MergedBoundScript(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_MergedBoundScript

// @f4 0x1426ea7c0
namespace ns_BSTScatterTableKernel_GetOccupied_BSTSmallSharedArray_BoundScript {
// BSTScatterTableKernel_GetOccupied_BSTSmallSharedArray_BoundScript: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_BSTSmallSharedArray_BoundScript(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSTSmallSharedArray_BoundScript

// @f4 0x1426ea7e0
namespace ns_BSTSmartPointer_GetPtr_BSScript {
struct Holder
{
    void* value;
};

void* BSTSmartPointer_GetPtr_BSScript(const Holder* holder)
{
    return holder->value;
}
}   // namespace ns_BSTSmartPointer_GetPtr_BSScript

// @f4 0x1426ea7f0
namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptObjectBindPolicy {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSScriptObjectBindPolicy(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptObjectBindPolicy

// @f4 0x1426ea810
namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptObjectBindPolicy_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSScriptObjectBindPolicy_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptObjectBindPolicy_2

// @f4 0x1426ea830
namespace ns_BSTScatterTableKernel_HashToEntry_MergedBoundScript {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_MergedBoundScript(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_MergedBoundScript

// @f4 0x1426ea850
namespace ns_BSTScatterTableKernel_HashToEntry_SimpleValue {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_SimpleValue(void* a1, uint64_t a2, uint32_t a3)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(a1) + 4);
    uint64_t masked = static_cast<uint64_t>(val - 1) & a3;
    uint64_t offset = masked + (masked * 4);
    return a2 + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_SimpleValue

// @f4 0x1426ea870
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy

// @f4 0x1426ea890
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy_2 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy_2(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy_2

// @f4 0x1426ea8b0
namespace ns_BSTScatterTableKernel_HashToIndex_BoundScript_BSTSmartPointerIntrusiveRefCount {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BoundScript_BSTSmartPointerIntrusiveRefCount(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BoundScript_BSTSmartPointerIntrusiveRefCount

// @f4 0x1426ea8c0
namespace ns_BSTScatterTableKernel_HashToIndex_MergedBoundScript {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_MergedBoundScript(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_MergedBoundScript

// @f4 0x1426ea8d0
namespace ns_BSTScatterTableKernel_HashToIndex_SimpleValue {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_SimpleValue(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_SimpleValue

// @f4 0x1426ea8e0
namespace ns_BSTScatterTableKernel_HashToIndex_BSTSmallSharedArray {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSTSmallSharedArray(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSTSmallSharedArray

// @f4 0x1426ea8f0
namespace ns_BSTArray_InitialReserve_BSScript_BoundScript {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_BSScript_BoundScript(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_BSScript_BoundScript(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_BSScript_BoundScript

// @f4 0x1426ea930
namespace ns_BSTArray_InitialSetup_BSScript {
struct AttenIndexArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct AttenIndexPair
{
    uint32_t uiIndex;
    float fVolume;
};

struct ScrapFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

extern "C" {
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, ScrapFunctor* functor, uint32_t count, uint32_t elemSize);
}

// BSTArray<AttenIndexPair,BSScrapArrayAllocator>::InitialSetup  // src: PDB 1.10.155
bool AttenIndexArrayInitialSetup(AttenIndexArray* this_, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    this_->base.size = 0;
    uint32_t initial = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        aiInitialSize = aiReserveSize;

    ScrapFunctor functor;
    functor.allocator = &this_->allocator;
    functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

    bool result = BSTArrayBase_InitialReserve(&this_->base, &functor, aiInitialSize, sizeof(AttenIndexPair));
    if (result && initial != 0)
    {
        uint64_t* pBuffer = (uint64_t*)this_->allocator.data;
        for (uint64_t i = initial; i != 0; --i)
        {
            if (pBuffer != nullptr)
                *pBuffer = 0;
            ++pBuffer;
        }
        this_->base.size = initial;
    }
    return result;
}
}   // namespace ns_BSTArray_InitialSetup_BSScript

// @f4 0x1426eaa30
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSScript_BoundScript_BSTScatterTableScrapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSScript_BoundScript_BSTScatterTableScrapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSScript_BoundScript_BSTScatterTableScrapAllocator

// @f4 0x1426eaa40
namespace ns_BSTScatterTableKernel_NoOpFunctor_MergedBoundScript {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_MergedBoundScript()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_MergedBoundScript

// @f4 0x1426eaa50
namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_PageEnd {
void* BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_PageEnd

// @f4 0x1426eaa60
namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_PageEndT {
void* BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_PageEndT

// @f4 0x1426eaa70
namespace ns_BSScript_ScriptIsDeletedFunctor_QDeleted {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int BSScript_ScriptIsDeletedFunctor_QDeleted(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSScript_ScriptIsDeletedFunctor_QDeleted

// @f4 0x1426eaa80
namespace ns_BSScript_BoundScript_QDiffType {
struct Object {
    char pad00[0x10];
    int32_t mode : 3;  // 10
};

// Returns the signed 3-bit field at +0x10.
int32_t BSScript_BoundScript_QDiffType(Object* object)
{
    return object->mode;
}
}   // namespace ns_BSScript_BoundScript_QDiffType

// @f4 0x1426eaa90
namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_QEmpty {
class NiAVObject {
public:
    bool BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_QEmpty()
{
    return flags == 0;
}
}   // namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_QEmpty

// @f4 0x1426eaaa0
namespace ns_BSScript_ObjBindPolicyInternal_FindBoundObjectOnChildFunctor_QFound {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int BSScript_ObjBindPolicyInternal_FindBoundObjectOnChildFunctor_QFound(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSScript_ObjBindPolicyInternal_FindBoundObjectOnChildFunctor_QFound

// @f4 0x1426eaab0
namespace ns_BSScript_ObjBindPolicyInternal_FindBoundObjectOnParentFunctor_QFound {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int BSScript_ObjBindPolicyInternal_FindBoundObjectOnParentFunctor_QFound(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_BSScript_ObjBindPolicyInternal_FindBoundObjectOnParentFunctor_QFound

// @f4 0x1426eaac0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BSFixedString_BoundScript {
// Returns the object it is handed unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_BSFixedString_BoundScript(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BSFixedString_BoundScript

// @f4 0x1426eaad0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_MergedBoundScript {
// Returns the object it is handed unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_MergedBoundScript(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_MergedBoundScript

// @f4 0x1426eaae0
namespace ns_BSTScatterTableEntry_QKey_BSScript_BoundScript {
// Returns the object it is handed unchanged.
void* BSTScatterTableEntry_QKey_BSScript_BoundScript(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSScript_BoundScript

// @f4 0x1426eaaf0
namespace ns_BSTScatterTableEntry_QKey_MergedBoundScript {
// Returns the object it is handed unchanged.
void* BSTScatterTableEntry_QKey_MergedBoundScript(void* object)
{
    return object;
}
}   // namespace ns_BSTScatterTableEntry_QKey_MergedBoundScript

// @f4 0x1426eab00
namespace ns_BSTSmallSharedArray_QPtr_BSScriptObjectBindPolicy {
void* BSTSmallSharedArray_QPtr_BSScriptObjectBindPolicy(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}
}   // namespace ns_BSTSmallSharedArray_QPtr_BSScriptObjectBindPolicy

// @f4 0x1426eab10
namespace ns_BSTSmallSharedArray_QPtr_BSScriptObjectBindPolicy_2 {
void* BSTSmallSharedArray_QPtr_BSScriptObjectBindPolicy_2(void* rcx)
{
    if (*(uint32_t*)rcx > 1) {
        return *(void**)((uintptr_t)rcx + 8);
    } else {
        return (void*)((uintptr_t)rcx + 8);
    }
}
}   // namespace ns_BSTSmallSharedArray_QPtr_BSScriptObjectBindPolicy_2

// @f4 0x1426eab20
namespace ns_BSTHashMapBase_QSize_BoundScript_BSTDefaultScrapScatterTable {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_BoundScript_BSTDefaultScrapScatterTable(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace ns_BSTHashMapBase_QSize_BoundScript_BSTDefaultScrapScatterTable

// @f4 0x1426eab30
namespace ns_BSTHashMapBase_QSize_MergedBoundScript {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_MergedBoundScript(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace ns_BSTHashMapBase_QSize_MergedBoundScript

// @f4 0x1426eab40
namespace ns_BSTHashMapBase_QSize_SimpleValue {
// Answers the span between the two boundary fields (+0x0C raised, +0x10 lowered).
int BSTHashMapBase_QSize_SimpleValue(const int* bounds)
{
    return bounds[3] - bounds[4];
}
}   // namespace ns_BSTHashMapBase_QSize_SimpleValue

// @f4 0x1426eab50
namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_QSize {
// An object with a dword field at 0x38.
struct DwordOwner
{
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    uint32_t unk38;   // 0x38
};

// Reads the dword at 0x38.
uint32_t BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_QSize(DwordOwner* owner)
{
    return owner->unk38;
}
}   // namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_QSize

// @f4 0x1426eab60
namespace ns_BSTSmallSharedArray_QSize {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    int value;
};

// Returns the object's value field.
int BSTSmallSharedArray_QSize(Owner* self) { return self->value; }
}   // namespace ns_BSTSmallSharedArray_QSize

// @f4 0x1426eab70
namespace ns_BSScript_ObjBindPolicyInternal_CalculateAttachmentSizeFunctor_QSize {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    int value;
};

// Returns the object's value field.
int BSScript_ObjBindPolicyInternal_CalculateAttachmentSizeFunctor_QSize(Owner* self) { return self->value; }
}   // namespace ns_BSScript_ObjBindPolicyInternal_CalculateAttachmentSizeFunctor_QSize

// @f4 0x1426eab80
namespace ns_BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_QSize {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    int value;
};

// Returns the object's value field.
int BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_QSize(Owner* self) { return self->value; }
}   // namespace ns_BSScript_ObjBindPolicyInternal_CalculatePropertySizeFunctor_QSize

// @f4 0x1426eab90
namespace ns_BSTScatterTableBase_QSizeImpl_BoundScript_BSTScatterTableScrapAllocator {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BoundScript_BSTScatterTableScrapAllocator

// @f4 0x1426eaba0
namespace ns_BSTScatterTableBase_QSizeImpl_MergedBoundScript {
struct Object
{
    uint32_t BSTScatterTableBase_QSizeImpl_MergedBoundScript() const;

    uint8_t unk00[0x4];
    uint32_t total; // 0x04
    uint32_t used; // 0x08
};

// The difference of the two counts.
uint32_t Object::BSTScatterTableBase_QSizeImpl_MergedBoundScript() const
{
    return total - used;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_MergedBoundScript

// @f4 0x1426eabb0
namespace ns_BSTScatterTableBase_QSizeImpl_SimpleValue {
// src: REASONED combines the two unsigned fields with the observed arithmetic operation.
uint32_t SubtractDwordFieldsAt4And8(const uint32_t* fields) {
    return fields[1] - fields[2];
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_SimpleValue

// @f4 0x1426eabc0
namespace ns_BSScript_ObjBindPolicyInternal_WritePropertyFunctor_QSuccess {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

unsigned int BSScript_ObjBindPolicyInternal_WritePropertyFunctor_QSuccess(UnkObject* self) {
    return self->unk10;
}
}   // namespace ns_BSScript_ObjBindPolicyInternal_WritePropertyFunctor_QSuccess

// @f4 0x1426eabd0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSScript_BoundScript {
extern char BSTScatterTableKernel_deadbeef_BSScript_BoundScript_BSTScatterTableScrapAllocator;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSScript_BoundScript() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSScript_BoundScript() const
{
    return &BSTScatterTableKernel_deadbeef_BSScript_BoundScript_BSTScatterTableScrapAllocator;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSScript_BoundScript

// @f4 0x1426eabe0
namespace ns_BSTScatterTableKernel_QTerminatorAddr_MergedBoundScript {
extern char BSTScatterTableKernel_deadbeef_MergedBoundScript;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_MergedBoundScript() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_MergedBoundScript() const
{
    return &BSTScatterTableKernel_deadbeef_MergedBoundScript;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_MergedBoundScript

// @f4 0x1426eabf0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSScript_BoundScript {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BSScript_BoundScript(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BSScript_BoundScript

// @f4 0x1426eac00
namespace ns_BSTScatterTableDefaultKVStorage_QValue_MergedBoundScript {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_MergedBoundScript(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_MergedBoundScript

// @f4 0x1426eac10
namespace ns_BSTScatterTableEntry_QValue_BSScript_BoundScript {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BSScript_BoundScript(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSScript_BoundScript

// @f4 0x1426eac20
namespace ns_BSTScatterTableEntry_QValue_MergedBoundScript {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_MergedBoundScript(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_MergedBoundScript

// @f4 0x1426eac30
namespace ns_BSTScatterTableBase_Rehash_BSScript_BoundScript_BSTScatterTableScrapAllocator {
// Doubles the entry array of a scatter table (8 entries the first time) and inserts the used entries of the old
// array again; its arrays come from a scrap heap.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

class ScrapHeap  // src: CommonLibF4 (RE/Bethesda/MemoryManager.h); a private stand-in
{
public:
    void* ScrapHeap_Allocate(uint64_t size, uint32_t alignment);  // ScrapHeap::Allocate (src: CommonLibF4 id 1085394)
    void ScrapHeap_Deallocate(void* block);                          // ScrapHeap::Deallocate (src: CommonLibF4 id 923307)
};

// A BSTScatterTable on a scrap heap (field names after CommonLibF4); a private stand-in until include/ has it.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    void BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_2(Entry* table, uint32_t hash, const Entry& item);  // inserts a key and value
    void BSTScatterTableBase_Rehash_BSScript_BoundScript_BSTScatterTableScrapAllocator();

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    ScrapHeap* allocator;
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_Rehash_BSScript_BoundScript_BSTScatterTableScrapAllocator()
{
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    Entry* newEntries = static_cast<Entry*>(allocator->ScrapHeap_Allocate(newCapacity * sizeof(Entry), 16));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        Entry* entry = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count)
        {
            entry->next = 0;
            ++entry;
        }
    }

    if (oldEntries)
    {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count--)
        {
            if (entry->next)
                BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_2(entries, HashKey(entry->key), *entry);
            ++entry;
        }
        allocator->ScrapHeap_Deallocate(oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScript_BoundScript_BSTScatterTableScrapAllocator

// @f4 0x1426ead00
namespace ns_BSTScatterTableBase_Rehash_MergedBoundScript {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value[2];
    HashEntry* next;
};

void* ScrapHeap_Allocate(void* allocator, unsigned long long size, unsigned int alignment);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned long long key, unsigned int seed);

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned long long pad10;
    void* allocator;
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_3(HashEntry* table, unsigned int hash, HashEntry* entry);
    void BSTScatterTableBase_Rehash_MergedBoundScript();
};

void HashTable::BSTScatterTableBase_Rehash_MergedBoundScript()
{
    unsigned int oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = (HashEntry*)ScrapHeap_Allocate(allocator, (unsigned long long)newCapacity * sizeof(HashEntry), 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries) {
        for (unsigned int i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (oldEntries) {
        HashEntry* entry = oldEntries;
        while (oldCapacity) {
            --oldCapacity;
            if (entry->next) {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_3(entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_MergedBoundScript

// @f4 0x1426eadd0
namespace ns_BSTScatterTableBase_Rehash_SimpleValue {
struct Entry {
    uint64_t key;
    uint8_t pad_key[24];
    Entry* next;
};

extern "C" Entry* ScrapHeap_Allocate(void* alloc, size_t size, size_t align);
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern "C" void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_4(void* table, Entry* entries, uint32_t hash, Entry* src);
extern "C" void ScrapHeap_Deallocate(void* alloc, void* ptr);

struct ScatterTable {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    void* sentinel;
    void* alloc;
    Entry* entries;
    void Rehash();
};

static inline Entry* AllocEntries(void* alloc, uint32_t n) {
    return ScrapHeap_Allocate(alloc, sizeof(Entry) * n, 0x10);
}

// Doubles scatter table capacity, clears buckets, and re-inserts active entries.
// src: reasoned name
void ScatterTable::Rehash()
{
    uint32_t oldCap = capacity;
    Entry* oldEntries = entries;
    uint32_t newCap = oldCap ? oldCap * 2 : 8;
    Entry* newEntries = AllocEntries(alloc, newCap);
    capacity = newCap;
    freeCount = newCap;
    entries = newEntries;
    lastFree = newCap;
    if (newEntries != NULL && newCap != 0) {
        Entry* p = newEntries;
        uint32_t n = newCap;
        do {
            p->next = NULL;
            ++p;
            --n;
        } while (n != 0);
    }
    if (oldEntries != NULL) {
        Entry* cur = oldEntries;
        while (oldCap != 0) {
            --oldCap;
            if (cur->next != NULL) {
                uint32_t h;
                BSCRC32_GenerateCRC_uint64(&h, cur->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_4(this, entries, h, cur);
            }
            ++cur;
        }
        ScrapHeap_Deallocate(alloc, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_SimpleValue

// @f4 0x1426eaea0
namespace ns_BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript
{
    unsigned __int64 key;
    void* value;
    void* value2;
    Entry_BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript* next;
};

struct Table_BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript* entries;
};

void BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy_2(Table_BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript* table, Entry_BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript* source);

void BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript(Table_BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript* entries = (Entry_BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript

// @f4 0x1426eafb0
namespace ns_BSTHashMapBase_Remove_BSTSmallSharedArray_BoundScript {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSTSmartPointer_BSScriptObjectBindPolicy_2(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSTSmallSharedArray_BoundScript(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSTSmartPointer_BSScriptObjectBindPolicy_2(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSTSmallSharedArray_BoundScript

// @f4 0x1426eb000
namespace ns_BSTScatterTableKernel_Remove_BSTSmallSharedArray_BoundScript {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSTSmartPointer_BSScriptObjectBindPolicy_2(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSTSmallSharedArray_BoundScript(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSTSmartPointer_BSScriptObjectBindPolicy_2(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSTSmallSharedArray_BoundScript

// @f4 0x1426eb020
namespace ns_BSTHashMapBase_RemoveAt_BoundScript {
// CRC-32 of a 64-bit key, written through the first argument.
void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t key, uint32_t seed);

struct ScatterEntry;

// Hash table keyed by a 64-bit value: capacity at +0x04, sentinel at +0x10, entries at +0x20.
struct ScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    void* sentinel;
    void* unk18;
    ScatterEntry* entries;

    // Removes the entry for the key, handing its value to the receiver first.
    bool BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSTSmartPointer_BSScriptObjectBindPolicy(ScatterEntry* table, uint32_t hash, const uint64_t& key, void* const* receiver);
};

// Stand-in: the table sits at +0x08.
struct LocalStand {
    void* unk00;
    ScatterTable table;

    bool BSTHashMapBase_RemoveAt_BoundScript(const uint64_t& key, void* receiver);
};

bool LocalStand::BSTHashMapBase_RemoveAt_BoundScript(const uint64_t& key, void* receiver)
{
    ScatterTable& map = table;
    uint32_t crc;
    BSCRC32_GenerateCRC_uint64(crc, key, 0);
    void* target = receiver;
    return map.BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSTSmartPointer_BSScriptObjectBindPolicy(map.entries, crc, key, &target);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BoundScript

// @f4 0x1426eb080
namespace ns_BSTScatterTableKernel_RemoveAt_BoundScript {
void BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSTSmartPointer_BSScriptObjectBindPolicy(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt_BoundScript(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSTSmartPointer_BSScriptObjectBindPolicy(object, source, count, context, copy);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BoundScript

// @f4 0x1426eb0b0
namespace ns_BSTScatterTableBase_RemoveAtImpl_BoundScript {
// BSTScatterTableBase_RemoveAtImpl_BoundScript: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSTSmartPointer_BSScriptObjectBindPolicy(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl_BoundScript(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_RemoveAtImpl_BoundScript(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSTSmartPointer_BSScriptObjectBindPolicy(t->entries, hash, a_key, value);
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BoundScript

// @f4 0x1426eb110
namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_RemoveHeadPage {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_RemoveHeadPage

// @f4 0x1426eb190
namespace ns_BSTScatterTableBase_RemoveImpl_BSTSmallSharedArray_BoundScript {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSTSmartPointer_BSScriptObjectBindPolicy_2(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSTSmallSharedArray_BoundScript(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_uint64(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_uint64_BSTSmallSharedArray_BSTSmartPointer_BSScriptObjectBindPolicy_2(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSTSmallSharedArray_BoundScript

// @f4 0x1426eb1e0
namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_Reserve {
struct PoolBlock
{
    void* items[32];
    PoolBlock* next;
};

struct BlockPool
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock** tailLink;
    PoolBlock* current;
    PoolBlock* freeList;
    void** cursor;
    PoolBlock* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool* pool, size_t size);

void** BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_Reserve(BlockPool* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_unsigned_int64_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1426eb300
namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_SetAllocSize {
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
    void BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 16);
}
}   // namespace ns_BSTArray_BSScript_MergedBoundScript_BSScrapArrayAllocator_SetAllocSize

// @f4 0x1426eb380
namespace ns_BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_2 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScript_BoundScript_BSTScatterTableScrapAllocator(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScript_BoundScript_BSTScatterTableScrapAllocator(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_2

// @f4 0x1426eb4d0
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_3 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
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

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_3(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_3

// @f4 0x1426eb670
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_4 {
struct HashEntry
{
    uint64_t key;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_SimpleValue(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts an entry into a chained scatter table, moving the resident entry when it is not in its home bucket.
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_SimpleValue(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_4

// @f4 0x1426eb7c0
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy_2 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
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

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy_2

// @f4 0x1426eb960
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_2 {
struct ScriptObject;
struct ScriptReference
{
    ScriptObject* object;
};
struct FixedString
{
    const char* text;
};
struct Entry
{
    FixedString name;
    ScriptReference value;
    Entry* next;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

struct ScriptTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy(Entry* storage, uint32_t hash, const char* const& name,
                       const ScriptReference& value, bool* inserted);
    void BSTScatterTableBase_Rehash_BSScript_BoundScript_BSTScatterTableScrapAllocator();
    void BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_2(const char* const& name, const ScriptReference& value);
};

void ScriptTable::BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_2(const char* const& name, const ScriptReference& value)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_uint64(&hashValue, name, 0);
    const uint32_t hash = hashValue;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy(entries, hash, name, value, &inserted))
        BSTScatterTableBase_Rehash_BSScript_BoundScript_BSTScatterTableScrapAllocator();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptObjectBindPolicy_2

// @f4 0x1426eb9f0
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_3 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_MergedBoundScript(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_3(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_MergedBoundScript(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_3

// @f4 0x1426eba80
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_4 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_SimpleValue(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_4(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_SimpleValue(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BSScript_BSScriptObjectBindPolicy_4

// @f4 0x1426ebb10
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy_2 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy_2(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSTSmallSharedArray_BoundScript(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmallSharedArray_BSScriptObjectBindPolicy_2

// @f4 0x1426ebbc0
namespace ns_BSTArray_SetSize_BoundScript {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void __fastcall MemoryManager_UpdateInitState(char*, uint32_t*);
void __fastcall MemoryManager_Deallocate(void*, void*, bool);
void __fastcall BSScript_BoundScript_ClearProperties(void*);
void __fastcall BSFixedString_dtor(void*);
bool __fastcall BSScrapArrayAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSScrapArrayAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems_BSScript_BoundScript(void*, uint32_t, uint32_t);
}

struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr() : ptr(0) {}
    __forceinline ~SmartPtr() {
        RefObj* p = ptr;
        if (p) {
            if (_InterlockedDecrement(&p->refCount) == 0) {
                BSScript_BoundScript_ClearProperties(p);
                BSFixedString_dtor(reinterpret_cast<char*>(p) + 0x8);
                if (MemoryManager_Instance_uiinitFence != 2) {
                    MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
            }
        }
    }
};

struct BSScrapArrayAllocator {
    void* scrapHeap;
    SmartPtr* data;
    uint32_t capacity;
    uint32_t pad;
};

struct SmartPtrArray : public BSScrapArrayAllocator {
    uint32_t size;

    __forceinline void ConstructItems(uint32_t start, uint32_t count) {
        SmartPtr* p = &data[start];
        if (count != 0) {
            size_t i = count;
            do {
                new (p) SmartPtr();
                ++p;
            } while (--i);
        }
    }

    __forceinline void Clear() {
        if (data) {
            SmartPtr* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~SmartPtr();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // src: // src: PC_PDB_2019 0x1426ebbc0
    bool SetSize(uint32_t newSize);
};

bool SmartPtrArray::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(SmartPtr));
        } else {
            ok = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(SmartPtr));
        }
        if (ok) {
            ConstructItems(size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_BSScript_BoundScript(this, newSize, size - newSize);
    } else {
        ConstructItems(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BoundScript

// @f4 0x1426ebd40
namespace ns_BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_SetSize {
// 0x18-byte element with an out-of-line destructor body.
struct ScriptArrayEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;

    void BSScript_BoundScript_SimpleValue_dtor();
};

struct ScriptEntryArray : BSScrapArrayAllocator {
    uint32_t size;

    void BSTArray_ConstructDefaultItems_BoundScript(uint32_t index, uint32_t count);
    void BSTArray_DestructItems_SimpleValue(uint32_t index, uint32_t count);
    bool BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_SetSize(uint32_t newSize);
};

// Resizes the array, constructing or destroying entries as needed.
bool ScriptEntryArray::BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_SetSize(uint32_t newSize) {
    bool result = true;
    if (newSize == 0) {
        ScriptArrayEntry* items = static_cast<ScriptArrayEntry*>(data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items->BSScript_BoundScript_SimpleValue_dtor();
                ++items;
            }
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0)
            result = Allocate(newSize, sizeof(ScriptArrayEntry));
        else
            result = Reallocate(newSize, size, 0, 0, sizeof(ScriptArrayEntry));
        if (result)
            BSTArray_ConstructDefaultItems_BoundScript(size, newSize - size);
    } else if (newSize < size) {
        BSTArray_DestructItems_SimpleValue(newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems_BoundScript(size, newSize - size);
    }
    if (result)
        size = newSize;
    return result;
}
}   // namespace ns_BSTArray_BSScript_BoundScript_SimpleValue_BSScrapArrayAllocator_SetSize

// @f4 0x1426ebe80
namespace ns_BSTScatterTableDefaultKVStorage_SetValue_MergedBoundScript {
extern "C" {
    void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(void* param_rcx, void* param_rdx);
}

void BSTScatterTableDefaultKVStorage_SetValue_MergedBoundScript(void* param_rcx, void* param_rdx) {
    void* rbx = (uint8_t*)param_rcx + 8;
    void* rdi = param_rdx;

    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(rbx, rdi);

    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem((uint8_t*)rbx + 8, (uint8_t*)rdi + 8);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_SetValue_MergedBoundScript

// @f4 0x1426ebee0
namespace ns_BSTScatterTableEntry_SetValue_MergedBoundScript {
extern "C" {
    void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(void* param_rcx, void* param_rdx);
}

void BSTScatterTableEntry_SetValue_MergedBoundScript(void* param_rcx, void* param_rdx) {
    void* rbx = (uint8_t*)param_rcx + 8;
    void* rdi = param_rdx;

    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem(rbx, rdi);

    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptFragmentSystem((uint8_t*)rbx + 8, (uint8_t*)rdi + 8);
}
}   // namespace ns_BSTScatterTableEntry_SetValue_MergedBoundScript

// @f4 0x142b45810
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_116 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_116()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_116

// @f4 0x142b45820
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_116 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_116()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_116

// @f4 0x142b45830
namespace ns_init_std_Error_objects_int_Generic_object_114 {
void atexit_std_Error_objects_int_Generic_object_114();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_114);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_114

// @f4 0x142b45840
namespace ns_init_std_Error_objects_int_Iostream_object_114 {
void atexit_std_Error_objects_int_Iostream_object_114();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_114);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_114

// @f4 0x142b45850
namespace ns_init_std_Error_objects_int_System_object_118 {
void atexit_std_Error_objects_int_System_object_119();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_119);
}
}   // namespace ns_init_std_Error_objects_int_System_object_118

// @f4 0x142b45860
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_117 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_117()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_117

// @f4 0x142b45870
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_117 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_117()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_117

// @f4 0x142b45880
namespace ns_init_std_Error_objects_int_Generic_object_115 {
void atexit_std_Error_objects_int_Generic_object_115();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_115);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_115

// @f4 0x142b45890
namespace ns_init_std_Error_objects_int_Iostream_object_115 {
void atexit_std_Error_objects_int_Iostream_object_115();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_115);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_115

// @f4 0x142b458a0
namespace ns_init_std_Error_objects_int_System_object_119 {
void atexit_std_Error_objects_int_System_object_120();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_120);
}
}   // namespace ns_init_std_Error_objects_int_System_object_119

// @f4 0x142b458b0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_118 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_118()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_118

// @f4 0x142b458c0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_118 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_118()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_118

// @f4 0x142b458d0
namespace ns_init_std_Error_objects_int_Generic_object_116 {
void atexit_std_Error_objects_int_Generic_object_116();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_116);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_116

// @f4 0x142b458e0
namespace ns_init_std_Error_objects_int_Iostream_object_116 {
void atexit_std_Error_objects_int_Iostream_object_116();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_116);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_116

// @f4 0x142b458f0
namespace ns_init_std_Error_objects_int_System_object_120 {
void atexit_std_Error_objects_int_System_object_121();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_121);
}
}   // namespace ns_init_std_Error_objects_int_System_object_120

// @f4 0x142b45900
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_119 {
// The global this routine clears.  The game keeps it in a 64-bit slot; the reference is rip-relative.
extern "C" uint64_t std_num_put_id_char;

// Clears the global slot at 0x145a73890.  src: reasoned name from the observed behaviour (a zeroing stub).
void ClearGlobalSlot()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_119

// @f4 0x142b45910
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_119 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_119()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_119

// @f4 0x142b45920
namespace ns_init_std_Error_objects_int_Generic_object_117 {
void atexit_std_Error_objects_int_Generic_object_117();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_117);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_117

// @f4 0x142b45930
namespace ns_init_std_Error_objects_int_Iostream_object_117 {
void atexit_std_Error_objects_int_Iostream_object_117();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_117);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_117

// @f4 0x142b45940
namespace ns_init_std_Error_objects_int_System_object_121 {
void atexit_std_Error_objects_int_System_object_122();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_122);
}
}   // namespace ns_init_std_Error_objects_int_System_object_121

// @f4 0x142b45950
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_120 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_119()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_120

// @f4 0x142b45960
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_120 {
// Clears a global pointer.
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_120()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_120

// @f4 0x142b45970
namespace ns_init_std_Error_objects_int_Generic_object_118 {
void atexit_std_Error_objects_int_Generic_object_118();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_118);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_118

// @f4 0x142b45980
namespace ns_init_std_Error_objects_int_Iostream_object_118 {
void atexit_std_Error_objects_int_Iostream_object_118();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_118);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_118

// @f4 0x142b45990
namespace ns_init_std_Error_objects_int_System_object_122 {
void atexit_std_Error_objects_int_System_object_123();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_123);
}
}   // namespace ns_init_std_Error_objects_int_System_object_122

// @f4 0x142b459a0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_121 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_120()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_121

// @f4 0x142b459b0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_121 {
extern __int64 std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_121()
{
	std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_121

// @f4 0x142b459c0
namespace ns_init_std_Error_objects_int_Generic_object_119 {
void atexit_std_Error_objects_int_Generic_object_119();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_119);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_119

// @f4 0x142b459d0
namespace ns_init_std_Error_objects_int_Iostream_object_119 {
void atexit_std_Error_objects_int_Iostream_object_119();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_119);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_119

// @f4 0x142b459e0
namespace ns_init_std_Error_objects_int_System_object_123 {
void atexit_std_Error_objects_int_System_object_124();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_124);
}
}   // namespace ns_init_std_Error_objects_int_System_object_123

// @f4 0x142b459f0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_122 {
extern __int64 std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_121()
{
	std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_122

// @f4 0x142b45a00
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_122 {
extern __int64 std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_122()
{
	std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_122

// @f4 0x142b45a10
namespace ns_init_std_Error_objects_int_Generic_object_120 {
void atexit_std_Error_objects_int_Generic_object_120();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_120);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_120

// @f4 0x142b45a20
namespace ns_init_std_Error_objects_int_Iostream_object_120 {
void atexit_std_Error_objects_int_Iostream_object_120();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_120);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_120

// @f4 0x142b45a30
namespace ns_init_std_Error_objects_int_System_object_124 {
void atexit_std_Error_objects_int_System_object_125();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_125);
}
}   // namespace ns_init_std_Error_objects_int_System_object_124

// @f4 0x142b45a40
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_123 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_122()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_123

// @f4 0x142b45a50
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_123 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_123()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_123

// @f4 0x142b45a60
namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_assign_caller {

extern const char str_empty[];

struct String;
void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(String*, const char*, uint64_t);
void std_Wrap_alloc_std_allocator_char_ctor(void*);
void std_Wrap_alloc_std_allocator_char_destroy_char(void*, char**);
void operator_delete_BGSAIWorldLocation(void*);

namespace std
{
    __declspec(dllimport) unsigned int __cdecl _Random_device();
}

struct String
{
    __forceinline String(const char* text, uint64_t length)
    {
        capacity = 15;
        size = 0;
        buffer[0] = '\0';
        std_basic_string_char_std_char_traits_char_std_allocator_char_assign_Debris(this, text, length);
    }
    ~String()
    {
        if (capacity >= 16)
        {
            char* block = heap;
            int64_t allocator;
            std_Wrap_alloc_std_allocator_char_ctor(&allocator);
            std_Wrap_alloc_std_allocator_char_destroy_char(&allocator, &heap);
            std_Wrap_alloc_std_allocator_char_ctor(&allocator);
            operator_delete_BGSAIWorldLocation(block);
        }
    }

    union
    {
        char buffer[16];
        char* heap;
    };
    uint64_t size;
    uint64_t capacity;
};

void std_basic_string_char_std_char_traits_char_std_allocator_char_assign_caller()
{
    String text(str_empty, 0);
    std::_Random_device();
}

}   // namespace ns_std_basic_string_char_std_char_traits_char_std_allocator_char_assign_caller

// @f4 0x142b462b0
namespace ns_initp_eh_hooks {
extern void* bnet_UrlUtil_FindProtocol_data_2;
void* bnet_impl_StringUtil_CodePointLength_wchar_t(const char*);

void initp_eh_hooks()
{
    bnet_UrlUtil_FindProtocol_data_2 = bnet_impl_StringUtil_CodePointLength_wchar_t(":");
}
}   // namespace ns_initp_eh_hooks

// @f4 0x142b46410
namespace ns_init_bnet_OperationIdProvider_nextId {
extern volatile int64_t bnet_OperationIdProvider_s_nextId;

// Sets the global flag at 0x1466a4c30 to 1 atomically and returns the old value.
int64_t init_bnet_OperationIdProvider_nextId()
{
    return _InterlockedExchange64(&bnet_OperationIdProvider_s_nextId, 1);
}
}   // namespace ns_init_bnet_OperationIdProvider_nextId

// @f4 0x142b46420
namespace ns_init_std_Error_objects_int_Generic_object_121 {
void atexit_std_Error_objects_int_Generic_object_121();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_121);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_121

// @f4 0x142b46430
namespace ns_init_std_Error_objects_int_Iostream_object_121 {
void atexit_std_Error_objects_int_Iostream_object_121();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_121);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_121

// @f4 0x142b46440
namespace ns_init_std_Error_objects_int_System_object_125 {
void atexit_std_Error_objects_int_System_object_126();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_126);
}
}   // namespace ns_init_std_Error_objects_int_System_object_125

// @f4 0x142b46450
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_124 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_123()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_124

// @f4 0x142b46460
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_124 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_124()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_124

// @f4 0x142b46470
namespace ns_init_std_Error_objects_int_Generic_object_122 {
void atexit_std_Error_objects_int_Generic_object_122();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_122);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_122

// @f4 0x142b46480
namespace ns_init_std_Error_objects_int_Iostream_object_122 {
void atexit_std_Error_objects_int_Iostream_object_122();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_122);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_122

// @f4 0x142b46490
namespace ns_init_std_Error_objects_int_System_object_126 {
void atexit_std_Error_objects_int_System_object_127();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_127);
}
}   // namespace ns_init_std_Error_objects_int_System_object_126

// @f4 0x142b464a0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_125 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_124()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_125

// @f4 0x142b464b0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_125 {
extern __int64 std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_125()
{
	std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_125

// @f4 0x142b464c0
namespace ns_init_std_Error_objects_int_Generic_object_123 {
void atexit_std_Error_objects_int_Generic_object_123();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_123);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_123

// @f4 0x142b464d0
namespace ns_init_std_Error_objects_int_Iostream_object_123 {
void atexit_std_Error_objects_int_Iostream_object_123();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_123);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_123

// @f4 0x142b464e0
namespace ns_init_std_Error_objects_int_System_object_127 {
void atexit_std_Error_objects_int_System_object_128();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_128);
}
}   // namespace ns_init_std_Error_objects_int_System_object_127

// @f4 0x142b464f0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_126 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_125()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_126

// @f4 0x142b46500
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_126 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_126()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_126

// @f4 0x142b46510
namespace ns_init_std_Error_objects_int_Generic_object_124 {
void atexit_std_Error_objects_int_Generic_object_124();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_124);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_124

// @f4 0x142b46520
namespace ns_init_std_Error_objects_int_Iostream_object_124 {
void atexit_std_Error_objects_int_Iostream_object_124();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_124);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_124

// @f4 0x142b46530
namespace ns_init_std_Error_objects_int_System_object_128 {
void atexit_std_Error_objects_int_System_object_129();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_129);
}
}   // namespace ns_init_std_Error_objects_int_System_object_128

// @f4 0x142b46540
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_127 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_126()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_127

// @f4 0x142b46550
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_127 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_127()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_127

// @f4 0x142b46560
namespace ns_init_std_Error_objects_int_Generic_object_125 {
void atexit_std_Error_objects_int_Generic_object_125();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_125);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_125

// @f4 0x142b46570
namespace ns_init_std_Error_objects_int_Iostream_object_125 {
void atexit_std_Error_objects_int_Iostream_object_125();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_125);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_125

// @f4 0x142b46580
namespace ns_init_std_Error_objects_int_System_object_129 {
void atexit_std_Error_objects_int_System_object_130();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_130);
}
}   // namespace ns_init_std_Error_objects_int_System_object_129

// @f4 0x142b46590
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_128 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_127()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_128

// @f4 0x142b465a0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_128 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_128()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_128

// @f4 0x142b465b0
namespace ns_init_std_Error_objects_int_Generic_object_126 {
void atexit_std_Error_objects_int_Generic_object_126();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_126);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_126

// @f4 0x142b465c0
namespace ns_init_std_Error_objects_int_Iostream_object_126 {
extern char atexit_std_Error_objects_int_Iostream_object_126;
void atexit_atonexit(void *object);

void init_std_Error_objects_int_Iostream_object_2() { atexit_atonexit(&atexit_std_Error_objects_int_Iostream_object_126); }
}   // namespace ns_init_std_Error_objects_int_Iostream_object_126

// @f4 0x142b465d0
namespace ns_init_std_Error_objects_int_System_object_130 {
void atexit_std_Error_objects_int_System_object_131();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_131);
}
}   // namespace ns_init_std_Error_objects_int_System_object_130

// @f4 0x142b465e0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_129 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_128()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_129

// @f4 0x142b465f0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_129 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_129()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_129

// @f4 0x142b46600
namespace ns_init_std_Error_objects_int_Generic_object_127 {
void atexit_std_Error_objects_int_Generic_object_127();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_127);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_127

// @f4 0x142b46610
namespace ns_init_std_Error_objects_int_Iostream_object_127 {
void atexit_std_Error_objects_int_Iostream_object_127();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_127);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_127

// @f4 0x142b46620
namespace ns_init_std_Error_objects_int_System_object_131 {
void atexit_std_Error_objects_int_System_object_132();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_132);
}
}   // namespace ns_init_std_Error_objects_int_System_object_131

// @f4 0x142b46630
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_130 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_129()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_130

// @f4 0x142b46640
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_130 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_130()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_130

// @f4 0x142b46650
namespace ns_init_std_Error_objects_int_Generic_object_128 {
void atexit_std_Error_objects_int_Generic_object_128();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_128);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_128

// @f4 0x142b46660
namespace ns_init_std_Error_objects_int_Iostream_object_128 {
void atexit_std_Error_objects_int_Iostream_object_128();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_128);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_128

// @f4 0x142b46670
namespace ns_init_std_Error_objects_int_System_object_132 {
void atexit_std_Error_objects_int_System_object_133();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_133);
}
}   // namespace ns_init_std_Error_objects_int_System_object_132

// @f4 0x142b46680
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_131 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_130()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_131

// @f4 0x142b46690
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_131 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_131()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_131

// @f4 0x142b466a0
namespace ns_init_std_Error_objects_int_Generic_object_129 {
void atexit_std_Error_objects_int_Generic_object_129();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_129);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_129

// @f4 0x142b466b0
namespace ns_init_std_Error_objects_int_Iostream_object_129 {
void atexit_std_Error_objects_int_Iostream_object_129();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_129);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_129

// @f4 0x142b466c0
namespace ns_init_std_Error_objects_int_System_object_133 {
void atexit_std_Error_objects_int_System_object_134();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_134);
}
}   // namespace ns_init_std_Error_objects_int_System_object_133

// @f4 0x142b466d0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_132 {
extern uint64_t std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_131()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_132

// @f4 0x142b466e0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_132 {
extern uint64_t std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_132()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_132

// @f4 0x142b466f0
namespace ns_init_std_Error_objects_int_Generic_object_130 {
void atexit_std_Error_objects_int_Generic_object_130();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_130);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_130

// @f4 0x142b46700
namespace ns_init_std_Error_objects_int_Iostream_object_130 {
void atexit_std_Error_objects_int_Iostream_object_130();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_130);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_130

// @f4 0x142b46710
namespace ns_init_std_Error_objects_int_System_object_134 {
void atexit_std_Error_objects_int_System_object_135();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_135);
}
}   // namespace ns_init_std_Error_objects_int_System_object_134

// @f4 0x142b46720
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_133 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_132()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_133

// @f4 0x142b46730
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_133 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_133()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_133

// @f4 0x142b46740
namespace ns_init_std_Error_objects_int_Generic_object_131 {
void atexit_std_Error_objects_int_Generic_object_131();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_131);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_131

// @f4 0x142b46750
namespace ns_init_std_Error_objects_int_Iostream_object_131 {
void atexit_std_Error_objects_int_Iostream_object_131();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_131);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_131

// @f4 0x142b46760
namespace ns_init_std_Error_objects_int_System_object_135 {
void atexit_std_Error_objects_int_System_object_136();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_136);
}
}   // namespace ns_init_std_Error_objects_int_System_object_135

// @f4 0x142b46770
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_134 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_133()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_134

// @f4 0x142b46780
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_134 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_134()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_134

// @f4 0x142b46790
namespace ns_init_std_Error_objects_int_Generic_object_132 {
void atexit_std_Error_objects_int_Generic_object_132();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_132);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_132

// @f4 0x142b467a0
namespace ns_init_std_Error_objects_int_Iostream_object_132 {
void atexit_std_Error_objects_int_Iostream_object_132();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_132);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_132

// @f4 0x142b467b0
namespace ns_init_std_Error_objects_int_System_object_136 {
void atexit_std_Error_objects_int_System_object_137();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_137);
}
}   // namespace ns_init_std_Error_objects_int_System_object_136

// @f4 0x142b467c0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_135 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_134()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_135

// @f4 0x142b467d0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_135 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_135()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_135

// @f4 0x142b467e0
namespace ns_init_std_Error_objects_int_Generic_object_133 {
void atexit_std_Error_objects_int_Generic_object_133();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_133);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_133

// @f4 0x142b467f0
namespace ns_init_std_Error_objects_int_Iostream_object_133 {
void atexit_std_Error_objects_int_Iostream_object_133();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_133);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_133

// @f4 0x142b46800
namespace ns_init_std_Error_objects_int_System_object_137 {
void atexit_std_Error_objects_int_System_object_138();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_138);
}
}   // namespace ns_init_std_Error_objects_int_System_object_137

// @f4 0x142b46810
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_136 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_135()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_136

// @f4 0x142b46820
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_136 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_136()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_136

// @f4 0x142b46830
namespace ns_init_std_Error_objects_int_Generic_object_134 {
void atexit_std_Error_objects_int_Generic_object_134();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_134);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_134

// @f4 0x142b46840
namespace ns_init_std_Error_objects_int_Iostream_object_134 {
void atexit_std_Error_objects_int_Iostream_object_134();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_134);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_134

// @f4 0x142b46850
namespace ns_init_std_Error_objects_int_System_object_138 {
void atexit_std_Error_objects_int_System_object_139();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_139);
}
}   // namespace ns_init_std_Error_objects_int_System_object_138

// @f4 0x142b46860
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_137 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_136()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_137

// @f4 0x142b46870
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_137 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_137()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_137

// @f4 0x142b46880
namespace ns_init_std_Error_objects_int_Generic_object_135 {
void atexit_std_Error_objects_int_Generic_object_135();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_135);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_135

// @f4 0x142b46890
namespace ns_init_std_Error_objects_int_Iostream_object_135 {
void atexit_std_Error_objects_int_Iostream_object_135();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_135);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_135

// @f4 0x142b468a0
namespace ns_init_std_Error_objects_int_System_object_139 {
void atexit_std_Error_objects_int_System_object_140();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_140);
}
}   // namespace ns_init_std_Error_objects_int_System_object_139

// @f4 0x142b468b0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_138 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_137()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_138

// @f4 0x142b468c0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_138 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_138()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_138

// @f4 0x142b468d0
namespace ns_init_std_Error_objects_int_Generic_object_136 {
void atexit_std_Error_objects_int_Generic_object_136();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_136);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_136

// @f4 0x142b468e0
namespace ns_init_std_Error_objects_int_Iostream_object_136 {
void atexit_std_Error_objects_int_Iostream_object_136();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_136);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_136

// @f4 0x142b468f0
namespace ns_init_std_Error_objects_int_System_object_140 {
void atexit_std_Error_objects_int_System_object_141();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_141);
}
}   // namespace ns_init_std_Error_objects_int_System_object_140

// @f4 0x142b46900
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_139 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_138()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_139

// @f4 0x142b46910
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_139 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_139()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_139

// @f4 0x142b46920
namespace ns_init_std_Error_objects_int_Generic_object_137 {
void atexit_std_Error_objects_int_Generic_object_137();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_137);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_137

// @f4 0x142b46930
namespace ns_init_std_Error_objects_int_Iostream_object_137 {
void atexit_std_Error_objects_int_Iostream_object_137();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_137);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_137

// @f4 0x142b46940
namespace ns_init_std_Error_objects_int_System_object_141 {
void atexit_std_Error_objects_int_System_object_142();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_142);
}
}   // namespace ns_init_std_Error_objects_int_System_object_141

// @f4 0x142b46950
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_140 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_139()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_140

// @f4 0x142b46960
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_140 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_140()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_140

// @f4 0x142b46970
namespace ns_init_std_Error_objects_int_Generic_object_138 {
void atexit_std_Error_objects_int_Generic_object_138();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_138);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_138

// @f4 0x142b46980
namespace ns_init_std_Error_objects_int_Iostream_object_138 {
void atexit_std_Error_objects_int_Iostream_object_138();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_138);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_138

// @f4 0x142b46990
namespace ns_init_std_Error_objects_int_System_object_142 {
void atexit_std_Error_objects_int_System_object_143();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_143);
}
}   // namespace ns_init_std_Error_objects_int_System_object_142

// @f4 0x142b469a0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_141 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_140()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_141

// @f4 0x142b469b0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_141 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_141()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_141

// @f4 0x142b469c0
namespace ns_init_std_Error_objects_int_Generic_object_139 {
void atexit_std_Error_objects_int_Generic_object_139();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_139);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_139

// @f4 0x142b469d0
namespace ns_init_std_Error_objects_int_Iostream_object_139 {
void atexit_std_Error_objects_int_Iostream_object_139();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_139);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_139

// @f4 0x142b469e0
namespace ns_init_std_Error_objects_int_System_object_143 {
void atexit_std_Error_objects_int_System_object_144();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_144);
}
}   // namespace ns_init_std_Error_objects_int_System_object_143

// @f4 0x142b469f0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_142 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_141()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_142

// @f4 0x142b46a00
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_142 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_142()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_142

// @f4 0x142b46a10
namespace ns_init_std_Error_objects_int_Generic_object_140 {
void atexit_std_Error_objects_int_Generic_object_140();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_140);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_140

// @f4 0x142b46a20
namespace ns_init_std_Error_objects_int_Iostream_object_140 {
void atexit_std_Error_objects_int_Iostream_object_140();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_140);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_140

// @f4 0x142b46a30
namespace ns_init_std_Error_objects_int_System_object_144 {
void atexit_std_Error_objects_int_System_object_145();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_145);
}
}   // namespace ns_init_std_Error_objects_int_System_object_144

// @f4 0x142b46a40
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_143 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_142()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_143

// @f4 0x142b46a50
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_143 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_143()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_143

// @f4 0x142b46a60
namespace ns_init_std_Error_objects_int_Generic_object_141 {
void atexit_std_Error_objects_int_Generic_object_141();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_141);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_141

// @f4 0x142b46a70
namespace ns_init_std_Error_objects_int_Iostream_object_141 {
void atexit_std_Error_objects_int_Iostream_object_141();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_141);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_141

// @f4 0x142b46a80
namespace ns_init_std_Error_objects_int_System_object_145 {
void atexit_std_Error_objects_int_System_object_146();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_146);
}
}   // namespace ns_init_std_Error_objects_int_System_object_145

// @f4 0x142b46a90
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_144 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_143()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_144

// @f4 0x142b46aa0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_144 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_144()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_144

// @f4 0x142b46ab0
namespace ns_init_std_Error_objects_int_Generic_object_142 {
void atexit_std_Error_objects_int_Generic_object_142();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_142);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_142

// @f4 0x142b46ac0
namespace ns_init_std_Error_objects_int_Iostream_object_142 {
void atexit_std_Error_objects_int_Iostream_object_142();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_142);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_142

// @f4 0x142b46ad0
namespace ns_init_std_Error_objects_int_System_object_146 {
void atexit_std_Error_objects_int_System_object_147();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_147);
}
}   // namespace ns_init_std_Error_objects_int_System_object_146

// @f4 0x142b46ae0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_145 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_144()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_145

// @f4 0x142b46af0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_145 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_145()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_145

// @f4 0x142b46b00
namespace ns_init_std_Error_objects_int_Generic_object_143 {
void atexit_std_Error_objects_int_Generic_object_143();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_143);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_143

// @f4 0x142b46b10
namespace ns_init_std_Error_objects_int_Iostream_object_143 {
void atexit_std_Error_objects_int_Iostream_object_143();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_143);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_143

// @f4 0x142b46b20
namespace ns_init_std_Error_objects_int_System_object_147 {
void atexit_std_Error_objects_int_System_object_148();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_148);
}
}   // namespace ns_init_std_Error_objects_int_System_object_147

// @f4 0x142b46b30
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_146 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_145()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_146

// @f4 0x142b46b40
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_146 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_146()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_146

// @f4 0x142b46b50
namespace ns_init_std_Error_objects_int_Generic_object_144 {
void atexit_std_Error_objects_int_Generic_object_144();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_144);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_144

// @f4 0x142b46b60
namespace ns_init_std_Error_objects_int_Iostream_object_144 {
void atexit_std_Error_objects_int_Iostream_object_144();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_144);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_144

// @f4 0x142b46b70
namespace ns_init_std_Error_objects_int_System_object_148 {
void atexit_std_Error_objects_int_System_object_149();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_149);
}
}   // namespace ns_init_std_Error_objects_int_System_object_148

// @f4 0x142b46b80
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_147 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_146()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_147

// @f4 0x142b46b90
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_147 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_147()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_147

// @f4 0x142b46ba0
namespace ns_init_std_Error_objects_int_Generic_object_145 {
void atexit_std_Error_objects_int_Generic_object_145();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_145);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_145

// @f4 0x142b46bb0
namespace ns_init_std_Error_objects_int_Iostream_object_145 {
void atexit_std_Error_objects_int_Iostream_object_145();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_145);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_145

// @f4 0x142b46bc0
namespace ns_init_std_Error_objects_int_System_object_149 {
void atexit_std_Error_objects_int_System_object_150();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_150);
}
}   // namespace ns_init_std_Error_objects_int_System_object_149

// @f4 0x142b46bd0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_148 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_147()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_148

// @f4 0x142b46be0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_148 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_148()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_148

// @f4 0x142b46bf0
namespace ns_init_std_Error_objects_int_Generic_object_146 {
void atexit_std_Error_objects_int_Generic_object_146();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_146);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_146

// @f4 0x142b46c00
namespace ns_init_std_Error_objects_int_Iostream_object_146 {
extern char atexit_std_Error_objects_int_Iostream_object_146;
void atexit_atonexit(void *object);

void init_std_Error_objects_int_Iostream_object_3() { atexit_atonexit(&atexit_std_Error_objects_int_Iostream_object_146); }
}   // namespace ns_init_std_Error_objects_int_Iostream_object_146

// @f4 0x142b46c10
namespace ns_init_std_Error_objects_int_System_object_150 {
void atexit_std_Error_objects_int_System_object_151();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_151);
}
}   // namespace ns_init_std_Error_objects_int_System_object_150

// @f4 0x142b46c20
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_149 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_148()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_149

// @f4 0x142b46c30
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_149 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_149()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_149

// @f4 0x142b46c40
namespace ns_init_std_Error_objects_int_Generic_object_147 {
void atexit_std_Error_objects_int_Generic_object_147();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_147);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_147

// @f4 0x142b46c50
namespace ns_init_std_Error_objects_int_Iostream_object_147 {
void atexit_std_Error_objects_int_Iostream_object_147();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_147);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_147

// @f4 0x142b46c60
namespace ns_init_std_Error_objects_int_System_object_151 {
void atexit_std_Error_objects_int_System_object_152();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_152);
}
}   // namespace ns_init_std_Error_objects_int_System_object_151

// @f4 0x142b46c70
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_150 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_149()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_150

// @f4 0x142b46c80
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_150 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_150()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_150

// @f4 0x142b46c90
namespace ns_init_std_Error_objects_int_Generic_object_148 {
void atexit_std_Error_objects_int_Generic_object_148();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_148);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_148

// @f4 0x142b46ca0
namespace ns_init_std_Error_objects_int_Iostream_object_148 {
void atexit_std_Error_objects_int_Iostream_object_148();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_148);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_148

// @f4 0x142b46cb0
namespace ns_init_std_Error_objects_int_System_object_152 {
void atexit_std_Error_objects_int_System_object_153();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_153);
}
}   // namespace ns_init_std_Error_objects_int_System_object_152

// @f4 0x142b46cc0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_151 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_150()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_151

// @f4 0x142b46cd0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_151 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_151()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_151

// @f4 0x142b46ce0
namespace ns_init_std_Error_objects_int_Generic_object_149 {
void atexit_std_Error_objects_int_Generic_object_149();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_149);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_149

// @f4 0x142b46cf0
namespace ns_init_std_Error_objects_int_Iostream_object_149 {
void atexit_std_Error_objects_int_Iostream_object_149();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Iostream_object is statically initialised with the std::_Iostream_error_category vtable)
// Registers the exit-time destructor of that std::_Iostream_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Iostream_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_149);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_149

// @f4 0x142b46d00
namespace ns_init_std_Error_objects_int_System_object_153 {
void atexit_std_Error_objects_int_System_object_154();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_System_object is statically initialised with the std::_System_error_category vtable)
// Registers the exit-time destructor of that std::_System_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_System_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_System_object_154);
}
}   // namespace ns_init_std_Error_objects_int_System_object_153

// @f4 0x142b46d10
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_152 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_151()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_152

// @f4 0x142b46d20
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_152 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_152()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_152

// @f4 0x142b46d30
namespace ns_init_std_Error_objects_int_Generic_object_150 {
void atexit_std_Error_objects_int_Generic_object_150();
int atexit_atonexit(void (*fn)());

// src: RTTI (the destroyed object std_Error_objects_int_Generic_object is statically initialised with the std::_Generic_error_category vtable)
// Registers the exit-time destructor of that std::_Generic_error_category object (this unit's copy of the registration).
int RegisterExitDestructor_std_Generic_error_category()
{
    return atexit_atonexit(atexit_std_Error_objects_int_Generic_object_150);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_150

// @f4 0x142b46d40
namespace ns_init_std_Error_objects_int_Iostream_object_150 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Iostream_object_150();

void init_std_Error_objects_int_Iostream_object_4()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_150);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_150

// @f4 0x142b46d50
namespace ns_init_std_Error_objects_int_System_object_154 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_System_object_155();

void init_std_Error_objects_int_System_object_3()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_155);
}
}   // namespace ns_init_std_Error_objects_int_System_object_154

// @f4 0x142b46d60
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_153 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_152()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_153

// @f4 0x142b46d70
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_153 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_153()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_153

// @f4 0x142b46d80
namespace ns_init_std_Error_objects_int_Generic_object_151 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Generic_object_151();

void init_std_Error_objects_int_Generic_object_4()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_151);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_151

// @f4 0x142b46d90
namespace ns_init_std_Error_objects_int_Iostream_object_151 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Iostream_object_151();

void init_std_Error_objects_int_Iostream_object_5()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_151);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_151

// @f4 0x142b46da0
namespace ns_init_std_Error_objects_int_System_object_155 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_System_object_156();

void init_std_Error_objects_int_System_object_4()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_156);
}
}   // namespace ns_init_std_Error_objects_int_System_object_155

// @f4 0x142b46db0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_154 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_153()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_154

// @f4 0x142b46dc0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_154 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_154()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_154

// @f4 0x142b46dd0
namespace ns_init_std_Error_objects_int_Generic_object_152 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Generic_object_152();

void init_std_Error_objects_int_Generic_object_5()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_152);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_152

// @f4 0x142b46de0
namespace ns_init_std_Error_objects_int_Iostream_object_152 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Iostream_object_152();

void init_std_Error_objects_int_Iostream_object_6()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_152);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_152

// @f4 0x142b46df0
namespace ns_init_std_Error_objects_int_System_object_156 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_System_object_157();

void init_std_Error_objects_int_System_object_5()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_157);
}
}   // namespace ns_init_std_Error_objects_int_System_object_156

// @f4 0x142b46e00
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_155 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_154()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_155

// @f4 0x142b46e10
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_155 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_155()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_155

// @f4 0x142b46e20
namespace ns_init_std_Error_objects_int_Generic_object_153 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Generic_object_153();

void init_std_Error_objects_int_Generic_object_6()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_153);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_153

// @f4 0x142b46e30
namespace ns_init_std_Error_objects_int_Iostream_object_153 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Iostream_object_153();

void init_std_Error_objects_int_Iostream_object_7()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_153);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_153

// @f4 0x142b46e40
namespace ns_init_std_Error_objects_int_System_object_157 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_System_object_158();

void init_std_Error_objects_int_System_object_6()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_158);
}
}   // namespace ns_init_std_Error_objects_int_System_object_157

// @f4 0x142b46e50
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_156 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_155()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_156

// @f4 0x142b46e60
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_156 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_156()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_156

// @f4 0x142b46e70
namespace ns_init_std_Error_objects_int_Generic_object_154 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Generic_object_154();

void init_std_Error_objects_int_Generic_object_7()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_154);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_154

// @f4 0x142b46e80
namespace ns_init_std_Error_objects_int_Iostream_object_154 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Iostream_object_154();

void init_std_Error_objects_int_Iostream_object_8()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_154);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_154

// @f4 0x142b46e90
namespace ns_init_std_Error_objects_int_System_object_158 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_System_object_159();

void init_std_Error_objects_int_System_object_7()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_159);
}
}   // namespace ns_init_std_Error_objects_int_System_object_158

// @f4 0x142b46ea0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_157 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_156()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_157

// @f4 0x142b46eb0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_157 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_157()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_157

// @f4 0x142b46ec0
namespace ns_init_std_Error_objects_int_Generic_object_155 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Generic_object_155();

void init_std_Error_objects_int_Generic_object_8()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_155);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_155

// @f4 0x142b46ed0
namespace ns_init_std_Error_objects_int_Iostream_object_155 {
// Forward the exit-callback registration to the shared helper.
extern "C" int atexit_atonexit(void* callback);
extern "C" char atexit_std_Error_objects_int_Iostream_object_155;

int init_std_Error_objects_int_Iostream_object_9()
{
    return atexit_atonexit(&atexit_std_Error_objects_int_Iostream_object_155);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_155

// @f4 0x142b46ee0
namespace ns_init_std_Error_objects_int_System_object_159 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_System_object_160();

void init_std_Error_objects_int_System_object_8()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_160);
}
}   // namespace ns_init_std_Error_objects_int_System_object_159

// @f4 0x142b46ef0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_158 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_157()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_158

// @f4 0x142b46f00
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_158 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_158()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_158

// @f4 0x142b46f10
namespace ns_init_std_Error_objects_int_Generic_object_156 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Generic_object_156();

void init_std_Error_objects_int_Generic_object_9()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_156);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_156

// @f4 0x142b46f20
namespace ns_init_std_Error_objects_int_Iostream_object_156 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Iostream_object_156();

void init_std_Error_objects_int_Iostream_object_10()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_156);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_156

// @f4 0x142b46f30
namespace ns_init_std_Error_objects_int_System_object_160 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_System_object_161();

void init_std_Error_objects_int_System_object_9()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_161);
}
}   // namespace ns_init_std_Error_objects_int_System_object_160

// @f4 0x142b46f40
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_159 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_158()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_159

// @f4 0x142b46f50
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_159 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_159()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_159

// @f4 0x142b46f60
namespace ns_init_std_Error_objects_int_Generic_object_157 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Generic_object_157();

void init_std_Error_objects_int_Generic_object_10()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_157);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_157

// @f4 0x142b46f70
namespace ns_init_std_Error_objects_int_Iostream_object_157 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Iostream_object_157();

void init_std_Error_objects_int_Iostream_object_11()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_157);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_157

// @f4 0x142b46f80
namespace ns_init_std_Error_objects_int_System_object_161 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_System_object_162();

void init_std_Error_objects_int_System_object_10()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_162);
}
}   // namespace ns_init_std_Error_objects_int_System_object_161

// @f4 0x142b46f90
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_160 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_159()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_160

// @f4 0x142b46fa0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_160 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_160()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_160

// @f4 0x142b46fb0
namespace ns_init_std_Error_objects_int_Generic_object_158 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Generic_object_158();

void init_std_Error_objects_int_Generic_object_11()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_158);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_158

// @f4 0x142b46fc0
namespace ns_init_std_Error_objects_int_Iostream_object_158 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Iostream_object_158();

void init_std_Error_objects_int_Iostream_object_12()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_158);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_158

// @f4 0x142b46fd0
namespace ns_init_std_Error_objects_int_System_object_162 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_System_object_163();

void init_std_Error_objects_int_System_object_11()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_163);
}
}   // namespace ns_init_std_Error_objects_int_System_object_162

// @f4 0x142b46fe0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_161 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_160()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_161

// @f4 0x142b46ff0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_161 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_161()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_161

// @f4 0x142b47000
namespace ns_init_std_Error_objects_int_Generic_object_159 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Generic_object_159();

void init_std_Error_objects_int_Generic_object_12()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_159);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_159

// @f4 0x142b47010
namespace ns_init_std_Error_objects_int_Iostream_object_159 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Iostream_object_159();

void init_std_Error_objects_int_Iostream_object_13()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_159);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_159

// @f4 0x142b47020
namespace ns_init_std_Error_objects_int_System_object_163 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_System_object_164();

void init_std_Error_objects_int_System_object_12()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_164);
}
}   // namespace ns_init_std_Error_objects_int_System_object_163

// @f4 0x142b47030
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_162 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_161()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_162

// @f4 0x142b47040
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_162 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_162()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_162

// @f4 0x142b47050
namespace ns_init_std_Error_objects_int_Generic_object_160 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Generic_object_160();

void init_std_Error_objects_int_Generic_object_13()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_160);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_160

// @f4 0x142b47060
namespace ns_init_std_Error_objects_int_Iostream_object_160 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Iostream_object_160();

void init_std_Error_objects_int_Iostream_object_14()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_160);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_160

// @f4 0x142b47070
namespace ns_init_std_Error_objects_int_System_object_164 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_System_object_165();

void init_std_Error_objects_int_System_object_13()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_165);
}
}   // namespace ns_init_std_Error_objects_int_System_object_164

// @f4 0x142b47080
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_163 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_162()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_163

// @f4 0x142b47090
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_163 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_163()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_163

// @f4 0x142b470a0
namespace ns_init_std_Error_objects_int_Generic_object_161 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Generic_object_161();

void init_std_Error_objects_int_Generic_object_14()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_161);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_161

// @f4 0x142b470b0
namespace ns_init_std_Error_objects_int_Iostream_object_161 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Iostream_object_161();

void init_std_Error_objects_int_Iostream_object_15()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_161);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_161

// @f4 0x142b470c0
namespace ns_init_std_Error_objects_int_System_object_165 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_System_object_166();

void init_std_Error_objects_int_System_object_14()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_166);
}
}   // namespace ns_init_std_Error_objects_int_System_object_165

// @f4 0x142b470d0
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_164 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_163()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_164

// @f4 0x142b470e0
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_164 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_164()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_164

// @f4 0x142b470f0
namespace ns_init_std_Error_objects_int_Generic_object_162 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Generic_object_162();

void init_std_Error_objects_int_Generic_object_15()
{
    atexit_atonexit(atexit_std_Error_objects_int_Generic_object_162);
}
}   // namespace ns_init_std_Error_objects_int_Generic_object_162

// @f4 0x142b47100
namespace ns_init_std_Error_objects_int_Iostream_object_162 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_Iostream_object_162();

void init_std_Error_objects_int_Iostream_object_16()
{
    atexit_atonexit(atexit_std_Error_objects_int_Iostream_object_162);
}
}   // namespace ns_init_std_Error_objects_int_Iostream_object_162

// @f4 0x142b47110
namespace ns_init_std_Error_objects_int_System_object_166 {
void atexit_atonexit(void (*)());
void atexit_std_Error_objects_int_System_object_167();

void init_std_Error_objects_int_System_object_15()
{
    atexit_atonexit(atexit_std_Error_objects_int_System_object_167);
}
}   // namespace ns_init_std_Error_objects_int_System_object_166

// @f4 0x142b47120
namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_165 {
extern void* std_num_put_id_char;

void init_std_num_put_id_char_back_insert_iterator_basic_string_164()
{
    std_num_put_id_char = 0;
}
}   // namespace ns_init_std_num_put_id_char_back_insert_iterator_basic_string_165

// @f4 0x142b47130
namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_165 {
extern void* std_num_put_id_wchar_t;

void init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_165()
{
    std_num_put_id_wchar_t = 0;
}
}   // namespace ns_init_std_num_put_id_wchar_t_back_insert_iterator_basic_string_165

// @f4 0x142b47140
namespace ns_bnet_Allocator_ctor_caller_2 {
// The pool's allocator: a pair of callbacks, built and copied by out-of-line helpers.
namespace bnet_Allocator_ctor_uint64
{
    struct PoolCallbacks
    {
        PoolCallbacks(void* allocateFn, void* releaseFn);
        PoolCallbacks() {}
        ~PoolCallbacks() {}

        void* allocate;
        void* release;
    };
}
using bnet_Allocator_ctor_uint64::PoolCallbacks;

PoolCallbacks* bnet_Allocator_ctor(PoolCallbacks* dest, const PoolCallbacks& src);  // copies the pair

extern char bnet_impl_Memory_Allocate;
extern char bnet_impl_Memory_Deallocate;

namespace bnet
{
    namespace _impl
    {
        // src: RTTI (vtable ??_7IPool@_impl@bnet@@6B@): the pool interface.
        class IPool
        {
        public:
            virtual ~IPool();
        };

        // src: RTTI (vtable ??_7?$FixedPool@$0CIAAA@$02@_impl@bnet@@6B@): COUNT blocks of SIZE bytes.
        template <unsigned int SIZE, unsigned int COUNT>
        class FixedPool : public IPool
        {
        public:
            FixedPool(const PoolCallbacks& callbacks)
            {
                bnet_Allocator_ctor(&m_callbacks, callbacks);
                memset(&m_used, 0, sizeof(m_used));
                for (unsigned int i = 0; i < COUNT; ++i)
                    m_free[i] = m_blocks[i];
            }

            virtual void* Allocate();

            PoolCallbacks m_callbacks;          // +0x08
            unsigned char m_blocks[COUNT][SIZE]; // +0x18
            unsigned char* m_free[COUNT];       // +0x78018
            unsigned __int64 m_used;            // +0x78030
        };
    }
}

extern bnet::_impl::FixedPool<0x28000, 3> bnet_LegalDocumentContent_s_fixedPool;

void bnet_Allocator_ctor_caller_helper();  // atexit destructor of the pool

// src: reasoned. Static initializer of bnet's fixed 3 x 160 KB block pool.
void bnet_Allocator_ctor_caller_2()
{
    bnet_LegalDocumentContent_s_fixedPool.FixedPool<0x28000, 3>::FixedPool(PoolCallbacks(&bnet_impl_Memory_Allocate, &bnet_impl_Memory_Deallocate));
    atexit(bnet_Allocator_ctor_caller_helper);
}
}   // namespace ns_bnet_Allocator_ctor_caller_2

// @f4 0x142b474a0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptObjectBindPolicy {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptObjectBindPolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptObjectBindPolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptObjectBindPolicy()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptObjectBindPolicy, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptObjectBindPolicy);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptObjectBindPolicy

// @f4 0x142b474d0
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptObjectBindPolicy {
extern unsigned char str_empty[];
extern unsigned char sEmptyStateNameC_BSScriptObjectBindPolicy[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptObjectBindPolicy();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptObjectBindPolicy()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptObjectBindPolicy, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptObjectBindPolicy);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptObjectBindPolicy

// @f4 0x142b47500
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptObjectBindPolicy {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptObjectBindPolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptObjectBindPolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptObjectBindPolicy()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptObjectBindPolicy, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptObjectBindPolicy);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptObjectBindPolicy

// @f4 0x142b47530
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptObjectBindPolicy {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptObjectBindPolicy;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptObjectBindPolicy();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptObjectBindPolicy()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptObjectBindPolicy, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptObjectBindPolicy);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptObjectBindPolicy

// @f4 0x142b47560
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptObjectBindPolicy {
extern unsigned char str_empty[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptObjectBindPolicy[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptObjectBindPolicy();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptObjectBindPolicy()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptObjectBindPolicy, str_empty);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptObjectBindPolicy);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptObjectBindPolicy

// @f4 0x142c05f70
namespace ns_atexit_std_Error_objects_int_Iostream_object_105 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_105()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_105

// @f4 0x142c05f80
namespace ns_atexit_std_Error_objects_int_System_object_110 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_110()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_110

// @f4 0x142c05f90
namespace ns_atexit_std_Error_objects_int_Generic_object_106 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_106()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_106

// @f4 0x142c05fa0
namespace ns_atexit_std_Error_objects_int_Iostream_object_106 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_106()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_106

// @f4 0x142c05fb0
namespace ns_atexit_std_Error_objects_int_System_object_111 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_111()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_111

// @f4 0x142c05fc0
namespace ns_atexit_std_Error_objects_int_Generic_object_107 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_107()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_107

// @f4 0x142c05fd0
namespace ns_atexit_std_Error_objects_int_Iostream_object_107 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_107()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_107

// @f4 0x142c05fe0
namespace ns_atexit_std_Error_objects_int_System_object_112 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_112()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_112

// @f4 0x142c05ff0
namespace ns_atexit_std_Error_objects_int_Generic_object_108 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_108()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_108

// @f4 0x142c06000
namespace ns_atexit_std_Error_objects_int_Iostream_object_108 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_108()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_108

// @f4 0x142c06010
namespace ns_atexit_std_Error_objects_int_System_object_113 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_113()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_113

// @f4 0x142c06020
namespace ns_atexit_std_Error_objects_int_Generic_object_109 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_109()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_109

// @f4 0x142c06030
namespace ns_atexit_std_Error_objects_int_Iostream_object_109 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_109()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_109

// @f4 0x142c06040
namespace ns_atexit_std_Error_objects_int_System_object_114 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_114()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_114

// @f4 0x142c06050
namespace ns_atexit_std_Error_objects_int_Generic_object_110 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_110()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_110

// @f4 0x142c06060
namespace ns_atexit_std_Error_objects_int_Iostream_object_110 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_110()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_110

// @f4 0x142c06070
namespace ns_atexit_std_Error_objects_int_System_object_115 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_115()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_115

// @f4 0x142c06080
namespace ns_atexit_std_Error_objects_int_Generic_object_111 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_111()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_111

// @f4 0x142c06090
namespace ns_atexit_std_Error_objects_int_Iostream_object_111 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_111()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_111

// @f4 0x142c060a0
namespace ns_atexit_std_Error_objects_int_System_object_116 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_116()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_116

// @f4 0x142c060b0
namespace ns_atexit_std_Error_objects_int_Generic_object_112 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_112()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_112

// @f4 0x142c060c0
namespace ns_atexit_std_Error_objects_int_Iostream_object_112 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_112()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_112

// @f4 0x142c060d0
namespace ns_atexit_std_Error_objects_int_System_object_117 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_117()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_117

// @f4 0x142c060e0
namespace ns_atexit_std_Error_objects_int_Generic_object_113 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_113()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_113

// @f4 0x142c060f0
namespace ns_atexit_std_Error_objects_int_Iostream_object_113 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_113()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_113

// @f4 0x142c06100
namespace ns_atexit_std_Error_objects_int_System_object_118 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_118()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_118

// @f4 0x142c06110
namespace ns_atexit_std_Error_objects_int_Generic_object_114 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_114()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_114

// @f4 0x142c06120
namespace ns_atexit_std_Error_objects_int_Iostream_object_114 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_114()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_114

// @f4 0x142c06130
namespace ns_atexit_std_Error_objects_int_System_object_119 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_119()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_119

// @f4 0x142c06140
namespace ns_atexit_std_Error_objects_int_Generic_object_115 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_115()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_115

// @f4 0x142c06150
namespace ns_atexit_std_Error_objects_int_Iostream_object_115 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_115()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_115

// @f4 0x142c06160
namespace ns_atexit_std_Error_objects_int_System_object_120 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_120()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_120

// @f4 0x142c06170
namespace ns_atexit_std_Error_objects_int_Generic_object_116 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_116()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_116

// @f4 0x142c06180
namespace ns_atexit_std_Error_objects_int_Iostream_object_116 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_116()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_116

// @f4 0x142c06190
namespace ns_atexit_std_Error_objects_int_System_object_121 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_121()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_121

// @f4 0x142c061a0
namespace ns_atexit_std_Error_objects_int_Generic_object_117 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_117()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_117

// @f4 0x142c061b0
namespace ns_atexit_std_Error_objects_int_Iostream_object_117 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_117()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_117

// @f4 0x142c061c0
namespace ns_atexit_std_Error_objects_int_System_object_122 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_122()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_122

// @f4 0x142c061d0
namespace ns_atexit_std_Error_objects_int_Generic_object_118 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_118()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_118

// @f4 0x142c061e0
namespace ns_atexit_std_Error_objects_int_Iostream_object_118 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_118()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_118

// @f4 0x142c061f0
namespace ns_atexit_std_Error_objects_int_System_object_123 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_123()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_123

// @f4 0x142c06200
namespace ns_atexit_std_Error_objects_int_Generic_object_119 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_119()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_119

// @f4 0x142c06210
namespace ns_atexit_std_Error_objects_int_Iostream_object_119 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_119()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_119

// @f4 0x142c06220
namespace ns_atexit_std_Error_objects_int_System_object_124 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_124()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_124

// @f4 0x142c06230
namespace ns_atexit_std_Error_objects_int_Generic_object_120 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_120()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_120

// @f4 0x142c06240
namespace ns_atexit_std_Error_objects_int_Iostream_object_120 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_120()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_120

// @f4 0x142c06250
namespace ns_atexit_std_Error_objects_int_System_object_125 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_125()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_125

// @f4 0x142c067d0
namespace ns_atexit_std_Error_objects_int_Generic_object_121 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_121()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_121

// @f4 0x142c067e0
namespace ns_atexit_std_Error_objects_int_Iostream_object_121 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_121()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_121

// @f4 0x142c067f0
namespace ns_atexit_std_Error_objects_int_System_object_126 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_126()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_126

// @f4 0x142c06800
namespace ns_atexit_std_Error_objects_int_Generic_object_122 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_122()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_122

// @f4 0x142c06810
namespace ns_atexit_std_Error_objects_int_Iostream_object_122 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_122()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_122

// @f4 0x142c06820
namespace ns_atexit_std_Error_objects_int_System_object_127 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_127()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_127

// @f4 0x142c06830
namespace ns_atexit_std_Error_objects_int_Generic_object_123 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_123()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_123

// @f4 0x142c06840
namespace ns_atexit_std_Error_objects_int_Iostream_object_123 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_123()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_123

// @f4 0x142c06850
namespace ns_atexit_std_Error_objects_int_System_object_128 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_128()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_128

// @f4 0x142c06860
namespace ns_atexit_std_Error_objects_int_Generic_object_124 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_124()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_124

// @f4 0x142c06870
namespace ns_atexit_std_Error_objects_int_Iostream_object_124 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_124()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_124
