// Functions of game/ai/combat/Explosion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include <emmintrin.h>
#include <utility>
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "TESForm.h"

// @f4 0x140fb4060
namespace ns_FindFirstGreaterEqualSorted_Explosion_2 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        const T* elements = static_cast<const T*>(this->data);
        return *(index + elements);
    }
};

class ActorValueInfo;

namespace BGSBodyPartDefs {
enum LIMB_ENUM : int;
}

class Explosion {
public:
    // src: PC_PDB_2019 Explosion::ExplodedLimb
    struct ExplodedLimb {
        BGSBodyPartDefs::LIMB_ENUM eLimb;
        const ActorValueInfo* pLimbCondition;
        float fDistance;
    };
};

typedef int CompareExplodedLimbs(const Explosion::ExplodedLimb&, const Explosion::ExplodedLimb&);

// src: PC_PDB_2019 0x140fb4060
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor, bool& arbFoundExact);

template <>
unsigned int FindFirstGreaterEqualSorted<Explosion::ExplodedLimb, CompareExplodedLimbs,
    BSTArrayHeapAllocator, Explosion::ExplodedLimb>(
    const BSTArray<Explosion::ExplodedLimb, BSTArrayHeapAllocator>& arArray,
    const Explosion::ExplodedLimb& arValue, CompareExplodedLimbs& arFunctor, bool& arbFoundExact) {
    arbFoundExact = false;
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            unsigned int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
                arbFoundExact = true;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace ns_FindFirstGreaterEqualSorted_Explosion_2

// @f4 0x140fb4100
namespace ns_BSTArray_ForEach_lambda_6b8bcab9 {
// BSTArray<BSSoundHandle,BSTSmallArrayHeapAllocator<32> >::ForEach<<lambda_6b8bcab96e4a6fe27364a0b74a53b3f9> >
// src: PC_PDB_2019 0x140fb4100
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BSSoundHandle
{
public:
    bool IsPlaying() const;
    bool BSSoundHandle_IsValid() const; // BSSoundHandle::GetSoundType (bool use)
    unsigned int uiID;
    unsigned int uiFlags;
};

template <unsigned int N> class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacityAndFlag;
    unsigned int pad04;
    union
    {
        void* pHeap;
        char cBuffer[N];
    };
    void* GetData() { return (uiCapacityAndFlag & 0x80000000) ? (void*)cBuffer : pHeap; }
};

template <class T, class A> class Array : public A
{
public:
    unsigned int uiSize; // +0x28
    T* begin() { return uiSize == 0 ? NULL : (T*)A::GetData(); }
    T* end() { return uiSize == 0 ? NULL : (T*)A::GetData() + uiSize; }
    template <class F> BSContainer::ForEachResult ForEach(const F& functor)
    {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (T* it = begin(), *last = end(); it != last; ++it)
        {
            result = functor(*it);
            if (result != BSContainer::kContinue)
                break;
        }
        return result;
    }
};

struct Lambda
{
    bool* pbAllStopped;
    BSContainer::ForEachResult operator()(BSSoundHandle& arHandle) const
    {
        if (arHandle.BSSoundHandle_IsValid() && !arHandle.IsPlaying())
            *pbAllStopped = false;
        return (BSContainer::ForEachResult)(*pbAllStopped != false);
    }
};

template BSContainer::ForEachResult Array<BSSoundHandle, BSTSmallArrayHeapAllocator<32> >::ForEach<Lambda>(const Lambda&);
}   // namespace ns_BSTArray_ForEach_lambda_6b8bcab9

// @f4 0x140fb41b0
namespace ns_BSTArray_ForEach_lambda_6e39fe28 {
struct Item
{
    uint64_t BSSoundHandle_GetDuration() const; // the item value

    void* data;
};

// A small array: the items live inline while the top bit of capacity is set.
struct SmallArray
{
    Item* Data() { return (capacity & 0x80000000) ? reinterpret_cast<Item*>(&heap) : heap; }
    Item* begin() { return size == 0 ? NULL : Data(); }
    Item* end() { return size == 0 ? NULL : Data() + size; }

    uint32_t        capacity; // 0x00
    uint32_t        unk04;
    Item* heap;     // 0x08
    uint8_t         unk10[0x18];
    uint32_t        size;     // 0x28
};

// Raises the running maximum to the largest item value; always returns 1.
uint32_t BSTArray_ForEach_lambda_6e39fe28(SmallArray* items, uint64_t** maximum)
{
    for (Item& item : *items)
    {
        if (item.BSSoundHandle_GetDuration() > **maximum)
        {
            **maximum = item.BSSoundHandle_GetDuration();
        }
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_6e39fe28

// @f4 0x140fb4240
namespace ns_BSTArray_ForEach_lambda_78e2b824 {
struct SmallArray
{
    uint32_t capacityAndStorage;
    uint32_t unk04;
    union
    {
        void** heapEntries;
        uint64_t inlineStorage[2];
    };
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t count;

    void** begin()
    {
        if (!count)
            return 0;
        if (capacityAndStorage & 0x80000000)
            return (void**)inlineStorage;
        return heapEntries;
    }

    void** end()
    {
        if (!count)
            return 0;
        void** entries;
        if (capacityAndStorage & 0x80000000)
            entries = (void**)inlineStorage;
        else
            entries = heapEntries;
        return entries + count;
    }
};

bool BSSoundHandle_IsValid(void** item);
void BSSoundHandle_Stop(void** item);

int BSTArray_ForEach_lambda_78e2b824(SmallArray* self)
{
    void** it = self->begin();
    void** end = self->end();
    for (; it != end; ++it)
    {
        if (BSSoundHandle_IsValid(it))
            BSSoundHandle_Stop(it);
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_78e2b824

// @f4 0x140fb42c0
namespace ns_BSTBTreePolicy_InsertEntry_Explosion {
struct BodyId {
    uint32_t id;
};

struct BTreeNode {
    BodyId entries[8];
    BTreeNode* children[9];
    uint32_t count;
};

struct EntryAccum {
    BodyId entry;
    uint32_t unk04;
    BTreeNode* rightChild;
};

struct PrevValDetect {
    uint64_t unk00;
    uint32_t notFound;
};

struct BTree {
    bool InsertEntry(BTreeNode* node, uint32_t& splitFlag, EntryAccum& outAccum,
                     const BodyId& key, const BodyId& val,
                     PrevValDetect& prevVal, bool failIfPresent);
};

extern "C" {
void BSTBTreePolicy_ShiftRight_Explosion(BTreeNode* node, uint32_t idx, uint32_t count);
BTreeNode* BSTBTreePolicy_NewNode_Explosion(BTree* self);
void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Explosion(EntryAccum* accum, BTreeNode* node, uint32_t idx);
void BSTBTreePolicy_MoveToNode_Explosion(BTreeNode* dst, uint32_t dstIdx, BTreeNode* src, uint32_t srcIdx, uint32_t count);
}

// src: PC_PDB_2019 0x140fb42c0
bool BTree::InsertEntry(BTreeNode* node, uint32_t& splitFlag, EntryAccum& outAccum,
                                  const BodyId& key, const BodyId& val,
                                  PrevValDetect& prevVal, bool failIfPresent) {
    uint32_t count = node->count;
    uint32_t lo = 0;
    uint32_t hi = count;
    if (count != 0) {
        uint32_t k = key.id;
        do {
            uint32_t mid = (lo + hi) >> 1;
            if (k <= node->entries[mid].id) {
                hi = mid;
            } else {
                lo = mid + 1;
            }
        } while (lo < hi);
        if (hi < count && node->entries[hi].id == k) {
            if (!failIfPresent) {
                prevVal.notFound = 0;
                return true;
            }
            prevVal.notFound = 0;
            return false;
        }
    }

    EntryAccum childAccum;
    childAccum.rightChild = 0;
    BTreeNode* child = node->children[hi];
    if (child) {
        bool ret = InsertEntry(child, splitFlag, childAccum, key, val, prevVal, failIfPresent);
        if (splitFlag == 0) {
            return ret;
        }
    } else {
        childAccum.entry.id = key.id;
        splitFlag = 1;
    }

    if (count < 8) {
        BSTBTreePolicy_ShiftRight_Explosion(node, hi, count);
        new (&node->entries[hi]) BodyId(childAccum.entry);
        node->children[hi + 1] = childAccum.rightChild;
        node->count = count + 1;
        splitFlag = 0;
        return true;
    }

    BTreeNode* newNode = BSTBTreePolicy_NewNode_Explosion(this);
    if (hi < 4) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Explosion(&outAccum, node, 3);
        uint32_t moveCount = 3 - hi;
        if (moveCount != 0) {
            BodyId* ep = &node->entries[hi];
            memmove_s(ep + 1, moveCount * sizeof(BodyId),
                      ep, moveCount * sizeof(BodyId));
            memmove_s((node->children + 2) + hi, moveCount * sizeof(BTreeNode*),
                      (node->children + 1) + hi, moveCount * sizeof(BTreeNode*));
        }
        new (&node->entries[hi]) BodyId(childAccum.entry);
        node->children[hi + 1] = childAccum.rightChild;
        memcpy_s(&newNode->entries[0], 4 * sizeof(BodyId),
                 &node->entries[4], 4 * sizeof(BodyId));
        memcpy_s(&newNode->children[1], 4 * sizeof(BTreeNode*),
                 &node->children[5], 4 * sizeof(BTreeNode*));
    } else {
        uint32_t rIdx = hi - 4;
        uint32_t copyStart = 0;
        if (rIdx != 0) {
            BSTBTreePolicy_EntryAccum_AdoptNodeEntry_Explosion(&outAccum, node, 4);
            uint32_t insIdx = rIdx - 1;
            BSTBTreePolicy_MoveToNode_Explosion(newNode, 0, node, 5, insIdx);
            new (&newNode->entries[insIdx]) BodyId(childAccum.entry);
            newNode->children[insIdx + 1] = childAccum.rightChild;
            copyStart = rIdx;
        } else {
            outAccum.entry = childAccum.entry;
            outAccum.rightChild = childAccum.rightChild;
        }
        if (copyStart < 4) {
            BSTBTreePolicy_MoveToNode_Explosion(newNode, copyStart, node, copyStart + 4, 4 - copyStart);
        }
    }
    node->count = 4;
    newNode->count = 4;
    newNode->children[0] = outAccum.rightChild;
    outAccum.rightChild = newNode;
    return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_Explosion

// @f4 0x140fb45a0
namespace ns_BSTBTreePolicy_InsertEntry_Explosion_2 {
// Inserts a key into a B-tree; when the root splits, a new root holding the promoted entry is made.

struct hknpBodyId
{
    uint32_t serialAndIndex;
};

struct BSTObjectArenaScrapAlloc
{
    void* Allocate(unsigned int size) const;

    void* unk00;
};

template <class Key>
struct BSTScrapSet
{
    struct Entry
    {
        Key key;
    };
};

template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
class BSTBTreePolicy : public Allocator
{
public:
    // src: reasoned name
    enum
    {
        kMaxEntries = ((NodeSize - sizeof(void*) - sizeof(uint32_t)) / (sizeof(Entry) + sizeof(void*))) & ~1u
    };

    struct Node
    {
        Entry entries[kMaxEntries];
        Node* children[kMaxEntries + 1];
        uint32_t count;
    };

    struct EntryAccum
    {
        EntryAccum() : right(0) {}

        Entry entry;
        Node* right;
    };

    struct NoOpFunctor
    {
    };

    template <class Functor>
    struct PreviousValueInvokedDetect
    {
        PreviousValueInvokedDetect(Functor& f) : functor(f), added(1) {}

        Functor& functor;
        uint32_t added;
    };

private:
    Node* NewNode()
    {
        Node* node = freeList;
        if (node)
        {
            freeList = node->children[0];
        }
        else
        {
            node = static_cast<Node*>(this->Allocate(NodeSize));
            capacity += kMaxEntries;
        }
        node->children[0] = 0;
        node->count = 0;
        return node;
    }

    template <class Functor>
    bool InsertEntry(Node*& root, const Key& key, const Value& value, Functor& functor, bool replace);

    template <class Functor>
    bool InsertEntry(Node* node, unsigned int& promoted, EntryAccum& accum, const Key& key, const Value& value, Functor& functor, bool replace);

    uint32_t size;
    uint32_t capacity;
    Node* root;
    Node* freeList;
};

// src: PC_PDB_2019 0x140fb45a0
template <class Key, class Value, class Entry, class Allocator, unsigned int NodeSize, unsigned int Flags>
template <class Functor>
bool BSTBTreePolicy<Key, Value, Entry, Allocator, NodeSize, Flags>::InsertEntry(Node*& root, const Key& key, const Value& value, Functor& functor, bool replace)
{
    EntryAccum accum;
    unsigned int promoted = 0;
    Node* oldRoot = root;
    PreviousValueInvokedDetect<Functor> detect(functor);
    bool result = InsertEntry(oldRoot, promoted, accum, key, value, detect, replace);
    if (promoted)
    {
        Node* newRoot = NewNode();
        newRoot->count = 1;
        newRoot->children[0] = oldRoot;
        new (&newRoot->entries[0]) Entry(accum.entry);
        newRoot->children[1] = accum.right;
        root = newRoot;
    }
    size += detect.added;
    return result;
}

typedef BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry, BSTObjectArenaScrapAlloc, 128, 0> BodyIdTreePolicy;

template bool BodyIdTreePolicy::InsertEntry<BodyIdTreePolicy::NoOpFunctor>(BodyIdTreePolicy::Node*&, const hknpBodyId&, const hknpBodyId&, BodyIdTreePolicy::NoOpFunctor&, bool);
}   // namespace ns_BSTBTreePolicy_InsertEntry_Explosion_2

// @f4 0x140fb4680
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_Explosion {
extern "C" void *BSTObjectArenaScrapAlloc_Allocate(void *pool, unsigned int size);
extern "C" void BSTBTreePolicy_InsertEntry_Explosion_2(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct PoolNode {
    char pad_a[0x20];
    PoolNode *next;
    char pad_b[0x40];
    unsigned int state;
};

// Owner holding the active slot and the free list head.
struct SlotPool {
    char pad_a[0xc];
    unsigned int node_count;
    PoolNode *slot;
    PoolNode *free_list;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch(SlotPool *pool, unsigned long long a2,
                             unsigned long long a3, unsigned long long a4, bool a5) {
    if (pool->slot == 0) {
        PoolNode *node = pool->free_list;
        if (node != 0) {
            pool->free_list = node->next;
        } else {
            node = (PoolNode *)BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->node_count += 0x8;
        }
        node->state = 0;
        pool->slot = node;
        node->next = 0;
    }
    BSTBTreePolicy_InsertEntry_Explosion_2(pool, (void *)&pool->slot, a2, a3, a4, a5);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_Explosion

// @f4 0x140fb4720
namespace ns_IsInArray_Explosion {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace ns_IsInArray_Explosion

// @f4 0x140fb4780
namespace ns_IsInArray_Explosion_2 {
// src: REASONED reports whether an entry has a matching key.
bool ContainsDwordKeyAt0Stride4(const BSTArrayHeapAllocator* entries, const uint32_t* key) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = 0; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result != UINT32_MAX;
}
}   // namespace ns_IsInArray_Explosion_2

// @f4 0x140fb47e0
namespace ns_BSTBTreePolicy_Search_Explosion {
// src: PC_PDB_2019 0x140fb47e0

// Stand-in declarations for the classes this unit needs; include/ does not define them yet.

// A Havok body identifier: a 32-bit handle.
struct hknpBodyId
{
    unsigned int uiValue;
};

// A set of scrap entries keyed by a handle.
template <typename Key>
struct BSTScrapSet
{
    struct Entry
    {
        unsigned int uiKey;
    };
};

// Arena allocator the B-tree policy derives from.
struct BSTObjectArenaScrapAlloc
{
};

// B-tree policy over a fixed-size node.
template <typename Key, typename Value, typename Entry, typename Alloc, unsigned int uiNodeSize, unsigned int uiFlags>
struct BSTBTreePolicy : Alloc
{
    struct Node
    {
        Entry Entries[8];
        Node* pNodes[9];
        unsigned int uiUsedEntries;
    };

    // Functor that does nothing: Search only reports whether the key is present.
    struct NoOpFunctor
    {
    };

private:
    template <typename Functor>
    static bool Search(Node const* apNode, Key const& arKey, Functor& arFunctor);
};

typedef BSTBTreePolicy<hknpBodyId, hknpBodyId, BSTScrapSet<hknpBodyId>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> ScrapBodyBTree;

// Looks a body id up in the B-tree, descending through the child at the lower bound.
template <>
template <>
bool ScrapBodyBTree::Search<ScrapBodyBTree::NoOpFunctor>(ScrapBodyBTree::Node const* apNode,
                                                         hknpBodyId const& arKey,
                                                         ScrapBodyBTree::NoOpFunctor& arFunctor)
{
    ScrapBodyBTree::Node* node = const_cast<ScrapBodyBTree::Node*>(apNode);
    do
    {
        unsigned int count = node->uiUsedEntries;
        unsigned int low = 0;
        unsigned int index = node->uiUsedEntries;
        if (count != 0)
        {
            unsigned int target = arKey.uiValue;
            while (low < index)
            {
                unsigned int mid = (low + index) / 2;
                if (target <= node->Entries[mid].uiKey)
                    index = mid;
                else
                    low = mid + 1;
            }
            if (index < count && node->Entries[index].uiKey == target)
                return true;
        }
        node = node->pNodes[index];
    } while (node);
    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_Explosion

// @f4 0x140fb4860
namespace ns_BSTBTreePolicy_SetAtImpl_Explosion {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_Explosion(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_Explosion(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_Explosion(a, b, c, d, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_Explosion

// @f4 0x140fb4880
namespace ns_SortedInsert_Explosion {
class SortedArray;
struct ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry& left, const ArrayEntry& right);

extern int32_t FindFirstGreaterEqualSorted_Explosion(const SortedArray* entries, const ArrayEntry& entry, EntryCompare compare);
extern void BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_Insert(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t SortedInsert_Explosion(SortedArray* entries, const ArrayEntry& entry, EntryCompare compare)
{
    const int32_t index = FindFirstGreaterEqualSorted_Explosion(entries, entry, compare);
    if (index != -1)
        BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_Insert(entries, index, entry);
    return index;
}
}   // namespace ns_SortedInsert_Explosion

// @f4 0x140fb48c0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_306420c5 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int lambda_306420c5_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_306420c5(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_306420c5_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_306420c5(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_306420c5

// @f4 0x140fb49a0
namespace ns_TryAtomicUpdate_ActorCause {
extern "C" void ActorCause_DecRefCount(void* self);

struct Cls {
    uint8_t unk00[0x14];
    volatile long refCount;
};

extern "C" bool TryAtomicUpdate_ActorCause(void** slot, void** src, void** dst)
{
    Cls* rdi = static_cast<Cls*>(*src);
    if (rdi != nullptr) {
        _InterlockedIncrement(&rdi->refCount);
    }
    Cls* rbx = static_cast<Cls*>(*slot);
    if (rbx != nullptr) {
        _InterlockedIncrement(&rbx->refCount);
    }
    bool sil = false;
    void** r14 = dst;
    Cls* rax = static_cast<Cls*>(
        _InterlockedCompareExchangePointer(slot, rdi, rbx));
    Cls* rcx = static_cast<Cls*>(*r14);
    if (rax != rcx) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        *r14 = rax;
        if (rcx != nullptr) {
            ActorCause_DecRefCount(rcx);
        }
    }
    if (*r14 == rbx) {
        if (rbx != rdi) {
            if (rdi != nullptr) {
                _InterlockedIncrement(&rdi->refCount);
            }
            if (rbx != nullptr) {
                ActorCause_DecRefCount(rbx);
            }
        }
        sil = true;
    }
    if (rbx != nullptr) {
        ActorCause_DecRefCount(rbx);
    }
    if (rdi != nullptr) {
        ActorCause_DecRefCount(rdi);
    }
    return sil;
}
}   // namespace ns_TryAtomicUpdate_ActorCause

// @f4 0x140fb4a50
namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Explosion {
struct hkVector4
{
    __m128 m_quad;
};

struct hkTransform
{
    hkVector4 m_col0;
    hkVector4 m_col1;
    hkVector4 m_col2;
    hkVector4 m_translation;
};

struct QueryFilterData
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4 g_vectorfConstants_34_m128_f32_0;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = g_vectorfConstants_34_m128_f32_0.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void hknpClosestPointFuncs_compoundVsShape_Explosion(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData* queryFilterData, void* targetShape, hkTransform* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void hknpClosestPointFuncs_getClosestPointsFlipped_Explosion(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData* targetFilterData, void* queryInfo, const hkTransform* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    hknpClosestPointFuncs_compoundVsShape_Explosion(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace ns_hknpClosestPointFuncs_getClosestPointsFlipped_Explosion

// @f4 0x140fb4ca0
namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_Explosion_ExplodedLimb_BSTArrayHeapAllocator_ctor

// @f4 0x140fb4cc0
namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTArray_BSSoundHandle_BSTSmallArrayHeapAllocator_32_ctor

// @f4 0x140fb4cf0
namespace ns_BSTBTree_ctor_Explosion {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTree_ctor_Explosion(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTBTree_ctor_Explosion

// @f4 0x140fb4d40
namespace ns_BSTBTreePolicy_ctor_Explosion {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTBTreePolicy_ctor_Explosion(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTBTreePolicy_ctor_Explosion

// @f4 0x140fb4d90
namespace ns_BSTHashMapBase_ctor_Explosion {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTHashMapBase_ctor_Explosion(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTHashMapBase_ctor_Explosion

// @f4 0x140fb4de0
namespace ns_BSTScrapSet_hknpBodyId_ctor_u_int {
struct Result
{
    uint8_t unknown000[0x20];
    void* unknown020;
    uint8_t unknown028[0x40];
    uint32_t unknown068;
};

struct Object
{
    uint8_t unknown000[0x8];
    uint32_t unknown008;
    uint32_t unknown00c;
    Result* unknown010;
    void* unknown018;
};

void BSTObjectArenaScrapAllocBase_ctor(Object* object);
Result* BSTObjectArenaScrapAlloc_Allocate(Object* object, uint32_t size);

Object* BSTScrapSet_hknpBodyId_ctor(Object* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->unknown00c = 8;
    object->unknown008 = 0;
    object->unknown010 = nullptr;
    object->unknown018 = nullptr;
    Result* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->unknown068 = 0;
    result->unknown020 = nullptr;
    object->unknown010 = result;
    return object;
}
}   // namespace ns_BSTScrapSet_hknpBodyId_ctor_u_int

// @f4 0x140fb4e30
namespace ns_BSTSmallArray_BSSoundHandle_4_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSSoundHandle_4_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x28);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BSSoundHandle_4_ctor

// @f4 0x140fb4f40
#pragma push_macro("g_vectorfConstants")
namespace ns_ExplosionClosestHitCollector_ctor {
#define g_vectorfConstants g_vectorfConstants_2

typedef hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
    BodyId;
typedef hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
    MaterialId;
struct hknpCollisionResult {
  struct BodyInfo {
    BodyId m_bodyId;
    MaterialId m_shapeMaterialId;
    hkPadSpu<unsigned> m_shapeKey;
    hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
    hkPadSpu<hkUlong> m_shapeUserData;
    __forceinline void reset() {
      m_bodyId = BodyId::invalid();
      m_shapeKey = 0xffffffff;
      m_shapeMaterialId = MaterialId::invalid();
      m_shapeCollisionFilterInfo = 0;
      m_shapeUserData = 0;
    }
  };
  hkVector4f m_position, m_normal;
  hkPadSpu<float> m_fraction;
  BodyInfo m_queryBodyInfo, m_hitBodyInfo;
  unsigned m_queryType, m_hitResult;
  __forceinline void reset() {
    m_queryType = 0;
    m_hitResult = 0;
    m_position.setZero();
    m_normal.setZero();
    m_fraction = 3.40282e38f;
    m_queryBodyInfo.reset();
    m_hitBodyInfo.reset();
  }
};
struct CollectorMethods;
extern const CollectorMethods hknpCollisionQueryCollector_vftable;
extern const CollectorMethods hknpClosestHitCollector_vftable;
class hknpCollisionQueryCollector {
protected:
  const CollectorMethods *methods;
  unsigned m_hints;
  hkSimdFloat32 m_earlyOutThreshold;
  hknpCollisionQueryCollector()
      : methods(&hknpCollisionQueryCollector_vftable), m_hints(0),
        m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector {
protected:
  hknpCollisionResult m_hit;
  hkBool m_hasHit;
  __forceinline hknpClosestHitCollector() {
    methods = &hknpClosestHitCollector_vftable;
    m_hit.reset();
    reset();
  }
  __forceinline void reset() {
    m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    m_hit.reset();
    m_hasHit = false;
  }
};

struct BSPointerHandle {
    unsigned handle;
    BSPointerHandle(const BSPointerHandle &aOther) : handle(aOther.handle) {}
};
extern const BSPointerHandle BSUntypedPointerHandle_21_5_hNull;

class Explosion {
public:
    char pad000[0x590];
    BSPointerHandle hOwner;
};

struct SmartPtr;
bool ResolveHandle(const unsigned *, SmartPtr &);
struct SmartPtr {
    TESObjectREFR *p;
    __forceinline SmartPtr(BSPointerHandle ahHandle) : p(0) { ResolveHandle(&ahHandle.handle, *this); }
    ~SmartPtr() { if (p) p->DecRefCount(); }
};

class hknpBSWorld;
extern const CollectorMethods ExplosionClosestHitCollector_vftable;

class ExplosionClosestHitCollector : public hknpClosestHitCollector {
public:
    ExplosionClosestHitCollector(const Explosion *apExplosion, const hknpBSWorld &arWorld);
    const Explosion *pExplosion;
    const TESObjectREFR *pExplosionOwner;
    const hknpBSWorld &rWorld;
};

// src: PC_PDB_2019 0x140fb4f40
ExplosionClosestHitCollector::ExplosionClosestHitCollector(const Explosion *apExplosion, const hknpBSWorld &arWorld)
    : pExplosion(apExplosion), rWorld(arWorld) {
    methods = &ExplosionClosestHitCollector_vftable;
    SmartPtr spOwner(apExplosion ? BSPointerHandle(apExplosion->hOwner) : BSPointerHandle(BSUntypedPointerHandle_21_5_hNull));
    pExplosionOwner = spOwner.p;
}
}   // namespace ns_ExplosionClosestHitCollector_ctor
#pragma pop_macro("g_vectorfConstants")
