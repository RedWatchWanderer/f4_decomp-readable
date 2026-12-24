// Functions of bspathfinding/BSNavmesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <windows.h>
#include "BSTArray.h"

// @f4 0x1424aca20
namespace ns_BSNavmesh_dtor {
extern __declspec(thread) unsigned etMemContextS_2;

class BSNavmeshGrid;
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;

extern void BSNavmeshGrid_Clear(BSNavmeshGrid *self);
extern void BSTScatterTableKernel_NoOpFunctor_NavMesh(unsigned short const &arg0, unsigned short const &arg1);
extern void BSTScatterTableKernel_NoOpFunctor_u_int_u_int_ExtraDataList(unsigned int const &arg0, unsigned int const &arg1);
extern void BSNavmesh_ClearPrecuts(class BSNavmesh *self);
extern void BSTScatterTableBase_dtor_BSNavmesh_4(void *table);
extern void MemoryManager_UpdateInitState(MemoryManager *instance, unsigned *fence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *mem, bool aligned);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator *self);
extern void BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(void *table);
extern void BSTScatterTableBase_dtor_ExtraDataList(void *table);
extern void BSTScatterTableBase_dtor_BSNavmesh_5(void *table);
extern void BSTArray_NiPointer_BSNavmeshObstacleUndoData_BSTArrayHeapAllocator_dtor(void *array);
extern void BSTScatterTableBase_dtor_BSNavmesh(void *table);
extern void BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_dtor(void *array);
extern void BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_dtor(void *array);

struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 0x48; }
    ~ScopedMemoryContext() { etMemContextS_2 = previous; }
};

class DoorObject {
public:
    virtual ~DoorObject();
    long refCount;
};
class PathingCell {
public:
    virtual ~PathingCell();
    long refCount;
};

struct DoorPortal {
    DoorObject *ptr;
    unsigned data[2];
    ~DoorPortal() {
        DoorObject *object = ptr;
        if (object) {
            if (_InterlockedDecrement(&object->refCount) == 0)
                delete object;
        }
    }
};
struct CellPtr {
    PathingCell *ptr;
    ~CellPtr() {
        PathingCell *object = ptr;
        if (object) {
            unsigned count = _InterlockedDecrement(&object->refCount);
            if (count == 0)
                delete object;
        }
    }
};

struct ShortEntry { unsigned short key, value; ShortEntry *next;
    static __forceinline void Visit(ShortEntry *e) { BSTScatterTableKernel_NoOpFunctor_NavMesh(e->key, e->value); }
    static void Destroy(void *table) { BSTScatterTableBase_dtor_BSNavmesh(table); } };
struct IntEntry { unsigned key, value; IntEntry *next;
    static void Destroy(void *table) { BSTScatterTableBase_dtor_BGSAnimationSubGraphDataSingleton(table); } };
struct SetEntry { unsigned key; unsigned pad; SetEntry *next;
    static __forceinline void Visit(SetEntry *e) { BSTScatterTableKernel_NoOpFunctor_u_int_u_int_ExtraDataList(e->key, e->key); }
    static void Destroy(void *table) { BSTScatterTableBase_dtor_ExtraDataList(table); } };
struct PrecutEntry { unsigned key; unsigned pad; PrecutEntry *next;
    static void Destroy(void *table) { BSTScatterTableBase_dtor_BSNavmesh_5(table); } };

template <class E> struct ScatterBase {
    unsigned pad08, capacity, freeList, freeCount;
    void *sentinel, *allocator;
    E *entries;
    ~ScatterBase() { E::Destroy(this); }
    __forceinline void Clear() {
        if (entries) {
            E *entry = entries;
            unsigned n = capacity; if (n) do { --n; if (entry->next) { E::Visit(entry); entry->next = 0; } ++entry; } while (n);
        } else {
            capacity = 0;
        }
        freeList = capacity;
        freeCount = capacity;
    }
};
template <class E> struct ScatterTable {
    void *pad00;
    ScatterBase<E> table;
};

struct ObstacleEntry { unsigned short key; ObstacleEntry *next;
    static void Destroy(void *table) { BSTScatterTableBase_dtor_BSNavmesh_4(table); } };
struct ObstacleMap {
    void *pad00;
    ScatterBase<ObstacleEntry> table;
    static void operator delete(void *mem) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, mem, false);
    }
};

struct ArrayData : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
template <class T> struct NavArray : ArrayData {
    ~NavArray() {
        this->Clear();
        BSTArrayBase_dtor(static_cast<BSTArrayBase *>(this));
        BSTArrayHeapAllocator_dtor(static_cast<BSTArrayHeapAllocator *>(this));
    }
};
struct DoorPortalArray : ArrayData {
    __forceinline void Clear() {
        if (this->data) {
            DoorPortal *item = static_cast<DoorPortal *>(this->data);
            unsigned n = this->size; for (unsigned i = 0; i < n; ++i, ++item) item->~DoorPortal();
            this->Deallocate();
            this->size = 0;
        }
    }
    ~DoorPortalArray() { BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_dtor(this); }
};
struct ClosedDoorArray : ArrayData { ~ClosedDoorArray() { BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_dtor(this); } };
struct ObstacleArray : ArrayData { ~ObstacleArray() { BSTArray_NiPointer_BSNavmeshObstacleUndoData_BSTArrayHeapAllocator_dtor(this); } };

struct NavVertex;
struct NavTriangle;
struct NavEdge;
struct NavCover;
struct NavLink;
struct NavWaypoint;
struct NavPOV;
struct NavGrid { char data[48]; };

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    long refCount;
    NavArray<NavVertex> Vertices;
    NavArray<NavTriangle> Triangles;
    NavArray<NavEdge> ExtraEdgeInfo;
    DoorPortalArray DoorPortals;
    ClosedDoorArray ClosedDoors;
    NavArray<NavCover> CoverArray;
    ScatterTable<ShortEntry> CoverMap;
    NavGrid MeshGrid;
    ObstacleArray Obstacles;
    ObstacleMap *pTriangleToObstacleMap;
    NavArray<NavPOV> ObstaclePOVs;
    ScatterTable<PrecutEntry> Precuts;
    ScatterTable<SetEntry> ActivePrecutsA;
    ScatterTable<IntEntry> PortalSwapsA;
    NavArray<NavLink> DisabledLinksA;
    CellPtr spParentCell;
    void *pNavmeshInfo;
    NavArray<NavWaypoint> WaypointsA;
};

// src: PC_PDB_2019 0x1424aca20
BSNavmesh::~BSNavmesh() {
    ScopedMemoryContext context;
    Vertices.Clear();
    Triangles.Clear();
    ExtraEdgeInfo.Clear();
    DoorPortals.Clear();
    CoverArray.Clear();
    CoverMap.table.Clear();
    BSNavmeshGrid_Clear(reinterpret_cast<BSNavmeshGrid *>(&MeshGrid));
    if (pTriangleToObstacleMap)
        delete pTriangleToObstacleMap;
    ActivePrecutsA.table.Clear();
    DisabledLinksA.Clear();
    BSNavmesh_ClearPrecuts(this);
}
}   // namespace ns_BSNavmesh_dtor

// @f4 0x1424ace00
namespace ns_BSNavmesh_DoClearNavMesh {
extern __declspec(thread) unsigned etMemContextS_2;

class BSNavmesh;
class BSNavmeshGrid;

extern void BSNavmeshGrid_Clear(BSNavmeshGrid *self);
extern void BSTScatterTableKernel_NoOpFunctor_NavMesh(unsigned short const &arg0, unsigned short const &arg1);
extern void BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(unsigned int const &arg0, unsigned int const &arg1);
extern void BSTScatterTableKernel_NoOpFunctor_u_int_u_int_ExtraDataList(unsigned int const &arg0, unsigned int const &arg1);
extern void BSNavmesh_ClearPrecuts(BSNavmesh *self);

struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 0x48; }
    ~ScopedMemoryContext() { etMemContextS_2 = previous; }
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    long refCount;
};

class DoorObject {
public:
    virtual ~DoorObject();
    long refCount;
};

struct ObstaclePtr {
    NiRefObject *ptr;
    ~ObstaclePtr() {
        NiRefObject *object = ptr;
        if (object) {
            unsigned count = _InterlockedDecrement(&object->refCount);
            if (count == 0)
                object->DeleteThis();
        }
    }
};
struct DoorPortal {
    DoorObject *ptr;
    unsigned data[2];
    ~DoorPortal() {
        DoorObject *object = ptr;
        if (object) {
            unsigned count = _InterlockedDecrement(&object->refCount);
            if (count == 0)
                delete object;
        }
    }
};

struct ShortEntry { unsigned short key, value; ShortEntry *next;
    static __forceinline void Visit(ShortEntry *e) { BSTScatterTableKernel_NoOpFunctor_NavMesh(e->key, e->value); } };
struct IntEntry { unsigned key, value; IntEntry *next;
    static __forceinline void Visit(IntEntry *e) { BSTScatterTableKernel_NoOpFunctor_BGSAnimationSubGraphDataSingleton(e->key, e->value); } };
struct SetEntry { unsigned key; unsigned pad; SetEntry *next;
    static __forceinline void Visit(SetEntry *e) { BSTScatterTableKernel_NoOpFunctor_u_int_u_int_ExtraDataList(e->key, e->key); } };

template <class E> struct ScatterTable {
    void *pad00;
    unsigned pad08, capacity, freeList, freeCount;
    void *sentinel, *allocator;
    E *entries;
    __forceinline void Clear() {
        if (entries) {
            E *entry = entries;
            unsigned n = capacity; if (n) do { --n; if (entry->next) { E::Visit(entry); entry->next = 0; } ++entry; } while (n);
        } else {
            capacity = 0;
        }
        freeList = capacity;
        freeCount = capacity;
    }
};
typedef ScatterTable<ShortEntry> ShortMap;
typedef ScatterTable<IntEntry> IntMap;
typedef ScatterTable<SetEntry> IntSet;

template <class T> struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
    __forceinline void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
template <class T> struct NavRefArray : NavArray<T> {
    __forceinline void Clear() {
        if (this->data) {
            T *item = static_cast<T *>(this->data);
            unsigned n = this->size; for (unsigned i = 0; i < n; ++i, ++item) item->~T();
            this->Deallocate();
            this->size = 0;
        }
    }
};

struct NavVertex;
struct NavTriangle;
struct NavEdge;
struct NavCover;
struct NavLink;
struct NavWaypoint;
struct NavGrid { char data[48]; };

class BSNavmesh {
public:
    void DoClearNavMesh();
    void *vtable;
    long refCount;
    NavArray<NavVertex> Vertices;
    NavArray<NavTriangle> Triangles;
    NavArray<NavEdge> ExtraEdgeInfo;
    NavRefArray<DoorPortal> DoorPortals;
    char ClosedDoors[24];
    NavArray<NavCover> CoverArray;
    ShortMap CoverMap;
    NavGrid MeshGrid;
    NavRefArray<ObstaclePtr> Obstacles;
    void *pTriangleToObstacleMap;
    char ObstaclePOVs[24];
    char Precuts[48];
    IntSet ActivePrecutsA;
    IntMap PortalSwapsA;
    NavArray<NavLink> DisabledLinksA;
    void *spParentCell;
    void *pNavmeshInfo;
    NavArray<NavWaypoint> WaypointsA;
};

// src: PC_PDB_2019 0x1424ace00
void BSNavmesh::DoClearNavMesh() {
    ScopedMemoryContext context;
    Vertices.Clear();
    Triangles.Clear();
    ExtraEdgeInfo.Clear();
    BSNavmeshGrid_Clear(reinterpret_cast<BSNavmeshGrid *>(&MeshGrid));
    CoverArray.Clear();
    CoverMap.Clear();
    Obstacles.Clear();
    DoorPortals.Clear();
    PortalSwapsA.Clear();
    WaypointsA.Clear();
    ActivePrecutsA.Clear();
    DisabledLinksA.Clear();
    BSNavmesh_ClearPrecuts(this);
}
}   // namespace ns_BSNavmesh_DoClearNavMesh
