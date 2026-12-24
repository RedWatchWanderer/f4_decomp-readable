// Functions of bsanimation/BSAnimationGraphVariableCache in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"

// @f4 0x141721b10
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_GetGraphVariableFromCacheHelper_int {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class hkbVariableValue {
public:
  int m_value;
};
class BShkbAnimationGraph;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
template <class T, template <class> class Policy> class BSTSmartPointer {
public:
  T *pPtr;
};
struct AnimVariableCacheInfo {
  BSFixedString variableName;
  hkbVariableValue *variableSlot;
};
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) {
    return static_cast<T *>(this->QBuffer())[index];
  }
};
typedef BSTArray<AnimVariableCacheInfo, BSTArrayHeapAllocator> VariableCache;
typedef BSTSmartPointer<BShkbAnimationGraph, BSTSmartPointerIntrusiveRefCount>
    GraphPointer;
extern bool bUseVariableCacheS_uValue_str;
extern bool AnimVariableCacheInfoFindFunctor(const AnimVariableCacheInfo &entry, const char *name);
extern hkbVariableValue *GetVariableSlotFromGraph(const BSFixedString &name,
                                       BShkbAnimationGraph &graph);
extern unsigned BSTArray_Add_BSFixedString_hkbVariableValue(VariableCache *cache, const BSFixedString &name,
                              hkbVariableValue *slot);
extern bool BShkbAnimationGraph_GetVariableImpl_BSFixedString_int(BShkbAnimationGraph *graph, const BSFixedString &name,
                          int &value);

static __forceinline AnimVariableCacheInfo *
findCachedVariable(VariableCache &cache, const char *name) {
  unsigned found = ~0u;
  unsigned count = cache.size;
  for (unsigned i = 0; i < count && found == ~0u; ++i) {
    if (AnimVariableCacheInfoFindFunctor(cache[i], name))
      found = i;
  }
  return found == ~0u ? 0 : &cache[found];
}

template <class T>
bool GetGraphVariableFromCacheHelper(const BSFixedString &, T &,
                                     VariableCache &, const GraphPointer &,
                                     BSSpinLock &);

// src: shared symbol map 0x141721b10
template <>
bool GetGraphVariableFromCacheHelper<int>(const BSFixedString &name, int &value,
                                          VariableCache &cache,
                                          const GraphPointer &graph,
                                          BSSpinLock &lock) {
  bool result = false;
  if (graph.pPtr) {
    bool queryGraph = !bUseVariableCacheS_uValue_str;
    if (cache.QAllocSize() > 0 && !queryGraph) {
      const char *key = name.QString();
      AnimVariableCacheInfo *entry = findCachedVariable(cache, key);
      if (!entry && cache.size < cache.QAllocSize()) {
        BSAutoLock<BSSpinLock> guard(lock);
        entry = findCachedVariable(cache, key);
        if (!entry && cache.size < cache.QAllocSize()) {
          hkbVariableValue *slot = GetVariableSlotFromGraph(name, *graph.pPtr);
          entry = &cache[BSTArray_Add_BSFixedString_hkbVariableValue(&cache, name, slot)];
        }
      }
      queryGraph = !entry;
      if (entry && entry->variableSlot) {
        value = entry->variableSlot->m_value;
        result = true;
      }
    }
    if (!result && queryGraph)
      result = BShkbAnimationGraph_GetVariableImpl_BSFixedString_int(graph.pPtr, name, value);
  }
  return result;
}
}   // namespace ns_GetGraphVariableFromCacheHelper_int
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
