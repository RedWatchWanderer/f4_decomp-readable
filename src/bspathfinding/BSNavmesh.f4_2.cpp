// Functions of bspathfinding/BSNavmesh in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <new>
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <atomic>
#include <intrin.h>

// @f4 0x1424ad210
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_DeleteExtraEdgeInfo {
#define BSTARRAY_SPECIAL_MEMBERS

// Sets the thread's memory context for as long as it lives.
class ScopedMemoryContext
{
public:
    explicit ScopedMemoryContext(uint32_t auiContext) : uiPreviousContext(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~ScopedMemoryContext() { etMemContextS_2 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    // Removes elements and fills the gap with the last ones.
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        const uint32_t uiTail = size - auiIndex - auiCount;
        const uint32_t uiMoveCount = uiTail < auiCount ? uiTail : auiCount;
        MoveItems(this->data, auiIndex, size - uiMoveCount, uiMoveCount, sizeof(T));
        size -= auiCount;
    }
};

// src: PC_PDB_2019 (BSNavmeshTriangle, 0x18 bytes: vertices, neighbouring triangles per edge, edge flags at 0x10)
struct BSNavmeshTriangle
{
    unsigned short usVertices[3];     // 0x00
    unsigned short usTriangles[3];    // 0x06 (on an edge with extra info: the index of that info)
    char cData0C[4];
    unsigned int uiEdgeFlags;         // 0x10 (bits 0-2: the edge has extra info)
    char cData14[4];

    bool HasEdgeExtraInfo(int aiEdge) const { return (uiEdgeFlags & (1 << aiEdge)) != 0; }
    void SetEdgeExtraInfo(int aiEdge) { uiEdgeFlags |= 1 << aiEdge; }
    void ClearEdgeExtraInfo(int aiEdge) { uiEdgeFlags &= ~(1 << aiEdge); }
};

// src: PC_PDB_2019 (BSNavmeshEdgeExtraInfo, 12 bytes)
struct BSNavmeshEdgeExtraInfo
{
    int iType;                    // 0x00
    unsigned int uiPortalFormID;  // 0x04
    unsigned short usTriangle;    // 0x08
};

struct BSNavmeshVertex;

// src: PC_PDB_2019 (BSNavmesh: Vertices 0x10, Triangles 0x28, ExtraEdgeInfo 0x40)
class BSNavmesh
{
public:
    void DeleteExtraEdgeInfo(unsigned short aiExtraInfo);

    char cData00[0x10];
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;                 // 0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;              // 0x28
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;     // 0x40
};

// Removes one extra edge info: the last one moves into its place, and the triangle edges are relinked.
// src: PC_PDB_2019 0x1424ad210
void BSNavmesh::DeleteExtraEdgeInfo(unsigned short aiExtraInfo)
{
    ScopedMemoryContext kContext(0x48);
    ExtraEdgeInfo.RemoveFast(aiExtraInfo, 1);
    const unsigned int uiCount = Triangles.size;
    for (unsigned int uiTriangle = 0; uiTriangle < uiCount; ++uiTriangle)
    {
        if (Triangles[uiTriangle].uiEdgeFlags & 7)
        {
            for (int iEdge = 0; iEdge < 3; ++iEdge)
            {
                if (Triangles[uiTriangle].HasEdgeExtraInfo(iEdge))
                {
                    const unsigned short usInfo = Triangles[uiTriangle].usTriangles[iEdge];
                    if (usInfo == aiExtraInfo)
                    {
                        BSNavmeshTriangle& rTriangle = Triangles[uiTriangle];
                        rTriangle.ClearEdgeExtraInfo(iEdge);
                        rTriangle.usTriangles[iEdge] = 0xffff;
                    }
                    else if (usInfo == ExtraEdgeInfo.size)
                    {
                        BSNavmeshTriangle& rTriangle = Triangles[uiTriangle];
                        rTriangle.SetEdgeExtraInfo(iEdge);
                        rTriangle.usTriangles[iEdge] = aiExtraInfo;
                    }
                }
            }
        }
    }
}
}   // namespace ns_BSNavmesh_DeleteExtraEdgeInfo
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424ad820
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_BreakTriangleOnEdge {
#define BSTARRAY_SPECIAL_MEMBERS

extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned category) : previous(etMemContextS_2) { etMemContextS_2 = category; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

template <class T> class MeshArray : public BSTArray<T, BSTArrayHeapAllocator> {
  public:
    T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
    T *GetAt(unsigned index) const { return index < size ? &(*this)[index] : 0; }
    unsigned Add(const T &arItem) {
        unsigned uiAllocSize = capacity;
        unsigned uiIndex =
            AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this), uiAllocSize, sizeof(T));
        if (uiIndex != 0xffffffff)
            new (static_cast<T *>(data) + uiIndex) T(arItem);
        return uiIndex;
    }
};

struct BSNavmeshTriangle {
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;

    unsigned short GetVertex(unsigned auiIndex) const { return Vertices[auiIndex]; }
    void SetVertices(const unsigned short *apVertices) {
        Vertices[0] = apVertices[0];
        Vertices[1] = apVertices[1];
        Vertices[2] = apVertices[2];
    }
    bool IsPortal(int aiEdge) const { return (TriangleFlags & (1 << aiEdge)) != 0; }
    void ClearEdge(int aiEdge) {
        TriangleFlags &= ~(1 << aiEdge);
        Triangles[aiEdge] = 0xffff;
    }
    void SetTriangle(unsigned auiEdge, unsigned short ausTriangle) {
        ClearEdge(auiEdge);
        Triangles[auiEdge] = ausTriangle;
    }
    void SetPortal(int aiEdge, unsigned short ausPortal) {
        TriangleFlags |= 1 << aiEdge;
        Triangles[aiEdge] = ausPortal;
    }
};
struct BSNavmeshVertex;

class BSNavmesh;
struct BSNavmeshTriangleEdgePortal {
    unsigned otherMeshID;
    unsigned short triangle;
    unsigned char edgeIndex;
};
struct BSNavmeshEdgeExtraInfo {
    unsigned type;
    BSNavmeshTriangleEdgePortal portal;
};
class BSNavmeshInfo {
  public:
    bool GetNavMesh(BSNavmesh *&aReturnNavMeshPtr) const;
};
struct BSNavmeshInfoMap {
    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo *GetNavMeshInfoFixID(unsigned id) = 0;
    virtual BSNavmeshInfo *GetNavmeshInfo(unsigned id) = 0;
};
extern BSNavmeshInfoMap *BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

struct BSNavmeshTriangleLocation {
    BSNavmesh *mesh;
    unsigned short triangle;
};
struct BSNavmeshEdgeLocation {
    BSNavmeshTriangleLocation location;
    int index;
};

class BSNavmesh : public BSIntrusiveRefCounted {
  public:
    virtual ~BSNavmesh();
    MeshArray<BSNavmeshVertex> Vertices;
    MeshArray<BSNavmeshTriangle> Triangles;

    MeshArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;

    void ResolvePortal(unsigned short aOriginalTriIndex, int aOriginalEdgeIndex,
                       unsigned short &arOUTRemappedTriIndex, int &arOUTRemappedEdgeIndex) const;
    const BSNavmeshEdgeExtraInfo *GetEdgeExtraInfo(unsigned short index, int edge) const {
        if (static_cast<unsigned>(edge) > 2 || !Triangles[index].IsPortal(edge))
            return 0;
        return ExtraEdgeInfo.GetAt(Triangles[index].Triangles[edge]);
    }
    void CloneTriangleSettings(unsigned short aSourceTriIndex, unsigned short aDestTriIndex);
    void SetPortalSwap(unsigned short aOriginalTriIndex, int aOriginalEdgeIndex, unsigned short aNewTriIndex,
                       int aNewEdgeIndex);
    unsigned AddTriangle(const BSNavmeshTriangle &arTriangle) {
        MemoryContext context(0x48);
        return Triangles.Add(arTriangle);
    }
    void SetAdjacentTriangle(const BSNavmeshEdgeLocation &arEdge, unsigned short ausTriangle) {
        if (arEdge.location.triangle != 0xffff && arEdge.index != -1)
            Triangles[arEdge.location.triangle].SetTriangle(arEdge.index, ausTriangle);
    }
    BSNavmeshTriangle &GetTriangle(unsigned short index) { return Triangles[index]; }
    int BreakTriangleOnEdge(unsigned short ausTriIndex, int aiSplitEdgeIndex, unsigned short ausCutVertIndex);
};

// GetMatchingEdge receives the mesh first and writes all three results by reference.
// @f4-second-body 0x1424af190
bool BSNavmesh_GetMatchingEdge_u_short_int_BSNavmesh_u_short_int(BSNavmesh *self, unsigned short ausTriangleIndex, int aiEdgeIndex,
                   BSNavmesh *&arpReturnNavMesh, unsigned short &arOtherTriangleIndex, int &arOtherEdgeIndex) {
    bool found = false;
    const BSNavmeshTriangle *triangle =
        ausTriangleIndex < self->Triangles.size ? &self->Triangles[ausTriangleIndex] : 0;
    if (triangle && triangle->Triangles[aiEdgeIndex] != 0xffff) {
        if (triangle->IsPortal(aiEdgeIndex)) {
            const BSNavmeshEdgeExtraInfo *info = self->GetEdgeExtraInfo(ausTriangleIndex, aiEdgeIndex);
            if (info && info->portal.otherMeshID) {
                BSNavmeshInfo *other = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavmeshInfo(info->portal.otherMeshID);
                BSNavmesh *potherMesh;
                if (other && other->GetNavMesh(potherMesh)) {
                    unsigned short otherTriangleIndex = 0xffff;
                    int otherEdgeIndex = -1;
                    potherMesh->ResolvePortal(info->portal.triangle, info->portal.edgeIndex, otherTriangleIndex,
                                              otherEdgeIndex);
                    if (otherTriangleIndex != 0xffff) {
                        if (otherTriangleIndex < potherMesh->Triangles.size &&
                            static_cast<unsigned>(otherEdgeIndex) <= 2) {
                            arpReturnNavMesh = potherMesh;
                            arOtherTriangleIndex = otherTriangleIndex;
                            arOtherEdgeIndex = otherEdgeIndex;
                            found = true;
                        }
                    } else {
                        arpReturnNavMesh = self;
                        arOtherTriangleIndex = otherTriangleIndex;
                    }
                }
            }
        } else {
            arpReturnNavMesh = self;
            arOtherTriangleIndex = triangle->Triangles[static_cast<unsigned>(aiEdgeIndex)];
            if (arOtherTriangleIndex < self->Triangles.size) {
                const BSNavmeshTriangle &other = self->Triangles[arOtherTriangleIndex];
                for (int edge = 0; edge < 3 && !found; ++edge) {
                    if (!other.IsPortal(edge) && other.Triangles[edge] == ausTriangleIndex) {
                        arOtherEdgeIndex = edge;
                        found = true;
                    }
                }
            }
        }
    }
    return found;
}

// src: PC_PDB_2019 0x1424ad820
int BSNavmesh::BreakTriangleOnEdge(unsigned short ausTriIndex, int aiSplitEdgeIndex,
                                   unsigned short ausCutVertIndex) {
    BSNavmeshTriangle &rOldTri = GetTriangle(ausTriIndex);
    unsigned short usVert0 = rOldTri.GetVertex(aiSplitEdgeIndex);
    unsigned short usVert1 = rOldTri.GetVertex((aiSplitEdgeIndex + 1) % 3);
    unsigned short usVert2 = rOldTri.GetVertex((aiSplitEdgeIndex + 2) % 3);

    BSNavmeshEdgeLocation adjTriEdges[3] = {{{this, 0xffff}, -1}, {{this, 0xffff}, -1}, {{this, 0xffff}, -1}};
    for (int i = 0; i < 3; ++i) {
        if (!rOldTri.IsPortal(i))
            BSNavmesh_GetMatchingEdge_u_short_int_BSNavmesh_u_short_int(this, ausTriIndex, i, adjTriEdges[i].location.mesh, adjTriEdges[i].location.triangle,
                          adjTriEdges[i].index);
    }

    const unsigned uiEdge1 = (aiSplitEdgeIndex + 1) % 3;
    const unsigned uiEdge2 = (aiSplitEdgeIndex + 2) % 3;
    unsigned short usNewTri = static_cast<unsigned short>(Triangles.size);

    unsigned short ustri0Verts[3] = {0xffff, 0xffff, 0xffff};
    ustri0Verts[aiSplitEdgeIndex] = usVert0;
    ustri0Verts[uiEdge1] = ausCutVertIndex;
    ustri0Verts[uiEdge2] = usVert2;
    BSNavmeshTriangle tri0;
    tri0.SetVertices(ustri0Verts);
    tri0.SetTriangle(aiSplitEdgeIndex, 0xffff);
    tri0.SetTriangle(uiEdge1, static_cast<unsigned short>(usNewTri + 1));
    tri0.SetTriangle(uiEdge2, adjTriEdges[uiEdge2].location.triangle);

    unsigned short ustri1Verts[3];
    ustri1Verts[aiSplitEdgeIndex] = ausCutVertIndex;
    ustri1Verts[uiEdge1] = usVert1;
    ustri1Verts[uiEdge2] = usVert2;
    BSNavmeshTriangle tri1;
    tri1.SetVertices(ustri1Verts);
    tri1.SetTriangle(aiSplitEdgeIndex, 0xffff);
    tri1.SetTriangle(uiEdge1, adjTriEdges[uiEdge1].location.triangle);
    tri1.SetTriangle(uiEdge2, usNewTri);

    rOldTri.TriangleFlags |= 0x20;

    unsigned short uiTri0 = static_cast<unsigned short>(AddTriangle(tri0));
    unsigned short uiTri1 = static_cast<unsigned short>(AddTriangle(tri1));
    CloneTriangleSettings(ausTriIndex, uiTri0);
    CloneTriangleSettings(ausTriIndex, uiTri1);

    // Appending can move the triangle array. Reacquire all three references.
    BSNavmeshTriangle &rTri = GetTriangle(ausTriIndex);
    BSNavmeshTriangle &rTri0 = Triangles[uiTri0];
    BSNavmeshTriangle &rTri1 = Triangles[uiTri1];

    if (!rTri.IsPortal(aiSplitEdgeIndex))
        SetAdjacentTriangle(adjTriEdges[aiSplitEdgeIndex], 0xffff);
    else
        SetPortalSwap(ausTriIndex, aiSplitEdgeIndex, 0xffff, 0);

    if (!rTri.IsPortal(uiEdge1)) {
        SetAdjacentTriangle(adjTriEdges[uiEdge1], uiTri1);
    } else {
        SetPortalSwap(ausTriIndex, uiEdge1, uiTri1, uiEdge1);
        rTri1.SetPortal(uiEdge1, rTri.Triangles[static_cast<int>(uiEdge1)]);
    }

    if (!rTri.IsPortal(uiEdge2)) {
        SetAdjacentTriangle(adjTriEdges[uiEdge2], uiTri0);
    } else {
        SetPortalSwap(ausTriIndex, uiEdge2, uiTri0, uiEdge2);
        rTri0.SetPortal(uiEdge2, rTri.Triangles[static_cast<int>(uiEdge2)]);
    }
    return 2;
}
}   // namespace ns_BSNavmesh_BreakTriangleOnEdge
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424af9c0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_Read {
#define BSTARRAY_SPECIAL_MEMBERS

class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual void ReadFloat(float&) = 0;
    virtual void ReadDouble(double&) = 0;
    virtual void ReadSigned(int&) = 0;
    virtual void Read(unsigned&) = 0;
    virtual void ReadShort(short&) = 0;
    virtual void ReadUShort(unsigned short&) = 0;
};
struct BSNavmeshTriangleDoorPortal { class BSPathingDoor* door; unsigned short owningTriangleIndex; };
struct BSNavmeshTriangle {
    unsigned short Vertices[3], Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;
};
template<class T> struct MeshArray : BSTArray<T, BSTArrayHeapAllocator> {
    T& operator[](unsigned i) { return static_cast<T*>(data)[i]; }
    void SetSize(unsigned n) {
        if (!n || n == size || n <= capacity ||
            (!capacity ? Allocate(n, sizeof(T)) : Reallocate(n, size, 0, 0, sizeof(T)))) size = n;
    }
    ~MeshArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};
struct BSNavmeshGrid {
    unsigned iGridSize;
    float fColumnSectionLen, fRowSectionLen;
    NiPoint3 GridBoundsMin, GridBoundsMax;
    MeshArray<unsigned short>* GridData;
};
extern bool BSTPathingFactoryManager_Read_BSPathingLocation(class BSPathingStreamRead & arStream, void * aspRetObject);
extern bool BSPathingStream_Trait_Read_BSNavmesh_4(class BSPathingStreamRead & arStream, void * arRetVal);
extern bool BSPathingStream_Trait_Read_BSNavmesh_2(class BSPathingStreamRead & arStream, void * arRetVal);
extern bool BSPathingStream_Trait_Read_BSNavmesh(class BSPathingStreamRead & arStream, void * arRetVal);
extern bool BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetSize(void *self, unsigned int aiNewSize);
extern void BSNavmeshTriangleDoorPortal_Read(BSNavmeshTriangleDoorPortal *self, class BSPathingStreamRead & arStream);
extern bool BSPathingStreamRead_Read_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator(BSPathingStreamRead *self, void * arRetVal);
extern bool BSPathingStream_Trait_Read_BSNavmesh_7(class BSPathingStreamRead & arStream, void * arRetVal);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int & aiCRC, unsigned int auiData, unsigned int aInitialValue);
extern bool BSTScatterTableKernel_SetAt_NavMesh(void *self, void * apTable, unsigned int auiHashValue, unsigned short const & aKey, unsigned short const & aValue, void * arPreviousValueHandler);
extern void BSTScatterTableBase_Rehash_NavMesh(void *self);
extern bool BSPathingStream_Trait_Read_BSNavmesh_5(class BSPathingStreamRead & arStream, void * arRetVal);
extern void BSNavmeshGrid_Read(BSNavmeshGrid *self, class BSPathingStreamRead & arStream);

extern char BSTScatterTableKernel_deadbeef_385;
extern void BSTScatterTableBase_dtor_BSNavmesh(void*);
struct CoverEntry { unsigned short key, value; CoverEntry* next; };
struct CoverIterator {
    CoverEntry *entry, *end;
    bool Empty() const { return entry < end && !entry->next; }
    CoverIterator() : entry(0), end(0) {}
    CoverIterator(CoverEntry* first, unsigned size) : entry(0), end(0) {
        if (first) {
            entry = first;
            end = first + size;
            while (Empty()) ++entry;
        }
    }
    void Advance() { do { ++entry; } while (entry < end && !entry->next); }
};
struct CoverTable {
    unsigned reserved, capacity, freeCount, freeIndex;
    void *sentinel, *allocator;
    CoverEntry *entries;
    CoverTable() : capacity(0), freeCount(0), freeIndex(0), sentinel(&BSTScatterTableKernel_deadbeef_385), entries(0) {}
    ~CoverTable() { BSTScatterTableBase_dtor_BSNavmesh(this); }
    CoverIterator begin() const { return CoverIterator(entries,capacity); }
    CoverIterator end() const {
        CoverIterator pos;
        if (entries) pos.entry = pos.end = entries + capacity;
        return pos;
    }
    void SetAt(const unsigned short& key, const unsigned short& value) {
        unsigned crc;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, key, 0);
        const unsigned hash = crc;
        struct NoOpPreviousValueFunctor {} handler;
        if (!BSTScatterTableKernel_SetAt_NavMesh(this, entries, hash, key, value, &handler)) {
            do {
                BSTScatterTableBase_Rehash_NavMesh(this);
            } while (!BSTScatterTableKernel_SetAt_NavMesh(this, entries, hash, key, value, &handler));
        }
    }
};
struct CoverHashMap {
    void* policy;
    CoverTable table;
};
extern __declspec(thread) unsigned etMemContextS_2;
struct ScopedMemoryContext {
    unsigned previous;
    ScopedMemoryContext(unsigned id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
    ~ScopedMemoryContext() { etMemContextS_2 = previous; }
};
static inline void ReadPortals(BSPathingStreamRead& aStream, MeshArray<BSNavmeshTriangleDoorPortal>& DoorPortals) {
    unsigned portalCount;
    aStream.Read(portalCount);
    BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetSize(&DoorPortals, portalCount);
    for (unsigned i = 0; i < portalCount; ++i) BSNavmeshTriangleDoorPortal_Read(&DoorPortals[i], aStream);
}
struct BSNavmeshVertex;
class BSNavmesh {
    virtual ~BSNavmesh();
    unsigned refCount;
    BSTArray<struct BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<struct BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
    MeshArray<BSNavmeshTriangleDoorPortal> DoorPortals;
    BSTArray<struct BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator> ClosedDoors;
    BSTArray<class BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverArray;
    CoverHashMap CoverMap;
    BSNavmeshGrid MeshGrid;
    BSTArray<class BSNavmeshObstacleUndoData*, BSTArrayHeapAllocator> Obstacles;
    void* pTriangleToObstacleMap;
    BSTArray<unsigned short, BSTArrayHeapAllocator> ObstaclePOVs;
    char Precuts[48], ActivePrecutsA[48], PortalSwapsA[48];
    BSTArray<struct DisabledLink, BSTArrayHeapAllocator> DisabledLinksA;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spParentCell;
    class BSNavmeshInfo* pNavmeshInfo;
    BSTArray<struct BSNavmeshWaypoint, BSTArrayHeapAllocator> WaypointsA;
public:
    void Read(BSPathingStreamRead&);
};
// src: PC_PDB_2019 0x1424af9c0
void BSNavmesh::Read(BSPathingStreamRead& aStream) {
    ScopedMemoryContext context(0x48);
    unsigned ifileVersion = 0;
    aStream.Read(ifileVersion);
    BSTPathingFactoryManager_Read_BSPathingLocation(aStream, &spParentCell);
    BSPathingStream_Trait_Read_BSNavmesh_4(aStream, &Vertices);
    BSPathingStream_Trait_Read_BSNavmesh_2(aStream, &Triangles);
    BSPathingStream_Trait_Read_BSNavmesh(aStream, &ExtraEdgeInfo);
    ReadPortals(aStream, DoorPortals);
    if (ifileVersion >= 13) {
        BSPathingStreamRead_Read_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator(&aStream, &CoverArray);
        if (ifileVersion >= 15) {
            BSPathingStream_Trait_Read_BSNavmesh_7(aStream, &CoverMap);
        } else {
            CoverHashMap* destination = &CoverMap;
            CoverHashMap tempCoverMap;
            BSPathingStream_Trait_Read_BSNavmesh_7(aStream, &tempCoverMap);
            CoverTable& table = tempCoverMap.table;
            CoverIterator it = table.begin(), finish = table.end();
            while (it.entry != finish.entry) {
                unsigned short value = it.entry->value;
                // Older files reserve one low bit in the key. Leave room for a second.
                const unsigned short oldKey = it.entry->key;
                destination->table.SetAt(
                    static_cast<unsigned short>(((oldKey & 0xfffe) << 1) | (oldKey & 1)), value);
                it.Advance();
            }
        }
        if (ifileVersion >= 14) BSPathingStream_Trait_Read_BSNavmesh_5(aStream, &WaypointsA);
    } else {
        MeshArray<unsigned short> tempArray;
        unsigned count;
        aStream.Read(count);
        tempArray.SetSize(count);
        for (unsigned i = 0; i < count; ++i) aStream.ReadUShort(tempArray[i]);
        for (unsigned i = 0; i < Triangles.size; ++i)
            static_cast<BSNavmeshTriangle*>(Triangles.data)[i].TriangleFlags &= 0xb000ffff;
    }
    BSNavmeshGrid_Read(&MeshGrid, aStream);
}
}   // namespace ns_BSNavmesh_Read
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424afdf0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_FindPortalTriangles {
#define BSTARRAY_SPECIAL_MEMBERS

struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;

  bool HasPortals() const { return (TriangleFlags & 7) != 0; }
};

struct BSNavmeshTriangleEdgePortal {
  unsigned OtherMeshID;
  unsigned short sTriangle;
  unsigned char EdgeIndex;
};

struct BSNavmeshEdgeExtraInfo {
  int eType;
  BSNavmeshTriangleEdgePortal Portal;
};

class BSNavmeshInfo {
public:
  unsigned NavMeshID;
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  void Clear() {
    if (data) {
      if (!__has_trivial_destructor(T)) {
        T *items = static_cast<T *>(data);
        for (unsigned i = 0; i < size; ++i)
          items[i].~T();
      }
      size = 0;
    }
    size = 0;
  }

  void Reserve(unsigned amount) {
    SetAllocSize(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                 capacity, amount, sizeof(T));
  }

  void Add(const T &item) {
    unsigned pos = AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this),
                                    capacity, sizeof(T));
    if (pos != ~0u)
      new (static_cast<T *>(QBuffer()) + pos) T(item);
  }
};

struct BSNavmeshVertex;
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  struct EdgeLocation {
    const BSNavmeshTriangle *triangle;
    int edge;
    unsigned mask;
  };

  virtual ~BSNavmesh();
  BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
  BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
  BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;

  bool FindPortalTriangles(const BSNavmeshInfo *apNavMeshInfo,
                           BSScrapArray<int> &arOUTPortalTriangleIndicesA);
};

// src: PC_PDB_2019 0x1424afdf0
bool BSNavmesh::FindPortalTriangles(const BSNavmeshInfo *apNavMeshInfo,
                                    BSScrapArray<int> &arOUTPortalTriangleIndicesA) {
  arOUTPortalTriangleIndicesA.Clear();
  arOUTPortalTriangleIndicesA.Reserve(100);
  const unsigned short count = static_cast<unsigned short>(Triangles.size);

  for (unsigned short i = 0; i < count; ++i) {
    const BSNavmeshTriangle &tri = static_cast<const BSNavmeshTriangle *>(Triangles.data)[i];
    const unsigned &flags = tri.TriangleFlags;
    if ((static_cast<unsigned char>(flags >> 5) & 1) || !tri.HasPortals())
      continue;

    const unsigned edgeFlags = flags;
    for (int edge = 0; edge < 3; ++edge) {
      EdgeLocation location = { &tri, edge, 1u << edge };
      if (edgeFlags & location.mask) {
        const int index = i;
        const BSNavmeshEdgeExtraInfo *info =
            static_cast<const BSNavmeshEdgeExtraInfo *>(ExtraEdgeInfo.data);
        if (info[location.triangle->Triangles[location.edge]].eType != -1 &&
            info[tri.Triangles[edge]].Portal.OtherMeshID == apNavMeshInfo->NavMeshID) {
          arOUTPortalTriangleIndicesA.Add(index);
          break;
        }
      }
    }
  }

  return arOUTPortalTriangleIndicesA.size > 0;
}
}   // namespace ns_BSNavmesh_FindPortalTriangles
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424b4240
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_SetEmptyEdgeExtraInfo {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424b4240

template <class T, class TAllocator>
class BSTArray : public TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }

    unsigned int QSize() const { return size; }

    unsigned int AddUninitialized()
    {
        BSTArrayAllocatorFunctor<TAllocator> kFunctor(this);
        return BSTArrayBase::AddUninitialized(kFunctor, this->capacity, sizeof(T));
    }
};

struct BSNavmeshVertex
{
    float x, y, z;
};

struct BSNavmeshTriangle
{
    bool EdgeHasExtraInfo(int aiEdgeIndex) const { return (TriangleFlags & (1 << aiEdgeIndex)) != 0; }
    unsigned short GetEdgeExtraInfo(int aiEdgeIndex) const { return Triangles[aiEdgeIndex]; }
    void SetEdgeExtraInfo(int aiEdgeIndex, unsigned short ausExtraInfoIndex)
    {
        TriangleFlags |= 1 << aiEdgeIndex;
        Triangles[aiEdgeIndex] = ausExtraInfoIndex;
    }

    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

enum MEM_CONTEXT
{
    MC_NM_DATA = 0x48
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aMemContext) : iOldMemContext(etMemContextS_2) { etMemContextS_2 = aMemContext; }
    ~AutoMemContext() { etMemContextS_2 = iOldMemContext; }

    uint32_t iOldMemContext;
};

struct BSNavmeshTriangleEdgePortal
{
    void SetInvalid()
    {
        OtherMeshID = 0;
        sTriangle = 0xffff;
        EdgeIndex = 3;
    }

    unsigned int OtherMeshID;
    unsigned short sTriangle;
    unsigned char EdgeIndex;
};

enum EDGE_EXTRA_INFO_TYPE
{
    EIT_INVALID = -1,
    EIT_PORTAL = 0,
    EIT_LEDGE_UP = 1,
    EIT_LEDGE_DOWN = 2,
    EIT_ENABLE_DISABLE_PORTAL = 3
};

struct BSNavmeshEdgeExtraInfo
{
    BSNavmeshEdgeExtraInfo()
    {
        eType = EIT_INVALID;
        Portal.SetInvalid();
    }

    EDGE_EXTRA_INFO_TYPE eType;
    BSNavmeshTriangleEdgePortal Portal;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    BSNavmeshEdgeExtraInfo* GetEdgeExtraInfo(unsigned short aTriangle, int aEdgeIndex)
    {
        BSNavmeshEdgeExtraInfo* pExtraInfo = 0;
        if (aEdgeIndex >= 0 && aEdgeIndex < 3 && Triangles[aTriangle].EdgeHasExtraInfo(aEdgeIndex))
        {
            const unsigned int uiIndex = Triangles[aTriangle].GetEdgeExtraInfo(aEdgeIndex);
            if (uiIndex < ExtraEdgeInfo.QSize())
                pExtraInfo = &ExtraEdgeInfo[uiIndex];
        }
        return pExtraInfo;
    }

    // Q14: the add is its own inlined step that ends in a release barrier (no code of its own); the barrier is what
    // keeps the allocator functor's destructor after BSTArrayBase::AddUninitialized, as in the game's code.
    __forceinline unsigned int AddEmptyEdgeExtraInfo()
    {
        AutoMemContext memContext(MC_NM_DATA);
        const unsigned int uiIndex = ExtraEdgeInfo.AddUninitialized();
        if (uiIndex != 0xffffffff)
            new (&ExtraEdgeInfo[uiIndex]) BSNavmeshEdgeExtraInfo();
        std::atomic_thread_fence(std::memory_order_release);
        return uiIndex;
    }

    BSNavmeshEdgeExtraInfo* SetEmptyEdgeExtraInfo(unsigned short aTriangle, int aEdgeIndex);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
};

// src: PC_PDB_2019 0x1424b4240
BSNavmeshEdgeExtraInfo* BSNavmesh::SetEmptyEdgeExtraInfo(unsigned short aTriangle, int aEdgeIndex)
{
    AutoMemContext memContext(MC_NM_DATA);

    BSNavmeshEdgeExtraInfo* pExtraInfo = GetEdgeExtraInfo(aTriangle, aEdgeIndex);
    if (!pExtraInfo)
    {
        const unsigned int uiNewIndex = AddEmptyEdgeExtraInfo();
        Triangles[aTriangle].SetEdgeExtraInfo(aEdgeIndex, static_cast<unsigned short>(uiNewIndex));
        pExtraInfo = GetEdgeExtraInfo(aTriangle, aEdgeIndex);
    }

    pExtraInfo->Portal.SetInvalid();
    return pExtraInfo;
}
}   // namespace ns_BSNavmesh_SetEmptyEdgeExtraInfo
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424b6be0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_GetClosedDoorInfoForTriangle {
#define BSTARRAY_SPECIAL_MEMBERS


struct BSIntrusiveRefCounted {
    long refCount;
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Attach(T* pointer) {
        if (pointer) {
            _InterlockedIncrement(&pointer->refCount);
        }
    }

    template <class T>
    static void Detach(T* pointer) {
        if (pointer && _InterlockedDecrement(&pointer->refCount) == 0) {
            delete pointer;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pointer(other.pointer) { RefCount::Attach(other.pointer); }
    ~BSTSmartPointer() { RefCount::Detach(pointer); }

    bool operator==(const BSTSmartPointer& other) const { return pointer == other.pointer; }

private:
    T* pointer;
};


static const uint32_t kInvalidArrayIndex = UINT32_MAX;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(Allocator::data)[index]; }

    void Clear() {
        if (Allocator::data) {
            if (size) {
                T* items = static_cast<T*>(Allocator::data);
                size_t remaining = size;
                do {
                    items->~T();
                    ++items;
                } while (--remaining);
            }
            size = 0;
        }
    }

    void ReserveAdditional(uint32_t additional) {

        if (size + additional > Allocator::capacity) {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            BSTArrayBase::SetAllocSize(functor, Allocator::capacity, size + additional, sizeof(T));
        }

    }

    uint32_t Add(const T& value) {
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            index = BSTArrayBase::AddUninitialized(functor, Allocator::capacity, sizeof(T));
        }
        if (index != kInvalidArrayIndex) {

            void* slot = &(*this)[index];
            if (slot) {
                ::new (slot) T(value);
            }

        }
        return index;
    }
};

template <class T, class Allocator>
uint32_t Find(const BSTArray<T, Allocator>& array, const T& value) {
    uint32_t found = kInvalidArrayIndex;
    const uint32_t count = array.GetSize();
    for (uint32_t index = 0; index < count; ++index) {
        if (found != kInvalidArrayIndex) {
            break;
        }
        if (array[index] == value) {
            found = index;
        }
    }
    return found;
}

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct BSNavmeshClosedDoorInfo {
    BSTSmartPointer<BSPathingDoor> door;
    uint16_t triangleIndex;
};

struct BSNavmeshVertex;
struct BSNavmeshTriangle;
struct BSNavmeshEdgeExtraInfo;
struct BSNavmeshTriangleDoorPortal;

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();

    bool GetClosedDoorInfoForTriangle(uint16_t aiTriangle, BSScrapArray<BSTSmartPointer<BSPathingDoor>>& arOutClosedDoors);

private:
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal> DoorPortals;
    BSTArray<BSNavmeshClosedDoorInfo> ClosedDoors;
};

// src: PC_PDB_2019 0x1424b6be0
bool BSNavmesh::GetClosedDoorInfoForTriangle(uint16_t aiTriangle, BSScrapArray<BSTSmartPointer<BSPathingDoor>>& arOutClosedDoors) {
    bool found = false;
    for (uint32_t index = 0; index < ClosedDoors.GetSize(); ++index) {

        if (ClosedDoors[index].triangleIndex == aiTriangle) {

            if (!found) {
                arOutClosedDoors.Clear();
                arOutClosedDoors.ReserveAdditional(ClosedDoors.GetSize());
                found = true;
            }

            const BSTSmartPointer<BSPathingDoor>& door = ClosedDoors[index].door;
            if (Find(arOutClosedDoors, door) == kInvalidArrayIndex) {
                arOutClosedDoors.Add(door);
            }

        }
    }
    return found;
}
}   // namespace ns_BSNavmesh_GetClosedDoorInfoForTriangle
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
