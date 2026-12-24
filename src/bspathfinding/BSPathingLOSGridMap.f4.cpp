// Functions of bspathfinding/BSPathingLOSGridMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSTArray.h"

// @f4 0x14251b6d0
namespace ns_BSPathingLOSGridMap_SetLOSMapFromSeenTriangles {
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  long references;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(const BSTSmartPointer &r) : ptr(r.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
  ~BSTSmartPointer() {
    T *mesh = ptr;
    if (mesh && !_InterlockedDecrement(&mesh->references))
      delete mesh;
  }
};
class BSPathingLOSMap;
class BSNavmeshInfo;
class BSReadWriteLock {
  unsigned writer, state;
};
class BSTObjectArenaScrapAlloc {
public:
  void *heap;
  void BSTObjectArenaScrapAllocBase_ctor();
  BSTObjectArenaScrapAlloc() { BSTObjectArenaScrapAllocBase_ctor(); }
};
extern void *BSTObjectArenaScrapAlloc_Allocate(const BSTObjectArenaScrapAlloc *, unsigned);
typedef BSTSmartPointer<BSNavmesh> MeshPointer;
struct MeshArena : BSTObjectArenaScrapAlloc {
  struct Page {
    MeshPointer meshes[32];
    Page *next;
  };
  Page *head, **appendLink, *tail, *freePages;
  MeshPointer *back, *front;
  unsigned count;
  MeshArena()
      : head(0), appendLink(&head), tail(0), freePages(0), back(0), front(0),
        count(0) {}
  void Add(const MeshPointer &mesh) {
    if (!tail || back == tail->meshes + 32) {
      Page *page = freePages;
      if (page)
        freePages = page->next;
      else
        page = static_cast<Page *>(BSTObjectArenaScrapAlloc_Allocate(this, sizeof(Page)));
      if (page) {
        page->next = 0;
        *appendLink = page;
        appendLink = &page->next;
        tail = page;
      } else
        tail = 0;
      back = reinterpret_cast<MeshPointer *>(tail);
      front = front ? front : back;
    }
    ++count;
    MeshPointer *slot = back++;
    if (slot)
      new (slot) MeshPointer(mesh);
  }
  void BSTObjectArena_dtor_BGSProcedureRange();
};
class BSPathingLOSGrid {
public:
  char cells[0x20];
  BSNavmeshInfo *pNavMeshInfo;
};
struct GridTable {
  struct Entry {
    unsigned key;
    BSPathingLOSGrid *grid;
    Entry *next;
  };
  void *policy;
  unsigned hashPolicy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *End() const { return entries ? entries + capacity : 0; }
  static bool Empty(Entry *p, Entry *end) { return p < end && !p->next; }
  struct Iterator {
    Entry *p, *end;
    Iterator(const GridTable &table) : p(0), end(0) {
      if (table.entries) {
        end = table.entries + table.capacity;
        p = table.entries;
        while (Empty(p, end))
          ++p;
      }
    }
    Iterator() : p(0), end(0) {}
  };
};
class BSPathingLOSGridMap {
public:
  void *methods;
  GridTable NavMeshToLOSGridMap;
  float fPercentSeen;
  char centerAndRadii[0x3c];
  BSReadWriteLock Lock;
  bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap> &);
};
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *);
extern bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(const BSNavmeshInfo *, MeshPointer &);
extern bool BSPathingLOSMap_Setup(BSPathingLOSMap *, const MeshArena &);
extern bool BSPathingLOSGrid_SetLOSMapFromSeenTriangles(BSPathingLOSGrid *,
                          BSTSmartPointer<BSPathingLOSMap> &);
// src: PC_PDB_2019 0x14251b6d0
bool BSPathingLOSGridMap::SetLOSMapFromSeenTriangles(
    BSTSmartPointer<BSPathingLOSMap> &aspLOSMap) {
  BSReadWriteLock_LockForRead(&Lock);
  MeshArena loadedNavMeshes;
  GridTable::Iterator it;
  {
    GridTable::Iterator first(NavMeshToLOSGridMap);
    it.p = first.p;
    it.end = first.end;
    GridTable::Entry *bound = it.end;
    GridTable::Entry *&pos = it.p;
    while (it.p != NavMeshToLOSGridMap.End()) {
      BSPathingLOSGrid *grid = 0;
      if (it.p)
        grid = it.p->grid;
      MeshPointer spmesh;
      if (grid->pNavMeshInfo && BSNavmeshInfo_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(grid->pNavMeshInfo, spmesh))
        loadedNavMeshes.Add(spmesh);
      do {
        ++pos;
      } while (it.p < bound && !it.p->next);
    }
  }
  BSPathingLOSMap_Setup(aspLOSMap.ptr, loadedNavMeshes);
  GridTable::Iterator first(NavMeshToLOSGridMap);
  it.p = first.p;
  it.end = first.end;
  GridTable::Entry *bound = it.end;
  GridTable::Entry *&pos = it.p;
  while (it.p != NavMeshToLOSGridMap.End()) {
    BSPathingLOSGrid *grid = 0;
    if (it.p)
      grid = it.p->grid;
    MeshPointer spmesh;
    if (grid->pNavMeshInfo && BSNavmeshInfo_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(grid->pNavMeshInfo, spmesh))
      BSPathingLOSGrid_SetLOSMapFromSeenTriangles(grid, aspLOSMap);
    do {
      ++pos;
    } while (it.p < bound && !it.p->next);
  }
  BSReadWriteLock_UnlockRead(&Lock);
  loadedNavMeshes.BSTObjectArena_dtor_BGSProcedureRange();
  return true;
}
}   // namespace ns_BSPathingLOSGridMap_SetLOSMapFromSeenTriangles

// @f4 0x14251b9a0
namespace ns_BSPathingLOSGridMap_SetSeenTrianglesFromLOSMap {
class MemoryManager {
public:
    void* Allocate(uint64_t aSize, uint32_t aAlignment, bool abAligned);
protected:
    static void UpdateInitState(char* buffer, uint32_t* fence);
public:
    static MemoryManager& GetSingleton();
};

extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t auiData, uint32_t auiSeed);
}

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;
    volatile uint32_t uiLock;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSNavmeshInfo;

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetID();

    BSNavmeshInfo* QNavmeshInfo();

    void IncRef() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRef()
    {
        if (_InterlockedDecrement((long*)&uiRefCount) == 0)
            delete this;
    }

    uint32_t uiRefCount;
};

template <class T>
struct NavmeshArray {
    T* pData;
    uint32_t uiCapacity;
    uint32_t pad0c;
    uint32_t uiSize;
};

class BSPathingLOSMap {
public:
    char pad00[0x38];
    NavmeshArray<BSNavmesh*> Navmeshes;
    uint32_t pad50;
    uint32_t uiSeen;
    uint32_t uiUnseen;
};

class BSPathingLOSGrid {
public:
    BSPathingLOSGrid(BSNavmeshInfo* apInfo);
    __forceinline void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount>& aspLOSMap);

    char pad[0x28];
};

struct BSTScatterTableDefaultKVStorage;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int CalculateHash(const Key& aKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        return hash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator {
};

template <class Key, class Value, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Hash hash_policy;
};

template <class Traits>
struct BSTScatterTableBase {
    typedef typename Traits::entry_type entry_type;

    void Rehash();

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    entry_type* pTerminator;
    uint64_t unk18;
    entry_type* pTable;
};

template <class Traits>
struct BSTScatterTableKernel : BSTScatterTableBase<Traits> {
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;
    struct NoOpPreviousValueFunctor {
    };

    const entry_type* GetAt(const entry_type* apTable, unsigned int aHashValue, const key_type& aKey) const
    {
        const entry_type* result = 0;
        if (apTable) {
            const entry_type* entry = &apTable[aHashValue & (this->uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != this->pTerminator);
            }
        }
        return result;
    }
    entry_type* BSTScatterTableKernel_GetNewEntry_BSPathingLOSGridMap(entry_type* apTable);
    template <class Functor>
    bool SetAt(entry_type* apTable, unsigned int aHashValue, const key_type& aKey, const mapped_type& aValue, Functor& arFunctor)
    {
        if (!apTable)
            return false;
        entry_type* entry = &apTable[aHashValue & (this->uiSize - 1)];
        if (!entry->pNext) {
            entry->key = aKey;
            entry->value = aValue;
            entry->pNext = this->pTerminator;
            --this->uiFree;
            return true;
        }
        entry_type* p = entry;
        do {
            if (p->key == aKey) {
                p->value = aValue;
                return true;
            }
            p = p->pNext;
        } while (p != this->pTerminator);
        entry_type* fresh = BSTScatterTableKernel_GetNewEntry_BSPathingLOSGridMap(apTable);
        if (!fresh)
            return false;
        unsigned int hash = Traits::hash_policy::CalculateHash(entry->key);
        entry_type* home = &apTable[hash & (this->uiSize - 1)];
        if (entry == home) {
            fresh->key = aKey;
            fresh->value = aValue;
            fresh->pNext = entry->pNext;
            entry->pNext = fresh;
        } else {
            while (home->pNext != entry)
                home = home->pNext;
            memcpy_s(fresh, sizeof(entry_type), entry, sizeof(entry_type));
            home->pNext = fresh;
            entry->key = aKey;
            entry->value = aValue;
            entry->pNext = this->pTerminator;
        }
        return true;
    }
};

template <class Key, class Value>
class BSTScatterTable : public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {
public:
    typedef BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<Key>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > Kernel;

    bool GetAt(Key aKey, Value& arValue) const
    {
        unsigned int hash = BSTScatterTableDefaultHashPolicy<Key>::CalculateHash(aKey);
        const typename Kernel::entry_type* entry = Kernel::GetAt(this->pTable, hash, aKey);
        bool found = entry != 0;
        if (found)
            arValue = entry->value;
        return found;
    }
    __forceinline void SetAt(Key aKey, const Value& aValue)
    {
        unsigned int hash = BSTScatterTableDefaultHashPolicy<Key>::CalculateHash(aKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->pTable, hash, aKey, aValue, functor))
            this->Rehash();
    }
};

struct BSTHashMapHeader {
    uint64_t unk00;
};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapHeader, public BSTScatterTable<Key, Value> {
};

class BSPathingLOSGridMap {
public:
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount>& aspLOSMap);

    uint64_t unk00;
    BSTHashMap<unsigned int, BSPathingLOSGrid*> NavMeshToLOSGridMap;
    float fPercentSeen;
    uint64_t Center[6];
    float fRadius;
    float fSightRadius;
    BSReadWriteLock Lock;
    uint32_t iRefCount;
};

// src: PC_PDB_2019 0x14251b9a0
bool BSPathingLOSGridMap::SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap, BSTSmartPointerIntrusiveRefCount>& aspLOSMap)
{
    Lock.LockForWrite();
    for (uint32_t i = 0; i < aspLOSMap->Navmeshes.uiSize; ++i) {
        BSNavmesh* pnavmesh = aspLOSMap->Navmeshes.pData[i];
        if (pnavmesh)
            pnavmesh->IncRef();
        BSPathingLOSGrid* pgrid;
        if (!NavMeshToLOSGridMap.GetAt(pnavmesh->GetID(), pgrid)) {
            pgrid = new BSPathingLOSGrid(pnavmesh->QNavmeshInfo());
            NavMeshToLOSGridMap.SetAt(pnavmesh->GetID(), pgrid);
        }
        pgrid->SetSeenTrianglesFromLOSMap(aspLOSMap);
        pnavmesh->DecRef();
    }
    uint32_t total = aspLOSMap->uiUnseen + aspLOSMap->uiSeen;
    fPercentSeen = total ? (float)aspLOSMap->uiSeen / (float)total : 1.0f;
    Lock.UnlockWrite();
    return true;
}
}   // namespace ns_BSPathingLOSGridMap_SetSeenTrianglesFromLOSMap

// @f4 0x14251c400
namespace ns_BSPathingLOSGrid_SetLOSMapFromSeenTriangles {
struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* pointer) { T::Release(pointer); }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(nullptr) {}
    ~BSTSmartPointer() { RefCount::Release(pointer); }
    T* operator->() const { return pointer; }

private:
    T* pointer;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(data)[index]; }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    static void Release(BSNavmesh* navmesh)
    {
        if (navmesh && _InterlockedDecrement(&navmesh->refCount) == 0)
            delete navmesh;
    }
    const BSTArray<unsigned short>* GetTrianglesForGridCell(unsigned gridIndex) const;

private:
    volatile long refCount;
};

class BSNavmeshInfo {
public:
    unsigned navmeshID;
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& navmesh) const;
};

struct BSPathingLOSGridCell {
    virtual ~BSPathingLOSGridCell();
    bool allSeen;
    BSTArray<char> seenTriangles;
    BSNavmeshInfo* navmeshInfo;
    unsigned gridIndex;
};

class BSPathingLOSMap {
public:
    char* GetArrayForNavMesh(unsigned navmeshID);
};

class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();
    bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& map);

private:
    BSTArray<BSPathingLOSGridCell*> cells;
};

// src: PC_PDB_2019 0x14251c400
bool BSPathingLOSGrid::SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& map)
{
    for (unsigned i = 0; i < cells.size; ++i) {
        const BSPathingLOSGridCell* cell = cells[i];
        char* visibility = map->GetArrayForNavMesh(cell->navmeshInfo->navmeshID);
        if (!visibility)
            continue;

        const BSNavmeshInfo* info = cell->navmeshInfo;
        BSTSmartPointer<BSNavmesh> navmesh;
        if (!info->GetNavMesh(navmesh))
            continue;

        const BSTArray<unsigned short>* triangles = navmesh->GetTrianglesForGridCell(cell->gridIndex);
        if (!triangles)
            continue;

        const unsigned seenCount = cell->seenTriangles.size;
        if (seenCount != 0) {
            const unsigned triangleCount = triangles->size;
            const unsigned count = seenCount < triangleCount ? seenCount : triangleCount;
            for (unsigned j = 0; j < count; ++j)
                visibility[(*triangles)[j]] = cell->seenTriangles[j];
        } else if (cell->allSeen) {
            for (unsigned j = 0; j < triangles->size; ++j)
                visibility[(*triangles)[j]] = 3;
        } else {
            for (unsigned j = 0; j < triangles->size; ++j) {
                const unsigned short triangle = (*triangles)[j];
                if (visibility[triangle] == 0x7f)
                    visibility[triangle] = 0;
            }
        }
    }
    return true;
}
}   // namespace ns_BSPathingLOSGrid_SetLOSMapFromSeenTriangles

// @f4 0x14251c580
namespace ns_BSPathingLOSGrid_SetSeenTrianglesFromLOSMap {
// Reference count of an intrusively counted object.  src: RTTI (BSIntrusiveRefCounted)
struct BSIntrusiveRefCounted {
    void IncRef() { _InterlockedIncrement(&refCount); }
    uint32_t DecRef() { return _InterlockedDecrement(&refCount); }

    long refCount;
};

// Reference-count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object)
    {
        object->IncRef();
    }

    template <class T>
    static void Release(T* object)
    {
        if (object->DecRef() == 0) {
            object->DeleteThis(1);
        }
    }
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(0) {}
    ~BSTSmartPointer()
    {
        if (object) {
            RefCountPolicy::Release(object);
        }
    }

    T* object;
};

// A dynamic array.  src: PC_PDB_2019
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // src: PC_PDB_2019 0x14251f360 (for T = char)
    bool SetSize(uint32_t newSize);

    void Clear(bool freeMemory)
    {
        if (this->data) {
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

// A navigation mesh.  src: RTTI
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual void DeleteThis(uint32_t flags);

    // src: PC_PDB_2019 0x1424b6fb0
    const BSTArray<uint16_t>* GetTrianglesForGridCell(uint32_t cellIndex) const;
};

// Identifies a navigation mesh.  src: PC_PDB_2019
class BSNavmeshInfo {
public:
    // src: PC_PDB_2019 0x14250edb0
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& navmesh) const;

    uint32_t navmeshID;
};

// Line-of-sight values per navmesh triangle.  src: PC_PDB_2019
class BSPathingLOSMap {
public:
    // src: PC_PDB_2019 0x14251fde0
    char* GetArrayForNavMesh(uint32_t navmeshID);
};

// One cell of a line-of-sight grid.  src: RTTI
class BSPathingLOSGridCell {
public:
    virtual ~BSPathingLOSGridCell();

    // src: PC_PDB_2019 0x14251cbc0
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap)
    {
        char* losValues = losMap.object->GetArrayForNavMesh(navmeshInfo->navmeshID);
        if (!losValues) {
            return false;
        }
        BSTSmartPointer<BSNavmesh> navmesh;
        if (!navmeshInfo->GetNavMesh(navmesh)) {
            return false;
        }
        const BSTArray<uint16_t>* triangles = navmesh.object->GetTrianglesForGridCell(gridCellIndex);
        if (!triangles) {
            return false;
        }
        seenTriangles.Clear(false);
        seenTriangles.SetSize(triangles->size);
        allSeen = true;
        for (uint32_t i = 0; i < triangles->size; ++i) {
            seenTriangles[i] = losValues[(*triangles)[i]];
            if (seenTriangles[i] <= 0 || seenTriangles[i] >= 0x7F) {
                allSeen = false;
            }
        }
        if (allSeen) {
            seenTriangles.Clear(true);
        }
        return true;
    }

    bool allSeen;                  // 08
    BSTArray<char> seenTriangles;  // 10
    BSNavmeshInfo* navmeshInfo;    // 28
    uint32_t gridCellIndex;        // 30
};

// A grid of line-of-sight cells.  src: RTTI
class BSPathingLOSGrid {
public:
    virtual ~BSPathingLOSGrid();

    // src: PC_PDB_2019 0x14251c580
    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap);

    BSTArray<BSPathingLOSGridCell*> cells;  // 08
};

// src: PC_PDB_2019 0x14251c580
bool BSPathingLOSGrid::SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap)
{
    for (uint32_t i = 0; i < cells.size; ++i) {
        cells[i]->SetSeenTrianglesFromLOSMap(losMap);
    }
    return true;
}
}   // namespace ns_BSPathingLOSGrid_SetSeenTrianglesFromLOSMap

// @f4 0x14251c770
namespace ns_BSPathingLOSGrid_SetLocationSeen {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();

    long DecRef() { return _InterlockedDecrement(&refCount); }

private:
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : ptr(nullptr) {}
    ~BSTSmartPointer() {
        T* object = ptr;
        if (object && object->DecRef() == 0)
            delete object;
    }
    T* operator->() const { return ptr; }

private:
    T* ptr;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

protected:
    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
extern "C" void BSTArrayBase_dtor(BSTArrayBase*);

template <class T>
class BSScrapArray : private BSScrapArrayAllocator, private BSTArrayBase {
public:
    BSScrapArray() { BSTArrayBase_ctor(this); }
    ~BSScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    const T* begin() const { return static_cast<const T*>(data); }
    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int index) const { return begin()[index]; }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    unsigned int GetGridIndicesForTriangle(unsigned short triangle, BSScrapArray<unsigned int>& indices) const;
};

class BSPathingLocation {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& navMesh) const;
    unsigned short GetTriangleIndex() const { return triangleIndex; }

private:
    unsigned char locationData[0x28];
    unsigned short triangleIndex;
};

class BSPathingLOSGridCell {
public:
    bool SetLocationSeen(const BSPathingLocation& location, bool seen);
};

class LOSGridCellArray : private BSTArrayHeapAllocator, private BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }
    BSPathingLOSGridCell* const& operator[](unsigned int index) const {
        return static_cast<BSPathingLOSGridCell* const*>(data)[index];
    }
};

class BSPathingLOSGrid {
public:
    bool SetLocationSeen(const BSPathingLocation& location, bool seen);

private:
    virtual ~BSPathingLOSGrid();
    LOSGridCellArray cells;
};

// src: PC_PDB_2019 0x14251c770
bool BSPathingLOSGrid::SetLocationSeen(const BSPathingLocation& location, bool seen) {
    BSTSmartPointer<BSNavmesh> navMesh;
    bool changed = false;
    if (location.GetNavMesh(navMesh)) {
        BSScrapArray<unsigned int> indices;
        navMesh->GetGridIndicesForTriangle(location.GetTriangleIndex(), indices);
        const unsigned int gridSize = cells.GetSize();
        for (unsigned int index = 0, count = indices.GetSize(); index < count; ++index) {
            const unsigned int cellIndex = indices[index];
            if (cellIndex < gridSize) {
                if (cells[cellIndex]->SetLocationSeen(location, seen))
                    changed = true;
            }
        }
    }
    return changed;
}
}   // namespace ns_BSPathingLOSGrid_SetLocationSeen

// @f4 0x14251ca80
namespace ns_BSPathingLOSGridCell_SetLOSMapFromSeenTriangles {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

struct BSIntrusiveRefCounted {
    long refCount;
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T> static void Release(T* pointer) {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0)
            delete pointer;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer() { RefCountPolicy::Release(pointer); }

    T* operator->() const { return pointer; }

private:
    T* pointer;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    const BSTArray<unsigned short>* GetTrianglesForGridCell(unsigned int cellID) const;
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& mesh) const;
    unsigned int navmeshID;
};

class BSPathingLOSMap {
public:
    char* GetArrayForNavMesh(unsigned int navmeshID);
};

class BSPathingStreamRead;
class BSPathingLOSGridCell {
public:
    virtual void Read(BSPathingStreamRead& stream);
    bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& losMap);

private:
    bool allTrianglesSeen;
    BSTArray<char> seenTriangles;
    BSNavmeshInfo* navmesh;
    unsigned int cellID;
};

// src: PC_PDB_2019 0x14251ca80
bool BSPathingLOSGridCell::SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap>& losMap) {
    const unsigned int navmeshID = navmesh->navmeshID;
    char* visibility = losMap->GetArrayForNavMesh(navmeshID);
    if (!visibility)
        return false;

    BSTSmartPointer<BSNavmesh> mesh;
    if (!navmesh->GetNavMesh(mesh))
        return false;

    const BSTArray<unsigned short>* triangles = mesh->GetTrianglesForGridCell(cellID);
    if (!triangles)
        return false;

    enum { kUnseen = 0, kSeen = 3, kUnknown = 0x7f };
    if (seenTriangles.size) {
        const unsigned int count = seenTriangles.size < triangles->size ? seenTriangles.size : triangles->size;
        for (unsigned int index = 0; index < count; ++index)
            visibility[(*triangles)[index]] = seenTriangles[index];
    } else if (allTrianglesSeen) {
        for (unsigned int index = 0; index < triangles->size; ++index)
            visibility[(*triangles)[index]] = kSeen;
    } else {
        for (unsigned int index = 0; index < triangles->size; ++index) {
            const unsigned short triangle = (*triangles)[index];
            if (visibility[triangle] == kUnknown)
                visibility[triangle] = kUnseen;
        }
    }
    return true;
}
}   // namespace ns_BSPathingLOSGridCell_SetLOSMapFromSeenTriangles

// @f4 0x14251cbc0
namespace ns_BSPathingLOSGridCell_SetSeenTrianglesFromLOSMap {
// Fills a grid cell's per-triangle seen values from a line-of-sight map.

// The engine's dynamic array.  src: PC_PDB_2019 (template name and members)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t newSize);

    T* GetData() const { return static_cast<T*>(this->data); }
    uint32_t GetSize() const { return size; }

    void Clear()
    {
        if (this->data) {
            size = 0;
        }
    }

    void FreeMemory()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
};

// Reference-count policy of BSTSmartPointer.  src: PC_PDB_2019
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis(1);
        }
    }
};

// A reference-counted pointer.  src: PC_PDB_2019
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(0) {}
    ~BSTSmartPointer()
    {
        if (object) {
            RefCountPolicy::Release(object);
        }
    }

    T* get() const { return object; }
    T* operator->() const { return object; }

    T* object;
};

// A navigation mesh.  src: PC_PDB_2019
class BSNavmesh {
public:
    virtual void DeleteThis(uint32_t flags);

    const BSTArray<uint16_t, BSTArrayHeapAllocator>* GetTrianglesForGridCell(uint32_t cell) const;

    long refCount;
};

// The handle of a loaded navigation mesh.  src: PC_PDB_2019
class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh>& navmesh) const;

    uint32_t navmeshID;
};

// Per-triangle line-of-sight values for a set of navigation meshes.  src: PC_PDB_2019
class BSPathingLOSMap {
public:
    char* GetArrayForNavMesh(uint32_t navmeshID);

    long refCount;
};

class BSPathingStreamRead;
class BSPathingStreamWrite;

// One navmesh's part of a line-of-sight grid.  src: PC_PDB_2019
class BSPathingLOSGridCell {
public:
    virtual void Read(BSPathingStreamRead& stream);
    virtual void Write(BSPathingStreamWrite& stream) const;

    bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap);

    bool allSeen;
    BSTArray<char, BSTArrayHeapAllocator> seenTriangles;
    BSNavmeshInfo* navmeshInfo;
    uint32_t gridCell;
};

// src: PC_PDB_2019 0x14251cbc0
bool BSPathingLOSGridCell::SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap>& losMap)
{
    uint32_t navmeshID = navmeshInfo->navmeshID;
    char* losValues = losMap->GetArrayForNavMesh(navmeshID);
    if (!losValues) {
        return false;
    }

    bool result;
    BSTSmartPointer<BSNavmesh> navmesh;
    const BSTArray<uint16_t, BSTArrayHeapAllocator>* triangles;
    if (navmeshInfo->GetNavMesh(navmesh) && (triangles = navmesh.get()->GetTrianglesForGridCell(gridCell)) != 0) {
        seenTriangles.Clear();
        seenTriangles.SetSize(triangles->GetSize());
        allSeen = true;
        for (uint32_t i = 0; i < triangles->GetSize(); ++i) {
            seenTriangles.GetData()[i] = losValues[triangles->GetData()[i]];
            if (static_cast<uint8_t>(seenTriangles.GetData()[i] - 1) > 125) {
                allSeen = false;
            }
        }
        if (allSeen) {
            seenTriangles.FreeMemory();
        }
        result = true;
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSPathingLOSGridCell_SetSeenTrianglesFromLOSMap

// @f4 0x14251cdb0
namespace ns_BSPathingLOSGridCell_SetLocationSeen {
// A reference-counted object (count at +8) deleted through its virtual destructor.
class Shared_14251cdb0
{
public:
    virtual ~Shared_14251cdb0();
    volatile long refCount;      // 0x08
};

// Strong pointer to a Shared object.
struct SharedPtr
{
    Shared_14251cdb0* object;

    SharedPtr() : object(0) {}
    ~SharedPtr()
    {
        Shared_14251cdb0* p = object;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }
};

// BSTArray<uint16_t>.
struct IdArray
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

// BSTArray<int8_t>.
struct FlagArray
{
    BSTArrayHeapAllocator allocator;   // 0x00
    BSTArrayBase base;                 // 0x10
};

struct Key
{
    char pad00[0x28];
    uint16_t id;                 // 0x28
};

struct Source;
bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(Source* source, SharedPtr* result);
IdArray* BSNavmesh_GetTrianglesForGridCell(Shared_14251cdb0* object, uint32_t id);
void BSTArray_char_BSTArrayHeapAllocator_SetSize(FlagArray* array, uint32_t count);

struct Owner
{
    void* vtable;                // 0x00
    bool rebuild;                // 0x08
    char pad09[7];
    FlagArray flags;   // 0x10
    Source* source;    // 0x28
    uint32_t id;                 // 0x30

    bool BSPathingLOSGridCell_SetLocationSeen(Key* key, bool set);
};

// Updates the flag of key (-1 = key, 1 = other; set gives 1). When rebuild is pending, the flag array is rebuilt from
// the source's id list instead, unless set is true. Returns false when the source has no list or key is absent.
bool Owner::BSPathingLOSGridCell_SetLocationSeen(Key* key, bool set)
{
    SharedPtr object;
    if (!BSNavmeshInfo_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(source, &object))
        return false;
    IdArray* ids = BSNavmesh_GetTrianglesForGridCell(object.object, id);
    if (rebuild)
    {
        if (set)
            return true;
        rebuild = false;
        BSTArray_char_BSTArrayHeapAllocator_SetSize(&flags, ids->base.size);
        for (uint32_t i = 0; i < ids->base.size; ++i)
        {
            if (((uint16_t*)ids->allocator.data)[i] == key->id)
                ((int8_t*)flags.allocator.data)[i] = -1;
            else
                ((int8_t*)flags.allocator.data)[i] = 1;
        }
        return true;
    }
    if (ids->base.size != flags.base.size)
        return false;
    for (uint32_t i = 0; i < ids->base.size; ++i)
    {
        if (((uint16_t*)ids->allocator.data)[i] == key->id)
        {
            ((int8_t*)flags.allocator.data)[i] = set ? 1 : -1;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSPathingLOSGridCell_SetLocationSeen

// @f4 0x14251e000
namespace ns_BSPathingLOSGrid_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class BSPathingLOSGridCell
{
public:
    virtual ~BSPathingLOSGridCell();
};

class CellArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~CellArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class BSNavmeshInfo;

// src: PC_PDB_2019 0x14251e000
class BSPathingLOSGrid
{
public:
    virtual ~BSPathingLOSGrid();

    CellArray LOSGridCells;   // 0x08
    BSNavmeshInfo* pNavMeshInfo;        // 0x20
};

BSPathingLOSGrid::~BSPathingLOSGrid()
{
    for (uint32_t i = 0; i < LOSGridCells.size; i++)
    {
        BSPathingLOSGridCell* cell = ((BSPathingLOSGridCell**)LOSGridCells.data)[i];
        if (cell)
            delete cell;
    }
}
}   // namespace ns_BSPathingLOSGrid_dtor

// @f4 0x14251ebe0
namespace ns_BSPathingStream_Trait_BSPathingLOSGrid_Read {
void* MemoryManager_Allocate(void* pool, size_t size, size_t alignment, int flags);
void MemoryManager_UpdateInitState(void* pool, void* flag);
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

struct BSPathingLOSGridArray {
    BSPathingLOSGridArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

class BSPathingLOSGrid {
public:
    BSPathingLOSGrid()
    {
        unknown20 = 0;
    }

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, 0);
    }

    virtual void Slot0();
    virtual void Initialize(void* owner);

    BSPathingLOSGridArray array;
    void* unknown20;
};

// Creates a line-of-sight grid from the pool, stores it in the output slot and initialises it with the owner.
bool BSPathingStream_Trait_BSPathingLOSGrid_Read(void* owner, BSPathingLOSGrid** output)
{
    BSPathingLOSGrid* grid = new BSPathingLOSGrid;
    *output = grid;
    grid->Initialize(owner);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_BSPathingLOSGrid_Read

// @f4 0x14251ee20
namespace ns_BSPathingStream_Trait_Read_BSPathingLOSGridMap_2 {
class BSPathingLOSGrid;
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager *apInstanceBuffer, unsigned *apuiInitFence);
extern void *MemoryManager_Allocate(MemoryManager *self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void ReadByte();
  virtual void ReadShort();
  virtual void ReadInt();
  virtual void ReadUnsigned(unsigned &);
};

struct Allocation : BSTArrayHeapAllocator {
  Allocation() { BSTArrayHeapAllocator_ctor(this); }
};
struct Count : BSTArrayBase {
  Count() { BSTArrayBase_ctor(this); }
};
struct GridArray : Allocation, Count {};

class BSPathingLOSGrid {
public:
  BSPathingLOSGrid() : pData(0) {}
  virtual ~BSPathingLOSGrid();
  virtual bool Read(BSPathingStreamRead &arStream);
  static void *operator new(size_t bytes) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, bytes, 0, false);
  }
  GridArray Cells;
  void *pData;
};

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
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
extern void BSTScatterTableKernel_NoOpFunctor_u_int_BSPathingLOSGrid(const unsigned &, BSPathingLOSGrid *const &);
extern bool BSTScatterTableKernel_SetAt_BSPathingLOSGridMap(GridTable *self, GridTable::Entry *apTable, unsigned int auiHashValue, const unsigned &aKey,
                          BSPathingLOSGrid *const &aValue, GridTable::NoOpPreviousValueFunctor &arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_BSPathingLOSGridMap(GridTable *self);

struct BSTDefaultScatterTable {};
template <class K, class V, class Policy> class BSTHashMap {
public:
  void *policy;
  GridTable table;
};
class BSPathingStream {
public:
  template <class T> class Trait;
};
typedef BSTHashMap<unsigned, BSPathingLOSGrid *, BSTDefaultScatterTable> GridMap;
template <> class BSPathingStream::Trait<GridMap> {
public:
  static bool Read(BSPathingStreamRead &arStream, GridMap &arRetVal);
};

// src: PC_PDB_2019 0x14251ee20
bool BSPathingStream::Trait<GridMap>::Read(BSPathingStreamRead &arStream, GridMap &arRetVal) {
  GridTable &map = arRetVal.table;
  typedef GridTable::Entry Entry;
  Entry *entry = map.entries;
  if (entry) {
    for (unsigned remaining = map.capacity; remaining--; ++entry) {
      if (entry->next) {
        BSTScatterTableKernel_NoOpFunctor_u_int_BSPathingLOSGrid(entry->key, entry->value);
        entry->next = 0;
      }
    }
  } else {
    map.capacity = 0;
  }
  map.freeIndex = map.freeCount = map.capacity;
  unsigned isize;
  arStream.ReadUnsigned(isize);
  for (unsigned i = 0; i < isize; ++i) {
    unsigned key;
    arStream.ReadUnsigned(key);
    BSPathingLOSGrid *val = new BSPathingLOSGrid;
    val->Read(arStream);
    const unsigned hash = GridTable::Hash(key);
    GridTable::NoOpPreviousValueFunctor functor;
    while (!BSTScatterTableKernel_SetAt_BSPathingLOSGridMap(&map, map.entries, hash, key, val, functor))
      BSTScatterTableBase_Rehash_BSPathingLOSGridMap(&map);
  }
  return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSPathingLOSGridMap_2
