// Functions of bsanimation/BSUniqueBehaviorServer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"

// @f4 0x141717890
namespace ns_UniqueBehaviorServer_KillSDM {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

struct Manager
{
    char pad00[0x18];
    char member18[0x30];
    char member48[0x10];
};

class Listener
{
public:
    virtual ~Listener();
};

void BSTScatterTableBase_dtor_BSUniqueBehaviorServer(void* member) throw();
void BSTScatterTableBase_dtor_BSUniqueBehaviorServer_2(void* member) throw();

extern Manager* BSTSingletonSDMBase_pinstanceS_332;
extern Listener* BSTSingletonSDMBase_pinstanceS_333;

void UniqueBehaviorServer_KillSDM()
{
    ScopedMemoryContext memoryContext(0x73);
    Manager* manager = BSTSingletonSDMBase_pinstanceS_332;
    if (manager)
    {
        BSTScatterTableBase_dtor_BSUniqueBehaviorServer(manager->member48);
        BSTScatterTableBase_dtor_BSUniqueBehaviorServer_2(manager->member18);
        BSTSingletonSDMBase_pinstanceS_332 = 0;
    }
    if (BSTSingletonSDMBase_pinstanceS_333)
    {
        BSTSingletonSDMBase_pinstanceS_333->~Listener();
        BSTSingletonSDMBase_pinstanceS_333 = 0;
    }
}
}   // namespace ns_UniqueBehaviorServer_KillSDM

// @f4 0x141717fd0
namespace ns_BSTArray_ConstructItems_BSUniqueBehaviorServer {
// The engine's dynamic array.  src: PC_PDB_2019
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    // src: PC_PDB_2019
    template <class A1>
    void ConstructItems(uint32_t index, uint32_t count, A1 first);
};

// A counted Havok reference; this copy constructor is shared by several element types.  src: PC_PDB_2019
struct hkRefPtr {
    hkRefPtr(const hkRefPtr& other);

    void* object;
};

// src: PC_PDB_2019
struct LoadedBehavior {
    hkRefPtr graph;
};

// Copy-constructs count elements starting at index.
// src: PC_PDB_2019 0x141717fd0
template <>
template <>
void BSTArray<LoadedBehavior, BSScrapArrayAllocator>::ConstructItems<const LoadedBehavior&>(uint32_t index, uint32_t count, const LoadedBehavior& first)
{
    LoadedBehavior* item = static_cast<LoadedBehavior*>(data) + index;
    for (uint32_t i = 0; i < count; ++i) {
        new (item) LoadedBehavior(first);
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructItems_BSUniqueBehaviorServer

// @f4 0x14171b7b0
namespace ns_UniqueBehaviorServerHelper_ReturnBehaviors {
class hkbBehaviorGraph;
struct LoadedBehavior {
  hkbBehaviorGraph *behavior;
};
template <class T, int N> class BSTSmallArray;
template <>
class BSTSmallArray<LoadedBehavior, 1>
    : public BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8>> {
  // The high capacity bit selects the inline element instead of a heap pointer.
  struct Buffer {
    unsigned capacity;
    union {
      LoadedBehavior *heap;
      LoadedBehavior storage[1];
    };
  };

public:
  const LoadedBehavior &operator[](unsigned i) const {
    const Buffer &buffer = *reinterpret_cast<const Buffer *>(ExtendedBuffer);
    return (buffer.capacity >> 31 ? buffer.storage : buffer.heap)[i];
  }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
class hkbBehaviorGraph {
public:
  void setData(class hkbBehaviorGraphData *);
};
class IDDQueueCollection;
class BehaviorCleanupQueue;
// The queue takes the address of the loaded graph handle and a separate cleanup queue.
extern void IDDQueueCollection_AddToQueue_BSUniqueBehaviorServer(IDDQueueCollection *, hkbBehaviorGraph *const &,
                          BehaviorCleanupQueue *);
namespace BShkbUtils {
void ClearLoadedBehaviorInfo(hkbBehaviorGraph &);
}
struct BehaviorGraphCounts {
  unsigned count : 31;
  unsigned returned : 1;
};
template <class V> struct BehaviorMap {
  struct Slot {
    hkbBehaviorGraph *key;
    V value;
    Slot *next;
    Slot(hkbBehaviorGraph *const &k, const V &v, Slot *n) : key(k), value(v), next(n) {}
  };

  unsigned policy;
  unsigned capacity, freeCount, freeIndex;
  Slot *sentinel;
  void *allocator;
  Slot *entries;

  static unsigned hash(hkbBehaviorGraph *graph) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(graph), 0);
    return crc;
  }
  bool get(hkbBehaviorGraph *key, V &value) const {
    unsigned crc = hash(key);
    Slot *found = 0;
    if (entries) {
      Slot *entry = entries + (crc & (size_t)(capacity - 1));
      if (entry && entry->next) {
        do {
          if (entry->key == key) {
            found = entry;
            break;
          }
          entry = entry->next;
        } while (entry && entry != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
  __forceinline void remove(hkbBehaviorGraph *key) {
    unsigned crc = hash(key);
    if (!entries)
      return;
    Slot *entry = entries + (crc & (size_t)(capacity - 1));
    if (!entry->next)
      return;
    Slot *previous = 0;
    do {
      if (entry->key == key) {
        Slot *next = entry->next;
        if (next == sentinel) {
          if (previous)
            previous->next = sentinel;
          entry->next = 0;
          ++freeCount;
          return;
        } else {
          entry->next = 0;
          memcpy_s(entry, sizeof(Slot), next, sizeof(Slot));
          next->next = 0;
          ++freeCount;
          return;
        }
      }
      previous = entry;
      entry = entry->next;
    } while (entry != sentinel);
  }
  void set(hkbBehaviorGraph *const &key, const V &value);
};
typedef BehaviorMap<BehaviorGraphCounts> GraphTable;
typedef GraphTable::Slot GraphEntry;
struct NoOpPreviousValueFunctor {};
// Entry allocation receives the kernel and its slot array. Growth takes the kernel alone.
extern GraphEntry *BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer_2(GraphTable *, GraphEntry *);
extern void BSTScatterTableBase_Rehash_BSUniqueBehaviorServer_2(GraphTable *);
// SetAt receives the kernel and slots separately, with the counts and handler by reference.
// @f4-second-body 0x1417184a0
bool BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_2(GraphTable *self, GraphEntry *apTable, unsigned auiHashValue,
                   hkbBehaviorGraph *const &aKey, const BehaviorGraphCounts &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool result = false;
  if (apTable) {
    GraphEntry *slot = &apTable[(self->capacity - 1) & size_t(auiHashValue)];
    if (!slot->next) {
      new (slot) GraphEntry(aKey, aValue, self->sentinel);
      --self->freeCount;
      result = true;
    } else {
      GraphEntry *current = slot;
      do {
        if (current->key == aKey) {
          current->value = aValue;
          result = true;
          break;
        }
        current = current->next;
      } while (current != self->sentinel);
      if (!result) {
        GraphEntry *available = BSTScatterTableKernel_GetNewEntry_BSUniqueBehaviorServer_2(self, apTable);
        if (available) {
          unsigned hash;
          BSCRC32::GenerateCRC(hash, reinterpret_cast<size_t>(slot->key), 0);
          GraphEntry *head = &apTable[(self->capacity - 1) & size_t(hash)];
          if (slot == head) {
            new (available) GraphEntry(aKey, aValue, slot->next);
            slot->next = available;
          } else {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(GraphEntry), slot, sizeof(GraphEntry));
            head->next = available;
            new (slot) GraphEntry(aKey, aValue, self->sentinel);
          }
          result = true;
        }
      }
    }
  }
  return result;
}
template <>
__forceinline void GraphTable::set(hkbBehaviorGraph *const &key,
                                   const BehaviorGraphCounts &value) {
  NoOpPreviousValueFunctor ignore;
  unsigned crc = hash(key);
  while (!BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer_2(this, entries, crc, key, value, ignore))
    BSTScatterTableBase_Rehash_BSUniqueBehaviorServer_2(this);
}
template <class V> struct GraphMap {
  struct HashPolicy {
  } policy;
  BehaviorMap<V> kernel;
};
extern IDDQueueCollection *BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
extern BehaviorCleanupQueue *BSTSingletonSDMBase_pinstanceS_333;
extern __declspec(thread) unsigned etMemContextS_2;

class MemoryContext {
  unsigned previous;

public:
  explicit MemoryContext(unsigned id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

class UniqueBehaviorServerHelper
    : public BSTSingletonSDM<UniqueBehaviorServerHelper, BSTSingletonSDMOpStaticBuffer> {
  typedef BehaviorGraphCounts BehaviorGraphData;
  BSSpinLock InternalsLock;
  GraphMap<BehaviorGraphData> UniqueBehaviorMap;
  GraphMap<hkbBehaviorGraph *> UniqueBehaviorToOriginalMap;

public:
  void ReturnBehaviors(const BSTSmallArray<LoadedBehavior, 1> &);
};

// src: PC_PDB_2019 0x14171b7b0
void UniqueBehaviorServerHelper::ReturnBehaviors(
    const BSTSmallArray<LoadedBehavior, 1> &arBehaviorToReturnA) {
  BSAutoLock<BSSpinLock> lock(InternalsLock);
  for (unsigned i = 0; i < arBehaviorToReturnA.size; ++i) {
    hkbBehaviorGraph *poriginalBehavior = arBehaviorToReturnA[i].behavior;
    bool returnedOriginal = false;
    if (UniqueBehaviorToOriginalMap.kernel.get(arBehaviorToReturnA[i].behavior,
                                               poriginalBehavior)) {
      MemoryContext context(0x7a);
      UniqueBehaviorToOriginalMap.kernel.remove(arBehaviorToReturnA[i].behavior);
      if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS) {
        arBehaviorToReturnA[i].behavior->setData(0);
        IDDQueueCollection_AddToQueue_BSUniqueBehaviorServer(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, arBehaviorToReturnA[i].behavior, BSTSingletonSDMBase_pinstanceS_333);
      }
    } else {
      BShkbUtils::ClearLoadedBehaviorInfo(*poriginalBehavior);
      returnedOriginal = true;
    }
    BehaviorGraphData graphData;
    if (poriginalBehavior && UniqueBehaviorMap.kernel.get(poriginalBehavior, graphData)) {
      if (--graphData.count == 0)
        UniqueBehaviorMap.kernel.remove(poriginalBehavior);
      else {
        graphData.returned = graphData.returned || returnedOriginal;
        UniqueBehaviorMap.kernel.set(poriginalBehavior, graphData);
      }
    }
  }
}
}   // namespace ns_UniqueBehaviorServerHelper_ReturnBehaviors
