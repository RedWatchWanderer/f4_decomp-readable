// Functions of shared/tesforms/character/TESQuest in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <xmmintrin.h>

// @f4 0x1405f7040
namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Reserve {
struct SlotChunk
{
    void* slots[32];
    SlotChunk** next;
};

struct SlotPool;
SlotChunk* BSTObjectArenaScrapAlloc_Allocate(SlotPool* pool, size_t size);

// Hands out 8-byte slots from a chain of 0x100-byte chunks.
struct SlotPool
{
    uint64_t unk00;
    uint64_t unk08;
    SlotChunk** tailLink;
    SlotChunk* currentChunk;
    SlotChunk* freeChunks;
    void** cursor;
    SlotChunk* firstChunk;
    uint32_t slotCount;

    void** BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Reserve();
};

void** SlotPool::BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Reserve()
{
    if (!currentChunk || cursor == currentChunk->slots + 32)
    {
        SlotChunk* chunk = freeChunks;
        if (chunk)
        {
            freeChunks = (SlotChunk*)chunk->next;
        }
        else
        {
            chunk = BSTObjectArenaScrapAlloc_Allocate(this, sizeof(SlotChunk));
        }
        if (chunk)
        {
            chunk->next = 0;
            *tailLink = chunk;
            tailLink = (SlotChunk**)&chunk->next;
        }
        currentChunk = chunk;
        cursor = chunk->slots;
        if (!firstChunk)
            firstChunk = chunk;
    }
    void** slot = cursor;
    ++slotCount;
    cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_BGSQuestObjective_BSTObjectArenaScrapAlloc_32_Reserve

// @f4 0x1405f70d0
namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Reserve {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Reserve(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_BGSRefAlias_BSTObjectArenaScrapAlloc_128_Reserve

// @f4 0x1405f7160
namespace ns_FindRefConditionalStateData_Reset {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    inline void Clear()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

struct FindRefConditionalStateData
{
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    BSTArray<uint32_t> refsA; // 0xa0
    BSTArray<uint32_t> refsB; // 0xb8
    uint64_t unkD0;
    bool bFlagD8;
    bool bFlagD9;
    bool bFlagDA;
    bool bFlagDB;

    void Reset();
};

// src: PC_PDB_2019 0x1405f7160
void FindRefConditionalStateData::Reset()
{
    bFlagD9 = false;
    bFlagDA = false;
    bFlagD8 = false;
    bFlagDB = false;
    refsA.Clear();
    refsB.Clear();
}
}   // namespace ns_FindRefConditionalStateData_Reset

// @f4 0x1405f7450
namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 32);
}
}   // namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x1405f7490
namespace ns_BSTArray_SetAllocSize_TESQuest {
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215;  // BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator {
public:
    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmallArrayHeapAllocator<4>>
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArraySmall4 : BSTSmallArrayHeapAllocator<4>, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSPointerHandleTESObjectREFRBSUntypedPointerHandle215ArraySmall4::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4>> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 4  /* sizeof(BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>) */);
}
}   // namespace ns_BSTArray_SetAllocSize_TESQuest

// @f4 0x1405f7510
namespace ns_BSTScatterTableKernel_SetAt_TESQuest_4 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESQuest(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESQuest_4(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESQuest(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESQuest_4

// @f4 0x1405f7660
namespace ns_BSTScatterTableKernel_SetAt_TESQuest_5 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* BSTScatterTableKernel_GetNewEntry_TESQuest_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_TESQuest_5(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESQuest_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_TESQuest_5

// @f4 0x1405f77b0
namespace ns_BSTScatterTableKernel_SetAt_TESQuest_6 {
struct Item {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

extern "C" {
    Entry* BSTScatterTableKernel_GetNewEntry_TESQuest_3(void* table, Entry* entries);
}

struct Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert(Entry* entries, uint32_t hash, const Item& item);
};

bool Table::Insert(Entry* entries, uint32_t hash, const Item& item) {
    bool inserted = false;
    if (entries) {
        Entry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry), &item, sizeof(Item));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry* spare = BSTScatterTableKernel_GetNewEntry_TESQuest_3(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry), &item, sizeof(Item));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry), slot, sizeof(Entry));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry), &item, sizeof(Item));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESQuest_6

// @f4 0x1405f7910
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_TESQuest_TESQuest {
struct TreeNode {
    uint64_t keys[6];
    TreeNode* children[7];
    uint32_t keyCount;
};

struct TreeSplit {
    uint64_t key;
    TreeNode* right;
    TreeSplit() : right(0) {}
};

struct TreePosition {
    uint8_t* slot;
    uint32_t added;
    TreePosition(uint8_t* where) : slot(where), added(1) {}
};

struct Tree;
void* BSTObjectArenaScrapAlloc_Allocate(Tree* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_TESQuest(Tree* tree, TreeNode* node, uint32_t& splitNeeded,
                   TreeSplit& split, const uint64_t& key, const uint64_t& value,
                   TreePosition& position, bool replace);

struct Tree {
    uint64_t unk00;
    uint32_t count;
    uint32_t capacity;
    TreeNode* root;
    TreeNode* freeList;

    TreeNode* AllocNode() {
        TreeNode* node = freeList;
        if (node) {
            freeList = node->children[0];
        } else {
            node = (TreeNode*)BSTObjectArenaScrapAlloc_Allocate(this, 0x80);
            capacity += 6;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtIfNotPresentImpl_TESQuest_TESQuest(Tree* tree, const uint64_t& key, const uint64_t& value) {
    if (tree->root == 0) {
        TreeNode* first = tree->AllocNode();
        first->keyCount = 0;
        tree->root = first;
        first->children[0] = 0;
    }
    TreeNode* oldRoot = tree->root;
    TreeSplit split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    TreePosition position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_TESQuest(tree, oldRoot, splitNeeded, split, key, value, position, true);
    if (splitNeeded) {
        TreeNode* newRoot = tree->AllocNode();
        newRoot->keyCount = 1;
        newRoot->children[0] = oldRoot;
        newRoot->keys[0] = split.key;
        newRoot->children[1] = split.right;
        tree->root = newRoot;
    }
    tree->count += position.added;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_TESQuest_TESQuest

// @f4 0x1405f7a30
namespace ns_BSTScatterTableBase_SetAtImpl_BGSDialogueBranch_BSTArray_TESTopic_BSTArrayHeapAllocator {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESQuest(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESQuest(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSDialogueBranch_BSTArray_TESTopic_BSTArrayHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESQuest(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_TESQuest(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSDialogueBranch_BSTArray_TESTopic_BSTArrayHeapAllocator

// @f4 0x1405f7ac0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSBaseAlias_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_TESQuest_2(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_TESQuest_2(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSBaseAlias_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_TESQuest_2(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_TESQuest_2(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSBaseAlias_BSTArray_BGSBaseAlias_BSTArrayHeapAllocator

// @f4 0x1405f7b50
namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_TESFile {
struct Table {
    char header[0x20];
    void* entries;
};

bool BSTScatterTableKernel_SetAt_TESQuest_3(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void** slot);
void BSTScatterTableBase_Rehash_TESQuest_3(Table* table);

// Inserts a keyed value, growing the table until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_TESQuest_TESFile(Table* table, const uint64_t* key, void* value)
{
    void* slot;
    uint32_t hash = (uint32_t)(*key >> 3);
    while (!BSTScatterTableKernel_SetAt_TESQuest_3(table, table->entries, hash, key, value, &slot)) {
        BSTScatterTableBase_Rehash_TESQuest_3(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_TESQuest_TESFile

// @f4 0x1405f7c10
namespace ns_CheckRefAgainstConditionsFunc_SetEvalData {
struct Object;

struct Member8_Object
{
	char data[0x78];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
	unsigned __int64 u80;
	unsigned __int64 u88;
	unsigned int u90;
	unsigned char u94;
	unsigned char u95;
	unsigned char u96;
	unsigned char u97;
	unsigned char u98;
};

void ConditionCheckParams_InitFromForm(void*, unsigned __int64);

void CheckRefAgainstConditionsFunc_SetEvalData(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned char auiArg3, unsigned char auiArg4, unsigned char auiArg5, unsigned char auiArg6)
{
	apThis->u80 = auiArg1;
	apThis->u94 = (unsigned char)auiArg3;
	apThis->u95 = (unsigned char)((unsigned char)auiArg4);
	apThis->u96 = (unsigned char)((unsigned char)auiArg5);
	apThis->u97 = (unsigned char)((unsigned char)auiArg6);
	apThis->u90 = 0;
	apThis->u88 = 0;
	apThis->u98 = 0;
	ConditionCheckParams_InitFromForm(&apThis->k8, auiArg2);
}
}   // namespace ns_CheckRefAgainstConditionsFunc_SetEvalData

// @f4 0x1405f7c60
namespace ns_QUEST_STAGE_DATA_SetFlag {
// Reasoned: sets or clears flag bits in the byte at 0x2.
struct QUEST_STAGE_DATA_SetFlag_Object
{
    void QUEST_STAGE_DATA_SetFlag(uint8_t mask, bool on);

    uint8_t unk00[0x2];
    uint8_t flags; // 0x2
};

void QUEST_STAGE_DATA_SetFlag_Object::QUEST_STAGE_DATA_SetFlag(uint8_t mask, bool on)
{
    if (on)
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_QUEST_STAGE_DATA_SetFlag

// @f4 0x1405f7c70
namespace ns_BSTBTreePolicy_Node_SetFromAccum_TESQuest {
struct ValuePair
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Container
{
    uint64_t unknown000[1];
    uint8_t unknown008[0x28];
    uint64_t unknown030[1];
};

void BSTBTreePolicy_Node_SetFromAccum_TESQuest(Container* container, uint32_t index, const ValuePair* pair)
{
    uint64_t* slot = container->unknown000 + index;
    if (slot != nullptr)
    {
        *slot = pair->unknown000;
    }
    uint64_t value = pair->unknown008;
    ++index;
    container->unknown030[index] = value;
}
}   // namespace ns_BSTBTreePolicy_Node_SetFromAccum_TESQuest

// @f4 0x1405f7c90
namespace ns_TESQuestStageItem_SetHasLogEntry {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[22];
    bool value;
};

// Stores the incoming value into the object's field.
void TESQuestStageItem_SetHasLogEntry(Owner* p, bool value) { p->value = value; }
}   // namespace ns_TESQuestStageItem_SetHasLogEntry

// @f4 0x1405f7ca0
namespace ns_TESQuestStageItem_SetIndex {
// Stand-in for the owner class until include/ defines it.
struct Owner {
    uint8_t unknown0[21];
    bool value;
};

// Stores the incoming value into the object's field.
void TESQuestStageItem_SetIndex(Owner* p, bool value) { p->value = value; }
}   // namespace ns_TESQuestStageItem_SetIndex

// @f4 0x1405f7cb0
namespace ns_BGSBaseAlias_SetIsForcedFromAlias {
// src: REASONED sets or clears one field bit according to the requested state.
void SetDwordBitAt1CMask800(uint32_t* fields, bool enabled) {
    if (enabled) {
        fields[7] |= 0x800;
    } else {
        fields[7] &= ~0x800;
    }
}
}   // namespace ns_BGSBaseAlias_SetIsForcedFromAlias

// @f4 0x1405f7cd0
namespace ns_BSTBTreePolicy_Node_SetLeftEntryNode_TESQuest {
// The owning class is not identified yet: six 8-byte fields, then an inline
// array of 8-byte elements.
class Unk_Array
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30[1];

    void BSTBTreePolicy_Node_SetLeftEntryNode_TESQuest(uint32_t index, uint64_t value);
};

static_assert(offsetof(Unk_Array, unk30) == 0x30, "");

void Unk_Array::BSTBTreePolicy_Node_SetLeftEntryNode_TESQuest(uint32_t index, uint64_t value)
{
    unk30[index] = value;
}
}   // namespace ns_BSTBTreePolicy_Node_SetLeftEntryNode_TESQuest

// @f4 0x1405f7ce0
namespace ns_TESObjectREFR_SetLocationOnReferenceSimple_NiPoint3 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToD0And4ToD4And8ToD8(uint32_t* dest, const uint32_t* src) {
    dest[52] = src[0];
    dest[53] = src[1];
    dest[54] = src[2];
}
}   // namespace ns_TESObjectREFR_SetLocationOnReferenceSimple_NiPoint3

// @f4 0x1405f7d00
namespace ns_TESObjectREFR_SetLocationOnReferenceSimple_NiPoint3A {
class bhkCharRigidBodyControllerCinfo;

// src: RTTI (slot 1 of bhkCharRigidBodyControllerCinfo's vtable); the function's name is not known. Stores the 16-byte
// vector it is given at +0xD0.
void TESObjectREFR_SetLocationOnReferenceSimple(bhkCharRigidBodyControllerCinfo* object, const __m128* value)
{
    *reinterpret_cast<__m128*>(reinterpret_cast<char*>(object) + 0xD0) = *value;
}
}   // namespace ns_TESObjectREFR_SetLocationOnReferenceSimple_NiPoint3A

// @f4 0x1405f7d10
namespace ns_BGSBaseAlias_SetName {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSFixedString_operator_assign_BSFixedString(void*);

void BGSBaseAlias_SetName(Object* apArg1)
{
    BSFixedString_operator_assign_BSFixedString(&apArg1->m8);
}
}   // namespace ns_BGSBaseAlias_SetName

// @f4 0x1405f7d20
namespace ns_CheckRefAgainstConditionsFunc_SetOutputArray {
struct UnkObject {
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
    void* unk70;
};

void CheckRefAgainstConditionsFunc_SetOutputArray(UnkObject* self, void* value) {
    self->unk70 = value;
}
}   // namespace ns_CheckRefAgainstConditionsFunc_SetOutputArray

// @f4 0x1405f7d30
namespace ns_BGSQuestObjective_SetOwner {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void BGSQuestObjective_SetOwner(UnkObject* self, void* value) {
    self->unk08 = value;
}
}   // namespace ns_BGSQuestObjective_SetOwner

// @f4 0x1405f7d40
namespace ns_TESQuest_SetRepeatsConditions {
// TESQuest_SetRepeatsConditions: sets or clears flag 0x1000 of the 16-bit flags at +0xF4.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint32_t unkF0;  // F0
    uint16_t flags;  // F4

    void TESQuest_SetRepeatsConditions(bool a_set);
};

void Object::TESQuest_SetRepeatsConditions(bool a_set)
{
    if (a_set) {
        flags |= 0x1000;
    } else {
        flags &= ~0x1000;
    }
}
}   // namespace ns_TESQuest_SetRepeatsConditions

// @f4 0x1405f7d60
namespace ns_BSTBTreePolicy_Node_SetRightEntryNode_TESQuest {
void BSTBTreePolicy_Node_SetRightEntryNode_TESQuest(unsigned __int64* values, unsigned int index, unsigned __int64 value)
{
    values[static_cast<unsigned __int64>(index + 1u) + 6] = value;
}
}   // namespace ns_BSTBTreePolicy_Node_SetRightEntryNode_TESQuest

// @f4 0x1405f7d70
namespace ns_TESQuest_SetRunOnce {
// TESQuest_SetRunOnce: sets or clears flag 0x100 of the 16-bit flags at +0xF4.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint32_t unkF0;  // F0
    uint16_t flags;  // F4

    void TESQuest_SetRunOnce(bool a_set);
};

void Object::TESQuest_SetRunOnce(bool a_set)
{
    if (a_set) {
        flags |= 0x100;
    } else {
        flags &= ~0x100;
    }
}
}   // namespace ns_TESQuest_SetRunOnce

// @f4 0x1405f7d90
namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_SetSize(PointerArray* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace ns_BSTArray_BGSQuestInstanceText_BSTArrayHeapAllocator_SetSize

// @f4 0x1405f7e20
namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_SetSize {
struct Anonymous_namespace_UNLOADED_NPC_DATA;  // `anonymous_namespace'::UNLOADED_NPC_DATA
// BSTArrayHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSTArrayHeapAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<`anonymous_namespace'::UNLOADED_NPC_DATA, BSTArrayHeapAllocator>
struct Anonymous_namespace_UNLOADED_NPC_DATAArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
    // BSTArray::ConstructItems  // src: modding community (Buffout 4 PDB)
    void BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_ConstructDefaultItems(uint32_t start, uint32_t count);
};

// Sets the item count, growing the block when needed and constructing the new items (the items need no
// destructor); false when the block could not grow.
bool Anonymous_namespace_UNLOADED_NPC_DATAArray::SetSize(uint32_t newSize)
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
            result = BSTArrayHeapAllocator_Allocate(this, newSize, 32  /* sizeof(`anonymous_namespace'::UNLOADED_NPC_DATA) */);
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, 32  /* sizeof(`anonymous_namespace'::UNLOADED_NPC_DATA) */);
        }
        if (result) {
            BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_ConstructDefaultItems(size, newSize - size);
        }
    } else if (newSize >= size) {
        BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_ConstructDefaultItems(size, newSize - size);
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_UNLOADED_NPC_DATA_BSTArrayHeapAllocator_SetSize
