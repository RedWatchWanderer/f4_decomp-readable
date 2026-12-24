// Functions of shared/nvflex/utility in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14027c830
namespace ns_NVFlex_getHullEdges2d {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *) throw();
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *) throw();
extern bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator *, unsigned, unsigned) throw();
extern bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator *, unsigned, unsigned, unsigned,
                          unsigned, unsigned) throw();
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
struct HeapAllocation {
  const void *const *methods;
  BSTArrayHeapAllocator *allocator;
};
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  ~BSTArray() {
    if (this->data) {
      this->Deallocate();
      this->size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
  }
  T &operator[](unsigned i) const { return static_cast<T *>(this->data)[i]; }
  void Clear() {
    if (this->data)
      this->size = 0;
  }
  __forceinline void SetSize(unsigned n) {
    if (!n)
      Clear();
    else if (n != this->size && n > this->capacity) {
      bool ok;
      if (!this->capacity)
        ok = BSTArrayHeapAllocator_Allocate(this, n, sizeof(T));
      else
        ok = BSTArrayHeapAllocator_Reallocate(this, n, this->size, 0, 0, sizeof(T));
      if (!ok)
        return;
    }
    this->size = n;
  }
  __forceinline unsigned AppendSlot() {
    unsigned capacity = this->capacity;
    HeapAllocation functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned i = this->AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.methods = BSTArrayBase_IAllocatorFunctor_vftable;
    return i;
  }
  void Add(const T &v) {
    unsigned i = AppendSlot();
    if (i != ~0u)
      new (&(*this)[i]) T(v);
  }
  void Push(T v) {
    unsigned i = AppendSlot();
    new (&(*this)[i]) T(v);
  }
};
namespace NVFlex {
struct ArrayQuickSortFunctorNiPoint3 {
  bool operator()(const NiPoint3 &value, const NiPoint3 &pivot) const {
    float a, b;
    if (value.x == pivot.x) {
      a = value.y;
      b = pivot.y;
    } else {
      a = value.x;
      b = pivot.x;
    }
    return a > b;
  }
};
} // namespace NVFlex
template <class T, class Order, class Allocator>
unsigned ArrayPartitionRecursive(BSTArray<T, Allocator> &, const Order &,
                                 unsigned, unsigned) throw();
template <class T, class Order, class Allocator>
void ArrayQuickSortRecursive(BSTArray<T, Allocator> &, const Order &, unsigned,
                             unsigned) throw();
namespace NVFlex {
static inline void SortPoints(BSTArray<NiPoint3> &pts,
                              const ArrayQuickSortFunctorNiPoint3 &order) {
  if (pts.size > 1) {
    unsigned last = pts.size - 1;
    if (last > 0) {
      unsigned pivot = ArrayPartitionRecursive(pts, order, 0, last);
      if (pivot)
        ArrayQuickSortRecursive(pts, order, 0, pivot - 1);
      if (pivot < pts.size - 1)
        ArrayQuickSortRecursive(pts, order, pivot + 1, last);
    }
  }
}
static __forceinline void GrowHull(BSTArray<int> &growList,
                                   const BSTArray<NiPoint3> &pts, int index) {
  growList.Add(index);
  while (growList.size > 2) {
    unsigned n = growList.size;
    int last = growList[n - 1];
    const NiPoint3 &c = pts[last];
    const NiPoint3 &b = pts[growList[n - 2]];
    const NiPoint3 &a = pts[growList[n - 3]];
    // Keep clockwise turns in the sorted chain.
    if ((c.x - a.x) * (b.y - a.y) - (c.y - a.y) * (b.x - a.x) > 0)
      break;
    growList[n - 2] = last;
    --growList.size;
  }
}
// src: PC_PDB_2019 0x14027c830
void getHullEdges2d(BSTArray<NiPoint3> &pts, BSTArray<int> &edges) {
  SortPoints(pts, ArrayQuickSortFunctorNiPoint3());
  BSTArray<int> growList;
  growList.Push(0);
  growList.Push(1);
  int count = static_cast<int>(pts.size);
  for (int i = 2; i < count; ++i)
    GrowHull(growList, pts, i);
  edges.SetSize(growList.size);
  for (unsigned i = 0; i < growList.size; ++i)
    edges[i] = static_cast<int>(pts[growList[i]].z);
  // Walk back along the other side, omitting the shared endpoints.
  growList.Clear();
  growList.Push(count - 1);
  growList.Push(count - 2);
  for (int i = count - 3; i >= 0; --i)
    GrowHull(growList, pts, i);
  for (unsigned i = 1; i < growList.size - 1; ++i)
    edges.Push(static_cast<int>(pts[growList[i]].z));
}
} // namespace NVFlex
}   // namespace ns_NVFlex_getHullEdges2d
