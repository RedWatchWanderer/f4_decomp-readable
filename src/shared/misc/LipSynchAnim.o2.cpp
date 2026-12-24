// Functions of shared/misc/LipSynchAnim in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include <stdint.h>

// @f4 0x1401dc060
namespace ns_BSTObjectArena_Reserve_LipSynchAnim {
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

void** BSTObjectArena_Reserve_LipSynchAnim(SlotQueue* queue)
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
}   // namespace ns_BSTObjectArena_Reserve_LipSynchAnim

// @f4 0x1401dc0f0
namespace ns_BSResource_Streamer_ScheduleRequest_LipSynchAnim {
struct TreeKey
{
	uint64_t high;
	uint64_t low;
};

struct TreeNode
{
	TreeKey key;
	TreeNode* left;
	TreeNode* right;
	TreeNode* parent;
	uint64_t color;
};

// Shared sentinel node that stands in for null children.
extern TreeNode BSResource_StreamerTraits_MaxKeyValue_6;

void BSTIntrusiveRBTree_Insert_LipSynchAnim(TreeNode** root, TreeNode* node, TreeNode** inserted);

struct NodePtr
{
	TreeNode* node;

	NodePtr(TreeNode* n) : node(n) {}
};

inline bool KeyLess(const NodePtr& lhs, const NodePtr& rhs)
{
	bool sameHigh = lhs.node->key.high == rhs.node->key.high;
	bool lowLess = lhs.node->key.low < rhs.node->key.low;
	bool highLess = lhs.node->key.high < rhs.node->key.high;
	return (lowLess & sameHigh) | highLess;
}

inline NodePtr NilIfNull(TreeNode* n)
{
	return n ? NodePtr(n) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_6);
}

// Inserts a node into the owner's tree and keeps the cached smallest node current.
void BSResource_Streamer_ScheduleRequest_LipSynchAnim(char* owner, TreeNode* node)
{
	TreeNode** first = reinterpret_cast<TreeNode**>(owner + 0x2490);
	if (KeyLess(NilIfNull(node), NilIfNull(*first)))
		*first = node;
	TreeNode* inserted;
	BSTIntrusiveRBTree_Insert_LipSynchAnim(reinterpret_cast<TreeNode**>(owner + 0x2488), node, &inserted);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_LipSynchAnim

// @f4 0x1401dc180
namespace ns_BSResource_Streamer_ScheduleRequestList_LipSynchAnim {
struct TreeNode {
    uint64_t keyHi;
    uint64_t keyLo;
    void* parent;
    TreeNode* next;
};

struct NodePtr {
    TreeNode* p;
    NodePtr(TreeNode* x) : p(x) {}
    NodePtr(const NodePtr& o) : p(o.p) {}
};

extern TreeNode BSResource_StreamerTraits_MaxKeyValue_6;
extern "C" void BSTIntrusiveRBTree_Insert_LipSynchAnim(void* tree, TreeNode* node, TreeNode** outInserted);

struct Owner {
    uint8_t headerBlock[0x2488];
    void* treeRoot;
    TreeNode* minNode;
};

static inline bool KeyLess(const TreeNode* a, const TreeNode* b) {
    return static_cast<bool>((a->keyHi < b->keyHi) | ((a->keyHi == b->keyHi) & (a->keyLo < b->keyLo)));
}

// src: reasoned name (splice singly-linked node list into intrusive 128-bit key-ordered tree at offset 0x2488)
void SpliceListToTree(Owner* owner, TreeNode** listHead) {
    TreeNode* node = *listHead;
    while (node != 0) {
        TreeNode* next = node->next;
        NodePtr curMin = owner->minNode ? NodePtr(owner->minNode) : NodePtr(&BSResource_StreamerTraits_MaxKeyValue_6);
        if (KeyLess(node, curMin.p)) {
            owner->minNode = node;
        }
        TreeNode* inserted;
        BSTIntrusiveRBTree_Insert_LipSynchAnim(&owner->treeRoot, node, &inserted);
        node = next;
    }
    *listHead = 0;
}
}   // namespace ns_BSResource_Streamer_ScheduleRequestList_LipSynchAnim

// @f4 0x1401dc240
namespace ns_BSTIntrusiveRBTree_Search_LipSynchAnim {
struct TreeKey {
    uint64_t high;
    uint64_t low;
};

inline bool operator<(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowLess = x.low < y.low;
    bool highLess = x.high < y.high;
    return sameHigh & lowLess | highLess;
}

inline bool operator>(const TreeKey& x, const TreeKey& y)
{
    bool sameHigh = x.high == y.high;
    bool lowMore = x.low > y.low;
    bool highMore = x.high > y.high;
    return sameHigh & lowMore | highMore;
}

struct TreeNode {
    TreeKey key;      // +0x00
    TreeNode* left;   // +0x10
    TreeNode* right;  // +0x18
};

extern TreeKey BSResource_StreamerTraits_MaxKeyValue_6;

struct KeyRef {
    KeyRef(const TreeKey* key) : key(key) {}
    const TreeKey* key;
};

TreeNode* BSTIntrusiveRBTree_Search_LipSynchAnim(TreeNode* node, const TreeKey* const& keyRef)
{
    TreeNode* result = 0;
    KeyRef best(&BSResource_StreamerTraits_MaxKeyValue_6);
    while (node) {
        const TreeKey& key = *keyRef;
        bool sameHigh = best.key->high == key.high;
        bool sameLow = best.key->low == key.low;
        if (sameHigh & sameLow)
            break;
        const KeyRef& ref = node ? KeyRef(&node->key) : KeyRef(&BSResource_StreamerTraits_MaxKeyValue_6);
        if (!(*ref.key < key) && *ref.key < *best.key) {
            result = node;
            best = ref;
        }
        if (key < *ref.key)
            node = node->left;
        else if (key > *ref.key)
            node = node->right;
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Search_LipSynchAnim

// @f4 0x1401dc370
namespace ns_BSResource_REntryCache_Search_LipSynchAnim {
struct HashKey
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey** BSResource_REntryCache_Search_LipSynchAnim(HashTable* table, const HashKey* key, HashKey* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey** slot = &table->entries[index];
        HashKey* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace ns_BSResource_REntryCache_Search_LipSynchAnim

// @f4 0x1401dc5e0
namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_LipSynchAnim {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct AtomicValue
{
    volatile uint32_t value;

    AtomicValue(uint32_t v) : value(v) {}
};

struct UpgradeLock
{
    uint32_t value;

    uint32_t CompareExchange(uint32_t newValue, uint32_t expected)
    {
        AtomicValue exchange(newValue);
        AtomicValue comparand(expected);
        return _InterlockedCompareExchange(reinterpret_cast<long*>(&value), exchange.value, comparand.value);
    }

    bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl_LipSynchAnim(uint32_t& spinCount);
};

bool UpgradeLock::BSResource_REntryCache_TryAcquireWriteOrResetCtrl_LipSynchAnim(uint32_t& spinCount)
{
    bool acquired = CompareExchange(0x80000000, 1) == 1;
    if (!acquired)
    {
        _InterlockedDecrement(reinterpret_cast<long*>(&value));
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    else
        _mm_mfence();
    return acquired;
}
}   // namespace ns_BSResource_REntryCache_TryAcquireWriteOrResetCtrl_LipSynchAnim

// @f4 0x1401dc6a0
namespace ns_BSResource_Streamer_UnscheduleRequest_LipSynchAnim {
class CachedObject;

class Container
{
public:
    void BSResource_Streamer_UnscheduleRequest_LipSynchAnim(CachedObject* object);

    uint8_t unknown000[0x2490];
    CachedObject* unknown2490;
};

CachedObject* BSTIntrusiveRBTree_Iterate_LipSynchAnim(CachedObject* object);
void BSTIntrusiveRBTree_Remove_LipSynchAnim(CachedObject* object);

void Container::BSResource_Streamer_UnscheduleRequest_LipSynchAnim(CachedObject* object)
{
    if (object == unknown2490)
        unknown2490 = BSTIntrusiveRBTree_Iterate_LipSynchAnim(object);
    BSTIntrusiveRBTree_Remove_LipSynchAnim(object);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_LipSynchAnim

// @f4 0x1401dc710
namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_UserFlush {
class LipSynchAnimEntryDB
{
public:
    int BSResource_EntryDB_LipSynchAnimDB_DBTraits_UserFlush() const;
};

int LipSynchAnimEntryDB::BSResource_EntryDB_LipSynchAnimDB_DBTraits_UserFlush() const
{
    return 0;
}
}   // namespace ns_BSResource_EntryDB_LipSynchAnimDB_DBTraits_UserFlush
