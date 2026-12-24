// Functions of bsanimation/BSUniqueBehaviorServer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14171a450
namespace ns_UniqueBehaviorServerHelper_GetUniqueBehaviors {
class hkbBehaviorGraph : public hkReferencedObject {};
struct LoadedBehavior {
  hkbBehaviorGraph *behavior;
  ~LoadedBehavior() {
    if (behavior)
      behavior->removeReference();
  }
};
template <class T, unsigned N> class BSTSmallArray;
extern void BSTArray_LoadedBehavior_BSScrapArrayAllocator_ctor(void *, const void *);
extern void BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Clear(void *, bool);
extern void BSScrapArrayAllocator_Deallocate(void *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern unsigned BSTArray_Add_hkRefPtr_hkbBehaviorGraph(void *, hkRefPtr<hkbBehaviorGraph>);
extern hkbBehaviorGraph *hkbBehaviorGraph_cloneDeep(hkbBehaviorGraph *, bool, bool, bool,
                                       void *, void *, void *, void *);
struct GraphArray {
  void *heap;
  LoadedBehavior *data;
  unsigned capacity;
  unsigned allocatorPadding;
  BSTArrayBase count;
  GraphArray(const BSTSmallArray<LoadedBehavior, 1> &src) {
    BSTArray_LoadedBehavior_BSScrapArrayAllocator_ctor(this, &src);
  }
  ~GraphArray() {
    LoadedBehavior *p = data;
    if (p) {
      unsigned n = count.size;
      if (n) {
        size_t remaining = n;
        do {
          p->~LoadedBehavior();
          ++p;
        } while (--remaining);
      }
      BSScrapArrayAllocator_Deallocate(this);
      count.size = 0;
    }
    BSTArrayBase_dtor(&count);
  }
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
}
struct NoOpPreviousValueFunctor {};
extern bool BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer(void *, void *, unsigned, hkbBehaviorGraph *const &,
                          hkbBehaviorGraph *const &,
                          NoOpPreviousValueFunctor &);
extern void BSTScatterTableBase_Rehash_BSUniqueBehaviorServer(void *);
extern void BSTScatterTableBase_Rehash_BSUniqueBehaviorServer_2(void *);
extern __declspec(thread) unsigned etMemContextS_2;

class MemoryContext {
  unsigned previous;

public:
  explicit MemoryContext(unsigned id) : previous(etMemContextS_2) {
    etMemContextS_2 = id;
  }
  ~MemoryContext() { etMemContextS_2 = previous; }
};

struct BehaviorGraphData {
  unsigned count : 31;
  unsigned returned : 1;
};
template <class V> struct BehaviorKernel {
  struct Entry {
    hkbBehaviorGraph *key;
    V value;
    Entry *next;
    Entry(hkbBehaviorGraph *k, V v, Entry *n) : key(k), value(v), next(n) {}
  };
  unsigned policy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned HashKey(hkbBehaviorGraph *k) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(k), 0);
    return hash;
  }

  bool get(hkbBehaviorGraph *key, V &value) const {
    unsigned crc = HashKey(key);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (crc & (size_t)(capacity - 1));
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
  __forceinline Entry *GetNewEntry(Entry *table) {
    Entry *result = nullptr;
    unsigned mask = capacity - 1;
    if (freeCount) {
      do {
        freeIndex = (freeIndex - 1) & mask;
        Entry *entry = table + freeIndex;
        if (!entry->next)
          result = entry;
      } while (!result);
      --freeCount;
    }
    return result;
  }
  static __forceinline void ConstructEntry(Entry *dest, Entry *next,
                                           hkbBehaviorGraph *const &key,
                                           const V &value) {
    new (dest) Entry(key, value, next);
  }
  __forceinline bool Insert(Entry *cells, unsigned h,
                            hkbBehaviorGraph *const &key, const V &value) {
    if (!cells)
      return false;

    Entry *home = cells + (size_t(h) & (capacity - 1));
    if (!home->next) {
      ConstructEntry(home, sentinel, key, value);
      --freeCount;
      return true;
    }

    Entry *p = home;
    do {
      if (p->key == key) {
        p->value = value;
        return true;
      }
      p = p->next;
    } while (p != sentinel);

    Entry *slot = GetNewEntry(cells);
    if (slot) {
      Entry *prev = cells + (size_t(HashKey(home->key)) & (capacity - 1));
      if (home == prev) {
        ConstructEntry(slot, home->next, key, value);
        home->next = slot;
      } else {
        while (prev->next != home)
          prev = prev->next;
        memcpy_s(slot, sizeof(Entry), home, sizeof(Entry));
        prev->next = slot;
        ConstructEntry(home, sentinel, key, value);
      }
      return true;
    }
    return false;
  }
  __forceinline void SetAt(hkbBehaviorGraph *const &key, const V &value) {
    unsigned crc;
    BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(key), 0);
    unsigned h = crc;
    while (!Insert(entries, h, key, value))
      BSTScatterTableBase_Rehash_BSUniqueBehaviorServer_2(this);
  }
};
template <class V> struct BehaviorMap {
  void *base;
  BehaviorKernel<V> kernel;
};
class UniqueBehaviorServerHelper {
public:
  unsigned singleton;
  BSSpinLock InternalsLock;
  BehaviorMap<BehaviorGraphData> UniqueBehaviorMap;
  BehaviorMap<hkbBehaviorGraph *> UniqueBehaviorToOriginalMap;
  void
  GetUniqueBehaviors(BSTSmallArray<LoadedBehavior, 1> &arBehaviorToMakeUniqueA);
};
// src: PC_PDB_2019 0x14171a450
void UniqueBehaviorServerHelper::GetUniqueBehaviors(
    BSTSmallArray<LoadedBehavior, 1> &arBehaviorToMakeUniqueA) {
  BSAutoLock<BSSpinLock> lock(InternalsLock);
  GraphArray behaviorToMakeUniqueA(arBehaviorToMakeUniqueA);
  BSTArray_LoadedBehavior_BSTSmallArrayHeapAllocator_8_Clear(&arBehaviorToMakeUniqueA, false);
  for (unsigned i = 0; i < behaviorToMakeUniqueA.count.size; ++i) {
    BehaviorGraphData counts = {0, 1};
    hkRefPtr<hkbBehaviorGraph> unique;
    if (UniqueBehaviorMap.kernel.get(behaviorToMakeUniqueA.data[i].behavior,
                                     counts) &&
        !counts.returned) {
      MemoryContext context(0x7a);
      LoadedBehavior &loaded = behaviorToMakeUniqueA.data[i];
      unique.setAndDontIncrementRefCount(
          hkbBehaviorGraph_cloneDeep(loaded.behavior, false, true, false, 0, 0, 0, 0));
      hkbBehaviorGraph *value = behaviorToMakeUniqueA.data[i].behavior;
      hkbBehaviorGraph *key = unique.val();
      BehaviorKernel<hkbBehaviorGraph *> &kernel =
          UniqueBehaviorToOriginalMap.kernel;
      unsigned hash = kernel.HashKey(key);
      NoOpPreviousValueFunctor replace;
      while (!BSTScatterTableKernel_SetAt_BSUniqueBehaviorServer(&kernel, kernel.entries, hash, key, value, replace))
        BSTScatterTableBase_Rehash_BSUniqueBehaviorServer(&kernel);
    } else {
      unique = behaviorToMakeUniqueA.data[i].behavior;
      counts.returned = 0;
    }
    if (unique)
      BSTArray_Add_hkRefPtr_hkbBehaviorGraph(&arBehaviorToMakeUniqueA, unique);
    ++counts.count;
    hkbBehaviorGraph *graph = behaviorToMakeUniqueA.data[i].behavior;
    UniqueBehaviorMap.kernel.SetAt(graph, counts);
  }
}
}   // namespace ns_UniqueBehaviorServerHelper_GetUniqueBehaviors
