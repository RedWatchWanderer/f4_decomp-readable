// Functions of game/ai/animation/BSRagdollContactListenerModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "NiObject.h"
#include <atomic>
#include "MemoryManager.h"
#include <stdint.h>
#include <cstdlib>
#include <cstring>

// @f4 0x140f9d070
namespace ns_lambda_f23b2d73_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_f23b2d73_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_f23b2d73_operator_call

// @f4 0x140f9d100
namespace ns_lambda_ac5c38d7_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_ac5c38d7_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_ac5c38d7_operator_call

// @f4 0x140f9d150
namespace ns_lambda_ac5c38d7_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ac5c38d7_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_ac5c38d7_helper_func_cdecl

// @f4 0x140f9d1d0
namespace ns_lambda_2e8c79bf_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_2e8c79bf_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_2e8c79bf_operator_call

// @f4 0x140f9d1f0
namespace ns_lambda_2e8c79bf_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_2e8c79bf_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_2e8c79bf_helper_func_cdecl

// @f4 0x140f9d220
namespace ns_BSCRC32_CRC_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem_u_int

// @f4 0x140f9d240
namespace ns_BSCRC32_CRC_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem_u_int_BSIntToType_8

// @f4 0x140f9d260
namespace ns_BSTBTreePolicy_ClearEachImpl_BSRagdollContactListenerModifierInterfac {
extern void BSTBTreePolicy_ClearNode_BSRagdollContactListenerModifierInterfac(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BSRagdollContactListenerModifierInterfac(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BSRagdollContactListenerModifierInterfac(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9d2c0
namespace ns_BSTBTreePolicy_ClearNode_BSRagdollContactListenerModifierInterfac {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_BSRagdollContactListenerModifierInterfac(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_BSRagdollContactListenerModifierInterfac(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_BSRagdollContactListenerModifierInterfac(owner, child, context, release);
        }
        if (release) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9d7b0
namespace ns_BSTScrapSet_bhkPhysicsSystem_ForEach_lambda_b0481963 {
// Walks the node's slot table: each slot's object is offered to the first callee, then the paired
// leading slot is offered to the second callee, and the walk stops at the first refusal. The slot
// after the table is offered to the first callee once more.

struct SlotNode {
    void* leadingSlot;                  // 0x00: first of the paired leading slots
    unsigned char field_0x08[0x28];
    void* firstSlot;                    // 0x30: first of the slot table
    unsigned char field_0x38[0x30];
    unsigned int count;                 // 0x68
};

struct SlotOwner {
    unsigned char field_0x00[0x10];
    SlotNode* node;                     // 0x10
};

int BSTBTreePolicy_IterateNode_BSRagdollContactListenerModifierInterfac(void* object, void** value);
int lambda_b0481963_operator_call(void* value, void* object);

void BSTScrapSet_bhkPhysicsSystem_ForEach_lambda_b0481963(SlotOwner* owner, void* initialValue)
{
    void* value = initialValue;
    SlotNode* node = owner->node;
    if (node != nullptr) {
        unsigned int remaining = node->count;
        if (remaining != 0) {
            void** slot = &node->firstSlot;
            void** leading = &node->leadingSlot;
            do {
                if (*slot != nullptr) {
                    if (BSTBTreePolicy_IterateNode_BSRagdollContactListenerModifierInterfac(*slot, &value) != 1) {
                        return;
                    }
                }
                if (lambda_b0481963_operator_call(value, *leading) != 1) {
                    return;
                }
                ++slot;
                ++leading;
            } while (--remaining != 0);
            if (*slot != nullptr) {
                BSTBTreePolicy_IterateNode_BSRagdollContactListenerModifierInterfac(*slot, &value);
            }
        }
    }
}
}   // namespace ns_BSTScrapSet_bhkPhysicsSystem_ForEach_lambda_b0481963

// @f4 0x140f9d840
namespace ns_BSTSetBase_ForEach_lambda_0290a2ce {
void BSTScatterTableBase_ForEachImpl_BSRagdollContactListenerModifierInterfac(void* self, void** value);

void BSTSetBase_ForEach_lambda_0290a2ce(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_BSRagdollContactListenerModifierInterfac((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_0290a2ce

// @f4 0x140f9d880
namespace ns_BSTScatterTableBase_ForEachImpl_BSRagdollContactListenerModifierInterfac {
// src: reasoned names for the table iterator and the body lookup callback
struct hknpBodyId
{
    uint32_t value;
};

class bhkPhysicsSystem
{
public:
    bool ContainsBodyId(hknpBodyId bodyId) const;
};

struct PhysicsSystemEntry
{
    bhkPhysicsSystem* system;
    const PhysicsSystemEntry* next;
};

struct PhysicsSystemTableIterator
{
    const PhysicsSystemEntry* entry;
    const PhysicsSystemEntry* end;

    void Advance()
    {
        do {
            ++entry;
        } while (entry < end && !entry->next);
    }
};

struct PhysicsSystemTable
{
    uint32_t hashState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeEntryHint;
    const PhysicsSystemEntry* sentinel;
    uint8_t allocatorState;
    const PhysicsSystemEntry* pTable;

    PhysicsSystemTableIterator Begin() const
    {
        PhysicsSystemTableIterator iterator = {nullptr, nullptr};
        if (pTable) {
            iterator.entry = pTable;
            iterator.end = pTable + capacity;
            while (iterator.entry < iterator.end ? iterator.entry->next == nullptr : false) {
                ++iterator.entry;
            }
        }
        return iterator;
    }

    PhysicsSystemTableIterator End() const
    {
        const PhysicsSystemEntry* end = pTable ? pTable + capacity : nullptr;
        PhysicsSystemTableIterator iterator = {end, end};
        return iterator;
    }
};

enum ForEachResult
{
    kStop,
    kContinue
};

struct FindPhysicsBody
{
    bool* found;
    hknpBodyId bodyId;

    ForEachResult operator()(bhkPhysicsSystem* const& system) const
    {
        *found = system->ContainsBodyId(bodyId);
        return *found ? kStop : kContinue;
    }
};

struct FindPhysicsBodyShim
{
    const FindPhysicsBody& callback;

    ForEachResult operator()(const PhysicsSystemEntry& entry) const
    {
        return callback(entry.system);
    }
};

// src: PC_PDB_2019 0x140f9d880
void BSTScatterTableBase_ForEachImpl_BSRagdollContactListenerModifierInterfac(const PhysicsSystemTable* table, const FindPhysicsBodyShim& aFunctor)
{
    PhysicsSystemTableIterator iterator = table->Begin();
    const PhysicsSystemTableIterator end = table->End();
    ForEachResult result = kContinue;
    for (; iterator.entry != end.entry && result == kContinue; iterator.Advance()) {
        result = aFunctor(*iterator.entry);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9d940
namespace ns_BSTScatterTableKernel_GetAt_BSRagdollContactListenerModifierInterfac {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }

private:
    long refCount;
};

class bhkPhysicsSystem : public NiObject {};

template <class T> class NiPointer {
public:
    bool operator==(const NiPointer& other) const { return object == other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* previous = object;
        T* replacement = other.object;
        if (previous != replacement) {
            if (replacement)
                replacement->IncRefCount();
            object = replacement;
            if (previous)
                previous->DecRefCount();
        }
        return *this;
    }

private:
    T* object;
};

template <class K, class V> struct BSTSetKeyValuePolicy {
    K key;
    const V& GetValue() const { return key; }
};

template <class K, class V, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<K, V> {
    BSTScatterTableEntry* next;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class K, class V, template <class, class> class Storage,
          class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    typedef HashPolicy Hash;
};

template <class Traits> class BSTScatterTableKernel : public Traits, public Traits::Hash {
    typedef typename Traits::Key Key;
    typedef typename Traits::Entry Entry;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;

    const Entry* GetAt(const Entry* table, unsigned int hash, const Key& key) const
    {
        const Entry* found = 0;
        if (table) {
            const Entry* entry = &table[hash & (uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pTerminator);
            }
        }
        return found;
    }

public:
    template <class Out>
    bool GetAt(const Entry* table, unsigned int hash, const Key& key, Out& value) const
    {
        const Entry* entry = GetAt(table, hash, key);
        const bool found = entry != 0;
        if (found)
            value = entry->GetValue();
        return found;
    }
};

typedef NiPointer<bhkPhysicsSystem> PhysicsSystemPtr;
typedef BSTScatterTableEntry<PhysicsSystemPtr, PhysicsSystemPtr, BSTSetKeyValuePolicy> PhysicsSystemEntry;
typedef BSTScatterTableTraits<PhysicsSystemPtr, PhysicsSystemPtr, BSTSetKeyValuePolicy,
                              BSTScatterTableDefaultHashPolicy<PhysicsSystemPtr>,
                              BSTScatterTableHeapAllocator<PhysicsSystemEntry>, 8> PhysicsSystemTraits;

// src: PC_PDB_2019 0x140f9d940
template bool BSTScatterTableKernel<PhysicsSystemTraits>::GetAt<PhysicsSystemPtr>(
    const PhysicsSystemEntry*, unsigned int, const PhysicsSystemPtr&, PhysicsSystemPtr&) const;
}   // namespace ns_BSTScatterTableKernel_GetAt_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9d9d0
namespace ns_BSTBTreePolicy_InsertEntry_BSRagdollContactListenerModifierInterfac {
class bhkPhysicsSystem;
struct BSTObjectArenaScrapAlloc;
template <class Key> struct BSTScrapSet {
  struct Entry {
    Key key;
    Entry() {}
    Entry(const Entry &other) : key(other.key) {}
  };
};
template <class Key, class Value, class Entry, class Allocator,
          unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *,
                       BSTScrapSet<bhkPhysicsSystem *>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false>
    bhkPhysicsSystemScrapTree;

template <>
class BSTBTreePolicy<bhkPhysicsSystem *, bhkPhysicsSystem *,
                     BSTScrapSet<bhkPhysicsSystem *>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> {
  typedef bhkPhysicsSystem *Key;
  typedef BSTScrapSet<Key>::Entry Entry;
  enum { Half = 3, Capacity = 2 * Half };
  struct Node {
    Entry keys[Capacity];
    Node *children[Capacity + 1];
    unsigned size;
    void BSTBTreePolicy_ShiftRight_BSRagdollContactListenerModifierInterfac(unsigned, unsigned);
    void BSTBTreePolicy_MoveToNode_BSRagdollContactListenerModifierInterfac(unsigned, Node *, unsigned, unsigned);
  };
  struct EntryAccum {
    Entry entry;
    Node *right;
    void AdoptNodeEntry(Node *, unsigned);
  };
  struct NoOpFunctor {};
  template <class Functor> struct PreviousValueInvokedDetect {
    Functor *visitor;
    unsigned countAdded;
  };
  Node *NewNode();
  template <class Visitor>
  bool InsertEntry(Node *, unsigned &, EntryAccum &, const Key &, const Key &,
                   Visitor &, bool);
};

// src: PDB, BSTBTreePolicy::InsertEntry for the bhkPhysicsSystem * scrap set.
template <>
bool bhkPhysicsSystemScrapTree::InsertEntry(
    Node *node, unsigned &split, EntryAccum &result, const Key &key,
    const Key &value, PreviousValueInvokedDetect<NoOpFunctor> &existing,
    bool unique) {
  const unsigned size = node->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (key <= node->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && node->keys[hi].key == key) {
    if (!unique) {
      existing.countAdded = 0;
      return true;
    }
    existing.countAdded = 0;
    return false;
  }
  EntryAccum incoming;
  incoming.right = 0;
  Node *child = node->children[hi];
  if (child) {
    bool ok = InsertEntry(child, split, incoming, key, value, existing, unique);
    if (!split)
      return ok;
  } else {
    incoming.entry.key = key;
    split = 1;
  }
  if (size < Capacity) {
    node->BSTBTreePolicy_ShiftRight_BSRagdollContactListenerModifierInterfac(hi, size);
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    node->size = size + 1;
    split = 0;
    return true;
  }
  Node *right = NewNode();
  if (hi < Half) {
    result.AdoptNodeEntry(node, Half - 1);
    const unsigned moveCount = Half - 1 - hi;
    if (moveCount) {
      size_t bytes = moveCount * sizeof(Entry);
      memmove_s(node->keys + hi + 1, bytes, node->keys + hi, bytes);
      bytes = moveCount * sizeof(Node *);
      memmove_s(node->children + 2 + hi, bytes, node->children + 1 + hi, bytes);
    }
    new (node->keys + hi) Entry(incoming.entry);
    node->children[hi + 1] = incoming.right;
    memcpy_s(right->keys, Half * sizeof(Entry), node->keys + Half,
             Half * sizeof(Entry));
    memcpy_s(right->children + 1, Half * sizeof(Node *),
             node->children + Half + 1, Half * sizeof(Node *));
  } else {
    unsigned dest = 0;
    const unsigned shift = hi - Half;
    if (shift) {
      result.AdoptNodeEntry(node, Half);
      const unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_BSRagdollContactListenerModifierInterfac(0, node, Half + 1, prefix);
      new (right->keys + prefix) Entry(incoming.entry);
      right->children[prefix + 1] = incoming.right;
      dest = shift;
    } else {
      result.entry.key = incoming.entry.key;
      result.right = incoming.right;
    }
    if (dest < Half)
      right->BSTBTreePolicy_MoveToNode_BSRagdollContactListenerModifierInterfac(dest, node, Half + dest, Half - dest);
  }
  node->size = Half;
  right->size = Half;
  right->children[0] = result.right;
  result.right = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9dcb0
namespace ns_BSTBTreePolicy_InsertEntry_BSRagdollContactListenerModifierInterfac_2 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* f18;   // +0x18
};

struct A140f9dcb0 {
    void* f0;
    void* f8;
};

struct S140f9dcb0 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_BSRagdollContactListenerModifierInterfac(Cls*, Node*, int*, A140f9dcb0*, void*, void*, S140f9dcb0*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_BSRagdollContactListenerModifierInterfac_2(Cls* self, Node** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node* cur = *pp;
    A140f9dcb0 a;
    a.f8 = 0;
    int status = 0;
    S140f9dcb0 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_BSRagdollContactListenerModifierInterfac(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSRagdollContactListenerModifierInterfac_2

// @f4 0x140f9dd90
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSRagdollContactListenerModifierInterfac {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BSRagdollContactListenerModifierInterfac_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BSRagdollContactListenerModifierInterfac(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BSRagdollContactListenerModifierInterfac_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9de30
namespace ns_BSTBTreePolicy_IterateNode_BSRagdollContactListenerModifierInterfac {
int lambda_b0481963_operator_call(void* a, void* b);

struct Node {
    void* items[6];
    Node* kids[1];
};

int BSTBTreePolicy_IterateNode_BSRagdollContactListenerModifierInterfac(Node* node, void** arg)
{
    uint32_t count = *(uint32_t*)((uint8_t*)node + 0x68);
    int r = 1;
    if (count != 0)
    {
        Node** kid = (Node**)((uint8_t*)node + 0x30);
        void** item = (void**)node;
        do
        {
            if (*kid)
            {
                r = BSTBTreePolicy_IterateNode_BSRagdollContactListenerModifierInterfac(*kid, arg);
                if (r != 1)
                    return r;
            }
            r = lambda_b0481963_operator_call(*arg, *item);
            if (r != 1)
                return r;
            kid++;
            item++;
            count--;
        } while (count != 0);
        if (*kid)
            r = BSTBTreePolicy_IterateNode_BSRagdollContactListenerModifierInterfac(*kid, arg);
        return r;
    }
    return 1;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9dec0
namespace ns_BSTScatterTableBase_KillTable_BSRagdollContactListenerModifierInterfac {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

struct RefObj {
    virtual void v0();
    virtual void Destroy();
    int refs;
};

struct Entry {
    RefObj* ref;
    void* key;
};

struct Table {
    char pad0[4];
    uint32_t size;
    uint32_t capacity;
    uint32_t free;
    char pad1[0x10];
    Entry* entries;

    void BSTScatterTableBase_KillTable_BSRagdollContactListenerModifierInterfac(void (*callback)(Entry*, Entry*), bool freeMemory);
};

void Table::BSTScatterTableBase_KillTable_BSRagdollContactListenerModifierInterfac(void (*callback)(Entry*, Entry*), bool freeMemory)
{
    Entry* e = entries;
    if (e) {
        uint32_t n = size;
        if (n) {
            do {
                --n;
                if (e->key) {
                    callback(e, e);
                    RefObj* r = e->ref;
                    e->key = 0;
                    if (r && AtomicDecrement((long*)&r->refs) == 0)
                        r->Destroy();
                }
                ++e;
            } while (n != 0);
        }
        if (freeMemory) {
            Entry* block = entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
            size = 0;
            entries = 0;
        }
    } else {
        size = 0;
    }
    capacity = size;
    free = size;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9df90
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSRagdollContactListenerModifierInterfac {
struct NiObj {
    uint64_t unk00;
    volatile long refCount;
};

struct NiPtr {
    NiObj* ptr;
    NiPtr(const NiPtr& other) : ptr(other.ptr) {
        NiObj* p = other.ptr;
        if (p) { _InterlockedIncrement(&p->refCount); }
        ptr = p;
    }
};

struct ScatterEntry {
    NiPtr key;
    ScatterEntry* next;
    ScatterEntry(const NiPtr& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSRagdollContactListenerModifierInterfac(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, NiObj* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const NiPtr* key);
};

// src: PC_PDB_2019 0x140f9df90
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const NiPtr* key) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.ptr == key->ptr) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSRagdollContactListenerModifierInterfac(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.ptr, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9e110
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSRagdollContactListenerModifierInterfac {
void BSTBTreePolicy_InsertEntryAtRoot_BSRagdollContactListenerModifierInterfac(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_BSRagdollContactListenerModifierInterfac(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSRagdollContactListenerModifierInterfac(first, second, third, fourth, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9e130
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSRagdollContactListenerModifierInterfac {
struct KeyObject;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& crc, const KeyObject* value, uint32_t seed);

// Reference-counted key held by pointer.
struct KeyPointer
{
    KeyObject* object;
};

struct ScatterEntry
{
    KeyObject* key;
    ScatterEntry* next;
};

// Hash table keyed by an object pointer (entries at +0x20).
struct KeyedTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    ScatterEntry* sentinel;
    void* unk18;
    ScatterEntry* entries;

    int BSTScatterTableKernel_SetAtIfNotPresent_BSRagdollContactListenerModifierInterfac(ScatterEntry* table, uint32_t hash, const KeyPointer& key, const void* value, const void* extra);
    void BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac();
    bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSRagdollContactListenerModifierInterfac(const KeyPointer& key, const void* value, const void* extra);
};

// Inserts the key, growing the table until the insert finds room.
bool KeyedTable::BSTScatterTableBase_SetAtIfNotPresentImpl_BSRagdollContactListenerModifierInterfac(const KeyPointer& key, const void* value, const void* extra)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, key.object, 0);
    uint32_t hash = crc;
    int result;
    while ((result = BSTScatterTableKernel_SetAtIfNotPresent_BSRagdollContactListenerModifierInterfac(entries, hash, key, value, extra)) == 0)
        BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac();
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9e1d0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b2dc7135 {
class SceneNode;

class CollisionObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void Unk0D();
	virtual void Unk0E();
	virtual void Unk0F();
	virtual void Unk10();
	virtual void Unk11();
	virtual void Unk12();
	virtual void Unk13();
	virtual void Unk14();
	virtual void Unk15();
	virtual void Unk16();
	virtual void Unk17();
	virtual void Unk18();
	virtual void* GetBody();  // C8

	const uint32_t* bhkNPCollisionObject_GetBodyId(uint32_t& a_out);
	void* bhkNPCollisionObject_AccessWorld();
};

void UnsubscribeFromBodyContact_hknpBodyId_hknpBSWorld_bool(uint32_t a_value, void* a_body, bool a_flag);

class SceneObject
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual SceneNode* AsNode();  // 20

	uint8_t          unk008[0xF8];
	CollisionObject* collision;  // 100
};

class SceneNode : public SceneObject
{
public:
	SceneObject* GetAt(uint32_t a_index) const { return children[a_index]; }

	uint8_t       unk108[0x20];
	SceneObject** children;    // 128
	uint16_t      capacity;    // 130
	uint16_t      childCount;  // 132
};

uint32_t BSVisit_TraverseScenegraphNPCollision_lambda_b2dc7135(SceneObject* a_object, void* a_context)
{
	uint32_t result = 0;
	if (a_object) {
		CollisionObject* collision = a_object->collision;
		if (collision && collision->GetBody()) {
			uint32_t value;
			const uint32_t* id = collision->bhkNPCollisionObject_GetBodyId(value);
			UnsubscribeFromBodyContact_hknpBodyId_hknpBSWorld_bool(*id, collision->bhkNPCollisionObject_AccessWorld(), true);
			result = 0;
		}
		SceneNode* node = a_object->AsNode();
		if (node) {
			uint32_t count = node->childCount;
			for (uint32_t i = 0; i < count && result != 1; ++i)
				result = BSVisit_TraverseScenegraphNPCollision_lambda_b2dc7135(node->GetAt(i), a_context);
		}
	}
	return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_b2dc7135

// @f4 0x140f9e2b0
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_500810f2 {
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

int lambda_500810f2_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_500810f2(Node* node, Context* context)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        Node* child = node->child;
        if (child && child->vtable->queryChild(child)) {
            result = lambda_500810f2_operator_call(context, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = node->vtable->getOwner(node);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_500810f2(item, context);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_500810f2

// @f4 0x140f9e390
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_79390127 {
extern "C" void BSTBTreePolicy_SetAtIfNotPresentImpl_bhkPhysicsSystem_bhkPhysicsSystem(void* set, void* a, void* b);

struct NiNode;
struct ColObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void* Check();
    uint8_t pad08[0x18];
    void* p20;
};
struct NiAVObject {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual NiNode* IsNode();
    uint8_t pad08[0xf8];
    ColObj* colObj;
};
struct NiNode : public NiAVObject {
    uint8_t pad108[0x20];
    NiAVObject** children;
    uint16_t arraySize;
    uint16_t childrenCount;
};
struct Functor {
    void* pSet;
    uint32_t operator()(ColObj* c) const {
        void* k = c->p20;
        BSTBTreePolicy_SetAtIfNotPresentImpl_bhkPhysicsSystem_bhkPhysicsSystem(pSet, &k, &k);
        return 0;
    }
};

// Recursively traverses scenegraph collision objects and applies the visitor.
// src: PC_PDB_2019 0x140f9e390
uint32_t Traverse(NiAVObject* obj, Functor& fn) {
    uint32_t res = 0;
    if (obj) {
        ColObj* col = obj->colObj;
        if (col && col->Check()) {
            res = fn(col);
        }
        NiNode* node = obj->IsNode();
        if (node) {
            uint32_t count = node->childrenCount;
            for (uint32_t i = 0; i < count && res != 1; ++i) {
                NiAVObject* child = node->children[i];
                res = Traverse(child, fn);
            }
        }
    }
    return res;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_79390127

// @f4 0x140f9e460
namespace ns_hkMemoryAllocator_bufAlloc_unsigned_int {
typedef float Element;

struct Allocator
{
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void* AllocateBufferWithSize(int& bytes);
    Element* hkMemoryAllocator_bufAlloc_unsigned_int(int& count);
};

// src: New Vegas Havok buffer allocation reference.
Element* Allocator::hkMemoryAllocator_bufAlloc_unsigned_int(int& count)
{
    const int stride = sizeof(Element);
    int bytes = count * stride;
    void* buffer = AllocateBufferWithSize(bytes);
    count = bytes / stride;
    return static_cast<Element*>(buffer);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_unsigned_int

// @f4 0x140f9e4b0
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_ctor {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x6e8.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x6e4];
    Member member;

    Holder* BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_ctor

// @f4 0x140f9e540
namespace ns_BSTBTree_ctor_BSRagdollContactListenerModifierInterfac {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BSRagdollContactListenerModifierInterfac(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9e590
namespace ns_BSTBTreePolicy_ctor_BSRagdollContactListenerModifierInterfac {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BSRagdollContactListenerModifierInterfac(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9e5e0
namespace ns_BSTHashMapBase_ctor_BSRagdollContactListenerModifierInterfac {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BSRagdollContactListenerModifierInterfac(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9e6d0
namespace ns_BSTScrapSet_bhkPhysicsSystem_ctor {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_bhkPhysicsSystem_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_bhkPhysicsSystem_ctor

// @f4 0x140f9e7f0
namespace ns_BSTSmallArray_ContactListenerData_20_ctor {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// A count, then a member at +0x6e8.  src: reasoned name
struct Holder {
    uint32_t count;
    char unknown004[0x6e4];
    Member member;

    Holder* BSTSmallArray_ContactListenerData_20_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts the count at 2147483648 and constructs the member.
Holder* Holder::BSTSmallArray_ContactListenerData_20_ctor()
{
    count = 2147483648;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSTSmallArray_ContactListenerData_20_ctor

// @f4 0x140f9e8b0
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_ctor {
// The heap every buffer's block comes from.
class Allocator;

extern Allocator hkContainerHeapAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray* hkArray_unsigned_int_hkContainerHeapAllocator_ctor(ItemArray* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray::Allocate(*reinterpret_cast<BufferHeap*>(&hkContainerHeapAllocator_s_alloc), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray::kNotOwned);
    return array;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_ctor

// @f4 0x140f9ea50
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_dtor {
extern "C" {
void ContactListenerData_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
void BSTArrayBase_dtor(void* member);
}

struct _140f9ea50_Elem {
    uint8_t bytes[88];
};

struct _SmallArr_140f9ea50 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* buf;
        uint8_t inlineBuf[1760];
    };
    uint32_t size;

    void* Data() { return local ? (void*)inlineBuf : buf; }
    void Clear();
};

// Destroys inline or heap elements in a small-buffer array, frees backing storage, and tears down the trailing member.
// src: reasoned name
void _SmallArr_140f9ea50::Clear() {
    if (Data()) {
        uint32_t n = size;
        _140f9ea50_Elem* p = (_140f9ea50_Elem*)Data();
        for (uint32_t i = 0; i < n; ++i) {
            ContactListenerData_dtor(&p[i]);
        }
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        size = 0;
    }
    BSTArrayBase_dtor(&size);
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_dtor

// @f4 0x140f9eb10
namespace ns_BSTBTreePolicy_dtor_BSRagdollContactListenerModifierInterfac {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_BSRagdollContactListenerModifierInterfac(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_BSRagdollContactListenerModifierInterfac();
};

void Tree::BSTBTreePolicy_dtor_BSRagdollContactListenerModifierInterfac() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_BSRagdollContactListenerModifierInterfac(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_BSRagdollContactListenerModifierInterfac(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9ebf0
namespace ns_BSTScatterTableBase_dtor_BSRagdollContactListenerModifierInterfac {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, uint32_t*) throw();

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class RefCounted
{
public:
    virtual void v0();
    virtual void DeleteThis();
    volatile long refCount;
};

struct Entry
{
    RefCounted* ref;      // 0x00
    void* object;                   // 0x08
};

void BSTScatterTableKernel_NoOpFunctor_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem(Entry* self, Entry* entry);

struct Table
{
    uint32_t pad00;
    uint32_t count;                 // 0x04
    uint32_t pad08;
    uint32_t pad0c;
    char pad10[0x10];
    Entry* entries;       // 0x20

    void BSTScatterTableBase_dtor_BSRagdollContactListenerModifierInterfac();
};

void Table::BSTScatterTableBase_dtor_BSRagdollContactListenerModifierInterfac()
{
    Entry* e = entries;
    if (e)
    {
        uint32_t n = count;
        if (n)
        {
            do
            {
                --n;
                if (e->object)
                {
                    BSTScatterTableKernel_NoOpFunctor_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem(e, e);
                    RefCounted* ref = e->ref;
                    e->object = 0;
                    if (ref && AtomicDecrement(&ref->refCount) == 0)
                        ref->DeleteThis();
                }
                ++e;
            } while (n);
        }
        Entry* memory = entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(memory, false);
        count = 0;
        pad08 = 0;
        entries = 0;
        pad0c = 0;
    }
    else
    {
        count = 0;
        pad08 = 0;
        pad0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9edc0
namespace ns_hkBitFieldBase_dtor_BSRagdollContactListenerModifierInterfac {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkBitFieldBase_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkBitFieldBase_dtor_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9ee20
namespace ns_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_dtor

// @f4 0x140f9ee80
namespace ns_hkRefPtr_BSRagdollContactListenerModifier_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_BSRagdollContactListenerModifier_dtor

// @f4 0x140f9eee0
namespace ns_hkRefPtr_hknpRagdoll_dtor {
class hkClass;

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void ReservedVirtual();
    virtual const hkClass* GetClassType() const;
    virtual void DeleteThisReferencedObject();

    struct ReferenceFields {
        uint16_t referenceCount;
        uint16_t memorySizeAndFlags;
    };

    union ReferenceState {
        ReferenceFields fields;
        volatile long packed;
    } reference;
};

// src: reasoned name from decrementing the packed Havok reference count and clearing the slot.
void ResetHavokReferenceSlot(hkReferencedObject*& slot)
{
    const uint32_t referenceCountMask = 0xffff;
    hkReferencedObject* object = slot;
    if (object && object->reference.fields.memorySizeAndFlags != 0) {
        long previous;
        long next;
        do {
            previous = object->reference.packed;
            const uint32_t bits = static_cast<uint32_t>(previous);
            next = static_cast<long>(bits ^ ((bits ^ (bits - 1)) & referenceCountMask));
        } while (_InterlockedCompareExchange(&object->reference.packed, next, previous) != previous);
        if ((next & referenceCountMask) == 0) {
            object->DeleteThisReferencedObject();
        }
    }
    slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpRagdoll_dtor

// @f4 0x140f9ef50
namespace ns_ContactListenerData_dtor {
struct Ref_hknpWorldCinfo_dtor {
 virtual void Delete(unsigned); virtual void slot1(); virtual void slot2(); virtual void Release();
 union { long refs; struct { unsigned short count, flags; }; };
 void Drop() { if(flags) { long old,next; do { old=refs; next=(old&0xffff0000)|((old-1)&0xffff); } while(_InterlockedCompareExchange(&refs,next,old)!=old); if((unsigned short)next==0) Release(); } }
};
inline void Reset(Ref_hknpWorldCinfo_dtor*& ptr) { if(ptr)ptr->Drop();ptr=0; }

struct Heap;struct HeapVtable{void* s0;void* s1;void* s2;void* s3;void(*Free)(Heap*,void*,int);};struct Heap{HeapVtable* vtable;void Free(void* p,int bytes){vtable->Free(this,p,bytes);}};extern Heap hkContainerHeapAllocator_s_alloc;
struct Array {void* data;int count,capacity;void Clear(){count=0;if(capacity>=0)hkContainerHeapAllocator_s_alloc.Free(data,(capacity&0x3fffffff)*4);data=0;capacity=0x80000000u;}};
struct Part_BSTScatterTableBase_dtor_BSRagdollContactListenerModifierInterfac {char bytes[0x28];void BSTScatterTableBase_dtor_BSRagdollContactListenerModifierInterfac();};
struct Object_ContactListenerData_dtor {void* first;Part_BSTScatterTableBase_dtor_BSRagdollContactListenerModifierInterfac part;Ref_hknpWorldCinfo_dtor* p30;Ref_hknpWorldCinfo_dtor* p38;Array array;void ContactListenerData_dtor();};
void Object_ContactListenerData_dtor::ContactListenerData_dtor(){array.Clear();Reset(p38);Reset(p30);part.BSTScatterTableBase_dtor_BSRagdollContactListenerModifierInterfac();}
}   // namespace ns_ContactListenerData_dtor

// @f4 0x140f9f050
namespace ns_hkBitField_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkBitField_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 4);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkBitField_dtor

// @f4 0x140f9f0c0
namespace ns_NiPointer_bhkPhysicsSystem_operator_assign_NiPointer_bhkPhysicsSystem {
class OwnedRef {
public:
    virtual ~OwnedRef();
    virtual void OnLastReference();
    volatile long referenceCount;
};

// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_bhkPhysicsSystem_operator_assign_NiPointer_bhkPhysicsSystem(OwnedRef** destination, OwnedRef* const* source) {
    auto next = *source;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_bhkPhysicsSystem_operator_assign_NiPointer_bhkPhysicsSystem

// @f4 0x140f9f110
namespace ns_hkRefPtr_BSRagdollContactListenerModifier_operator_assign {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_BSRagdollContactListenerModifier_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_BSRagdollContactListenerModifier_operator_assign

// @f4 0x140f9f1a0
namespace ns_hkRefPtr_hknpRagdoll_operator_assign {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hknpRagdoll_operator_assign(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpRagdoll_operator_assign

// @f4 0x140f9f3c0
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_0290a2ce_operator_call {
uint64_t bhkPhysicsSystem_ContainsBodyId(uint64_t, uint32_t);

bool BSTSetBase_SetForEachConstShimFunctor_lambda_0290a2ce_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t callResult1 = bhkPhysicsSystem_ContainsBodyId(value3, value2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value1);
    *reinterpret_cast<uint8_t*>(value5) = static_cast<uint8_t>(callResult1);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value1);
    const uint8_t value8 = *reinterpret_cast<const uint8_t*>(value7);
    return value8 == static_cast<uint8_t>(0);
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_0290a2ce_operator_call

// @f4 0x140f9f400
namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSRagdollContactListenerModifierInterfac {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSRagdollContactListenerModifierInterfac(void** self, uint32_t flags) {
    *self = BSTArrayBase_IAllocatorFunctor_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTArrayAllocatorFunctor_scalar_deleting_dtor_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9f450
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSRagdollContactListenerModifierInterfac {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();
	volatile long m_uiRefCount;
};

struct Object
{
	NiRefObject* p0;
	unsigned __int64 u8;
};


Object* BSTScatterTableEntry_scalar_deleting_dtor_BSRagdollContactListenerModifierInterfac(Object* apThis, unsigned int auiFlags)
{
	apThis->u8 = 0;
	if (NiRefObject* p0 = apThis->p0)
	{
		if (_InterlockedDecrement(&p0->m_uiRefCount) == 0)
			p0->DeleteThis();
	}
	if (auiFlags & 1)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Instance_cbuffer.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9f4c0
namespace ns_BSRagdollContactListenerModifierInterface_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_68;
extern const void* const BSRagdollContactListenerModifierInterface_vftable[];
void BSIRagdollContactListenerModifierSingleton_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSRagdollContactListenerModifierInterface; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSRagdollContactListenerModifierInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSRagdollContactListenerModifierInterface_vftable;
    BSTSingletonSDMBase_pinstanceS_68 = nullptr;
    BSIRagdollContactListenerModifierSingleton_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSRagdollContactListenerModifierInterface_scalar_deleting_dtor

// @f4 0x140f9f530
namespace ns_ContactListenerData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void ContactListenerData_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* ContactListenerData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    ContactListenerData_dtor(apArg1, apArg2);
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
}   // namespace ns_ContactListenerData_scalar_deleting_dtor

// @f4 0x140f9f590
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSRagdollContactListenerModifierInterfac {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_BSRagdollContactListenerModifierInterfac(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9f5f0
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Add {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

extern const char BSTScatterTableKernel_deadbeef_254[];

// Havok hkArray (hkArrayBase layout: m_data, m_size, m_capacityAndFlags)
template <class T>
class hkArray
{
public:
    hkArray() throw() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct ContactListenerData_140f9f5f0
{
    ContactListenerData_140f9f5f0() throw()
        : pName(BSTScatterTableKernel_deadbeef_254), f0c(0), f10(0), f14(0),
          d28(0), d30(0), d38(0), d50(0) {}

    char pad00[0xc];
    uint32_t f0c;
    uint32_t f10;
    uint32_t f14;
    const char* pName;               // 0x18
    char pad20[0x8];
    uint64_t d28;
    uint64_t d30;
    uint64_t d38;
    hkArray<void*> contacts;         // 0x40
    uint32_t d50;
};

struct ContactListenerArray : public BSTSmallArrayHeapAllocator<0x6e0>
{
    BSTArrayBase base;

    uint32_t BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Add();
};

// src: PC_PDB_2019 0x140f9f5f0 (BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::Add)
uint32_t ContactListenerArray::BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Add()
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x6e0> > functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(ContactListenerData_140f9f5f0));
    if (index != 0xffffffff)
    {
        ContactListenerData_140f9f5f0* element = &((ContactListenerData_140f9f5f0*)GetData())[index];
        if (element)
            new (element) ContactListenerData_140f9f5f0();
    }
    return index;
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Add

// @f4 0x140f9f6b0
namespace ns_BSTArray_AddUninitialized_BSRagdollContactListenerModifierInterfac {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x6e0>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSRagdollContactListenerModifierInterfac();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSRagdollContactListenerModifierInterfac()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x6e0> > functor(this);
    return AddUninitialized(functor, oldCapacity, 88);
}
}   // namespace ns_BSTArray_AddUninitialized_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9f6f0
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSRagdollContactListenerModifierInterfac {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSRagdollContactListenerModifierInterfac(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9f740
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Allocate {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void BSTSmallArrayHeapAllocatorCore_Allocate(void*, int, int, int);
void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Allocate(Obj* self, int b, int c) { BSTSmallArrayHeapAllocatorCore_Allocate(self->m_value, b, c, 1760); }
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Allocate

// @f4 0x140f9f750
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSRagdollContactListenerModifierInterfac {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSRagdollContactListenerModifierInterfac(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9f7f0
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Clear {
extern "C" {
void ContactListenerData_dtor(void* elem);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* arr);
}

struct _Elem_140f9f7f0 {
    uint8_t raw[0x58];
    ~_Elem_140f9f7f0() { ContactListenerData_dtor(this); }
};

struct _SmallArr_140f9f7f0 {
    uint32_t cap : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapPtr;
        uint8_t inlineBuf[0x6e0];
    };
    uint32_t size;

    _Elem_140f9f7f0* Data() {
        return local ? (_Elem_140f9f7f0*)inlineBuf : (_Elem_140f9f7f0*)heapPtr;
    }

    static __forceinline void DestroyItems(_Elem_140f9f7f0* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_Elem_140f9f7f0();
            ++p;
        }
    }

    void ClearElements(bool freeMem);
};

// Destroys elements in inline-or-heap small array storage and optionally frees buffer.
// src: reasoned name
void _SmallArr_140f9f7f0::ClearElements(bool freeMem) {
    if (Data()) {
        uint32_t n = size;
        _Elem_140f9f7f0* p = Data();
        if (n) {
            DestroyItems(p, n);
        }
        if (freeMem) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Clear

// @f4 0x140f9f880
namespace ns_BSTBTreePolicy_ClearImpl_BSRagdollContactListenerModifierInterfac {
struct TreePage
{
    uint64_t keys[6];
    TreePage* nextFree;
};

struct PageReleasePolicy {};
struct PageTree;

void BSTBTreePolicy_ClearNode_BSRagdollContactListenerModifierInterfac(PageTree* tree, TreePage** root, const PageReleasePolicy* policy,
                   bool releaseStorage);
void BSTObjectArenaScrapAlloc_Deallocate(PageTree* tree, TreePage* page);

struct PageTree
{
    void* allocator;
    uint32_t size;
    uint32_t activeSlots;
    TreePage* root;
    TreePage* freePages;

    void BSTBTreePolicy_ClearImpl_BSRagdollContactListenerModifierInterfac(bool releaseStorage);
};

void PageTree::BSTBTreePolicy_ClearImpl_BSRagdollContactListenerModifierInterfac(bool releaseStorage)
{
    PageReleasePolicy policy;
    BSTBTreePolicy_ClearNode_BSRagdollContactListenerModifierInterfac(this, &root, &policy, releaseStorage);
    if (releaseStorage)
    {
        TreePage* page = freePages;
        if (page)
        {
            do
            {
                TreePage* released = page;
                page = page->nextFree;
                BSTObjectArenaScrapAlloc_Deallocate(this, released);
            } while (page);
        }
    }
    size = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9f970
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Deallocate {
class PinnedArrayAllocator;
void BSTSmallArrayHeapAllocatorCore_Deallocate(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Deallocate();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Deallocate()
{
    BSTSmallArrayHeapAllocatorCore_Deallocate(allocator);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Deallocate

// @f4 0x140f9f980
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSRagdollContactListenerModifierInterfac {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSRagdollContactListenerModifierInterfac(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9f9d0
namespace ns_BSTBTreePolicy_DeleteNode_BSRagdollContactListenerModifierInterfac {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BSRagdollContactListenerModifierInterfac(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9fa40
namespace ns_BSTArray_DestructItems_BSRagdollContactListenerModifierInterfac {
namespace {
    struct ContactListenerData;
}
extern void ContactListenerData_dtor(ContactListenerData* element);

namespace {
    struct ContactListenerData {
        unsigned char storage[88];
        ~ContactListenerData() { ContactListenerData_dtor(this); }
    };
}

template <unsigned int Bytes> class BSTSmallArrayHeapAllocator {
protected:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[Bytes];
    };

    void* GetData() {
        return (capacity & 0x80000000u) ? local : heap;
    }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140f9fa40
void BSTArray<ContactListenerData, BSTSmallArrayHeapAllocator<1760> >::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    ContactListenerData* elements = static_cast<ContactListenerData*>(GetData()) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        elements[i].~ContactListenerData();
}
}   // namespace ns_BSTArray_DestructItems_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9fb10
namespace ns_BSTScatterTableBase_GetAtImpl_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem {
struct Resource;

struct ResourcePointer {
    Resource* object;
};

struct ResourceEntry {
    ResourcePointer value;
    ResourceEntry* next;
};

struct ResourceSet {
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ResourceEntry* chainEnd;
    void* allocator;
    ResourceEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const Resource* key, uint32_t seed);
bool BSTScatterTableKernel_GetAt_BSRagdollContactListenerModifierInterfac(const ResourceSet*, ResourceEntry*, uint32_t hash,
    const ResourcePointer& key, ResourcePointer& result);

bool BSTScatterTableBase_GetAtImpl_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem(const ResourceSet* set, const ResourcePointer& key, ResourcePointer& result)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key.object, 0);
    return BSTScatterTableKernel_GetAt_BSRagdollContactListenerModifierInterfac(set, set->entries, hash, key, result);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem

// @f4 0x140f9fc50
namespace ns_BSTScatterTableKernel_GetNewEntry_BSRagdollContactListenerModifierInterfac {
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
HashEntry* BSTScatterTableKernel_GetNewEntry_BSRagdollContactListenerModifierInterfac(HashTable* table, HashEntry* entries)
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9fca0
namespace ns_BSTScatterTableKernel_GetOccupied_BSRagdollContactListenerModifierInterfac {
// BSTScatterTableKernel_GetOccupied_BSRagdollContactListenerModifierInterfac: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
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

Entry* BSTScatterTableKernel_GetOccupied_BSRagdollContactListenerModifierInterfac(Entry* a_begin, Entry* a_end)
{
    while (IsEmpty(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9fcc0
namespace ns_BSTScatterTableDefaultHashPolicy_NiPointer_bhkPhysicsSystem_Hash {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_NiPointer_bhkPhysicsSystem_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_NiPointer_bhkPhysicsSystem_Hash

// @f4 0x140f9fd50
namespace ns_BSTSingletonSDM_KillSDM_BSRagdollContactListenerModifierInterfac {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_68;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_BSRagdollContactListenerModifierInterfac() {
    if (BSTSingletonSDMBase_pinstanceS_68) {
        BSTSingletonSDMBase_pinstanceS_68->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_68 = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9fd80
namespace ns_BSTSingletonSDMBase_KillSDM_BSRagdollContactListenerModifierInterfac {
// BSRagdollContactListenerModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSRagdollContactListenerModifierInterface {
public:
    virtual ~BSRagdollContactListenerModifierInterface();
};

extern BSRagdollContactListenerModifierInterface* BSTSingletonSDMBase_pinstanceS_68_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSRagdollContactListenerModifierInterface,BSTSingletonSDMOpStaticBuffer<BSRagdollContactListenerModifierInterface>>>
struct BSRagdollContactListenerModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSRagdollContactListenerModifierInterfaceSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_68_global) {
        BSTSingletonSDMBase_pinstanceS_68_global->~BSRagdollContactListenerModifierInterface();
        BSTSingletonSDMBase_pinstanceS_68_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9fdb0
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_MoveItems {
struct Anonymous_namespace_ContactListenerData;  // `anonymous_namespace'::ContactListenerData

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

// BSTArray<`anonymous_namespace'::ContactListenerData, BSTSmallArrayHeapAllocator<1760>>
struct Anonymous_namespace_ContactListenerDataArraySmall1760 : BSTSmallArrayHeapAllocator<1760>, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }
};

// Moves count items from srcIndex to destIndex inside the block.
void Anonymous_namespace_ContactListenerDataArraySmall1760::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(GetData(), destIndex, srcIndex, count, 88  /* sizeof(`anonymous_namespace'::ContactListenerData) */);
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_MoveItems

// @f4 0x140f9fdf0
namespace ns_BSTBTreePolicy_MoveToNode_BSRagdollContactListenerModifierInterfac {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_BSRagdollContactListenerModifierInterfac(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9fe70
namespace ns_BSTBTreePolicy_NewNode_BSRagdollContactListenerModifierInterfac {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BSRagdollContactListenerModifierInterfac(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9fec0
namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem

// @f4 0x140f9fed0
namespace ns_BSTSmallArrayHeapAllocator_1760_QAllocSize {
unsigned int BSTSmallArrayHeapAllocator_1760_QAllocSize(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_1760_QAllocSize

// @f4 0x140f9fee0
namespace ns_BSTSmallArrayHeapAllocator_1760_QBuffer {
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
};

void* BSTSmallArrayHeapAllocator_1760_QBuffer(TaggedPointer* object)
{
    if ((object->flags & 0x80000000u) != 0)
        return &object->value;
    return object->value;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_1760_QBuffer

// @f4 0x140f9ff00
namespace ns_BSTScatterTableEntry_QKey_BSRagdollContactListenerModifierInterfac {
// Hands the object back unchanged; used where a predicate wants the pointer.
void* BSTScatterTableEntry_QKey_BSRagdollContactListenerModifierInterfac(void* apObject)
{
    return apObject;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9ff10
namespace ns_BSTSetKeyValuePolicy_QKey_BSRagdollContactListenerModifierInterfac {
void* BSTSetKeyValuePolicy_QKey_BSRagdollContactListenerModifierInterfac(void* value)
{
    return value;
}
}   // namespace ns_BSTSetKeyValuePolicy_QKey_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9ff20
namespace ns_BSTScrapSet_Entry_QKey_BSRagdollContactListenerModifierInterfac {
void* BSTScrapSet_Entry_QKey_BSRagdollContactListenerModifierInterfac(void* value)
{
    return value;
}
}   // namespace ns_BSTScrapSet_Entry_QKey_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9ff30
namespace ns_BSTBTreePolicy_Node_QLeftEntryNode_BSRagdollContactListenerModifierInterfac {
// BSTBTreePolicy_Node_QLeftEntryNode_BSRagdollContactListenerModifierInterfac: indexed qword field getter, table at 0x30.
// src: reasoned â€” unsigned index keeps the zero-extend + scaled load (L37).
long long BSTBTreePolicy_Node_QLeftEntryNode_BSRagdollContactListenerModifierInterfac(void* self, unsigned int index) {
    return *(long long*)((char*)self + 0x30 + (size_t)index * 8);
}
}   // namespace ns_BSTBTreePolicy_Node_QLeftEntryNode_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9ff40
namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BSRagdollContactListenerModifierInterfac {
struct Self {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28;
    void* value;
};

// src: reasoned — returns the element after the one indexed
void* BSTBTreePolicy_Node_QRightEntryNode_BSRagdollContactListenerModifierInterfac(Self* self, unsigned int index)
{
    return (&self->value)[index + 1];
}
}   // namespace ns_BSTBTreePolicy_Node_QRightEntryNode_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9ff50
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSRagdollContactListenerModifierInterfac {
extern char BSTScatterTableKernel_deadbeef_254;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BSRagdollContactListenerModifierInterfac() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BSRagdollContactListenerModifierInterfac() const
{
    return &BSTScatterTableKernel_deadbeef_254;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9ff60
namespace ns_BSTScatterTableEntry_QValue_BSRagdollContactListenerModifierInterfac {
void* BSTScatterTableEntry_QValue_BSRagdollContactListenerModifierInterfac(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9ff70
namespace ns_BSTSetKeyValuePolicy_QValue_BSRagdollContactListenerModifierInterfac {
void* BSTSetKeyValuePolicy_QValue_BSRagdollContactListenerModifierInterfac(void* value)
{
    return value;
}
}   // namespace ns_BSTSetKeyValuePolicy_QValue_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9ff80
namespace ns_BSTScrapSet_Entry_QValue_BSRagdollContactListenerModifierInterfac {
void* BSTScrapSet_Entry_QValue_BSRagdollContactListenerModifierInterfac(void* value)
{
    return value;
}
}   // namespace ns_BSTScrapSet_Entry_QValue_BSRagdollContactListenerModifierInterfac

// @f4 0x140f9ff90
namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Reallocate {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x6E0>>::Reallocate (vtable slot 1).  src: RTTI
// The shared template cannot take a member named BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Reallocate, so this stand-in repeats its layout.
// BSTSmallArrayHeapAllocatorCore_Reallocate: the small-array allocator's Reallocate, given the size of its inline buffer last.
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);

struct BSTSmallArrayAllocatorFunctor6E0
{
    bool BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

    void* vtable;     // +00
    void* allocator;  // +08
};

bool BSTSmallArrayAllocatorFunctor6E0::BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
{
    return BSTSmallArrayHeapAllocatorCore_Reallocate(allocator, minCount, frontCount, shiftCount, backCount, itemSize, 0x6E0);
}
}   // namespace ns_BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_1760_Reallocate

// @f4 0x140f9fff0
namespace ns_BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac* next;
};

struct Table_BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac* entries;
};

void BSTScatterTableKernel_SetAt_BSRagdollContactListenerModifierInterfac(Table_BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac* table, Entry_BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac* source);

void BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac(Table_BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac* entries = (Entry_BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac), 0, false);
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
        Entry_BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BSRagdollContactListenerModifierInterfac(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac

// @f4 0x140fa0120
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Remove {
struct Elem {
    uint8_t unk00[0x58];
};

struct SmallArr {
    uint32_t capacity;
    uint32_t unk04;
    union {
        Elem* heap;
        Elem local[20];
    };
    BSTArrayBase base;
};

extern void ContactListenerData_dtor(Elem* elem);

void BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Remove(SmallArr* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        uint32_t isLocal = arr->capacity >> 31;
        Elem* d = isLocal ? arr->local : arr->heap;
        if (d) {
            Elem* p = isLocal ? arr->local : arr->heap;
            if (size) {
                size_t i = size;
                do {
                    ContactListenerData_dtor(p);
                    ++p;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
    } else {
        Elem* d = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
        Elem* p = d + index;
        if (count) {
            size_t i = count;
            do {
                ContactListenerData_dtor(p);
                ++p;
                --i;
            } while (i);
        }
        uint32_t moveCount = arr->base.size - index - count;
        Elem* d2 = (arr->capacity & 0x80000000) ? arr->local : arr->heap;
        arr->base.MoveItems(d2, index, index + count, moveCount, sizeof(Elem));
        arr->base.size -= count;
    }
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_Remove

// @f4 0x140fa0370
namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_RemoveFast_u_int_u_int {
// One 0x58-byte element.
struct Entry
{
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
};

// Storage for up to 20 entries in place, or a heap block.
struct EntryAllocator
{
    uint32_t capacity;          // bit 31 set while the inline storage is used
    uint32_t unk04;
    union
    {
        Entry inlineItems[20];
        Entry* heapItems;
    };

    // The entries' storage: the inline block or the heap block.
    Entry* GetItems()
    {
        if (capacity & 0x80000000)
            return inlineItems;
        return heapItems;
    }
};

// The array: its storage, then the shared array header with the size at 0x6e8.
struct EntryArray : EntryAllocator, BSTArrayBase
{
};

void ContactListenerData_dtor(Entry* entry);

// Removes count entries starting at index: releases each one, then moves the tail down over them.
void BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_RemoveFast(EntryArray* array, uint32_t index, uint32_t count)
{
    uint32_t tail = array->size - index - count;
    uint32_t moved = tail < count ? tail : count;
    Entry* item = array->GetItems() + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        ContactListenerData_dtor(item);
        ++item;
    }
    uint32_t source = array->size - moved;
    array->MoveItems(array->GetItems(), index, source, moved, sizeof(Entry));
    array->size -= count;
}
}   // namespace ns_BSTArray_ContactListenerData_BSTSmallArrayHeapAllocator_1760_RemoveFast_u_int_u_int

// @f4 0x140fa0450
namespace ns_BSTScatterTableKernel_SetAt_BSRagdollContactListenerModifierInterfac {
struct SetEntry
{
    uint64_t key;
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

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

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
bool BSTScatterTableKernel_SetAt_BSRagdollContactListenerModifierInterfac(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_BSRagdollContactListenerModifierInterfac

// @f4 0x140fa0600
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_bhkPhysicsSystem_bhkPhysicsSystem {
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
bool BSTBTreePolicy_InsertEntry_BSRagdollContactListenerModifierInterfac(Tree* tree, TreeNode* node, uint32_t& splitNeeded,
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

bool BSTBTreePolicy_SetAtIfNotPresentImpl_bhkPhysicsSystem_bhkPhysicsSystem(Tree* tree, const uint64_t& key, const uint64_t& value) {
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
    bool inserted = BSTBTreePolicy_InsertEntry_BSRagdollContactListenerModifierInterfac(tree, oldRoot, splitNeeded, split, key, value, position, true);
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
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_bhkPhysicsSystem_bhkPhysicsSystem

// @f4 0x140fa0720
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry
{
	unsigned __int64 m_key;           // 00
	ScatterEntry* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_BSRagdollContactListenerModifierInterfac(ScatterEntry* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_BSRagdollContactListenerModifierInterfac(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash_BSRagdollContactListenerModifierInterfac();
	return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_NiPointer_bhkPhysicsSystem_NiPointer_bhkPhysicsSystem

// @f4 0x140fa0820
namespace ns_BSTBTreePolicy_ShiftRight_BSRagdollContactListenerModifierInterfac {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_BSRagdollContactListenerModifierInterfac(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSRagdollContactListenerModifierInterfac

// @f4 0x140fa0890
namespace ns_hkArrayBase_unsigned_int_reserve {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Grows the block to room for at least n items (doubling).  src: modding community (Buffout 4 PDB)
template <>
hkResult hkArrayBase<uint32_t>::_reserve(hkMemoryAllocator& allocator, int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        return hkArrayUtil::hkArrayUtil_reserve(allocator, this, newCapacity, sizeof(uint32_t));
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkArrayBase_unsigned_int_reserve

// @f4 0x140fa08f0
namespace ns_hkArrayBase_unsigned_int_setSize_hkMemoryAllocator_int {
// src: Havok (hkArrayBase<T>::_setSize for a 4-byte element): sets the size to n, first reserving
// max(n, twice the capacity) through hkArrayUtil::_reserve when the capacity is too small.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element
{
    char data[0x4];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase140fa08f0
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void hkArrayBase140fa08f0<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size = n;
}

template class hkArrayBase140fa08f0<Element>;
}   // namespace ns_hkArrayBase_unsigned_int_setSize_hkMemoryAllocator_int

// @f4 0x140fa0970
namespace ns_hkBitFieldBase_assignRange {
typedef uint32_t hkUint32;

struct hkContainerHeapAllocator;

template<typename T, typename Allocator>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, unsigned N, typename Allocator = hkContainerHeapAllocator>
class hkInplaceArray : public hkArray<T, Allocator>
{
public:
    T m_storage[N];
};

namespace hkString
{
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void memSet4(void* dst, const int value, int numWords)
    {
        hkUint32* dst32 = reinterpret_cast<hkUint32*>(dst);
        for (int i = numWords - 1; i >= 0; --i)
            *(dst32++) = value;
    }
}

template<typename ARRAY>
struct hkBitFieldStorage
{
    ARRAY m_words;
    int m_numBits;
};

template<typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    T* m_localMemory;
};

template<typename STORAGE>
class hkBitFieldBase
{
public:
    void assignRange(int startBit, int numBits, int bitVal);

    STORAGE m_storage;
};

// Sets bits [startBit, startBit + numBits) to bitVal (0 or 1).
// src: PC_PDB_2019 0x140fa0970
template<typename STORAGE>
void hkBitFieldBase<STORAGE>::assignRange(int startBit, int numBits, int bitVal)
{
    const int endBit = startBit + numBits;
    const int startWord = startBit >> 5;
    const int endWord = endBit >> 5;
    const hkUint32 startMask = 0xffffffff << (startBit & 31);
    const hkUint32 endMask = ~(0xffffffff << (endBit & 31));
    const hkUint32 fillValue = hkUint32(-bitVal);
    hkUint32* words = m_storage.m_words.m_data;

    if (startWord != endWord)
    {
        words[startWord] = (words[startWord] & ~startMask) | (fillValue & startMask);
        if (endMask)
            words[endWord] = (words[endWord] & ~endMask) | (fillValue & endMask);
        hkString::memSet4(&words[startWord + 1], fillValue, endWord - startWord - 1);
    }
    else
    {
        const hkUint32 mask = startMask & endMask;
        if (mask)
            words[startWord] = (words[startWord] & ~mask) | (fillValue & mask);
    }
}

template void hkBitFieldBase<hkBitFieldStorage<hkArray<hkUint32, hkContainerHeapAllocator> > >::assignRange(int startBit, int numBits, int bitVal);
}   // namespace ns_hkBitFieldBase_assignRange

// @f4 0x140fa0bf0
namespace ns_hkString_memSet4 {
// Reasoned: fills count 32-bit values.
void hkString_memSet4(uint32_t* values, uint32_t value, int32_t count)
{
    for (int32_t i = count - 1; i >= 0; --i)
        *values++ = value;
}
}   // namespace ns_hkString_memSet4

// @f4 0x140fa0c10
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_reserve {
struct Container {
    char pad00[0xc];
    uint32_t capacityAndFlags;   // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(uint32_t* result, void* info, Container* self, int newCapacity, int mode);

uint32_t* hkArray_unsigned_int_hkContainerHeapAllocator_reserve(Container* self, uint32_t* result, int wanted)
{
    int capacity = self->capacityAndFlags & 0x3fffffff;
    if (capacity < wanted)
    {
        int grown = capacity * 2;
        if (wanted < grown)
            wanted = grown;
        hkArrayUtil_reserve(result, &hkContainerHeapAllocator_s_alloc, self, wanted, 4);
        return result;
    }
    *result = 0;
    return result;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_reserve

// @f4 0x140fa0c70
namespace ns_hkBitFieldBase_resize {
typedef int32_t hkResult;

// Reserves room in a Havok array and reports success through result.
// src: reasoned name
extern "C" hkResult* hkArrayUtil_reserve(hkResult* result, void* allocator, void* array, int numElem, int elemSize);

// The engine's default array allocator.  src: reasoned name
extern "C" uint8_t hkContainerHeapAllocator_s_alloc[];

// A bit set: a word array plus the bit count it currently represents.
// src: reasoned name
struct BitArray
{
    uint32_t* m_pWords;             // 0x00
    int32_t m_iSize;                // 0x08
    uint32_t m_uiCapacityAndFlags;  // 0x0c
    int32_t m_iBitCount;            // 0x10
};

// src: reasoned name — sets the bit count and grows the word array to fit.
void hkBitFieldBase_resize(BitArray* self, void* unused, int32_t bitCount)
{
    int32_t& count = self->m_iBitCount;
    count = bitCount;

    int32_t words = (bitCount + 31) >> 5;
    int32_t capacity = (int32_t)(self->m_uiCapacityAndFlags & 0x3fffffff);

    if (capacity < words)
    {
        int32_t grow = words;
        int32_t doubled = capacity + capacity;
        if (grow < doubled)
            grow = doubled;

        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, self, grow, 4);
    }

    self->m_iSize = words;
}
}   // namespace ns_hkBitFieldBase_resize

// @f4 0x140fa0ce0
namespace ns_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_resize {
// src: Havok (hkBitField: hkArray<hkUint32> words plus the bit count): resizes to numBits bits, keeping one 32-bit
// word per 32 bits (hkArray::setSize through hkArrayUtil::_reserve with the container allocator when it must grow).
// The first argument is not used.

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArray<hkUint32>)
struct WordArray
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void setSize(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(uint32_t));
        }
        m_size = n;
    }

    uint32_t* m_data;          // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkBitField)
class hkBitField140fa0ce0
{
public:
    void resize(int unused, int numBits);

    WordArray m_words;   // 00
    int m_numBits;                // 10
};

void hkBitField140fa0ce0::resize(int unused, int numBits)
{
    m_numBits = numBits;
    m_words.setSize((numBits + 31) >> 5);
}
}   // namespace ns_hkBitFieldStorage_hkArray_unsigned_int_hkContainerHeapAllocator_resize

// @f4 0x140fa0d50
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_setSize_int {
// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator;

// Success or failure.  src: modding community (Buffout 4 PDB)
enum hkResultEnum {
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

// src: modding community (Buffout 4 PDB)
struct hkResult {
    hkResult(hkResultEnum value) : m_enum(value) {}

    hkResultEnum m_enum;
};

// Havok's untyped array growth.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    // hkArrayUtil::_reserve  // src: modding community (Buffout 4 PDB)
    static hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int requestedCapacity, int elementSize);
    // hkArrayUtil::_reserveMore  // src: modding community (Buffout 4 PDB)
    static void hkArrayUtil_reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    hkResult _reserve(hkMemoryAllocator& allocator, int n);
    T& _expandOne(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator Havok containers use)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// The allocator Havok containers use.  src: modding community (Buffout 4 PDB)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T, class Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n);
    hkResult reserveExactly(int n);
    void setSize(int n);
};

// Sets the item count, growing the block when needed.  src: modding community (Buffout 4 PDB)
template <>
void hkArray<uint32_t, hkContainerHeapAllocator>::setSize(int n)
{
    int capacity = getCapacity();
    if (capacity < n) {
        int doubled = capacity * 2;
        int newCapacity = n < doubled ? doubled : n;
        hkArrayUtil::hkArrayUtil_reserve(hkContainerHeapAllocator::get(), this, newCapacity, sizeof(uint32_t));
    }
    m_size = n;
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_setSize_int

// @f4 0x140fa0f10
namespace ns_hkBitFieldBase_trySetSize {
// src: Havok (hkBitField::setSizeAndFill shape: hkArray<hkUint32> words plus the bit count). Reserves one 32-bit
// word per 32 bits (hkArrayUtil::_reserve with the container allocator); on failure returns HK_FAILURE, otherwise
// resizes and fills the bits (hkBitFieldBase_setSizeAndFill) and returns HK_SUCCESS.

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    bool operator!=(int value) const { return m_enum != value; }

    int m_enum;
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// src: Havok (hkArray<hkUint32>)
struct WordArray
{
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    hkResult reserve(int n)
    {
        if (getCapacity() < n) {
            int capacity2 = 2 * getCapacity();
            int newCapacity = (n < capacity2) ? capacity2 : n;
            return hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(uint32_t));
        }
        return hkResult(0);
    }

    uint32_t* m_data;          // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkBitField)
class hkBitField140fa0f10
{
public:
    hkResult setSizeAndFill(int startBit, int numBits, int fillValue);
    void hkBitFieldBase_setSizeAndFill(int startBit, int numBits, int fillValue);

    WordArray m_words;   // 00
    int m_numBits;                // 10
};

hkResult hkBitField140fa0f10::setSizeAndFill(int startBit, int numBits, int fillValue)
{
    hkResult result = m_words.reserve((numBits + 31) >> 5);
    if (result != 0)
        return hkResult(1);
    hkBitFieldBase_setSizeAndFill(startBit, numBits, fillValue);
    return hkResult(0);
}
}   // namespace ns_hkBitFieldBase_trySetSize

// @f4 0x142ab41e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac();

void init_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac

// @f4 0x142ab41f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac_2();

void init_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac_2

// @f4 0x142ab4200
namespace ns_init_ContactListenerDataA {
struct GlobalObject;
extern GlobalObject ContactListenerDataA_iSize;
void BSTArrayBase_ctor(GlobalObject* object);
void atexit_ContactListenerDataA();
int atexit_atonexit(void (*function)());

// Constructs a global object and schedules its destruction.
int init_ContactListenerDataA()
{
    BSTArrayBase_ctor(&ContactListenerDataA_iSize);
    return atexit_atonexit(atexit_ContactListenerDataA);
}
}   // namespace ns_init_ContactListenerDataA

// @f4 0x142ab4220
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSRagdollContactListenerModifierInterfac {
extern unsigned char EmptyIdentifierSC_BSRagdollContactListenerModifierInterfac[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSRagdollContactListenerModifierInterfac()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSRagdollContactListenerModifierInterfac, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSRagdollContactListenerModifierInterfac

// @f4 0x142ab4230
namespace ns_init_QueueLock {
extern uint32_t QueueLock_uiLockCount;

void init_QueueLock()
{
    QueueLock_uiLockCount = 0;
}
}   // namespace ns_init_QueueLock

// @f4 0x142ab4240
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac {
extern float fHk2BSScaleSC_BSRagdollContactListenerModifierInterfac;
extern float fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac()
{
    fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac = 1.0f / fHk2BSScaleSC_BSRagdollContactListenerModifierInterfac;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac

// @f4 0x142ab4260
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSRagdollContactListenerModifierInterfac {
extern float fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac;
extern float vBS2HkScaleSC_BSRagdollContactListenerModifierInterfac;
extern float vBS2HkScaleSC_m128_f32_1_BSRagdollContactListenerModifierInterfac;
extern float vBS2HkScaleSC_m128_f32_2_BSRagdollContactListenerModifierInterfac;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BSRagdollContactListenerModifierInterfac()
{
    vBS2HkScaleSC_BSRagdollContactListenerModifierInterfac = fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac;
    vBS2HkScaleSC_m128_f32_1_BSRagdollContactListenerModifierInterfac = fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac;
    vBS2HkScaleSC_m128_f32_2_BSRagdollContactListenerModifierInterfac = fBS2HkScaleSC_BSRagdollContactListenerModifierInterfac;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSRagdollContactListenerModifierInterfac

// @f4 0x142ab4290
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSRagdollContactListenerModifierInterfac {
extern float fHk2BSScaleSC_BSRagdollContactListenerModifierInterfac;
extern float vHk2BSScaleSC_BSRagdollContactListenerModifierInterfac;
extern float vHk2BSScaleSC_m128_f32_1_BSRagdollContactListenerModifierInterfac;
extern float vHk2BSScaleSC_m128_f32_2_BSRagdollContactListenerModifierInterfac;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BSRagdollContactListenerModifierInterfac()
{
    vHk2BSScaleSC_BSRagdollContactListenerModifierInterfac = fHk2BSScaleSC_BSRagdollContactListenerModifierInterfac;
    vHk2BSScaleSC_m128_f32_1_BSRagdollContactListenerModifierInterfac = fHk2BSScaleSC_BSRagdollContactListenerModifierInterfac;
    vHk2BSScaleSC_m128_f32_2_BSRagdollContactListenerModifierInterfac = fHk2BSScaleSC_BSRagdollContactListenerModifierInterfac;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSRagdollContactListenerModifierInterfac

// @f4 0x142be80a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac

// @f4 0x142be80b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSRagdollContactListenerModifierInterfac_2

// @f4 0x142be80c0
namespace ns_atexit_ContactListenerDataA {
struct ContactListenerData {
    uint8_t unk00[0x58];
};

struct ContactListenerDataA {
    uint32_t flag;
    uint8_t unk04[4];
    ContactListenerData* data;
};

struct ContactListenerCount {
    uint32_t count;
};

extern ContactListenerDataA ContactListenerDataA_2;
extern ContactListenerCount ContactListenerDataA_iSize;

void ContactListenerData_dtor(ContactListenerData* entry);
extern "C" void* BSTSmallArrayHeapAllocatorCore_Deallocate(void* allocator);
extern "C" void BSTArrayBase_dtor(ContactListenerCount* array);

// src: PC_PDB_2019 0x142be80c0
__forceinline void Help_1(uint32_t flagBits, ContactListenerData*& current, ContactListenerData* data, uint32_t count)
{
    if (flagBits == 0)
        current = data;

    if (count != 0)
    {
        int64_t remaining = count;
        do
        {
            ContactListenerData_dtor(current);
            ++current;
        } while (--remaining != 0);
    }

    BSTSmallArrayHeapAllocatorCore_Deallocate(&ContactListenerDataA_2);
    ContactListenerDataA_iSize.count = 0;
}

void atexit_ContactListenerDataA()
{
    uint32_t flagBits = (&ContactListenerDataA_2.flag)[0] >> 31;
    ContactListenerData* data = ContactListenerDataA_2.data;

    if (flagBits != 0 || data != 0)
    {
        ContactListenerData* current = (ContactListenerData *)(&ContactListenerDataA_2.data);
        Help_1(flagBits, current, data, ((&ContactListenerDataA_iSize.count)[0]));
    }
    BSTArrayBase_dtor(&ContactListenerDataA_iSize);
}
}   // namespace ns_atexit_ContactListenerDataA
