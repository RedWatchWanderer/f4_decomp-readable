// Functions of bspathfinding/BSPathingLOSGridMap in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSIntrusiveRefCounted.h"
#include "BSReadWriteLock.h"
#include "BSPathingLocation.h"
#include <new>

// @f4 0x14251bea0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathingLOSGridMap_Setup {
#define BSTARRAY_SPECIAL_MEMBERS
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  // Slot zero takes a deletion flag and runs without a second null check.
  virtual void *ScalarDeletingDestructor(unsigned flags) = 0;
  virtual unsigned QNavmeshID() const = 0;
};
template <class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
    if (pPtr)
      _InterlockedIncrement(reinterpret_cast<long *>(&pPtr->uiRefCount));
  }
};
typedef BSTSmartPointer<BSNavmesh> MeshPointer;
struct BSTObjectArenaScrapAlloc {
  void *heap;
};
template <class T, class A, unsigned N> class BSTObjectArena : private A {
  struct Page {
    T entries[N];
    Page *next;
  };
  Page *head;
  Page **append;
  Page *tail;
  Page *freePages;
  T *endPos;
  T *beginPos;
  unsigned count;

public:
  struct const_iterator {
    const T *pos;
    const Page *page;
    const_iterator(const T *p, const Page *b) : pos(p), page(b) {}
    const_iterator(const const_iterator &it)
        : pos(it.pos), page(it.page) {}
    const_iterator &operator++() {
      if (++pos >= page->entries + N) {
        page = page->next;
        if (page)
          pos = page->entries;
      }
      return *this;
    }
    const T &operator*() const { return *pos; }
    bool operator!=(const const_iterator &it) const { return pos != it.pos; }
  };
  const_iterator begin() const {
    return beginPos == endPos ? end()
                              : const_iterator(head ? beginPos : 0, head);
  }
  const_iterator end() const {
    const T *p = endPos;
    if (tail && p >= tail->entries + N && tail->next)
      p = tail->next->entries;
    return const_iterator(p, 0);
  }
};

typedef BSTObjectArena<MeshPointer, BSTObjectArenaScrapAlloc, 32> MeshArena;
class BSNavmeshInfo;
class BSPathingLOSGridCell;
class BSPathingLOSGrid {
public:
  virtual ~BSPathingLOSGrid();
  void Setup(const MeshPointer &);
  struct GridCells : BSTArrayHeapAllocator, BSTArrayBase {
  } LOSGridCells;
  BSNavmeshInfo *pNavMeshInfo;
  BSPathingLOSGrid(const MeshPointer &mesh) : pNavMeshInfo(0) {
    Setup(mesh);
  }
  // Allocation can return null, in which case construction is skipped.
  static void *operator new(size_t size) throw() {
    return MemoryManager::Instance().Allocate(size, 0, false);
  }
};
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned &, unsigned, unsigned);
struct GridTable {
  struct Entry {
    unsigned key;
    BSPathingLOSGrid *value;
    Entry *next;
  };
  struct NoOpPreviousValueFunctor {};
  static unsigned Hash(const unsigned &aKey) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, aKey, 0);
    return hash;
  }
  bool GetAt(const unsigned &key, BSPathingLOSGrid *&grid) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *entry = entries + (hash & (capacity - 1));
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
    bool valid = found != 0;
    if (valid)
      grid = found->value;
    return valid;
  }
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};

extern bool BSTScatterTableKernel_SetAt_BSPathingLOSGridMap(
    GridTable *self, GridTable::Entry *apTable, unsigned int auiHashValue,
    const unsigned &aKey, BSPathingLOSGrid *const &aValue,
    GridTable::NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_BSPathingLOSGridMap(GridTable *self);

struct BSTDefaultScatterTable {};
template <class K, class V, class Policy> class BSTHashMap {
public:
  void *policy;
  GridTable table;
};

extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *);
class BSPathingLOSGridMap {
  virtual ~BSPathingLOSGridMap();
  BSTHashMap<unsigned, BSPathingLOSGrid *, BSTDefaultScatterTable>
      NavMeshToLOSGridMap;
  float fPercentSeen;
  BSPathingLocation Center;
  float fRadius;
  float fSightRadius;
  BSReadWriteLock Lock;
  unsigned iRefCount;

protected:
  bool Setup(const MeshArena &aNavMeshes);
};
// src: PC_PDB_2019 0x14251bea0
bool BSPathingLOSGridMap::Setup(const MeshArena &aNavMeshes) {
  BSReadWriteLock *lock = &Lock;
  BSReadWriteLock_LockForWrite(lock);
  for (const MeshPointer &entry : aNavMeshes) {
    MeshPointer spmesh(entry);
    BSPathingLOSGrid *pgrid;
    BSNavmesh *mesh = spmesh.pPtr;
    GridTable &table = NavMeshToLOSGridMap.table;
    if (table.GetAt(mesh->QNavmeshID(), pgrid)) {
      pgrid->Setup(spmesh);
    } else {
      pgrid = new BSPathingLOSGrid(spmesh);
      unsigned key = mesh->QNavmeshID();
      const unsigned hash = GridTable::Hash(key);
      GridTable::NoOpPreviousValueFunctor handler;
      while (!BSTScatterTableKernel_SetAt_BSPathingLOSGridMap(&table, table.entries, hash, key, pgrid, handler))
        BSTScatterTableBase_Rehash_BSPathingLOSGridMap(&table);
    }
    if (!_InterlockedDecrement(reinterpret_cast<long *>(&mesh->uiRefCount)))
      spmesh.pPtr->ScalarDeletingDestructor(1);
  }
  BSReadWriteLock_UnlockWrite(lock);
  return true;
}
}   // namespace ns_BSPathingLOSGridMap_Setup
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14251c1c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathingLOSGrid_Setup_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount {
#define BSTARRAY_SPECIAL_MEMBERS

class BSNavmeshInfo;
class BSPathingStreamRead;
class BSPathingStreamWrite;

class BSNavmesh;
BSNavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh* navMesh);

// src: PC_PDB_2019 0x1424b6fa0
class BSNavmesh {
public:
    uint32_t GetGridCellCount() const;
    BSNavmeshInfo* QNavmeshInfo() { return BSNavmesh_QNavmeshInfo(this); }
};

// src: PC_PDB_2019 0x14251c1c0
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

void MemoryManager_UpdateInitState(char* buffer, unsigned int* initFence);
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

// src: PC_PDB_2019 0x14251c1c0 and shared array bases
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (this->data)
            this->size = 0;
    }

    void SetAllocSize(uint32_t count)
    {
        const uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        BSTArrayBase::SetAllocSize(allocator, capacity, count, sizeof(T));
    }

    void Add(const T& value)
    {
        uint32_t index;
        {
            const uint32_t capacity = this->capacity;
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            index = BSTArrayBase::AddUninitialized(allocator, capacity, sizeof(T));
        }
        new (static_cast<T*>(this->data) + index) T(value);
    }
};

// src: PC_PDB_2019 0x14251dd60 (class and constructor), reasoned member names
class BSPathingLOSGridCell {
public:
    BSPathingLOSGridCell(BSNavmeshInfo* navMeshInfo, uint32_t cellIndex)
    {
        hasSeenTriangles = false;
        pNavMeshInfo = navMeshInfo;
        index = cellIndex;
    }

    virtual void Read(BSPathingStreamRead& stream);
    virtual void Write(BSPathingStreamWrite& stream) const;

private:
    bool hasSeenTriangles;
    BSTArray<char> seenTriangles;
    BSNavmeshInfo* pNavMeshInfo;
    uint32_t index;
};

// src: PC_PDB_2019 0x14251c1c0
class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();
    void Setup(const BSTSmartPointer<BSNavmesh>& aspNavMesh);

private:
    BSTArray<BSPathingLOSGridCell*> LOSGridCells;
    BSNavmeshInfo* pNavMeshInfo;
};

// src: PC_PDB_2019 0x14251c1c0
void BSPathingLOSGrid::Setup(const BSTSmartPointer<BSNavmesh>& aspNavMesh)
{
    const uint32_t cellCount = aspNavMesh->GetGridCellCount();
    if (pNavMeshInfo && LOSGridCells.size == cellCount)
        return;

    LOSGridCells.Clear();
    LOSGridCells.SetAllocSize(cellCount);
    uint32_t cellIndex = 0;
    if (cellCount) {
        do {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
            MemoryManager& manager = MemoryManager_Instance_cbuffer;
            void* memory = manager.Allocate(sizeof(BSPathingLOSGridCell), 0, false);
            LOSGridCells.Add(new (memory) BSPathingLOSGridCell(
                aspNavMesh->QNavmeshInfo(), cellIndex));
        } while (++cellIndex < cellCount);
    }
    pNavMeshInfo = aspNavMesh->QNavmeshInfo();
}
}   // namespace ns_BSPathingLOSGrid_Setup_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14251d070
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_lambda_cf1976af_operator_call {
#define BSTARRAY_SPECIAL_MEMBERS


class BSNavmeshInfo;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class BSPathingLOSGridCell;

// src: reasoned name for the heap-backed storage of the triangle visibility flags.
struct SeenTriangleArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// src: PC_PDB_2019 0x14251d320 (BSTArray<char, BSTArrayHeapAllocator>::CopyTo).
bool BSTArray_char_BSTArrayHeapAllocator_CopyTo_char_BSTArrayHeapAllocator(const SeenTriangleArray* source, SeenTriangleArray* destination);

// src: RTTI. Member names describe the visibility state and its navmesh cell.
class BSPathingLOSGridCell
{
public:
    BSPathingLOSGridCell()
    {
        allSeen = false;
        navmeshInfo = nullptr;
        navmeshCellIndex = UINT32_MAX;
    }

    void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }

    virtual ~BSPathingLOSGridCell();
    virtual void Read(BSPathingStreamRead& stream);
    virtual void Write(BSPathingStreamWrite& stream) const;

    bool allSeen;
    SeenTriangleArray seenTriangles;
    BSNavmeshInfo* navmeshInfo;
    uint32_t navmeshCellIndex;
};

// src: reasoned name for the array of cell pointers owned by the grid.
struct LOSGridCellArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Add(BSPathingLOSGridCell* const& cell)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = AddUninitialized(allocator, capacity, sizeof(cell));
        if (index != UINT32_MAX)
            new (static_cast<BSPathingLOSGridCell**>(data) + index) BSPathingLOSGridCell*(cell);
        return index;
    }
};

// src: RTTI.
class BSPathingLOSGrid
{
public:
    virtual ~BSPathingLOSGrid();

    LOSGridCellArray cells;
};

// src: PC_PDB_2019 0x14251d070
struct LOSGridCellCopy
{
    BSPathingLOSGrid* destination;
};

int lambda_cf1976af_operator_call(const LOSGridCellCopy* copier, BSPathingLOSGridCell* apLOSGridCell)
{
    BSPathingLOSGridCell* cell = new BSPathingLOSGridCell;
    BSTArray_char_BSTArrayHeapAllocator_CopyTo_char_BSTArrayHeapAllocator(&apLOSGridCell->seenTriangles, &cell->seenTriangles);
    cell->allSeen = apLOSGridCell->allSeen;
    cell->navmeshInfo = apLOSGridCell->navmeshInfo;
    cell->navmeshCellIndex = apLOSGridCell->navmeshCellIndex;
    copier->destination->cells.Add(cell);
    return 1;
}
}   // namespace ns_lambda_cf1976af_operator_call
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14251dc90
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathingLOSGrid_ctor_BSNavmeshInfo {
// The shared header's own switch: it declares the array base's and the heap allocator's constructors, which the
// game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14251dc90 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method, parameter and local names, slots, layouts)

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types and its default constructor)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
};

// src: PDB 1.10.155 (member, DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base, the virtual destructor in slot 0); a private stand-in until include/ has it
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
};

// src: PDB 1.10.155 (member, constructor, destructor); the intrusive count is let go at the end, and the object
// deleted with the last reference
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object && object->DecRef() == 0)
            delete object;
    }

private:
    T* pPtr;
};

// src: PDB 1.10.155 (GetNavMesh and its parameter); a private stand-in until include/ has it
class BSNavmeshInfo
{
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aReturnNavMeshPtr) const;
};

class BSPathingLOSGridCell;
class BSPathingStreamRead;
class BSPathingStreamWrite;

// src: PDB 1.10.155 (members, the constructor, Setup's two overloads, the virtual functions); a private stand-in
// until include/ has it
class BSPathingLOSGrid
{
public:
    BSPathingLOSGrid(BSNavmeshInfo* apNavMeshInfo);
    virtual ~BSPathingLOSGrid();

    void Setup(const BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspNavMesh);
    void Setup(BSNavmeshInfo* apNavMeshInfo);

    virtual void Read(BSPathingStreamRead& aStream);
    virtual void Write(BSPathingStreamWrite& aStream) const;

private:
    BSTArray<BSPathingLOSGridCell*, BSTArrayHeapAllocator> LOSGridCells;
    BSNavmeshInfo* pNavMeshInfo;
};

// Takes the navmesh info and builds the grid from its navmesh; without a navmesh the grid keeps no navmesh info.
void BSPathingLOSGrid::Setup(BSNavmeshInfo* apNavMeshInfo)
{
    pNavMeshInfo = apNavMeshInfo;
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
    if (!pNavMeshInfo->GetNavMesh(spmesh))
        pNavMeshInfo = 0;
    else
        Setup(spmesh);
}

// A line-of-sight grid over the navmesh of the given navmesh info.
BSPathingLOSGrid::BSPathingLOSGrid(BSNavmeshInfo* apNavMeshInfo)
{
    Setup(apNavMeshInfo);
}
}   // namespace ns_BSPathingLOSGrid_ctor_BSNavmeshInfo
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14251ec90
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathingStream_Trait_BSPathingLOSGridCell_Read {
#define BSTARRAY_SPECIAL_MEMBERS

class BSPathingStreamRead;
class BSNavmeshInfo;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSPathingLOSGridCell {
public:
    virtual ~BSPathingLOSGridCell();
    virtual void Read(BSPathingStreamRead& stream);
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    BSPathingLOSGridCell() { bAllSeen = false; pNavMeshInfo = 0; iNavMeshGridCellIndex = ~0u; }
    bool bAllSeen;
    BSTArray<char, BSTArrayHeapAllocator> SeenTriangleList;
    BSNavmeshInfo* pNavMeshInfo;
    unsigned int iNavMeshGridCellIndex;
};

class BSPathingStream {
public:
    template <class T> class Trait {
    public:
        static bool Read(BSPathingStreamRead& arStream, T& arpRetGridCell);
    };
};

// src: PC_PDB_2019 0x14251ec90
template <> bool BSPathingStream::Trait<BSPathingLOSGridCell*>::Read(BSPathingStreamRead& arStream, BSPathingLOSGridCell*& arpRetGridCell)
{
    arpRetGridCell = new BSPathingLOSGridCell;
    arpRetGridCell->Read(arStream);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingLOSGridCell_Read
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
