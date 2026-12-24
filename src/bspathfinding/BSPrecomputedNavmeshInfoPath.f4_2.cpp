// Functions of bspathfinding/BSPrecomputedNavmeshInfoPath in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x142515140
namespace ns_BSPrecomputedNavmeshInfoPathMap_PrecomputePaths {
class BSNavmeshInfo {
public:
  unsigned NavMeshID;
  NiPoint3 ApproxLocation;
};
class BSPathingLockData;
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *, void *, unsigned, unsigned, unsigned);
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
struct HeapArrayFunctor {
  const void **table;
  BSTArrayHeapAllocator *allocator;
};
template <class T>
class PathArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  PathArray() {
    BSTArrayHeapAllocator_ctor(this);
    BSTArrayBase_ctor(this);
  }
  void *operator new(size_t bytes) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
  }
  T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
  __forceinline void Resize(unsigned n) {

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    if (BSTArrayBase_SetAllocSize(this, &functor, capacity, size + n, sizeof(T))) {
      T *dst = static_cast<T *>(data) + size;
      for (unsigned i = 0; i < n; ++i, ++dst)
        new (dst) T();
      size += n;
    }
  }
  __forceinline void Add(T value) {
    unsigned cap = capacity;
    HeapArrayFunctor f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f),
                                      cap, sizeof(T));
    f.table = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};
class BSScrapArrayAllocator {
public:
  void *heap;
  void *storage;
  unsigned capacity;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator {
public:
  T *Data() const { return static_cast<T *>(storage); }
  BSTArrayBase base;
  T const &operator[](unsigned i) const { return Data()[i]; }
};
class Door {
public:
  virtual ~Door();
  long refs;
};
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *);
struct BSScrapNavmeshInfoPath {
  BSScrapArray<const BSNavmeshInfo *> meshes;
  BSScrapArray<Door *> doors;
  BSScrapNavmeshInfoPath();
  __forceinline ~BSScrapNavmeshInfoPath() {
    if (doors.Data()) {
      Door **p = doors.Data();
      unsigned count = doors.base.size;
      if (count) {
        size_t remaining = count;
        do {
          Door *door = *p;
          if (door && !_InterlockedDecrement(&door->refs))
            delete door;
          ++p;
        } while (--remaining);
      }
      BSScrapArrayAllocator_Deallocate(&doors);
      doors.base.size = 0;
    }
    BSTArrayBase_dtor(&doors.base);
    if (meshes.Data()) {
      BSScrapArrayAllocator_Deallocate(&meshes);
      meshes.base.size = 0;
    }
    BSTArrayBase_dtor(&meshes.base);
  }
};
class BSNavmeshInfoSearch {
  unsigned __int64 searchState[71];

public:
  BSNavmeshInfoSearch();
  virtual ~BSNavmeshInfoSearch();
};
extern bool BSNavmeshInfoSearch_Pathfind(BSNavmeshInfoSearch *, BSPathingLockData *,
                          const NiPoint3 &, const BSNavmeshInfo *,
                          const NiPoint3 &, const BSNavmeshInfo *,
                          BSScrapNavmeshInfoPath &, int, bool);
extern bool BSTArray_CopyTo_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator(void *, void *);
extern void BSTScatterTableKernel_NoOpFunctor_BSNavmeshInfo_u_int(const BSNavmeshInfo *const &, const unsigned &);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_SetAt_BSPrecomputedNavmeshInfoPath(void *, void *, unsigned,
                          const BSNavmeshInfo *const &, const unsigned &,
                          void *);
extern void BSTScatterTableBase_Rehash_BSPrecomputedNavmeshInfoPath(void *);
struct IndexAllocator {
  void *allocator;
};
struct Kernel {
  unsigned flags, capacity, freeCount, lastFree;
  void *sentinel;
  void *allocatorState;
  struct Entry {
    const BSNavmeshInfo *key;
    unsigned value;
    Entry *next;
  } *entries;

  __forceinline void Clear() {
    Kernel::Entry *entry = entries;
    if (entry) {
      unsigned count = capacity;
      while (count--) {
        if (entry->next) {
          BSTScatterTableKernel_NoOpFunctor_BSNavmeshInfo_u_int(entry->key, entry->value);
          entry->next = 0;
        }
        ++entry;
      }
    } else
      capacity = 0;
    freeCount = capacity;
    lastFree = capacity;
  }
  __forceinline void SetAt(const BSNavmeshInfo *const &key,
                           const unsigned &value) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<unsigned __int64>(key), 0);
    unsigned slotHash = hash;
    struct NoOpPreviousValueFunctor {
    } previous;
    while (!BSTScatterTableKernel_SetAt_BSPrecomputedNavmeshInfoPath(this, entries, slotHash, key, value, &previous))
      BSTScatterTableBase_Rehash_BSPrecomputedNavmeshInfoPath(this);
  }
  unsigned Count() const { return capacity - freeCount; }
};
struct InfoIndex : IndexAllocator, Kernel {};
class BSPrecomputedNavmeshInfoPathMap {
public:
  typedef PathArray<const BSNavmeshInfo *> Path;
  PathArray<Path *> AllPaths;
  InfoIndex InfoToIndexMap;
  void PrecomputePaths(const BSScrapArray<const BSNavmeshInfo *> &);
};
// src: PC_PDB_2019 0x142515140
void BSPrecomputedNavmeshInfoPathMap::PrecomputePaths(
    const BSScrapArray<const BSNavmeshInfo *> &arInfos) {
  if (AllPaths.data)
    AllPaths.size = 0;
  AllPaths.Resize(arInfos.base.size * arInfos.base.size);
  InfoToIndexMap.Clear();
  for (unsigned iinfo = 0; iinfo < arInfos.base.size;) {
    unsigned index = iinfo;
    InfoToIndexMap.SetAt(arInfos[index], iinfo);
    iinfo = index + 1;
  }
  for (unsigned i = 0; i < arInfos.base.size; ++i) {
    const BSNavmeshInfo *start = arInfos[i];
    if (!start)
      continue;
    const NiPoint3 &startLocation = start->ApproxLocation;
    for (unsigned j = 0; j < arInfos.base.size; ++j) {
      const BSNavmeshInfo *goal = arInfos[j];
      if (!goal)
        continue;
      if (i == j) {
        Path *path = new Path();
        path->Add(start);
        AllPaths[i * InfoToIndexMap.Count() + j] = path;
      } else {
        BSNavmeshInfoSearch search;
        BSScrapNavmeshInfoPath tempPath;
        if (BSNavmeshInfoSearch_Pathfind(&search, 0, startLocation, start,
                          goal->ApproxLocation, goal, tempPath, 0, false)) {
          Path *path = new Path();
          BSTArray_CopyTo_BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator(&tempPath.meshes, path);
          AllPaths[i * InfoToIndexMap.Count() + j] = path;
        }
      }
    }
  }
}
}   // namespace ns_BSPrecomputedNavmeshInfoPathMap_PrecomputePaths
