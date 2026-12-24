// Functions of shared/pathfinding/pathing/Pathfind in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSPathingLocation.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSIntrusiveRefCounted.h"
#include "TESForm.h"
#include <float.h>
#include <intrin.h>
#include <new>

// @f4 0x14076f4b0
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_FindNavmeshesForLocation_Pathfind_3 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class BSPathingCell : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingCell();
};
class PathingCell : public BSPathingCell {};
class BSPathing;
class TESWorldSpace;
class NavMeshArray;
class TESObjectCELL : public TESForm {
public:
    void *fullNameTable;
    const char *fullName;
    BSSpinLock GrassCreateLock, GrassTaskLock;
    unsigned short sCellFlags, sCellGameFlags;
    unsigned char cCellState;
    bool bAutoWaterLoaded, bCellDetached;
    void *spExtraList;
    void *pCellData;
    class TESObjectLAND *pCellLand;
    float fWaterHeight;
    NavMeshArray *pNavMeshes;
    BSTArray<class TESObjectREFR *, BSTArrayHeapAllocator> ReferencesA;
    void *spAutoWater;
    unsigned char WaterSet[48];
    BSSpinLock kSpinLock;
    TESWorldSpace *pWorldSpace;

    bool IsInterior() const { return (sCellFlags & 1) != 0; }
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    long *refs() { return reinterpret_cast<long *>(&uiRefCount); }
};
class TESChildCell {
public:
    virtual ~TESChildCell();
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    virtual ~NavMesh();
    bool deleted() const { return ((iFormFlags >> 5) & 1) != 0; }
};

template<class T, template<class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T *pPtr;
    explicit BSTSmartPointer(T *ptr) : pPtr(ptr) { Acquire(ptr); }
    BSTSmartPointer() : pPtr(0) {}
    static void Acquire(T *ptr) {
        if (ptr) _InterlockedIncrement(ptr->refs());
    }
    BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
        Acquire(other.pPtr);
    }
    template<class U> explicit BSTSmartPointer(const BSTSmartPointer<U> &other) : pPtr(other.pPtr) {
        if (other.pPtr) _InterlockedIncrement(other.pPtr->refs());
    }
    ~BSTSmartPointer() {
        T *ptr = pPtr;
        if (ptr && ptr->DecRef() == 0) delete ptr;
    }
    T *operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer &other) const { return pPtr == other.pPtr; }
};
typedef BSTSmartPointer<BSNavmesh> MeshPtr;
typedef BSTSmartPointer<BSPathingCell> CellPtr;

extern BSReadWriteLock NavMeshArray_ArrayAccessLock;
extern const float CELL_WIDTH_FLOAT;
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
struct NavMeshReadLock {
    NavMeshReadLock() { NavMeshArray_ArrayAccessLock.LockForRead(); }
    ~NavMeshReadLock() { NavMeshArray_ArrayAccessLock.UnlockRead(); }
};
class NavMeshArray {
public:
    BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator> NavMeshes;
    __forceinline BSTSmartPointer<NavMesh> operator[](unsigned i) const {
        NavMeshReadLock lock;
        if (i >= NavMeshes.size) return BSTSmartPointer<NavMesh>();
        return static_cast<BSTSmartPointer<NavMesh> *>(NavMeshes.data)[i];
    }
};

class BSNavmeshInfo {
public:
    unsigned NavMeshID;
    NiPoint3 ApproxLocation;
    void *pConnectedDoorsA;
    unsigned *pAdjacentMeshesA;
    BSTArray<unsigned, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount, usAdjacentMeshCount;

    unsigned short Count() const {
        return static_cast<unsigned short>(usAdjacentMeshCount + AdjacentDynamicMeshesA.size);
    }
    unsigned GetAdjacentMesh(unsigned short index) const {
        unsigned id = 0;
        if (index < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) id = pAdjacentMeshesA[index];
        } else {
            index -= usAdjacentMeshCount;
            if (index < AdjacentDynamicMeshesA.size)
                id = static_cast<unsigned *>(AdjacentDynamicMeshesA.data)[index];
        }
        return id;
    }
};
class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual void UnknownSlot1();
    virtual BSNavmeshInfo *GetNavMeshInfo(unsigned id);
};
extern BSNavmeshInfoMap *BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

extern const CellPtr &BSPathingLocation_GetCell(const BSPathingLocation *self);
extern TESObjectCELL *PathingCell_GetCell(const PathingCell *self);
extern void TESObjectCELL_GetDataXandY(const TESObjectCELL *self, int &arX, int &arY);
extern bool BSPathing_DoAABBsOverlap(const BSPathing *self, const NiPoint3 &bound1Min, const NiPoint3 &bound1Max,
                          const NiPoint3 &bound2Min, const NiPoint3 &bound2Max);
extern TESWorldSpace *TESObjectCELL_GetWorldSpace(const TESObjectCELL *self);
extern TESObjectCELL *TESWorldSpace_GetCellFromKey(const TESWorldSpace *self, unsigned auiKey);
extern NavMeshArray *TESObjectCELL_GetNavMeshArray(TESObjectCELL *self);
extern bool BSPathingLocation_ResolveNavMeshInfo_void(BSPathingLocation *self);
extern bool BSPathingLocation_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(const BSPathingLocation *self, MeshPtr &arRetNavMesh);
extern BSNavmeshInfo *BSNavmesh_QNavmeshInfo(const BSNavmesh *self);
extern bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(const BSNavmeshInfo *self, MeshPtr &aReturnNavMeshPtr);
// Returns the address of spParentCell, which the caller dereferences before GetCell.
extern const CellPtr &BSNavmesh_QParentCell(const BSNavmesh *self);
extern bool BSNavmesh_GetBounds(const BSNavmesh *self, NiPoint3 &aRetMin, NiPoint3 &aRetMax);

class CellList : public BSTArray<TESObjectCELL *, BSScrapArrayAllocator> {
    typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> Functor;
public:
    CellList() { InitialReserve(Functor(this), 25, sizeof(TESObjectCELL *)); }
    ~CellList() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    TESObjectCELL *operator[](unsigned i) const {
        return static_cast<TESObjectCELL **>(data)[i];
    }
    void Add(TESObjectCELL *cell) {
        unsigned index = AddUninitialized(Functor(this), capacity, sizeof(cell));
        new (static_cast<TESObjectCELL **>(data) + index) TESObjectCELL *(cell);
    }
};

struct BSTObjectArenaScrapAlloc { ScrapHeap *pScrapHeap; };
template<class T, class Allocator, unsigned N>
class BSTObjectArena : public Allocator {
    struct Page { T entries[N]; Page *next; };
    Page *pHead, **ppTail, *pCurr, *pAvail;
    T *pCurrAddPos, *pCurrHeadPos;
    void *Reserve();
public:
    unsigned Size;
    struct iterator {
        T *pos;
        Page *page;
        iterator(T *p, Page *b) : pos(p), page(b) {}
        iterator(const iterator &it) : pos(it.pos), page(it.page) {}
        T &operator*() const { return *pos; }
        bool operator!=(const iterator &it) const { return pos != it.pos; }
        iterator &operator++() {
            if (++pos >= page->entries + N) {
                page = page->next;
                if (page) pos = page->entries;
            }
            return *this;
        }
    };
    iterator begin() const {
        return pCurrHeadPos == pCurrAddPos ? end() : iterator(pHead ? pCurrHeadPos : 0, pHead);
    }
    iterator end() const {
        T *p = pCurrAddPos;
        if (pCurr && p >= pCurr->entries + N && pCurr->next)
            p = pCurr->next->entries;
        return iterator(p, 0);
    }
    template<class U> unsigned Add(const U &item) {
        new (Reserve()) T(item);
        return Size - 1;
    }
    unsigned Find(const T &item) const {
        unsigned index = 0;
        for (const T &entry : *this) {
            if (entry == item) return index;
            ++index;
        }
        return ~0u;
    }
};
typedef BSTObjectArena<MeshPtr, BSTObjectArenaScrapAlloc, 32> MeshArena;

static inline TESObjectCELL *GetCell(const CellPtr &cell) {
    return PathingCell_GetCell(static_cast<PathingCell *>(cell.pPtr));
}

// The external specialization retains the call signature of the local template.
template<class Container>
bool FindNavmeshesForLocation(BSPathingLocation &, float, Container &, bool);
template<>
// src: PC_PDB_2019 0x14076f4b0
bool FindNavmeshesForLocation<MeshArena>(BSPathingLocation &aLocation, float afRadius,
                                         MeshArena &arRetNavMeshes, bool abConnected) {
    const NiPoint3 &center = aLocation.Location;
    TESObjectCELL *cell = GetCell(BSPathingLocation_GetCell(&aLocation));
    bool found = cell != 0;
    if (found) {
        NiPoint3 searchAABBMin(center.x - afRadius, center.y - afRadius, -FLT_MAX);
        NiPoint3 searchAABBMax(center.x + afRadius, center.y + afRadius, FLT_MAX);
        if (!abConnected) {
            CellList cells;
            if (!cell->IsInterior()) {
                int icellx, icelly;
                TESObjectCELL_GetDataXandY(cell, icellx, icelly);
                for (int x = icellx - 1; x < icellx + 2; ++x) {
                    for (int y = icelly - 1; y < icelly + 2; ++y) {
                        NiPoint3 cellmin(float(int(unsigned(x) << 12)), float(int(unsigned(y) << 12)), -FLT_MAX);
                        NiPoint3 cellmax(cellmin.x + CELL_WIDTH_FLOAT, cellmin.y + CELL_WIDTH_FLOAT, FLT_MAX);
                        if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, cellmin, cellmax, searchAABBMin, searchAABBMax)) {
                            TESWorldSpace *world = TESObjectCELL_GetWorldSpace(cell);
                            unsigned key = (unsigned(short(x)) << 16) | static_cast<unsigned short>(y);
                            cells.Add(TESWorldSpace_GetCellFromKey(world, key));
                        }
                    }
                }
            } else {
                cells.Add(GetCell(BSPathingLocation_GetCell(&aLocation)));
            }
            found = cells.size != 0;
            if (found) {
                for (unsigned i = 0; i < cells.size; ++i) {
                    TESObjectCELL *current = cells[i];
                    if (current && TESObjectCELL_GetNavMeshArray(current)) {
                        for (unsigned j = 0; j < TESObjectCELL_GetNavMeshArray(current)->NavMeshes.size; ++j) {
                            if (!(*TESObjectCELL_GetNavMeshArray(current))[j]->deleted())
                                arRetNavMeshes.Add((*TESObjectCELL_GetNavMeshArray(current))[j]);
                        }
                    }
                }
            }
        } else {
            MeshPtr spmesh;
            found = BSPathingLocation_ResolveNavMeshInfo_void(&aLocation) && BSPathingLocation_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(&aLocation, spmesh) &&
                    BSNavmesh_QNavmeshInfo(spmesh.pPtr) && arRetNavMeshes.Add(spmesh) != ~0u;
        }
        found = found && arRetNavMeshes.Size != 0;
        if (found) {
            for (const MeshPtr &entry : arRetNavMeshes) {
                BSNavmesh *mesh = entry.pPtr;
                MeshPtr spmesh(mesh);
                unsigned count = BSNavmesh_QNavmeshInfo(mesh)->Count();
                for (unsigned short i = 0; i < count; ++i) {
                    BSNavmeshInfoMap *map = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
                    BSNavmeshInfo *info = map->GetNavMeshInfo(BSNavmesh_QNavmeshInfo(mesh)->GetAdjacentMesh(i));
                    if (!info) continue;
                    MeshPtr spotherMesh;
                    if (BSNavmeshInfo_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(info, spotherMesh) && arRetNavMeshes.Find(spotherMesh) == ~0u) {
                        TESObjectCELL *other = GetCell(BSNavmesh_QParentCell(spotherMesh.pPtr));
                        if (other && ((cell->IsInterior() && other == cell) ||
                            (!cell->IsInterior() && TESObjectCELL_GetWorldSpace(cell) == (other->IsInterior() ? 0 : other->pWorldSpace)))) {
                            NiPoint3 boundsMin, boundsMax;
                            if (BSNavmesh_GetBounds(spotherMesh.pPtr, boundsMin, boundsMax) &&
                                BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, boundsMin, boundsMax, searchAABBMin, searchAABBMax))
                                arRetNavMeshes.Add(spotherMesh);
                        }
                    }
                }
            }
        }
    }
    return found;
}
}   // namespace ns_FindNavmeshesForLocation_Pathfind_3
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
