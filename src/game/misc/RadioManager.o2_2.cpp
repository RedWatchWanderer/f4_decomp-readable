// Functions of game/misc/RadioManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include <stddef.h>
#include "BSTArray.h"
#include <xmmintrin.h>
#include <new>
#include <intrin.h>

// @f4 0x140cc9000
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_3 {
// One slot of the table's entry array; free slots have a null next.
struct Entry {
    uint32_t key;
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t unk14;
    Entry* next;
};

// The four-word value stored in a slot.
struct Value {
    uint32_t word0;
    uint32_t word1;
    uint32_t word2;
    uint32_t word3;
};

// A hash table over an array of entries.
struct Table {
    uint32_t unk00;
    uint32_t slotCount;
    uint32_t count;
    uint32_t unk0c;
    Entry* end;
};

// Removes the entry for the key from the slot array and reports its value.
bool BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_3(Table* table, Entry* slots, uint32_t hash, const uint32_t* key, Value** value)
{
    bool found = false;
    if (slots)
    {
        uint64_t index = (table->slotCount - 1) & hash;
        Entry* entry = &slots[index];
        if (entry->next)
        {
            uint32_t wanted = *key;
            Entry* prev = 0;
            do
            {
                if (entry->key == wanted)
                {
                    found = true;
                    Value* target = *value;
                    target->word0 = entry->value0;
                    target->word1 = entry->value1;
                    target->word2 = entry->value2;
                    target->word3 = entry->value3;
                    Entry* moved = entry->next;
                    if (moved == table->end)
                    {
                        if (prev)
                            prev->next = table->end;
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), moved, sizeof(Entry));
                        moved->next = 0;
                    }
                    ++table->count;
                }
                else
                {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!found && entry != table->end);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_3

// @f4 0x140cc91b0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_5 {
struct HashBucketEntry {
    uint32_t key;
    uint32_t unk04;
    uint64_t unk08;
    HashBucketEntry* next;
};
struct HashBucketTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t itemCount;
    uint32_t unk0c;
    HashBucketEntry* end;
};
bool BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_5(HashBucketTable* table, HashBucketEntry* buckets,
                   uint32_t hash, const uint32_t* key)
{

    bool removed = false;
    if (buckets) {
        HashBucketEntry* entry = &buckets[hash & (table->bucketCount - 1)];
        if (entry->next) {
            uint32_t wanted = *key;
            HashBucketEntry* prev = nullptr;
            do {
                if (entry->key == wanted) goto found;
                prev = entry;
                entry = entry->next;
            } while (entry != table->end);
            goto notfound;
found:
            removed = true;

            if (entry->next == table->end) {
                if (prev) prev->next = table->end;
                entry->next = nullptr;
            } else {
                HashBucketEntry* next = entry->next;
                entry->next = nullptr;
                memcpy_s(entry, sizeof(HashBucketEntry), next, sizeof(HashBucketEntry));
                next->next = nullptr;
            }
            ++table->itemCount;
            goto done;
notfound:
done: ;

        }
    }
    return removed;

}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RadioManager_5

// @f4 0x140cc9280
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_b2753e73 {
struct SceneChannelHandles {
    uint32_t data[4];
};

namespace BSCRC32 {
    void GenerateCRC(uint32_t& outHash, uint32_t key, uint32_t seed);
}

extern "C" {
    int __fastcall lambda_b2753e73_operator_call(void* ctx, uint32_t* key, SceneChannelHandles* val, bool* removeFlag);
}

struct ScatterTableEntry {
    uint32_t key;
    SceneChannelHandles val;
    uint32_t pad;
    ScatterTableEntry* next;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterTableEntry* sentinel;
    uint64_t pad18;
    ScatterTableEntry* entries;

    // Iterates scatter-table entries with a visitor callback and erases flagged items.
    // src: PC_PDB_2019 0x140cc9280
    void ConditionalRemoveImpl(void* ctx);
};

void ScatterTable::ConditionalRemoveImpl(void* ctx) {
    ScatterTableEntry* cur = 0;
    ScatterTableEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    ScatterTableEntry* end2 = entries ? entries + capacity : 0;
    int cont = 1;
    __declspec(align(16)) SceneChannelHandles val;
    while (cur != end2 && cont == 1) {
        bool removeItem = false;
        val = cur->val;
        uint32_t key = cur->key;
        cont = lambda_b2753e73_operator_call(ctx, &key, &val, &removeItem);
        if (removeItem) {
            ScatterTableEntry* next = cur->next;
            if (next) {
                ScatterTableEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32::GenerateCRC(h, cur->key, 0);
                    ScatterTableEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_b2753e73

// @f4 0x140cc9420
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_140beac6 {
struct SceneChannel {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
};

struct OuterCtx {
    void* arg0;
};

struct SubCtx {
    void* arg0;
    bool* flagPtr;
    SceneChannel** chanPtr;
};

extern "C" {
extern uint8_t SceneChannelCache_2;
void __fastcall BSTScatterTableBase_ConditionalRemoveImpl_lambda_b2753e73(void* subTable, SubCtx* subCtx);
void __fastcall StaticObjectCache_SceneChannel_32_Release(void* cache, SceneChannel* chan);
void __fastcall BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct IterEntry {
    uint32_t key;
    uint32_t pad04;
    SceneChannel* val;
    IterEntry* next;
};

struct IterScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    IterEntry* sentinel;
    uint64_t pad18;
    IterEntry* entries;

    // Updates scene channels and releases and removes any that become empty.
    // src: PC_PDB_2019 0x140cc9420
    void PurgeEmptyChannels(OuterCtx* ctx);
};

void IterScatterTable::PurgeEmptyChannels(OuterCtx* ctx) {
    IterEntry* cur = 0;
    IterEntry* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    IterEntry* end2 = entries ? entries + capacity : 0;
    while (cur != end2) {
        SceneChannel* chan = cur->val;
        bool flag = false;
        SubCtx sub = { ctx->arg0, &flag, &chan };
        BSTScatterTableBase_ConditionalRemoveImpl_lambda_b2753e73(&chan->pad08, &sub);
        if (chan->capacity - chan->freeCount == 0) {
            StaticObjectCache_SceneChannel_32_Release(&SceneChannelCache_2, chan);
            IterEntry* next = cur->next;
            if (next) {
                IterEntry* toFree;
                if (next == sentinel) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&h, cur->key, 0);
                    IterEntry* bucket = &entries[h & (capacity - 1)];
                    if (bucket != cur) {
                        while (bucket->next != cur) {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->key = next->key;
                    cur->val = next->val;
                    cur->next = next->next;
                    if (next < cur) {
                        ++cur;
                    }
                    toFree = next;
                }
                toFree->next = 0;
                ++freeCount;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->next) {
                    go2 = false;
                } else {
                    ++cur;
                }
            }
        } else {
            do {
                ++cur;
            } while (cur < end && !cur->next);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_140beac6

// @f4 0x140cc96b0
namespace ns_BSTSetBase_CopyTo_RadioManager {
// 0x140742ec0: releases an array of small entries on "other" and then hands the
// repacked holder to a helper that works on the block at holder + 8.

struct Entry {
    void* first;
    void* second;
};

struct Holder {
    uint8_t pad00[0x08];
    uint32_t field08;
    uint32_t count;
    uint32_t field10;
    uint32_t field14;
    uint8_t pad18[0x10];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_float_float(void* left, void* right);
void BSTScatterTableBase_ForEachImpl_RadioManager(void* target, void* context);

void BSTSetBase_CopyTo_RadioManager(Holder* holder, Holder* other)
{
    if (holder == other)
        return;

    Entry* entry = other->entries;
    if (entry != 0) {
        uint32_t remaining = other->count;
        while (remaining != 0) {
            --remaining;
            if (entry->second != 0) {
                BSTScatterTableKernel_NoOpFunctor_float_float(entry, entry);
                entry->second = 0;
            }
            ++entry;
        }
    } else {
        other->count = 0;
    }

    uint32_t total = other->count;
    other->field10 = total;
    other->field14 = total;

    Holder* source = other;
    Holder** slot = &source;
    BSTScatterTableBase_ForEachImpl_RadioManager(&holder->field08, &slot);
}
}   // namespace ns_BSTSetBase_CopyTo_RadioManager

// @f4 0x140cc9750
namespace ns_Find_RadioManager {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_RadioManager(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_RadioManager

// @f4 0x140cc97a0
namespace ns_Find_RadioManager_2 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_RadioManager_2(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_RadioManager_2

// @f4 0x140cc97f0
namespace ns_Find_RadioManager_3 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_RadioManager_3(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_RadioManager_3

// @f4 0x140cc9840
namespace ns_Find_RadioManager_4 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_RadioManager_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_RadioManager_4

// @f4 0x140cc9890
namespace ns_Find_RadioManager_5 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_RadioManager_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_RadioManager_5

// @f4 0x140cc98e0
namespace ns_Find_RadioManager_6 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_RadioManager_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_RadioManager_6

// @f4 0x140cc9930
namespace ns_BSTSetBase_ForEach_RadioManager {
void BSTScatterTableBase_ForEachImpl_RadioManager(void* self, void** value);

void BSTSetBase_ForEach_RadioManager(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_RadioManager((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_RadioManager

// @f4 0x140cc9950
namespace ns_BSTSetBase_ForEach_lambda_11b8970e {
void BSTScatterTableBase_ForEachImpl_RadioManager_2(void* self, void** value);

void BSTSetBase_ForEach_lambda_11b8970e(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_RadioManager_2((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_11b8970e

// @f4 0x140cc99b0
namespace ns_BSTSetBase_ForEach_lambda_5013f851 {
void BSTScatterTableBase_ForEachImpl_RadioManager_3(void* self, void** value);

void BSTSetBase_ForEach_lambda_5013f851(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_RadioManager_3((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_5013f851

// @f4 0x140cc9a90
namespace ns_BSTSetBase_ForEach_lambda_16aee748 {
void BSTScatterTableBase_ForEachImpl_RadioManager_4(void* self, void** value);

void BSTSetBase_ForEach_lambda_16aee748(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_RadioManager_4((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_16aee748

// @f4 0x140cc9b20
namespace ns_BSTSetBase_ForEach_lambda_689284be {
void BSTScatterTableBase_ForEachImpl_RadioManager_5(void* self, void** value);

void BSTSetBase_ForEach_lambda_689284be(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_RadioManager_5((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_689284be

// @f4 0x140cc9b70
namespace ns_BSTSetBase_ForEach_lambda_fccf3dca {
void BSTScatterTableBase_ForEachImpl_RadioManager_6(void* self, void** value);

void BSTSetBase_ForEach_lambda_fccf3dca(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_RadioManager_6((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_fccf3dca

// @f4 0x140cc9b90
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_626279af {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int lambda_626279af_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_lambda_626279af(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = lambda_626279af_operator_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_626279af

// @f4 0x140cc9c30
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_298336ac {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int lambda_298336ac_operator_call(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int BSTScatterTableBase_ForEachImpl_lambda_298336ac(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = lambda_298336ac_operator_call(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_298336ac

// @f4 0x140cc9ce0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_de7ced7b {
// Subtracts the current delta from the value of every used entry in the table.

struct SlotTarget
{
    void* f00; void* f08; void* f10; void* f18;
    void* f20; void* f28; float value;
};

struct SlotEntry
{
    void* key;              // 0x00
    SlotTarget* target;     // 0x08
    void* used;             // 0x10
};

struct SlotTable
{
    unsigned int capacity;  // 0x00
    unsigned int count;     // 0x04
    void* f08; void* f10; void* f18;
    SlotEntry* entries;     // 0x20
};

static bool IsFree(const SlotEntry* cur, const SlotEntry* end)
{
    return cur < end && cur->used == 0;
}

void BSTScatterTableBase_ForEachImpl_lambda_de7ced7b(SlotTable* table, const float* const* amount)
{
    SlotEntry* end = nullptr;
    SlotEntry* entry = nullptr;
    SlotEntry* limit = nullptr;

    if (table->entries)
    {
        limit = table->entries + table->count;
        entry = table->entries;
        while (IsFree(entry, limit))
            ++entry;
    }

    if (table->entries)
        end = table->entries + table->count;

    if (entry == end)
        return;

    const float* delta = *amount;
    do
    {
        entry->target->value -= *delta;
        do
        {
            ++entry;
        } while (entry < limit && entry->used == 0);
    } while (entry != end);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_de7ced7b

// @f4 0x140cc9d60
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4d1281f6 {
extern "C" int lambda_4d1281f6_operator_call(void* argument, uint32_t* id, void* value);

#pragma pack(push, 4)
// The four-component payload.
// src: reasoned name
struct Vec4 {
    float x, y, z, w;
};

// One node: an id, a 16-byte value and the marker that ends a run.
// src: reasoned name
struct Node {
    uint32_t id;      // +0x00
    Vec4 value;       // +0x04
    uint32_t unknown; // +0x14
    void* endMark;    // +0x18
};

// The list: a 32-bit count at +0x04 and the node array at +0x20.
// src: reasoned name
struct NodeList {
    char pad0[4];
    uint32_t count;  // +0x04
    char pad8[0x18];
    Node* data;  // +0x20
};
#pragma pack(pop)

// Feeds every marked node to the callback until it stops accepting.
// src: reasoned name
void ProcessNodes(NodeList* list, void* argument)
{
    Node* data = list->data;
    Node* node = NULL;
    Node* end = NULL;
    if (data != NULL) {
        end = data + list->count;
        node = data;
        for (;;) {
            bool stop = node >= end || node->endMark != NULL;
            if (stop)
                break;
            ++node;
        }
    }
    Node* limit = NULL;
    if (data != NULL)
        limit = data + list->count;

    int keepGoing = 1;
    if (node == limit)
        return;
    do {
        if (keepGoing != 1)
            break;
        __m128 value;
        memcpy(&value, &node->value, sizeof(value));
        uint32_t id = node->id;
        keepGoing = lambda_4d1281f6_operator_call(argument, &id, &value);
        do {
            ++node;
            if (node >= end)
                break;
        } while (node->endMark == NULL);
    } while (node != limit);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4d1281f6

// @f4 0x140cc9fd0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_593b10fd {
extern "C" {
    void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, int seed);
    void StaticObjectCache_SceneChannel_32_Release(void* mgr, void* val);
    extern char SceneChannelCache_2[];
}

struct InnerEntry {
    uint32_t key;
    uint32_t pad04;
    void* val;
    InnerEntry* next;
};

struct InnerTable {
    uint8_t pad00[0x0c];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad14;
    InnerEntry* sentinel;
    uint64_t pad20;
    InnerEntry* entries;

    bool Remove(const uint32_t& key, void*& outVal) {
        uint32_t h;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&h, key, 0);
        InnerEntry* pEntries = entries;
        if (!pEntries) {
            return false;
        }
        InnerEntry* cur = &pEntries[(capacity - 1) & h];
        if (!cur->next) {
            return false;
        }
        uint32_t k = key;
        InnerEntry* prev = 0;
        do {
            if (cur->key == k) {
                InnerEntry* next = cur->next;
                InnerEntry* sent = sentinel;
                outVal = cur->val;
                if (next == sent) {
                    if (prev) {
                        prev->next = sent;
                    }
                    cur->next = 0;
                } else {
                    cur->next = 0;
                    memcpy_s(cur, sizeof(InnerEntry), next, sizeof(InnerEntry));
                    next->next = 0;
                }
                ++freeCount;
                return true;
            }
            prev = cur;
            cur = cur->next;
        } while (cur != sentinel);
        return false;
    }
};

struct OuterEntry {
    uint64_t key;
    InnerTable* val;
    OuterEntry* next;
};

struct KeyWrap {
    const uint32_t* pKey;
};

struct OuterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint64_t pad08[3];
    OuterEntry* entries;

    void RemoveFromAllInner(KeyWrap* wrap);
};

// Iterates outer scatter-table entries, removes *wrap->pKey from each inner table, and releases removed values.
// src: reasoned name
void OuterTable::RemoveFromAllInner(KeyWrap* wrap) {
    OuterEntry* cur = NULL;
    OuterEntry* end = NULL;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    OuterEntry* end2 = entries ? entries + capacity : NULL;
    while (cur != end2) {
        void* removed = NULL;
        if (cur->val->Remove(*wrap->pKey, removed)) {
            StaticObjectCache_SceneChannel_32_Release(SceneChannelCache_2, removed);
        }
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_593b10fd

// @f4 0x140cca120
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a8e809a9 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int lambda_a8e809a9_operator_call(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int BSTScatterTableBase_ForEachImpl_lambda_a8e809a9(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = lambda_a8e809a9_operator_call(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a8e809a9

// @f4 0x140cca1d0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5df70e84 {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int lambda_5df70e84_operator_call(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int BSTScatterTableBase_ForEachImpl_lambda_5df70e84(VisitArray* list, void* context)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = lambda_5df70e84_operator_call(context, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5df70e84

// @f4 0x140cca270
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5d8f05d7 {
// src: PC_PDB_2019 0x140cca270

struct Entry {
    uint64_t key;
    void* val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

struct Visitor {
    void** f00;
    void** out;
};

extern "C" bool __fastcall ReceiverData_ActivelyReceives(void* v, void* arg);

void BSTScatterTableBase_ForEachImpl_lambda_5d8f05d7(Table* table, Visitor* vis) {
    Iter it = table->Begin();
    Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        void* v = it.cur->val;
        if (ReceiverData_ActivelyReceives(v, *vis->f00)) {
            *vis->out = v;
        }
        cont = (*vis->out == 0);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_5d8f05d7

// @f4 0x140cca340
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_cfe156ac {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int lambda_cfe156ac_operator_call(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int BSTScatterTableBase_ForEachImpl_lambda_cfe156ac(VisitArray* list, void* context)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = lambda_cfe156ac_operator_call(context, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_cfe156ac

// @f4 0x140cca3e0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2b1b7881 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int lambda_2b1b7881_operator_call(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int BSTScatterTableBase_ForEachImpl_lambda_2b1b7881(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = lambda_2b1b7881_operator_call(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_2b1b7881

// @f4 0x140cca490
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d6be22a3 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int lambda_d6be22a3_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_lambda_d6be22a3(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = lambda_d6be22a3_operator_call(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d6be22a3

// @f4 0x140cca530
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8f3db67f {
struct TableValue;

struct ValueOwner
{
    bool ReceiverData_ActivelyReceives(TableValue* value);
    bool SyncToTransmitter_ReceiverData_TransmitterData(TableValue* value);
};

struct TableEntry
{
    uint64_t key;        // 00
    TableValue* value;   // 08
    TableEntry* next;    // 10
};

struct ChangeVisitor
{
    ValueOwner* owner;  // 00
    bool* changed;      // 08

    void operator()(TableValue* value) const
    {
        if (owner->ReceiverData_ActivelyReceives(value))
            *changed = owner->SyncToTransmitter_ReceiverData_TransmitterData(value) || *changed;
    }
};

struct ValueTable
{
    struct iterator
    {
        TableEntry* entry;
        TableEntry* last;

        iterator() : entry(0), last(0) {}
        // Advances to the first occupied entry.
        void SkipEmpty()
        {
            bool found = false;
            while (!found && entry < last)
            {
                if (entry->next)
                    found = true;
                else
                    ++entry;
            }
        }
        explicit iterator(TableEntry* end) : entry(end), last(end) {}
        iterator& operator++()
        {
            do
                ++entry;
            while (entry < last && !entry->next);
            return *this;
        }
        bool operator!=(const iterator& other) const { return entry != other.entry; }
        TableEntry& operator*() const { return *entry; }
    };

    uint32_t unk00;          // 00
    uint32_t capacity;       // 04
    uint8_t unk08[0x18];     // 08
    TableEntry* entries;     // 20

    iterator begin()
    {
        iterator it;
        if (entries)
        {
            it.entry = entries;
            it.last = entries + capacity;
            it.SkipEmpty();
        }
        return it;
    }
    iterator end() { return iterator(entries ? entries + capacity : 0); }

    void BSTScatterTableBase_ForEachImpl_lambda_8f3db67f(const ChangeVisitor& visitor);
};

// Runs the visitor on the value of every occupied entry.
void ValueTable::BSTScatterTableBase_ForEachImpl_lambda_8f3db67f(const ChangeVisitor& visitor)
{
    for (TableEntry& entry : *this)
        visitor(entry.value);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8f3db67f

// @f4 0x140cca610
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a6ab018d {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int lambda_a6ab018d_operator_call(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int BSTScatterTableBase_ForEachImpl_lambda_a6ab018d(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = lambda_a6ab018d_operator_call(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a6ab018d

// @f4 0x140cca6c0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a8793249 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int lambda_a8793249_operator_call(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int BSTScatterTableBase_ForEachImpl_lambda_a8793249(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = lambda_a8793249_operator_call(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a8793249

// @f4 0x140cca770
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4eb2a017 {
// addr: 0x140cca770
// src: reasoned from PC_PDB_2019 0x140cca770

class BSScrapArrayAllocator;

struct ReceiveEntry
{   static bool IsUnused(const ReceiveEntry* cur, const ReceiveEntry* last) { return cur < last && cur->link == nullptr; }
    void* reserved;
    void* receiver;
    void* link;
};

struct ReceiveQueue {
    uint8_t reserved0[4];
    uint32_t count;
    uint8_t reserved1[0x18];
    ReceiveEntry* entries;
};

struct ReceiverPtrArray {
    void* reserved;
    void* data;
    uint32_t capacity;
    uint32_t pad;
    BSTArrayBase base;
};

struct ReceiveContext {
    void* query;
    ReceiverPtrArray* receivers;
};

extern char BSTArrayBase_IAllocatorFunctor_vftable[];

bool ReceiverData_ActivelyReceives(void* receiver, void* query);

void BSTScatterTableBase_ForEachImpl_lambda_4eb2a017(ReceiveQueue* queue, ReceiveContext* context)
{
    ReceiveEntry* begin = queue->entries;
    ReceiveEntry* end = nullptr;
    ReceiveEntry* it = nullptr;
    ReceiveEntry* scanEnd = nullptr;
    if (begin) {
        it = begin;
        scanEnd = begin + queue->count;
        while (ReceiveEntry::IsUnused(it, scanEnd))
            ++it;
    }
    if (queue->entries)
        end = queue->entries + queue->count;
    while (it != end) {
        void* receiver = it->receiver;
        if (ReceiverData_ActivelyReceives(receiver, context->query)) {
            ReceiverPtrArray* array = context->receivers;
            uint32_t cap = array->capacity;
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(array));
            uint32_t index = array->base.AddUninitialized(functor, cap, sizeof(void*));
            *reinterpret_cast<void**>(&functor) = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xFFFFFFFF) {
                void** slot = static_cast<void**>(array->data) + index;
                if (slot)
                    *slot = receiver;
            }
        }
        do {
            ++it;
        } while (it < scanEnd && it->link == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4eb2a017

// @f4 0x140cca880
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a048067f {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int lambda_a048067f_operator_call(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int BSTScatterTableBase_ForEachImpl_lambda_a048067f(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = lambda_a048067f_operator_call(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a048067f

// @f4 0x140cca930
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d5b93287 {
// One 24-byte slot of the entry array. A null link marks a free slot.
struct VisitEntry {
    uint64_t kind;
    void*    payload;
    uint64_t link;
};

struct VisitArray {
    uint32_t objectId;
    uint32_t count;
    uint64_t reserved[3];
    VisitEntry* entries;
};

int lambda_d5b93287_operator_call(void* context, void* out, void* payload);

static bool IsEmpty(const VisitEntry* cur, const VisitEntry* end)
{
    return cur < end && cur->link == 0;
}

int BSTScatterTableBase_ForEachImpl_lambda_d5b93287(VisitArray* list, void* context)
{
    VisitEntry* it = 0;
    VisitEntry* last = 0;

    if (list->entries != 0)
    {
        it = list->entries;
        last = list->entries + list->count;

        while (IsEmpty(it, last))
            ++it;
    }

    VisitEntry* end = list->entries != 0 ? list->entries + list->count : 0;

    int result = 1;
    while (it != end && result == 1)
    {
        uint64_t out;
        result = lambda_d5b93287_operator_call(context, &out, it->payload);

        do
        {
            ++it;
        } while (it < last && it->link == 0);
    }

    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_d5b93287

// @f4 0x140cca9d0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_27f8f9c3 {
struct EntryValue {
    float data[4];
};

struct InnerMap;

struct InnerEntry {
    int key;
    EntryValue value;
    InnerEntry* next;
};

struct OuterEntry {
    uint64_t key;
    InnerMap* value;
    OuterEntry* next;
};

template <class Entry>
static bool IsEmptySlot(const Entry* cur, const Entry* last)
{
    return cur < last && cur->next == 0;
}

template <class Entry>
class SlotIterator {
public:
    SlotIterator(Entry* cur, Entry* last) : m_cur(cur), m_last(last) {}
    bool operator!=(const SlotIterator& other) const { return m_cur != other.m_cur; }
    Entry& operator*() const { return *m_cur; }
    SlotIterator& operator++()
    {
        do {
            ++m_cur;
        } while (IsEmptySlot(m_cur, m_last));
        return *this;
    }
    Entry* m_cur;
    Entry* m_last;
};

template <class Entry>
struct HashMap {
    uint8_t pad00[4];
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;

    SlotIterator<Entry> begin()
    {
        Entry* first = 0;
        Entry* last = 0;
        if (entries) {
            first = entries;
            last = entries + capacity;
            while (IsEmptySlot(first, last))
                ++first;
        }
        return SlotIterator<Entry>(first, last);
    }
    SlotIterator<Entry> end()
    {
        Entry* last;
        if (entries)
            last = entries + capacity;
        else
            last = 0;
        return SlotIterator<Entry>(last, last);
    }
};

struct InnerMap {
    uint8_t pad00[8];
    HashMap<InnerEntry> map;
};

struct VisitorState {
    void* pFirst;
    void* pSecond;
};

struct InnerVisitor {
    void* pFirst;
    void* pSecond;
    InnerMap** ppInner;
};

int lambda_4d1281f6_operator_call(const InnerVisitor& aVisitor, int& arKey, __m128 aValue);

void BSTScatterTableBase_ForEachImpl_lambda_27f8f9c3(HashMap<OuterEntry>& arMap, const VisitorState& arState)
{
    for (OuterEntry& rOuter : arMap) {
        InnerMap* pInner = rOuter.value;
        InnerVisitor visitor = { arState.pFirst, arState.pSecond, &pInner };
        SlotIterator<InnerEntry> it = pInner->map.begin();
        SlotIterator<InnerEntry> last = pInner->map.end();
        int eResult = 1;
        for (; it != last; ++it) {
            if (eResult != 1)
                break;
            int iKey = (*it).key;
            eResult = lambda_4d1281f6_operator_call(visitor, iKey, _mm_loadu_ps((*it).value.data));
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_27f8f9c3

// @f4 0x140ccab50
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b575ef25 {
struct Entry {
    uint32_t key;
    void* value;
    void* link;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint8_t field_08[0x18];
    Entry* entries;
};

struct Key {
    uint32_t id;
};

extern int lambda_b575ef25_operator_call(void* visitor, Key* key, void* value);

static inline bool IsEmpty(const Entry* current, const Entry* end)
{
    return current < end && current->link == 0;
}

// Visits every occupied entry of the table until the visitor returns anything but 1.
int BSTScatterTableBase_ForEachImpl_lambda_b575ef25(Table* table, void* visitor)
{
    Entry* last = 0;
    Entry* current = last;
    Entry* end = last;
    if (table->entries) {
        current = table->entries;
        end = current + table->count;
        while (IsEmpty(current, end))
            ++current;
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (current != last && result == 1) {
        Key key;
        key.id = current->key;
        result = lambda_b575ef25_operator_call(visitor, &key, current->value);
        do {
            ++current;
        } while (current < end && current->link == 0);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b575ef25

// @f4 0x140ccac00
namespace ns_BSTScatterTableBase_ForEachImpl_RadioManager {
struct Entry {
    uint32_t key;
    uint32_t field_4;
    void* value;
};

struct Table {
    uint32_t field_0;
    uint32_t bucket_count;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

static bool IsEmpty(const Entry* entry, const Entry* scan_end) { return entry < scan_end && entry->value == nullptr; }

struct Sub {
    uint64_t field_0;
    uint64_t field_8;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
};

struct Node {
    uint64_t field_0;
    Sub sub;
};

struct Holder {
    Node* node;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(int* result, uint32_t key, int flag);
bool BSTScatterTableKernel_SetAt_RadioManager_3(Sub* sub, uint64_t field, int index, Entry* entry, Entry* entry_copy, uint8_t* out);
void BSTScatterTableBase_Rehash_RadioManager_3(Sub* sub);

// Walks the occupied entries of a table and retries a step for each one until it succeeds.
void BSTScatterTableBase_ForEachImpl_RadioManager(Table* table, Holder* const& holder) {
    Entry* entry = nullptr;
    Entry* scan_end = nullptr;
    if (table->entries != nullptr) {
        entry = table->entries;
        scan_end = table->entries + table->bucket_count;
        while (IsEmpty(entry, scan_end))
            ++entry;
    }
    Entry* end = nullptr;
    if (table->entries != nullptr) {
        end = table->entries + table->bucket_count;
    }
    while (entry != end) {
        Sub* sub = &holder->node->sub;
        int slot;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&slot, entry->key, 0);
        int index = slot;
        uint8_t out;
        while (!BSTScatterTableKernel_SetAt_RadioManager_3(sub, sub->field_20, index, entry, entry, &out)) {
            BSTScatterTableBase_Rehash_RadioManager_3(sub);
        }
        do {
            ++entry;
        } while (entry < scan_end && entry->value == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_RadioManager

// @f4 0x140ccad10
namespace ns_BSTScatterTableBase_ForEachImpl_RadioManager_2 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: RTTI
class TESObjectREFR;

// A handle to a game object: an index and a use count in 32 bits.  src: modding community (CommonLibF4); layout src:
// reasoned
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of one type.  src: modding community (CommonLibF4)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    bool operator==(const BSPointerHandle& other) const { return untyped.handle == other.untyped.handle; }

    Handle untyped;
};


// A hash table: a set of reference handles.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ReferenceSet {
public:
    struct Entry {
        BSPointerHandle<TESObjectREFR> key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<2  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_RadioManager_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_11b8970e0ab5f4dae8c401eabbfe8380_: the work done on each reference (its type has no name in C++).
struct Work11b8970e {
    // _lambda_11b8970e0ab5f4dae8c401eabbfe8380_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_11b8970e_operator_call(BSPointerHandle<TESObjectREFR> handle) const;

    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> handle) const { return lambda_11b8970e_operator_call(handle); }
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ReferenceSet::BSTScatterTableBase_ForEachImpl_RadioManager_2<SetForEachConstShimFunctor<Work11b8970e>>(SetForEachConstShimFunctor<Work11b8970e>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_RadioManager_2

// @f4 0x140ccaeb0
namespace ns_BSTScatterTableBase_ForEachImpl_RadioManager_4 {
// addr: 0x140ccaeb0
// src: reasoned from PC_PDB_2019 0x140ccaeb0 (BSTScatterTableBase ForEachImpl, RadioManager)
// Visits the used slots of a set of reference handles and applies a
// const shim functor that stops once a transmitter detects the player.


struct Handle
{
    unsigned int uiBits;
    bool operator==(const Handle& aRhs) const { return uiBits == aRhs.uiBits; }
};

struct HandleEntry
{
    static bool IsSlotUnused(const HandleEntry* apEntry, const HandleEntry* apEnd) { return apEntry < apEnd && apEntry->pNext == nullptr; }
    Handle hHandle;         // +0x00
    unsigned int uiPad04;             // +0x04
    HandleEntry* pNext;     // +0x08
};

struct TransmitterData
{
    unsigned char pad[0x3e];
    bool bPlayerDetected;             // +0x3E
};

struct TransmitterMap
{
    bool BSTScatterTableBase_GetAtImpl_RadioManager_4(const Handle& aKey, TransmitterData*& arData) const;
};

extern TransmitterMap TransmitterMap_at_8;

struct Lambda
{
    bool& rDetected;
    const Handle& rQueryHandle;
    TransmitterData*& rpData;

    int operator()(const Handle& aHandle) const
    {
        Handle hKey = aHandle;
        rDetected = !(hKey == rQueryHandle)
            && TransmitterMap_at_8.BSTScatterTableBase_GetAtImpl_RadioManager_4(hKey, rpData)
            && rpData->bPlayerDetected;
        return !rDetected;
    }
};

struct ShimFunctor
{
    Lambda* pLambda;

    int operator()(const HandleEntry& aEntry) const
    {
        return (*pLambda)(aEntry.hHandle);
    }
};

struct HandleTable
{
    unsigned int uiPad00;             // +0x00
    unsigned int uiSize;              // +0x04
    unsigned int uiFree;              // +0x08
    unsigned int uiGood;              // +0x0C
    void* pEOL;                       // +0x10
    void* pAllocPad;                  // +0x18
    const HandleEntry* pTable; // +0x20

    void BSTScatterTableBase_ForEachImpl_RadioManager_4(ShimFunctor& aFunctor) const;
};

void HandleTable::BSTScatterTableBase_ForEachImpl_RadioManager_4(ShimFunctor& aFunctor) const
{
    const HandleEntry* pEntry = nullptr;
    const HandleEntry* pEnd = nullptr;
    if (pTable)
    {
        pEntry = pTable;
        pEnd = pTable + uiSize;
        while (HandleEntry::IsSlotUnused(pEntry, pEnd))
            ++pEntry;
    }
    const HandleEntry* pLast = pTable ? pTable + uiSize : nullptr;
    int eResult = 1;
    while (pEntry != pLast && eResult == 1)
    {
        eResult = aFunctor(*pEntry);
        do
        {
            ++pEntry;
        } while (pEntry < pEnd && !pEntry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_RadioManager_4

// @f4 0x140ccafa0
namespace ns_BSTScatterTableBase_ForEachImpl_RadioManager_5 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// src: RTTI
class TESObjectREFR;

// A handle to a game object: an index and a use count in 32 bits.  src: modding community (CommonLibF4); layout src:
// reasoned
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : handle(other.handle) {}

    uint32_t handle;
};

// A handle to an object of one type.  src: modding community (CommonLibF4)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : untyped(other.untyped) {}

    bool operator==(const BSPointerHandle& other) const { return untyped.handle == other.untyped.handle; }

    Handle untyped;
};


// A hash table: a set of reference handles.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class ReferenceSet {
public:
    struct Entry {
        BSPointerHandle<TESObjectREFR> key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<2  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_RadioManager_5(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_689284be504bbd642c9dafbdc451cec8_: the work done on each reference (its type has no name in C++).
struct Work689284be {
    // _lambda_689284be504bbd642c9dafbdc451cec8_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_689284be_operator_call(BSPointerHandle<TESObjectREFR> handle) const;

    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> handle) const { return lambda_689284be_operator_call(handle); }
};

// BSTSetBase<...>::SetForEachConstShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachConstShimFunctor {
    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR> const& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void ReferenceSet::BSTScatterTableBase_ForEachImpl_RadioManager_5<SetForEachConstShimFunctor<Work689284be>>(SetForEachConstShimFunctor<Work689284be>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_RadioManager_5

// @f4 0x140ccb050
namespace ns_BSTScatterTableBase_ForEachImpl_RadioManager_6 {
struct BGSSaveGameBuffer
{
    char reserved0[8];
    char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiBufferPosition;
};

struct ScatterEntry
{
    float Item;
    float Value;
    ScatterEntry* pNext;
};

struct ScatterTable
{
    char reserved0[4];
    unsigned int uiSize;
    char reserved1[0x18];
    ScatterEntry* pTable;
};

struct SaveFunctor
{
    BGSSaveGameBuffer** ppSaveGameBuffer;
};

struct ForEachFunctor
{
    SaveFunctor* pFunctor;
};

extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buffer, unsigned int newSize);

static bool IsEmpty(const ScatterEntry* cur, const ScatterEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

void BSTScatterTableBase_ForEachImpl_RadioManager_6(ScatterTable* self, const ForEachFunctor* aFunctor)
{
    ScatterEntry* pTable = self->pTable;
    ScatterEntry* end = nullptr;
    ScatterEntry* entry = nullptr;
    ScatterEntry* last = nullptr;

    if (pTable != nullptr)
    {
        entry = pTable;
        last = pTable + self->uiSize;
        while (IsEmpty(entry, last))
            ++entry;
    }

    if (self->pTable != nullptr)
        end = pTable + self->uiSize;

    while (entry != end)
    {
        __m128 vItem = _mm_load_ss(&entry->Item);
        float item;
        _mm_store_ss(&item, vItem);
        BGSSaveGameBuffer* buffer = *aFunctor->pFunctor->ppSaveGameBuffer;
        unsigned int newPosition = buffer->uiBufferPosition + 4;
        if (newPosition > buffer->uiBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
        float finalItem = _mm_cvtss_f32(vItem);
        *reinterpret_cast<float*>(buffer->pBuffer + buffer->uiBufferPosition) = finalItem;
        buffer->uiBufferPosition = newPosition;

        do
            ++entry;
        while (entry < last && entry->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_RadioManager_6

// @f4 0x140ccb130
namespace ns_ForEachTransmitterOnFreq_lambda_0eebc84f {
// The registry.  src: reasoned name
extern "C" void* TransmitterMap_at_8;

// The registry iteration.  src: traced callee
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_b575ef25(void* a1, void* a2);

// The callback arguments.  src: reasoned name
struct CallbackArgs {
    void* m_pValue;    // +0x00
    void* m_pResult;   // +0x08
    void* m_pContext;  // +0x10
};

// Runs the registry once and returns the callback's result.  src: reasoned name
int ForEachTransmitterOnFreq_lambda_0eebc84f(float value, void* context, void* unused)
{
    int result = 1;
    CallbackArgs args;
    args.m_pValue = &value;
    args.m_pResult = &result;
    args.m_pContext = context;

    BSTScatterTableBase_ForEachImpl_lambda_b575ef25(&TransmitterMap_at_8, &args);
    return result;
}
}   // namespace ns_ForEachTransmitterOnFreq_lambda_0eebc84f

// @f4 0x140ccb1f0
namespace ns_BSTScatterTableKernel_GetAt_RadioManager {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_RadioManager(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager

// @f4 0x140ccb260
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_2 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_RadioManager_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_2

// @f4 0x140ccb2d0
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_3 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_RadioManager_3(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_3

// @f4 0x140ccb340
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_4 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_RadioManager_4(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_4

// @f4 0x140ccb3b0
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_5 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_RadioManager_5(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_5

// @f4 0x140ccb490
namespace ns_BSTScatterTableKernel_GetAt_RadioManager_6 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_RadioManager_6(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_RadioManager_6

// @f4 0x140ccb4f0
namespace ns_IsInArray_RadioManager {
// The same machine code as IsInArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>,BSTArrayHeapAllocator,BSTEventSink<MovementMessageUpdateRequestImmediate>*>(BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTArrayHeapAllocator>&,BSTEventSink<MovementMessageUpdateRequestImmediate>*&,ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*,BSTEventSink<MovementMessageUpdateRequestImmediate>*>&) (0x14001d910); the declarations below are named after that copy's types.

struct BSTEventSinkMovementMessageUpdateRequestImmediate;  // BSTEventSink<MovementMessageUpdateRequestImmediate>

// BSTArray<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTArrayHeapAllocator>
struct BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<MovementMessageUpdateRequestImmediate>*, BSTEventSink<MovementMessageUpdateRequestImmediate>*>: tells whether two items are the same.
struct BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor {
    bool operator()(const BSTEventSinkMovementMessageUpdateRequestImmediate* a, const BSTEventSinkMovementMessageUpdateRequestImmediate* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray_RadioManager(BSTEventSinkMovementMessageUpdateRequestImmediatePtrArray& array, BSTEventSinkMovementMessageUpdateRequestImmediate*& key, BSTEventSinkMovementMessageUpdateRequestImmediateEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkMovementMessageUpdateRequestImmediate**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_RadioManager

// @f4 0x140ccb550
namespace ns_IsInArray_RadioManager_2 {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray& array, BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_RadioManager_2

// @f4 0x140ccb5b0
namespace ns_IsInArray_RadioManager_3 {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTEventSink<RadioManager::PipboyRadioTuningEvent>*>: tells whether two items are the same.
struct BSTEventSinkRadioManager_PipboyRadioTuningEventEqualFunctor {
    bool operator()(const BSTEventSinkRadioManager_PipboyRadioTuningEvent* a, const BSTEventSinkRadioManager_PipboyRadioTuningEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray& array, BSTEventSinkRadioManager_PipboyRadioTuningEvent*& key, BSTEventSinkRadioManager_PipboyRadioTuningEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkRadioManager_PipboyRadioTuningEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_RadioManager_3

// @f4 0x140ccb610
namespace ns_IsInArray_RadioManager_4 {
// Private type for IsInArray_RadioManager_2 (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_RadioManager_2(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_RadioManager_4

// @f4 0x140ccb670
namespace ns_IsInArray_RadioManager_5 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*>: tells whether two items are the same.
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventEqualFunctor {
    bool operator()(const BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent* a, const BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray& array, BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*& key, BSTEventSinkRadioManager_PipboyTransmitterDetectionEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_RadioManager_5

// @f4 0x140ccb6d0
namespace ns_IsInArray_RadioManager_6 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray& array, BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_RadioManager_6

// @f4 0x140ccb730
namespace ns_BSTScatterTableBase_KillTable_void_u_int_SceneChannel_bool {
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

void BSTScatterTableBase_KillTable_void_u_int_SceneChannel_bool(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_SceneChannel_bool

// @f4 0x140ccb7f0
namespace ns_BSTScatterTableBase_KillTable_void_float_int_bool {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable_void_float_int_bool(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable_void_float_int_bool(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_float_int_bool

// @f4 0x140ccb8b0
namespace ns_BSTScatterTableBase_KillTable_RadioManager {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_RadioManager(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_RadioManager

// @f4 0x140ccb970
namespace ns_BSTScatterTableBase_KillTable_RadioManager_2 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_RadioManager_2(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_RadioManager_2

// @f4 0x140ccba30
namespace ns_BSTScatterTableBase_KillTable_RadioManager_3 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_RadioManager_3(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_RadioManager_3

// @f4 0x140ccbaf0
namespace ns_BSTScatterTableBase_KillTable_RadioManager_4 {
struct Entry {
    uint32_t key;
    uint32_t field_04;
    uint64_t value;
    void* occupied;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Visits every occupied entry with a callback, optionally releases the storage, and resets the counters.
void BSTScatterTableBase_KillTable_RadioManager_4(Table* table, void (*callback)(uint32_t* key, void* value), bool releaseStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->occupied) {
                    uint32_t key = entry->key;
                    callback(&key, &entry->value);
                    entry->occupied = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (releaseStorage) {
            Entry* storage = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, false);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_RadioManager_4

// @f4 0x140ccbbb0
namespace ns_BSTScatterTableBase_KillTable_RadioManager_5 {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry {
	uint32_t key;               // 00
	uint32_t value[5];          // 04
	HashEntry* next;  // 18
};

// The table: bucket array at 0x20.
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry* buckets; // 20
};

typedef void (*ReleaseCallback)(uint32_t* key, uint32_t* value);

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Hands every node to the callback, optionally frees the bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_RadioManager_5(HashTable* table, ReleaseCallback release, bool freeBuckets)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				uint32_t key = entry->key;
				release(&key, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_RadioManager_5

// @f4 0x140ccbc70
namespace ns_BSTScatterTableBase_KillTable_lambda_90003d2a_bool {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char MemoryManager_Instance_uiinitFence[];
extern "C" unsigned char BSSoundHandle_IsValid(void*);
extern "C" void BSSoundHandle_Release(void*, unsigned char);
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);

int BSTScatterTableBase_KillTable_lambda_90003d2a_bool(__int64 a0, __int64 a1, unsigned char a2)
{
    __m128 lframe;
    __int64 v1007;
    __int64 v1008;
    unsigned char v1009;
    __int64 v1010;
    unsigned int v1011;
    __int64 v1012;
    __m128 v1013;
    __int64 v1014;
    unsigned char v1019;
    __int64 v1028;
    unsigned int v1029;
    __int64 v1043;
    unsigned char v1048;
    __int64 v1057;
    unsigned int v1058;
    __int64 v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1089;
    unsigned int v1090;
    __int64 v1091;
    unsigned int v1105;
    v1007 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 32));
    v1008 = (unsigned int)((unsigned int)0);
    v1009 = (unsigned int)((unsigned char)(a2));
    (&v1010)[0] = (__int64)((__int64)(a0));
    if (v1007 != (__int64)0) {
        v1011 = (unsigned int)(*(int*)((char*)((__int64)(a0)) + 4));
        if (v1011 != (unsigned int)0) {
            v1012 = (__int64)(v1007 + (__int64)24);
            do {
                v1011 = (unsigned int)(v1011 - (unsigned int)1);
                if ((__int64)*(__int64*)((char*)(v1012)) != v1008) {
                    v1013 = _mm_loadu_ps((float*)((__int64)&*(float*)((char*)(v1012) - 20)));
                    v1014 = (__int64)((char*)&lframe + 8);
                    *(__m128*)(&lframe) = (__m128)(v1013);
                    v1019 = (unsigned char)BSSoundHandle_IsValid((void*)(v1014));
                    if (v1019 != (unsigned char)0) {
                        v1028 = (__int64)((char*)&lframe + 8);
                        v1029 = (unsigned int)((unsigned int)0);
                        BSSoundHandle_Release((void*)(v1028), (unsigned char)(v1029));
                    }
                    v1043 = (__int64)&lframe;
                    v1048 = (unsigned char)BSSoundHandle_IsValid((void*)(v1043));
                    if (v1048 != (unsigned char)0) {
                        v1057 = (__int64)&lframe;
                        v1058 = (unsigned int)((unsigned int)0);
                        BSSoundHandle_Release((void*)(v1057), (unsigned char)(v1058));
                    }
                    *(__int64*)((char*)(v1012)) = (__int64)(v1008);
                }
                v1012 = (__int64)(v1012 + (__int64)32);
            } while (v1011 != (unsigned int)0);
        }
        if ((unsigned char)(v1009) == (unsigned char)0) goto L140ccbd47;
        v1073 = (__int64)(*(__int64*)((char*)(v1010) + 32));
        if ((int)(*(int*)MemoryManager_Instance_uiinitFence) != (int)2) {
            v1074 = (__int64)((__int64)MemoryManager_Instance_uiinitFence);
            v1075 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
            MemoryManager_UpdateInitState((void*)(v1075), (void*)(v1074));
        }
        v1089 = (__int64)((__int64)MemoryManager_Instance_cbuffer);
        v1090 = (unsigned int)((unsigned int)0);
        v1091 = (__int64)(v1073);
        MemoryManager_Deallocate((void*)(v1089), (void*)(v1091), (int)(v1090));
        *(int*)((char*)(v1010) + 4) = (int)((unsigned int)(v1008));
        *(__int64*)((char*)(v1010) + 32) = (__int64)(v1008);
        goto L140ccbd47;
    }
    *(int*)((char*)((__int64)(a0)) + 4) = (int)((unsigned int)(v1008));
    L140ccbd47:;
    v1105 = (unsigned int)(*(int*)((char*)(v1010) + 4));
    *(int*)((char*)(v1010) + 8) = (int)(v1105);
    *(int*)((char*)(v1010) + 12) = (int)(v1105);
    return (int)((int)(v1105));
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_90003d2a_bool

// @f4 0x140ccbd70
namespace ns_BSTScatterTableBase_KillTable_lambda_4ff32c8f_bool {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry {
	void* key;                  // 00
	void* value;                // 08
	HashEntry* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry* buckets; // 20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t RangeInfoCache_2;

void StaticObjectCache_RangeInfo_256_Release(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_lambda_4ff32c8f_bool(HashTable* table, void* unused, bool freeBuckets)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				StaticObjectCache_RangeInfo_256_Release(&RangeInfoCache_2, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_4ff32c8f_bool

// @f4 0x140ccbe30
namespace ns_BSTScatterTableBase_KillTable_lambda_6e35c7d1_bool {
struct OwnedObject;

// One chained hash-table slot.
struct HashEntry {
	void* key;                  // 00
	void* value;                // 08
	HashEntry* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable {
	int unk00;
	uint32_t count;     // 04
	uint32_t limit;     // 08
	uint32_t unk0C;     // 0C
	void* end;          // 10
	int unk18;
	HashEntry* buckets; // 20
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t RepeaterDataCache_2;

void StaticObjectCache_RepeaterData_16_Release(uint8_t* owner, void* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* block, int mode);

// Releases every node of the table, optionally frees its bucket array, and resets the counters.
void BSTScatterTableBase_KillTable_lambda_6e35c7d1_bool(HashTable* table, void* unused, bool freeBuckets)
{
	HashEntry* entry = table->buckets;
	if (entry != 0) {
		uint32_t remaining = table->count;
		while (remaining != 0) {
			--remaining;
			if (entry->next != 0) {
				StaticObjectCache_RepeaterData_16_Release(&RepeaterDataCache_2, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (freeBuckets) {
			entry = table->buckets;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, reinterpret_cast<OwnedObject*>(entry), 0);
			table->count = 0;
			table->buckets = 0;
		}
	} else {
		table->count = 0;
	}
	table->limit = table->count;
	table->unk0C = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_6e35c7d1_bool

// @f4 0x140ccbef0
namespace ns_BSTScatterTableBase_KillTable_lambda_7cda01f4_bool {
struct OwnedObject;

struct PoolObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

struct PoolEntry
{
    uint64_t unk00;
    PoolObject* object;
    uint64_t unk10;
};

struct PoolTable
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    PoolEntry* entries;
};

extern uint64_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t ReceiverDataCache_2;

bool BSSoundHandle_IsValid(uint64_t* item);
void BSSoundHandle_Release(uint64_t* item, int arg);
void StaticObjectCache_ReceiverData_64_Release(void* global, PoolObject* object);
void MemoryManager_UpdateInitState(uint64_t* allocator, int* lockState);
void MemoryManager_Deallocate(uint64_t*,OwnedObject*,int);

int BSTScatterTableBase_KillTable_lambda_7cda01f4_bool(PoolTable* self, void* unused, bool freeAll)
{
    PoolEntry* entry = self->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = self->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                PoolObject* object = entry->object;
                if (BSSoundHandle_IsValid(&object->unk30))
                    BSSoundHandle_Release(&object->unk30, 0);
                StaticObjectCache_ReceiverData_64_Release(&ReceiverDataCache_2, object);
                entry->unk10 = 0;
            }
            ++entry;
        }
        if (freeAll)
        {
            PoolEntry* released = self->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, (OwnedObject*)released, 0);
            self->count = 0;
            self->entries = nullptr;
        }
    }
    else
    {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0c = self->count;
    return self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_7cda01f4_bool

// @f4 0x140ccbfe0
namespace ns_BSTScatterTableBase_KillTable_lambda_a6ccea12_bool {
extern "C" {
extern uint8_t TransmitterDataCache_2[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void StaticObjectCache_TransmitterData_64_Release(void* manager, void* owner);
void MemoryManager_UpdateInitState(void* queue, void* state);
void MemoryManager_Deallocate(void* queue, void* items, void* reserved);
}

struct ClearableElement {
    void* unk00;
    void* unk08;
    void* unk10;
};

struct ClearableArray {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    ClearableElement* elements;
};

void BSTScatterTableBase_KillTable_lambda_a6ccea12_bool(ClearableArray* self, void* context, bool freeStorage)
{
    (void)context;
    ClearableElement* element = self->elements;
    if (element) {
        uint32_t remaining = self->count;
        while (remaining--) {
            if (element->unk10) {
                StaticObjectCache_TransmitterData_64_Release(TransmitterDataCache_2, element->unk08);
                element->unk10 = nullptr;
            }
            ++element;
        }
        if (freeStorage) {
            void* storage = self->elements;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, storage, 0);
            self->count = 0;
            self->elements = nullptr;
        }
    } else {
        self->count = 0;
    }
    self->unk08 = self->count;
    self->unk0C = self->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_lambda_a6ccea12_bool
