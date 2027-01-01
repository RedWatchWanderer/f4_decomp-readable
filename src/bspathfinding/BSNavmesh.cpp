// Functions of bspathfinding/BSNavmesh in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include <windows.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include <string.h>
#include <stdint.h>
#include <DirectXMath.h>
#include <float.h>
#include <stdlib.h>
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include <stddef.h>
#include <cstdint>
#include "BSSpinLock.h"
#include <atomic>
#include <utility>
#include <xlocale>
#include "shared/AngleSinCos.h"
#include "shared/ArrayCount.h"
#include "shared/BSNavmeshEdgeExtraInfo.h"
#include "shared/BSNavmeshTriangleEdgePortal.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/Counts.h"
#include "shared/RefBase.h"
#include "shared/SearchValue.h"
#include "shared/SlotBlock.h"
#include "shared/Visitor.h"
#include "NiPointer.h"
#include "shared/ScatterTable.h"
#include "types/ScrapHeap.h"
#include "types/BSPathingDoor.h"
#include "types/BSNavmeshTriangle.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSNavmeshInfo.h"
#include "types/BSNavmeshCoverEdge.h"
#include "types/BSNavmeshTriangleDoorPortal.h"
#include "types/BSNavmeshClosedDoorInfo.h"
#include "types/BSNavmeshEdgeVertices.h"
#include "types/BSNavmeshTriHandle.h"
#include "types/BSNavmeshEdgeHandle.h"
#include "types/BSNavmesh.h"
#include "types/BSNavmeshWaypoint.h"
#include "shared/Part.h"
#include "types/Sphere.h"
#include "types/BSNavmeshObstacleUndoData.h"
#include "enums/BSContainer.h"
#include "enums/EDGE_EXTRA_INFO_TYPE.h"
#include "shared/BSPathingStreamRead.h"
#include "types/BSPathingStreamWrite.h"
#include "types/BSNavmeshGrid.h"
#include "types/BSNavmeshObstacleCutter.h"
#include "layout/BSTArray_BSNavmeshEdgeExtraInfo.h"
#include "layout/BSTArray_BSNavmeshTriangle.h"
#include "layout/BSTBTreePolicy_unsigned_short.h"
#include "layout/BSTScatterTableBase_unsigned_short_unsigned_short.h"
#include "layout/BSTScatterTableKernel_unsigned_short_unsigned_int.h"

// @f4 0x1424ac700  bspathfinding/BSNavmesh.cpp:4064
namespace ns_BSNavmeshWaypoint_Write {
struct BSNavmeshWaypoint {
    float Position_x;
    float Position_y;
    float Position_z;
    uint16_t usTriangleIndex;
    uint32_t uiFlags;
};

extern "C" void BSNavmeshWaypoint_Write(const BSNavmeshWaypoint* self, void* arStream)
{
    void** vtbl = *reinterpret_cast<void***>(arStream);
    typedef void (*SetFloatFn)(void*, float);
    typedef void (*SetWordFn)(void*, uint16_t);
    typedef void (*SetDwordFn)(void*, uint32_t);
    reinterpret_cast<SetFloatFn>(vtbl[1])(arStream, self->Position_x);
    vtbl = *reinterpret_cast<void***>(arStream);
    reinterpret_cast<SetFloatFn>(vtbl[1])(arStream, self->Position_y);
    vtbl = *reinterpret_cast<void***>(arStream);
    reinterpret_cast<SetFloatFn>(vtbl[1])(arStream, self->Position_z);
    vtbl = *reinterpret_cast<void***>(arStream);
    reinterpret_cast<SetWordFn>(vtbl[6])(arStream, self->usTriangleIndex);
    vtbl = *reinterpret_cast<void***>(arStream);
    reinterpret_cast<SetDwordFn>(vtbl[4])(arStream, self->uiFlags);
}
}   // namespace ns_BSNavmeshWaypoint_Write

// @f4 0x1424ac770  bspathfinding/BSNavmesh.cpp:4073
namespace ns_BSNavmeshWaypoint_Read {
struct BSNavmeshWaypoint {
    uint32_t Position_x;
    uint32_t Position_y;
    uint32_t Position_z;
    uint32_t unk0c;
    uint32_t uiFlags;
};

extern "C" void BSNavmeshWaypoint_Read(BSNavmeshWaypoint* self, void* arStream)
{
    void** vtbl = *reinterpret_cast<void***>(arStream);
    typedef void (*Fn8)(void*, void*);
    typedef void (*Fn30)(void*, void*);
    typedef void (*Fn20)(void*, void*);
    reinterpret_cast<Fn8>(vtbl[1])(arStream, &self->Position_x);
    vtbl = *reinterpret_cast<void***>(arStream);
    reinterpret_cast<Fn8>(vtbl[1])(arStream, &self->Position_y);
    vtbl = *reinterpret_cast<void***>(arStream);
    reinterpret_cast<Fn8>(vtbl[1])(arStream, &self->Position_z);
    vtbl = *reinterpret_cast<void***>(arStream);
    reinterpret_cast<Fn30>(vtbl[6])(arStream, &self->unk0c);
    vtbl = *reinterpret_cast<void***>(arStream);
    reinterpret_cast<Fn20>(vtbl[4])(arStream, &self->uiFlags);
}
}   // namespace ns_BSNavmeshWaypoint_Read

// @f4 0x1424ac7e0  bspathfinding/BSNavmesh.cpp:89
namespace ns_BSNavmesh_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
void BSTArrayBase_ctor(BSTArrayBase *);
struct NavArray {
  BSTArrayHeapAllocator allocator;
  BSTArrayBase count;
  NavArray() {
    BSTArrayHeapAllocator_ctor(&allocator);
    BSTArrayBase_ctor(&count);
  }
};
extern char BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableHeapAllocator, BSTScatterTableKernel_deadbeef_BSTArray_ushort, BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy, BSTScatterTableKernel_deadbeef,
    BSTScatterTableKernel_deadbeef_ushort_BSNavmeshObstacleData;
struct NavTable {
  __int64 allocator;
  unsigned bucketPolicy, capacity, freeCount, lastFree;
  const void *sentinel;
  void *allocationPolicy, *entries;
  NavTable(const void *end)
      : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
};
struct BSNavmeshGrid;
void BSNavmeshGrid_ctor(BSNavmeshGrid *);
struct BSNavmeshGrid {
  BSNavmeshGrid() { BSNavmeshGrid_ctor(this); }
  unsigned iGridSize;
  float fColumnSectionLen, fRowSectionLen, GridBoundsMin[3], GridBoundsMax[3];
  void *GridData;
};

extern __declspec(thread) unsigned etMemContextS;
struct MemoryScope {
  unsigned previous;
  MemoryScope(unsigned n) : previous(etMemContextS) { etMemContextS = n; }
  void restore() { etMemContextS = previous; }
};
extern unsigned MemoryManager_Instance_uiinitFence;
struct NavMemoryManager {
  void MemoryManager_UpdateInitState(unsigned *);
  void *MemoryManager_Allocate(size_t, unsigned, bool);
};
extern NavMemoryManager MemoryManager_Instance_cbuffer;
// src: RTTI and public BSNavmesh layout
struct BSIntrusiveRefCounted {
  unsigned refCount;
  BSIntrusiveRefCounted() : refCount(0) {}
};
struct CellPointer {
  void *ptr;
  CellPointer() : ptr(0) {}
};
class BSNavmesh : public BSIntrusiveRefCounted {
public:
  virtual ~BSNavmesh();
  virtual unsigned QNavmeshID() const = 0;
  NavArray Vertices, Triangles, ExtraEdgeInfo, DoorPortals, ClosedDoors,
      CoverArray;
  NavTable CoverMap;
  BSNavmeshGrid MeshGrid;
  NavArray Obstacles;
  NavTable *pTriangleToObstacleMap;
  NavArray ObstaclePOVs;
  NavTable Precuts, ActivePrecutsA, PortalSwapsA;
  NavArray DisabledLinksA;
  CellPointer spParentCell;
  BSNavmeshInfo* pNavmeshInfo;
  NavArray WaypointsA;
  BSNavmesh();
};
BSNavmesh::BSNavmesh()
    : CoverMap(&BSTScatterTableKernel_deadbeef_ushort_BSTScatterTableHeapAllocator), pTriangleToObstacleMap(0),
      Precuts(&BSTScatterTableKernel_deadbeef_BSTArray_ushort), ActivePrecutsA(&BSTScatterTableKernel_deadbeef_uint_BSTSetKeyValuePolicy),
      PortalSwapsA(&BSTScatterTableKernel_deadbeef), pNavmeshInfo(0) {
  MemoryScope context(72);
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
  void *storage = MemoryManager_Instance_cbuffer.MemoryManager_Allocate(sizeof(NavTable), 0, false);
  pTriangleToObstacleMap = storage ? new (storage) NavTable(&BSTScatterTableKernel_deadbeef_ushort_BSNavmeshObstacleData) : 0;
  context.restore();
}
}   // namespace ns_BSNavmesh_ctor

// @f4 0x1424acde0  bspathfinding/BSNavmesh.cpp:173
namespace ns_BSNavmesh_QParentCell {
    struct BSNavmesh { char m_pad[1];
    BSNavmesh* QParentCell();
};
BSNavmesh* BSNavmesh::QParentCell() { return (BSNavmesh*)(this + 0x1e0); }
}   // namespace ns_BSNavmesh_QParentCell

// @f4 0x1424acdf0  bspathfinding/BSNavmesh.cpp:163
namespace ns_BSNavmesh_QNavmeshInfo {
struct BSNavmesh {
    char m_pad_0x0[0x1e8];
    BSNavmeshInfo* pNavmeshInfo;
    BSNavmeshInfo* QNavmeshInfo();
};

BSNavmeshInfo* BSNavmesh::QNavmeshInfo() { return pNavmeshInfo; }
}   // namespace ns_BSNavmesh_QNavmeshInfo

// @f4 0x1424ad090  bspathfinding/BSNavmesh.cpp:364
namespace ns_BSNavmesh_GetTriangle {
struct BSNavmeshTriangle
{
    char data[24];
};


class BSNavmesh
{
public:
    virtual void* Destroy(uint32_t flags);
    volatile long uiRefCount;         // 0x08
    char pad10[0x18];
    BSNavmeshTriangle* Triangles_pBuffer;       // 0x28
    char pad30[8];
    uint32_t Triangles_iSize;                 // 0x38
};


bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer(void* object, BSNavmesh** out);

BSNavmeshTriangle* BSNavmesh_GetTriangle(const BSNavmeshTriHandle& handle)
{
    BSNavmeshTriangle* result = 0;
    BSNavmesh* holder = 0;
    if (handle.pNavMeshInfo && BSNavmeshInfo_GetNavMesh_BSTSmartPointer(handle.pNavMeshInfo, &holder))
    {
        if (handle.usTriangle < holder->Triangles_iSize)
            result = holder->Triangles_pBuffer + handle.usTriangle;
    }
    BSNavmesh* p = holder;
    if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
        p->Destroy(1);
    return result;
}
}   // namespace ns_BSNavmesh_GetTriangle

// @f4 0x1424ad540  bspathfinding/BSNavmesh.cpp:705
namespace ns_BSNavmesh_AddVertex {
extern __declspec(thread) uint32_t etMemContextS;


struct BSNavmesh {
    uint8_t unk00[0x10];
    uint8_t Vertices_pBuffer[0x8];
    void AddVertex(void* argument);
};

void BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_Add(void* part, void* argument);

// Runs the part's update under memory context 0x48.
void BSNavmesh::AddVertex(void* aVertex)
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x48;
    BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_Add(Vertices_pBuffer, aVertex);
    etMemContextS = savedContext;
}
}   // namespace ns_BSNavmesh_AddVertex

// @f4 0x1424ade10  bspathfinding/BSNavmesh.cpp:4423
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_CollapseTriangle {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

template <class T> struct MeshArray : BSTArray<T, BSTArrayHeapAllocator> {
    T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
};

static const unsigned short InvalidTriangle = 0xffff;


struct BSNavmeshTriangle {
    unsigned short Vertices[3], Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;

    bool Deleted() const { return ((unsigned char)(TriangleFlags >> 5) & 1) != 0; }
    bool IsPortal(int edge) const { return (TriangleFlags & (1u << edge)) != 0; }
    unsigned GetTriangle(int edge) const {
        return IsPortal(edge) ? InvalidTriangle : Triangles[static_cast<unsigned>(edge)];
    }
    void ClearEdge(int edge) {
        TriangleFlags &= ~(1u << edge);
        Triangles[edge] = InvalidTriangle;
    }
    void SetTriangle(unsigned edge, unsigned short index) {
        ClearEdge(edge);
        Triangles[edge] = index;
    }
};

class BSNavmesh : public BSIntrusiveRefCounted {
  public:
    virtual ~BSNavmesh();
    MeshArray<BSNavmeshVertex> Vertices;
    MeshArray<BSNavmeshTriangle> Triangles;
    int BreakTriangleOnEdge(unsigned short ausTriIndex, int aiSplitEdgeIndex, unsigned short ausCutVertIndex);
    void CollapseTriangle(unsigned short aTriIndex);
    BSNavmeshTriangle *FindTriangle(unsigned short index) {
        if (index == InvalidTriangle)
            return 0;
        BSNavmeshTriangle *tri = &Triangles[index];
        return tri && !tri->Deleted() ? tri : 0;
    }
    __forceinline void ReplaceConnection(unsigned short index, unsigned short oldIndex,
                                         unsigned short newIndex) {
        BSNavmeshTriangle *tri = index != InvalidTriangle ? &Triangles[index] : 0;
        if (tri && !tri->Deleted()) {
            for (unsigned edge = 0; edge < 3; ++edge) {
                if (!tri->IsPortal(edge) && tri->Triangles[edge] == oldIndex) {
                    tri->TriangleFlags &= ~(1u << edge);
                    tri->Triangles[edge] = newIndex;
                }
            }
        }
    }
};

static __forceinline bool SameEdge(unsigned short u, unsigned short v, unsigned short a, unsigned short b) {
    return (u == a && v == b) || (v == a && u == b);
}

// src: PC_PDB_2019 0x1424ade10
void BSNavmesh::CollapseTriangle(unsigned short aTriIndex) {
    BSNavmeshTriangle *ptri = &Triangles[aTriIndex];
    if (!ptri || ptri->Deleted())
        return;
    unsigned short vertIndices[3] = {ptri->Vertices[0], ptri->Vertices[1], ptri->Vertices[2]};
    const NiPoint3 &first = Vertices[vertIndices[0]].Location;
    const NiPoint3 &second = Vertices[vertIndices[1]].Location;
    const NiPoint3 &third = Vertices[vertIndices[2]].Location;

    int longest = 0;
    const NiPoint3 &ab = second - first;
    float best = ab.Dot(ab);
    NiPoint3 bc = third - second;
    float length = bc.Dot(bc);
    if (length > best) {
        longest = 1;
        best = length;
    }
    NiPoint3 ca;
    ca.y = first.y - third.y;
    ca.x = first.x - third.x;
    ca.z = first.z - third.z;
    if (ca.Dot(ca) > best)
        longest = 2;

    unsigned short start = vertIndices[longest];
    unsigned short end = vertIndices[(longest + 1) % 3];
    unsigned short cut = vertIndices[(longest + 2) % 3];
    unsigned short opposite = static_cast<unsigned short>(ptri->GetTriangle(longest));
    unsigned short firstSplit = InvalidTriangle, secondSplit = InvalidTriangle;
    int splitEdge = -1;

    // Split the adjacent triangle at the vertex opposite the longest edge.
    BSNavmeshTriangle *adjacent = FindTriangle(opposite);
    if (adjacent) {
        for (int i = 0; i < 3; ++i) {
            if (!adjacent->IsPortal(i) && adjacent->Triangles[i] == aTriIndex) {
                firstSplit = static_cast<unsigned short>(Triangles.size);
                secondSplit = firstSplit + 1;
                splitEdge = i;
                unsigned short other2 = static_cast<unsigned short>(adjacent->GetTriangle((splitEdge + 2) % 3));
                ReplaceConnection(other2, opposite, firstSplit);
                unsigned short other1 = static_cast<unsigned short>(adjacent->GetTriangle((splitEdge + 1) % 3));
                ReplaceConnection(other1, opposite, secondSplit);
                BreakTriangleOnEdge(opposite, splitEdge, cut);
                ptri = &Triangles[aTriIndex];
                break;
            }
        }
    }

    // Reconnect both remaining sides regardless of the shared edge orientation.
    int firstSide = longest + 1;
    for (int side = 0; side < 2; ++side) {
        int edge = (side + firstSide) % 3;
        unsigned short next = static_cast<unsigned short>(ptri->GetTriangle(edge));
        BSNavmeshTriangle *neighbor = FindTriangle(next);
        if (neighbor) {
            for (int incoming = 0; incoming < 3; ++incoming) {
                if (!neighbor->IsPortal(incoming) && neighbor->Triangles[incoming] == aTriIndex) {
                    unsigned short otherEdgeVert0 = neighbor->Vertices[static_cast<unsigned>(incoming)];
                    unsigned short v = neighbor->Vertices[static_cast<unsigned>((incoming + 1) % 3)];
                    if (SameEdge(otherEdgeVert0, v, start, cut)) {
                        neighbor->SetTriangle(incoming, secondSplit);
                        if (secondSplit != InvalidTriangle)
                            Triangles[secondSplit].SetTriangle(splitEdge, next);
                    } else if (SameEdge(otherEdgeVert0, v, end, cut)) {
                        neighbor->SetTriangle(incoming, firstSplit);
                        if (firstSplit != InvalidTriangle)
                            Triangles[firstSplit].SetTriangle(splitEdge, next);
                    }
                    break;
                }
            }
        }
    }
    ptri->TriangleFlags |= 1u << 5;
}
}   // namespace ns_BSNavmesh_CollapseTriangle
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424ae400  bspathfinding/BSNavmesh.cpp:3753
namespace ns_BSNavmesh_ClearDisabledTriangleLinks {
// src: PC_PDB_2019 0x1424ae400

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t adjacent[3];
    uint32_t pad0c;
    uint32_t flags;
    uint32_t pad14;

    bool IsDisabled() const {
        return ((flags >> 5) & 1) != 0;
    }
};

class BSNavmesh {
public:
    void ClearDisabledTriangleLinks();

    uint8_t pad00[0x28];
    BSTArrayHeapAllocator triangleAlloc;
    BSTArrayBase triangleBase;
};

void BSNavmesh::ClearDisabledTriangleLinks() {
    const int count = static_cast<uint16_t>(triangleBase.size);
    for (uint16_t ustriAIndex = 0; ustriAIndex < count; ++ustriAIndex) {
        BSNavmeshTriangle* triangles = static_cast<BSNavmeshTriangle*>(triangleAlloc.data);
        BSNavmeshTriangle& ptriA = triangles[ustriAIndex];
        if (!ptriA.IsDisabled()) {
            for (int edge = 0; edge < 3; ++edge) {
                if ((ptriA.flags & (1 << edge)) == 0) {
                    const uint16_t adj = ptriA.adjacent[edge];
                    if (adj != 0xFFFF) {
                        BSNavmeshTriangle* tris = static_cast<BSNavmeshTriangle*>(triangleAlloc.data);
                        if (tris[adj].IsDisabled()) {
                            ptriA.flags &= ~(1 << edge);
                            ptriA.adjacent[edge] = 0xFFFF;
                        }
                    }
                }
            }
        }
    }
}
}   // namespace ns_BSNavmesh_ClearDisabledTriangleLinks

// @f4 0x1424ae4d0  bspathfinding/BSNavmesh.cpp:3781
namespace ns_BSNavmesh_LinkAdjacentTriangleEdges {
struct BSNavmeshTriangle {
    unsigned short vertices[3], triangles[3];
    float height;
    unsigned triangleFlags;
    signed char traversalFlags;

    bool disabled() const { return ((triangleFlags >> 5) & 1) != 0; }
    bool hasExternalEdge(unsigned edge) const { return (triangleFlags & (1u << edge)) != 0; }
    void setNeighbor(unsigned edge, unsigned short triangle) {
        triangleFlags &= ~(1u << edge);
        triangles[edge] = triangle;
    }
};

template <class T>
struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](unsigned index) { return static_cast<T*>(data)[index]; }
};

struct NavVertex { float x, y, z; };
struct BSNavmesh {
    void* vtable;
    unsigned long long meshState;
    NavArray<NavVertex> Vertices;
    NavArray<BSNavmeshTriangle> Triangles;
};

// src: reasoned from reciprocal triangle-edge updates in BSNavmesh.
void LinkMissingTriangleNeighbors(BSNavmesh* mesh) {
    const unsigned short count = static_cast<unsigned short>(mesh->Triangles.size);
    for (unsigned short ustriAIndex = 0; ustriAIndex < count; ++ustriAIndex) {
        BSNavmeshTriangle& ptriA = mesh->Triangles[ustriAIndex];
        if (ptriA.disabled())
            continue;
        for (unsigned edge = 0; edge < 3; ++edge) {
            if (ptriA.hasExternalEdge(edge) || ptriA.triangles[edge] != 0xffff)
                continue;
            unsigned short usedgeAVert0 = ptriA.vertices[edge];
            unsigned short usedgeAVert1 = ptriA.vertices[(edge + 1) % 3];
            bool found = false;
            for (unsigned short ustriBIndex = ustriAIndex + 1; ustriBIndex < count && !found; ++ustriBIndex) {
                BSNavmeshTriangle& other = mesh->Triangles[ustriBIndex];
                if (other.disabled())
                    continue;
                for (unsigned side = 0; side < 3 && !found; ++side) {
                    if (other.hasExternalEdge(side) ||
                        (other.triangles[side] != 0xffff && other.triangles[side] != ustriAIndex))
                        continue;
                    unsigned short usedgeBVert0 = other.vertices[side];
                    unsigned short usedgeBVert1 = other.vertices[(side + 1) % 3];
                    if ((usedgeAVert0 == usedgeBVert0 && usedgeAVert1 == usedgeBVert1) || (usedgeAVert1 == usedgeBVert0 && usedgeAVert0 == usedgeBVert1)) {
                        ptriA.setNeighbor(edge, ustriBIndex);
                        other.setNeighbor(side, ustriAIndex);
                        found = true;
                    }
                }
            }
        }
    }
}
}   // namespace ns_BSNavmesh_LinkAdjacentTriangleEdges

// @f4 0x1424ae6f0  bspathfinding/BSNavmesh.cpp:775
namespace ns_BSNavmesh_AddCoverEdge {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Add(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != (uint32_t)-1) {
            new (&static_cast<T*>(this->data)[index]) T(item);
        }
        return index;
    }
};


class BSNavmesh
{
public:
    unsigned short AddCoverEdge(const BSNavmeshCoverEdge& edge);

    char pad000[0x88];
    BSTArray<BSNavmeshCoverEdge> CoverArray;  // 88
};

// src: PC_PDB_2019 0x1424ae6f0
unsigned short BSNavmesh::AddCoverEdge(const BSNavmeshCoverEdge& arCoverEdge)
{
    return (unsigned short)CoverArray.Add(arCoverEdge);
}
}   // namespace ns_BSNavmesh_AddCoverEdge

// @f4 0x1424ae760  bspathfinding/BSNavmesh.cpp:784
namespace ns_BSNavmesh_AddCoverToEdge {
struct BSNavmesh;
struct Object2;
struct BSTScatterTableBase;

struct BSNavmesh
{
    uint8_t pad0[0x28];
    void* __restrict Triangles_pBuffer;
    uint8_t pad30[0x78];
    unsigned char ma8;
    void AddCoverToEdge(unsigned short ausTriIndex, int aiEdgeIndex, unsigned short ausCoverEdgeIndex);
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10;
};

struct BSTScatterTableBase
{
    uint8_t pad0[0x20];
    void* __restrict pTable;
};

extern uint32_t NAVMESH_COVER_EDGE_HAS_COVER_MASK_BSNavmesh[];
unsigned char BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(BSTScatterTableBase*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator(BSTScatterTableBase*);
void BSCRC32_GenerateCRC_2(void*, int, int);

struct StackPair1
{
    unsigned short usedgeKey;
    int tmp;
};

void BSNavmesh::AddCoverToEdge(unsigned short ausTriIndex, int aiEdgeIndex, unsigned short ausCoverEdgeIndex)
{
    StackPair1 pair1;
    uint32_t crc;
    unsigned short oldVal;
    if (ausTriIndex < 0x4000)
    {
        pair1.usedgeKey = ausTriIndex;
        unsigned int index;
        pair1.usedgeKey <<= 2;
        index = ausTriIndex;
        Object2* __restrict triangle = (Object2*)((((bool*)Triangles_pBuffer)) + ((unsigned __int64)index * 3) * 8);
        (&triangle->m10)[0] = ((&triangle->m10)[0]) | NAVMESH_COVER_EDGE_HAS_COVER_MASK_BSNavmesh[(unsigned __int64)(__int64)aiEdgeIndex];
        pair1.usedgeKey |= (unsigned short)aiEdgeIndex;
        BSTScatterTableBase* __restrict map;
        map = (BSTScatterTableBase*)&ma8;
        void* entry = (&map->pTable)[0];
        BSCRC32_GenerateCRC_2(&pair1.tmp, pair1.usedgeKey, 0);
        crc = pair1.tmp;
        if (BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(map, entry, crc, &pair1.usedgeKey, &ausCoverEdgeIndex, &oldVal) != 0)
            return;
        do
        {
            BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator(map);
            entry = (&map->pTable)[0];
        } while (0 == BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(map, entry, crc, &pair1.usedgeKey, &ausCoverEdgeIndex, &oldVal));
    }
}
}   // namespace ns_BSNavmesh_AddCoverToEdge

// @f4 0x1424ae840  bspathfinding/BSNavmesh.cpp:805
namespace ns_BSNavmesh_RemoveCoverFromEdge {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern const unsigned int NAVMESH_COVER_EDGE_HAS_COVER_MASK_BSNavmesh[3];

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(data)[index]; }
};


struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short edges[3];
    float height;
    unsigned int edgeFlags;
    unsigned char flags;
};

class BSTDefaultScatterTable;

template <class Key, class Value, class ScatterTable>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    unsigned char mapAndKernelPrefix[0x0c];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* sentinel;
    unsigned char allocatorState[8];
    Entry* pTable;
};

class BSNavmesh {
public:
    void RemoveCoverFromEdge(unsigned short triangleIndex, int edgeIndex);

private:
    unsigned char referenceObjectPrefix[0x10];
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal> DoorPortals;
    BSTArray<BSNavmeshClosedDoorInfo> ClosedDoors;
    BSTArray<BSNavmeshCoverEdge> CoverArray;
    BSTHashMap<unsigned short, unsigned short, BSTDefaultScatterTable> CoverMap;
};

// src: PC_PDB_2019 0x1424ae840
void BSNavmesh::RemoveCoverFromEdge(unsigned short triangleIndex, int aiEdgeIndex)
{
    BSNavmeshTriangle& ptriangle = Triangles[triangleIndex];
    const unsigned int mask = NAVMESH_COVER_EDGE_HAS_COVER_MASK_BSNavmesh[aiEdgeIndex];
    if (ptriangle.edgeFlags & mask) {
        ptriangle.edgeFlags &= ~mask;
        const unsigned short key = static_cast<unsigned short>((triangleIndex << 2) | aiEdgeIndex);
        typedef BSTHashMap<unsigned short, unsigned short, BSTDefaultScatterTable>::Entry Entry;
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        if (!CoverMap.pTable)
            return;
        Entry* entry = &CoverMap.pTable[(CoverMap.uiSize - 1) & hash];
        if (!entry->next)
            return;
        Entry* previous = nullptr;
        do {
            if (entry->key == key) {
                Entry* next = entry->next;
                if (next == CoverMap.sentinel) {
                    if (previous)
                        previous->next = CoverMap.sentinel;
                    entry->next = nullptr;
                } else {
                    entry->next = nullptr;
                    memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                    next->next = nullptr;
                }
                ++CoverMap.uiFree;
                return;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != CoverMap.sentinel);
    }
}
}   // namespace ns_BSNavmesh_RemoveCoverFromEdge

// @f4 0x1424ae960  bspathfinding/BSNavmesh.cpp:821
namespace ns_BSNavmesh_RemoveCoverFromTriangle {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

extern "C" const uint32_t NAVMESH_COVER_EDGE_HAS_COVER_MASK_BSNavmesh[3]; // Cover flag for each triangle edge.

struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};


class BSNavmesh {
    struct CoverIndexTable {
        struct Entry {
            uint16_t edge;
            uint16_t coverIndex;
            Entry* next;
        };

        void Remove(const uint16_t& edge)
        {
            uint32_t hash;
            BSCRC32::GenerateCRC(hash, edge, 0);
            if (!entries)
                return;

            Entry* entry = entries + ((capacity - 1) & static_cast<uint64_t>(hash));
            if (!entry->next)
                return;

            Entry* previous = 0;
            do {
                if (entry->edge == edge) {
                    Entry* next = entry->next;
                    if (next == terminator) {
                        if (previous)
                            previous->next = terminator;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                        next->next = 0;
                    }
                    ++freeCount;
                    return;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != terminator);
        }

        unsigned char tableState[0xc];
        uint32_t capacity;
        uint32_t freeCount;
        uint32_t lastFree;
        Entry* terminator;
        uint64_t allocator;
        Entry* entries;
    };

public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const = 0;
    void RemoveCoverFromTriangle(uint16_t triangleIndex);

private:
    BSIntrusiveRefCounted refCount;
    BSTArrayHeapAllocator vertices;
    BSTArrayBase vertexCount;
    BSNavmeshTriangle* Triangles_pBuffer;
    uint64_t navigationData[(0xa0 - 0x30) / sizeof(uint64_t)];
    CoverIndexTable CoverMap;
};

// src: PC_PDB_2019 0x1424ae960
void BSNavmesh::RemoveCoverFromTriangle(uint16_t ausTriIndex)
{
    for (unsigned int i = 0; i < 3; ++i) {
        BSNavmeshTriangle& triangle = Triangles_pBuffer[ausTriIndex];
        const uint32_t mask = NAVMESH_COVER_EDGE_HAS_COVER_MASK_BSNavmesh[static_cast<int>(i)];
        if (triangle.TriangleFlags & mask) {
            const uint16_t edgeKey = static_cast<uint16_t>((ausTriIndex << 2) | i);
            triangle.TriangleFlags &= ~mask;
            CoverMap.Remove(edgeKey);
        }
    }
}
}   // namespace ns_BSNavmesh_RemoveCoverFromTriangle

// @f4 0x1424aea90  bspathfinding/BSNavmesh.cpp:832
namespace ns_BSNavmesh_GetCoverIndexForEdge {
struct RemapEntry
{
    uint16_t key;
    uint16_t index;
    RemapEntry* next;
};

struct RemapTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    RemapEntry* chainEnd;
    void* allocator;
    RemapEntry* entries;

    RemapEntry* Find(uint32_t hash, uint16_t key) const
    {
        RemapEntry* buckets = entries;
        RemapEntry* found = 0;
        if (!buckets)
            return 0;
        RemapEntry* entry = buckets + (size_t(capacity - 1) & hash);
        if (!entry || !entry->next)
            return 0;
        do
        {
            if (entry->key == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        }
        while (entry && entry != chainEnd);
        return found;
    }
};

struct BSNavmesh
{
    RemapTable& GetRemapTable()
    {
        return *reinterpret_cast<RemapTable*>(reinterpret_cast<uint8_t*>(this) + 0xa8);
    }
    uint16_t GetCoverIndexForEdge(uint16_t index, uint16_t kind);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint16_t key, uint32_t seed);

uint16_t BSNavmesh::GetCoverIndexForEdge(uint16_t index, uint16_t aiEdgeIndex)
{
    const uint16_t key = (index << 2) | aiEdgeIndex;
    uint16_t result = UINT16_MAX;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    RemapEntry* entry = GetRemapTable().Find(hash, key);
    if (entry)
        result = entry->index;
    return result;
}
}   // namespace ns_BSNavmesh_GetCoverIndexForEdge

// @f4 0x1424aeb40  bspathfinding/BSNavmesh.cpp:845
namespace ns_BSNavmesh_GetCoverIndexForVertex {
// src: PC_PDB_2019 0x1424aeb40

extern "C" const unsigned int BSNavmeshCoverEdgeBase_CONTINUOUS_MASK;   // cover edge: first vertex unused
extern "C" const unsigned int BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask;   // cover edge: second vertex unused

class BSNavmeshCoverEdge
{
public:
    unsigned short GetVertex0() const { return (uiFlags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK) != 0 ? (unsigned short)-1 : usVertex[0]; }
    unsigned short GetVertex1() const { return (uiFlags & BSNavmeshCoverEdgeBase_CONTINUOUS_MASK_1_uiMask) != 0 ? (unsigned short)-1 : usVertex[1]; }

    unsigned short usVertex[2];
    unsigned int uiFlags;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

class BSNavmesh
{
public:
    unsigned short GetCoverIndexForVertex(unsigned short ausVertexIndex) const;

    char pad000[0x88];
    BSTArray<BSNavmeshCoverEdge> CoverArray;   // +0x88
};

unsigned short BSNavmesh::GetCoverIndexForVertex(unsigned short ausVertexIndex) const
{
    unsigned short usResult = 0xFFFF;
    for (unsigned short i = 0; i < CoverArray.GetSize(); ++i) {
        const BSNavmeshCoverEdge& rEdge = CoverArray[i];
        if (rEdge.GetVertex0() == ausVertexIndex || rEdge.GetVertex1() == ausVertexIndex) {
            usResult = i;
            break;
        }
    }
    return usResult;
}
}   // namespace ns_BSNavmesh_GetCoverIndexForVertex

// @f4 0x1424aebf0  bspathfinding/BSNavmesh.cpp:869
namespace ns_BSNavmesh_GetEdgeForCoverEdge {
struct EventArg;
struct EventData;
struct BSNavmesh;

// State handed to the per-listener visit: the request and where to record a hit.
struct DispatchVisitor
{
    const uint16_t* ausCoverEdgeIndex;
    EventArg* arusTriIndex;      // 0x08
    EventData* ariEdgeIndex;         // 0x10
    BSNavmesh* __this;  // 0x18
    bool* bresult;           // 0x20
};

// Dispatcher with its listeners at 0xa8.
struct BSNavmesh
{
    uint8_t headerData[0xa8];
    uint8_t listeners[0x30];  // 0xa8

    bool BSNavmesh_GetEdgeForCoverEdge(uint16_t eventId, EventArg* argument, EventData* data);
};

void BSTScatterTableBase_ForEachImpl_lambda_b8e29b9d(void* listeners, DispatchVisitor* visitor);

// Offers the event to every listener; true when one handled it.
bool BSNavmesh::BSNavmesh_GetEdgeForCoverEdge(uint16_t ausCoverEdgeIndex, EventArg* arusTriIndex, EventData* ariEdgeIndex)
{
    bool bresult = false;
    DispatchVisitor visitor = { &ausCoverEdgeIndex, arusTriIndex, ariEdgeIndex, this, &bresult };
    BSTScatterTableBase_ForEachImpl_lambda_b8e29b9d(listeners, &visitor);
    return bresult;
}
}   // namespace ns_BSNavmesh_GetEdgeForCoverEdge

// @f4 0x1424aec40  bspathfinding/BSNavmesh.cpp:892
uint32_t BSNavmesh_QCoverEdgeCount(const void* self)
{
    return *reinterpret_cast<const uint16_t*>(static_cast<const unsigned char*>(self) + 0x98);
}

// @f4 0x1424aec50  bspathfinding/BSNavmesh.cpp:900
namespace ns_BSNavmesh_QCoverEdge {
struct BSNavmeshCoverEdge
{
    uint64_t data;
};

// Reasoned: the entry at a 16-bit index (entries at 0x88).
struct BSNavmesh
{
    BSNavmeshCoverEdge* BSNavmesh_QCoverEdge(uint16_t index);

    uint8_t              unk00[0x88];
    BSNavmeshCoverEdge* CoverArray_pBuffer; // 0x88
};

BSNavmeshCoverEdge* BSNavmesh::BSNavmesh_QCoverEdge(uint16_t ausCoverEdgeIndex)
{
    return &CoverArray_pBuffer[ausCoverEdgeIndex];
}
}   // namespace ns_BSNavmesh_QCoverEdge

// @f4 0x1424aec70  bspathfinding/BSNavmesh.cpp:908
namespace ns_BSNavmesh_IsCoverEdgeDynamic {
struct BSNavmesh
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t Vertices_pBuffer;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t Triangles_pBuffer;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t ExtraEdgeInfo_pBuffer;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t DoorPortals_pBuffer;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t ClosedDoors_pBuffer;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t CoverArray_pBuffer;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t CoverMap_pTerminator;
    uint64_t unk0c0;
    uint64_t CoverMap_pTable;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t MeshGrid_GridData;
    void** Obstacles_pBuffer;
    uint32_t Obstacles_iAllocSize;
    uint32_t unk10c;
    uint32_t Obstacles_iSize;
    bool IsCoverEdgeDynamic(uint16_t value);
};

struct Inner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

bool BSNavmesh::IsCoverEdgeDynamic(uint16_t ausCoverEdgeIndex)
{
    bool result = false;
    if (Obstacles_iSize != 0)
    {
        Inner* inner = (Inner*)*Obstacles_pBuffer;
        if ((int)inner->unk30 <= (int)ausCoverEdgeIndex)
            result = true;
    }
    return result;
}
}   // namespace ns_BSNavmesh_IsCoverEdgeDynamic

// @f4 0x1424aecb0  bspathfinding/BSNavmesh.cpp:210
bool BSNavmesh_GetEdgeVertices(void *object, uint16_t element, uint32_t index,
                   uint16_t *first, uint16_t *second) {
  char *base = *reinterpret_cast<char **>(static_cast<char *>(object) + 0x28);
  uint64_t offset = static_cast<uint64_t>(element) * 0x18;
  uint16_t *entry = reinterpret_cast<uint16_t *>(base + offset);
  if (entry) {
    *first = entry[index];
    uint32_t next = (static_cast<int32_t>(index) + 1) % 3;
    *second = entry[next];
  }
  return entry != nullptr;
}

// @f4 0x1424aed10  bspathfinding/BSNavmesh.cpp:183
namespace ns_BSNavmesh_GetEdge {
struct BSNavmesh
{
    uint8_t unknown000[0x28];
    uint16_t* Triangles_pBuffer;
};

uint16_t* BSNavmesh_GetEdge(BSNavmesh* holder, uint16_t* output, uint16_t ausTriIndex, uint32_t aiEdgeIndex)
{
    uint64_t base = (uint64_t)ausTriIndex * 12;
    uint16_t* table = holder->Triangles_pBuffer;
    int32_t next = (int32_t)aiEdgeIndex + 1;
    output[0] = table[base + aiEdgeIndex];
    output[1] = table[base + (uint32_t)(next % 3)];
    return output;
}
}   // namespace ns_BSNavmesh_GetEdge

// @f4 0x1424aed70  bspathfinding/BSNavmesh.cpp:231
namespace ns_BSNavmesh_GetEdgeVertices_2 {
// src: reasoned from the heap-backed array layout
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
};


class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    BSNavmeshEdgeVertices GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex);

private:
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
};

// src: PC_PDB_2019 0x1424aed70
BSNavmeshEdgeVertices BSNavmesh::GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex) {
    const unsigned short vertexIndices[2] = {
        Triangles.GetData()[ausTriIndex].Vertices[static_cast<unsigned int>(aiEdgeIndex)],
        Triangles.GetData()[ausTriIndex].Vertices[static_cast<unsigned int>((aiEdgeIndex + 1) % 3)],
    };
    BSNavmeshEdgeVertices edgeVertices;
    edgeVertices.Vertices[0] = &Vertices.GetData()[vertexIndices[0]];
    edgeVertices.Vertices[1] = &Vertices.GetData()[vertexIndices[1]];
    return edgeVertices;
}
}   // namespace ns_BSNavmesh_GetEdgeVertices_2

// @f4 0x1424aedf0  bspathfinding/BSNavmesh.cpp:256
namespace ns_BSNavmesh_GetEdgeVertices_NiPoint3 {
struct BSNavmeshVertex
{
    NiPoint3 location;
};

struct BSNavmeshTriangle
{
    uint16_t vertices[3];
    uint16_t neighbors[3];
    float height;
    uint32_t flags;
    uint8_t traversalFlags;

    inline uint16_t GetVertex(uint32_t auiIndex) const
    {
        return vertices[auiIndex];
    }
};


template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    inline const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(data)[auiIndex];
    }
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;

    bool GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex, NiPoint3* apRetVert1, NiPoint3* apRetVert2);
};

// src: PC_PDB_2019 0x1424aedf0
bool BSNavmesh::GetEdgeVertices(unsigned short ausTriIndex, int aiEdgeIndex, NiPoint3* apRetVert1, NiPoint3* apRetVert2)
{
    uint16_t usVert2 = Triangles[ausTriIndex].GetVertex((aiEdgeIndex + 1) % 3);
    const BSNavmeshVertex* pVerts = static_cast<const BSNavmeshVertex*>(Vertices.data);
    uint16_t usVert1 = Triangles[ausTriIndex].GetVertex(aiEdgeIndex);
    apRetVert1->x = pVerts[usVert1].location.x;
    apRetVert1->y = pVerts[usVert1].location.y;
    apRetVert1->z = pVerts[usVert1].location.z;
    apRetVert2->x = pVerts[usVert2].location.x;
    apRetVert2->y = pVerts[usVert2].location.y;
    apRetVert2->z = pVerts[usVert2].location.z;
    return true;
}
}   // namespace ns_BSNavmesh_GetEdgeVertices_NiPoint3

// @f4 0x1424aee90  bspathfinding/BSNavmesh.cpp:280
namespace ns_BSNavmesh_GetTriangleVertices {

// A triangle: three vertex indices plus per-triangle data.
struct Triangle
{
    uint16_t Vertices[3];
    uint8_t data[0x12];
};

struct BSNavmesh
{
    uint8_t pad00[0x10];
    BSNavmeshVertex* Vertices_pBuffer;     // 0x10
    uint8_t pad18[0x10];
    Triangle* Triangles_pBuffer;  // 0x28

    void BSNavmesh_GetTriangleVertices(uint16_t triangle, BSNavmeshVertex** first, BSNavmeshVertex** second, BSNavmeshVertex** third);
};

// Returns the three corner vertices of a triangle.
void BSNavmesh::BSNavmesh_GetTriangleVertices(uint16_t ausTriIndex, BSNavmeshVertex** apV0, BSNavmeshVertex** apV1, BSNavmeshVertex** apV2)
{
    Triangle* ptri = &Triangles_pBuffer[ausTriIndex];
    *apV0 = &Vertices_pBuffer[ptri->Vertices[0]];
    *apV1 = &Vertices_pBuffer[ptri->Vertices[1]];
    *apV2 = &Vertices_pBuffer[ptri->Vertices[2]];
}
}   // namespace ns_BSNavmesh_GetTriangleVertices

// @f4 0x1424aeef0  bspathfinding/BSNavmesh.cpp:294
namespace ns_BSNavmesh_GetTriangleVertices_2 {
struct BSNavmesh {
    uint8_t unk00[0x10];
    uint8_t* Vertices_pBuffer;
    uint8_t unk18[0x10];
    uint8_t* Triangles_pBuffer;
};

extern "C" void BSNavmesh_GetTriangleVertices_2(BSNavmesh* self, uint16_t ausTriIndex, void** apV0, void** apV1, void** apV2)
{
    uint8_t* entry = self->Triangles_pBuffer + static_cast<uint64_t>(ausTriIndex) * 24;
    uint16_t a = *reinterpret_cast<uint16_t*>(entry);
    *apV0 = self->Vertices_pBuffer + static_cast<uint64_t>(a) * 12;
    uint16_t b = *reinterpret_cast<uint16_t*>(entry + 2);
    *apV1 = self->Vertices_pBuffer + static_cast<uint64_t>(b) * 12;
    uint16_t c = *reinterpret_cast<uint16_t*>(entry + 4);
    *apV2 = self->Vertices_pBuffer + static_cast<uint64_t>(c) * 12;
}
}   // namespace ns_BSNavmesh_GetTriangleVertices_2

// @f4 0x1424aef50  bspathfinding/BSNavmesh.cpp:309
namespace ns_BSNavmesh_GetMatchingTri_BSTSmartPointer {

struct BSTSmartPointerIntrusiveRefCount
{
	template <class T>
	static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
	template <class T>
	static void Release(T* apObject)
	{
		if (_InterlockedDecrement(&apObject->uiRefCount) == 0)
		{
			delete apObject;
		}
	}
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
	BSTSmartPointer& operator=(T* const& apObject)
	{
		T* oldObject = apObject;
		if (apObject)
		{
			RefManager::Acquire(apObject);
		}
		if (pPtr != apObject)
		{
			oldObject = pPtr;
			pPtr = apObject;
		}
		if (oldObject)
		{
			RefManager::Release(oldObject);
		}
		return *this;
	}

	T* pPtr;
};

class BSNavmesh
{
public:
	virtual ~BSNavmesh();

	bool GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, BSNavmesh*& arpOtherNavmesh, unsigned short& arOtherTriangleIndex, int& arOtherEdgeIndex);
	bool GetMatchingTri(unsigned short ausTriangleIndex, int aiEdgeIndex, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspReturnNavMesh, unsigned short& arOtherTriangleIndex);

	volatile long uiRefCount;
};

// src: PC_PDB_2019 0x1424aef50
bool BSNavmesh::GetMatchingTri(unsigned short ausTriangleIndex, int aiEdgeIndex, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& aspReturnNavMesh, unsigned short& arOtherTriangleIndex)
{
	BSNavmesh* potherNavmesh = 0;
	int otherEdgeIndex;
	const bool bret = GetMatchingEdge(ausTriangleIndex, aiEdgeIndex, potherNavmesh, arOtherTriangleIndex, otherEdgeIndex);
	if (bret)
	{
		aspReturnNavMesh = potherNavmesh;
	}
	return bret;
}
}   // namespace ns_BSNavmesh_GetMatchingTri_BSTSmartPointer

// @f4 0x1424aefe0  bspathfinding/BSNavmesh.cpp:327
namespace ns_BSNavmesh_GetMatchingTri_ushort_int {
class BSNavmesh;
bool BSNavmesh_GetMatchingEdge_ushort_int(void* a, void* b, void* c, void** result, void* e, uint8_t* extra);

bool BSNavmesh_GetMatchingTri_ushort(BSNavmesh* a, void* ausTriangleIndex, void* aiEdgeIndex, void** arpReturnNavMesh, void* arOtherTriangleIndex)
{
    void* potherNavmesh = 0;
    uint8_t otherEdgeIndex;
    bool bret = BSNavmesh_GetMatchingEdge_ushort_int(a, ausTriangleIndex, aiEdgeIndex, &potherNavmesh, arOtherTriangleIndex, &otherEdgeIndex);
    if (bret)
        *arpReturnNavMesh = potherNavmesh;
    return bret;
}
}   // namespace ns_BSNavmesh_GetMatchingTri_ushort_int

// @f4 0x1424af030  bspathfinding/BSNavmesh.cpp:343
namespace ns_BSNavmesh_GetMatchingTri_BSNavmeshEdgeHandle {


// BSNavmesh::GetMatchingEdge  // src: PDB 1.10.155
bool BSNavmesh_GetMatchingEdge_ushort_int(BSNavmesh* pMesh, unsigned short usTriangle, int iEdgeIndex,
                   BSNavmesh** arpReturnNavMesh, unsigned short* pusOtherTriangle,
                   int* piOtherEdgeIndex);

// BSNavmesh::GetMatchingTri  // src: PDB 1.10.155
bool BSNavmesh_GetMatchingTri_BSNavmeshEdgeHandle(BSNavmesh* pMesh, const BSNavmeshEdgeHandle* arThisEdge,
                   BSNavmeshTriHandle* arRetOtherTri)
{
    int iEdgeIndex = arThisEdge->iEdgeIndex;
    unsigned short usTriangle = arThisEdge->usTriangle;
    unsigned short usotherTriangle = 0xffff;
    BSNavmesh* pReturnNavMesh = nullptr;
    int iOtherEdgeIndex;

    bool matched = BSNavmesh_GetMatchingEdge_ushort_int(pMesh, usTriangle, iEdgeIndex, &pReturnNavMesh,
                                 &usotherTriangle, &iOtherEdgeIndex);
    if (matched)
    {
        BSNavmeshInfo* pNavmeshInfo = pReturnNavMesh->pNavmeshInfo;
        arRetOtherTri->usTriangle = usotherTriangle;
        arRetOtherTri->pNavMeshInfo = pNavmeshInfo;
    }
    return matched;
}
}   // namespace ns_BSNavmesh_GetMatchingTri_BSNavmeshEdgeHandle

// @f4 0x1424af0a0  bspathfinding/BSNavmesh.cpp:379

struct BSFastNavmeshTriHandle {
    BSNavmesh* navmesh;
    unsigned short triangleIndex;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edgeIndex;
};

static_assert(sizeof(BSFastNavmeshTriHandle) == 0x10, "Triangle handle stride");
static_assert(sizeof(BSFastNavmeshEdgeHandle) == 0x18, "Edge handle stride");


// src: PC_PDB_2019 0x1424af0a0
bool BSNavmesh::GetMatchingTri(const BSFastNavmeshEdgeHandle& edge, BSFastNavmeshTriHandle& triangle)
{
    BSNavmesh* matchingMesh = 0;
    int matchingEdge;
    const bool found = edge.navmesh->GetMatchingEdge(edge.triangleIndex, edge.edgeIndex, matchingMesh,
                                                    triangle.triangleIndex, matchingEdge);
    if (found)
        triangle.navmesh = matchingMesh;
    return found;
}

// @f4 0x1424af100  bspathfinding/BSNavmesh.cpp:419
namespace ns_BSNavmesh_GetMatchingEdge_BSTSmartPointer {
inline long AtomicDecrement(volatile long* v)
{
    return _InterlockedDecrement(v);
}

class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    long refCount;                                  // 0x08

    bool GetMatchingEdge(unsigned short edge, int triangle, BSNavmesh*& matchedMesh, unsigned short& matchedEdge, int& matchedTriangle);
    bool GetMatchingEdge(unsigned short edge, int triangle, BSNavmesh** out, unsigned short& matchedEdge, int& matchedTriangle);
};

bool BSNavmesh::GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, BSNavmesh** aspReturnNavMesh, unsigned short& arOtherTriangleIndex, int& arOtherEdgeIndex)
{
    BSNavmesh* potherNavMesh = 0;
    bool bret = GetMatchingEdge(ausTriangleIndex, aiEdgeIndex, potherNavMesh, arOtherTriangleIndex, arOtherEdgeIndex);
    if (bret)
    {
        BSNavmesh* held = potherNavMesh;
        if (held)
            _InterlockedIncrement(&held->refCount);
        BSNavmesh* old = *aspReturnNavMesh;
        if (old != potherNavMesh)
        {
            held = old;
            *aspReturnNavMesh = potherNavMesh;
        }
        if (held && AtomicDecrement(&held->refCount) == 0)
            delete held;
    }
    return bret;
}
}   // namespace ns_BSNavmesh_GetMatchingEdge_BSTSmartPointer

// @f4 0x1424af190  bspathfinding/BSNavmesh.cpp:437
namespace ns_BSNavmesh_GetMatchingEdge_ushort_int {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](int index) {
        return static_cast<T*>(this->data)[index];
    }
};

class BSNavmesh;


struct BSNavmeshTriangle {
    uint16_t Vertices[3];   // +0x00
    uint16_t Triangles[3];  // +0x06 neighbour triangle, or extra edge info index on a portal edge
    float fHeight;           // +0x0c
    uint32_t TriangleFlags; // +0x10 low bits: edge is a portal
    uint32_t TraversalFlags;// +0x14

    bool IsEdgePortal(unsigned int auiEdge) const {
        return (TriangleFlags & (1 << auiEdge)) != 0;
    }
};

struct BSNavmeshEdgeExtraInfo {
    uint32_t Type;            // +0x00
    uint32_t NavmeshID;       // +0x04
    uint16_t Triangle;        // +0x08
    uint8_t EdgeIndex;        // +0x0a
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSNavmesh*& arpNavmesh) const;
};

class BSNavmeshInfoMap {
public:
    virtual ~BSNavmeshInfoMap();
    virtual void GetNavMeshInfoFixID();
    virtual BSNavmeshInfo* GetNavmeshInfo(uint32_t aID);
};

extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;

class BSNavmesh {
public:
    virtual ~BSNavmesh();

    bool GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, BSNavmesh*& arpReturnNavMesh, unsigned short& arOtherTriangleIndex, int& arOtherEdgeIndex);
    void ResolvePortal(unsigned short ausTriangle, int aiEdge, unsigned short& arTriangle, int& arEdge) const;

    BSNavmeshTriangle* GetTriangle(unsigned short ausIndex) {
        return ausIndex < Triangles.size ? &Triangles[ausIndex] : 0;
    }
    BSNavmeshEdgeExtraInfo* GetExtraEdgeInfo(int aiIndex) {
        return (unsigned int)aiIndex < ExtraEdgeInfo.size ? &ExtraEdgeInfo[aiIndex] : 0;
    }
    BSNavmeshEdgeExtraInfo* GetExtraEdgeInfo(unsigned short ausTriangle, int aiEdge) {
        if (aiEdge >= 0 && aiEdge <= 2 && Triangles[ausTriangle].IsEdgePortal(aiEdge)) {
            return GetExtraEdgeInfo(Triangles[ausTriangle].Triangles[aiEdge]);
        }
        return 0;
    }

    uint32_t uiRefCount;                                                    // +0x08
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;             // +0x10
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;          // +0x28
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo; // +0x40
};

// src: PC_PDB_2019 0x1424af190
bool BSNavmesh::GetMatchingEdge(unsigned short ausTriangleIndex, int aiEdgeIndex, BSNavmesh*& arpReturnNavMesh, unsigned short& arOtherTriangleIndex, int& arOtherEdgeIndex)
{
    bool bfoundEdge = false;
    BSNavmeshTriangle* pTriangle = GetTriangle(ausTriangleIndex);
    if (pTriangle && pTriangle->Triangles[aiEdgeIndex] != 0xFFFF) {
        if (pTriangle->IsEdgePortal(aiEdgeIndex)) {
            BSNavmeshEdgeExtraInfo* pInfo = GetExtraEdgeInfo(ausTriangleIndex, aiEdgeIndex);
            if (pInfo && pInfo->NavmeshID) {
                BSNavmeshInfo* pnavmeshInfo = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavmeshInfo(pInfo->NavmeshID);
                BSNavmesh* potherMesh;
                if (pnavmeshInfo && pnavmeshInfo->GetNavMesh(potherMesh)) {
                    unsigned short otherTriangleIndex = 0xFFFF;
                    int otherEdgeIndex = -1;
                    potherMesh->ResolvePortal(pInfo->Triangle, pInfo->EdgeIndex, otherTriangleIndex, otherEdgeIndex);
                    if (otherTriangleIndex != 0xFFFF) {
                        if (otherTriangleIndex < potherMesh->Triangles.size && (unsigned int)otherEdgeIndex <= 2) {
                            arpReturnNavMesh = potherMesh;
                            bfoundEdge = true;
                            arOtherTriangleIndex = otherTriangleIndex;
                            arOtherEdgeIndex = otherEdgeIndex;
                        }
                    } else {
                        arpReturnNavMesh = this;
                        arOtherTriangleIndex = 0xFFFF;
                    }
                }
            }
        } else {
            arpReturnNavMesh = this;
            arOtherTriangleIndex = pTriangle->Triangles[(unsigned int)aiEdgeIndex];
            if (arOtherTriangleIndex < Triangles.size) {
                BSNavmeshTriangle& rOther = Triangles[arOtherTriangleIndex];
                for (int otherEdgeIndex = 0; otherEdgeIndex < 3 && !bfoundEdge; ++otherEdgeIndex) {
                    if (!rOther.IsEdgePortal(otherEdgeIndex) && rOther.Triangles[otherEdgeIndex] == ausTriangleIndex) {
                        arOtherEdgeIndex = otherEdgeIndex;
                        bfoundEdge = true;
                    }
                }
            }
        }
    }
    return bfoundEdge;
}
}   // namespace ns_BSNavmesh_GetMatchingEdge_ushort_int

// @f4 0x1424af450  bspathfinding/BSNavmesh.cpp:513
namespace ns_BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle {
// Keyed source record: a pointer, a 16-bit kind, and a 32-bit count.
struct BSFastNavmeshEdgeHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint16_t field_0a;
    uint32_t field_0c;
    uint32_t iEdgeIndex;
};

// Target record whose first field is passed through as the address of the record itself.
struct KeyedTarget {
    void* field00;
    uint64_t field08;
    uint64_t field10;
};

int32_t BSNavmesh_GetMatchingEdge_ushort_int(void* data, uint16_t kind, uint32_t count, KeyedTarget* target, uint64_t* field08,
                      uint64_t* field10);

// Forwards the source's data, kind and count to BSNavmesh_GetMatchingEdge_ushort_int together with the target and the addresses of its
// two trailing fields. Returns the callee's result.
int32_t BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle& arThisEdge, KeyedTarget* arRetOtherEdge) {
    int32_t result = BSNavmesh_GetMatchingEdge_ushort_int(arThisEdge.pNavMesh, arThisEdge.usTriangle, arThisEdge.iEdgeIndex, arRetOtherEdge, &arRetOtherEdge->field08,
                                   &arRetOtherEdge->field10);
    return result;
}
}   // namespace ns_BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle

// @f4 0x1424af490  bspathfinding/BSNavmesh.cpp:523
namespace ns_BSNavmesh_GetConnectingEdge {
struct BSNavmeshTriangle {
  unsigned short vertex[3];
  unsigned short neighbor[3];
  float height;
  unsigned flags;
  signed char traversalFlags;
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *begin() const { return static_cast<T *>(data); }
  T &operator[](unsigned index) const { return begin()[index]; }
  T *at(unsigned index) const { return index < size ? &(*this)[index] : 0; }
};
struct BSNavmesh {
  virtual ~BSNavmesh();
  unsigned uiRefCount;
  BSTArray<BSNavmeshVertex> Vertices;
  BSTArray<BSNavmeshTriangle> Triangles;
  BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
  const BSNavmeshEdgeExtraInfo *extraInfo(unsigned short index,
                                          int edge) const {
    if (unsigned(edge) > 2 || !(Triangles[index].flags & (1u << edge)))
      return 0;
    return ExtraEdgeInfo.at(Triangles[index].neighbor[edge]);
  }
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavMesh;
  unsigned short usTriangle;
};

struct BSNavmeshInfoMap {
  virtual ~BSNavmeshInfoMap();
  virtual BSNavmeshInfo *GetNavMeshInfoFixID(unsigned id) = 0;
  virtual BSNavmeshInfo *GetNavmeshInfo(unsigned id) = 0;
};
extern BSNavmeshInfoMap *BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
extern bool BSNavmeshInfo_GetNavMesh(BSNavmeshInfo *, BSNavmesh **);
extern void BSNavmesh_ResolvePortal(BSNavmesh *, unsigned short, int, unsigned short *,
                          unsigned *);

struct NavTraversal {
  static bool neighborAcross(BSNavmesh *fromMesh, unsigned short index,
                             int edge, BSNavmesh *&mesh,
                             unsigned short &neighbor, unsigned &outEdge) {
    bool connected = false;
    const BSNavmeshTriangle *tri =
        index < fromMesh->Triangles.size ? &fromMesh->Triangles[index] : 0;
    if (!tri || tri->neighbor[edge] == 0xffff)
      return false;
    if (tri->flags & (1u << edge)) {
      const BSNavmeshEdgeExtraInfo *connection =
          fromMesh->extraInfo(index, edge);
      if (connection && connection->portal.otherMeshID) {
        BSNavmeshInfo *info =
            BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS->GetNavmeshInfo(connection->portal.otherMeshID);
        BSNavmesh *adjoining;
        if (info && BSNavmeshInfo_GetNavMesh(info, &adjoining)) {
          int otherEdge = connection->portal.edgeIndex;
          unsigned short otherTriangle = connection->portal.triangle;
          unsigned short adjacent = 0xffff;
          unsigned side = ~0u;
          BSNavmesh_ResolvePortal(adjoining, otherTriangle, otherEdge, &adjacent, &side);
          if (adjacent == 0xffff) {
            mesh = fromMesh;
            neighbor = adjacent;
            return false;
          }
          if (adjacent >= adjoining->Triangles.size || side > 2)
            return false;
          mesh = adjoining;
          neighbor = adjacent;
          outEdge = side;
          connected = true;
        }
      }
    } else {
      mesh = fromMesh;
      neighbor = tri->neighbor[edge];
      if (neighbor < fromMesh->Triangles.size) {
        const BSNavmeshTriangle &adjacent = fromMesh->Triangles[neighbor];
        for (int side = 0; side < 3 && !connected; ++side) {
          if (!(adjacent.flags & (1u << side)) &&
              adjacent.neighbor[side] == index) {
            outEdge = side;
            connected = true;
          }
        }
      }
    }
    return connected;
  }
};

bool BSNavmesh_GetConnectingEdge(const BSFastNavmeshTriHandle &arTriangle1, const BSFastNavmeshTriHandle &arTriangle2,
                   unsigned &ariConnectingEdge) {
  ariConnectingEdge = ~0u;
  for (int edge = 0; edge < 3; ++edge) {
    BSNavmesh *pcurrentTargetNavmesh;
    unsigned short currentTargetTriIndex;
    unsigned outEdge;
    if (!NavTraversal::neighborAcross(arTriangle1.pNavMesh, arTriangle1.usTriangle, edge, pcurrentTargetNavmesh,
                                      currentTargetTriIndex, outEdge))
      continue;
    if (pcurrentTargetNavmesh == arTriangle2.pNavMesh && currentTargetTriIndex == arTriangle2.usTriangle) {
      ariConnectingEdge = edge;
      break;
    }
  }
  return ariConnectingEdge != ~0u;
}
}   // namespace ns_BSNavmesh_GetConnectingEdge

// @f4 0x1424af6b0  bspathfinding/BSNavmesh.cpp:547
namespace ns_BSNavmesh_GetEdgeType {
struct BSNavmeshTriangle
{
    uint8_t unknown000[6];
    uint16_t indices[5];
    uint32_t TriangleFlags;
    uint8_t unknown014[4];
};

struct BSNavmesh
{
    uint8_t unknown000[0x28];
    BSNavmeshTriangle* Triangles_pBuffer;
    uint8_t unknown030[0x10];
    int32_t* ExtraEdgeInfo_pBuffer;
};

struct BSFastNavmeshEdgeHandle
{
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
    uint8_t unknown00a[6];
    int32_t iEdgeIndex;
};

int32_t BSNavmesh_GetEdgeType(const BSFastNavmeshEdgeHandle& arEdge)
{
    uint16_t count = arEdge.usTriangle;
    BSNavmeshTriangle* ptriangle = &arEdge.pNavMesh->Triangles_pBuffer[count];
    int32_t index = arEdge.iEdgeIndex;
    if (ptriangle->TriangleFlags & (1u << index))
    {
        uint16_t value = ptriangle->indices[index];
        return arEdge.pNavMesh->ExtraEdgeInfo_pBuffer[value * 3];
    }
    return EIT_INVALID;
}
}   // namespace ns_BSNavmesh_GetEdgeType

// @f4 0x1424af6f0  bspathfinding/BSNavmesh.cpp:558
namespace ns_BSNavmesh_GetDoorPortalForTriangle {

struct BSNavmesh
{
    uint8_t unknown000[0x58];
    BSNavmeshTriangleDoorPortal* DoorPortals_pBuffer;
    uint8_t unknown060[0x8];
    uint32_t DoorPortals_iSize;
    BSNavmeshTriangleDoorPortal* GetDoorPortalForTriangle(uint16_t value);
};

BSNavmeshTriangleDoorPortal* BSNavmesh::GetDoorPortalForTriangle(uint16_t aiTriangleIndex)
{
    uint32_t isize = DoorPortals_iSize;
    BSNavmeshTriangleDoorPortal* pret = 0;
    uint32_t i = 0;
    if (isize != 0)
    {
        do
        {
            if (pret != 0)
                break;
            if (DoorPortals_pBuffer[i].iOwningTriangleIndex == aiTriangleIndex)
                pret = DoorPortals_pBuffer + i;
            ++i;
        } while (i < isize);
    }
    return pret;
}
}   // namespace ns_BSNavmesh_GetDoorPortalForTriangle

// @f4 0x1424af740  bspathfinding/BSNavmesh.cpp:575
namespace ns_BSNavmesh_GetDoorPortalFromArray {
struct BSNavmesh {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t Vertices_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t Triangles_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t ExtraEdgeInfo_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t DoorPortals_pBuffer;
    uint64_t GetDoorPortalFromArray(uint16_t index);
};

uint64_t BSNavmesh::GetDoorPortalFromArray(uint16_t aiDoorPortalIndex)
{
    return (uint64_t)aiDoorPortalIndex * 16 + DoorPortals_pBuffer;
}
}   // namespace ns_BSNavmesh_GetDoorPortalFromArray

// @f4 0x1424af760  bspathfinding/BSNavmesh.cpp:586
namespace ns_BSNavmesh_GetDoorPortalForTriangle_2 {
struct BSNavmeshTriangleDoorPortal
{
    uint8_t unknown000[0x8];
    uint16_t iOwningTriangleIndex;
    uint8_t unknown00a[0x6];
};

struct BSNavmesh
{
    uint8_t unknown000[0x58];
    BSNavmeshTriangleDoorPortal* DoorPortals_pBuffer;
    uint8_t unknown060[0x8];
    uint32_t DoorPortals_iSize;
    BSNavmeshTriangleDoorPortal* GetDoorPortalForTriangle(uint16_t value);
};

BSNavmeshTriangleDoorPortal* BSNavmesh::GetDoorPortalForTriangle(uint16_t aiTriangleIndex)
{
    uint32_t isize = DoorPortals_iSize;
    BSNavmeshTriangleDoorPortal* pret = 0;
    uint32_t i = 0;
    if (isize != 0)
    {
        do
        {
            if (pret != 0)
                break;
            if (DoorPortals_pBuffer[i].iOwningTriangleIndex == aiTriangleIndex)
                pret = DoorPortals_pBuffer + i;
            ++i;
        } while (i < isize);
    }
    return pret;
}
}   // namespace ns_BSNavmesh_GetDoorPortalForTriangle_2

// @f4 0x1424af7b0  bspathfinding/BSNavmesh.cpp:603
namespace ns_BSNavmesh_GetDoorPortalFromArray_2 {
struct BSNavmesh {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t Vertices_pBuffer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t Triangles_pBuffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t ExtraEdgeInfo_pBuffer;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t DoorPortals_pBuffer;
    uint64_t GetDoorPortalFromArray(uint16_t index);
};

uint64_t BSNavmesh::GetDoorPortalFromArray(uint16_t aiDoorPortalIndex)
{
    return (uint64_t)aiDoorPortalIndex * 16 + DoorPortals_pBuffer;
}
}   // namespace ns_BSNavmesh_GetDoorPortalFromArray_2

// @f4 0x1424af7d0  bspathfinding/BSNavmesh.cpp:612
namespace ns_BSNavmesh_GetDoorPortalArrayIndex {
struct BSNavmeshTriangleDoorPortal
{
    uint8_t unknown000[0x8];
    uint16_t iOwningTriangleIndex;
    uint8_t unknown00a[0x6];
};

struct BSNavmesh
{
    uint8_t unknown000[0x58];
    BSNavmeshTriangleDoorPortal* DoorPortals_pBuffer;
    uint8_t unknown060[0x8];
    uint32_t DoorPortals_iSize;
    int32_t GetDoorPortalArrayIndex(uint16_t value);
};

int32_t BSNavmesh::GetDoorPortalArrayIndex(uint16_t aiTriangleIndex)
{
    int64_t count = DoorPortals_iSize;
    uint32_t i = 0;
    int64_t position = 0;
    if (count > 0)
    {
        BSNavmeshTriangleDoorPortal* item = DoorPortals_pBuffer;
        do
        {
            if (item->iOwningTriangleIndex == aiTriangleIndex)
                return i;
            ++position;
            ++i;
            ++item;
        } while (position < count);
    }
    return -1;
}
}   // namespace ns_BSNavmesh_GetDoorPortalArrayIndex

// @f4 0x1424af810  bspathfinding/BSNavmesh.cpp:3897
namespace ns_BSNavmesh_Write {
class BSPathingStreamWrite {
public:
    virtual ~BSPathingStreamWrite();
    virtual bool WriteBytes(const void*, uint32_t) = 0;
    virtual bool WriteByte(uint8_t) = 0;
    virtual bool WriteShort(uint16_t) = 0;
    virtual bool WriteInt(uint32_t) = 0;
    virtual bool WriteVersion(uint32_t) = 0;
};

class BSPathingCell {
public:
    virtual ~BSPathingCell();
    virtual uint32_t GetType() const = 0;
    virtual void Write(BSPathingStreamWrite&) = 0;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

struct BSTDefaultScatterTable;
template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap {
    uint64_t scatterTable[6];
};
class BSPathingStream {
public:
    template <class T>
    class Trait {
    public:
        static bool Write(BSPathingStreamWrite&, const T&);
    };
};

class BSNavmeshVertex {
    float position[3];
public:
    void Write(BSPathingStreamWrite&) const;
};
class BSNavmeshTriangle {
    uint32_t triangleData[6];
public:
    void Write(BSPathingStreamWrite&) const;
};
class BSNavmeshEdgeExtraInfo {
    uint32_t extraInfo[3];
public:
    void Write(BSPathingStreamWrite&) const;
};
class BSNavmeshTriangleDoorPortal {
    uint64_t portalData[2];
public:
    void Write(BSPathingStreamWrite&) const;
};
class BSNavmeshCoverEdge {
    uint16_t edgeData[4];
public:
    void Write(BSPathingStreamWrite&) const;
};
class BSNavmeshGrid {
    uint64_t gridData[34];
public:
    void Write(BSPathingStreamWrite&);
};

class BSNavmesh {
    uint64_t baseData[2];
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    BSTArray<BSNavmeshTriangleDoorPortal> DoorPortals;
    uint64_t ClosedDoors[3];
    BSTArray<BSNavmeshCoverEdge> CoverArray;
    BSTHashMap<uint16_t, uint16_t> CoverMap;
    BSNavmeshGrid grid;
    BSPathingCell* spParentCell;
    uint64_t pNavmeshInfo;
    BSTArray<BSNavmeshWaypoint> WaypointsA;
public:
    void Write(BSPathingStreamWrite&);
};

template <class T>
static void WriteArray(BSPathingStreamWrite& stream, const BSTArray<T>& array)
{
    const uint32_t count = array.size;
    stream.WriteInt(count);
    for (uint32_t i = 0; i < count; ++i) {
        array[i].Write(stream);
    }
}

// src: PC_PDB_2019 0x1424af810
void BSNavmesh::Write(BSPathingStreamWrite& aStream)
{
    aStream.WriteVersion(15);
    if (spParentCell) {
        const uint32_t extensionType = spParentCell->GetType();
        aStream.WriteInt(extensionType);
        spParentCell->Write(aStream);
    } else {
        aStream.WriteInt(0);
    }
    WriteArray(aStream, Vertices);
    WriteArray(aStream, Triangles);
    WriteArray(aStream, ExtraEdgeInfo);
    WriteArray(aStream, DoorPortals);
    WriteArray(aStream, CoverArray);
    BSPathingStream::Trait<BSTHashMap<uint16_t, uint16_t>>::Write(aStream, CoverMap);
    BSPathingStream::Trait<BSTArray<BSNavmeshWaypoint>>::Write(aStream, WaypointsA);
    grid.Write(aStream);
}
}   // namespace ns_BSNavmesh_Write

// @f4 0x1424afd40  bspathfinding/BSNavmesh.cpp:3991
namespace ns_BSNavmesh_FixupNumericIDs {
void BSNavmeshEdgeExtraInfo_FixupNumericID(void* pChild, void* pContext);
void BSNavmeshTriangleDoorPortal_FixupNumericID(void* pChild, void* pContext);

// An entry of the first visited block; the visit is handed its second word.  src: reasoned name
struct ChildA
{
    uint32_t eType;     // 0x00
    uint8_t Portal[0x08];  // 0x04
};

// An entry of the second visited block; the visited object is its first member.  src: reasoned name
struct ChildB
{
    void* spDoor;        // 0x00
    uint8_t m_uiUnk08[0x08];  // 0x08
};

// The object refreshed before the child blocks are visited.  src: reasoned name
class BSPathingCell
{
public:
    virtual void Unknown00();
    virtual void GetType();
    virtual void Write();
    virtual void Read();
    virtual void Refresh();  // 0x20
};

// Two child blocks and the context that visits them.  src: reasoned name
struct BSNavmesh
{
    uint8_t m_uiUnk000[0x40];
    ChildA* ExtraEdgeInfo_pBuffer;    // 0x40
    uint8_t m_uiUnk048[0x08];
    uint32_t ExtraEdgeInfo_iSize;     // 0x50
    ChildB* DoorPortals_pBuffer;    // 0x58
    uint8_t m_uiUnk060[0x08];
    uint32_t DoorPortals_iSize;     // 0x68
    uint8_t m_uiUnk06C[0x1E0 - 0x6C];
    BSPathingCell* spParentCell;  // 0x1E0
};

// Visits every child of both blocks with the given context.  src: reasoned name
void VisitChildren(BSNavmesh* pContainer, void* aVisitor)
{
    pContainer->spParentCell->Refresh();

    ChildA*& pChildrenA = pContainer->ExtraEdgeInfo_pBuffer;
    uint32_t uiCountA = pContainer->ExtraEdgeInfo_iSize;
    for (uint32_t i = 0; i < uiCountA; ++i)
        BSNavmeshEdgeExtraInfo_FixupNumericID(&pChildrenA[i], aVisitor);

    ChildB*& pChildrenB = pContainer->DoorPortals_pBuffer;
    uint32_t uiCountB = pContainer->DoorPortals_iSize;
    for (uint32_t i = 0; i < uiCountB; ++i)
        BSNavmeshTriangleDoorPortal_FixupNumericID(&pChildrenB[i], aVisitor);
}
}   // namespace ns_BSNavmesh_FixupNumericIDs

// @f4 0x1424aff70  bspathfinding/BSNavmesh.cpp:2135
namespace ns_BSNavmesh_HasPortalTriangles {
struct BSNavmeshVertex;

struct BSNavmeshTriangle
{
    uint16_t Vertices[3];
    uint16_t Triangles[3];
    float fHeight;
    uint32_t TriangleFlags;
    uint8_t ucTraversalFlags;
};

struct BSNavmeshTriangleEdgePortal
{
    uint32_t OtherMeshID;
    uint16_t sTriangle;
    uint8_t EdgeIndex;
};

enum EDGE_EXTRA_INFO_TYPE : int;

struct BSNavmeshEdgeExtraInfo
{
    EDGE_EXTRA_INFO_TYPE eType;
    BSNavmeshTriangleEdgePortal Portal;
};

class BSNavmeshInfo
{
public:
    uint32_t NavMeshID;
};

class BSNavmesh;
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    bool HasPortalTriangles(BSNavmeshInfo const& arTargetNavmeshInfo);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator> ExtraEdgeInfo;
};

// src: PC_PDB_2019 0x1424aff70
bool BSNavmesh::HasPortalTriangles(BSNavmeshInfo const& arTargetNavmeshInfo)
{
    const auto GetEdgeType = [](const BSFastNavmeshEdgeHandle& handle) -> EDGE_EXTRA_INFO_TYPE
    {
        const BSNavmesh* mesh = handle.pNavMesh;
        const BSNavmeshTriangle& triangle = static_cast<const BSNavmeshTriangle*>(mesh->Triangles.data)[handle.usTriangle];
        const int edge = handle.iEdgeIndex;
        if (triangle.TriangleFlags & (1u << edge))
            return static_cast<const BSNavmeshEdgeExtraInfo*>(mesh->ExtraEdgeInfo.data)[triangle.Triangles[edge]].eType;
        return static_cast<EDGE_EXTRA_INFO_TYPE>(-1);
    };

    const auto LookupEdge = [this](uint16_t triangleIndex, int edge, const BSNavmeshTriangle& triangle)
        -> const BSNavmeshEdgeExtraInfo*
    {
        const BSNavmeshTriangle* triangles = static_cast<const BSNavmeshTriangle*>(Triangles.data);
        const BSNavmeshEdgeExtraInfo* extraEdges = static_cast<const BSNavmeshEdgeExtraInfo*>(ExtraEdgeInfo.data);
        const BSNavmeshEdgeExtraInfo* extraEdge = 0;
        if (static_cast<unsigned int>(edge) <= 2 && (triangle.TriangleFlags & (1u << static_cast<unsigned int>(edge))))
        {
            // Q14: Keep the portal index lookup separate from the flag test.
            const uint32_t index = triangles[triangleIndex].Triangles[edge];
            if (index < ExtraEdgeInfo.size)
                extraEdge = &extraEdges[index];
        }
        return extraEdge;
    };

    const int triangleCount = static_cast<uint16_t>(Triangles.size);
    const uint32_t targetNavmeshID = arTargetNavmeshInfo.NavMeshID;
    bool bresult = false;
    BSFastNavmeshEdgeHandle handle;
    handle.pNavMesh = this;
    for (uint16_t triangleIndex = 0; triangleIndex < triangleCount && !bresult; ++triangleIndex)
    {
        handle.usTriangle = triangleIndex;
        for (int edge = 0; edge < 3 && !bresult; ++edge)
        {
            handle.iEdgeIndex = edge;
            if (GetEdgeType(handle) != EIT_INVALID)
            {
                const BSNavmeshTriangle* triangles = static_cast<const BSNavmeshTriangle*>(Triangles.data);
                const BSNavmeshTriangle& triangle = triangles[triangleIndex];
                const BSNavmeshEdgeExtraInfo* extraEdge = LookupEdge(triangleIndex, edge, triangle);
                // A portal edge with extra data is expected to reference a valid record.
                bresult = extraEdge->Portal.OtherMeshID == targetNavmeshID;
            }
        }
    }
    return bresult;
}
}   // namespace ns_BSNavmesh_HasPortalTriangles

// @f4 0x1424b0090  bspathfinding/BSNavmesh.cpp:993
namespace ns_BSNavmesh_GetVerticesForTriangles {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(pBuffer)[index]; }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        T* slot = static_cast<T*>(pBuffer) + index;
        if (slot) {
            *slot = item;
        }
    }
};


// The triangles of a BSNavmesh, on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_TriangleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSNavmeshTriangle& operator[](uint32_t index) { return static_cast<BSNavmeshTriangle*>(data)[index]; }
};

// A navigation mesh.  src: PC_PDB_2019 BSNavmesh
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void GetVerticesForTriangles(const BSScrapArray<uint16_t>& arTrianglesList, BSScrapArray<uint16_t>& arReturnVertexArray);

    uint32_t uiRefCount;
    uint64_t Vertices;
    uint64_t unk18;
    uint64_t unk20;
    Unknown_TriangleArray Triangles;
};

// src: PC_PDB_2019 0x1424b0090
// Collects the vertices of the listed triangles, each vertex once.
void BSNavmesh::GetVerticesForTriangles(const BSScrapArray<uint16_t>& arTrianglesList, BSScrapArray<uint16_t>& arReturnVertexArray)
{
    uint32_t count = arTrianglesList.size;
    for (uint32_t i = 0; i < count; ++i) {
        BSNavmeshTriangle& triangle = Triangles[arTrianglesList[i]];
        for (uint32_t j = 0; j < 3; ++j) {
            uint16_t vertex = triangle.Vertices[j];
            if (arReturnVertexArray.GetItemIndex(vertex) == (uint32_t)-1) {
                arReturnVertexArray.Add(vertex);
            }
        }
    }
}
}   // namespace ns_BSNavmesh_GetVerticesForTriangles

// @f4 0x1424b01e0  bspathfinding/BSNavmesh.cpp:1014
namespace ns_BSNavmesh_GetExtraEdgeInfoForTriangles {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class Unknown_ScrapAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

// A BSTArray on the scrap heap.  src: PC_PDB_2019 0x1424b01e0 (BSScrapArray)
template <class T>
class BSScrapArray : public Unknown_ScrapAllocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(pBuffer)[index]; }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        new (static_cast<T*>(pBuffer) + index) T(item);
    }
};


// A BSTArray of triangles on the heap allocator.
class Unknown_TriangleArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSNavmeshTriangle& operator[](uint32_t index) { return static_cast<BSNavmeshTriangle*>(data)[index]; }
};

// A navigation mesh.  src: PC_PDB_2019 0x1424b01e0 (class layout)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void GetExtraEdgeInfoForTriangles(const BSScrapArray<uint16_t>& arTrianglesList, BSScrapArray<uint16_t>& arReturnInfoArray);

    uint32_t uiRefCount;
    BSTArrayHeapAllocator Vertices;
    uint32_t Vertices_iSize;
    Unknown_TriangleArray Triangles;
};

// src: PC_PDB_2019 0x1424b01e0
void BSNavmesh::GetExtraEdgeInfoForTriangles(const BSScrapArray<uint16_t>& arTrianglesList, BSScrapArray<uint16_t>& arReturnInfoArray)
{
    for (uint32_t i = 0; i < arTrianglesList.size; ++i) {
        BSNavmeshTriangle& ptri = Triangles[arTrianglesList[i]];
        for (uint32_t edge = 0; edge < 3; ++edge) {
            if (ptri.TriangleFlags & (1 << edge)) {
                uint16_t edgeInfo = ptri.Triangles[edge];
                arReturnInfoArray.Add(edgeInfo);
            }
        }
    }
}
}   // namespace ns_BSNavmesh_GetExtraEdgeInfoForTriangles

// @f4 0x1424b0310  bspathfinding/BSNavmesh.cpp:1033
namespace ns_BSNavmesh_FlipTriangle {
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
};

extern unsigned NAVMESH_COVER_HAS_COVER_MASK_BSNavmesh;

class BSNavmesh;
struct TriangleLocation {
    BSNavmesh *mesh;
    unsigned short triangle;
};
struct EdgeLocation {
    TriangleLocation location;
    int index;
};
class BSNavmesh {
  public:
    virtual ~BSNavmesh();
    virtual unsigned QNavmeshID() const = 0;
    unsigned uiRefCount;
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    BSTArray<BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    bool GetMatchingEdge(unsigned short, int, BSNavmesh *&, unsigned short &, int &);
    unsigned short GetCoverIndexForEdge(unsigned short, int);
    void RemoveCoverFromTriangle(unsigned short);
    void AddCoverToEdge(unsigned short, int, unsigned short);
    BSNavmeshEdgeExtraInfo *FindOtherEdge(unsigned short aiTriIndex, int edge) {
        EdgeLocation otherEdge;
        GetMatchingEdge(aiTriIndex, edge, otherEdge.location.mesh, otherEdge.location.triangle,
                      otherEdge.index);
        if (!otherEdge.location.mesh || static_cast<unsigned>(otherEdge.index) > 2)
            return 0;
        if (!(otherEdge.location.mesh->Triangles[otherEdge.location.triangle].TriangleFlags &
              (1u << otherEdge.index)))
            return 0;
        unsigned index = otherEdge.location.mesh->Triangles[otherEdge.location.triangle]
                             .Triangles[otherEdge.index];
        return index < otherEdge.location.mesh->ExtraEdgeInfo.size
                   ? &otherEdge.location.mesh->ExtraEdgeInfo[index]
                   : 0;
    }
    void FlipTriangle(unsigned short aiTriIndex);
};

// src: PC_PDB_2019 0x1424b0310
void BSNavmesh::FlipTriangle(unsigned short aiTriIndex) {
    BSNavmeshTriangle &tri = Triangles[aiTriIndex];
    unsigned short vertex = tri.Vertices[1];
    tri.Vertices[1] = tri.Vertices[0];
    tri.Vertices[0] = vertex;
    bool first = (tri.TriangleFlags & 1) != 0;
    bool second = (tri.TriangleFlags & 2) != 0;
    if (first) {
        BSNavmeshEdgeExtraInfo *info = FindOtherEdge(aiTriIndex, 0);
        if (info) {
            info->portal.otherMeshID = QNavmeshID();
            info->portal.triangle = aiTriIndex;
            info->portal.edgeIndex = 1;
        }
    }
    if (second) {
        BSNavmeshEdgeExtraInfo *info = FindOtherEdge(aiTriIndex, 1);
        if (info) {
            info->portal.otherMeshID = QNavmeshID();
            info->portal.triangle = aiTriIndex;
            info->portal.edgeIndex = 0;
        }
    }
    unsigned short other = tri.Triangles[1];
    tri.Triangles[1] = tri.Triangles[0];
    if (first)
        tri.TriangleFlags |= 2;
    else
        tri.TriangleFlags &= ~2u;
    tri.Triangles[0] = other;
    if (second)
        tri.TriangleFlags |= 1;
    else
        tri.TriangleFlags &= ~1u;
    if ((tri.TriangleFlags & NAVMESH_COVER_HAS_COVER_MASK_BSNavmesh) > 0u) {
        unsigned short uscoverEdgeIndexArray[3];
        uscoverEdgeIndexArray[0] = GetCoverIndexForEdge(aiTriIndex, 0);
        uscoverEdgeIndexArray[1] = GetCoverIndexForEdge(aiTriIndex, 1);
        uscoverEdgeIndexArray[2] = GetCoverIndexForEdge(aiTriIndex, 2);
        RemoveCoverFromTriangle(aiTriIndex);
        for (unsigned i = 0; i < 3; ++i) {
            if (uscoverEdgeIndexArray[i] != 0xffff)
                AddCoverToEdge(aiTriIndex, i < 2 ? !i : i, uscoverEdgeIndexArray[i]);
        }
    }
}
}   // namespace ns_BSNavmesh_FlipTriangle

// @f4 0x1424b0830  bspathfinding/BSNavmesh.cpp:1154
namespace ns_BSNavmesh_ComputeGeometricBounds {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
};

struct BSNavmeshVertex {
    NiPoint3 location;
};
struct BSNavmeshTriangle {
    unsigned short vertices[3];
    unsigned short triangles[3];
    unsigned short extraInfo;
    unsigned short flags;
    unsigned char pad[8];
};

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(data)[i]; }
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
};


class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
    unsigned int GetTriangleCount() const { return Triangles.size; }
    const BSNavmeshTriangle& GetTriangle(unsigned short aTriangle) const { return Triangles[aTriangle]; }
    const NiPoint3& GetVertexLocation(unsigned short aVertex) const { return Vertices[aVertex].location; }
    bool ComputeGeometricBounds(NiPoint3& arRetMin, NiPoint3& arRetMax);
};

// src: PC_PDB_2019 0x1424b0830
bool BSNavmesh::ComputeGeometricBounds(NiPoint3& arRetMin, NiPoint3& arRetMax) {
    if (GetTriangleCount()) {
        NiPoint3 max = GetVertexLocation(GetTriangle(0).vertices[0]);
        NiPoint3 min = max;
        for (unsigned int uitriIndex = 0; uitriIndex < GetTriangleCount(); ++uitriIndex) {
            const BSNavmeshTriangle& tri = GetTriangle((unsigned short)uitriIndex);
            for (int j = 0; j < 3; ++j) {
                NiPoint3 v = GetVertexLocation(tri.vertices[j]);
                if (!(v.x >= min.x)) min.x = v.x;
                if (!(v.y >= min.y)) min.y = v.y;
                if (!(v.z >= min.z)) min.z = v.z;
                if (v.x > max.x) max.x = v.x;
                if (v.y > max.y) max.y = v.y;
                if (v.z > max.z) max.z = v.z;
            }
        }
        arRetMin = min;
        arRetMax = max;
        return true;
    }
    return false;
}
}   // namespace ns_BSNavmesh_ComputeGeometricBounds

// @f4 0x1424b1d30  bspathfinding/BSNavmesh.cpp:1973
namespace ns_BSNavmesh_GetNormal {
extern "C" const __m128 DirectX_g_XMMask3;  // Mask for the three spatial lanes.
extern "C" const __m128 DirectX_g_XMInfinity;  // Positive infinity in every lane.

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3 operator-(const NiPoint3& other) const
    {
        return NiPoint3(x - other.x, y - other.y, z - other.z);
    }

    NiPoint3& operator-=(const NiPoint3& other)
    {
        z -= other.z;
        y -= other.y;
        x -= other.x;
        return *this;
    }

    float x, y, z;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    explicit NiPoint3A(const NiPoint3& point) : NiPoint3(point) {}

    NiPoint3A Cross(const NiPoint3A& other) const
    {
        const __m128 right = _mm_load_ps(&other.x);
        const __m128 left = _mm_load_ps(&x);
        const __m128 leftYZX = _mm_shuffle_ps(left, left, _MM_SHUFFLE(3, 0, 2, 1));
        const __m128 rightZXY = _mm_shuffle_ps(right, right, _MM_SHUFFLE(3, 1, 0, 2));
        const __m128 leftProduct = _mm_mul_ps(leftYZX, rightZXY);
        const __m128 leftZXY = _mm_shuffle_ps(leftYZX, leftYZX, _MM_SHUFFLE(3, 0, 2, 1));
        const __m128 rightYZX = _mm_shuffle_ps(rightZXY, rightZXY, _MM_SHUFFLE(3, 1, 0, 2));
        const __m128 cross = _mm_sub_ps(leftProduct, _mm_mul_ps(leftZXY, rightYZX));
        return NiPoint3A(_mm_and_ps(cross, DirectX_g_XMMask3));
    }

    void Unitize()
    {
        const __m128 vector = _mm_load_ps(&x);
        const __m128 length = _mm_sqrt_ps(DirectX::XMVector3Dot(vector, vector));
        const __m128 normal = _mm_div_ps(vector, length);
        const __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
        const __m128 finite = _mm_cmpneq_ps(length, DirectX_g_XMInfinity);
        _mm_store_ps(&x, _mm_and_ps(_mm_and_ps(normal, nonzero), finite));
    }

private:
    explicit NiPoint3A(__m128 value)
    {
        _mm_store_ps(&x, value);
    }
    float w;
};

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t adjacentTriangles[3];
    float height;
    uint32_t edgeFlags;
    uint8_t flags;
};

struct BSNavmeshVertex : NiPoint3 {};


class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    NiPoint3 GetNormal(uint16_t triangleIndex) const;

private:
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// src: PC_PDB_2019 0x1424b1d30
NiPoint3 BSNavmesh::GetNormal(uint16_t apTriangle) const
{
    const BSNavmeshVertex* points = static_cast<const BSNavmeshVertex*>(Vertices.data);
    const BSNavmeshTriangle* triangleData = static_cast<const BSNavmeshTriangle*>(Triangles.data);
    const BSNavmeshTriangle& triangle = triangleData[apTriangle];
    const BSNavmeshVertex& origin = points[triangle.vertices[0]];
    const NiPoint3 second = points[triangle.vertices[1]];
    const BSNavmeshVertex& third = points[triangle.vertices[2]];
    NiPoint3A edge1(second);
    edge1 -= origin;
    const NiPoint3A edge2(third - origin);
    NiPoint3A normal = edge1.Cross(edge2);
    normal.Unitize();
    return normal;
}
}   // namespace ns_BSNavmesh_GetNormal

// @f4 0x1424b1e70  bspathfinding/BSNavmesh.cpp:1988
namespace ns_BSNavmesh_GetCircumCenter {

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t edges[3];
    float height;
    uint32_t traversalFlags;
    uint8_t flags;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};


class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
    NiPoint3 GetCircumCenter(uint16_t triangleIndex) const;

private:
    BSTArray<NiPoint3> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
};

// src: PC_PDB_2019 0x1424b1e70
NiPoint3 BSNavmesh::GetCircumCenter(uint16_t apTriangle) const
{
    const BSNavmeshTriangle& triangle = Triangles[apTriangle];
    const NiPoint3 a = Vertices[triangle.vertices[0]];
    const NiPoint3 b = Vertices[triangle.vertices[1]];
    const NiPoint3 c = Vertices[triangle.vertices[2]];
    const float xdo = b.x - a.x;
    const float ydo = b.y - a.y;
    const float xao = c.x - a.x;
    const float yao = c.y - a.y;
    const float a2 = ydo * ydo + xdo * xdo;
    const float b2 = yao * yao + xao * xao;
    const float reciprocal = 0.5f / (yao * xdo - xao * ydo);
    float z = c.z;
    if (a.z >= b.z && a.z >= c.z)
        z = a.z;
    else if (b.z >= c.z)
        z = b.z;
    return NiPoint3(a.x - (b2 * ydo - a2 * yao) * reciprocal,
        (b2 * xdo - a2 * xao) * reciprocal + a.y, z);
}
}   // namespace ns_BSNavmesh_GetCircumCenter

// @f4 0x1424b2010  bspathfinding/BSNavmesh.cpp:2038
namespace ns_BSNavmesh_GetCircumCenter2D {
class NiPoint3 {
public:
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    float x;
    float y;
    float z;
};

struct BSNavmeshVertex {
    NiPoint3 location;
};

struct BSNavmeshTriangle {
    uint16_t vertexIndices[3];
    uint8_t remainingFields[18];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    void GetCircumCenter2D(unsigned short triangleIndex, NiPoint3& center) const;

private:
    uint32_t uiRefCount;
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;
};

// src: PC_PDB_2019 0x1424b2010
void BSNavmesh::GetCircumCenter2D(unsigned short apTriangle, NiPoint3& aOut) const {
    const BSNavmeshTriangle& triangle = Triangles[apTriangle];
    const NiPoint3 first = Vertices[triangle.vertexIndices[0]].location;
    const NiPoint3 p1 = Vertices[triangle.vertexIndices[1]].location;
    const NiPoint3 p2 = Vertices[triangle.vertexIndices[2]].location;

    const float dx1 = p1.x - first.x;
    const float dy1 = p1.y - first.y;
    const float xao = p2.x - first.x;
    const float yao = p2.y - first.y;
    const float a2 = dy1 * dy1 + dx1 * dx1;
    const float length2Squared = yao * yao + xao * xao;

    aOut.z = 0.0f;
    const float determinant = yao * dx1 - xao * dy1;
    const float scale = 0.5f / determinant;
    const float xNumerator = length2Squared * dy1 - a2 * yao;
    const float yNumerator = length2Squared * dx1 - a2 * xao;
    aOut.x = first.x - xNumerator * scale;
    aOut.y = yNumerator * scale + first.y;
}
}   // namespace ns_BSNavmesh_GetCircumCenter2D

// @f4 0x1424b26b0  bspathfinding/BSNavmesh.cpp:1591
namespace ns_BSNavmesh_FindTriangleForLocation {
class BSNavmesh;
struct Holder {
    uint64_t pad00;
    uint8_t member[8];   // 08
};
extern Holder* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
uint16_t BSNavmesh_FindTriangleForLocation_float(void* a, void* b, void* c, void* out);

uint16_t BSNavmesh_FindTriangleForLocation(void* a, void* arLocation)
{
    uint64_t out;
    return BSNavmesh_FindTriangleForLocation_float(a, arLocation, BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->member, &out);
}
}   // namespace ns_BSNavmesh_FindTriangleForLocation

// @f4 0x1424b26e0  bspathfinding/BSNavmesh.cpp:1657
void BSNavmesh_FindTriangleForLocation_float(void* apA, void* apB, void* apC, void* apOut);

void BSNavmesh_FindTriangleForLocation_FindTriangleForLocationFilter(void* apA, void* arLocation, void* arFilter)
{
	char fignoreZDiff[8];
	BSNavmesh_FindTriangleForLocation_float(apA, arLocation, arFilter, fignoreZDiff);
}

// @f4 0x1424b2890  bspathfinding/BSNavmesh.cpp:1670
namespace ns_BSNavmesh_FindClosestTriangleForLocation {
extern unsigned __int64 BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
void BSNavmesh_FindClosestTriangleForLocation_FindTriangleForLocationFilter(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSNavmesh_FindClosestTriangleForLocation(unsigned __int64 auiArg0, unsigned __int64 arLocation, unsigned __int64 arRetTriIndex, unsigned __int64 arbRetOnTriangle, unsigned __int64 apfClosestZ)
{
	BSNavmesh_FindClosestTriangleForLocation_FindTriangleForLocationFilter(auiArg0, arLocation, BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS + 8, arRetTriIndex, arbRetOnTriangle, apfClosestZ);
}
}   // namespace ns_BSNavmesh_FindClosestTriangleForLocation

// @f4 0x1424b3120  bspathfinding/BSNavmesh.cpp:2159
namespace ns_BSNavmesh_IsPointInsideNavmesh {
class BSNavmesh;
// The global owner of the queried object.  src: reasoned name
extern "C" void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

// Queries the object for its identifier.  src: reasoned name
extern "C" unsigned short BSNavmesh_FindTriangleForLocation_float(void* a1, void* a2, void* a3, void* aOut);

// Reports whether the object has a valid identifier.
// src: reasoned name
bool BSNavmesh_IsPointInsideNavmesh(BSNavmesh* self, void* arPoint)
{
    unsigned short local;
    unsigned short id = BSNavmesh_FindTriangleForLocation_float(self, arPoint, (char*)BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS + 8, &local);
    return id != 0xFFFF;
}
}   // namespace ns_BSNavmesh_IsPointInsideNavmesh

// @f4 0x1424b3150  bspathfinding/BSNavmesh.cpp:2169
namespace ns_BSNavmesh_IsPointInsideNavmesh_FindTriangleForLocationFilter {
class BSNavmesh;
uint16_t BSNavmesh_FindTriangleForLocation_float(void* a, void* b, void* c, void* out);

bool BSNavmesh_IsPointInsideNavmesh_FindTriangleForLocationFilter(BSNavmesh* a, void* arPoint, void* arFilter)
{
    uint64_t out;
    return BSNavmesh_FindTriangleForLocation_float(a, arPoint, arFilter, &out) != 0xffff;
}
}   // namespace ns_BSNavmesh_IsPointInsideNavmesh_FindTriangleForLocationFilter

// @f4 0x1424b3180  bspathfinding/BSNavmesh.cpp:2270
extern unsigned __int64 BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
void BSNavmesh_IsPointInsideTriangle_FindTriangleForLocationFilter(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSNavmesh_IsPointInsideTriangle(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	BSNavmesh_IsPointInsideTriangle_FindTriangleForLocationFilter(auiArg0, auiArg1, auiArg2, BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS + 8, auiArg3);
}

// @f4 0x1424b31b0  bspathfinding/BSNavmesh.cpp:2282
namespace ns_BSNavmesh_IsPointInsideTriangle_FindTriangleForLocationFilter {
// src: PC_PDB_2019 0x1424b31b0

class NiPoint3 {
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
	NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct BSNavmeshTriangle {
	unsigned short Vertex0;
	unsigned short Vertex1;
	unsigned short Vertex2;
	unsigned short Triangle0;
	unsigned short Triangle1;
	unsigned short Triangle2;
	float fHeight;
	unsigned int TriangleFlags;
	unsigned char ucTraversalFlags;
};

struct NavVertexAllocator {
	NiPoint3* data;
	unsigned int capacity;
};

struct NavVertexArray : NavVertexAllocator {
	unsigned int iSize;
};

struct NavTriangleAllocator {
	BSNavmeshTriangle* data;
	unsigned int capacity;
};

struct NavTriangleArray : NavTriangleAllocator {
	unsigned int iSize;
};

class BSNavmesh;

class FindTriangleForLocationFilter {
public:
	virtual void Reserved00();
	virtual bool IsValidTri(const NiPoint3& arLocation, const BSNavmesh& arNavmesh, unsigned short asTriangleIndex, const NiPoint3& arAdjusted);
};

class BSNavmeshMath {
public:
	static bool IsPointInsideTriangle(const NiPoint3& arP0, const NiPoint3& arP1, const NiPoint3& arP2,
	                                  const NiPoint3& arPoint, float& arfRetZDiff, float afEpsilon0, float afEpsilon1);
};

class BSNavmesh {
public:
	void* vtable;
	int uiRefCount;
	NavVertexArray Vertices;
	NavTriangleArray Triangles;

	bool IsPointInsideTriangle(unsigned short asTriangleIndex, const NiPoint3& arLocation,
	                           FindTriangleForLocationFilter& arFilter, float& arfRetZDiff) const;
};

bool BSNavmesh::IsPointInsideTriangle(unsigned short asTriangleIndex, const NiPoint3& arLocation,
                                      FindTriangleForLocationFilter& arFilter, float& arfRetZDiff) const
{
	const BSNavmeshTriangle& kTriangle = Triangles.data[asTriangleIndex];
	unsigned short usV0 = kTriangle.Vertex0;
	unsigned short usvertIndex1 = kTriangle.Vertex1;
	unsigned short usV2 = kTriangle.Vertex2;
	NiPoint3 V0 = Vertices.data[usV0];
	NiPoint3 V1 = Vertices.data[usvertIndex1];
	NiPoint3 V2 = Vertices.data[usV2];
	float fdistanceFromTriBase = FLT_MAX;
	bool bret = false;
	if (BSNavmeshMath::IsPointInsideTriangle(V0, V1, V2, arLocation, fdistanceFromTriBase, FLT_MAX, FLT_MAX)) {
		float fRetZDiff;
		if (fdistanceFromTriBase > kTriangle.fHeight) {
			fRetZDiff = fdistanceFromTriBase - kTriangle.fHeight;
		} else {
			fRetZDiff = 0.0f;
			if (!(fdistanceFromTriBase >= 0.0f)) {
				fRetZDiff = fdistanceFromTriBase;
			}
		}
		arfRetZDiff = fRetZDiff;
		NiPoint3 pointOnTri;
		pointOnTri.x = arLocation.x;
		pointOnTri.y = arLocation.y;
		pointOnTri.z = arLocation.z - fdistanceFromTriBase;
		bret = arFilter.IsValidTri(arLocation, *this, asTriangleIndex, pointOnTri);
	}
	return bret;
}
}   // namespace ns_BSNavmesh_IsPointInsideTriangle_FindTriangleForLocationFilter

// @f4 0x1424b34d0  bspathfinding/BSNavmesh.cpp:2374
namespace ns_BSNavmesh_ComputeNavMeshZForLocation {
class BSNavmesh;
struct FindTriangleForLocationFilterCheckDeltaZ {
  virtual void Check();
  float fMaxDistAbove;
  float fMaxDistBelow;
};

void BSNavmesh_ComputeNavMeshZForLocation_FindTriangleForLocationFilter(void *object, void *location,
                   FindTriangleForLocationFilterCheckDeltaZ *filter,
                   void *extra);

void BSNavmesh_ComputeNavMeshZForLocation(void *object, void *arLocation, float afMaxZdistAbove, float afMaxZdistBelow,
                   void *arfRetZCoord) {
  FindTriangleForLocationFilterCheckDeltaZ checkZDelta;
  checkZDelta.fMaxDistAbove = afMaxZdistAbove;
  checkZDelta.fMaxDistBelow = afMaxZdistBelow;
  BSNavmesh_ComputeNavMeshZForLocation_FindTriangleForLocationFilter(object, arLocation, &checkZDelta, arfRetZCoord);
}
}   // namespace ns_BSNavmesh_ComputeNavMeshZForLocation

// @f4 0x1424b3510  bspathfinding/BSNavmesh.cpp:2386
namespace ns_BSNavmesh_ComputeNavMeshZForLocation_FindTriangleForLocationFilter {

// One triangle of the mesh: the indices of its three corners.
struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t unk06;
    uint32_t unk08;
    float fHeight;
    uint64_t unk10;
};

// A BSTArray of triangle indices on the heap allocator.
struct TriangleIndexArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The spatial lookup that returns the triangles near a point.
struct BSNavmeshGrid {
    void* unk00;
};

// A triangle mesh with a lookup grid.
struct BSNavmesh {
    void* unk00;
    void* unk08;
    NiPoint3* Vertices_pBuffer;
    void* unk18;
    void* unk20;
    BSNavmeshTriangle* Triangles_pBuffer;
    char unk30[0xD0 - 0x30];
    BSNavmeshGrid MeshGrid;
};

// Decides whether a hit on a triangle is accepted.
class FindTriangleForLocationFilter {
public:
    virtual void Unk_00();
    virtual bool IsValidTri(const NiPoint3* point, BSNavmesh* mesh, uint16_t triangle, NiPoint3* hitPoint);
};

void BSNavmeshGrid_GetTriangleData(BSNavmeshGrid* grid, const NiPoint3* point, TriangleIndexArray** triangles);
bool BSNavmeshMath_IsPointInsideTriangle(const NiPoint3* corner0, const NiPoint3* corner1, const NiPoint3* corner2, const NiPoint3* point,
                   float* distance, float tolerance, float maxDistance);

bool BSNavmesh_ComputeNavMeshZForLocation_FindTriangleForLocationFilter(BSNavmesh* mesh, const NiPoint3* arLocation, FindTriangleForLocationFilter* arFilter, float* arfRetZCoord)
{
    bool bret = false;
    TriangleIndexArray* ptriArray = 0;
    BSNavmeshGrid_GetTriangleData(&mesh->MeshGrid, arLocation, &ptriArray);
    if (ptriArray) {
        float fdelta = 0.0f;
        uint32_t inum = ptriArray->base.size;
        for (uint32_t i = 0; i < inum && !bret; ++i) {
            uint16_t ustriIndex = static_cast<uint16_t*>(ptriArray->allocator.data)[i];
            const BSNavmeshTriangle& triangle = mesh->Triangles_pBuffer[ustriIndex];
            const NiPoint3& vertex0 = mesh->Vertices_pBuffer[triangle.Vertices[0]];
            NiPoint3 V0;
            V0.x = vertex0.x;
            V0.y = vertex0.y;
            V0.z = vertex0.z;
            const NiPoint3& vertex1 = mesh->Vertices_pBuffer[triangle.Vertices[1]];
            NiPoint3 V1;
            V1.x = vertex1.x;
            V1.y = vertex1.y;
            V1.z = vertex1.z;
            const NiPoint3& vertex2 = mesh->Vertices_pBuffer[triangle.Vertices[2]];
            NiPoint3 V2;
            V2.x = vertex2.x;
            V2.y = vertex2.y;
            V2.z = vertex2.z;
            bret = BSNavmeshMath_IsPointInsideTriangle(&V0, &V1, &V2, arLocation, &fdelta, FLT_MAX, FLT_MAX);
            if (bret) {
                NiPoint3 pointOnTri;
                pointOnTri.x = arLocation->x;
                pointOnTri.y = arLocation->y;
                pointOnTri.z = arLocation->z - fdelta;
                bret = arFilter->IsValidTri(arLocation, mesh, ustriIndex, &pointOnTri);
                if (bret)
                    *arfRetZCoord = pointOnTri.z;
            }
        }
    }
    return bret;
}
}   // namespace ns_BSNavmesh_ComputeNavMeshZForLocation_FindTriangleForLocationFilter

// @f4 0x1424b40e0  bspathfinding/BSNavmesh.cpp:2177
namespace ns_BSNavmesh_BuildEdgeList {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray.  src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t index) const { return static_cast<T*>(this->data)[index]; }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), this->capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<T*>(this->data) + index) T(item);
        }
    }
};

// An edge between two navmesh vertices.  src: PC_PDB_2019 (layout)
struct BSNavmeshEdge {
    bool operator==(const BSNavmeshEdge& other) const
    {
        return (Vertices[0] == other.Vertices[0] && Vertices[1] == other.Vertices[1])
            || (Vertices[0] == other.Vertices[1] && Vertices[1] == other.Vertices[0]);
    }

    uint16_t Vertices[2];
};



// A navmesh.  src: PC_PDB_2019 (layout, up to the triangles)
class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void BuildEdgeList(BSTArray<BSNavmeshEdge, BSTArrayHeapAllocator>* apReturnArray);

    BSIntrusiveRefCounted refCounted;
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// Adds every edge of every triangle to the array, once whichever its direction.
// src: PC_PDB_2019 0x1424b40e0
void BSNavmesh::BuildEdgeList(BSTArray<BSNavmeshEdge, BSTArrayHeapAllocator>* apReturnArray)
{
    for (uint32_t i = 0; i < Triangles.size; ++i) {
        BSNavmeshTriangle& triangle = Triangles[i];
        BSNavmeshEdge newEdges[3];
        newEdges[0].Vertices[0] = triangle.Vertices[0];
        newEdges[0].Vertices[1] = triangle.Vertices[1];
        newEdges[1].Vertices[0] = triangle.Vertices[1];
        newEdges[1].Vertices[1] = triangle.Vertices[2];
        newEdges[2].Vertices[0] = triangle.Vertices[2];
        newEdges[2].Vertices[1] = triangle.Vertices[0];
        for (uint32_t j = 0; j < 3; ++j) {
            bool found = false;
            for (uint32_t k = 0; k < apReturnArray->size; ++k) {
                BSNavmeshEdge edge = (*apReturnArray)[k];
                if (edge == newEdges[j]) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                apReturnArray->Add(newEdges[j]);
            }
        }
    }
}
}   // namespace ns_BSNavmesh_BuildEdgeList

// @f4 0x1424b4530  bspathfinding/BSNavmesh.cpp:2588
namespace ns_BSNavmesh_FindInterectingEdge {
class NiPoint2 {
public:
  float x, y;
  NiPoint2() {}
  NiPoint2(float fX, float fY) : x(fX), y(fY) {}
  NiPoint2 &operator=(const NiPoint2 &p) {
    x = p.x;
    y = p.y;
    return *this;
  }
  NiPoint2 &operator-=(const NiPoint2 &other) {
    x -= other.x;
    y -= other.y;
    return *this;
  }
  NiPoint2 operator-(const NiPoint2 &rhs) const {
    NiPoint2 copy(*this);
    copy -= rhs;
    return copy;
  }
};
typedef NiPoint3 BSNavmeshVertex;
struct BSNavmeshTriangle {
  unsigned short vertices[3];
  unsigned short triangles[3];
  float height;
  unsigned triangleFlags;
  char traversalFlags[4];
};
template <class T> struct NavArray {
  T *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
  unsigned pad2;
  T &operator[](unsigned i) const { return data[i]; }
};

extern bool BSNavmeshMath_Find2DIntersection_NiPoint2(const NiPoint2 &aSegment1Start,
                          const NiPoint2 &aSegment1End,
                          const NiPoint2 &aSegment2Start,
                          const NiPoint2 &aSegment2End,
                          NiPoint2 *apReturnIntersection);

class BSNavmesh {
public:
  char header[0x10];
  NavArray<BSNavmeshVertex> Vertices;
  NavArray<BSNavmeshTriangle> Triangles;
  int FindInterectingEdge(unsigned short ausTri, int aIgnoreEdge,
                          const NiPoint2 &aStartPoint,
                          const NiPoint2 &aEndPoint,
                          NiPoint2 *apReturnIntersection);
};

// src: PC_PDB_2019 0x1424b4530
int BSNavmesh::FindInterectingEdge(unsigned short ausTri, int aIgnoreEdge,
                                   const NiPoint2 &aStartPoint,
                                   const NiPoint2 &aEndPoint,
                                   NiPoint2 *apReturnIntersection) {
  NiPoint2 edgeVerts2D[3];
  for (int i = 0; i < 3; ++i) {
    const BSNavmeshVertex &vert = Vertices[Triangles[ausTri].vertices[i]];
    edgeVerts2D[i] = NiPoint2(vert.x, vert.y);
  }
  int iEdge = -1;
  for (int i = 0; i < 3 && iEdge == -1; ++i) {
    int iNext = (i + 1) % 3;
    if (i != aIgnoreEdge &&
        BSNavmeshMath_Find2DIntersection_NiPoint2(edgeVerts2D[i], edgeVerts2D[iNext], aStartPoint,
                      aEndPoint, apReturnIntersection)) {
      NiPoint2 vec = aEndPoint - aStartPoint;
      NiPoint2 edgeVec = edgeVerts2D[iNext] - edgeVerts2D[i];
      if (vec.x * edgeVec.y - vec.y * edgeVec.x > 0.0f)
        iEdge = i;
    }
  }
  return iEdge;
}
}   // namespace ns_BSNavmesh_FindInterectingEdge

// @f4 0x1424b4e90  bspathfinding/BSNavmesh.cpp:2791
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_FindNextSphereIntersectingEdge {
#define NIPOINT3_SPECIAL_MEMBERS

enum ANGLE_DIRECTION {
    ANGLE_DIRECTION_CW = 0,
    ANGLE_DIRECTION_CCW = 1
};

static inline float AbsFloat(float afVal) {
    return afVal < 0.0f ? -afVal : afVal;
}


struct Segment {
    Segment(const NiPoint3& aStart, const NiPoint3& aEnd)
        : Start(aStart.x, aStart.y, aStart.z)
        , End(aEnd.x, aEnd.y, aEnd.z)
    {}

    NiPoint3 Start;
    NiPoint3 End;
};

namespace BSNavMeshInternal {
    enum FIND_SPHERE_INTERSECTING_EDGE {
        FSIE_NONE = 0,
        FSIE_FOUND = 1
    };

    struct FSIEResult {
        FIND_SPHERE_INTERSECTING_EDGE eType;
        int iEdge;
        AngleSinCos Angle;
    };
}

namespace BSRandom {
    float Float(float afMin, float afMax);
}

struct BSNavmeshMath {
    struct CSIResult {
        int eType;
        AngleSinCos CircleParam;
        float fSegmentParam;
    };

    struct CSIResults {
        int eType;
        CSIResult Results[2];
    };

    static bool CircleSegmentIntersection(const Sphere& aSphere, const Segment& aSegment, CSIResults& arResults);
};


struct BSNavmeshTriangle {
    uint16_t ausVertices[3];
    uint16_t ausNeighbors[3];
    uint32_t uiFlags;
    uint16_t usCoverFlags;
    uint16_t usGridCell;
    uint32_t uiExtraInfo;
};


class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();

    void FindNextSphereIntersectingEdge(
        BSNavMeshInternal::FSIEResult& arResult,
        unsigned short ausTri,
        int aiIgnoreEdge,
        AngleSinCos const& aIgnoreAngle,
        ANGLE_DIRECTION aDirection,
        Sphere& aCircle);

    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
};

// src: PC_PDB_2019 0x1424b4e90
void BSNavmesh::FindNextSphereIntersectingEdge(
    BSNavMeshInternal::FSIEResult& arResult,
    unsigned short ausTri,
    int aiIgnoreEdge,
    AngleSinCos const& aIgnoreAngle,
    ANGLE_DIRECTION aDirection,
    Sphere& aCircle)
{
    arResult.eType = BSNavMeshInternal::FSIE_NONE;

    const BSNavmeshVertex* pVertices = static_cast<const BSNavmeshVertex*>(Vertices.data);

    NiPoint3 edgeVerts[3];
    for (int v = 0; v < 3; ++v) {
        edgeVerts[v].x = pVertices[static_cast<const BSNavmeshTriangle*>(Triangles.data)[ausTri].ausVertices[v]].Location.x;
        edgeVerts[v].y = pVertices[static_cast<const BSNavmeshTriangle*>(Triangles.data)[ausTri].ausVertices[v]].Location.y;
        edgeVerts[v].z = pVertices[static_cast<const BSNavmeshTriangle*>(Triangles.data)[ausTri].ausVertices[v]].Location.z;
    }

    int iStep = (aDirection != ANGLE_DIRECTION_CW) ? 2 : 1;
    int iEdge = aiIgnoreEdge;

    for (int i = 0; i < 4; ++i) {
        Segment edge(edgeVerts[iEdge], edgeVerts[(iEdge + 1) % 3]);

        BSNavmeshMath::CSIResults results;
        BSNavmeshMath::CircleSegmentIntersection(aCircle, edge, results);

        switch (results.eType) {
        case 1:
        case 2:
            if (i != 0) {
                arResult.Angle.fCos = results.Results[0].CircleParam.fCos;
                arResult.Angle.fSin = results.Results[0].CircleParam.fSin;
                arResult.iEdge = iEdge;
                arResult.eType = BSNavMeshInternal::FSIE_FOUND;
            }
            break;

        case 3:
            aCircle.fRadius += BSRandom::Float(-0.1f, 0.1f);
            --i;
            iEdge -= iStep;
            break;

        case 4: {
            int iIndex = 0;
            if (i == 0) {
                if (aDirection == ANGLE_DIRECTION_CW) {
                    iIndex = (results.Results[0].fSegmentParam > results.Results[1].fSegmentParam) ? 0 : 1;
                } else {
                    iIndex = (results.Results[1].fSegmentParam > results.Results[0].fSegmentParam) ? 0 : 1;
                }
                static const float fTol = 0.01f;
                if (AbsFloat(results.Results[iIndex].CircleParam.fCos - aIgnoreAngle.fCos) > fTol ||
                    AbsFloat(results.Results[iIndex].CircleParam.fSin - aIgnoreAngle.fSin) > fTol) {
                    arResult.Angle.fCos = results.Results[iIndex].CircleParam.fCos;
                    arResult.Angle.fSin = results.Results[iIndex].CircleParam.fSin;
                    arResult.iEdge = iEdge;
                    arResult.eType = BSNavMeshInternal::FSIE_FOUND;
                }
            } else {
                if (aDirection == ANGLE_DIRECTION_CW) {
                    iIndex = (results.Results[1].fSegmentParam > results.Results[0].fSegmentParam) ? 0 : 1;
                } else {
                    iIndex = (results.Results[0].fSegmentParam > results.Results[1].fSegmentParam) ? 0 : 1;
                }
                arResult.Angle.fCos = results.Results[iIndex].CircleParam.fCos;
                arResult.Angle.fSin = results.Results[iIndex].CircleParam.fSin;
                arResult.iEdge = iEdge;
                arResult.eType = BSNavMeshInternal::FSIE_FOUND;
            }
            break;
        }
        }

        int iNext = iEdge + iStep;
        iEdge = iNext % 3;
    }
}
}   // namespace ns_BSNavmesh_FindNextSphereIntersectingEdge
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x1424b5180  bspathfinding/BSNavmesh.cpp:2912
namespace ns_BSNavmesh_FindSphereIntersectingEdge {
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
struct Segment {
  NiPoint3 Start, End;
  Segment(const NiPoint3 &a, const NiPoint3 &b)
      : Start(a), End(b) {}
};

enum IntersectionKind {
  NoContact,
  SecondOnly,
  FirstOnly,
  Tangent,
  TwoCrossings,
  Enclosed
};
enum SegmentLocation { Unclassified, Interior, Endpoint };

struct AngleSinCos {
  float fCos, fSin;
  AngleSinCos &operator=(const AngleSinCos &rhs) {
    fCos = rhs.fCos;
    fSin = rhs.fSin;
    return *this;
  }
};
struct BSNavmeshMath_CSIResult {
  SegmentLocation eType;
  AngleSinCos CircleParam;
  float fSegmentParam;
};

struct BSNavmeshMath_CSIResults {
  IntersectionKind eType;
  BSNavmeshMath_CSIResult Results[2];
};

struct NavTriangle {
  unsigned short vertices[3];
  unsigned short neighbors[3];
  float height;
  unsigned flags;
  signed char traversal;
};

template <class T> struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
  const T &operator[](unsigned index) const {
    return static_cast<const T *>(data)[index];
  }
};

struct BSNavmesh {
  void *vtable;
  unsigned uiRefCount;
  NavArray<NiPoint3> Vertices;
  NavArray<NavTriangle> Triangles;
};

extern bool BSNavmeshMath_CircleSegmentIntersection(const Sphere &, const Segment &,
                          BSNavmeshMath_CSIResults &);
extern float BSRandom_Float(float low, float high);

struct FSIEResult {
  int eType, iEdge;
  AngleSinCos Angle;
};

struct SphereEdgeIntersection {
  int iEdgeIndex;
  AngleSinCos Angle;
  AngleSinCos StartAngle;
  int Dir;
  void assign(int index, const AngleSinCos &hit, const AngleSinCos &origin, int ordering) {
    iEdgeIndex = index;
    Angle = hit;
    StartAngle = origin;
    Dir = ordering;
  }
};
extern int IntersectionCompareFunction(const void *, const void *);

void BSNavmesh_FindSphereIntersectingEdge(const BSNavmesh &mesh, FSIEResult &arResult,
                   unsigned short ausTri, const AngleSinCos &arIgnoreAngle, int aDirection,
                   Sphere &aCircle) {
  arResult.eType = 0;
  NiPoint3 edgeVerts[3];
  for (int i = 0; i < 3; ++i)
    edgeVerts[i] = mesh.Vertices[mesh.Triangles[ausTri].vertices[i]];
  SphereEdgeIntersection intersections[6];
  unsigned iintersectionCount = 0;
  for (int edge = 0; edge < 3; ++edge) {
    Segment segment(edgeVerts[edge], edgeVerts[(edge + 1) % 3]);
    BSNavmeshMath_CSIResults results;
    BSNavmeshMath_CircleSegmentIntersection(aCircle, segment, results);
    switch (results.eType) {
    case TwoCrossings:
      intersections[iintersectionCount++].assign(edge, results.Results[1].CircleParam, arIgnoreAngle, aDirection);
      // Fall through to record the first contact as well.
    case SecondOnly:
    case FirstOnly:
      intersections[iintersectionCount++].assign(edge, results.Results[0].CircleParam, arIgnoreAngle, aDirection);
      break;
    case Tangent:
      aCircle.fRadius += BSRandom_Float(-0.1f, 0.1f);
      --edge;
      break;
    }
  }
  if (iintersectionCount) {
    qsort(intersections, iintersectionCount, sizeof(SphereEdgeIntersection), IntersectionCompareFunction);
    const SphereEdgeIntersection &intersection = aDirection ? intersections[iintersectionCount - 1] : intersections[0];
    arResult.eType = 1;
    arResult.Angle = intersection.Angle;
    arResult.iEdge = intersection.iEdgeIndex;
  }
}
}   // namespace ns_BSNavmesh_FindSphereIntersectingEdge

// @f4 0x1424b5450  bspathfinding/BSNavmesh.cpp:2998
namespace ns_BSNavmesh_DoesSegmentCrossEdge {
class NiPoint2
{
public:
    NiPoint2(float aX, float aY) : x(aX), y(aY) {}
    float x;
    float y;
};

struct BSNavmeshVertex
{
    float x, y, z;
};

struct BSNavmeshTriangle
{
    uint16_t vertices[3];  // Three corner indices; field name inferred.
    uint16_t edges[3];     // Three neighbor indices; field name inferred.
    float uiUnknown0C;      // meaning unknown
    uint32_t uiUnknown10;   // meaning unknown
    uint8_t uiUnknown14;   // meaning unknown
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int index)
    {
        return static_cast<T*>(this->data)[index];
    }
};


struct BSNavmeshEdge
{
    uint16_t first, second;  // Endpoint names inferred.
    BSNavmeshEdge() {}
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    BSTArray<BSNavmeshVertex> Vertices;
    BSTArray<BSNavmeshTriangle> Triangles;

    BSNavmeshEdge GetEdge(unsigned short aiTriangle, int aiEdge)
    {
        BSNavmeshEdge edge;
        edge.first = Triangles[aiTriangle].vertices[static_cast<unsigned int>(aiEdge)];
        edge.second = Triangles[aiTriangle].vertices[static_cast<unsigned int>((aiEdge + 1) % 3)];
        return edge;
    }

    bool DoesSegmentCrossEdge(unsigned short aiTriangle, int aiEdge,
        const NiPoint2& aSegmentStart, const NiPoint2& aSegmentEnd);
};

class BSNavmeshMath
{
public:
    static bool Find2DIntersection(const NiPoint2&, const NiPoint2&,
        const NiPoint2&, const NiPoint2&);
};

// src: PC_PDB_2019 0x1424b5450
bool BSNavmesh::DoesSegmentCrossEdge(unsigned short aiTriangle, int aiEdge,
    const NiPoint2& aSegmentStart, const NiPoint2& aSegmentEnd)
{
    const BSNavmeshEdge edge = GetEdge(aiTriangle, aiEdge);
    const BSNavmeshVertex& start = Vertices[edge.first];
    const BSNavmeshVertex& end = Vertices[edge.second];
    NiPoint2 vert1(start.x, start.y);
    NiPoint2 vert2(end.x, end.y);
    return BSNavmeshMath::Find2DIntersection(vert1, vert2, aSegmentStart, aSegmentEnd);
}
}   // namespace ns_BSNavmesh_DoesSegmentCrossEdge

// @f4 0x1424b5510  bspathfinding/BSNavmesh.cpp:3255
namespace ns_BSNavmesh_AddObstacle {
extern __declspec(thread) uint32_t etMemContextS;

struct ContextSlot {
    uint32_t old;
    explicit ContextSlot(uint32_t context) : old(etMemContextS) { etMemContextS = context; }
    void Restore() { etMemContextS = old; }
};

struct BSNavmeshObstacleCutter {
    uint8_t body[0x30];
};

void BSNavmeshObstacleCutter_ctor(BSNavmeshObstacleCutter* w);
bool BSNavmeshObstacleCutter_CutNavmesh(BSNavmeshObstacleCutter* w, void* a, void* b, bool x, bool y);
void BSNavmeshObstacleCutter_dtor(BSNavmeshObstacleCutter* w);

bool BSNavmesh_AddObstacle(BSNavmesh* a, void* apObstacle)
{
    ContextSlot context(0x48);
    BSNavmeshObstacleCutter cutter;
    BSNavmeshObstacleCutter_ctor(&cutter);
    bool bret = BSNavmeshObstacleCutter_CutNavmesh(&cutter, a, apObstacle, true, true);
    BSNavmeshObstacleCutter_dtor(&cutter);
    context.Restore();
    return bret;
}
}   // namespace ns_BSNavmesh_AddObstacle

// @f4 0x1424b5a00  bspathfinding/BSNavmesh.cpp:3516
namespace ns_BSNavmesh_ClearAllClosedDoors {
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
    volatile long references;
};
struct BSNavmeshClosedDoorInfo {
    BSPathingDoor* door;
    unsigned long long triangles;
    ~BSNavmeshClosedDoorInfo() {
        BSPathingDoor* ref = door;
        if (ref && _InterlockedDecrement(&ref->references) == 0) delete ref;
    }
};
struct BSNavmeshTriangle {
    unsigned short vertexIndices[3], adjacentTriangles[3];
    unsigned edgeData, traversalData;
    unsigned char flags;
};
template<class T> struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* items() { return static_cast<T*>(data); }
    void clear() {
        T* it = items();
        if (it) {
            if (size) { size_t remaining = size; do { it->~T(); ++it; } while (--remaining); }
            Deallocate();
            size = 0;
        }
    }
};
class BSNavmesh {
public:
    void* methods;
    unsigned long long refState;
    NavArray<void*> Vertices;
    NavArray<BSNavmeshTriangle> Triangles;
    NavArray<void*> ExtraEdgeInfo;
    NavArray<void*> DoorPortals;
    NavArray<BSNavmeshClosedDoorInfo> ClosedDoors;
    void ClearAllClosedDoors();
};
// src: PC_PDB_2019 0x1424b5a00
void BSNavmesh::ClearAllClosedDoors() {
    const unsigned short count = static_cast<unsigned short>(Triangles.size);
    for (unsigned short index = 0; index < count; ++index)
        Triangles.items()[index].flags &= ~8;
    ClosedDoors.clear();
}
}   // namespace ns_BSNavmesh_ClearAllClosedDoors

// @f4 0x1424b6280  bspathfinding/BSNavmesh.cpp:3238
void BSNavmesh_GetOverlappedTriangleList_Priv_BSTArrayHeapAllocator();

void BSNavmesh_GetOverlappedTriangleList(void)
{
    BSNavmesh_GetOverlappedTriangleList_Priv_BSTArrayHeapAllocator();
    return;
}

// @f4 0x1424b6420  bspathfinding/BSNavmesh.cpp:3407
namespace ns_BSNavmesh_GetUndoDataIndexForObstacle {
struct Entry
{
    uint8_t unknown000[0x18];
    void* value;
};

struct BSNavmesh
{
    uint8_t unknown000[0x100];
    Entry** Obstacles_pBuffer;
    uint8_t unknown108[0x8];
    uint32_t Obstacles_iSize;
    int GetUndoDataIndexForObstacle(SearchValue* target);
};

int BSNavmesh::GetUndoDataIndexForObstacle(SearchValue* aBox)
{
    uint32_t count = Obstacles_iSize;
    uint32_t i = 0;
    if (count != 0)
    {
        void* wanted = aBox->value;
        Entry** entries = Obstacles_pBuffer;
        do
        {
            Entry* entry = *entries;
            if (entry->value == wanted)
                return (int)i;
            ++i;
            ++entries;
        } while (i < count);
    }
    return -1;
}
}   // namespace ns_BSNavmesh_GetUndoDataIndexForObstacle

// @f4 0x1424b6460  bspathfinding/BSNavmesh.cpp:3424
namespace ns_BSNavmesh_GetUndoDataForObstacle {
struct BSNavmesh
{
    uint8_t unknown000[0x100];
    void** Obstacles_pBuffer;
    uint8_t unknown108[0x8];
    uint32_t Obstacles_iSize;
};

struct Node
{
    uint8_t unknown000[0x18];
    void* value;
};

struct NiPointer_BSNavmeshObstacleData
{
    void* m_pObject;
};

int BSNavmesh_GetUndoDataForObstacle(BSNavmesh* object, NiPointer_BSNavmeshObstacleData* aBox, void** apRetUndoData)
{
    uint32_t index = 0;
    uint32_t count = object->Obstacles_iSize;
    if (count != 0)
    {
        void** entries = object->Obstacles_pBuffer;
        void** cursor = entries;
        do
        {
            Node* node = (Node*)*cursor;
            if (node->value == aBox->m_pObject)
            {
                if (index == 0xffffffff)
                    break;
                *apRetUndoData = entries[index];
                return (int)index;
            }
            ++index;
            ++cursor;
        } while (index < count);
    }
    *apRetUndoData = 0;
    return -1;
}
}   // namespace ns_BSNavmesh_GetUndoDataForObstacle

// @f4 0x1424b64c0  bspathfinding/BSNavmesh.cpp:3441
namespace ns_BSNavmesh_GetUndoDataMaxObstacleCount {
template <class T>
struct SimpleArray : BSTArrayHeapAllocator, BSTArrayBase
{
    struct iterator
    {
        T* p;
        iterator(T* a) : p(a) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        void operator++() { ++p; }
        T& operator*() const { return *p; }
    };
    iterator begin() { return iterator(!size ? 0 : (T*)data); }
    iterator end() { return iterator(!size ? 0 : (T*)data + size); }
};

struct BSNavmeshTriangle
{
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    unsigned int pad0c;
    unsigned int TriangleFlags;
    unsigned int pad14;

    unsigned short GetCoverCount() const { return (unsigned short)(TriangleFlags >> 13) & 7; }
};

class BSNavmeshObstacleUndoData
{
public:
    char pad00[0x38];
    SimpleArray<unsigned short> DisabledTrianglesA;
    SimpleArray<unsigned short> BoundsTrianglesA;
};

class BSNavmesh
{
public:
    unsigned int GetUndoDataMaxObstacleCount(BSNavmeshObstacleUndoData* apUndoData);

    char pad00[0x28];
    SimpleArray<BSNavmeshTriangle> Triangles;
};

// src: PC_PDB_2019 0x1424b64c0
unsigned int BSNavmesh::GetUndoDataMaxObstacleCount(BSNavmeshObstacleUndoData* apUndoData)
{
    unsigned int uiMax = 0;
    for (SimpleArray<unsigned short>::iterator it = apUndoData->DisabledTrianglesA.begin(), e = apUndoData->DisabledTrianglesA.end(); it != e; ++it)
    {
        unsigned short c = ((BSNavmeshTriangle*)Triangles.data)[*it].GetCoverCount();
        if (uiMax <= c)
            uiMax = c;
    }
    for (SimpleArray<unsigned short>::iterator it = apUndoData->BoundsTrianglesA.begin(), e = apUndoData->BoundsTrianglesA.end(); it != e; ++it)
    {
        unsigned short c = ((BSNavmeshTriangle*)Triangles.data)[*it].GetCoverCount();
        if (uiMax <= c)
            uiMax = c;
    }
    return uiMax;
}
}   // namespace ns_BSNavmesh_GetUndoDataMaxObstacleCount

// @f4 0x1424b6590  bspathfinding/BSNavmesh.cpp:3463
namespace ns_BSNavmesh_GetObstacleForTriangle {
struct BSNavmesh;
struct Type1_118;
struct Local8;

struct BSNavmesh
{
	char pad00[0x118];
	Type1_118* pTriangleToObstacleMap;
    void GetObstacleForTriangle(unsigned short auiArg1, unsigned __int64 auiArg2);
};

struct Member8_Type1_118
{
	char data[0x20];
	unsigned __int64 u20;
};

struct Type1_118
{
	char pad00[0x8];
	Member8_Type1_118 k8;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

void BSCRC32_GenerateCRC_2(void*, unsigned int, unsigned int);
void BSTScatterTableKernel_GetAt_ushort_BSNavmeshObstacleData(void*, unsigned __int64, unsigned int, void*, unsigned __int64);

void BSNavmesh::GetObstacleForTriangle(unsigned short ausTriangle, unsigned __int64 spRetObstacle)
{
	Local8 kLocal8;
	Member8_Type1_118* t = &pTriangleToObstacleMap->k8;
	BSCRC32_GenerateCRC_2(&kLocal8, (unsigned short)ausTriangle, 0);
	BSTScatterTableKernel_GetAt_ushort_BSNavmeshObstacleData(t, t->u20, kLocal8.u0, &ausTriangle, spRetObstacle);
}
}   // namespace ns_BSNavmesh_GetObstacleForTriangle

// @f4 0x1424b6fa0  bspathfinding/BSNavmesh.cpp:921
namespace ns_BSNavmesh_GetGridCellCount {
struct BSNavmesh
{
    unsigned __int64 field00, field08, Vertices_pBuffer, field18, field20, Triangles_pBuffer, field30, field38, ExtraEdgeInfo_pBuffer, field48, field50, DoorPortals_pBuffer, field60, field68, ClosedDoors_pBuffer, field78, field80, CoverArray_pBuffer, field90, field98, fielda0, fielda8, fieldb0, CoverMap_pTerminator, fieldc0, CoverMap_pTable;
    unsigned int MeshGrid_iGridSize;
};

// src: reasoned - squares the record's 32-bit value with unsigned wrapping.
unsigned int GetSquaredValue(const BSNavmesh* record)
{
    return record->MeshGrid_iGridSize * record->MeshGrid_iGridSize;
}
}   // namespace ns_BSNavmesh_GetGridCellCount

// @f4 0x1424b6fb0  bspathfinding/BSNavmesh.cpp:927
namespace ns_BSNavmesh_GetTrianglesForGridCell {
struct BSNavmesh;

struct BSNavmesh
{
	char pad00[0xd0];
	unsigned int MeshGrid_iGridSize;
	char padd4[0x24];
	unsigned __int64 MeshGrid_GridData;
    unsigned __int64 GetTrianglesForGridCell(unsigned int auiArg1);
};

unsigned __int64 BSNavmesh::GetTrianglesForGridCell(unsigned int aiGridCellIndex)
{
	unsigned int ud02 = MeshGrid_iGridSize * MeshGrid_iGridSize;
	if ((unsigned int)aiGridCellIndex >= (ud02))
	{
	return 0;
	}
	return MeshGrid_GridData + (((unsigned __int64)((unsigned int)aiGridCellIndex) * 3) * 8);
}
}   // namespace ns_BSNavmesh_GetTrianglesForGridCell

// @f4 0x1424b6fe0  bspathfinding/BSNavmesh.cpp:933
namespace ns_BSNavmesh_GetTrianglesForGridCell_2 {

struct BSNavmeshGrid {
    unsigned int iGridSize;
    char unknown04[0x24];
    BSTArray<unsigned short, BSTArrayHeapAllocator>* GridData;

    const BSTArray<unsigned short, BSTArrayHeapAllocator>* GetTriangles(unsigned int row,
                                                                        unsigned int column) const {
        const unsigned int rowStart = row * iGridSize;
        return &GridData[rowStart + column];
    }
};

class BSNavmesh {
public:
    const BSTArray<unsigned short, BSTArrayHeapAllocator>* GetTrianglesForGridCell(unsigned int row,
                                                                                  unsigned int column) const;

private:
    char unknown00[0xD0];
    BSNavmeshGrid MeshGrid;
};

// src: PC_PDB_2019 0x1424b6fe0
const BSTArray<unsigned short, BSTArrayHeapAllocator>* BSNavmesh::GetTrianglesForGridCell(
    unsigned int aiRow, unsigned int aiCol) const {
    return MeshGrid.GetTriangles(aiRow, aiCol);
}
}   // namespace ns_BSNavmesh_GetTrianglesForGridCell_2

// @f4 0x1424b7000  bspathfinding/BSNavmesh.cpp:941
namespace ns_BSNavmesh_GetGridIndex {
struct BSNavmesh;

struct BSNavmesh
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
    void GetGridIndex();
};

void BSNavmeshGrid_GetGridIndex(void*);

void BSNavmesh::GetGridIndex()
{
    BSNavmeshGrid_GetGridIndex(&md0);
}
}   // namespace ns_BSNavmesh_GetGridIndex

// @f4 0x1424b7280  bspathfinding/BSNavmesh.cpp:4018
namespace ns_BSNavmesh_GetTrianglesForAABB {
struct BSNavmesh;

struct BSNavmesh
{
    uint8_t pad0[0xd0];
    unsigned char md0; // +0xd0
    void GetTrianglesForAABB();
};

void BSNavmeshGrid_GetTriangleDataForAABB_BSScrapArray(void*);

void BSNavmesh::GetTrianglesForAABB()
{
    BSNavmeshGrid_GetTriangleDataForAABB_BSScrapArray(&md0);
}
}   // namespace ns_BSNavmesh_GetTrianglesForAABB

// @f4 0x1424b76e0  bspathfinding/BSNavmesh.cpp:3863
namespace ns_BSNavmesh_ClipByPlane {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

struct BSNavmeshTriangle {
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned extra;
    bool isDisabled() const { return ((TriangleFlags >> 5) & 1) != 0; }
};

struct BSNavmesh {
    void* objectState[2];
    NiPoint3* Vertices_pBuffer;
    unsigned Vertices_iAllocSize;
    unsigned vertexState;
    unsigned Vertices_iSize;
    BSNavmeshTriangle* Triangles_pBuffer;
    unsigned Triangles_iAllocSize;
    unsigned triangleState;
    unsigned short triangleCount;
};

#ifdef __clang__
// Mesh storage has a 12-byte stride. The intersection routine takes
// references to aligned 16-byte copies and writes a full vector.
struct alignas(16) AlignedPoint : NiPoint3 {
    float w;
    AlignedPoint() = default;
    AlignedPoint(const NiPoint3& p) : NiPoint3(p), w(0) {}
};
static_assert(sizeof(NiPoint3) == 12 && sizeof(AlignedPoint) == 16, "mesh point layout");
extern bool BSNavmeshMath_GetIntersectionOfPlaneAndSegment(const AlignedPoint&, float,
                          const AlignedPoint&, const AlignedPoint&, AlignedPoint&)
    __asm__("?BSNavmeshMath_GetIntersectionOfPlaneAndSegment@ns_BSNavmesh_ClipByPlane@@YA_NUMeshPoint@1@M00AEAU21@@Z");
#else
extern bool BSNavmeshMath_GetIntersectionOfPlaneAndSegment(NiPoint3 point, float tolerance, NiPoint3 start,
                          NiPoint3 end, NiPoint3& intersection);
#endif
extern unsigned short BSNavmesh_GetOrCreateVertexAt(BSNavmesh* mesh, const NiPoint3& point, float tolerance);
extern void BSNavmesh_BreakTriangleOnEdge(BSNavmesh* mesh, unsigned short triangle, unsigned edge,
                          unsigned short vertex);

void BSNavmesh_ClipByPlane(BSNavmesh* mesh, const NiPoint3& arPlaneNormal, float afPlaneDistance,
                   float afVertWeldDistance) {
    for (unsigned short ustriIndex = 0; ustriIndex < mesh->triangleCount; ++ustriIndex) {
        const BSNavmeshTriangle& triangle = mesh->Triangles_pBuffer[ustriIndex];
        if (triangle.isDisabled())
            continue;
        unsigned short a = triangle.Vertices[0];
        unsigned short b = triangle.Vertices[1];
        unsigned short c = triangle.Vertices[2];
        NiPoint3 vertPos[] = {mesh->Vertices_pBuffer[a], mesh->Vertices_pBuffer[b], mesh->Vertices_pBuffer[c]};
        for (unsigned uiedgeIndex = 0; uiedgeIndex < 3; ++uiedgeIndex) {
#ifdef __clang__
            AlignedPoint intersectionPos;
#else
            NiPoint3 intersectionPos;
#endif
            if (BSNavmeshMath_GetIntersectionOfPlaneAndSegment(arPlaneNormal, afPlaneDistance, vertPos[uiedgeIndex], vertPos[(uiedgeIndex + 1) % 3],
                              intersectionPos)) {
                unsigned short usnewVertIndex = BSNavmesh_GetOrCreateVertexAt(mesh, intersectionPos, afVertWeldDistance);
                if (usnewVertIndex != a && usnewVertIndex != b && usnewVertIndex != c) {
                    BSNavmesh_BreakTriangleOnEdge(mesh, ustriIndex, uiedgeIndex, usnewVertIndex);
                    break;
                }
            }
        }
    }
}
}   // namespace ns_BSNavmesh_ClipByPlane

// @f4 0x1424b7930  bspathfinding/BSNavmesh.cpp:4083
namespace ns_BSNavmesh_AddPrecut {
extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
    void* Allocate(size_t size, unsigned int alignment, bool aligned);
protected:
    static void UpdateInitState(char* storage, unsigned int* state);
};

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {};
template <> class BSTArray<unsigned short, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArray() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
    static void* operator new(size_t size) throw() {
        return MemoryManager::GetSingleton().Allocate(size, 0, false);
    }
};

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& array, const T& element);

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

template <class Key> struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(Key key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};
template <class Key, class Value, class Storage> struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef HashPolicy Hash;
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits> class BSTScatterTableKernel {
protected:
    typedef typename Traits::Entry Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    unsigned int tableState;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int nextFree;
    Entry* endOfChain;
    unsigned char allocatorState[8];
    Entry* entries;

public:
    struct NoOpPreviousValueFunctor {};
    template <class PreviousValueFunctor>
    bool SetAt(Entry*, unsigned int, const Key&, const Value&, PreviousValueFunctor&);

    Entry* Find(unsigned int hash, Key key) const {
        Entry* found = nullptr;
        if (entries) {
            Entry* entry = entries + (hash & (capacity - 1));
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        return found;
    }
};

template <class Traits> class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    bool GetAt(unsigned int hash, typename Traits::KeyType key, typename Traits::ValueType& value) const {
        typename Traits::Entry* found = this->Find(hash, key);
        const bool present = found != nullptr;
        if (present)
            value = found->value;
        return present;
    }
    __forceinline void SetAt(const typename Traits::KeyType& key, const typename Traits::ValueType& value, typename Traits::KeyType hashKey) {
        const unsigned int keyHash = Traits::Hash::Hash(hashKey);
        typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor previousValue;
        while (!BSTScatterTableKernel<Traits>::SetAt(this->entries, keyHash, key, value, previousValue))
            Rehash();
    }
private:
    void Rehash();
};

typedef BSTArray<unsigned short> PrecutTriangles;
typedef BSTScatterTableEntry<unsigned int, PrecutTriangles*, BSTScatterTableDefaultKVStorage> PrecutEntry;
typedef BSTScatterTableTraits<unsigned int, PrecutTriangles*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned int>,
                              BSTScatterTableHeapAllocator<PrecutEntry>, 8> PrecutTraits;

class BSNavmesh {
public:
    void AddPrecut(unsigned int id, unsigned short triangle);
private:
    unsigned char meshData[0x140];
    BSTScatterTableBase<PrecutTraits> precuts;
};

// src: PC_PDB_2019 0x1424b7930
void BSNavmesh::AddPrecut(unsigned int aPrecutID, unsigned short aTriangleIndex) {
    BSTScatterTableBase<PrecutTraits>& table = precuts;
    PrecutTriangles* triangles;
    const unsigned int key = aPrecutID;
    const unsigned int hash = BSTScatterTableDefaultHashPolicy<unsigned int>::Hash(key);
    if (!table.GetAt(hash, key, triangles)) {
        PrecutTriangles* ptrisA = new PrecutTriangles;
        triangles = ptrisA;
        table.SetAt(aPrecutID, ptrisA, key);
    }
    AddUnique(*triangles, aTriangleIndex);
}
}   // namespace ns_BSNavmesh_AddPrecut

// @f4 0x1424b7a90  bspathfinding/BSNavmesh.cpp:4096
namespace ns_BSNavmesh_RemovePrecutsForTriangle {
// src: PC_PDB_2019 0x141b114b0
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}

    void Deallocate();

    class ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);

// src: PC_PDB_2019 0x1424b7a90
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayBase_ctor(this);
    }

    void Release()
    {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    class Iterator {
    public:
        explicit Iterator(T* item = nullptr) : item(item) {}

        T& operator*() const { return *item; }
        void operator++() { ++item; }
        bool operator!=(const Iterator& other) const { return item != other.item; }

        T* item;
    };

    T* begin() const
    {
        auto item = static_cast<T*>(this->data);
        if (!size)
            item = nullptr;
        return item;
    }

    T* end() const
    {
        T* last = nullptr;
        if (size)
            last = static_cast<T*>(this->data) + size;
        return last;
    }
};

// src: modding community
template <class Key, class Value>
class BSTHashMap {
public:
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    class Iterator {
    public:
        bool SkipIfEmpty()
        {
            if (entry >= limit || entry->next)
                return false;
            ++entry;
            return true;
        }

        Iterator() : entry(nullptr), limit(nullptr) {}

        void operator++()
        {
            do {
                ++entry;
            } while (entry < limit && !entry->next);
        }

        bool operator!=(const Iterator& other) const { return entry != other.entry; }
        const Entry* operator->() const { return entry; }

        Entry* entry;
        Entry* limit;
    };

    Iterator begin() const
    {
        Iterator iterator;
        if (entries) {
            iterator.entry = entries;
            iterator.limit = entries + capacity;
            while (iterator.SkipIfEmpty()) {
            }
        }
        return iterator;
    }

    Iterator end() const
    {
        Iterator iterator;
        iterator.entry = entries ? entries + capacity : nullptr;
        return iterator;
    }

private:
    uint64_t hashState;
    uint32_t sizeMask;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;
    void* allocatorContext;
    Entry* entries;
};


// src: reasoned from the grid's bounding extents and triangle data
struct BSNavmeshGrid {
    struct Point {
        float x;
        float y;
        float z;
    };

    Point boundsMin;
    Point boundsMax;
    BSTArray<BSTArray<unsigned short>> triangleData;
};

// src: PC_PDB_2019 0x1424b7a90
class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();

    void RemovePrecutsForTriangle(unsigned short aTriangleIndex);
    void RemovePrecutsForID(unsigned int aPrecutID);

private:
    BSTArray<class BSNavmeshVertex> Vertices;
    BSTArray<class BSNavmeshTriangle> Triangles;
    BSTArray<class BSNavmeshEdgeExtraInfo> ExtraEdgeInfo;
    BSTArray<class BSNavmeshTriangleDoorPortal> DoorPortals;
    BSTArray<class BSNavmeshClosedDoorInfo> ClosedDoors;
    BSTArray<class BSNavmeshCoverEdge> CoverArray;
    BSTHashMap<unsigned short, unsigned short> CoverMap;
    BSNavmeshGrid MeshGrid;
    BSTArray<class BSNavmeshObstacleUndoData*> Obstacles;
    BSTHashMap<unsigned short, class BSNavmeshObstacleData*>* pTriangleToObstacleMap;
    BSTArray<unsigned short> ObstaclePOVs;
    BSTHashMap<unsigned int, BSTArray<unsigned short>*> Precuts;
};

namespace {
    // src: reasoned from the triangle index and precut IDs captured by reference
    struct CollectPrecutIDs {
        unsigned short& aTriangleIndex;
        BSTArray<unsigned int, BSScrapArrayAllocator>& removePrecutIDsA;
    };
}

// src: PC_PDB_2019 ForEachResult
enum ForEachResult { Stop = 0, Continue = 1 };

extern "C" ForEachResult BSNavmesh_lambda_7d0a68da_operator_call(const CollectPrecutIDs* collect, unsigned int precutID,
                                     BSTArray<unsigned short>* triangles);

// src: PC_PDB_2019 0x1424b7a90
void BSNavmesh::RemovePrecutsForTriangle(unsigned short aTriangleIndex)
{
    BSTArray<unsigned int, BSScrapArrayAllocator> removePrecutIDsA;
    CollectPrecutIDs collect = {aTriangleIndex, removePrecutIDsA};

    auto entry = Precuts.begin();
    const auto end = Precuts.end();
    ForEachResult result = Continue;
    for (; entry != end && result == Continue; ++entry)
        result = BSNavmesh_lambda_7d0a68da_operator_call(&collect, entry->key, entry->value);

    for (auto id = removePrecutIDsA.begin(), endID = removePrecutIDsA.end(); id != endID; ++id)
        RemovePrecutsForID(*id);

    removePrecutIDsA.Release();
}
}   // namespace ns_BSNavmesh_RemovePrecutsForTriangle

// @f4 0x1424b7be0  bspathfinding/BSNavmesh.cpp:4160
namespace ns_BSNavmesh_RemovePrecutsForID {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

class MemoryManager {
public:
    static MemoryManager& Instance();
    void Deallocate(void* memory, bool aligned);

protected:
    static void UpdateInitState(char* memory, unsigned int* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    unsigned int operator()(const Key& key) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class Value>
class BSTScatterTable {
public:
    struct Entry {
        unsigned int key;
        Value value;
        Entry* next;
    };

    bool GetAt(const unsigned int& key, Value& value) const
    {
        const unsigned int hash = BSTScatterTableDefaultHashPolicy<unsigned int>()(key);
        const Entry* found = 0;
        if (entries) {
            const Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != end);
            }
        }
        const bool present = found != 0;
        if (present) {
            value = found->value;
        }
        return present;
    }

    __forceinline void RemoveAt(const unsigned int& key)
    {
        const unsigned int hash = BSTScatterTableDefaultHashPolicy<unsigned int>()(key);
        if (!entries) {
            return;
        }
        Entry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            return;
        }
        Entry* previous = 0;
        do {
            if (entry->key == key) {
                Entry* next = entry->next;
                if (next == end) {
                    if (previous) {
                        previous->next = end;
                    }
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                }
                ++freeCount;
                return;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != end);
    }

private:
    unsigned int growth;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* end;
    unsigned int allocator;
    Entry* entries;
};

class BSNavmesh {
public:
    void RemovePrecutsForID(unsigned int id);

private:
    unsigned char meshData[0x140];
    BSTScatterTable<BSTArray<unsigned short>*> precuts;
};

// src: reasoned name, confirmed by the registered symbol
void BSNavmesh::RemovePrecutsForID(unsigned int aPrecutID)
{
    BSTArray<unsigned short>* triangles = 0;
    if (precuts.GetAt(aPrecutID, triangles) && triangles) {
        delete triangles;
        precuts.RemoveAt(aPrecutID);
    }
}
}   // namespace ns_BSNavmesh_RemovePrecutsForID

// @f4 0x1424b7d70  bspathfinding/BSNavmesh.cpp:4127
namespace ns_BSNavmesh_RemovePrecutsForTriangleRange {
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

struct BSScrapArrayU32 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

extern void BSTArrayBase_ctor(BSTArrayBase* apBase);
extern void BSTArrayBase_dtor(BSTArrayBase* apBase);

struct BSTScatterTableEntry {
    uint32_t Key;
    void* Value;
    BSTScatterTableEntry* pNext;
};

enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};

struct RemovePrecutsFunctor {
    const unsigned short* aStartingTriIndex;
    const unsigned short* aEndingTriIndex;
    BSScrapArrayU32* removeIDsA;
};

extern ForEachResult BSNavmesh_lambda_ea94318d_operator_call(const RemovePrecutsFunctor* apFunctor, uint32_t aKey, void* apValue);

inline bool IsEmpty(const BSTScatterTableEntry* apEntry) { return apEntry->pNext == 0; }
inline bool IsEmpty(const BSTScatterTableEntry* apCurrent, const BSTScatterTableEntry* apEnd) { return apCurrent < apEnd && apCurrent->pNext == 0; }

struct PrecutIterator {
    BSTScatterTableEntry* pCurrent;
    BSTScatterTableEntry* pLast;

    PrecutIterator& operator++()
    {
        do {
            ++pCurrent;
        } while (pCurrent < pLast && IsEmpty(pCurrent));
        return *this;
    }
};

struct BSTDefaultScatterTable {
    uint32_t pad0;
    uint32_t uiSize;
    uint8_t pad1[0x20 - 8];
    BSTScatterTableEntry* pTable;

    PrecutIterator begin() const
    {
        PrecutIterator it;
        it.pCurrent = 0;
        it.pLast = 0;
        if (pTable) {
            it.pLast = pTable + uiSize;
            it.pCurrent = pTable;
            while (IsEmpty(it.pCurrent, it.pLast))
                ++it.pCurrent;
        }
        return it;
    }

    BSTScatterTableEntry* end() const
    {
        BSTScatterTableEntry* last;
        if (pTable)
            last = pTable + uiSize;
        else
            last = 0;
        return last;
    }
};

struct BSNavmesh {
    uint8_t pad0[0x140];
    BSTDefaultScatterTable Precuts;

    // src: PC_PDB_2019 0x1424b7d70
    void RemovePrecutsForTriangleRange(unsigned short aStartingTriIndex, unsigned short aEndingTriIndex);
    void RemovePrecutsForID(uint32_t aID);
};

void BSNavmesh::RemovePrecutsForTriangleRange(unsigned short aStartingTriIndex, unsigned short aEndingTriIndex)
{
    BSScrapArrayU32 removeIDsA;
    removeIDsA.allocator.pScrapHeap = 0;
    removeIDsA.allocator.pBuffer = 0;
    removeIDsA.allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&removeIDsA.base);

    RemovePrecutsFunctor functor;
    functor.aStartingTriIndex = &aStartingTriIndex;
    functor.aEndingTriIndex = &aEndingTriIndex;
    functor.removeIDsA = &removeIDsA;

    PrecutIterator it = Precuts.begin();
    BSTScatterTableEntry* end = Precuts.end();
    ForEachResult result = FOR_EACH_CONTINUE;
    while (it.pCurrent != end && result == FOR_EACH_CONTINUE) {
        result = BSNavmesh_lambda_ea94318d_operator_call(&functor, it.pCurrent->Key, it.pCurrent->Value);
        ++it;
    }

    uint32_t* ids = (uint32_t*)removeIDsA.allocator.pBuffer;
    uint32_t* first = ids;
    if (!removeIDsA.base.size)
        first = 0;
    uint32_t* idsEnd = 0;
    if (removeIDsA.base.size)
        idsEnd = ids + removeIDsA.base.size;
    for (; first != idsEnd; ++first)
        RemovePrecutsForID(*first);

    if (removeIDsA.allocator.pBuffer) {
        removeIDsA.allocator.Deallocate();
        removeIDsA.base.size = 0;
    }
    BSTArrayBase_dtor(&removeIDsA.base);
}
}   // namespace ns_BSNavmesh_RemovePrecutsForTriangleRange

// @f4 0x1424b7ed0  bspathfinding/BSNavmesh.cpp:119
namespace ns_BSNavmesh_ClearPrecuts {
extern unsigned int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];

extern "C" {
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, bool);
void BSTScatterTableKernel_NoOpFunctor_BSTArray_ushort(void*, void*);
void BSTScatterTableBase_ForEachImpl_lambda_7b14c660(void*, void*);
}

struct PrecutEntry
{
    uint8_t pad0[0x10];
    void* callback;
};

struct BSTDefaultScatterTable
{
    uint8_t pad0[0x4];
    uint32_t uiSize;
    uint8_t pad8[0x4];
    uint32_t uiLastFree;
    uint8_t pad10[0x10];
    void* pTable;
};

class BSNavmesh
{
public:
    void ClearPrecuts();
private:
    uint8_t pad0[0x140];
    BSTDefaultScatterTable Precuts;
};

void BSNavmesh::ClearPrecuts()
{
    uint64_t tmp;
    BSTScatterTableBase_ForEachImpl_lambda_7b14c660(&Precuts, &tmp);

    BSTDefaultScatterTable& map = Precuts;
    void* entries = map.pTable;
    if (map.pTable != 0)
    {
        uint32_t count = map.uiSize;
        PrecutEntry* entry = (PrecutEntry*)entries;
        if (count != 0)
        {
            for (; count != 0; )
            {
                --count;
                if (entry->callback != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor_BSTArray_ushort(entry, (uint8_t*)entry + 8);
                    entry->callback = 0;
                }
                entry = (PrecutEntry*)((uint8_t*)entry + 0x18);
            }
        }
        void* entriesAfter = map.pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* entriesBeforeUpdate = map.pTable;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            entriesAfter = entriesBeforeUpdate;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, entriesAfter, false);
        map.pTable = 0;
    }
    (&map.uiLastFree)[0] = 0;
    *(void**)&map.uiSize = 0;
}
}   // namespace ns_BSNavmesh_ClearPrecuts

// @f4 0x1424b85a0  bspathfinding/BSNavmesh.cpp:134
namespace ns_BSNavmesh_GetPrecutIDsForTriangle {
struct BSTArray_unsigned_short {
    uint16_t* pBuffer;
    uint64_t unk08;
    uint32_t iSize;
};

struct BSTScatterTableEntry {
    uint32_t Key;
    BSTArray_unsigned_short* Value;
    uint64_t pNext;
};

struct ScrapHeap {
    void* heap;
    uint32_t* items;
    uint32_t capacity;
};

struct ResultArray : ScrapHeap {
    BSTArrayBase base;
};

struct BSNavmesh {
    uint64_t pad[0x28];
    uint32_t unk140;
    uint32_t Precuts_uiSize;
    uint64_t pad2[3];
    BSTScatterTableEntry* Precuts_pTable;
    void GetPrecutIDsForTriangle(uint16_t word, ResultArray* result);
};

struct PrivateFunctor {
    const void* const* vtable;
    ScrapHeap* allocator;
};

extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

static bool IsEmpty(const BSTScatterTableEntry* cur, const BSTScatterTableEntry* end)
{
    return cur < end && cur->pNext == 0;
}

static BSTScatterTableEntry* EndOf(BSNavmesh* source)
{
    return source->Precuts_pTable ? source->Precuts_pTable + source->Precuts_uiSize : 0;
}

// src: PC_PDB_2019 0x1424b85a0
void BSNavmesh::GetPrecutIDsForTriangle(uint16_t aTriangleIndex, ResultArray* arOUTPrecutIDsA)
{
    BSTScatterTableEntry* entries = Precuts_pTable;
    BSTScatterTableEntry* it = 0;
    BSTScatterTableEntry* endA = 0;
    if (entries != 0) {
        uint32_t Precuts_uiSize = this->Precuts_uiSize;
        it = entries;
        endA = entries + Precuts_uiSize;
        while (IsEmpty(it, endA))
            ++it;
    }
    BSTScatterTableEntry* endB = EndOf(this);

    if (it == endB)
        return;

    for (;;) {
        BSTArray_unsigned_short* codes = it->Value;
        uint32_t value = it->Key;
        uint32_t found = UINT32_MAX;
        for (uint32_t i = 0; i < codes->iSize && found == UINT32_MAX; ++i) {
            if (codes->pBuffer[i] == aTriangleIndex)
                found = i;
        }
        if (found != UINT32_MAX) {
            PrivateFunctor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = arOUTPrecutIDsA;
            uint32_t index = arOUTPrecutIDsA->base.AddUninitialized(
                reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
                arOUTPrecutIDsA->capacity, sizeof(uint32_t));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != UINT32_MAX) {
                uint32_t* slot = arOUTPrecutIDsA->items + index;
                if (slot)
                    *slot = value;
            }
        }
        ++it;
        while (IsEmpty(it, endA))
            ++it;
        if (it == endB)
            break;
    }
}
}   // namespace ns_BSNavmesh_GetPrecutIDsForTriangle

// @f4 0x1424b86e0  bspathfinding/BSNavmesh.cpp:150
namespace ns_BSNavmesh_ApplyActivePrecuts {
class BSNavmesh;
extern "C" void BSNavmesh_UpdatePrecutState(void* ctx, uint32_t key, bool flag);
struct BSTScatterTableEntry {
    uint32_t Item;
    uint32_t pad04;
    BSTScatterTableEntry* pNext;
};

struct Iter {
    BSTScatterTableEntry* cur;
    BSTScatterTableEntry* end;

    Iter(BSTScatterTableEntry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTSet_unsigned_int {
    uint8_t pad0[0xC];
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied precut entries and applies each active precut.
// src: PC_PDB_2019 0x1424b86e0
void ApplyActivePrecuts(BSNavmesh* ctx, BSTSet_unsigned_int* arActivePrecutIDsA) {
    Iter it = arActivePrecutIDsA->Begin();
    BSTScatterTableEntry* end = arActivePrecutIDsA->End();
    while (it.cur != end) {
        BSNavmesh_UpdatePrecutState(ctx, it.cur->Item, true);
        it.Advance();
    }
}
}   // namespace ns_BSNavmesh_ApplyActivePrecuts

// @f4 0x1424b8780  bspathfinding/BSNavmesh.cpp:4333
namespace ns_BSNavmesh_ResolvePortal {
struct BSTScatterTableEntry_unsigned_int_unsigned_int
{
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pNext;
};

struct BSNavmesh
{
    uint8_t unk00[0x1a4];
    uint32_t PortalSwapsA_uiSize;
    uint8_t unk1a8[8];
    BSTScatterTableEntry_unsigned_int_unsigned_int* PortalSwapsA_pTerminator;
    uint8_t unk1b8[8];
    BSTScatterTableEntry_unsigned_int_unsigned_int* PortalSwapsA_pTable;
    void ResolvePortal(uint16_t value, int key, uint16_t* out, uint32_t* resultOut);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static inline bool Find(BSNavmesh* table, uint32_t key, uint32_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);

    BSTScatterTableEntry_unsigned_int_unsigned_int* found = 0;
    if (table->PortalSwapsA_pTable) {
        BSTScatterTableEntry_unsigned_int_unsigned_int* slot = &table->PortalSwapsA_pTable[(table->PortalSwapsA_uiSize - 1) & hash];
        if (slot && slot->pNext) {
            do {
                if (slot->Key == key) {
                    found = slot;
                    break;
                }
                slot = slot->pNext;
                if (!slot)
                    break;
            } while (slot != table->PortalSwapsA_pTerminator);
        }
    }

    bool any = found != 0;
    if (any)
        *value = found->Value;
    return any;
}

void BSNavmesh::ResolvePortal(uint16_t aOriginalTriIndex, int aOriginalEdgeIndex, uint16_t* arOUTRemappedTriIndex, uint32_t* arOUTRemappedEdgeIndex)
{
    int combined = aOriginalEdgeIndex;
    if (aOriginalTriIndex == 0xffff || aOriginalEdgeIndex == 3)
        *arOUTRemappedTriIndex = aOriginalTriIndex;
    else {
        combined = aOriginalEdgeIndex % 3 | ((int)aOriginalTriIndex << 2);
        for (;;) {
            uint32_t slotValue;
            if (Find(this, (uint32_t)combined, &slotValue)) {
                combined = (int)slotValue;
                continue;
            }
            *arOUTRemappedTriIndex = (uint16_t)((uint32_t)combined >> 2);
            combined &= 3;
            break;
        }
    }
    *arOUTRemappedEdgeIndex = (uint32_t)combined;
}
}   // namespace ns_BSNavmesh_ResolvePortal

// @f4 0x1424b8870  bspathfinding/BSNavmesh.cpp:4359
namespace ns_BSNavmesh_SetPortalSwap {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& arCRC, unsigned int aValue, unsigned int aSeed);
}

struct PortalTableEntry;

struct BSTDefaultScatterTable_unsigned_int_unsigned_int {
    struct NoOpPreviousValueFunctor {};

    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    PortalTableEntry* pTable;

    bool BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(PortalTableEntry* apEntries, unsigned int auiHash, const unsigned int& arKey, const unsigned int& arValue, NoOpPreviousValueFunctor& arPrev);
    void BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton();

    static unsigned int Hash(const unsigned int& arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        return uiHash;
    }

    void SetAt(const unsigned int& arKey, const unsigned int& arValue) {
        unsigned int uiHash = Hash(arKey);
        NoOpPreviousValueFunctor kPrev;
        while (!BSTScatterTableKernel_SetAt_BGSAnimationSubGraphDataSingleton(pTable, uiHash, arKey, arValue, kPrev)) {
            BSTScatterTableBase_Rehash_BGSAnimationSubGraphDataSingleton();
        }
    }
};

struct BSNavmeshArrayStub {
    void* pData;
    uint32_t uiCapacity;
    uint32_t uiPad0C;
    uint32_t uiSize;
    uint32_t uiPad14;
};

struct BSNavmeshMapStub {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct BSNavmeshGrid {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t GridData;
};

class BSNavmesh {
public:
    void* pVftable;
    uint64_t iRefCount;
    BSNavmeshArrayStub Vertices;
    BSNavmeshArrayStub Triangles;
    BSNavmeshArrayStub ExtraEdgeInfo;
    BSNavmeshArrayStub DoorPortals;
    BSNavmeshArrayStub ClosedDoors;
    BSNavmeshArrayStub CoverArray;
    BSNavmeshMapStub CoverMap;
    BSNavmeshGrid MeshGrid;
    BSNavmeshArrayStub Obstacles;
    void* pTriangleToObstacleMap;
    BSNavmeshArrayStub ObstaclePOVs;
    BSNavmeshMapStub Precuts;
    BSNavmeshMapStub ActivePrecutsA;
    uint64_t portalSwapsHeader;
    BSTDefaultScatterTable_unsigned_int_unsigned_int PortalSwapsA;

    void SetPortalSwap(unsigned short aOriginalTriIndex, int aOriginalEdgeIndex, unsigned short aNewTriIndex, int aNewEdgeIndex);
};

static inline unsigned int PackPortalEdge(unsigned short aTriIndex, int aEdgeIndex)
{
    return (static_cast<unsigned int>(aTriIndex) << 2) | static_cast<unsigned int>(aEdgeIndex % 3);
}

// src: PC_PDB_2019 0x1424b8870
void BSNavmesh::SetPortalSwap(unsigned short aOriginalTriIndex, int aOriginalEdgeIndex, unsigned short aNewTriIndex, int aNewEdgeIndex)
{
    PortalSwapsA.SetAt(PackPortalEdge(aOriginalTriIndex, aOriginalEdgeIndex), PackPortalEdge(aNewTriIndex, aNewEdgeIndex));
}
}   // namespace ns_BSNavmesh_SetPortalSwap

// @f4 0x1424b8960  bspathfinding/BSNavmesh.cpp:4371
namespace ns_BSNavmesh_ClearPortalSwap {
void BSTScatterTableBase_ConditionalRemoveImpl_lambda_4e8ddbe3(void* table, const uint32_t* key);

struct BSNavmesh
{
    void BSNavmesh_ClearPortalSwap(uint16_t index, int32_t value);

    uint8_t unk000[0x1a0];
    uint8_t table[8]; // 0x1a0
};

void BSNavmesh::BSNavmesh_ClearPortalSwap(uint16_t index, int32_t aEdgeIndex)
{
    uint32_t key = (aEdgeIndex % 3) | ((uint32_t)index << 2);
    BSTScatterTableBase_ConditionalRemoveImpl_lambda_4e8ddbe3(table, &key);
}
}   // namespace ns_BSNavmesh_ClearPortalSwap

// @f4 0x1424b89b0  bspathfinding/BSNavmesh.cpp:4323
void BSNavmesh_SetPortalSwap(unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void BSNavmesh_DisablePortal(unsigned __int64 auiArg0, unsigned __int64 aTriangleIndex, unsigned __int64 aEdgeIndex)
{
	BSNavmesh_SetPortalSwap(auiArg0, aTriangleIndex, aEdgeIndex, 0xffff, 0);
}

// @f4 0x1424b89e0  bspathfinding/BSNavmesh.cpp:4405
namespace ns_BSNavmesh_ReenablePortal {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

struct PortalSwapEntry {
    unsigned key;
    unsigned value;
    PortalSwapEntry* next;
};

struct PortalSwapTable {
    unsigned allocator, capacity;
    struct Availability {
        unsigned freeCount, freeIndex;
    } availability;
    PortalSwapEntry* sentinel;
    void* context;
    PortalSwapEntry* entries;

    static unsigned Hash(unsigned key) {
        unsigned hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
    bool Get(unsigned key, unsigned& value) const {
        unsigned hash = Hash(key);
        PortalSwapEntry* found = 0;
        if (entries) {
            PortalSwapEntry* e = entries + (hash & (capacity - 1));
            if (e && e->next) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        bool exists = found != 0;
        if (exists)
            value = found->value;
        return exists;
    }
    __forceinline void Erase(unsigned key) {
        unsigned hash = Hash(key);
        if (entries) {
            PortalSwapEntry* cursor = entries + (hash & (capacity - 1));
            if (cursor->next) {
                PortalSwapEntry* previous = 0;
                do {
                    if (cursor->key == key) {
                        PortalSwapEntry* next = cursor->next;
                        if (next == sentinel) {
                            if (previous)
                                previous->next = sentinel;
                            cursor->next = 0;
                        } else {
                            cursor->next = 0;
                            memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
                            next->next = 0;
                        }
                        ++availability.freeCount;
                        break;
                    }
                    previous = cursor;
                    cursor = cursor->next;
                } while (cursor != sentinel);
            }
        }
    }
};

class BSNavmesh {
public:
    void ReenablePortal(unsigned short aTriangleIndex, int aEdgeIndex);

    char pad000[0x198];
    void* pad198;
    PortalSwapTable PortalSwapsA;
};

// src: PC_PDB_2019 0x1424b89e0
void BSNavmesh::ReenablePortal(unsigned short aTriangleIndex, int aEdgeIndex)
{
    unsigned key = (aEdgeIndex % 3) | (aTriangleIndex << 2);
    unsigned targetHashID;
    if (PortalSwapsA.Get(key, targetHashID)) {
        if (static_cast<unsigned short>(targetHashID >> 2) == 0xffff)
            PortalSwapsA.Erase(key);
    }
}
}   // namespace ns_BSNavmesh_ReenablePortal

// @f4 0x1424b8b60  bspathfinding/BSNavmesh.cpp:4385
uint64_t BSTScatterTableBase_ConditionalRemoveImpl_lambda_76483e8c(uint64_t, uint64_t, uint64_t, uint64_t);

void BSNavmesh_ClearPortalSwapsForTriangleRange(uint64_t self, uint16_t aStartingTriIndex, uint64_t aEndingTriIndex, uint64_t arg4)
{
    struct LocalHelperState1 {
        uint16_t value1;
        uint16_t value2;
    };
    LocalHelperState1 localState1;
    localState1.value1 = aStartingTriIndex;
    localState1.value2 = static_cast<uint16_t>(aEndingTriIndex);
    BSTScatterTableBase_ConditionalRemoveImpl_lambda_76483e8c((self + 0x1a0), reinterpret_cast<uintptr_t>(&localState1), aEndingTriIndex, arg4);
    return;
}

// @f4 0x1424b8b90  bspathfinding/BSNavmesh.cpp:4565
namespace ns_BSNavmesh_IsWaterTriangle {
struct BSNavmeshTriangle {
    uint8_t data[0x14];
    uint8_t ucTraversalFlags;
    uint8_t rest[3];
};

class BSNavmesh {
public:
    bool HasFlag(uint16_t index);

    uint8_t pad0[0x28];
    BSNavmeshTriangle* Triangles_pBuffer;
    uint32_t Triangles_iAllocSize;
    uint8_t pad34[0x4];
    uint32_t Triangles_iSize;
};

bool BSNavmesh::HasFlag(uint16_t ausTriangleIndex)
{
    if (ausTriangleIndex < Triangles_iSize) {
        BSNavmeshTriangle* entry = &Triangles_pBuffer[ausTriangleIndex];
        if (entry && (entry->ucTraversalFlags & 4)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSNavmesh_IsWaterTriangle

// @f4 0x1424b8bc0  bspathfinding/BSNavmesh.cpp:4573
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_Validate {
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct BSNavmeshVertex { NiPoint3 location; };
struct BSNavmeshTriangle {
    unsigned short vertex[3], edge[3];
    float height;
    unsigned int flags;
    signed char traversal;
    bool deleted() const { return ((flags >> 5) & 1) != 0; }
};

template <class T>
static inline T& element(const BSTArray<T, BSTArrayHeapAllocator>& array, unsigned int index)
{
    return static_cast<T*>(array.data)[index];
}

class BSNavmesh;
struct ValidatePortalSwap {
    BSNavmesh* __this;
    bool* valid;
    ValidatePortalSwap(BSNavmesh* m, bool& v) : __this(m), valid(&v) {}
};
struct PortalSwapTable { void* allocator; char entries[40]; };
extern void BSTScatterTableBase_ForEachImpl_lambda_9da6fb2e(void* entries, const ValidatePortalSwap& visitor);
extern const unsigned int NAVMESH_COVER_EDGE_HAS_COVER_MASK_BSNavmesh[3];

class BSNavmesh {
public:
    char refCounted[16];
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
    BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator> Triangles;
    char navigationData[344];
    PortalSwapTable PortalSwapsA;
    unsigned short GetCoverIndexForEdge(unsigned short, int) const;
    bool Validate();
};

// src: PC_PDB_2019 0x1424b8bc0
bool BSNavmesh::Validate()
{
    bool bnavmeshIsValid = true;
    unsigned short i = 0;
    const int count = static_cast<unsigned short>(Triangles.size);
    for (; i < count; ++i) {
        const BSNavmeshTriangle* tri = &element(Triangles, i);
        if (!tri || tri->deleted())
            continue;
        const unsigned short a = tri->vertex[0], usv1 = tri->vertex[1], usv2 = tri->vertex[2];
        if (a == usv1 || a == usv2 || usv1 == usv2)
            bnavmeshIsValid = false;
        const NiPoint3 ab = element(Vertices, usv1).location - element(Vertices, a).location;
        const NiPoint3 ca = element(Vertices, a).location - element(Vertices, usv2).location;
        float area = ab.Cross(-ca).z;
        if (!(area > 0.001f))
            bnavmeshIsValid = false;

        for (unsigned short usotherTriIndex = i + 1; usotherTriIndex < count; ++usotherTriIndex) {
            const BSNavmeshTriangle* other = &element(Triangles, usotherTriIndex);
            if (!other || other->deleted())
                continue;
            const unsigned short x = other->vertex[0], y = other->vertex[1], z = other->vertex[2];
            if ((x == a && ((y == usv1 && z == usv2) || (y == usv2 && z == usv1))) ||
                (x == usv1 && ((y == usv2 && z == a) || (y == a && z == usv2))) ||
                (x == usv2 && ((y == a && z == usv1) || (y == usv1 && z == a))))
                bnavmeshIsValid = false;
        }

        for (int edge = 0; edge < 3; ++edge) {
            if ((tri->flags & NAVMESH_COVER_EDGE_HAS_COVER_MASK_BSNavmesh[edge]) > 0 && GetCoverIndexForEdge(i, edge) == 0xffff)
                bnavmeshIsValid = false;
            if (tri->flags & (1 << edge))
                continue;
            if (tri->edge[edge] != 0xffff && tri->edge[edge] >= Triangles.size)
                bnavmeshIsValid = false;
            unsigned short first = tri->vertex[edge], last = tri->vertex[static_cast<unsigned>((edge + 1) % 3)];
            unsigned short neighbor = tri->edge[edge];
            for (unsigned short j = i + 1; j < count; ++j) {
                const BSNavmeshTriangle* other = &element(Triangles, j);
                if (!other || other->deleted())
                    continue;
                for (int k = 0; k < 3; ++k) {
                    unsigned short x = other->vertex[k], y = other->vertex[static_cast<unsigned>((k + 1) % 3)];
                    if (((x == first && y == last) || (y == first && x == last)) && j != neighbor)
                        bnavmeshIsValid = false;
                }
            }

            neighbor = tri->edge[edge];
            if (neighbor == 0xffff)
                continue;
            if (neighbor >= Triangles.size || neighbor == i) {
                bnavmeshIsValid = false;
                break;
            }
            const BSNavmeshTriangle& other = element(Triangles, neighbor);
            if (other.deleted()) {
                bnavmeshIsValid = false;
                break;
            }
            bool reciprocal = false;
            for (int k = 0; k < 3; ++k)
                if (!(other.flags & (1 << k)) && i == other.edge[k])
                    reciprocal = true;
            if (!reciprocal) {
                bnavmeshIsValid = false;
                break;
            }
        }
    }
    BSTScatterTableBase_ForEachImpl_lambda_9da6fb2e(PortalSwapsA.entries, ValidatePortalSwap(this, bnavmeshIsValid));
    return bnavmeshIsValid;
}
}   // namespace ns_BSNavmesh_Validate
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1424b9090  bspathfinding/BSNavmesh.cpp:4176
namespace ns_BSNavmesh_TryGetDisabledLinkForEdge {
struct DisabledLinkArray;

class BSNavmesh
{
public:
    struct DisabledLink
    {
        unsigned short TriIndex;
        unsigned short AdjTriIndex;
        int EdgeIndex;
        int AdjEdgeIndex;
    };

    struct LinkArray
    {
        DisabledLink* pBuffer;
        unsigned int iAllocSize;
        unsigned int pad0c;
        unsigned int iSize;
        unsigned int pad14;
        const DisabledLink* begin() const { return !iSize ? 0 : pBuffer; }
        const DisabledLink* end() const { return !iSize ? 0 : pBuffer + iSize; }
    };

protected:
    bool TryGetDisabledLinkForEdge(unsigned short aTriIndex, int aEdgeIndex, unsigned short& arOUTAdjTriIndex, int& arOUTAdjEdgeIndex) const;
public:

    char pad000[0x1c8];
    LinkArray DisabledLinksA;
};

// src: PC_PDB_2019 0x1424b9090
bool BSNavmesh::TryGetDisabledLinkForEdge(unsigned short aTriIndex, int aEdgeIndex, unsigned short& arOUTAdjTriIndex, int& arOUTAdjEdgeIndex) const
{
    bool bFound = false;
    const DisabledLink* pLink = DisabledLinksA.begin();
    const DisabledLink* const pEnd = DisabledLinksA.end();
    for (; pLink != pEnd; ++pLink)
    {
        if (pLink->TriIndex == aTriIndex && pLink->EdgeIndex == aEdgeIndex)
        {
            arOUTAdjTriIndex = pLink->AdjTriIndex;
            arOUTAdjEdgeIndex = pLink->AdjEdgeIndex;
            bFound = true;
        }
        else if (pLink->AdjTriIndex == aTriIndex && pLink->AdjEdgeIndex == aEdgeIndex)
        {
            arOUTAdjTriIndex = pLink->TriIndex;
            arOUTAdjEdgeIndex = pLink->EdgeIndex;
            bFound = true;
        }
    }
    return bFound;
}
}   // namespace ns_BSNavmesh_TryGetDisabledLinkForEdge

// @f4 0x1424b9180  bspathfinding/BSNavmesh.cpp:122
namespace ns_BSNavmesh_lambda_7b14c660_operator_call {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned) throw();

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class PointerArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~PointerArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    static void operator delete(void* memory) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }
};

int BSNavmesh_lambda_7b14c660_operator_call(void* a, void* b, PointerArray* apTrisA)
{
    delete apTrisA;
    return BSContainer::Continue;
}
}   // namespace ns_BSNavmesh_lambda_7b14c660_operator_call

// @f4 0x1424b9200  bspathfinding/BSNavmesh.cpp:125
namespace ns_BSNavmesh_lambda_7b14c660_helper_func_cdecl {
// BSNavmesh_lambda_7b14c660_helper_func_cdecl: deletes a heap array (its block goes back to its allocator, then the array to the heap) and returns
// 1. The first argument is not used. The array uses include/ BSTArray.h; its base destructors (0x141b10fc0,
// 0x141b11250 in BSTArray.h's list) are called as placeholders; MemoryManager::Deallocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase's destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator's destructor

struct HeapArray
{
    ~HeapArray()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int BSNavmesh_lambda_7b14c660_helper_func_cdecl(void* context, HeapArray* apTrisA)
{
    delete apTrisA;
    return BSContainer::Continue;
}
}   // namespace ns_BSNavmesh_lambda_7b14c660_helper_func_cdecl

// @f4 0x1424b92b0  bspathfinding/BSNavmesh.cpp:137
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSNavmesh_lambda_a8f557d9_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 (function and parameter names)
// src: PDB 1.10.155 (class, enumeration, member and layout names of the stand-in types)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (class template over the kit's allocator and base: QSize, operator[], AddUninitialized and Add
// with their parameters); the inline members with their bodies as the template defines them
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }
};

// src: PDB 1.10.155 (base; the size, 0x20)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// The lambda of BSNavmesh::GetPrecutIDsForTriangle, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda of BSNavmesh::GetPrecutIDsForTriangle: its constructor, its captures in their order and kind, and its call operator)
class lambda_a8f557d92100d7ad574153da7e7675f9
{
public:
    lambda_a8f557d92100d7ad574153da7e7675f9(const unsigned short& _aTriangleIndex, BSScrapArray<unsigned int>& _arOUTPrecutIDsA)
        : aTriangleIndex(_aTriangleIndex), arOUTPrecutIDsA(_arOUTPrecutIDsA)
    {
    }

    BSContainer::ForEachResult operator()(const unsigned int aPrecutID, BSTArray<unsigned short, BSTArrayHeapAllocator>* apTrisA) const;

    const unsigned short& aTriangleIndex;
    BSScrapArray<unsigned int>& arOUTPrecutIDsA;
};

// src: PDB 1.10.155 (the lambda's call operator)
BSContainer::ForEachResult lambda_a8f557d92100d7ad574153da7e7675f9::operator()(const unsigned int aPrecutID, BSTArray<unsigned short, BSTArrayHeapAllocator>* apTrisA) const
{
    const unsigned short& rTriangleIndex = aTriangleIndex; // Q14: a reference to the captured triangle index, kept for the bytes (the PDB lists no such local; without it, or with a value copy instead, the target DIFFERS)
    unsigned int uiIndex = 0xffffffff;
    for (unsigned int uiTriIndex = 0; uiTriIndex < apTrisA->QSize() && uiIndex == 0xffffffff; ++uiTriIndex)
    {
        if ((*apTrisA)[uiTriIndex] == rTriangleIndex)
            uiIndex = uiTriIndex;
    }

    if (uiIndex != 0xffffffff)
        arOUTPrecutIDsA.Add(aPrecutID);

    return BSContainer::Continue;
}
}   // namespace ns_BSNavmesh_lambda_a8f557d9_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x1424b9390  bspathfinding/BSNavmesh.cpp:152
void BSNavmesh_UpdatePrecutState(void* object, void* context, bool flag);

int BSNavmesh_lambda_91034c73_operator_call(void** object, void* aPrecutID)
{
    BSNavmesh_UpdatePrecutState(*object, aPrecutID, true);
    return 1;
}

// @f4 0x1424b9480  bspathfinding/BSNavmesh.cpp:2894
namespace ns_IntersectionCompareFunction {
extern "C" bool SphereEdgeIntersection_operator_gt(void* self, void* other);

extern "C" int IntersectionCompareFunction(void* apIntersection1, void* apIntersection2)
{
    void* rbx = apIntersection2;
    void* rdi = apIntersection1;
    if (SphereEdgeIntersection_operator_gt(rdi, rbx)) {
        return 1;
    }
    bool result = SphereEdgeIntersection_operator_gt(rbx, rdi);
    return result ? -1 : 0;
}
}   // namespace ns_IntersectionCompareFunction

// @f4 0x1424b94f0  bspathfinding/BSNavmesh.cpp:3361
namespace ns_BSNavmesh_lambda_979a66ba_operator_call {
struct lambda_979a66ba { BSNavmeshObstacleCutter* cutter; BSNavmesh* __this; };   // the members used here

uint64_t BSNavmeshObstacleCutter_CutNavmesh(BSNavmeshObstacleCutter*, BSNavmesh*, uint64_t, uint8_t, uint8_t);

uint32_t BSNavmesh_lambda_979a66ba_operator_call(lambda_979a66ba* self, uint64_t arPtr)
{
    BSNavmesh* value1 = self->__this;
    BSNavmeshObstacleCutter* value2 = self->cutter;
    BSNavmeshObstacleCutter_CutNavmesh(value2, value1, arPtr, 1, 1);
    return BSContainer::Continue;
}
}   // namespace ns_BSNavmesh_lambda_979a66ba_operator_call

// @f4 0x1424b9530  bspathfinding/BSNavmesh.cpp:3963
namespace ns_BSNavmesh_lambda_aaba3fac_operator_call {
// <lambda_aaba3fac521916d0e852aea3035b1b5c>::operator() (inserts a remapped key into a ushort->ushort hash map)
namespace BSCRC32 { void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiSeed); }

struct ScatterEntry;
struct LocalNoOpPreviousValueFunctor {};

class BSTDefaultScatterTable_unsigned_short_unsigned_short
{
public:
    // BSTScatterTableKernel<...unsigned short,unsigned short...>::SetAt<NoOpPreviousValueFunctor>
    bool BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(ScatterEntry* apEntries, unsigned int auiHash, const unsigned short& arKey, const unsigned short& arValue, LocalNoOpPreviousValueFunctor& arFunctor);
    void BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator(); // BSTScatterTableBase<...>::Rehash
    void Insert(unsigned short arKey, const unsigned short& arValue)
    {
        unsigned int uiCRC;
        BSCRC32::GenerateCRC(uiCRC, arKey, 0);
        unsigned int uiHash = uiCRC;
        LocalNoOpPreviousValueFunctor kFunctor;
        while (!BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(pTable, uiHash, arKey, arValue, kFunctor))
            BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator();
    }
    char pad00[0x20];
    ScatterEntry* pTable; // +0x20
};

class Owner
{
public:
    char pad[0xa8];
    BSTDefaultScatterTable_unsigned_short_unsigned_short kMap; // +0xa8
};

struct Lambda
{
    int BSNavmesh_lambda_aaba3fac_operator_call(unsigned short ausFrom, unsigned short ausTo) const;
    Owner* __this;
};

int Lambda::BSNavmesh_lambda_aaba3fac_operator_call(unsigned short ausEdgeKey, unsigned short ausCoverIndex) const
{
    unsigned short usKey = (unsigned short)(((ausEdgeKey & 0xFFFE) * 2) | (ausEdgeKey & 1));
    __this->kMap.Insert(usKey, ausCoverIndex);
    return BSContainer::Continue;
}
}   // namespace ns_BSNavmesh_lambda_aaba3fac_operator_call

// @f4 0x1424b95f0  bspathfinding/bspathingnumericidvisitorhelper.h:48
namespace ns_BSPathingNumericIDVisitorHelper_ArrayFixupNumericID_BSNavmeshEdgeExtraInfo {
void BSNavmeshEdgeExtraInfo_FixupNumericID(uint64_t, uint64_t);

void BSPathingNumericIDVisitorHelper_ArrayFixupNumericID_BSNavmeshEdgeExtraInfo(uint64_t arVisitor,layout::BSTArray_BSNavmeshEdgeExtraInfo* arInOutArray)

{
  int64_t index;
  uint64_t value2;

  if (arInOutArray->iSize != 0) {
    value2 = (uint64_t)arInOutArray->iSize;
    index = 0;
    do {
      BSNavmeshEdgeExtraInfo_FixupNumericID((uint64_t)(reinterpret_cast<int64_t>(arInOutArray->pBuffer) + index),(uint64_t)(arVisitor));
      index = index + 0xc;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace ns_BSPathingNumericIDVisitorHelper_ArrayFixupNumericID_BSNavmeshEdgeExtraInfo

// @f4 0x1424b9660  bspathfinding/bspathingnumericidvisitorhelper.h:48
namespace ns_BSPathingNumericIDVisitorHelper_ArrayFixupNumericID_BSNavmeshTriangleDoorPortal {
struct BSTArray_BSNavmeshTriangleDoorPortal { void* pBuffer; char pad08[0x8]; unsigned int iSize; };   // the members used here

void BSNavmeshTriangleDoorPortal_FixupNumericID(uint64_t, uint64_t);

void BSPathingNumericIDVisitorHelper_ArrayFixupNumericID_BSNavmeshTriangleDoorPortal(uint64_t arVisitor,BSTArray_BSNavmeshTriangleDoorPortal* arInOutArray)

{
  int64_t index;
  uint64_t value2;

  if (arInOutArray->iSize != 0) {
    value2 = (uint64_t)arInOutArray->iSize;
    index = 0;
    do {
      BSNavmeshTriangleDoorPortal_FixupNumericID((uint64_t)(reinterpret_cast<int64_t>(arInOutArray->pBuffer) + index),(uint64_t)(arVisitor));
      index = index + 0x10;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace ns_BSPathingNumericIDVisitorHelper_ArrayFixupNumericID_BSNavmeshTriangleDoorPortal

// @f4 0x1424b96f0  bspathfinding/BSNavmesh.cpp:4100
namespace ns_BSNavmesh_lambda_7d0a68da_operator_call {
extern uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

struct ScrapAllocator
{
    uint64_t pScrapHeap;
    BSTArrayHeapAllocator heap;
    BSTArrayBase ids;
};

struct Lambda
{
    uint16_t* aTriangleIndex;
    ScrapAllocator* removePrecutIDsA;
};

struct TriangleArray
{
    BSTArrayHeapAllocator heap;
    BSTArrayBase items;
};

struct Functor
{
    const void* vtable;
    ScrapAllocator* allocator;

    Functor(ScrapAllocator* a) : vtable(&BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable), allocator(a) {}
};

int BSNavmesh_lambda_7d0a68da_operator_call(Lambda* closure, uint32_t aPrecutID, TriangleArray* apTrisA)
{
    uint16_t* match = closure->aTriangleIndex;
    uint32_t index = 0;
    uint32_t count;
    uint32_t found = UINT32_MAX;
    uint32_t id = aPrecutID;
    for (count = (&apTrisA->items.size)[0]; index < count; ++index)
    {
        if (found != UINT32_MAX)
            break;
        if (static_cast<uint16_t*>(apTrisA->heap.data)[index] == *match)
            found = index;
    }
    if (found == UINT32_MAX)
        return BSContainer::Continue;

    if (count == 1)
    {
        ScrapAllocator* allocator = closure->removePrecutIDsA;
#ifdef __clang__
        Functor functor(allocator);
        uint32_t newIndex = allocator->ids.AddUninitialized(
            reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor),
#else
        uint32_t newIndex = allocator->ids.AddUninitialized(
            (BSTArrayBase::IAllocatorFunctor&)Functor(allocator),
#endif
            (&allocator->heap.capacity)[0],
            sizeof(uint32_t));
        if (newIndex == UINT32_MAX)
            return BSContainer::Continue;
        uint32_t* slot = static_cast<uint32_t*>(allocator->heap.data) + newIndex;
        if (slot == nullptr)
            return BSContainer::Continue;
        *slot = id;
        return BSContainer::Continue;
    }
    else
    {
        uint32_t remaining = count - found - 1;
        uint32_t moveCount = 1 > remaining ? remaining : 1;
        apTrisA->items.MoveItems(apTrisA->heap.data, found, count - moveCount, moveCount, sizeof(uint16_t));
        --apTrisA->items.size;
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSNavmesh_lambda_7d0a68da_operator_call

// @f4 0x1424b9830  bspathfinding/BSNavmesh.cpp:4131
namespace ns_BSNavmesh_lambda_ea94318d_operator_call {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray of precut ids.
class Unknown_Ids : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const uint32_t& id)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(pBuffer) + index) uint32_t(id);
        }
    }
};

// A BSTArray of navmesh triangle indices on the heap allocator.
class Unknown_Tris : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint16_t& operator[](uint32_t index) const { return static_cast<uint16_t*>(data)[index]; }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(uint16_t));
        --size;
    }
};

// What a visit returns: whether to go on.
enum Unknown_Result {
    kUnknown_Stop = 0,
    kUnknown_Continue = 1
};

// The captures of a lambda that collects the precut ids whose triangles fall in a range.
// src: PC_PDB_2019 0x1424b9830 (a lambda in BSNavmesh.cpp)
class Unknown {
public:
    Unknown_Result BSNavmesh_lambda_ea94318d_operator_call(uint32_t aPrecutID, Unknown_Tris* apTrisA) const;

    const uint16_t* aStartingTriIndex;
    const uint16_t* aEndingTriIndex;
    Unknown_Ids* removeIDsA;
};

// Drops each triangle in the range from the list; a precut whose last triangle is in it is collected.
Unknown_Result Unknown::BSNavmesh_lambda_ea94318d_operator_call(uint32_t aPrecutID, Unknown_Tris* apTrisA) const
{
    for (uint32_t triNumber = 0; triNumber < apTrisA->size; ++triNumber) {
        uint16_t triIndex = (*apTrisA)[triNumber];
        if (triIndex >= *aStartingTriIndex && triIndex <= *aEndingTriIndex) {
            if (apTrisA->size == 1) {
                removeIDsA->Add(aPrecutID);
            } else {
                apTrisA->RemoveFast(triNumber);
                --triNumber;
            }
        }
    }
    return kUnknown_Continue;
}
}   // namespace ns_BSNavmesh_lambda_ea94318d_operator_call

// @f4 0x1424b9a80  bscore/BSTArray.inl:629
namespace ns_BSTArray_int_BSScrapArrayAllocator_Add_unsigned_short {
struct Object;
struct Elem1_8;

struct Object
{
	BSScrapArrayAllocator k0;
	BSTArrayBase k18;
};

struct Elem1_8
{
	unsigned int u0;
};

unsigned int BSTArray_int_BSScrapArrayAllocator_Add_unsigned_short(Object* apThis, unsigned short aP0)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kLocalm18(&apThis->k0);
	unsigned int iindex = apThis->k18.AddUninitialized(kLocalm18, capacity2, 4);
	if ((unsigned int)iindex != 0xffffffff)
	{
	Elem1_8* v1 = (Elem1_8*)&((Elem1_8*)apThis->k0.data)[(unsigned __int64)((unsigned int)iindex)];
	if (v1)
	{
	v1->u0 = (unsigned short)((unsigned short)aP0);
	}
	}
	return iindex;
}
}   // namespace ns_BSTArray_int_BSScrapArrayAllocator_Add_unsigned_short

// @f4 0x1424b9ae0  bscore/BSTArray.inl:629
namespace ns_BSTArray_Add_BSNavmeshObstacleUndoData {

struct RefPointer {
    RefPointer(BSNavmeshObstacleUndoData* source) : object(source)
    {
        if (object) {
            _InterlockedIncrement(&object->m_uiRefCount);
        }
    }
    BSNavmeshObstacleUndoData* object;
};

struct RefArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends a reference-counted pointer to an array, taking a reference, and returns its index.
unsigned int BSTArray_Add_BSNavmeshObstacleUndoData(RefArray* array, BSNavmeshObstacleUndoData* aP0)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    unsigned int iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xFFFFFFFF) {
        new (&static_cast<RefPointer*>(array->allocator.data)[iindex]) RefPointer(aP0);
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_BSNavmeshObstacleUndoData

// @f4 0x1424b9b50  bscore/bstarrayalg.h:351
namespace ns_AddUnique_unsigned_short_BSTArrayHeapAllocator {
struct ShortArray_AddUnique_unsigned_short_BSTArrayHeapAllocator : BSTArrayHeapAllocator, BSTArrayBase
{
	uint32_t AddUnique_unsigned_short_BSTArrayHeapAllocator(const uint16_t* value);
};

uint32_t ShortArray_AddUnique_unsigned_short_BSTArrayHeapAllocator::AddUnique_unsigned_short_BSTArrayHeapAllocator(const uint16_t* arValue)
{
	uint32_t index = 0xFFFFFFFF;
	for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
	{
		if (static_cast<uint16_t*>(data)[i] == *arValue)
			index = i;
	}
	uint32_t result = index;
	if (index == 0xFFFFFFFF)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
		result = AddUninitialized(functor, capacity, sizeof(uint16_t));
		if (result != 0xFFFFFFFF)
		{
			uint16_t* slot = &static_cast<uint16_t*>(data)[result];
			if (slot)
				*slot = *arValue;
		}
	}
	return result;
}
}   // namespace ns_AddUnique_unsigned_short_BSTArrayHeapAllocator

// @f4 0x1424b9c00  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator {
void BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_Add(void*, void*);
uint32_t Find_BSNavmeshClosedDoorInfo_BSTArray();

void AddUnique_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator(void* arArray, void* arValue)
{
    if (Find_BSNavmeshClosedDoorInfo_BSTArray() == -1) {
        BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_Add(arArray, arValue);
    }
}
}   // namespace ns_AddUnique_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator

// @f4 0x1424b9c30  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSPathingDoor {
// The same machine code as AllocateSufficient<BGSHeadPart*,BSScrapArrayAllocator>(BSTArray<BGSHeadPart*,BSScrapArrayAllocator>&,uint) (0x140691190); the declarations below are named after that copy's types.

struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient_BSPathingDoor(BGSHeadPartPtrArrayScrap& arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray.size + auiNumToAdd;
    if (needed > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&arArray);
        BSTArrayBase_SetAllocSize(arArray, allocator, arArray.capacity, needed, sizeof(BGSHeadPart*));
    }
}
}   // namespace ns_AllocateSufficient_BSPathingDoor

// @f4 0x1424b9c70  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_ushort_BSTScrapSet {
extern void BSTBTreePolicy_ClearNode_ushort_BSTScrapSet(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_ushort_BSTScrapSet(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_ushort_BSTScrapSet(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* pavail = *reinterpret_cast<uint8_t**>(base + 0x18); pavail != nullptr; ) {
            uint8_t* pcurr = pavail;
            pavail = *reinterpret_cast<uint8_t**>(pavail + 0x18);
            BSTObjectArenaScrapAlloc_Deallocate(self, pcurr);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_ushort_BSTScrapSet

// @f4 0x1424b9cd0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_ushort_BSTScrapSet {
struct BSTBTreePolicy_Node
{
    void* owner;
    void* firstKey;
    void* lastKey;
    BSTBTreePolicy_Node* pNodes[11];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    void* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    uint32_t activeBlocks;
    BSTBTreePolicy_Node* pAvailNodes;
};

struct TreeContext;
void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* pool, BSTBTreePolicy_Node* block);

void BSTBTreePolicy_ClearNode_ushort_BSTScrapSet(BSTBTreePolicy* pool, BSTBTreePolicy_Node*& appNode, TreeContext* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_Node* pnode = appNode;
    if (pnode)
    {
        uint32_t uientry = pnode->uiUsedEntries;
        if (uientry)
        {
            BSTBTreePolicy_Node** child = pnode->pNodes;
            do
            {
                BSTBTreePolicy_ClearNode_ushort_BSTScrapSet(pool, *child, arFunctor, abFreeMemory);
                ++child;
            } while (--uientry);
            BSTBTreePolicy_ClearNode_ushort_BSTScrapSet(pool, *child, arFunctor, abFreeMemory);
        }

        if (abFreeMemory)
        {
            BSTObjectArenaScrapAlloc_Deallocate(pool, pnode);
            pool->uiAllocatedSize -= 10;
        }
        else
        {
            pnode->pNodes[0] = pool->pAvailNodes;
            pnode->uiUsedEntries = 0;
            pool->pAvailNodes = pnode;
        }
    }
    appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_ushort_BSTScrapSet

// @f4 0x1424b9dd0  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchFunctor {
struct BSTScatterTableEntry_unsigned_short_unsigned_short
{
    uint16_t Key;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pNext;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    BSTScatterTableEntry_unsigned_short_unsigned_short* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, BSTScatterTableEntry_unsigned_short_unsigned_short* apTable, uint32_t auiHashValue, const uint16_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry_unsigned_short_unsigned_short* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry_unsigned_short_unsigned_short* pprev = 0;
            do {
                if (pentry->Key == *arKey) {
                    removed = true;
                    BSTScatterTableEntry_unsigned_short_unsigned_short* pfree = pentry->pNext;
                    if (pfree == table->sentinel) {
                        if (pprev)
                            pprev->pNext = table->sentinel;
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->pNext = 0;
                    }
                    ++table->free;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchFunctor

// @f4 0x1424b9e90  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ushort_BSTSetKeyValuePolicy {
struct BSTScatterTableEntry
{
    uint16_t Item;
    BSTScatterTableEntry* pNext;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    BSTScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks it)
bool ScatterTable_Remove(ScatterTable* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint16_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry* pprev = 0;
            do {
                if (pentry->Item == *arKey) {
                    removed = true;
                    BSTScatterTableEntry* pfree = pentry->pNext;
                    if (pfree == table->sentinel) {
                        if (pprev)
                            pprev->pNext = table->sentinel;
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->pNext = 0;
                    }
                    ++table->free;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_ushort_BSTSetKeyValuePolicy

// @f4 0x1424b9f50  bscore/BSTScatterTable.h:606
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_ushort {
struct BSTScatterTableEntry
{
    uint32_t Key;
    uint64_t Value;
    BSTScatterTableEntry* pNext;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    BSTScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain and unlinks it)
bool ScatterTable_Remove(ScatterTable* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* arKey)
{
    bool removed = false;
    if (apTable) {
        BSTScatterTableEntry* pentry = &apTable[auiHashValue & (table->capacity - 1)];
        if (pentry->pNext) {
            BSTScatterTableEntry* pprev = 0;
            do {
                if (pentry->Key == *arKey) {
                    removed = true;
                    BSTScatterTableEntry* pfree = pentry->pNext;
                    if (pfree == table->sentinel) {
                        if (pprev)
                            pprev->pNext = table->sentinel;
                        pentry->pNext = 0;
                    } else {
                        pentry->pNext = 0;
                        memcpy_s(pentry, sizeof(*pentry), pfree, sizeof(*pentry));
                        pfree->pNext = 0;
                    }
                    ++table->free;
                } else {
                    pprev = pentry;
                    pentry = pentry->pNext;
                }
            } while (!removed && pentry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_ushort

// @f4 0x1424ba020  bscore/BSTScatterTable.h:1181
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_4e8ddbe3 {
struct lambda_4e8ddbe3 { unsigned int targetHashID; };   // the members used here

extern "C" {
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct BSTScatterTableEntry_unsigned_int_unsigned_int {
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pNext;
};
struct BSTScatterTableBase {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t pad0c;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pTerminator;
    uint64_t pad18;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pTable;
    // src: PC_PDB_2019 0x1424ba020
    void PruneByKeyOrVal(const lambda_4e8ddbe3* target);
};
void BSTScatterTableBase::PruneByKeyOrVal(const lambda_4e8ddbe3* aFunctor) {
    BSTScatterTableEntry_unsigned_int_unsigned_int* cur = 0;
    BSTScatterTableEntry_unsigned_int_unsigned_int* end = 0;
    if (pTable) {
        cur = pTable;
        end = pTable + uiSize;
        bool go = true;
        while (go) {
            if (cur >= end || cur->pNext) { go = false; } else { ++cur; }
        }
    }
    BSTScatterTableEntry_unsigned_int_unsigned_int* end2 = pTable ? pTable + uiSize : 0;
    while (cur != end2) {
        uint32_t k = cur->Key;
        uint32_t t = aFunctor->targetHashID;
        if (k == t || cur->Value == t) {
            BSTScatterTableEntry_unsigned_int_unsigned_int* next = cur->pNext;
            if (next) {
                BSTScatterTableEntry_unsigned_int_unsigned_int* toFree;
                if (next == pTerminator) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_2(&h, k, 0);
                    BSTScatterTableEntry_unsigned_int_unsigned_int* bucket = &pTable[h & (uiSize - 1)];
                    if (bucket != cur) {
                        while (bucket->pNext != cur) { bucket = bucket->pNext; }
                        bucket->pNext = pTerminator;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->Key = next->Key;
                    cur->Value = next->Value;
                    cur->pNext = next->pNext;
                    if (next < cur) { ++cur; }
                    toFree = next;
                }
                toFree->pNext = 0;
                ++uiFree;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->pNext) { go2 = false; } else { ++cur; }
            }
        } else {
            do { ++cur; } while (cur < end && !cur->pNext);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_4e8ddbe3

// @f4 0x1424ba170  bscore/BSTScatterTable.h:1181
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_76483e8c {
extern "C" {
void __fastcall BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct BSTScatterTableEntry_unsigned_int_unsigned_int {
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pNext;
};
struct RangeArg {
    uint16_t aStartingTriIndex;
    uint16_t aEndingTriIndex;
};
struct BSTScatterTableBase {
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t pad0c;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pTerminator;
    uint64_t pad18;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pTable;
    // src: PC_PDB_2019 0x1424ba170
    void PruneByRange(const RangeArg* r);
};
void BSTScatterTableBase::PruneByRange(const RangeArg* aFunctor) {
    BSTScatterTableEntry_unsigned_int_unsigned_int* cur = 0;
    BSTScatterTableEntry_unsigned_int_unsigned_int* end = 0;
    if (pTable) {
        cur = pTable;
        end = pTable + uiSize;
        bool go = true;
        while (go) {
            if (cur >= end || cur->pNext) { go = false; } else { ++cur; }
        }
    }
    BSTScatterTableEntry_unsigned_int_unsigned_int* end2 = pTable ? pTable + uiSize : 0;
    while (cur != end2) {
        uint32_t k = cur->Key;
        uint16_t lo = aFunctor->aStartingTriIndex;
        uint32_t v = cur->Value;
        uint16_t ks = static_cast<uint16_t>(k >> 2);
        if ((ks >= lo && ks <= aFunctor->aEndingTriIndex) || (static_cast<uint16_t>(v >> 2) >= lo && static_cast<uint16_t>(v >> 2) <= aFunctor->aEndingTriIndex)) {
            BSTScatterTableEntry_unsigned_int_unsigned_int* next = cur->pNext;
            if (next) {
                BSTScatterTableEntry_unsigned_int_unsigned_int* toFree;
                if (next == pTerminator) {
                    uint32_t h;
                    BSCRC32_GenerateCRC_2(&h, k, 0);
                    BSTScatterTableEntry_unsigned_int_unsigned_int* bucket = &pTable[h & (uiSize - 1)];
                    if (bucket != cur) {
                        while (bucket->pNext != cur) { bucket = bucket->pNext; }
                        bucket->pNext = pTerminator;
                    }
                    toFree = cur;
                    ++cur;
                } else {
                    cur->Key = next->Key;
                    cur->Value = next->Value;
                    cur->pNext = next->pNext;
                    if (next < cur) { ++cur; }
                    toFree = next;
                }
                toFree->pNext = 0;
                ++uiFree;
            }
            bool go2 = true;
            while (go2) {
                if (cur >= end || cur->pNext) { go2 = false; } else { ++cur; }
            }
        } else {
            do { ++cur; } while (cur < end && !cur->pNext);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_76483e8c

// @f4 0x1424ba380  bscore/bstarrayalg.h:197
namespace ns_Find_BSNavmeshClosedDoorInfo_ArrayEqualFunctor {
struct BSPathingDoor
{
    virtual ~BSPathingDoor();
    virtual void Unk08();
    virtual int GetType();
};

struct BSNavmeshClosedDoorInfo
{
    BSPathingDoor* spDoor;
    uint16_t iTriangleIndex;
};

// BSTArray of object and id pairs.
struct TypedKeyArray : BSTArrayHeapAllocator, BSTArrayBase
{
    int Find_BSNavmeshClosedDoorInfo_ArrayEqualFunctor(const BSNavmeshClosedDoorInfo& key, uint32_t start);
};

// Returns the index of the first entry at or after start whose object type and id equal the key's, or -1.
int TypedKeyArray::Find_BSNavmeshClosedDoorInfo_ArrayEqualFunctor(const BSNavmeshClosedDoorInfo& arValue, uint32_t aiStartIndex)
{
    int iretIndex = -1;
    uint32_t isize = size;
    for (uint32_t i = aiStartIndex; i < isize && iretIndex == -1; ++i)
    {
        BSNavmeshClosedDoorInfo* entries = static_cast<BSNavmeshClosedDoorInfo*>(data);
        BSPathingDoor* object = entries[i].spDoor;
        if (arValue.spDoor->GetType() == object->GetType() && arValue.iTriangleIndex == entries[i].iTriangleIndex)
            iretIndex = i;
    }
    return iretIndex;
}
}   // namespace ns_Find_BSNavmeshClosedDoorInfo_ArrayEqualFunctor

// @f4 0x1424ba430  bscore/bstarrayalg.h:220
namespace ns_Find_BSNavmeshClosedDoorInfo_BSTArray {

struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
    T* pPtr;
public:
    T* get() const { return pPtr; }
    T* operator->() const { return pPtr; }
};
struct BSNavmeshClosedDoorInfo {
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount> spDoor;
    unsigned short iTriangleIndex;
    bool operator==(const BSNavmeshClosedDoorInfo& other) const {
        const BSPathingDoor* door = spDoor.get();
        const unsigned otherID = other.spDoor->GetNumericID();
        return door->GetNumericID() == otherID
            && iTriangleIndex == other.iTriangleIndex;
    }
};

template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(this->data)[index]; }
};

template<class T, class Allocator, class Key>
// src: PC_PDB_2019 0x1424ba430
unsigned Find(const BSTArray<T, Allocator>& arArray, const Key& arValue)
{
    unsigned found = ~0u;
    const unsigned count = arArray.size;
    for (unsigned i = 0; i < count && found == ~0u; ++i) {
        if (arValue == arArray[i])
            found = i;
    }
    return found;
}

template unsigned Find(const BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>&, const BSNavmeshClosedDoorInfo&);
}   // namespace ns_Find_BSNavmeshClosedDoorInfo_BSTArray

// @f4 0x1424ba4f0  bscore/bstset.h:95
namespace ns_BSTSetBase_ForEach_ushort {
void BSTScatterTableBase_ForEachImpl_OrphanVertexArray(void* self, void** value);

void BSTSetBase_ForEach_ushort(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_OrphanVertexArray((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_ushort

// @f4 0x1424ba530  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_91034c73 {
struct lambda_91034c73 { BSNavmesh* __this; };   // the members used here

extern "C" void BSNavmesh_UpdatePrecutState(void* ctx, uint32_t key, bool flag);
struct BSTScatterTableEntry {
    uint32_t Item;
    uint32_t pad04;
    BSTScatterTableEntry* pNext;
};

struct Iter {
    BSTScatterTableEntry* cur;
    BSTScatterTableEntry* end;

    Iter(BSTScatterTableEntry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTSetBase {
    uint8_t pad0[0xC];
    uint32_t uiSize;
    uint8_t pad1[0x18];
    BSTScatterTableEntry* pTable;

    Iter Begin() const {
        return Iter(pTable, uiSize);
    }

    BSTScatterTableEntry* End() const {
        return pTable ? pTable + uiSize : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x1424ba530
void TraverseEntries(BSTSetBase* table, lambda_91034c73* arFunctor) {
    Iter it = table->Begin();
    BSTScatterTableEntry* end = table->End();
    while (it.cur != end) {
        BSNavmesh_UpdatePrecutState(arFunctor->__this, it.cur->Item, true);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_91034c73

// @f4 0x1424ba5d0  bscore/BSTObjectArena.h:401
namespace ns_BSTObjectArena_ForEach_BSNavmeshObstacleData {
struct lambda_979a66ba { BSNavmeshObstacleCutter* cutter; BSNavmesh* __this; };   // the members used here

extern "C" void BSNavmeshObstacleCutter_CutNavmesh(void* a, void* b, void* c, uint8_t d, uint8_t e);

struct BSTObjectArena {
    uint8_t unk00[8];
    uint8_t* pHead;
    uint8_t unk10[0x20];
    uint8_t* pCurrHeadPos;
    uint32_t Size;
};

extern "C" int BSTObjectArena_ForEach_BSNavmeshObstacleData(BSTObjectArena* self, lambda_979a66ba* aFunctor)
{
    uint8_t* rbx = self->pHead;
    uint32_t esi = self->Size;
    uint8_t* rdi = self->pCurrHeadPos;
    uint8_t* rbp = rbx + 0x400;
    lambda_979a66ba* r14 = aFunctor;
    if (esi != 0) {
        do {
            void* rdx = r14->__this;
            void* rcx = r14->cutter;
            --esi;
            BSNavmeshObstacleCutter_CutNavmesh(rcx, rdx, rdi, 1, 1);
            rdi += 8;
            if (rdi >= rbp) {
                rbx = *reinterpret_cast<uint8_t**>(rbx + 0x400);
                if (rbx != nullptr) {
                    rdi = rbx;
                    rbp = rbx + 0x400;
                }
            }
        } while (esi != 0);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTObjectArena_ForEach_BSNavmeshObstacleData

// @f4 0x1424ba6c0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_7b14c660 {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* manager, int32_t* state);
void MemoryManager_Deallocate(HeapManager* manager, void* memory, bool aligned);

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// A heap-allocated BSTArray of plain elements.
struct OwnedArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
};

struct TableEntry
{
    void* key;
    OwnedArray* value;
    TableEntry* next;
};

struct EntryIterator
{
    TableEntry* current;
    TableEntry* limit;

    EntryIterator() : current(0), limit(0) {}

    void SkipEmpty()
    {
        bool found = false;
        while (!found && current < limit)
        {
            if (current->next)
                found = true;
            else
                ++current;
        }
    }

    void Advance()
    {
        do
        {
            ++current;
        } while (current < limit && !current->next);
    }
};

struct EntryTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;

    EntryIterator Begin() const
    {
        EntryIterator begin;
        if (entries)
        {
            begin.current = entries;
            begin.limit = entries + capacity;
            begin.SkipEmpty();
        }
        return begin;
    }

    TableEntry* End() const
    {
        return entries ? entries + capacity : 0;
    }

    void BSTScatterTableBase_ForEachImpl_lambda_7b14c660();
};

// Frees every array value held in the table.
void EntryTable::BSTScatterTableBase_ForEachImpl_lambda_7b14c660()
{
    EntryIterator current = Begin();
    TableEntry* end = End();
    if (current.current != end)
    {
        do
        {
            OwnedArray* value = current.current->value;
            if (value)
                value->Destroy();
            current.Advance();
        } while (current.current != end);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_7b14c660

// @f4 0x1424ba7b0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_7d0a68da {
struct BSTScatterTableEntry {
    int Key;
    void* Value;
    void* pNext;
};

static bool IsEmpty(const BSTScatterTableEntry* current, const BSTScatterTableEntry* limit) { return current < limit && !current->pNext; }

struct EntryIterator {
    BSTScatterTableEntry* current;
    BSTScatterTableEntry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->pNext);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t pHeap;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    BSTScatterTableEntry* entries;
};

int BSNavmesh_lambda_7d0a68da_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_lambda_7d0a68da(EntryTable* table, Visitor* aFunctor)
{
    BSTScatterTableEntry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = BSNavmesh_lambda_7d0a68da_operator_call(aFunctor, it.current->Key, it.current->Value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_7d0a68da

// @f4 0x1424ba850  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9da6fb2e {
struct BSNavmesh {
    uint8_t pad00[0x38];
    uint32_t Triangles_iSize;
};

struct Functor {
    BSNavmesh* __this;
    bool* bnavmeshIsValid;
};

struct BSTScatterTableEntry_unsigned_int_unsigned_int {
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pNext;
};

struct Iter {
    BSTScatterTableEntry_unsigned_int_unsigned_int* cur;
    BSTScatterTableEntry_unsigned_int_unsigned_int* end;

    __forceinline Iter(BSTScatterTableEntry_unsigned_int_unsigned_int* e, uint32_t cap) : cur(0), end(0) {
        if (e) {
            cur = e;
            end = e + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->pNext) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    __forceinline void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->pNext);
    }
};

struct BSTScatterTableBase {
    uint32_t pad00;
    uint32_t uiSize;
    uint64_t pad08[3];
    BSTScatterTableEntry_unsigned_int_unsigned_int* pTable;

    void ForEach(Functor* w);
};

void BSTScatterTableBase::ForEach(Functor* aFunctor) {
    Iter it(pTable, uiSize);
    BSTScatterTableEntry_unsigned_int_unsigned_int* endPtr = pTable ? pTable + uiSize : 0;
    int32_t cont = 1;
    while (it.cur != endPtr && cont == 1) {
        uint32_t k = it.cur->Key;
        uint32_t v = it.cur->Value;
        uint32_t limit = aFunctor->__this->Triangles_iSize;
        int32_t kType = static_cast<int32_t>(k & 3);
        uint16_t kIdx = static_cast<uint16_t>(k >> 2);
        bool ok = false;
        if (kIdx < limit && kType >= 0 && kType <= 2) {
            uint16_t vIdx = static_cast<uint16_t>(v >> 2);
            int32_t vType = static_cast<int32_t>(v & 3);
            if (vIdx == 0xFFFF || (vIdx < limit && vType >= 0 && vType <= 2)) {
                ok = true;
            }
        }
        if (ok) {
            cont = 1;
        } else {
            *aFunctor->bnavmeshIsValid = false;
            cont = 0;
        }
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_9da6fb2e

// @f4 0x1424ba930  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a8f557d9 {
struct BSTScatterTableEntry {
    int Key;
    void* Value;
    void* pNext;
};

static bool IsEmpty(const BSTScatterTableEntry* current, const BSTScatterTableEntry* limit) { return current < limit && !current->pNext; }

struct EntryIterator {
    BSTScatterTableEntry* current;
    BSTScatterTableEntry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->pNext);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t pHeap;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    BSTScatterTableEntry* entries;
};

int BSNavmesh_lambda_a8f557d9_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_lambda_a8f557d9(EntryTable* table, Visitor* aFunctor)
{
    BSTScatterTableEntry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = BSNavmesh_lambda_a8f557d9_operator_call(aFunctor, it.current->Key, it.current->Value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a8f557d9

// @f4 0x1424ba9d0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_aaba3fac {
struct BSTScatterTableEntry_unsigned_short_unsigned_short { uint16_t Key; uint16_t Value; uint32_t field_4; void* pNext; };
struct BSTScatterTableBase { uint32_t field_0; uint32_t uiSize; uint64_t field_8; uint64_t pTerminator; uint64_t field_18; BSTScatterTableEntry_unsigned_short_unsigned_short* pTable; };
extern "C" { int BSNavmesh_lambda_aaba3fac_operator_call(void* context, uint16_t keyA, uint16_t keyB); }
// src: reasoned name (iterates occupied slots and calls back).
int VisitOccupiedSlots(BSTScatterTableBase* owner, void* aFunctor)
{
    BSTScatterTableEntry_unsigned_short_unsigned_short* slots = owner->pTable;
    BSTScatterTableEntry_unsigned_short_unsigned_short* end2 = nullptr;
    BSTScatterTableEntry_unsigned_short_unsigned_short* it = nullptr;
    BSTScatterTableEntry_unsigned_short_unsigned_short* end1 = nullptr;
    if (slots != nullptr)
    {
        end1 = slots + owner->uiSize;
        it = slots;
        bool done = false;
        while (!done && it < end1) { if (it->pNext != nullptr) { done = true; break; } ++it; }
    }
    if (owner->pTable != nullptr)
    {
        end2 = slots + owner->uiSize;
    }
    int result = 1;
    if (it != end2)
    {
        do
        {
            if (result != 1)
                break;
            result = BSNavmesh_lambda_aaba3fac_operator_call(aFunctor, it->Key, it->Value);
            do { ++it; } while (it < end1 && it->pNext == nullptr);
        } while (it != end2);
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_aaba3fac

// @f4 0x1424baa70  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b8e29b9d {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}


template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    static unsigned int Hash(Key key) {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int Alignment>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef Allocator allocator_type;
    typedef Hash hash_type;
};

template <class Traits>
class BSTScatterTableKernel {
protected:
    typedef typename Traits::key_type Key;
    typedef typename Traits::mapped_type Value;
    typedef typename Traits::entry_type Entry;

    unsigned char tableState[4];
    unsigned int capacity;
    unsigned char kernelState[0x11];

public:
    struct NoOpPreviousValueFunctor {};
    unsigned int GetCapacity() const { return capacity; }

    template <class PreviousValueFunctor>
    bool SetAt(Entry* entries, unsigned int hash, const Key& key,
               const Value& value, PreviousValueFunctor& previousValue);
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>,
                            private Traits::allocator_type {
    typedef BSTScatterTableKernel<Traits> Kernel;
    typedef typename Kernel::Key Key;
    typedef typename Kernel::Value Value;
    typedef typename Kernel::Entry Entry;

    Entry* entries;

    void Rehash();

public:
    struct iterator {
        Entry* current;
        Entry* limit;

        iterator(Entry* entries, unsigned int capacity)
            : current(0), limit(0) {
            if (entries) {
                limit = entries + capacity;
                current = entries;
                bool done;
                do {
                    done = current >= limit || current->next;
                    if (!done)
                        ++current;
                } while (!done);
            }
        }

        explicit iterator(Entry* last) : current(last), limit(last) {}

        const Entry& operator*() const { return *current; }

        bool operator!=(const iterator& other) const {
            return current != other.current;
        }

        iterator& operator++() {
            do {
                ++current;
            } while (current < limit && !current->next);
            return *this;
        }
    };

    iterator begin() const {
        return iterator(entries, this->capacity);
    }

    template <class Functor>
    void ForEachImpl(const Functor& aFunctor) const;

    iterator end() const {
        Entry* last = entries ? entries + this->capacity : 0;
        return iterator(last);
    }

    void Insert(Key key, const Value& value) {
        const unsigned int hash = Traits::hash_type::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor previousValue;
        if (this->SetAt(entries, hash, key, value, previousValue))
            return;
        do {
            Rehash();
        } while (!this->SetAt(entries, hash, key, value, previousValue));
    }
};


namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1,
    };
}

typedef BSTScatterTableEntry<unsigned short, unsigned short, BSTScatterTableDefaultKVStorage> ShortEntry;
typedef BSTScatterTableTraits<unsigned short, unsigned short, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned short>,
                              BSTScatterTableHeapAllocator<ShortEntry>, 8> ShortTraits;
typedef BSTScatterTableBase<ShortTraits> ShortTable;

// 24-byte record looked up by index.
struct Record
{
    void* pUnk00;
    void* pUnk08;
    unsigned int uiFlags;
    unsigned int uiUnk14;
};

struct Owner
{
    unsigned char cData[0x28];
    Record* pRecords;
};

// a packed key: the record index above the two low bits, flag bit 1
inline void UnpackKey(unsigned short ausKey, unsigned short& arusIndex, unsigned int& aruiFlags)
{
    arusIndex = ausKey >> 2;
    aruiFlags = ausKey & 2;
}

struct lambda
{
    const unsigned short& usMatch;
    unsigned short& usIndex;
    unsigned int& uiFlags;
    Owner* pOwner;
    bool& bFound;

    BSContainer::ForEachResult operator()(const ShortEntry& arEntry) const
    {
        const unsigned short usKey = arEntry.key;
        if (arEntry.value == usMatch)
        {
            UnpackKey(usKey, usIndex, uiFlags);
            Record* pRecord = &pOwner->pRecords[usIndex];
            bFound = true;
            if (pRecord && !(bool)((pRecord->uiFlags >> 5) & 1))
                return BSContainer::kStop;
        }
        return BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1424baa70
template <>
template <>
void ShortTable::ForEachImpl<lambda>(const lambda& aFunctor) const
{
    ShortTable::iterator it = begin();
    const ShortTable::iterator itEnd = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
        eResult = aFunctor(*it);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_b8e29b9d

// @f4 0x1424bab60  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ea94318d {
struct BSTScatterTableEntry {
    int Key;
    void* Value;
    void* pNext;
};

static bool IsEmpty(const BSTScatterTableEntry* current, const BSTScatterTableEntry* limit) { return current < limit && !current->pNext; }

struct EntryIterator {
    BSTScatterTableEntry* current;
    BSTScatterTableEntry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->pNext);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t pHeap;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    BSTScatterTableEntry* entries;
};

int BSNavmesh_lambda_ea94318d_operator_call(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int BSTScatterTableBase_ForEachImpl_lambda_ea94318d(EntryTable* table, Visitor* aFunctor)
{
    BSTScatterTableEntry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = BSNavmesh_lambda_ea94318d_operator_call(aFunctor, it.current->Key, it.current->Value);
        it.Advance();
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ea94318d

// @f4 0x1424bac00  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_91034c73 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// src: RTTI
class BSNavmesh {
public:
    // BSNavmesh::UpdatePrecutState  // src: modding community (Buffout 4 PDB)
    void BSNavmesh_UpdatePrecutState(uint32_t triangle, bool precut);
};

// A hash table: a set.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class BSTScatterTableBase {
public:
    struct Entry {
        uint32_t Item;
        Entry* pNext;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<uint,BSTScatterTableDefaultHashPolicy,BSTScatterTableH  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_91034c73(F& functor);

    uint32_t pad00;
    uint32_t uiSize;
    uint8_t pad08[0x18];
    Entry* pTable;
};

// SetForEachConstShimFunctor<_lambda_91034c7380eae62857d8e42fc945bdc9_>: marks each triangle precut (the lambda's type has no name in C++).
struct SetWork91034c73 {
    BSContainer::ForEachResult operator()(const uint32_t& key)
    {
        data->BSNavmesh_UpdatePrecutState(key, true);
        return BSContainer::kContinue;
    }

    BSNavmesh*& data;
};

// Calls the functor on each used entry until it says to stop.
template <>
void BSTScatterTableBase::BSTScatterTableBase_ForEachImpl_lambda_91034c73<SetWork91034c73>(SetWork91034c73& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (pTable) {
        last = pTable + uiSize;
        entry = pTable;
        bool found = false;
        while (!found && entry < last) {
            if (entry->pNext) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = pTable ? pTable + uiSize : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->Item);
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_91034c73

// @f4 0x1424baca0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_OrphanVertexArray {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    Unknown_ScrapAllocator* allocator;
};

// One entry of a BSTSet<unsigned short>; a free entry has no next pointer.  src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown_Entry {
    uint16_t value;
    Unknown_Entry* pNext;
};

namespace {
// The vertices of a navmesh that no triangle uses: a BSScrapArray<unsigned short>.  src: PC_PDB_2019 (OrphanVertexArray)
struct OrphanVertexArray : public Unknown_ScrapAllocator, public BSTArrayBase {
    void operator()(uint16_t ausVertex)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint16_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<uint16_t*>(data) + index) uint16_t(ausVertex);
        }
    }
};
}

// Hands each entry's value to the set's visitor.  src: PC_PDB_2019 (SetForEachShimFunctor)
struct Unknown_Shim {
    void operator()(const Unknown_Entry& arEntry) { func(arEntry.value); }

    OrphanVertexArray& func;
};
// A position in the set: the entry and the end of the table.
struct Unknown_Iterator {
    Unknown_Iterator(Unknown_Entry* entry, Unknown_Entry* last) : entry(entry), last(last) {}

    bool SkipEntry() const { return entry < last && !entry->pNext; }

    Unknown_Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->pNext);
        return *this;
    }
    bool operator!=(Unknown_Entry* other) const { return entry != other; }

    Unknown_Entry* entry;
    Unknown_Entry* last;
};

// A BSTSet<unsigned short>.  src: PC_PDB_2019 (BSTScatterTableBase layout)
class Unknown_Set {
public:
    Unknown_Iterator begin() const
    {
        Unknown_Iterator it(nullptr, nullptr);
        if (pTable) {
            it.entry = pTable;
            it.last = pTable + uiSize;
            while (it.SkipEntry()) {
                ++it.entry;
            }
        }
        return it;
    }
    Unknown_Entry* end() const
    {
        Unknown_Entry* last;
        if (pTable) {
            last = pTable + uiSize;
        } else {
            last = nullptr;
        }
        return last;
    }

protected:
    void BSTScatterTableBase_ForEachImpl_OrphanVertexArray(Unknown_Shim& aFunctor) const;

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Unknown_Entry* pTerminator;
    uint64_t unk18;
    Unknown_Entry* pTable;
};

// Visits every used entry of the set.  src: PC_PDB_2019 0x1424baca0
void Unknown_Set::BSTScatterTableBase_ForEachImpl_OrphanVertexArray(Unknown_Shim& aFunctor) const
{
    Unknown_Iterator it = begin();
    Unknown_Entry* last = end();
    while (it != last) {
        aFunctor(*it.entry);
        ++it;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_OrphanVertexArray

// @f4 0x1424bae70  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_ushort_BSNavmesh {
struct BSTScatterTableEntry
{
	uint32_t Key;
	void* Value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
	uint32_t unk00;
	uint32_t uiSize;
	uint64_t unk08;
	BSTScatterTableEntry* pTerminator;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_ushort_BSNavmesh(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint32_t* aKey, void** aValue)
{
	BSTScatterTableEntry* found = NULL;
	if (apTable)
	{
		BSTScatterTableEntry* entry = &apTable[auiHashValue & (table->uiSize - 1)];
		if (entry && entry->pNext)
		{
			do
			{
				if (entry->Key == *aKey)
				{
					found = entry;
					break;
				}
				entry = entry->pNext;
			} while (entry && entry != table->pTerminator);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*aValue = found->Value;
	return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_ushort_BSNavmesh

// @f4 0x1424baee0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_ushort_NiPointer_BSNavmesh {
struct BSNavmeshObstacleData {
    virtual void unk00();
    virtual void DeleteThis();

    uint32_t m_uiRefCount;
};

struct BSTScatterTableEntry {
    uint16_t Key;
    uint16_t unk02;
    uint32_t unk04;
    BSNavmeshObstacleData* Value;
    BSTScatterTableEntry* pNext;
};

struct NameTable {
    uint32_t unk00;
    uint32_t mask;
    uint64_t field08;
    BSTScatterTableEntry* end;
    uint64_t unk18;
    BSTScatterTableEntry* buckets;
};

bool BSTScatterTableKernel_GetAt_ushort_BSNavmeshObstacleData(NameTable* table, BSTScatterTableEntry* apTable, uint32_t auiHashValue, const uint16_t* aKey, BSNavmeshObstacleData** aValue)
{
    BSTScatterTableEntry* found = 0;

    if (apTable != 0)
    {
        BSTScatterTableEntry* entry = &apTable[auiHashValue & (table->mask - 1)];
        if (entry != 0 && entry->pNext != 0)
        {
            do
            {
                if (entry->Key == *aKey)
                {
                    found = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry != 0 && entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
    {
        BSNavmeshObstacleData* incoming = found->Value;
        BSNavmeshObstacleData* current = *aValue;
        if (current != incoming)
        {
            if (incoming != 0)
                _InterlockedIncrement((long*)&incoming->m_uiRefCount);
            *aValue = incoming;
            if (current != 0 && _InterlockedDecrement((long*)&current->m_uiRefCount) == 0)
                current->DeleteThis();
        }
    }

    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_ushort_NiPointer_BSNavmesh

// @f4 0x1424bc260  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_ushort_PreviousValueInvokedDetect {
struct Entry {
  unsigned short key;
  Entry() {}
  Entry(const Entry &o) : key(o.key) {}
  Entry(unsigned short v) : key(v) {}
  operator unsigned short() const { return key; }
};
struct BSTBTreePolicy_Node {
  Entry Entries[10];
  BSTBTreePolicy_Node *pNodes[11];
  unsigned uiUsedEntries;
  void BSTBTreePolicy_ShiftRight_ushort_BSTScrapSet(unsigned, unsigned);
  void BSTBTreePolicy_MoveToNode_ushort_BSTScrapSet(unsigned, BSTBTreePolicy_Node *, unsigned, unsigned);
};
struct BSTBTreePolicy_EntryAccum {
  Entry key;
  BSTBTreePolicy_Node *pNode;
  void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ushort_BSTScrapSet(BSTBTreePolicy_Node *, unsigned);
};
struct BSTBTreePolicy_PreviousValueInvokedDetect {
  void *rHandler;
  unsigned uiUniqueKey;
};
// src: PDB specialization of BSTBTreePolicy::InsertEntry for
// BSTScrapSet<unsigned short>.
struct ScrapTree {
  BSTBTreePolicy_Node *BSTBTreePolicy_NewNode_ushort_BSTScrapSet();
  bool BSTBTreePolicy_InsertEntry_ushort_PreviousValueInvokedDetect(BSTBTreePolicy_Node *, unsigned &, BSTBTreePolicy_EntryAccum &, const Entry &, void *,
                     BSTBTreePolicy_PreviousValueInvokedDetect &, bool);
};
bool ScrapTree::BSTBTreePolicy_InsertEntry_ushort_PreviousValueInvokedDetect(BSTBTreePolicy_Node *apNode, unsigned &aruiHeightModified,
                              BSTBTreePolicy_EntryAccum &arAccum, const Entry &arKey, void *arValue,
                              BSTBTreePolicy_PreviousValueInvokedDetect &arPreviousValue, bool abRequireUnique) {
  unsigned uiused = apNode->uiUsedEntries;
  unsigned uileft = 0, hi = uiused;
  while (uileft < hi) {
    unsigned mid = (uileft + hi) >> 1;
    if (arKey.key <= apNode->Entries[mid].key)
      hi = mid;
    else
      uileft = mid + 1;
  }
  if (hi < uiused && apNode->Entries[hi] == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.uiUniqueKey = 0;
      return true;
    }
    arPreviousValue.uiUniqueKey = 0;
    return false;
  }
  BSTBTreePolicy_EntryAccum accum;
  accum.pNode = 0;
  BSTBTreePolicy_Node *pnextNode = apNode->pNodes[hi];
  if (pnextNode) {
    bool ok =
        BSTBTreePolicy_InsertEntry_ushort_PreviousValueInvokedDetect(pnextNode, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return ok;
  } else {
    accum.key = arKey;
    aruiHeightModified = 1;
  }
  if (uiused < 10) {
    apNode->BSTBTreePolicy_ShiftRight_ushort_BSTScrapSet(hi, uiused);
    new (apNode->Entries + hi) Entry(accum.key);
    apNode->pNodes[hi + 1] = accum.pNode;
    apNode->uiUsedEntries = uiused + 1;
    aruiHeightModified = 0;
    return true;
  }
  BSTBTreePolicy_Node *right = BSTBTreePolicy_NewNode_ushort_BSTScrapSet();
  if (hi < 5) {
    arAccum.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ushort_BSTScrapSet(apNode, 4);
    unsigned n = 4 - hi;
    if (n) {
      size_t bytes = n * sizeof(unsigned short);
      memmove_s(apNode->Entries + hi + 1, bytes, apNode->Entries + hi, bytes);
      bytes = n * sizeof(BSTBTreePolicy_Node *);
      memmove_s(apNode->pNodes + hi + 2, bytes, apNode->pNodes + hi + 1, bytes);
    }
    new (apNode->Entries + hi) Entry(accum.key);
    apNode->pNodes[hi + 1] = accum.pNode;
    memcpy_s(right->Entries, 10, apNode->Entries + 5, 10);
    memcpy_s(right->pNodes + 1, 40, apNode->pNodes + 6, 40);
  } else {
    unsigned dest = 0;
    unsigned shift = hi - 5;
    if (shift) {
      arAccum.BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ushort_BSTScrapSet(apNode, 5);
      unsigned prefix = shift - 1;
      right->BSTBTreePolicy_MoveToNode_ushort_BSTScrapSet(0, apNode, 6, prefix);
      new (right->Entries + prefix) Entry(accum.key);
      right->pNodes[prefix + 1] = accum.pNode;
      dest = shift;
    } else {
      arAccum.key.key = accum.key.key;
      arAccum.pNode = accum.pNode;
    }
    if (dest < 5)
      right->BSTBTreePolicy_MoveToNode_ushort_BSTScrapSet(dest, apNode, 5 + dest, 5 - dest);
  }
  apNode->uiUsedEntries = 5;
  right->uiUsedEntries = 5;
  right->pNodes[0] = arAccum.pNode;
  arAccum.pNode = right;
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_ushort_PreviousValueInvokedDetect

// @f4 0x1424bc540  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_ushort_BSTScrapSet {
struct BSTObjectArenaScrapAlloc {
    ScrapHeap* arena;
};
template <class Key> class BSTScrapSet {
public:
    struct Entry { Key key; Entry() {} Entry(const Entry& rhs) : key(rhs.key) {} };
};

extern bool BSTBTreePolicy_InsertEntry_ushort_PreviousValueInvokedDetect(void *self, void *apNode, unsigned &aruiHeightModified,
    void *arAccum, unsigned short const &arKey, unsigned short const &arValue,
    void *arPreviousValue, bool abRequireUnique);
extern void *BSTObjectArenaScrapAlloc_Allocate(BSTObjectArenaScrapAlloc const *self, unsigned auiSize);

template <class Key, class Value, class Entry, class Allocator, unsigned PageBytes, bool IsMap>
class BSTBTreePolicy;

typedef BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry,
                       BSTObjectArenaScrapAlloc, 128, false> UShortTree;
template <>
class BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry,
                     BSTObjectArenaScrapAlloc, 128, false> : public BSTObjectArenaScrapAlloc {
    typedef BSTScrapSet<unsigned short>::Entry Entry;
    struct Node {
        Entry keys[10];
        Node *children[11];
        unsigned size;
    };
    struct EntryAccum { Entry entry; Node *right; EntryAccum() : right(0) {} };
    struct NoOpFunctor {};
    template <class Visitor> struct PreviousValueInvokedDetect {
        Visitor &visitor;
        unsigned countAdded;
        PreviousValueInvokedDetect(Visitor& previous) : visitor(previous), countAdded(1) {}
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node *pRoot, *pAvailNodes;
    template <class Visitor>
    bool InsertEntry(Node *&arpNode, const unsigned short &arKey, const unsigned short &arValue,
                     Visitor &arPreviousValue, bool abRequireUnique);
};

template <>
// src: PC_PDB_2019 0x1424bc540
bool UShortTree::InsertEntry(Node *&arpNode, const unsigned short &arKey, const unsigned short &arValue,
                          NoOpFunctor &arPreviousValue, bool abRequireUnique)
{
    Node *pnode = arpNode;
    EntryAccum accum;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool bresult = BSTBTreePolicy_InsertEntry_ushort_PreviousValueInvokedDetect(this, pnode, uiheightModified, &accum,
                                  arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified) {
        Node *root = pAvailNodes;
        if (root) {
            pAvailNodes = root->children[0];
        } else {
            root = static_cast<Node*>(BSTObjectArenaScrapAlloc_Allocate(this, 128));
            uiAllocatedSize += 10;
        }
        root->size = 1;
        root->children[0] = pnode;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return bresult;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_ushort_BSTScrapSet

// @f4 0x1424bc620  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_ushort_BSTScrapSet {
extern "C" void *BSTObjectArenaScrapAlloc_Allocate(void *pool, unsigned int size);
extern "C" void BSTBTreePolicy_InsertEntry_ushort_BSTScrapSet(void *pool, void *slot, unsigned long long a3,
                              unsigned long long a4, unsigned long long a5, bool a6);

// Pool node handed out by the allocator; links via the next pointer.
struct BSTBTreePolicy_Node {
    char pad_a[0x18];
    BSTBTreePolicy_Node *next;
    char pad_b[0x50];
    unsigned int uiUsedEntries;
};

// Owner holding the active slot and the free list head.
struct BSTBTreePolicy {
    char pad_a[0xc];
    unsigned int uiAllocatedSize;
    BSTBTreePolicy_Node *pRoot;
    BSTBTreePolicy_Node *pAvailNodes;
};

// Acquires the pool slot from the free list or a fresh allocation,
// then forwards the arguments to the per-type handler.
// src: reasoned name
void AcquireSlotAndDispatch(BSTBTreePolicy *pool, unsigned long long arKey,
                             unsigned long long arValue, unsigned long long arPreviousValue, bool abRequireUnique) {
    if (pool->pRoot == 0) {
        BSTBTreePolicy_Node *node = pool->pAvailNodes;
        if (node != 0) {
            pool->pAvailNodes = node->next;
        } else {
            node = (BSTBTreePolicy_Node *)BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->uiAllocatedSize += 0xa;
        }
        node->uiUsedEntries = 0;
        pool->pRoot = node;
        node->next = 0;
    }
    BSTBTreePolicy_InsertEntry_ushort_BSTScrapSet(pool, (void *)&pool->pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_ushort_BSTScrapSet

// @f4 0x1424bc6c0  bscore/bstarrayalg.h:305
namespace ns_IsInArray_ushort_BSScrapArrayAllocator {
struct BSTArray_unsigned_short_BSScrapArrayAllocator
{
    uint8_t unknown000[0x8];
    uint16_t* pBuffer;
    uint8_t unknown010[0x8];
    uint32_t iSize;
};

bool IsInArray_ushort(BSTArray_unsigned_short_BSScrapArrayAllocator* arArray, uint16_t* arValue)
{
    uint32_t count = arArray->iSize;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        uint64_t position = 0;
        do
        {
            if (found != -1)
                break;
            if (arArray->pBuffer[position] == *arValue)
                found = (int)index;
            ++index;
            ++position;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace ns_IsInArray_ushort_BSScrapArrayAllocator

// @f4 0x1424bc720  bscore/bstarrayalg.h:310
namespace ns_IsInArray_unsigned_short_BSScrapArrayAllocator_unsigned_short {
struct BSTArray_unsigned_short_BSScrapArrayAllocator
{
    uint8_t unknown000[0x8];
    uint16_t* pBuffer;
    uint8_t unknown010[0x8];
    uint32_t iSize;
};

bool IsInArray_unsigned_short_BSScrapArrayAllocator_unsigned_short(BSTArray_unsigned_short_BSScrapArrayAllocator* arArray, uint16_t* arValue)
{
    uint32_t count = arArray->iSize;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        uint64_t position = 0;
        do
        {
            if (found != -1)
                break;
            if (arArray->pBuffer[position] == *arValue)
                found = (int)index;
            ++index;
            ++position;
        } while (index < count);
    }
    return found != -1;
}
}   // namespace ns_IsInArray_unsigned_short_BSScrapArrayAllocator_unsigned_short

// @f4 0x1424bc780  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ushort_BSTSetKeyValuePolicy {
struct BSTScatterTableEntry {
    void* field_00;
    void* pNext;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    BSTScatterTableEntry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_ushort_BSTSetKeyValuePolicy(EntryTable* table, void (*aFunctor)(BSTScatterTableEntry*, BSTScatterTableEntry*), bool abFreeMemory)
{
    BSTScatterTableEntry* pentry = table->entries;
    if (pentry) {
        uint32_t uisize = table->count;
        if (uisize != 0) {
            do {
                --uisize;
                if (pentry->pNext) {
                    aFunctor(pentry, pentry);
                    pentry->pNext = 0;
                }
                ++pentry;
            } while (uisize != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ushort_BSTSetKeyValuePolicy

// @f4 0x1424bc840  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ushort_uint_BSTScatterTableScrapAllocator {
struct BSTScatterTableEntry_unsigned_short_unsigned_int
{
    uint32_t key;    // 00
    uint32_t Value;  // 04
    BSTScatterTableEntry_unsigned_short_unsigned_int* pNext;  // 08
};

struct BSTScatterTableBase
{
    uint32_t unk00;          // 00
    uint32_t uiSize;       // 04
    uint32_t uiFree;      // 08
    uint32_t uiLastFree;     // 0C
    uint64_t pTerminator;          // 10
    void* pThreadScrapHeap;         // 18
    BSTScatterTableEntry_unsigned_short_unsigned_int* pTable;   // 20
};

typedef void (*ScatterEntryFunc)(BSTScatterTableEntry_unsigned_short_unsigned_int* entry, uint32_t* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_ushort_uint_BSTScatterTableScrapAllocator(BSTScatterTableBase* table, ScatterEntryFunc aFunctor, bool abFreeMemory)
{
    BSTScatterTableEntry_unsigned_short_unsigned_int* pentry = table->pTable;
    if (pentry) {
        uint32_t uisize = table->uiSize;
        while (uisize--) {
            if (pentry->pNext) {
                aFunctor(pentry, &pentry->Value);
                pentry->pNext = 0;
            }
            ++pentry;
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
            table->uiSize = 0;
            table->pTable = 0;
        }
    } else {
        table->uiSize = 0;
    }
    table->uiFree = table->uiSize;
    table->uiLastFree = table->uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ushort_uint_BSTScatterTableScrapAllocator

// @f4 0x1424bc8e0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ushort_BSNavmeshObstacleData {
extern MemoryManager MemoryManager_Instance_cbuffer;  // the memory manager
extern int MemoryManager_Instance_uiinitFence;            // its initialisation state (2 once set up)
void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The memory manager, set up on first use.
inline MemoryManager& GetMemoryManager()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	return MemoryManager_Instance_cbuffer;
}

// A reference-counted object (count at +8) that deletes itself through its second virtual.
class BSNavmeshObstacleData
{
public:
	virtual ~BSNavmeshObstacleData();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_uiRefCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_uiRefCount;  // 08
};

// A counted pointer that releases its object when destroyed.
struct NiPointer_BSNavmeshObstacleData
{
	BSNavmeshObstacleData* m_pObject;

	~NiPointer_BSNavmeshObstacleData()
	{
		if (m_pObject)
			m_pObject->DecRefCount();
	}
};

// One entry of the hash map: key, counted value, next entry in its chain (null when the slot is free).
struct BSTScatterTableEntry
{
	void* m_key;                        // 00
	NiPointer_BSNavmeshObstacleData Value;       // 08
	BSTScatterTableEntry* pNext;     // 10
};

// A hash map of counted values whose entries come from the memory manager.
struct HashMap
{
	uint32_t m_unk00;                   // 00
	uint32_t m_capacity;                // 04
	uint32_t m_free;                    // 08
	uint32_t m_good;                    // 0C
	const void* m_sentinel;             // 10
	void* m_allocator;                  // 18
	BSTScatterTableEntry* m_entries;  // 20

	void BSTScatterTableBase_KillTable_ushort_BSNavmeshObstacleData(void (*a_visit)(BSTScatterTableEntry*, NiPointer_BSNavmeshObstacleData*), bool a_freeEntries);
};

// Empties the map: every used entry is handed to a_visit, unlinked and its value released; with a_freeEntries the
// entry array goes back to the memory manager and the capacity becomes zero. The free and good counts are reset.
void HashMap::BSTScatterTableBase_KillTable_ushort_BSNavmeshObstacleData(void (*aFunctor)(BSTScatterTableEntry*, NiPointer_BSNavmeshObstacleData*), bool abFreeMemory)
{
	if (m_entries)
	{
		BSTScatterTableEntry* pentry = m_entries;
		for (uint32_t uisize = m_capacity; uisize; ++pentry)
		{
			--uisize;
			if (pentry->pNext)
			{
				aFunctor(pentry, &pentry->Value);
				BSNavmeshObstacleData* object = pentry->Value.m_pObject;
				pentry->pNext = 0;
				if (object)
					object->DecRefCount();
			}
		}
		if (abFreeMemory)
		{
			BSTScatterTableEntry* entries = m_entries;
			GetMemoryManager().Deallocate(entries, false);
			m_capacity = 0;
			m_entries = 0;
		}
	}
	else
		m_capacity = 0;
	m_free = m_capacity;
	m_good = m_capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ushort_BSNavmeshObstacleData

// @f4 0x1424bc9e0  bspathfinding/bspathingstream.h:122
namespace ns_BSPathingStreamRead_Read_BSNavmeshTriangleDoorPortal {
extern "C" void BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);
extern "C" void BSNavmeshTriangleDoorPortal_Read(void* item, void* src);

struct BSPathingStreamRead {
    void** vtable;
};

struct BSTArray_BSNavmeshTriangleDoorPortal {
    void* pBuffer;
    uint32_t iAllocSize;
};

extern "C" bool BSPathingStreamRead_Read_BSNavmeshTriangleDoorPortal(BSPathingStreamRead* self, BSTArray_BSNavmeshTriangleDoorPortal* arRetVal)
{
    uint32_t count;
    void (*fn)(BSPathingStreamRead*, uint32_t*) = reinterpret_cast<void (*)(BSPathingStreamRead*, uint32_t*)>(self->vtable[4]);
    fn(self, &count);
    BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetSize(arRetVal, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint8_t* item = reinterpret_cast<uint8_t*>(arRetVal->pBuffer) + (static_cast<uint64_t>(i) << 4);
            BSNavmeshTriangleDoorPortal_Read(item, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace ns_BSPathingStreamRead_Read_BSNavmeshTriangleDoorPortal

// @f4 0x1424bca60  bspathfinding/bspathingstream.h:122
namespace ns_BSPathingStreamRead_Read_BSNavmeshCoverEdge {
struct BSTArray_BSNavmeshCoverEdge { void* pBuffer; };   // the members used here

extern "C" void BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);
extern "C" void BSNavmeshCoverEdge_Read(void* item, void* arg);

struct BSPathingStreamRead {
    void** vtable;
};

extern "C" bool BSPathingStreamRead_Read_BSNavmeshCoverEdge(BSPathingStreamRead* self, BSTArray_BSNavmeshCoverEdge* arRetVal)
{
    uint32_t count;
    reinterpret_cast< ::BSPathingStreamRead*>(self)->DoRead(count);
    BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_SetSize(arRetVal, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = reinterpret_cast<void**>(arRetVal->pBuffer);
            BSNavmeshCoverEdge_Read(data + i, self);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace ns_BSPathingStreamRead_Read_BSNavmeshCoverEdge

// @f4 0x1424bcae0  bscore/bstbtree.h:966

// BSTBTreePolicy<unsigned short,unsigned short,BSTScrapSet<unsigned short>::Entry,
//   BSTObjectArenaScrapAlloc,128,0>::Search<NoOpFunctor>
// src: PC_PDB_2019 0x1424bcae0  (bscore/bstbtree.h)
//
// Stand-in for the policy class. Layout taken from the game's code:
// ushort keys at +0x00 (key[i] -> [node + i*2]), child pointers at +0x18
// (child[i] -> [node + i*8 + 0x18]), key count dword at +0x70.

struct BSTBTreePolicy_ush
{
	struct Node
	{
		unsigned short mKeys[12];       // 0x00
		Node *         mChildren[10];   // 0x18
		uint32_t       mFlags;          // 0x68
		uint8_t        pad0[4];         // 0x6c
		uint32_t       uiUsedEntries;          // 0x70
		uint8_t        pad1[12];        // 0x74
	};

	struct NoOpFunctor
	{
		inline bool operator()(unsigned short &aKey, unsigned short &aData) { return true; }
	};

	static bool BSTBTreePolicy_Search_ushort(const Node *apNode, const unsigned short &arKey, NoOpFunctor &arFunctor);
};

bool BSTBTreePolicy_ush::BSTBTreePolicy_Search_ushort(const Node *apNode, const unsigned short &arKey, NoOpFunctor &arFunctor)
{
	for (;;)
	{
		uint32_t uiLow = 0;							// 973
		const uint32_t uiCount = apNode->uiUsedEntries;	// 972
		uint32_t uiright = uiCount;					// 974
		while (apNode->uiUsedEntries)						// 976
		{
			const uint32_t uiindex = (uiright + uiLow) >> 1;	// 978
			if (arKey <= apNode->mKeys[uiindex])				// 979
				uiright = uiindex;								// 981
			else
				uiLow = uiindex + 1;							// 985
			if (uiLow >= uiright)							// 976
				break;
		}
		const unsigned short usKey = arKey;
		if ((uiright < uiCount) && (apNode->mKeys[uiright] == usKey))	// 988
			return true;
		apNode = apNode->mChildren[uiright];					// 995
		if (apNode == nullptr)								// 997
			return false;									// 998
	}
}

// @f4 0x1424bcb60  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_ushort_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry {
    uint16_t Item;
    BSTScatterTableEntry* pNext;
    BSTScatterTableEntry(const uint16_t& newKey, BSTScatterTableEntry* nextEntry)
        : Item(newKey), pNext(nextEntry) {}
};

struct ScatterTable;
extern BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_ushort_BSTSetKeyValuePolicy(ScatterTable* table, BSTScatterTableEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry* sentinel;
    bool SetAt(BSTScatterTableEntry* entries, uint32_t hash, const uint16_t* key);
};

// src: PC_PDB_2019 0x1424bcb60
bool ScatterTable::SetAt(BSTScatterTableEntry* entries, uint32_t auiHashValue, const uint16_t* aKey) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            new (phead) BSTScatterTableEntry(*aKey, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry* cur = phead;
            do {
                if (cur->Item == *aKey) {
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);
            if (!result) {
                BSTScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_ushort_BSTSetKeyValuePolicy(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Item, 0);
                    BSTScatterTableEntry* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        new (freeEntry) BSTScatterTableEntry(*aKey, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry), phead, sizeof(BSTScatterTableEntry));
                        pcoll->pNext = freeEntry;
                        new (phead) BSTScatterTableEntry(*aKey, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ushort_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor

// @f4 0x1424bcca0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSNavmesh {
struct BSTScatterTableEntry_unsigned_short_unsigned_int {
    uint16_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_short_unsigned_int* pNext;

    void Set(const uint16_t& newKey, const uint32_t& newValue, BSTScatterTableEntry_unsigned_short_unsigned_int* nextEntry) {
        Key = newKey;
        Value = newValue;
        pNext = nextEntry;
    }
};

struct ScatterTable;
extern BSTScatterTableEntry_unsigned_short_unsigned_int* BSTScatterTableKernel_GetNewEntry_ushort_uint_BSTScatterTableScrapAllocator(ScatterTable* table, BSTScatterTableEntry_unsigned_short_unsigned_int* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    BSTScatterTableEntry_unsigned_short_unsigned_int* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool InsertEntry(BSTScatterTableEntry_unsigned_short_unsigned_int* entries, uint32_t hash, const uint16_t* key, const uint32_t* value);
};

bool ScatterTable::InsertEntry(BSTScatterTableEntry_unsigned_short_unsigned_int* entries, uint32_t auiHashValue, const uint16_t* aKey, const uint32_t* aValue) {
    bool result = false;
    if (entries) {
        BSTScatterTableEntry_unsigned_short_unsigned_int* phead = &entries[auiHashValue & (capacity - 1)];
        if (!phead->pNext) {
            phead->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            BSTScatterTableEntry_unsigned_short_unsigned_int* cur = phead;
            do {
                if (cur->Key == *aKey) {
                    cur->Value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->pNext;
            } while (cur != sentinel);

            if (!result) {
                BSTScatterTableEntry_unsigned_short_unsigned_int* freeEntry = BSTScatterTableKernel_GetNewEntry_ushort_uint_BSTScatterTableScrapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, phead->Key, 0);
                    BSTScatterTableEntry_unsigned_short_unsigned_int* pcoll = &entries[existingHash & (capacity - 1)];
                    if (phead == pcoll) {
                        freeEntry->Set(*aKey, *aValue, phead->pNext);
                        phead->pNext = freeEntry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(freeEntry, sizeof(BSTScatterTableEntry_unsigned_short_unsigned_int), phead, sizeof(BSTScatterTableEntry_unsigned_short_unsigned_int));
                        pcoll->pNext = freeEntry;
                        phead->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSNavmesh

// @f4 0x1424bce20  bscore/bstbtree.h:251
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_ushort_BSTScrapSet(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_ushort_NoOpFunctor(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_ushort_BSTScrapSet(a, arKey, arValue, arPreviousValue, false);
}

// @f4 0x1424bce40  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_ushort_BSTSetKeyValuePolicy_BSTScatterTableKernel {
struct BSTScatterTableBase
{
    char pad0[0x20];
    void* pTable;      // 0x20
};

void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_ushort_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(BSTScatterTableBase* table, void* entries, uint32_t hash, uint16_t* key, void* a, void* b);
void BSTScatterTableBase_Rehash_ushort_BSTSetKeyValuePolicy(BSTScatterTableBase* table);

bool BSTScatterTableBase_SetAtImpl_ushort_BSTSetKeyValuePolicy_BSTScatterTableKernel(BSTScatterTableBase* table, uint16_t* aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_2(&hashValue, *aKey, 0);
    uint32_t hash = hashValue;
    bool bresult = BSTScatterTableKernel_SetAt_ushort_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->pTable, hash, aKey, aValue, arPreviousValue);
    while (!bresult)
    {
        BSTScatterTableBase_Rehash_ushort_BSTSetKeyValuePolicy(table);
        bresult = BSTScatterTableKernel_SetAt_ushort_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(table, table->pTable, hash, aKey, aValue, arPreviousValue);
    }
    return bresult;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ushort_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x1424bced0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_ushort_uint_BSTScatterTableScrapAllocator_BSTScatterTableKernel {
struct ShortKeyEntry
{
    uint16_t Key;  // 00
    uint32_t Value;  // 04
    ShortKeyEntry* pNext;  // 08
};

struct ShortKeyInsertHint
{
};

void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t key, uint32_t seed);

// A scatter table keyed by a 16-bit value, allocated from the scrap heap.
struct BSTScatterTableBase
{
    uint32_t unk00;  // 00
    uint32_t uiSize;  // 04
    uint32_t uiFree;  // 08
    uint32_t uiLastFree;  // 0C
    ShortKeyEntry* pTerminator;  // 10
    void* pThreadScrapHeap;  // 18
    ShortKeyEntry* pTable;  // 20

    bool BSTScatterTableKernel_SetAt_BSNavmesh(ShortKeyEntry* table, uint32_t hash, const uint16_t& key, const uint32_t& value, ShortKeyInsertHint& hint);
    void BSTScatterTableBase_SetAtImpl_ushort_uint_BSTScatterTableScrapAllocator_BSTScatterTableKernel(const uint16_t& key, const uint32_t& value, ShortKeyInsertHint& hint);
};

void GrowShortKeyScrapScatterTable(BSTScatterTableBase* table);

// Inserts (or replaces) the value for key, growing the table until the insert succeeds.
void BSTScatterTableBase::BSTScatterTableBase_SetAtImpl_ushort_uint_BSTScatterTableScrapAllocator_BSTScatterTableKernel(const uint16_t& aKey, const uint32_t& aValue, ShortKeyInsertHint& arPreviousValue)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_2(crc, aKey, 0);
    uint32_t hash = crc;
    while (!BSTScatterTableKernel_SetAt_BSNavmesh(pTable, hash, aKey, aValue, arPreviousValue))
        GrowShortKeyScrapScatterTable(this);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ushort_uint_BSTScatterTableScrapAllocator_BSTScatterTableKernel

// @f4 0x1424bcf60  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSNavmeshEdgeExtraInfo {
extern "C" void BSNavmeshEdgeExtraInfo_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write_BSNavmeshEdgeExtraInfo(void* dst, layout::BSTArray_BSNavmeshEdgeExtraInfo* arVal)
{
    uint32_t count = arVal->iSize;
    reinterpret_cast<BSPathingStreamWrite*>(dst)->DoWrite(count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSNavmeshEdgeExtraInfo_Write(reinterpret_cast<uint8_t*>(arVal->pBuffer) + off, dst);
            off += 12;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSNavmeshEdgeExtraInfo

// @f4 0x1424bcfc0  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSNavmeshTriangle {
extern "C" void BSNavmeshTriangle_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write_BSNavmeshTriangle(void* dst, layout::BSTArray_BSNavmeshTriangle* arVal)
{
    uint32_t count = arVal->iSize;
    reinterpret_cast<BSPathingStreamWrite*>(dst)->DoWrite(count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSNavmeshTriangle_Write(reinterpret_cast<uint8_t*>(arVal->pBuffer) + off, dst);
            off += 24;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSNavmeshTriangle

// @f4 0x1424bd020  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSNavmeshTriangleDoorPortal {
struct BSTArray_BSNavmeshTriangleDoorPortal { void* pBuffer; char pad08[0x8]; unsigned int iSize; };   // the members used here

extern "C" void BSNavmeshTriangleDoorPortal_Write(void* elem, void* dst);

uint8_t BSPathingStreamWrite_Write_BSNavmeshTriangleDoorPortal(void* dst, BSTArray_BSNavmeshTriangleDoorPortal* arVal)
{
    uint32_t count = arVal->iSize;
    reinterpret_cast<BSPathingStreamWrite*>(dst)->DoWrite(count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSNavmeshTriangleDoorPortal_Write(reinterpret_cast<uint8_t*>(arVal->pBuffer) + off, dst);
            off += 16;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSNavmeshTriangleDoorPortal

// @f4 0x1424bd080  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSNavmeshVertex {
// Source object whose fifth virtual method prepares a destination for the elements.
struct BSPathingStreamWrite {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual bool DoWrite(uint32_t count) = 0;
};

// Array of 12-byte elements: data pointer, capacity and element count.
struct BSTArray_BSNavmeshVertex {
    void* pBuffer;
    uint32_t iAllocSize;
    uint32_t reserved;
    uint32_t iSize;
};

extern "C" void BSNavmeshVertex_Write(void* element, BSPathingStreamWrite* source);

// BSPathingStreamWrite_Write_BSNavmeshVertex: prepares the source for count elements, then constructs each element.
bool BSPathingStreamWrite_Write_BSNavmeshVertex(BSPathingStreamWrite* source, BSTArray_BSNavmeshVertex* arVal) {
    uint32_t count = arVal->iSize;
    source->DoWrite(count);
    for (uint32_t i = 0; i < count; ++i) {
        BSNavmeshVertex_Write(static_cast<char*>(arVal->pBuffer) + i * 12, source);
    }
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSNavmeshVertex

// @f4 0x1424bd0f0  bspathfinding/bspathingstream.h:215
namespace ns_BSPathingStreamWrite_Write_BSNavmeshCoverEdge {
struct BSPathingStreamWrite
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual bool DoWrite(uint32_t count) = 0;
};

struct BSTArray_BSNavmeshCoverEdge
{
    void** pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

void BSNavmeshCoverEdge_Write(void** entry, BSPathingStreamWrite* object);

bool BSPathingStreamWrite_Write_BSNavmeshCoverEdge(BSPathingStreamWrite* object, BSTArray_BSNavmeshCoverEdge* arVal)
{
    uint32_t count = arVal->iSize;
    object->DoWrite(count);
    for (uint32_t i = 0; i < count; ++i)
        BSNavmeshCoverEdge_Write(&arVal->pBuffer[i], object);
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSNavmeshCoverEdge

// @f4 0x1424bd160  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_ctor

// @f4 0x1424bd180  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1424bd1a0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1424bd1c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_ctor {
struct ArrayStorage
{
    void* pBuffer;
    uint32_t iAllocSize;
};

struct ArraySize
{
    uint32_t iSize;
};

struct DynamicArray
{
    ArrayStorage storage;
    ArraySize size;

    DynamicArray* BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_ctor();
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);

DynamicArray* DynamicArray::BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_ctor()
{
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&size);
    return this;
}
}   // namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_ctor

// @f4 0x1424bd1e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_ctor

// @f4 0x1424bd200  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1424bd220  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1424bd240  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_NiPointer_BSNavmeshObstacleUndoData_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_NiPointer_BSNavmeshObstacleUndoData_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1424bd260  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x1424bd280  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_ushort_BSTScrapSet {
// BSTObjectArenaScrapAllocBase_ctor: base subobject constructor (stores an allocator at offset 0).
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* self);

// BSTObjectArenaScrapAlloc_Allocate: allocates a block via the object's allocator (src: call graph).
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* self, uint32_t count);

struct BSTBTreePolicy_Node {
    char pad00[0x18];
    void* field18;
    char pad20[0x50];
    uint32_t uiUsedEntries;
};

struct BSTBTree {
    void* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    void* pAvailNodes;
};

// BSTBTree_ctor_ushort_BSTScrapSet: constructor of an object owning an allocated block.
BSTBTree* BSTBTree_ctor_ushort_BSTScrapSet(BSTBTree* self)
{
    BSTObjectArenaScrapAllocBase_ctor(self);
    self->uiAllocatedSize = 10;
    self->uiActiveEntry = 0;
    self->pRoot = 0;
    self->pAvailNodes = 0;
    BSTBTreePolicy_Node* block = (BSTBTreePolicy_Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
    block->uiUsedEntries = 0;
    block->field18 = 0;
    self->pRoot = block;
    return self;
}
}   // namespace ns_BSTBTree_ctor_ushort_BSTScrapSet

// @f4 0x1424bd2d0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_ushort_BSTScrapSet {
struct Heap;
struct BSTBTreePolicy_Node
{
    size_t capacity;
    void* begin;
    void* end;
    BSTBTreePolicy_Node* next;
    uint8_t storage[0x50];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    Heap* pScrapHeap;
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;
};

BSTBTreePolicy* BSTObjectArenaScrapAllocBase_ctor(BSTBTreePolicy* allocator);
BSTBTreePolicy_Node* BSTObjectArenaScrapAlloc_Allocate(BSTBTreePolicy* allocator, uint32_t size);

BSTBTreePolicy* BSTBTreePolicy_ctor_ushort_BSTScrapSet(BSTBTreePolicy* allocator)
{
    BSTObjectArenaScrapAllocBase_ctor(allocator);
    allocator->uiAllocatedSize = 10;
    allocator->uiActiveEntry = 0;
    allocator->pRoot = 0;
    allocator->pAvailNodes = 0;
    BSTBTreePolicy_Node* block = BSTObjectArenaScrapAlloc_Allocate(allocator, 0x80);
    block->uiUsedEntries = 0;
    block->next = 0;
    allocator->pRoot = block;
    return allocator;
}
}   // namespace ns_BSTBTreePolicy_ctor_ushort_BSTScrapSet

// @f4 0x1424bd380  bscore/bstscraphashmap.h:63
void BSTScatterTableBase_ctor_ushort_uint_BSTScatterTableScrapAllocator(void* apThis);

void* BSTDefaultScrapScatterTable_unsigned_short_unsigned_int_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_ushort_uint_BSTScatterTableScrapAllocator(apThis);
	return apThis;
}

// @f4 0x1424bd420  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_ushort_BSTScrapSet {
struct BSTBTreePolicy_Node
{
    uint8_t unknown000[0x18];
    void* unknown018;
    uint8_t unknown020[0x50];
    uint32_t uiUsedEntries;
};

struct BSTHashMapBase
{
    uint8_t unknown000[0x8];
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    void* pAvailNodes;
};

void BSTObjectArenaScrapAllocBase_ctor(BSTHashMapBase* object);
BSTBTreePolicy_Node* BSTObjectArenaScrapAlloc_Allocate(BSTHashMapBase* object, uint32_t size);

BSTHashMapBase* BSTHashMapBase_ctor_ushort_BSTScrapSet(BSTHashMapBase* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->uiAllocatedSize = 0xa;
    object->uiActiveEntry = 0;
    object->pRoot = nullptr;
    object->pAvailNodes = nullptr;
    BSTBTreePolicy_Node* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->uiUsedEntries = 0;
    result->unknown018 = nullptr;
    object->pRoot = result;
    return object;
}
}   // namespace ns_BSTHashMapBase_ctor_ushort_BSTScrapSet

// @f4 0x1424bd470  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_ushort_uint_BSTDefaultScrapScatterTable {
void BSTScatterTableBase_ctor_ushort_uint_BSTScatterTableScrapAllocator(void*);

void* BSTHashMapBase_ctor_ushort_uint_BSTDefaultScrapScatterTable(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_ushort_uint_BSTScatterTableScrapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_ushort_uint_BSTDefaultScrapScatterTable

// @f4 0x1424bd4d0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSNavmeshObstacleData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSNavmeshObstacleData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSNavmeshObstacleData

// @f4 0x1424bd530  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_ushort {
void BSTScatterTableBase_ctor_ushort_BSTSetKeyValuePolicy(void* apThis);

void* BSTScatterTable_ctor_ushort(void* apThis)
{
	BSTScatterTableBase_ctor_ushort_BSTSetKeyValuePolicy(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_ushort

// @f4 0x1424bd5b0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_ushort_BSTSetKeyValuePolicy {
struct BSTScatterTableEntry
{
    uint64_t key;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableBase
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry* pTable;
};

extern char BSTScatterTableKernel_deadbeef_ushort_BSTSetKeyValuePolicy;
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* heap, int* state);
extern void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
BSTScatterTableBase* BSTScatterTableBase_ctor_ushort_BSTSetKeyValuePolicy(BSTScatterTableBase* table, uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < auiSize) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->uiSize = capacity;
    table->uiFree = capacity;
    table->uiLastFree = capacity;
    table->pTerminator = reinterpret_cast<BSTScatterTableEntry*>(&BSTScatterTableKernel_deadbeef_ushort_BSTSetKeyValuePolicy);
    BSTScatterTableEntry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<BSTScatterTableEntry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->pTable = entries;
    if (auiSize != 0 && entries && table->uiSize) {
        uint32_t remaining = table->uiSize;
        for (BSTScatterTableEntry* entry = entries; remaining; --remaining, ++entry)
            entry->pNext = 0;
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_ushort_BSTSetKeyValuePolicy

// @f4 0x1424bd690  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_ushort_uint_BSTScatterTableScrapAllocator {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_ushort_uint_BSTScatterTableScrapAllocator;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct BSTScatterTableEntry_unsigned_short_unsigned_int {
    uint64_t payload[1];
    BSTScatterTableEntry_unsigned_short_unsigned_int* pNext;
};

struct ScrapStorage {
    ScrapHeap* pThreadScrapHeap;
    BSTScatterTableEntry_unsigned_short_unsigned_int* pTable;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        pThreadScrapHeap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        BSTScatterTableEntry_unsigned_short_unsigned_int* e = storage.pTable;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->pNext = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x10)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_ushort_uint_BSTScatterTableScrapAllocator),
      lastFreeIndex(capacity)
{
    storage.pTable = auiSize != 0
        ? static_cast<BSTScatterTableEntry_unsigned_short_unsigned_int*>(ScrapHeap_Allocate(storage.pThreadScrapHeap, static_cast<size_t>(capacity) * sizeof(BSTScatterTableEntry_unsigned_short_unsigned_int), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_ushort_uint_BSTScatterTableScrapAllocator

// @f4 0x1424bd940  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_ushort_uint {
struct BSTScatterTableScrapAllocator { ScrapHeap* pThreadScrapHeap; };   // the members used here

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_ushort_uint(BSTScatterTableScrapAllocator* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    apArg1->pThreadScrapHeap = reinterpret_cast<ScrapHeap*>(result);
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_ushort_uint

// @f4 0x1424bd980  bscore/bstscraphashmap.h:83
void BSTScatterTableBase_ctor_ushort_uint_BSTScatterTableScrapAllocator(void*);

void* BSTScrapHashMap_unsigned_short_unsigned_int_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_ushort_uint_BSTScatterTableScrapAllocator(ptr);
    return apArg1;
}

// @f4 0x1424bd9a0  bscore/bstscrapset.h:48
namespace ns_BSTScrapSet_unsigned_short_ctor {
struct BSTBTreePolicy_Node
{
    uint8_t unknown000[0x18];
    void* unknown018;
    uint8_t unknown020[0x50];
    uint32_t uiUsedEntries;
};

struct BSTScrapSet_unsigned_short
{
    uint8_t unknown000[0x8];
    uint32_t Map_uiActiveEntry;
    uint32_t Map_uiAllocatedSize;
    BSTBTreePolicy_Node* Map_pRoot;
    void* Map_pAvailNodes;
};

void BSTObjectArenaScrapAllocBase_ctor(BSTScrapSet_unsigned_short* object);
BSTBTreePolicy_Node* BSTObjectArenaScrapAlloc_Allocate(BSTScrapSet_unsigned_short* object, uint32_t size);

BSTScrapSet_unsigned_short* BSTScrapSet_unsigned_short_ctor(BSTScrapSet_unsigned_short* object)
{
    BSTObjectArenaScrapAllocBase_ctor(object);
    object->Map_uiAllocatedSize = 0xa;
    object->Map_uiActiveEntry = 0;
    object->Map_pRoot = nullptr;
    object->Map_pAvailNodes = nullptr;
    BSTBTreePolicy_Node* result = BSTObjectArenaScrapAlloc_Allocate(object, 0x80);
    result->uiUsedEntries = 0;
    result->unknown018 = nullptr;
    object->Map_pRoot = result;
    return object;
}
}   // namespace ns_BSTScrapSet_unsigned_short_ctor

// @f4 0x1424bd9f0  bscore/bstset.h:192
namespace ns_BSTSet_unsigned_short_BSTScatterTableDefaultHashPolicy_ctor {
void BSTScatterTableBase_ctor_ushort_BSTSetKeyValuePolicy(void*);

void* BSTSet_unsigned_short_BSTScatterTableDefaultHashPolicy_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_ushort_BSTSetKeyValuePolicy(ptr);
    return apArg1;
}
}   // namespace ns_BSTSet_unsigned_short_BSTScatterTableDefaultHashPolicy_ctor

// @f4 0x1424bda10  bscore/bstset.h:60
namespace ns_BSTSetBase_ctor_ushort {
void BSTScatterTableBase_ctor_ushort_BSTSetKeyValuePolicy(void*);

void* BSTSetBase_ctor_ushort(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_ushort_BSTSetKeyValuePolicy(ptr);
    return apArg1;
}
}   // namespace ns_BSTSetBase_ctor_ushort

// @f4 0x1424bdb60  bspathfinding/BSNavmesh.cpp:4027
namespace ns_OrphanVertexArray_ctor {
class Object
{
public:
    void* data;
    uint32_t capacity;
};

struct OrphanVertexArray
{
    uint64_t Array_pScrapHeap;
    uint64_t Array_pBuffer;
    uint32_t Array_uiAllocSize;
    uint32_t unk14;
    BSTArrayBase base;
};

struct Source
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t begin;
    uint32_t end;
};

extern uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;

void BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* reserve, uint32_t capacity, uint32_t elementSize);
void BSTScatterTableBase_ForEachImpl_OrphanVertexArray(void*,void**);

OrphanVertexArray* OrphanVertexArray_ctor(OrphanVertexArray* result, Source* arSet)
{
    Source* range = (Source*)((uint8_t*)arSet + 8);
    uint32_t count = arSet->end - range->begin;

    result->Array_pScrapHeap = 0;
    result->Array_pBuffer = 0;
    result->Array_uiAllocSize = 0;

    BSTArrayBase_ctor(&result->base);

    BSTArrayAllocatorFunctor<Object> reserve((Object*)result);
    *(void**)&reserve = &BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    BSTArrayBase_InitialReserve(&result->base, &reserve, count, 2);

    OrphanVertexArray* temp = result;
    BSTScatterTableBase_ForEachImpl_OrphanVertexArray(range, (void**)&temp);

    return result;
}
}   // namespace ns_OrphanVertexArray_ctor

// @f4 0x1424bdc50  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_dtor {
// A reference-counted object that deletes itself on the last release; the class is not identified yet.
class BSPathingDoor
{
public:
    virtual ~BSPathingDoor();

    long uiRefCount;
};

// The reference-count policy of BSTSmartPointer for objects that count their own references.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount
{
};

// A counted reference to an object, released through its policy.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* held = object;
        if (held && _InterlockedDecrement(&held->uiRefCount) == 0) {
            delete held;
        }
    }

    T* object;
};

// An element of the array; its fields are not identified yet.
struct BSNavmeshClosedDoorInfo
{
    BSTSmartPointer<BSPathingDoor> unk00;
    uint64_t unk08;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1424bdc50
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_dtor

// @f4 0x1424bdcd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_dtor {
struct BSNavmeshEdgeExtraInfo;  // BSNavmeshEdgeExtraInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshEdgeExtraInfo, BSTArrayHeapAllocator>
struct BSNavmeshEdgeExtraInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshEdgeExtraInfoArray::BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_dtor

// @f4 0x1424bdd10  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_dtor {
struct BSNavmeshTriangle;  // BSNavmeshTriangle
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshTriangle, BSTArrayHeapAllocator>
struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshTriangleArray::BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_dtor

// @f4 0x1424bdd50  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_dtor {
// A reference-counted object that deletes itself on the last release; the class is not identified yet.
class BSPathingDoor
{
public:
    virtual ~BSPathingDoor();

    long uiRefCount;
};

// The reference-count policy of BSTSmartPointer for objects that count their own references.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount
{
};

// A counted reference to an object, released through its policy.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* held = object;
        if (held && _InterlockedDecrement(&held->uiRefCount) == 0) {
            delete held;
        }
    }

    T* object;
};

// An element of the array; its fields are not identified yet.
struct BSNavmeshTriangleDoorPortal
{
    BSTSmartPointer<BSPathingDoor> unk00;
    uint64_t unk08;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x1424bdd50
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<BSNavmeshTriangleDoorPortal, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_dtor

// @f4 0x1424bddd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_dtor {
struct BSNavmeshVertex;  // BSNavmeshVertex
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshVertexArray::BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_dtor

// @f4 0x1424bde10  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_dtor {
struct BSNavmeshWaypoint;  // BSNavmeshWaypoint
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshWaypoint, BSTArrayHeapAllocator>
struct BSNavmeshWaypointArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshWaypointArray::BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_dtor

// @f4 0x1424bde50  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_dtor {
struct BSNavmesh_DisabledLink;  // BSNavmesh::DisabledLink
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmesh::DisabledLink, BSTArrayHeapAllocator>
struct BSNavmesh_DisabledLinkArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmesh_DisabledLinkArray::BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_dtor

// @f4 0x1424bde90  bscore/BSTArray.inl:155
namespace ns_BSTArray_NiPointer_BSNavmeshObstacleUndoData_BSTArrayHeapAllocator_dtor {
struct NiPointer_BSNavmeshObstacleUndoData { RefBase* m_pObject; };

struct BSTArray_NiPointer_BSNavmeshObstacleUndoData {
    NiPointer_BSNavmeshObstacleUndoData* pBuffer;
    uint64_t cap;
    uint32_t iSize;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_NiPointer_BSNavmeshObstacleUndoData_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void BSTArray_NiPointer_BSNavmeshObstacleUndoData::BSTArray_NiPointer_BSNavmeshObstacleUndoData_BSTArrayHeapAllocator_dtor() {
    NiPointer_BSNavmeshObstacleUndoData* p = pBuffer;
    if (p) {
        if (iSize) {
            size_t i = iSize;
            do {
                if (p->m_pObject) {
                    p->m_pObject->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        iSize = 0;
    }
    BSTArrayBase_dtor(&iSize);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_NiPointer_BSNavmeshObstacleUndoData_BSTArrayHeapAllocator_dtor

// @f4 0x1424bdf00  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_dtor {
struct BSNavmeshCoverEdge;  // BSNavmeshCoverEdge
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator>
struct BSNavmeshCoverEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSNavmeshCoverEdgeArray::BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_dtor

// @f4 0x1424bdf50  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_ushort_BSTScrapSet {
struct Node {
    uint8_t unk00[0x18];
    union {
        void* children[11];
        Node* next;
    };
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy;
extern "C" void BSTBTreePolicy_ClearNode_ushort_BSTScrapSet(BSTBTreePolicy* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(BSTBTreePolicy* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(BSTBTreePolicy* self);

struct BSTBTreePolicy {
    uint64_t pScrapHeap;
    uint32_t uiActiveEntry;
    int32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;

    void BSTBTreePolicy_dtor_ushort_BSTScrapSet();
};

void BSTBTreePolicy::BSTBTreePolicy_dtor_ushort_BSTScrapSet() {
    Node* r = pRoot;
    if (r != nullptr) {
        uint32_t n = r->uiUsedEntries;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_ushort_BSTScrapSet(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_ushort_BSTScrapSet(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        uiAllocatedSize -= 10;
    }
    pRoot = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = pAvailNodes; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    uiActiveEntry = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_ushort_BSTScrapSet

// @f4 0x1424be0d0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSNavmeshObstacleData {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct NiRefObject {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long m_uiRefCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&m_uiRefCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr {
    NiRefObject* ptr;
    ~SmartPtr() {
        if (ptr) ptr->DecRef();
    }
};
struct Page { SmartPtr cBuffer[128]; Page* pNext; };
struct BSTObjectArena {
    uint64_t pScrapHeap; Page* pHead; Page** ppTail; Page* pCurr;
    Page* pAvail; SmartPtr* pCurrAddPos; SmartPtr* pCurrHeadPos; uint32_t Size;
    void PopFront() {
        Page* next = pHead->pNext;
        if (pHead == pCurr) { pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead; pCurr = NULL; }
        else { pCurrHeadPos = next->cBuffer; }
        BSTObjectArenaScrapAlloc_Deallocate(this, pHead);
        pHead = next;
    }
    ~BSTObjectArena();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
BSTObjectArena::~BSTObjectArena() {
    while (Size != 0) { pCurrHeadPos->~SmartPtr(); ++pCurrHeadPos; if (pCurrHeadPos >= &pHead->cBuffer[128]) PopFront(); --Size; }
    while (pHead != NULL) { PopFront(); }
    pCurr = NULL; pCurrAddPos = NULL; pCurrHeadPos = NULL; ppTail = &pHead;
    while (pAvail != NULL) { Page* next = pAvail->pNext; BSTObjectArenaScrapAlloc_Deallocate(this, pAvail); pAvail = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSNavmeshObstacleData

// @f4 0x1424be240  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ushort_BSTScatterTableHeapAllocator {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_ushort_BSTScatterTableHeapAllocator(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTScatterTableBase_dtor_ushort_BSTScatterTableHeapAllocator(layout::BSTScatterTableBase_unsigned_short_unsigned_short* self)
{
    uint8_t* entries = reinterpret_cast<uint8_t*>(self->pTable);
    if (entries) {
        uint32_t count = self->uiSize;
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 8)) {
                BSTScatterTableKernel_NoOpFunctor_ushort_BSTScatterTableHeapAllocator(entries, entries + 2);
                *reinterpret_cast<void**>(entries + 8) = nullptr;
            }
            entries += 16;
        }
        void* buf = self->pTable;
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, buf, 0);
        self->uiSize = 0;
        self->uiFree = 0;
        self->pTable = nullptr;
        self->uiLastFree = 0;
    } else {
        self->uiSize = 0;
        self->uiFree = 0;
        self->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ushort_BSTScatterTableHeapAllocator

// @f4 0x1424be300  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ushort_BSTSetKeyValuePolicy {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    Counts counts;
    uint32_t uiLastFree;
    uint8_t field_10[16];
    Entry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_ushort_BSTSetKeyValuePolicy(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_ushort_BSTSetKeyValuePolicy(BSTScatterTableBase* container)
{
    Entry* entries = container->pTable;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_ushort_BSTSetKeyValuePolicy(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->pTable;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->pTable = 0;
        container->uiLastFree = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ushort_BSTSetKeyValuePolicy

// @f4 0x1424be3c0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ushort_uint_BSTScatterTableScrapAllocator {
struct HashEntry
{
	uint32_t key;
	uint32_t value;
	HashEntry* next;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	HashEntry* pTerminator;
	void* pThreadScrapHeap;
	HashEntry* pTable;
};

void BSTScatterTableKernel_NoOpFunctor_ushort_uint_BSTScatterTableScrapAllocator(HashEntry* entry, uint32_t* value);
void ScrapHeap_Deallocate(void* allocator, HashEntry* entries);

// Destroys every used entry, frees the entry block and resets the counts.
void BSTScatterTableBase_dtor_ushort_uint_BSTScatterTableScrapAllocator(BSTScatterTableBase* table)
{
	HashEntry* entry = table->pTable;
	if (entry)
	{
		uint32_t remaining = table->uiSize;
		while (remaining)
		{
			--remaining;
			if (entry->next)
			{
				BSTScatterTableKernel_NoOpFunctor_ushort_uint_BSTScatterTableScrapAllocator(entry, &entry->value);
				entry->next = NULL;
			}
			++entry;
		}
		ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
		table->uiSize = 0;
		table->uiFree = 0;
		table->pTable = NULL;
	}
	else
	{
		table->uiSize = 0;
		table->uiFree = 0;
	}
	table->uiLastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_ushort_uint_BSTScatterTableScrapAllocator

// @f4 0x1424be460  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ushort_BSNavmeshObstacleData {
// Atomically decrements the count and returns the new value.
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

inline void Free(void* block)
{
    GetMemoryManager().Deallocate(block, false);
}

class BSNavmeshObstacleData
{
public:
    virtual ~BSNavmeshObstacleData();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;         // 0x08
};

struct HashEntry
{
    uint64_t key;                       // 0x00
    BSNavmeshObstacleData* value;        // 0x08
    HashEntry* next;          // 0x10: null when the slot is empty
};

void BSTScatterTableKernel_NoOpFunctor_ushort_BSNavmeshObstacleData(HashEntry* entry, BSNavmeshObstacleData** value);

struct BSTScatterTableBase
{
    void BSTScatterTableBase_dtor_ushort_BSNavmeshObstacleData();   // clear

    uint32_t pad00;
    uint32_t uiSize;                  // 0x04
    uint32_t uiFree;                      // 0x08
    uint32_t uiLastFree;                  // 0x0c
    HashEntry* pTerminator;      // 0x10
    uint64_t pad18;
    HashEntry* pTable;       // 0x20
};

void BSTScatterTableBase::BSTScatterTableBase_dtor_ushort_BSNavmeshObstacleData()
{
    if (pTable)
    {
        HashEntry* entry = pTable;
        uint32_t count = uiSize;
        while (count)
        {
            --count;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_ushort_BSNavmeshObstacleData(entry, &entry->value);
                BSNavmeshObstacleData* value = entry->value;
                entry->next = 0;
                if (value && AtomicDecrement(&value->refCount) == 0)
                    value->DeleteThis();
            }
            ++entry;
        }
        Free(pTable);
        uiSize = 0;
        uiFree = 0;
        pTable = 0;
        uiLastFree = 0;
    }
    else
    {
        uiSize = 0;
        uiFree = 0;
        uiLastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ushort_BSNavmeshObstacleData

// @f4 0x1424be530  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSTArray_ushort {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ScatterEntry;
void BSTScatterTableKernel_NoOpFunctor_BSTArray_ushort(ScatterEntry* entry, uint64_t* value);

struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* chain;

    void Clear()
    {
        if (chain)
        {
            BSTScatterTableKernel_NoOpFunctor_BSTArray_ushort(this, &value);
            chain = 0;
        }
    }
};

struct ScatterCounts
{
    uint32_t uiSize;
    uint32_t uiFree;
};

struct ScatterTable
{
    uint32_t allocatorState;
    ScatterCounts counts;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;

    void BSTScatterTableBase_dtor_BSTArray_ushort();
};

inline void ReleaseEntries(ScatterEntry* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void ScatterTable::BSTScatterTableBase_dtor_BSTArray_ushort()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = counts.uiSize;
        while (remaining)
        {
            --remaining;
            entry->Clear();
            ++entry;
        }
        ReleaseEntries(entries);
        counts.uiSize = counts.uiFree = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        counts.uiSize = counts.uiFree = 0;
        freeHint = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSTArray_ushort

// @f4 0x1424be780
namespace ns_OrphanVertexArray_dtor {
struct OrphanVertexArray {
    void* Array_pScrapHeap;
    void* Array_pBuffer;
    uint32_t Array_uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void OrphanVertexArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(OrphanVertexArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void OrphanVertexArray::OrphanVertexArray_dtor()
{
    if (Array_pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_OrphanVertexArray_dtor

// @f4 0x1424be880  bspathfinding/BSNavmeshPortal.h:302
namespace ns_BSNavmeshClosedDoorInfo_operator_eq {

// BSNavmeshClosedDoorInfo  // src: PDB 1.10.155
struct BSNavmeshClosedDoorInfo
{
    BSPathingDoor* spDoor;
    uint16_t iTriangleIndex;

    // BSNavmeshClosedDoorInfo::operator==  // src: PDB 1.10.155
    bool BSNavmeshClosedDoorInfo_operator_eq(const BSNavmeshClosedDoorInfo* arPortal) const;
};

bool BSNavmeshClosedDoorInfo::BSNavmeshClosedDoorInfo_operator_eq(const BSNavmeshClosedDoorInfo* arPortal) const
{
    return arPortal->spDoor->GetNumericID() == spDoor->GetNumericID() &&
           arPortal->iTriangleIndex == iTriangleIndex;
}
}   // namespace ns_BSNavmeshClosedDoorInfo_operator_eq

// @f4 0x1424bea40  bspathfinding/BSNavmesh.cpp:2882
namespace ns_SphereEdgeIntersection_operator_gt {
static inline float AbsFloat(float x)
{
    return (x < 0.0f) ? -x : x;
}

struct AngleSinCos
{
    float fCos;
    float fSin;

    bool IsNotEqual(const AngleSinCos& aOther, float afTolerance = 0.01f) const
    {
        return AbsFloat(fCos - aOther.fCos) > afTolerance ||
               AbsFloat(fSin - aOther.fSin) > afTolerance;
    }

    AngleSinCos operator-(const AngleSinCos& aOther) const
    {
        AngleSinCos kResult;
        kResult.fCos = fCos * aOther.fCos + fSin * aOther.fSin;
        kResult.fSin = fSin * aOther.fCos - fCos * aOther.fSin;
        return kResult;
    }

    int GetQuadrant() const
    {
        int iQuad = 0;
        if (!(fSin >= 0.0f))
            iQuad = 3;
        if (!(fCos >= 0.0f))
            iQuad ^= 1;
        return iQuad;
    }

    bool operator>(const AngleSinCos& aOther) const
    {
        int iQuad1 = GetQuadrant();
        int iQuad2 = aOther.GetQuadrant();
        return (iQuad1 > iQuad2) ||
               (iQuad1 == iQuad2 &&
                (((iQuad1 == 0 || iQuad1 == 3) && fSin > aOther.fSin) ||
                 ((iQuad1 == 1 || iQuad1 == 2) && !(fSin >= aOther.fSin))));
    }
};

enum ANGLE_DIRECTION
{
    ANGLE_DIRECTION_CW = 0,
    ANGLE_DIRECTION_CCW = 1
};

struct SphereEdgeIntersection
{
    int iEdgeIndex;
    AngleSinCos Angle;
    AngleSinCos StartAngle;
    ANGLE_DIRECTION Dir;

    bool operator>(const SphereEdgeIntersection& aIntersection) const;
};

// src: PC_PDB_2019 0x1424bea40
bool SphereEdgeIntersection::operator>(const SphereEdgeIntersection& aIntersection) const
{
    if (!Angle.IsNotEqual(StartAngle))
        return Dir == ANGLE_DIRECTION_CCW;
    if (!aIntersection.Angle.IsNotEqual(StartAngle))
        return Dir == ANGLE_DIRECTION_CW;

    return (Angle - StartAngle) > (aIntersection.Angle - StartAngle);
}
}   // namespace ns_SphereEdgeIntersection_operator_gt

// @f4 0x1424beb70  bscore/bstarrayalg.h:184
namespace ns_ArrayEqualFunctor_operator_call_BSNavmeshClosedDoorInfo {
struct BSNavmeshClosedDoorInfo;
struct Object2;
struct BSPathingDoor;
struct Object4;

struct BSNavmeshClosedDoorInfo
{
    BSPathingDoor* spDoor; // +0x0
    unsigned short iTriangleIndex; // +0x8
};

struct Object2
{
    Object4* spDoor; // +0x0
    unsigned short iTriangleIndex; // +0x8
};

struct BSPathingDoor
{
    virtual void unk0();
    virtual void GetType();
    virtual int GetNumericID(Object2*, BSNavmeshClosedDoorInfo*);
};

struct Object4
{
    virtual void unk0();
    virtual void GetType();
    virtual int GetNumericID();
};


unsigned char ArrayEqualFunctor_operator_call_BSNavmeshClosedDoorInfo(void* apArg1, Object2* arOne, BSNavmeshClosedDoorInfo* arTwo)
{
    Object4* value = arOne->spDoor;
    int result = arTwo->spDoor->GetNumericID(arOne, arTwo);
    int result2 = value->GetNumericID();
    unsigned char value4;
    if (result == result2 && arTwo->iTriangleIndex == arOne->iTriangleIndex)
    {
        value4 = 1;
    }
    else
    {
        value4 = 0;
    }
    return value4;
}
}   // namespace ns_ArrayEqualFunctor_operator_call_BSNavmeshClosedDoorInfo

// @f4 0x1424bebd0  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_91034c73_operator_call {
// Registers the value with the given owner.  src: reasoned name
void BSNavmesh_UpdatePrecutState(void* owner, uint32_t value, uint8_t mode);

// Holder forwarding a value to its owner.  src: reasoned name
struct Forwarder {
    void* owner;        // +0
};

// Forwards the value to the owner's owner.  src: reasoned name
int32_t BSTSetBase_SetForEachConstShimFunctor_lambda_91034c73_operator_call(Forwarder* self, uint32_t* akKey)
{
    void* owner = self->owner;
    uint32_t v = *akKey;
    BSNavmesh_UpdatePrecutState(*(void**)owner, v, 1);
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_91034c73_operator_call

// @f4 0x1424bec50  bspathfinding/BSNavmesh.cpp:4028
namespace ns_OrphanVertexArray_operator_call {
namespace BSContainer { enum ForEachResult : uint32_t { kContinue = 1, kStop = 0, kOther = 1 }; }
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    uint16_t* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unk14;
};
struct OrphanVertexArray : BSScrapArrayAllocator {
    BSTArrayBase array;
    BSContainer::ForEachResult OrphanVertexArray_operator_call(unsigned short ausIndex);
};

BSContainer::ForEachResult OrphanVertexArray::OrphanVertexArray_operator_call(unsigned short ausIndex) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = array.AddUninitialized(functor, uiAllocSize, sizeof(uint16_t));
    switch (index) { case 0xFFFFFFFFu: break; default: goto after; }
    return BSContainer::kContinue;
after:
    uint16_t* slot = pBuffer + index;
    if (!slot) return BSContainer::kContinue;
    *slot = ausIndex;
    return BSContainer::kContinue;
}
}   // namespace ns_OrphanVertexArray_operator_call

// @f4 0x1424becc0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_ushort_BSNavmeshObstacleData(void*, int);

void* BSTHashMap_scalar_deleting_dtor_ushort(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_ushort_BSNavmeshObstacleData((char*)apArg1 + 8, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x1424bed20
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ushort_BSTSetKeyValuePolicy {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_ushort_BSTSetKeyValuePolicy(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ushort_BSTSetKeyValuePolicy

// @f4 0x1424bed70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ushort_BSNavmesh {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_ushort_BSNavmesh(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ushort_BSNavmesh

// @f4 0x1424bedc0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ushort_BSNavmeshObstacleData {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_ushort_BSNavmeshObstacleData(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr) {
        reinterpret_cast<NiRefObject*>(ref)->DecRefCount();
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_ushort_BSNavmeshObstacleData

// @f4 0x1424bee30
namespace ns_BSNavmesh_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSNavmesh_dtor(void*, int);

void* BSNavmesh_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSNavmesh_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSNavmesh_scalar_deleting_dtor

// @f4 0x1424bee90
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_ushort(void* apArg1, unsigned char apArg2)
{
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}

// @f4 0x1424beee0  bscore/BSTArray.inl:602
namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_Add_BSNavmesh {
// BSTArray<ushort, BSTArrayHeapAllocator>
struct UshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(uint16_t&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t UshortArray::Add(uint16_t&& amValue)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t iindex = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint16_t));
    new (&static_cast<uint16_t*>(data)[iindex]) uint16_t(amValue);
    return iindex;
}
}   // namespace ns_BSTArray_unsigned_short_BSTArrayHeapAllocator_Add_BSNavmesh

// @f4 0x1424bef40  bscore/BSTArray.inl:584
struct IndexArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;

    uint32_t BSTArray_BSNavmeshEdge_BSTArrayHeapAllocator_Add(const uint32_t& value);
};

uint32_t IndexArray::BSTArray_BSNavmeshEdge_BSTArrayHeapAllocator_Add(const uint32_t& value)
{
    const uint32_t capacity = storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&storage);
    const uint32_t iindex = count.AddUninitialized(functor, capacity, sizeof(uint32_t));
    if (iindex != uint32_t(-1)) {
        uint32_t* slot = static_cast<uint32_t*>(storage.data) + iindex;
        if (slot) {
            *slot = value;
        }
    }
    return iindex;
}

// @f4 0x1424befa0  bscore/BSTArray.inl:616
namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_Add_2 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_Add();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_Add()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 12);
}
}   // namespace ns_BSTArray_BSNavmesh_DisabledLink_BSTArrayHeapAllocator_Add_2

// @f4 0x1424befe0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BSNavmeshObstacleData {
struct NiPointer_BSNavmeshObstacleData
{
    void* m_pObject;
};

struct BSTObjectArena
{
    uint8_t unknown000[0x38];
    uint32_t Size;
};

struct ResultObject
{
    void* unknown000;
};

struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

extern "C" long _InterlockedIncrement(long* addend);

extern "C" ResultObject* BSTObjectArena_Reserve_BSNavmeshObstacleData();

uint32_t BSTObjectArena_Add_BSNavmeshObstacleData(BSTObjectArena* object, NiPointer_BSNavmeshObstacleData* arElem)
{
    ResultObject* result = BSTObjectArena_Reserve_BSNavmeshObstacleData();
    if (result != NULL)
    {
        result->unknown000 = arElem->m_pObject;
        RefCounted* value = (RefCounted*)arElem->m_pObject;
        if (value != NULL)
            _InterlockedIncrement(&value->refCount);
        result->unknown000 = value;
    }
    return object->Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSNavmeshObstacleData

// @f4 0x1424bf040  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSNavmeshEdge_BSTArrayHeapAllocator_AddUninitialized {
struct BSNavmeshEdge;  // BSNavmeshEdge

// BSTArray<BSNavmeshEdge, BSTArrayHeapAllocator>
struct BSNavmeshEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshEdgeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSNavmeshEdge) */);
}
}   // namespace ns_BSTArray_BSNavmeshEdge_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1424bf080  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ushort_BSTScrapSet {
struct NameEntry
{
    uint64_t unk00;
    uint64_t pNode;
};

struct NameTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t entries[1];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ushort_BSTScrapSet(NameEntry* output, NameTable* apNode, uint32_t auiIndex)
{
    uint16_t* chars = (uint16_t*)apNode;
    memcpy_s(output, 2, &chars[auiIndex], 2);
    output->pNode = apNode->entries[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_ushort_BSTScrapSet

// @f4 0x1424bf0d0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_ushort_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_ushort_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_ushort_BSTSetKeyValuePolicy

// @f4 0x1424bf290  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSNavmeshObstacleData {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct NiRefObject {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long m_uiRefCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&m_uiRefCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item {
    NiRefObject* ptr;

    ~Item() {
        NiRefObject* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page {
    Item cBuffer[128];
    Page* pNext;
};

struct BSTObjectArena {
    uint64_t pScrapHeap;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Item* pCurrAddPos;
    Item* pCurrHeadPos;
    uint32_t Size;

    void PopFrontPage(Page* cur, Page* next, bool freePages) {
        if (cur == pCurr) {
            pCurrAddPos = NULL;
            pCurrHeadPos = NULL;
            ppTail = &pHead;
            pCurr = NULL;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = next;
    }

    void Clear(bool freePages);
};

// Releases remaining smart-pointer items and clears or frees backing queue pages.
// src: reasoned name
void BSTObjectArena::Clear(bool abFreeMemory) {
    while (Size != 0) {
        pCurrHeadPos->~Item();
        Page* cur = pHead;
        ++pCurrHeadPos;
        if (pCurrHeadPos >= &cur->cBuffer[128]) {
            PopFrontPage(cur, cur->pNext, abFreeMemory);
        }
        --Size;
    }
    while (pHead != NULL) {
        PopFrontPage(pHead, pHead->pNext, abFreeMemory);
    }
    pCurr = NULL;
    pCurrAddPos = NULL;
    pCurrHeadPos = NULL;
    ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail != NULL) {
            Page* pnext = pAvail->pNext;
            BSTObjectArenaScrapAlloc_Deallocate(this, pAvail);
            pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSNavmeshObstacleData

// @f4 0x1424bf3f0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSNavmeshObstacleData {

struct BSTObjectArena;
void BSTObjectArena_RemoveHeadPage_BSNavmeshObstacleData(BSTObjectArena* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 128 entries; the read cursor at +0x30, the count at +0x38.
struct BSTObjectArena
{
	void* pScrapHeap;
	NiRefObject** pHead;
	void* ppTail;
	void* pCurr;
	void* pAvail;
	void* pCurrAddPos;
	NiRefObject** pCurrHeadPos;
	int Size;

	void BSTObjectArena_ClearFront_BSNavmeshObstacleData(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void BSTObjectArena::BSTObjectArena_ClearFront_BSNavmeshObstacleData(bool abFreeMemory)
{
	NiRefObject* object = *pCurrHeadPos;
	if (object)
		object->DecRefCount();

	++pCurrHeadPos;
	if (pCurrHeadPos >= pHead + 128)
		BSTObjectArena_RemoveHeadPage_BSNavmeshObstacleData(this, abFreeMemory);
	--Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSNavmeshObstacleData

// @f4 0x1424bf450  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_ushort_BSTScrapSet {
extern void BSTBTreePolicy_ClearNode_ushort_BSTScrapSet(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_ushort_BSTScrapSet(void* self, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_ushort_BSTScrapSet(self, base + 0x10, &dummy, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x18);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_ushort_BSTScrapSet

// @f4 0x1424bf510  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_ushort_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_ushort_BSTSetKeyValuePolicy(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_ushort_BSTSetKeyValuePolicy

// @f4 0x1424bf560  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_ushort_BSTScrapSet {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* self);

struct BSTBTreePolicy {
    uint8_t unk00[0xc];
    uint32_t uiAllocatedSize;
    uint8_t unk10[0x8];
    void* pAvailNodes;
};

struct Node {
    uint8_t unk00[0x18];
    void* next;
    uint8_t unk20[0x50];
    uint32_t uiUsedEntries;
};

extern "C" void BSTBTreePolicy_DeleteNode_ushort_BSTScrapSet(BSTBTreePolicy* self, Node* apNode, bool abFreeMemory)
{
    if (abFreeMemory) {
        BSTObjectArenaScrapAlloc_Deallocate(self);
        self->uiAllocatedSize -= 0xa;
        return;
    }
    void* head = self->pAvailNodes;
    apNode->uiUsedEntries = 0;
    apNode->next = head;
    self->pAvailNodes = apNode;
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_ushort_BSTScrapSet

// @f4 0x1424bf780  bscore/bsthashmap.h:211
namespace ns_BSTHashMapBase_GetAt_ushort_BSNavmeshObstacleData {
extern "C" void BSCRC32_GenerateCRC_2(void* out, uint32_t value, uint32_t zero);
extern "C" void BSTScatterTableKernel_GetAt_ushort_BSNavmeshObstacleData(void* self, void* a, uint32_t b, void* c, void* d);

struct Cls {
    uint8_t unk00[8];
    uint8_t unk08[0x20];
    void* pTable;
};

extern "C" void BSTHashMapBase_GetAt_ushort_BSNavmeshObstacleData(Cls* self, void* aKey, void* aValue)
{
    uint32_t local;
    uint8_t* rsi = reinterpret_cast<uint8_t*>(self) + 8;
    BSCRC32_GenerateCRC_2(&local, *reinterpret_cast<uint16_t*>(aKey), 0);
    BSTScatterTableKernel_GetAt_ushort_BSNavmeshObstacleData(rsi, *reinterpret_cast<void**>(rsi + 0x20), local, aKey, aValue);
}
}   // namespace ns_BSTHashMapBase_GetAt_ushort_BSNavmeshObstacleData

// @f4 0x1424bf890  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_ushort_NiPointer_BSNavmesh_2 {
// src: PC_PDB_2019 0x1424bf890
// BSTScatterTableKernel<unsigned short, NiPointer<BSNavmeshObstacleData>, ...>::GetAt (BSPathfinding/BSNavmesh.cpp):
// walks the chain starting at the key's home slot and returns the entry holding the key, or null.

class BSNavmeshObstacleData;


// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>>)
struct BSTScatterTableEntry
{
    unsigned short Key;
    NiPointer<BSNavmeshObstacleData> Value;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ...>)
struct NavmeshObstacleTableTraits
{
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<unsigned short>)
struct UShortHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableKernel<unsigned short, NiPointer<BSNavmeshObstacleData>, ...>)
class BSTScatterTableKernel : public NavmeshObstacleTableTraits, public UShortHashPolicy
{
public:
    const BSTScatterTableEntry* GetAt(const BSTScatterTableEntry* apTable, unsigned int aHashValue,
                                           const unsigned short& aKey) const;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

const BSTScatterTableEntry* BSTScatterTableKernel::GetAt(const BSTScatterTableEntry* apTable,
                                                                   unsigned int aHashValue,
                                                                   const unsigned short& aKey) const
{
    const BSTScatterTableEntry* presult = 0;
    if (apTable)
    {
        const BSTScatterTableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->pNext)
        {
            do
            {
                if (pentry->Key == aKey)
                {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_ushort_NiPointer_BSNavmesh_2

// @f4 0x1424bf8f0  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_ushort_BSNavmesh_2 {
// One entry of the hash map: key, value, chain link.
struct BSTScatterTableEntry {
    uint32_t Key;            // 00
    void* Value;             // 08
    BSTScatterTableEntry* pNext;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct BSTScatterTableKernel {
    char pad00[4];
    uint32_t uiSize;          // 04
    char pad08[8];
    BSTScatterTableEntry* pTerminator;   // 10 (end of chain)

    BSTScatterTableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_ushort_BSNavmesh_2(BSTScatterTableEntry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
BSTScatterTableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_ushort_BSNavmesh_2(BSTScatterTableEntry* apTable, uint32_t aHashValue, const uint32_t& aKey)
{
    BSTScatterTableEntry* presult = NULL;
    if (apTable != NULL)
    {
        BSTScatterTableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry != NULL && pentry->pNext != NULL)
        {
            do
            {
                if (pentry->Key == aKey)
                {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry != NULL && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTArray_ushort_BSNavmesh_2

// @f4 0x1424bf970  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ushort_BSTScatterTableHeapAllocator {
// One bucket of the table: a 16-bit key, a 16-bit value, and the next entry of
// the bucket's collision chain.  src: reasoned from the target listing
struct BSTScatterTableEntry_unsigned_short_unsigned_short
{
    uint16_t Key;
    uint16_t Value;
    uint32_t unk04;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pNext;
};

// The lookup side of the table.  src: reasoned from the target listing
struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pTerminator;
    uint64_t unk18;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pTable;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint16_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_ushort_BSTScatterTableHeapAllocator(BSTScatterTableBase* table, uint16_t* aKey, uint16_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    BSTScatterTableEntry_unsigned_short_unsigned_short* result = 0;
    BSTScatterTableEntry_unsigned_short_unsigned_short* entry = 0;
    if (table->pTable != 0)
        entry = &table->pTable[hash & (table->uiSize - 1)];

    if (entry != 0 && entry->pNext != 0) {
        do {
            if (entry->Key == *aKey) {
                result = entry;
                break;
            }
            entry = entry->pNext;
        } while (entry != 0 && entry != table->pTerminator);
    }

    bool found = result != 0;
    if (found)
        *aValue = result->Value;
    return found;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ushort_BSTScatterTableHeapAllocator

// @f4 0x1424bfa20  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_ushort_uint_BSTScatterTableScrapAllocator {
struct BSTScatterTableEntry_unsigned_short_unsigned_int
{
    uint16_t Key;
    uint16_t unk02;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_short_unsigned_int* pNext;
};

struct BSTScatterTableBase
{
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    BSTScatterTableEntry_unsigned_short_unsigned_int* pTerminator;
    uint64_t pThreadScrapHeap;
    BSTScatterTableEntry_unsigned_short_unsigned_int* pTable;
};
void BSCRC32_GenerateCRC_2(uint32_t*,uint32_t,uint32_t);

bool BSTScatterTableBase_GetAtImpl_ushort_uint_BSTScatterTableScrapAllocator(BSTScatterTableBase* table, const uint16_t* aKey, uint32_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    BSTScatterTableEntry_unsigned_short_unsigned_int* found = nullptr;
    if (table->pTable != nullptr)
    {
        BSTScatterTableEntry_unsigned_short_unsigned_int* bucket = &table->pTable[hash & (table->uiSize - 1)];
        if (bucket != nullptr && bucket->pNext != nullptr)
        {
            do
            {
                if (bucket->Key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->pNext;
            } while (bucket != nullptr && bucket != table->pTerminator);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->Value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_ushort_uint_BSTScatterTableScrapAllocator

// @f4 0x1424bfab0  bscore/BSTScatterTable.h:1133
extern "C" void BSCRC32_GenerateCRC_2(void* self, uint32_t a, uint32_t b);
extern "C" void BSTScatterTableKernel_GetAt_ushort_BSNavmeshObstacleData(void* self, void* a, uint32_t b, void* c, void* d);

extern "C" void BSTScatterTableBase_GetAtImpl_ushort_BSNavmeshObstacleData(void* self, void* a, void* b)
{
    uint32_t local;
    BSCRC32_GenerateCRC_2(&local, *reinterpret_cast<uint16_t*>(a), 0);
    BSTScatterTableKernel_GetAt_ushort_BSNavmeshObstacleData(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), local, a, b);
}

// @f4 0x1424bfb10  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BSTArray_ushort {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct BSTScatterTableEntry
{
    uint32_t Key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t Value;     // 0x08
    BSTScatterTableEntry* pNext;  // 0x10
};

struct BSTScatterTableBase
{
    uint32_t unk00;        // 0x00
    uint32_t uiSize;         // 0x04
    uint64_t m_next;        // 0x08
    BSTScatterTableEntry* pTerminator;      // 0x10
    uint64_t unk18;        // 0x18
    BSTScatterTableEntry* pTable;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_BSTArray_ushort(BSTScatterTableBase* table, const uint32_t* aKey, uint64_t* aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);

    BSTScatterTableEntry* found = nullptr;
    if (table->pTable != nullptr)
    {
        BSTScatterTableEntry* bucket = &table->pTable[hash & (table->uiSize - 1)];
        if (bucket != nullptr && bucket->pNext != nullptr)
        {
            do
            {
                if (bucket->Key == *aKey)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->pNext;
            } while (bucket != nullptr && bucket != table->pTerminator);
        }
    }

    bool any = found != nullptr;
    if (any)
        *aValue = found->Value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSTArray_ushort

// @f4 0x1424bfd40  bspathfinding/BSNavmeshGrid.h:79
// Reports the handle stored at the address the interface slot is given.
int BSNavmeshGrid_GetGridSize(const BSNavmeshGrid* value)
{
    return value->iGridSize;
}

// @f4 0x1424bfd50  bscore/bstscrapset.h:56
namespace ns_BSTScrapSet_unsigned_short_GetIsElement {
void BSTBTreePolicy_QContainsKeyImpl_ushort();

void BSTScrapSet_unsigned_short_GetIsElement(void)
{
    BSTBTreePolicy_QContainsKeyImpl_ushort();
    return;
}
}   // namespace ns_BSTScrapSet_unsigned_short_GetIsElement

// @f4 0x1424bfd60  bspathfinding/BSNavmeshGrid.h:176
namespace ns_BSNavmeshGrid_GetMeshBounds {
struct BSNavmeshGrid;
struct NiPoint3;
struct Arg2;

struct BSNavmeshGrid
{
	char pad00[0xc];
	unsigned int GridBoundsMin_x;
	unsigned int GridBoundsMin_y;
	unsigned int GridBoundsMin_z;
	unsigned int GridBoundsMax_x;
	unsigned int GridBoundsMax_y;
	unsigned int GridBoundsMax_z;
    void GetMeshBounds(NiPoint3& apArg1, Arg2* apArg2);
};

struct NiPoint3
{
	unsigned int x;
	unsigned int y;
	unsigned int z;
};

struct Arg2
{
	unsigned int x;
	unsigned int y;
	unsigned int z;
};

void BSNavmeshGrid::GetMeshBounds(NiPoint3& aMin, Arg2* aMax)
{
	aMin.x = GridBoundsMin_x;
	aMin.y = GridBoundsMin_y;
	aMin.z = GridBoundsMin_z;
	aMax->x = GridBoundsMax_x;
	aMax->y = GridBoundsMax_y;
	unsigned int u202 = GridBoundsMax_z;
	aMax->z = u202;
}
}   // namespace ns_BSNavmeshGrid_GetMeshBounds

// @f4 0x1424bfd90  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ushort_BSTSetKeyValuePolicy {
struct BSTScatterTableEntry
{
    uint64_t value;     // 00
    BSTScatterTableEntry* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry* BSTScatterTableKernel_GetNewEntry_ushort_BSTSetKeyValuePolicy(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    BSTScatterTableEntry* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ushort_BSTSetKeyValuePolicy

// @f4 0x1424bfde0  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_ushort_uint_BSTScatterTableScrapAllocator {
struct BSTScatterTableEntry_unsigned_short_unsigned_int
{
    uint64_t value;     // 00
    BSTScatterTableEntry_unsigned_short_unsigned_int* pNext;    // 08
};

struct BSTScatterTableKernel
{
    uint32_t unk00;       // 00
    uint32_t uiSize;    // 04
    uint32_t uiFree;   // 08
    uint32_t uiLastFree;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
BSTScatterTableEntry_unsigned_short_unsigned_int* BSTScatterTableKernel_GetNewEntry_ushort_uint_BSTScatterTableScrapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_short_unsigned_int* apTable)
{
    BSTScatterTableEntry_unsigned_short_unsigned_int* presult = 0;
    if (table->uiFree != 0) {
        uint32_t mask = table->uiSize - 1;
        do {
            table->uiLastFree = (table->uiLastFree - 1) & mask;
            BSTScatterTableEntry_unsigned_short_unsigned_int* pentry = &apTable[table->uiLastFree];
            if (pentry->pNext == 0) {
                presult = pentry;
            }
        } while (presult == 0);
        --table->uiFree;
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_ushort_uint_BSTScatterTableScrapAllocator

// @f4 0x1424bfe30  bspathfinding/BSNavmeshTriangle.h:443
// An object with packed flags at +0x10.  src: reasoned name
struct Flags {
    char unknown000[0x10];
    uint32_t TriangleFlags;

    uint32_t BSNavmeshTriangle_GetObjectCount() const;
};

// The 3-bit field at bit 13.
uint32_t Flags::BSNavmeshTriangle_GetObjectCount() const
{
    return (TriangleFlags >> 13) & 7;
}

// @f4 0x1424bfe40  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_ushort_BSTSetKeyValuePolicy {
// BSTScatterTableKernel_GetOccupied_ushort_BSTSetKeyValuePolicy: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry {
    uint64_t unk00;  // 00
    void*    pNext;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry* a_it, const BSTScatterTableEntry* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry* BSTScatterTableKernel_GetOccupied_ushort_BSTSetKeyValuePolicy(BSTScatterTableEntry* apStart, BSTScatterTableEntry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_ushort_BSTSetKeyValuePolicy

// @f4 0x1424bfe60  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_ushort_BSTScatterTableScrapAllocator {
// BSTScatterTableKernel_GetOccupied_ushort_BSTScatterTableScrapAllocator: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct BSTScatterTableEntry_unsigned_short_unsigned_int {
    uint64_t unk00;  // 00
    void*    pNext;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const BSTScatterTableEntry_unsigned_short_unsigned_int* a_it, const BSTScatterTableEntry_unsigned_short_unsigned_int* a_end)
{
    return a_it < a_end && a_it->pNext == 0;
}

BSTScatterTableEntry_unsigned_short_unsigned_int* BSTScatterTableKernel_GetOccupied_ushort_BSTScatterTableScrapAllocator(BSTScatterTableEntry_unsigned_short_unsigned_int* apStart, BSTScatterTableEntry_unsigned_short_unsigned_int* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_ushort_BSTScatterTableScrapAllocator

// @f4 0x1424bfe80  bspathfinding/BSNavmeshTriangle.h:466
namespace ns_BSNavmeshTriangle_GetPrecutCount {
struct BSNavmeshTriangle;

struct BSNavmeshTriangle
{
	char pad00[0x10];
	unsigned int TriangleFlags;
    unsigned int GetPrecutCount();
};

extern unsigned int NAVMESH_TRIANGLE_PRECUT_MASK_BSNavmesh;

unsigned int BSNavmeshTriangle::GetPrecutCount()
{

	return (TriangleFlags >> 0x14) & (NAVMESH_TRIANGLE_PRECUT_MASK_BSNavmesh >> 0x14);
}
}   // namespace ns_BSNavmeshTriangle_GetPrecutCount

// @f4 0x1424bfea0  bspathfinding/BSNavmeshGrid.h:197
namespace ns_BSNavmeshGrid_GetTriangleArray {
struct BSNavmeshGrid {
    uint32_t iGridSize;
    int fColumnSectionLen;
    int fRowSectionLen;
    int GridBoundsMin_x;
    int GridBoundsMin_y;
    int GridBoundsMin_z;
    int GridBoundsMax_x;
    int GridBoundsMax_y;
    int GridBoundsMax_z;
    int unk24;
    void** GridData;
    void* GetTriangleArray(uint32_t col, uint32_t row);
};

void* BSNavmeshGrid::GetTriangleArray(uint32_t aiColumn, uint32_t aiRow) {
    uint64_t index = (uint64_t)(iGridSize * aiRow + aiColumn) * 3;
    return &GridData[index];
}
}   // namespace ns_BSNavmeshGrid_GetTriangleArray

// @f4 0x1424bfec0  bspathfinding/BSNavmeshGrid.h:162
namespace ns_BSNavmeshGrid_GetTriangleArray_2 {
struct BSNavmeshGrid_GetTriangleArray_2_Cell
{
    uint8_t data[0x18];
};

// Reasoned: a square grid (side at 0x00, cells at 0x28); the cell at a flat index, or NULL.
struct BSNavmeshGrid
{
    BSNavmeshGrid_GetTriangleArray_2_Cell* BSNavmeshGrid_GetTriangleArray_2(uint32_t index);

    uint32_t            iGridSize;  // 0x00
    uint8_t             unk04[0x24];
    BSNavmeshGrid_GetTriangleArray_2_Cell* GridData; // 0x28
};

BSNavmeshGrid_GetTriangleArray_2_Cell* BSNavmeshGrid::BSNavmeshGrid_GetTriangleArray_2(uint32_t aiGridIndex)
{
    if (aiGridIndex >= iGridSize * iGridSize)
        return NULL;
    return &GridData[aiGridIndex];
}
}   // namespace ns_BSNavmeshGrid_GetTriangleArray_2

// @f4 0x1424bfee0  bspathfinding/BSNavmeshGrid.h:148
namespace ns_BSNavmeshGrid_GetTriangleArray_3 {
struct BSNavmeshGrid {
    uint32_t iGridSize;
    int fColumnSectionLen;
    int fRowSectionLen;
    int GridBoundsMin_x;
    int GridBoundsMin_y;
    int GridBoundsMin_z;
    int GridBoundsMax_x;
    int GridBoundsMax_y;
    int GridBoundsMax_z;
    int unk24;
    void** GridData;
    void* GetTriangleArray(uint32_t col, uint32_t row);
};

void* BSNavmeshGrid::GetTriangleArray(uint32_t aiColumn, uint32_t aiRow) {
    uint64_t index = (uint64_t)(iGridSize * aiRow + aiColumn) * 3;
    return &GridData[index];
}
}   // namespace ns_BSNavmeshGrid_GetTriangleArray_3

// @f4 0x1424bff00  bspathfinding/BSNavmeshTriangle.h:362
namespace ns_BSNavmeshTriangle_GetTriangleFlags {
struct BSNavmeshTriangle
{
    int unk00;
    int unk04;
    int unk08;
    int fHeight;
    int TriangleFlags;
    int GetTriangleFlags() const;
};
int BSNavmeshTriangle::GetTriangleFlags() const
{
    return TriangleFlags;
}
}   // namespace ns_BSNavmeshTriangle_GetTriangleFlags

// @f4 0x1424bff10  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_ushort_BSTScatterTableHeapAllocator(void* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= auiHashValue;
    result <<= 4;
    result += apTable;

    return result;
}

// @f4 0x1424bff30  bscore/BSTScatterTable.h:217
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_ushort_BSTSetKeyValuePolicy(void* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= auiHashValue;
    result <<= 4;
    result += apTable;

    return result;
}

// @f4 0x1424bff50  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSNavmesh_2(layout::BSTScatterTableKernel_unsigned_short_unsigned_int* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = rcx->uiSize;
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= auiHashValue;
    result <<= 4;
    result += apTable;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh_2

// @f4 0x1424bff70  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSNavmesh_3(layout::BSTScatterTableKernel_unsigned_short_unsigned_int* rcx, uint64_t apTable, uint32_t auiHashValue)
{
    uint32_t val = rcx->uiSize;
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= auiHashValue;
    result <<= 4;
    result += apTable;

    return result;
}

// @f4 0x1424bff90  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSNavmeshObstacleData(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x1424bffb0  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTArray_ushort(void* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x1424bffd0  bscore/BSTScatterTable.h:213
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_ushort_BSTSetKeyValuePolicy(unsigned int* ring, unsigned int auiHashValue)
{
    return (ring[1] - 1) & auiHashValue;
}

// @f4 0x1424bffe0  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_BSNavmesh {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSNavmesh(layout::BSTScatterTableKernel_unsigned_short_unsigned_int* ring, unsigned int auiHashValue)
{
    return (ring->uiSize - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSNavmesh

// @f4 0x1424bfff0  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_ushort_BSTSetKeyValuePolicy {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct BSTScatterTableEntry
{
    void* value;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    unsigned int pad00;
    unsigned int uiSize;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots(BSTScatterTableKernel* table, BSTScatterTableEntry* apTable)
{
    if (apTable)
    {
        for (unsigned int uisize = table->uiSize; uisize != 0; --uisize, ++apTable)
            apTable->pNext = 0;
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_ushort_BSTSetKeyValuePolicy

// @f4 0x1424c0010  bscore/BSTScatterTable.h:701
namespace ns_BSTScatterTableKernel_InitializeTable_ushort_BSTScatterTableScrapAllocator {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct BSTScatterTableEntry_unsigned_short_unsigned_int
{
    void* value;
    BSTScatterTableEntry_unsigned_short_unsigned_int* pNext;
};

struct BSTScatterTableKernel
{
    unsigned int pad00;
    unsigned int uiSize;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_short_unsigned_int* apTable)
{
    if (apTable)
    {
        for (unsigned int uisize = table->uiSize; uisize != 0; --uisize, ++apTable)
            apTable->pNext = 0;
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_ushort_BSTScatterTableScrapAllocator

// @f4 0x1424c0030  bspathfinding/BSNavmeshGrid.h:71
void BSNavmeshGrid_IsTriangleInGridCell_2(const unsigned int* grid, void* context, unsigned int index);

// Converts a column/row pair into a cell index with the grid's width (its first field) and hands it to BSNavmeshGrid_IsTriangleInGridCell_2.
void BSNavmeshGrid_IsTriangleInGridCell(const BSNavmeshGrid* grid, void* aiTriangle, unsigned int aiColumn, unsigned int aiRow)
{
    BSNavmeshGrid_IsTriangleInGridCell_2(reinterpret_cast<const unsigned int*>(grid), aiTriangle, grid->iGridSize * aiRow + aiColumn);
}

// @f4 0x1424c0070  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_MoveItems {
struct BSNavmeshClosedDoorInfo;  // BSNavmeshClosedDoorInfo

// BSTArray<BSNavmeshClosedDoorInfo, BSTArrayHeapAllocator>
struct BSNavmeshClosedDoorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshClosedDoorInfoArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 16  /* sizeof(BSNavmeshClosedDoorInfo) */);
}
}   // namespace ns_BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_MoveItems

// @f4 0x1424c00a0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_MoveItems {
struct BSNavmeshVertex;  // BSNavmeshVertex

// BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator>
struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSNavmeshVertexArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 12  /* sizeof(BSNavmeshVertex) */);
}
}   // namespace ns_BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_MoveItems

// @f4 0x1424c00d0  bscore/BSTArray.inl:1478
namespace ns_BSTArray_MoveItems_BSNavmeshObstacleUndoData {
struct NiPointerBSNavmeshObstacleUndoData;  // NiPointer<BSNavmeshObstacleUndoData>

// BSTArray<NiPointer<BSNavmeshObstacleUndoData>, BSTArrayHeapAllocator>
struct NiPointerBSNavmeshObstacleUndoDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSNavmeshObstacleUndoDataArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, 8  /* sizeof(NiPointer<BSNavmeshObstacleUndoData>) */);
}
}   // namespace ns_BSTArray_MoveItems_BSNavmeshObstacleUndoData

// @f4 0x1424c0100  bscore/bstbtree.h:952
void BSTBTreePolicy_MoveToNode_ushort_BSTScrapSet(int64_t apDestNode,uint32_t auiDestIndex,int64_t apSourceNode,uint64_t auiSourceIndex,uint32_t auiCount)

{

  if (auiCount != 0) {

    memcpy_s((void*)(apDestNode + (uint64_t)auiDestIndex * 2), (size_t)((uint64_t)auiCount * 2), (const void*)(apSourceNode + (auiSourceIndex & 0xffffffff) * 2), (size_t)((uint64_t)auiCount * 2));

    memcpy_s((void*)(apDestNode + ((uint64_t)auiDestIndex + 4) * 8), (size_t)((uint64_t)auiCount * 8), (const void*)(apSourceNode + ((auiSourceIndex & 0xffffffff) + 4) * 8), (size_t)((uint64_t)auiCount * 8));

  }

  return;

}

// @f4 0x1424c0190  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_ushort_BSTScrapSet {
struct Node;

extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_ushort_BSTScrapSet(layout::BSTBTreePolicy_unsigned_short* pool)
{
    uint8_t* presult = reinterpret_cast<uint8_t*>(pool->pAvailNodes);
    if (presult != nullptr) {
        pool->pAvailNodes = reinterpret_cast<Node*>(*reinterpret_cast<void**>(presult + 0x18));
    } else {
        presult = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        pool->uiAllocatedSize += 10;
    }
    *reinterpret_cast<void**>(presult + 0x18) = nullptr;
    *reinterpret_cast<uint32_t*>(presult + 0x70) = 0;
    return presult;
}
}   // namespace ns_BSTBTreePolicy_NewNode_ushort_BSTScrapSet

// @f4 0x1424c01e0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ushort_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ushort_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ushort_BSTSetKeyValuePolicy

// @f4 0x1424c01f0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_ushort_uint_BSTScatterTableScrapAllocator {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ushort_uint_BSTScatterTableScrapAllocator()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_ushort_uint_BSTScatterTableScrapAllocator

// @f4 0x1424c0200  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_ushort_BSNavmeshObstacleData()
{
}

// @f4 0x1424c0210  bscore/BSTObjectArena.h:66
void* BSTObjectArena_PageEnd_BSNavmeshObstacleData(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x400);
}

// @f4 0x1424c0220  bscore/BSTObjectArena.h:68
void* BSTObjectArena_PageEndT_BSNavmeshObstacleData(void* apPage)
{
    return (void*)((uintptr_t)apPage + 0x400);
}

// @f4 0x1424c0230  bscore/bsthashmap.h:216
namespace ns_BSTHashMapBase_QContainsKey_ushort_BSTScrapSet {
void BSTBTreePolicy_QContainsKeyImpl_ushort();

void BSTHashMapBase_QContainsKey_ushort(void)
{
    BSTBTreePolicy_QContainsKeyImpl_ushort();
    return;
}
}   // namespace ns_BSTHashMapBase_QContainsKey_ushort_BSTScrapSet

// @f4 0x1424c0240  bscore/bstbtree.h:347
namespace ns_BSTBTreePolicy_QContainsKeyImpl_ushort {
struct BSTObjectArenaScrapAlloc;

// src: PC_PDB_2019 (BSTBTreePolicy<Key, Value, Entry, Allocator, NODE_SIZE, FLAGS>, 32 bytes: a B-tree of entries)
template <class Key, class Value, class Entry, class Allocator, int NODE_SIZE, int FLAGS>
class BSTBTreePolicy
{
public:
    enum
    {
        kMaxEntries = 10,   // entries per node (the image's 128-byte nodes of 2-byte keys)
    };

    // src: PC_PDB_2019 (one node: its sorted entries, the children between them, the entry count)
    struct Node
    {
        Entry Entries[kMaxEntries];             // 0x00
        Node* pChildren[kMaxEntries + 1];
        unsigned int uiCount;
    };

    // Does nothing with the entry found.
    struct NoOpFunctor
    {
        void operator()(const Entry&) const {}
    };

    bool QContainsKeyImpl(const Key& arKey) const;

private:
    template <class F>
    static bool Search(const Node* apNode, const Key& arKey, F& arFunctor);

    char pScrapHeap[0x08];
    unsigned int uiActiveEntry;     // 0x08
    unsigned int uiAllocatedSize;   // 0x0c
    Node* pRoot;                    // 0x10
    Node* pAvailNodes;              // 0x18
};

// src: PC_PDB_2019 (BSTScrapSet<T>: a set of values in a scrap-heap B-tree)
template <class T>
class BSTScrapSet
{
public:
    // src: PC_PDB_2019 (BSTScrapSet<T>::Entry: the value)
    struct Entry
    {
        bool operator<(const T& arKey) const { return kKey < arKey; }
        bool operator==(const T& arKey) const { return kKey == arKey; }

        T kKey;
    };
};

// Looks the key up from a node down; the functor gets the entry found.
template <class Key, class Value, class Entry, class Allocator, int NODE_SIZE, int FLAGS>
template <class F>
bool BSTBTreePolicy<Key, Value, Entry, Allocator, NODE_SIZE, FLAGS>::Search(const Node* apNode, const Key& arKey, F& arFunctor)
{
    bool bFound = false;
    do
    {
        const unsigned int uiCount = apNode->uiCount;
        unsigned int uiLow = 0;
        unsigned int uiHigh = uiCount;
        while (uiLow < uiHigh)
        {
            const unsigned int uiMiddle = (uiLow + uiHigh) >> 1;
            if (arKey <= apNode->Entries[uiMiddle].kKey)
                uiHigh = uiMiddle;
            else
                uiLow = uiMiddle + 1;
        }
        if (uiHigh < uiCount && apNode->Entries[uiHigh] == arKey)
        {
            arFunctor(apNode->Entries[uiHigh]);
            bFound = true;
            break;
        }
        apNode = apNode->pChildren[uiHigh];
    } while (apNode);
    return bFound;
}

// Whether the key is in the tree.
// src: PC_PDB_2019 0x1424c0240
template <class Key, class Value, class Entry, class Allocator, int NODE_SIZE, int FLAGS>
bool BSTBTreePolicy<Key, Value, Entry, Allocator, NODE_SIZE, FLAGS>::QContainsKeyImpl(const Key& arKey) const
{
    if (pRoot)
    {
        NoOpFunctor kFunctor;
        return Search(pRoot, arKey, kFunctor);
    }
    return false;
}

template bool BSTBTreePolicy<unsigned short, unsigned short, BSTScrapSet<unsigned short>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::QContainsKeyImpl(const unsigned short& arKey) const;
}   // namespace ns_BSTBTreePolicy_QContainsKeyImpl_ushort

// @f4 0x1424c0440  bspathfinding/bspathingstream.h:69
// src: reasoned name

void BSNavmeshEdgeExtraInfo_Read(void*, void*);

bool BSPathingStream_Trait_BSNavmeshEdgeExtraInfo_Read(char* arStream, char* arVal)
{
    BSNavmeshEdgeExtraInfo_Read(arVal, arStream);
    return 1;
}

// @f4 0x1424c0460  bspathfinding/bspathingstream.h:69
namespace ns_BSPathingStream_Trait_BSNavmeshTriangle_Read {
// src: reasoned name

void BSNavmeshTriangle_Read(void*, void*);

bool BSPathingStream_Trait_BSNavmeshTriangle_Read(char* arStream, char* arVal)
{
    BSNavmeshTriangle_Read(arVal, arStream);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshTriangle_Read

// @f4 0x1424c0480  bspathfinding/bspathingstream.h:69
namespace ns_BSPathingStream_Trait_BSNavmeshTriangleDoorPortal_Read {
// src: reasoned name

void BSNavmeshTriangleDoorPortal_Read(void*, void*);

bool BSPathingStream_Trait_BSNavmeshTriangleDoorPortal_Read(char* arStream, char* arVal)
{
    BSNavmeshTriangleDoorPortal_Read(arVal, arStream);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshTriangleDoorPortal_Read

// @f4 0x1424c04a0  bspathfinding/bspathingstream.h:69
namespace ns_BSPathingStream_Trait_BSNavmeshVertex_Read {
// src: reasoned name

void BSNavmeshVertex_Read(void*, void*);

bool BSPathingStream_Trait_BSNavmeshVertex_Read(char* arStream, char* arVal)
{
    BSNavmeshVertex_Read(arVal, arStream);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshVertex_Read

// @f4 0x1424c04c0  bspathfinding/bspathingstream.h:69
namespace ns_BSPathingStream_Trait_BSNavmeshWaypoint_Read {
class BSPathingStreamRead {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_20 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoRead(uint64_t) = 0;
};
class DispatchInterface_2d {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoRead(uint64_t) = 0;
};
class DispatchInterface_3a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual bool DoRead(uint64_t) = 0;
};
class DispatchInterface_47 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual bool DoRead(uint64_t) = 0;
};

uint8_t BSPathingStream_Trait_BSNavmeshWaypoint_Read(uint64_t arStream, uint64_t arVal)
{
    reinterpret_cast<BSPathingStreamRead*>(arStream)->Invoke();
    reinterpret_cast<DispatchInterface_20*>(arStream)->DoRead(arVal + 0x4);
    reinterpret_cast<DispatchInterface_2d*>(arStream)->DoRead(arVal + 0x8);
    reinterpret_cast<DispatchInterface_3a*>(arStream)->DoRead(arVal + 0xc);
    reinterpret_cast<DispatchInterface_47*>(arStream)->DoRead(arVal + 0x10);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshWaypoint_Read

// @f4 0x1424c0520  bspathfinding/bspathingstreamhelper.h:239
extern "C" void BSTArray_unsigned_short_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);

struct BSPathingStream_Trait_BSTArray_unsigned_short_BSTArrayHeapAllocator_Read_Struct {
    void** vtable;
};

extern "C" bool BSPathingStream_Trait_BSTArray_unsigned_short_BSTArrayHeapAllocator_Read(BSPathingStream_Trait_BSTArray_unsigned_short_BSTArrayHeapAllocator_Read_Struct* self, void* arRetVal)
{
    uint32_t isize;
    void** vtable = self->vtable;
    typedef void (*FUN_VTABLE_FUNC)(void*, uint32_t*);
    FUN_VTABLE_FUNC func = reinterpret_cast<FUN_VTABLE_FUNC>(vtable[4]);
    func(self, &isize);

    BSTArray_unsigned_short_BSTArrayHeapAllocator_SetSize(arRetVal, isize);

    uint32_t i = 0;
    if (isize > 0) {
        do {
            uint16_t* data = *reinterpret_cast<uint16_t**>(arRetVal);
            void** vt = self->vtable;
            typedef void (*FUN_VTABLE_FUNC2)(void*, uint16_t*);
            FUN_VTABLE_FUNC2 func2 = reinterpret_cast<FUN_VTABLE_FUNC2>(vt[6]);
            func2(self, data + i);
            ++i;
        } while (i < isize);
    }
    return true;
}

// @f4 0x1424c0590  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_Read_BSNavmeshEdgeExtraInfo {
// A 12-byte element of the target array.
struct Item4c0590
{
	uint32_t eType;  // 00
	uint32_t Portal_OtherMeshID;  // 04
	uint32_t unk08;  // 08
};

// The array filled in: data at +0.
struct BSTArray_BSNavmeshEdgeExtraInfo
{
	Item4c0590* pBuffer;  // 00
};

struct BSPathingStreamRead;

// Sizes the array for a_count elements.
void BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_SetSize(BSTArray_BSNavmeshEdgeExtraInfo* a_array, uint32_t a_count);
// Fills one element from the source.
void BSNavmeshEdgeExtraInfo_Read(Item4c0590* a_item, BSPathingStreamRead* a_source);

// A source of elements: its fifth virtual reports how many there are.
struct BSPathingStreamRead
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void GetCount(uint32_t* a_count);

	bool BSPathingStream_Trait_Read_BSNavmeshEdgeExtraInfo(BSTArray_BSNavmeshEdgeExtraInfo* a_array);
};

// Sizes the array for this source's element count and fills every element from the source; always true.
bool BSPathingStreamRead::BSPathingStream_Trait_Read_BSNavmeshEdgeExtraInfo(BSTArray_BSNavmeshEdgeExtraInfo* arRetVal)
{
	uint32_t isize;
	GetCount(&isize);
	BSTArray_BSNavmeshEdgeExtraInfo_BSTArrayHeapAllocator_SetSize(arRetVal, isize);
	for (uint32_t i = 0; i < isize; ++i) {
		BSNavmeshEdgeExtraInfo_Read(&arRetVal->pBuffer[i], this);
	}
	return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSNavmeshEdgeExtraInfo

// @f4 0x1424c0600  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_Read_BSNavmeshTriangle {
// A 24-byte element of the target array.
struct Item4c0600
{
	void* unk00;  // 00
	void* unk08;  // 08
	void* unk10;  // 10
};

// The array filled in: data at +0.
struct BSTArray_BSNavmeshTriangle
{
	Item4c0600* pBuffer;  // 00
};

struct BSPathingStreamRead;

// Sizes the array for a_count elements.
void BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_SetSize(BSTArray_BSNavmeshTriangle* a_array, uint32_t a_count);
// Fills one element from the source.
void BSNavmeshTriangle_Read(Item4c0600* a_item, BSPathingStreamRead* a_source);

// A source of elements: its fifth virtual reports how many there are.
struct BSPathingStreamRead
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void GetCount(uint32_t* a_count);

	bool BSPathingStream_Trait_Read_BSNavmeshTriangle(BSTArray_BSNavmeshTriangle* a_array);
};

// Sizes the array for this source's element count and fills every element from the source; always true.
bool BSPathingStreamRead::BSPathingStream_Trait_Read_BSNavmeshTriangle(BSTArray_BSNavmeshTriangle* arRetVal)
{
	uint32_t isize;
	GetCount(&isize);
	BSTArray_BSNavmeshTriangle_BSTArrayHeapAllocator_SetSize(arRetVal, isize);
	for (uint32_t i = 0; i < isize; ++i) {
		BSNavmeshTriangle_Read(&arRetVal->pBuffer[i], this);
	}
	return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSNavmeshTriangle

// @f4 0x1424c0670  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_Read_BSNavmeshTriangleDoorPortal {
extern "C" void BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);
extern "C" void BSNavmeshTriangleDoorPortal_Read(void* item, void* src);

struct BSPathingStreamRead {
    void** vtable;
};

struct BSTArray_BSNavmeshTriangleDoorPortal {
    void* pBuffer;
    uint32_t iAllocSize;
};

extern "C" bool BSPathingStream_Trait_Read_BSNavmeshTriangleDoorPortal(BSPathingStreamRead* self, BSTArray_BSNavmeshTriangleDoorPortal* arRetVal)
{
    uint32_t isize;
    void (*fn)(BSPathingStreamRead*, uint32_t*) = reinterpret_cast<void (*)(BSPathingStreamRead*, uint32_t*)>(self->vtable[4]);
    fn(self, &isize);
    BSTArray_BSNavmeshTriangleDoorPortal_BSTArrayHeapAllocator_SetSize(arRetVal, isize);
    uint32_t i = 0;
    if (isize > 0) {
        do {
            uint8_t* item = reinterpret_cast<uint8_t*>(arRetVal->pBuffer) + (static_cast<uint64_t>(i) << 4);
            BSNavmeshTriangleDoorPortal_Read(item, self);
            ++i;
        } while (i < isize);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSNavmeshTriangleDoorPortal

// @f4 0x1424c06d0  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_Read_BSNavmeshVertex {
// src: reasoned (a 12-byte element)
struct Element
{
    uint32_t Location[3];
};

// src: reasoned
struct BSTArray_BSNavmeshVertex
{
    Element* pBuffer; // 0x00
};

void BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_SetSize(BSTArray_BSNavmeshVertex* array, uint32_t count); // resizes the array

// src: reasoned (a source with a count query in slot 4)
class BSPathingStreamRead
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void GetCount(uint32_t* count); // slot 4

    bool BSPathingStream_Trait_Read_BSNavmeshVertex(BSTArray_BSNavmeshVertex* out);
};

void BSNavmeshVertex_Read(Element* element, BSPathingStreamRead* source); // fills one element

// Sizes the array to the source's count and fills every element from the source. Always succeeds.
bool BSPathingStreamRead::BSPathingStream_Trait_Read_BSNavmeshVertex(BSTArray_BSNavmeshVertex* arRetVal)
{
    uint32_t isize;
    GetCount(&isize);
    BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_SetSize(arRetVal, isize);
    for (uint32_t i = 0; i < isize; ++i)
    {
        BSNavmeshVertex_Read(&arRetVal->pBuffer[i], this);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSNavmeshVertex

// @f4 0x1424c0740  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_Read_BSNavmeshWaypoint {
extern "C" bool BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_SetSize(void* self, uint32_t size);

struct Vtbl {
    void* fn00;
    void* fn08;
    void* fn10;
    void* fn18;
    void* fn20;
    void* fn28;
    void* fn30;
};

struct BSPathingStreamRead {
    Vtbl* vtbl;
};

struct Waypoint {
    uint32_t u00;
    uint32_t Position_y;
    uint32_t Position_z;
    uint32_t u0c;
    uint32_t uiFlags;
};

struct BSTArray_BSNavmeshWaypoint {
    Waypoint* pBuffer;
};

extern "C" bool BSPathingStream_Trait_Read_BSNavmeshWaypoint(BSPathingStreamRead* self, BSTArray_BSNavmeshWaypoint* arRetVal)
{
    uint32_t isize;
    reinterpret_cast<void(*)(BSPathingStreamRead*, uint32_t*)>(self->vtbl->fn20)(self, &isize);
    BSTArray_BSNavmeshWaypoint_BSTArrayHeapAllocator_SetSize(arRetVal, isize);
    for (uint32_t i = 0; i < isize; ++i) {
        Waypoint* wp = &arRetVal->pBuffer[i];
        reinterpret_cast<void(*)(BSPathingStreamRead*, uint32_t*)>(self->vtbl->fn08)(self, &wp->u00);
        reinterpret_cast<void(*)(BSPathingStreamRead*, uint32_t*)>(self->vtbl->fn08)(self, &wp->Position_y);
        reinterpret_cast<void(*)(BSPathingStreamRead*, uint32_t*)>(self->vtbl->fn08)(self, &wp->Position_z);
        reinterpret_cast<void(*)(BSPathingStreamRead*, uint32_t*)>(self->vtbl->fn30)(self, &wp->u0c);
        reinterpret_cast<void(*)(BSPathingStreamRead*, uint32_t*)>(self->vtbl->fn20)(self, &wp->uiFlags);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSNavmeshWaypoint

// @f4 0x1424c07f0  bspathfinding/bspathingstreamhelper.h:239
namespace ns_BSPathingStream_Trait_Read_BSNavmeshCoverEdge {
struct BSTArray_BSNavmeshCoverEdge { void* pBuffer; };   // the members used here

extern "C" void BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);
extern "C" void BSNavmeshCoverEdge_Read(void* item, void* arg);

struct BSPathingStreamRead {
    void** vtable;
};

extern "C" bool BSPathingStream_Trait_Read_BSNavmeshCoverEdge(BSPathingStreamRead* self, BSTArray_BSNavmeshCoverEdge* arRetVal)
{
    uint32_t isize;
    reinterpret_cast< ::BSPathingStreamRead*>(self)->DoRead(isize);
    BSTArray_BSNavmeshCoverEdge_BSTArrayHeapAllocator_SetSize(arRetVal, isize);
    uint32_t i = 0;
    if (isize > 0) {
        do {
            void** data = reinterpret_cast<void**>(arRetVal->pBuffer);
            BSNavmeshCoverEdge_Read(data + i, self);
            ++i;
        } while (i < isize);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_BSNavmeshCoverEdge

// @f4 0x1424c0860  bspathfinding/bspathingstreamhelper.h:289
namespace ns_BSPathingStream_Trait_Read_ushort {
struct BSTScatterTableEntry_unsigned_short_unsigned_short
{
    uint16_t mKey;
    uint16_t Value;
    uint32_t mPad4;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pNext;
};

struct ScatterTable
{
    uint32_t mPad0;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    uint64_t pTerminator;
    uint64_t mPad18;
    BSTScatterTableEntry_unsigned_short_unsigned_short* pTable;
};

struct HashMap
{
    uint64_t mPad0;
    ScatterTable mTable;
};

struct BSPathingStreamRead
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void ReadUInt32(uint32_t& aOut); // +0x20
    virtual void vf5();
    virtual void ReadUInt16(uint16_t& aOut); // +0x30
};

void BSTScatterTableKernel_NoOpFunctor_ushort_BSTScatterTableHeapAllocator(uint16_t*, uint16_t*);
void BSCRC32_GenerateCRC_2(uint32_t*, uint16_t, uint32_t);
bool BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(ScatterTable*, BSTScatterTableEntry_unsigned_short_unsigned_short*, uint32_t, uint16_t*, uint16_t*, bool*);
void BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator(ScatterTable*);

static inline uint32_t CalcHash(uint16_t aKey)
{
    uint32_t h;
    BSCRC32_GenerateCRC_2(&h, aKey, 0);
    return h;
}

bool BSPathingStream_Trait_Read_ushort(BSPathingStreamRead& aStream, HashMap& arRetVal)
{
    ScatterTable* tbl = &arRetVal.mTable;
    BSTScatterTableEntry_unsigned_short_unsigned_short* cur = tbl->pTable;
    if (cur != 0)
    {
        uint32_t cap = tbl->uiSize;
        if (cap != 0)
        {
            do
            {
                --cap;
                if (cur->pNext != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor_ushort_BSTScatterTableHeapAllocator(&cur->mKey, &cur->Value);
                    cur->pNext = 0;
                }
                ++cur;
            } while (cap != 0);
        }
    }
    else
    {
        tbl->uiSize = 0;
    }
    tbl->uiFree = tbl->uiSize;
    tbl->uiLastFree = tbl->uiSize;

    uint32_t isize;
    aStream.ReadUInt32(isize);
    for (uint32_t i = 0; i < isize; ++i)
    {
        uint16_t key;
        uint16_t val;
        aStream.ReadUInt16(key);
        aStream.ReadUInt16(val);
        uint32_t hash = CalcHash(key);
        bool inserted;
        while (!BSTScatterTableKernel_SetAt_ushort_NoOpPreviousValueFunctor(tbl, tbl->pTable, hash, &key, &val, &inserted))
        {
            BSTScatterTableBase_Rehash_ushort_BSTScatterTableHeapAllocator(tbl);
        }
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Read_ushort

// @f4 0x1424c09a0  bspathfinding/bspathingstream.h:69
// src: reasoned name

void BSNavmeshCoverEdge_Read(void*, void*);

bool BSPathingStream_Trait_BSNavmeshCoverEdge_Read(char* arStream, char* arVal)
{
    BSNavmeshCoverEdge_Read(arVal, arStream);
    return 1;
}

// @f4 0x1424c09c0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ushort_BSTSetKeyValuePolicy {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned int key, unsigned int seed);

struct BSTScatterTableEntry
{
    unsigned short Item;
    unsigned short pad02;
    unsigned int pad04;
    BSTScatterTableEntry* pNext;
};

struct Table_BSTScatterTableBase_Rehash_ushort_BSTSetKeyValuePolicy
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    BSTScatterTableEntry* entries;
};

void BSTScatterTableKernel_SetAt_ushort_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(Table_BSTScatterTableBase_Rehash_ushort_BSTSetKeyValuePolicy* table, BSTScatterTableEntry* entries, unsigned int hash, BSTScatterTableEntry* source);

void BSTScatterTableBase_Rehash_ushort_BSTSetKeyValuePolicy(Table_BSTScatterTableBase_Rehash_ushort_BSTSetKeyValuePolicy* table)
{
    unsigned int uioldsize = table->capacity;
    BSTScatterTableEntry* poldTable = table->entries;
    unsigned int uinewsize = uioldsize ? uioldsize * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    BSTScatterTableEntry* entries = (BSTScatterTableEntry*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)uinewsize * sizeof(BSTScatterTableEntry), 0, false);
    table->capacity = uinewsize;
    table->freeCount = uinewsize;
    table->entries = entries;
    table->freeIndex = uinewsize;

    if (entries)
    {
        for (unsigned int n = uinewsize; n; --n)
        {
            entries->pNext = 0;
            ++entries;
        }
    }

    if (poldTable)
    {
        BSTScatterTableEntry* pentry = poldTable;
        while (uioldsize)
        {
            --uioldsize;
            if (pentry->pNext)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Item, 0);
                BSTScatterTableKernel_SetAt_ushort_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(table, table->entries, hash, pentry);
            }
            ++pentry;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ushort_BSTSetKeyValuePolicy

// @f4 0x1424c0ad0  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_ushort_uint_BSTScatterTableScrapAllocator {
class ScrapHeap;

struct BSTScatterTableEntry_unsigned_short_unsigned_int {
    uint16_t Key;
    uint16_t unknown02;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_short_unsigned_int* pNext;
};

struct BSTScatterTableBase {
    uint32_t unknown00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_short_unsigned_int* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    BSTScatterTableEntry_unsigned_short_unsigned_int* pTable;
};

void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, size_t alignment);
void ScrapHeap_Deallocate(ScrapHeap* heap, void* storage);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint16_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSNavmesh_2(BSTScatterTableBase* table, BSTScatterTableEntry_unsigned_short_unsigned_int* buckets,
                   uint32_t hash, const BSTScatterTableEntry_unsigned_short_unsigned_int* entry);

// src: reasoned name from doubling the bucket capacity and reinserting occupied short-key entries.
void GrowShortKeyScrapScatterTable(BSTScatterTableBase* table)
{
    const uint32_t oldCapacity = table->uiSize;
    BSTScatterTableEntry_unsigned_short_unsigned_int* poldTable = table->pTable;
    const uint32_t uinewsize = oldCapacity != 0 ? 2 * oldCapacity : 8;

    BSTScatterTableEntry_unsigned_short_unsigned_int* buckets = static_cast<BSTScatterTableEntry_unsigned_short_unsigned_int*>(
        ScrapHeap_Allocate(table->pThreadScrapHeap, size_t(uinewsize) * sizeof(BSTScatterTableEntry_unsigned_short_unsigned_int), 16));
    table->uiSize = uinewsize;
    table->uiFree = uinewsize;
    table->pTable = buckets;
    table->uiLastFree = uinewsize;

    if (buckets) {
        for (uint32_t remaining = uinewsize; remaining != 0; --remaining, ++buckets) {
            buckets->pNext = nullptr;
        }
    }

    if (poldTable) {
        BSTScatterTableEntry_unsigned_short_unsigned_int* pentry = poldTable;
        uint32_t uioldsize = oldCapacity;
        while (uioldsize != 0) {
            --uioldsize;
            if (pentry->pNext) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, pentry->Key, 0);
                BSTScatterTableKernel_SetAt_BSNavmesh_2(table, table->pTable, hash, pentry);
            }
            ++pentry;
        }
        ScrapHeap_Deallocate(table->pThreadScrapHeap, poldTable);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_ushort_uint_BSTScatterTableScrapAllocator

// @f4 0x1424c0ba0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_ushort_BSTDefaultScatterTable {
struct Inner
{
    char pad00[0x20];
    void* field20;                  // 0x20
};

struct Owner
{
    void BSTHashMapBase_Remove_ushort_BSTDefaultScatterTable(uint16_t* message);

    char pad00[8];
    Inner inner;          // 0x08
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, int flag);
void BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchFunctor(Inner* inner, void* field, uint32_t value, uint16_t* message, bool* extra);

void Owner::BSTHashMapBase_Remove_ushort_BSTDefaultScatterTable(uint16_t* message)
{
    Inner* target = &inner;
    uint32_t value;
    bool extra;
    BSCRC32_GenerateCRC_2(&value, *message, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchFunctor(target, target->field20, value, message, &extra);
}
}   // namespace ns_BSTHashMapBase_Remove_ushort_BSTDefaultScatterTable

// @f4 0x1424c0bf0  bscore/bsthashmap.h:238
namespace ns_BSTHashMapBase_Remove_BSTArray_ushort {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_2(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_ushort(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BSTArray_ushort(UnkOwner* a_this, const uint32_t* aKey)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_ushort(map, map->entries, hash, aKey, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSTArray_ushort

// @f4 0x1424c0c40  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_ushort_BSTScatterTableDefaultKVStorage {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchFunctor(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_ushort_BSTScatterTableDefaultKVStorage(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchFunctor(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_ushort_BSTScatterTableDefaultKVStorage

// @f4 0x1424c0c60  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_ushort_BSTSetKeyValuePolicy {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_ushort_BSTSetKeyValuePolicy(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_ushort_BSTSetKeyValuePolicy(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_ushort_BSTSetKeyValuePolicy(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_ushort_BSTSetKeyValuePolicy

// @f4 0x1424c0c80  bscore/BSTScatterTable.h:691
namespace ns_BSTScatterTableKernel_Remove_BSTArray_ushort {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_ushort(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BSTArray_ushort(void* self, void* apTable, void* auiHashValue, void* aKey)
{
    uintptr_t functor[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_ushort(self, apTable, auiHashValue, aKey, functor);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSTArray_ushort

// @f4 0x1424c0ca0  bscore/BSTScatterTable.h:1442
namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_Iterator {
struct BSTScatterTableEntry_unsigned_int_unsigned_int {
    uint32_t Key;
    uint32_t Value;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pNext;
};

struct BSTScatterTableBase_Iterator {
    BSTScatterTableEntry_unsigned_int_unsigned_int* pCurr;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pEnd;
};

struct BSTScatterTableBase {
    uint32_t field_00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pTerminator;
    uint64_t field_18;
    BSTScatterTableEntry_unsigned_int_unsigned_int* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static bool IsEmptyEntry(const BSTScatterTableEntry_unsigned_int_unsigned_int* entry, const BSTScatterTableEntry_unsigned_int_unsigned_int* end) {
    return entry < end && entry->pNext == 0;
}

// Removes the current entry from its chain (or moves a later entry into its place), then advances the range
// past empty slots.
BSTScatterTableBase_Iterator* BSTScatterTableBase_RemoveAtImpl_uint_Iterator(BSTScatterTableBase* table, BSTScatterTableBase_Iterator* __restrict result, BSTScatterTableBase_Iterator* __restrict aWhere) {
    BSTScatterTableEntry_unsigned_int_unsigned_int* current = aWhere->pCurr;
    if (current != 0) {
        BSTScatterTableEntry_unsigned_int_unsigned_int* next = current->pNext;
        if (next != 0) {
            BSTScatterTableEntry_unsigned_int_unsigned_int* vacated;
            if (next == table->pTerminator) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, current->Key, 0);
                BSTScatterTableEntry_unsigned_int_unsigned_int* bucket = &table->pTable[(table->uiSize - 1) & hash];
                if (bucket != current) {
                    BSTScatterTableEntry_unsigned_int_unsigned_int* previous = bucket;
                    while (previous->pNext != current) {
                        previous = previous->pNext;
                    }
                    previous->pNext = table->pTerminator;
                }
                vacated = current;
                ++current;
            } else {
                current->Key = next->Key;
                current->Value = next->Value;
                current->pNext = next->pNext;
                if (next < current) {
                    ++current;
                }
                vacated = next;
            }
            vacated->pNext = 0;
            ++table->uiFree;
        }
        while (IsEmptyEntry(current, aWhere->pEnd)) {
            ++current;
        }
    }
    result->pCurr = current;
    result->pEnd = aWhere->pEnd;
    return result;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_uint_Iterator

// @f4 0x1424c0d90  bscore/bstset.h:84
namespace ns_BSTSetBase_RemoveElement_ushort {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    unsigned short m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object3
{
    uint8_t pad0[0x20];
    void* m20; // +0x20
};

void BSCRC32_GenerateCRC_2(void*, int, int);
void BSTScatterTableKernel_ConditionalRemoveAt_ushort_BSTSetKeyValuePolicy(Object3*, void*, int32_t, void*, void*);

void BSTSetBase_RemoveElement_ushort(Object2* apArg1, Object* apArg2)
{
    int tmp;
    char tmp2;
    Object3* sub = (Object3*)&apArg1->m8;
    BSCRC32_GenerateCRC_2(&tmp, apArg2->m0, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_ushort_BSTSetKeyValuePolicy(sub, sub->m20, tmp, apArg2, &tmp2);
}
}   // namespace ns_BSTSetBase_RemoveElement_ushort

// @f4 0x1424c0de0  bscore/BSTArray.inl:1146
struct SharedObject
{
    virtual ~SharedObject();
    volatile long uiRefCount;
};

struct ResourceEntry
{
    SharedObject* spDoor;
    uint64_t key;

    void Release()
    {
        SharedObject* current = spDoor;
        if (current && !_InterlockedDecrement(&current->uiRefCount))
        {
            delete current;
        }
    }
};

struct ResourceArray
{
    ResourceEntry* pBuffer;
    uint64_t allocationState;
    uint32_t iSize;
};

void BSTArrayBase_MoveItems(uint32_t* size, ResourceEntry* entries,
    uint32_t index, uint32_t end, uint32_t moveCount, uint32_t elementSize);

void BSTArray_BSNavmeshClosedDoorInfo_BSTArrayHeapAllocator_RemoveFast(ResourceArray* array, uint32_t index, uint32_t count)
{
    const uint32_t trailing = array->iSize - index - count;
    const uint32_t iitemsToMove = trailing < count ? trailing : count;
    ResourceEntry* entry = array->pBuffer + index;
    if (count)
    {
        size_t remaining = count;
        do
        {
            entry->Release();
            ++entry;
        }
        while (--remaining);
    }

    BSTArrayBase_MoveItems(&array->iSize, array->pBuffer, index,
        array->iSize - iitemsToMove, iitemsToMove, sizeof(ResourceEntry));
    array->iSize -= count;
}

// @f4 0x1424c0ea0  bscore/BSTArray.inl:1146
void BSTArray_BSNavmeshVertex_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 12);
    array->elements.size -= count;
}

// @f4 0x1424c0f00  bscore/BSTArray.inl:1146
namespace ns_BSTArray_RemoveFast_BSNavmeshObstacleUndoData {

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void BSTArray_RemoveFast_BSNavmeshObstacleUndoData(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray::BSTArray_RemoveFast_BSNavmeshObstacleUndoData(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t tail = size - aiIndex - aiHowMany;
	uint32_t iitemsToMove = tail < aiHowMany ? tail : aiHowMany;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + aiIndex;
	for (uint32_t i = 0; i < aiHowMany; ++i)
		items[i].Release();
	MoveItems(data, aiIndex, size - iitemsToMove, iitemsToMove, sizeof(NiPointer<NiRefObject>));
	size -= aiHowMany;
}
}   // namespace ns_BSTArray_RemoveFast_BSNavmeshObstacleUndoData

// @f4 0x1424c0fa0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSNavmeshObstacleData {
struct QueueBlock
{
    void* entries[128];
    QueueBlock* next;
};

struct QueueBlockPool;

struct BSTObjectArena
{
    QueueBlockPool* pScrapHeap;
    QueueBlock* pHead;
    QueueBlock** ppTail;
    QueueBlock* pCurr;
    QueueBlock* pAvail;
    QueueBlock* pCurrAddPos;
    QueueBlock* pCurrHeadPos;
};

void BSTObjectArenaScrapAlloc_Deallocate(BSTObjectArena* queue, QueueBlock* block);

void BSTObjectArena_RemoveHeadPage_BSNavmeshObstacleData(BSTObjectArena* queue, bool abFreeMemory)
{
    QueueBlock*& head = queue->pHead;
    QueueBlock* block = head;
    QueueBlock* next = block->next;

    if (block == queue->pCurr)
    {
        queue->ppTail = &head;
        queue->pCurrAddPos = 0;
        queue->pCurrHeadPos = 0;
        queue->pCurr = 0;
    }
    else
    {
        queue->pCurrHeadPos = next;
    }

    if (abFreeMemory)
    {
        BSTObjectArenaScrapAlloc_Deallocate(queue, block);
        head = next;
    }
    else
    {
        block->next = queue->pAvail;
        QueueBlock* removed = next;
        std::swap(head, removed);
        queue->pAvail = removed;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSNavmeshObstacleData

// @f4 0x1424c1020  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_ushort_BSTScatterTableDefaultKVStorage {
// The scatter table and its entries.  src: reasoned (the table is only used through
// these two calls here, so the shared headers do not define it yet).
struct ScatterTableEntry {
    uint16_t id;
};


struct ScatterTableKey {
    unsigned int hash;
};

void BSCRC32_GenerateCRC_2(ScatterTableKey* out, uint16_t id, unsigned int flags);
bool BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchFunctor(ScatterTable* table, void* entries, unsigned int hash, ScatterTableEntry* entry, void* removed);

// Removes one entry from a scatter table; the key is built from the entry's id.
bool BSTScatterTableBase_RemoveImpl_ushort_BSTScatterTableDefaultKVStorage(ScatterTable* table, ScatterTableEntry* entry)
{
    ScatterTableKey key;
    uint8_t removed;

    BSCRC32_GenerateCRC_2(&key, entry->id, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_ushort_AlwaysMatchFunctor(table, table->entries, key.hash, entry, &removed);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_ushort_BSTScatterTableDefaultKVStorage

// @f4 0x1424c1070  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_ushort_BSTSetKeyValuePolicy {
// The scatter table and its entries.  src: reasoned (the table is only used through
// these two calls here, so the shared headers do not define it yet).
struct ScatterTableEntry {
    uint16_t id;
};


struct ScatterTableKey {
    unsigned int hash;
};

void BSCRC32_GenerateCRC_2(ScatterTableKey* out, uint16_t id, unsigned int flags);
bool BSTScatterTableKernel_ConditionalRemoveAt_ushort_BSTSetKeyValuePolicy(ScatterTable* table, void* entries, unsigned int hash, ScatterTableEntry* entry, void* removed);

// Removes one entry from a scatter table; the key is built from the entry's id.
bool BSTScatterTableBase_RemoveImpl_ushort_BSTSetKeyValuePolicy(ScatterTable* table, ScatterTableEntry* entry)
{
    ScatterTableKey key;
    uint8_t removed;

    BSCRC32_GenerateCRC_2(&key, entry->id, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_ushort_BSTSetKeyValuePolicy(table, table->entries, key.hash, entry, &removed);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_ushort_BSTSetKeyValuePolicy

// @f4 0x1424c10c0  bscore/BSTScatterTable.h:1159
namespace ns_BSTScatterTableBase_RemoveImpl_BSTArray_ushort {
struct BSTScatterTableBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t pTerminator;
    uint64_t unk18;
    void* pTable;
};

void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_ushort(BSTScatterTableBase* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BSTArray_ushort(BSTScatterTableBase* map, const uint32_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *aKey, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSTArray_ushort(map, map->pTable, hash, aKey, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSTArray_ushort

// @f4 0x1424c1110  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSNavmeshObstacleData {
struct BSTObjectArena {
    char pad[0x10];
    SlotBlock** ppTail;
    SlotBlock* pCurr;
    SlotBlock* pAvail;
    void** pCurrAddPos;
    SlotBlock* pCurrHeadPos;
    unsigned int Size;
};

void* BSTObjectArenaScrapAlloc_Allocate(BSTObjectArena* queue, unsigned long long size);

void** BSTObjectArena_Reserve_BSNavmeshObstacleData(BSTObjectArena* queue)
{
    if (queue->pCurr == 0 || queue->pCurrAddPos == queue->pCurr->slots + 128) {
        SlotBlock* block = queue->pAvail;
        if (block != 0) {
            queue->pAvail = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->ppTail = block;
            queue->ppTail = &block->next;
        }
        queue->pCurr = block;
        queue->pCurrAddPos = block->slots;
        if (queue->pCurrHeadPos == 0) {
            queue->pCurrHeadPos = block;
        }
    }
    void** slot = queue->pCurrAddPos;
    ++queue->Size;
    queue->pCurrAddPos = slot + 1;
    return slot;
}
}   // namespace ns_BSTObjectArena_Reserve_BSNavmeshObstacleData

// @f4 0x1424c1230  bscore/BSTArray.inl:451
namespace ns_BSTArray_int_BSScrapArrayAllocator_SetAllocSize {

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_int_BSScrapArrayAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_int_BSScrapArrayAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 4);
}
}   // namespace ns_BSTArray_int_BSScrapArrayAllocator_SetAllocSize

// @f4 0x1424c1290  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_ushort_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
struct BSTScatterTableEntry
{
    uint16_t Item;
    BSTScatterTableEntry* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry* pTerminator;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline BSTScatterTableEntry* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry* entries)
{
    BSTScatterTableEntry* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_ushort_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, BSTScatterTableEntry* entries, uint32_t auiHashValue, const BSTScatterTableEntry* apEntry)
{
    if (entries) {
    BSTScatterTableEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, phead->Item, 0);
    BSTScatterTableEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_ushort_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1424c1430  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSNavmesh_2 {
struct BSTScatterTableEntry_unsigned_short_unsigned_int
{
    uint16_t Key;
    BSTScatterTableEntry_unsigned_short_unsigned_int* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_unsigned_short_unsigned_int* pTerminator;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline BSTScatterTableEntry_unsigned_short_unsigned_int* GetFreeEntry(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_short_unsigned_int* entries)
{
    BSTScatterTableEntry_unsigned_short_unsigned_int* result = 0;
    if (table->uiFree) {
        do {
            table->uiLastFree = (table->uiLastFree - 1) & (table->uiSize - 1);
            BSTScatterTableEntry_unsigned_short_unsigned_int* entry = &entries[table->uiLastFree];
            if (!entry->pNext) {
                result = entry;
            }
        } while (!result);
        --table->uiFree;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSNavmesh_2(BSTScatterTableKernel* table, BSTScatterTableEntry_unsigned_short_unsigned_int* entries, uint32_t auiHashValue, const BSTScatterTableEntry_unsigned_short_unsigned_int* apEntry)
{
    if (entries) {
    BSTScatterTableEntry_unsigned_short_unsigned_int* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
    if (!phead->pNext) {
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
        --table->uiFree;
        return true;
    }
    BSTScatterTableEntry_unsigned_short_unsigned_int* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_2(&residentHash, phead->Key, 0);
    BSTScatterTableEntry_unsigned_short_unsigned_int* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
    if (phead == pcoll) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->pNext = phead->pNext;
        phead->pNext = freeEntry;
    } else {
        while (pcoll->pNext != phead) {
            pcoll = pcoll->pNext;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), phead, sizeof(*phead));
        pcoll->pNext = freeEntry;
        memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
        phead->pNext = table->pTerminator;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSNavmesh_2

// @f4 0x1424c15d0  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_ushort_BSTScrapSet {
struct BSTBTreePolicy;
struct Object2;
struct Object3;
struct BSTBTreePolicy_Node;

struct BSTBTreePolicy
{
    uint8_t pad0[0x8];
    int uiActiveEntry;
    int uiAllocatedSize;
    void* pRoot;
    Object2* pAvailNodes;
};

struct Object2
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
    uint8_t pad20[0x50];
    int uiUsedEntries;
};

struct BSTBTreePolicy_Node
{
    unsigned short m0;
    uint8_t pad2[0x16];
    void* m18;
    void* m20;
    uint8_t pad28[0x48];
    int uiUsedEntries;
};

struct BSTBTreePolicy_EntryAccum
{
    unsigned short Entry;
    uint8_t pad2[0x6];
    void* pNode;
};

struct BSTBTreePolicy_PreviousValueInvokedDetect
{
    void* rHandler;
    int uiUniqueKey;
};

void* BSTObjectArenaScrapAlloc_Allocate(void*, int);
unsigned char BSTBTreePolicy_InsertEntry_ushort_PreviousValueInvokedDetect(void*, void*, void*, void*, void*, void*, void*, unsigned char);

int BSTBTreePolicy_SetAtImpl_ushort_BSTScrapSet(BSTBTreePolicy* apArg1, void* arKey, void* arValue)
{
    char tmp;
    BSTBTreePolicy_PreviousValueInvokedDetect tmp2;
    BSTBTreePolicy_EntryAccum tmp3;
    int tmp4;
    if (apArg1->pRoot == 0)
    {
        Object3* value4;
        if (apArg1->pAvailNodes != 0)
        {
            void* value = apArg1->pAvailNodes;
            apArg1->pAvailNodes = (Object2*)apArg1->pAvailNodes->m18;
            value4 = (Object3*)value;
        }
        else
        {
            void* result = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x80);
            apArg1->uiAllocatedSize += 0xa;
            value4 = (Object3*)result;
        }
        value4->uiUsedEntries = 0;
        apArg1->pRoot = value4;
        value4->m18 = 0;
    }
    void* value5 = apArg1->pRoot;
    tmp2.rHandler = &tmp;
    tmp3.pNode = 0;
    tmp4 = 0;
    tmp2.uiUniqueKey = 1;
    unsigned char result2 = BSTBTreePolicy_InsertEntry_ushort_PreviousValueInvokedDetect(apArg1, value5, &tmp4, &tmp3, arKey, arValue, &tmp2, 0);
    if (tmp4 != 0)
    {
        BSTBTreePolicy_Node* value9;
        if (apArg1->pAvailNodes != 0)
        {
            void* value7 = apArg1->pAvailNodes;
            apArg1->pAvailNodes = (Object2*)apArg1->pAvailNodes->m18;
            value9 = (BSTBTreePolicy_Node*)value7;
        }
        else
        {
            void* result3 = BSTObjectArenaScrapAlloc_Allocate(apArg1, 0x80);
            apArg1->uiAllocatedSize += 0xa;
            value9 = (BSTBTreePolicy_Node*)result3;
        }
        value9->uiUsedEntries = 1;
        value9->m18 = value5;
        value9->m0 = tmp3.Entry;
        value9->m20 = tmp3.pNode;
        apArg1->pRoot = value9;
    }
    apArg1->uiActiveEntry += tmp2.uiUniqueKey;
    return result2;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_ushort_BSTScrapSet

// @f4 0x1424c16f0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_ushort_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_2(unsigned int* a_hash, unsigned short a_key, unsigned int a_seed);

struct BSTScatterTableBase
{
    void* m_flags;    // 0x00
    void* m_next;    // 0x08
    void* pTerminator;    // 0x10
    void* unk18;    // 0x18
    void* pTable;  // 0x20

    bool BSTScatterTableKernel_SetAt_ushort_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(void* a_entries, unsigned int a_hash, const unsigned short* a_key, void* a_value, bool* a_existed);
    void BSTScatterTableBase_Rehash_ushort_BSTSetKeyValuePolicy();

    static unsigned int HashKey(unsigned short a_key)
    {
        unsigned int crc;
        BSCRC32_GenerateCRC_2(&crc, a_key, 0);
        return crc;
    }

    void BSTScatterTableBase_SetAtImpl_ushort_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(const unsigned short* a_key, void* a_value);
};

void BSTScatterTableBase::BSTScatterTableBase_SetAtImpl_ushort_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator(const unsigned short* aKey, void* aValue)
{
    const unsigned int hash = HashKey(*aKey);
    bool functor;
    while (!BSTScatterTableKernel_SetAt_ushort_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(pTable, hash, aKey, aValue, &functor)) {
        BSTScatterTableBase_Rehash_ushort_BSTSetKeyValuePolicy();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_ushort_BSTSetKeyValuePolicy_BSTScatterTableHeapAllocator

// @f4 0x1424c1780  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_ushort {
struct Entry;
struct Value;

struct IndexTable
{
    uint32_t state;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* sentinel;
    void* allocator;
    Entry* entries;

    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_ushort(const uint16_t& key, const Value& value);
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSNavmesh(IndexTable* table, Entry* entries, uint32_t hash, const uint16_t& key, const Value& value, bool* inserted);
void BSTScatterTableBase_Rehash_ushort_uint_BSTScatterTableScrapAllocator(IndexTable* table);

void IndexTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_ushort(const uint16_t& key, const Value& aValue)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC_2(&hashOutput, key, 0);
    const uint32_t hash = hashOutput;

    bool functor;
    while (!BSTScatterTableKernel_SetAt_BSNavmesh(this, entries, hash, key, aValue, &functor))
        BSTScatterTableBase_Rehash_ushort_uint_BSTScatterTableScrapAllocator(this);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_ushort

// @f4 0x1424c18b0  bscore/BSTArray.inl:380
namespace ns_BSTArray_int_BSScrapArrayAllocator_SetSize {
class ScrapHeap;

// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Allocate(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool BSScrapArrayAllocator_Reallocate(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<int, BSScrapArrayAllocator>
struct IntArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool IntArrayScrap::SetSize(uint32_t aiNewSize)
{
    bool bres = true;
    if (aiNewSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (aiNewSize == size) {
        bres = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) {
            bres = BSScrapArrayAllocator_Allocate(this, aiNewSize, 4  /* sizeof(int) */);
        } else {
            bres = BSScrapArrayAllocator_Reallocate(this, aiNewSize, size, 0, 0, 4  /* sizeof(int) */);
        }
    }
    if (bres) {
        size = aiNewSize;
    }
    return bres;
}
}   // namespace ns_BSTArray_int_BSScrapArrayAllocator_SetSize

// @f4 0x1424c1970  bspathfinding/BSNavmeshGrid.h:184
namespace ns_BSNavmeshGrid_SetTriangleData {
// The engine's dynamic array (only what this unit uses).
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Appends a copy of the item; nothing happens when the array cannot grow.
    void Add(const T& aItem) {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1) {
            new (&static_cast<T*>(this->data)[uiIndex]) T(aItem);
        }
    }
};

// The cell grid of a navmesh: each cell lists the triangles that touch it.
class BSNavmeshGrid {
public:
    void SetTriangleData(uint16_t aTriangle, uint32_t auiColumn, uint32_t auiRow);

    uint32_t iGridSize;
    float fColumnSectionLen;
    float fRowSectionLen;
    NiPoint3 GridBoundsMin;
    NiPoint3 GridBoundsMax;
    BSTArray<uint16_t>* GridData;
};

// Adds a triangle to the list of the cell at the given column and row.
// src: PC_PDB_2019 0x1424c1970
void BSNavmeshGrid::SetTriangleData(uint16_t aiTriangle, uint32_t aiColumn, uint32_t aiRow) {
    GridData[iGridSize * aiRow + aiColumn].Add(aiTriangle);
}
}   // namespace ns_BSNavmeshGrid_SetTriangleData

// @f4 0x1424c1a50  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_ushort_BSTScrapSet {
struct ShiftArrays
{
    uint16_t unk00[16];
    uint64_t unk20[1];
};

void BSTBTreePolicy_ShiftRight_ushort_BSTScrapSet(ShiftArrays* apNode, uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t shift = auiEnd - auiStart;
    if (shift == 0)
        return;

    memmove_s(apNode->unk00 + auiStart + 1, shift * sizeof(uint16_t),
              apNode->unk00 + auiStart, shift * sizeof(uint16_t));
    memmove_s(apNode->unk20 + auiStart + 1, shift * sizeof(uint64_t),
              apNode->unk20 + auiStart, shift * sizeof(uint64_t));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_ushort_BSTScrapSet

// @f4 0x1424c1ac0  bspathfinding/bspathingstream.h:64
namespace ns_BSPathingStream_Trait_BSNavmeshEdgeExtraInfo_Write {
// src: reasoned name

void BSNavmeshEdgeExtraInfo_Write(void*, void*);

bool BSPathingStream_Trait_BSNavmeshEdgeExtraInfo_Write(char* arStream, char* arVal)
{
    BSNavmeshEdgeExtraInfo_Write(arVal, arStream);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshEdgeExtraInfo_Write

// @f4 0x1424c1ae0  bspathfinding/bspathingstream.h:64
namespace ns_BSPathingStream_Trait_BSNavmeshTriangle_Write {
// src: reasoned name

void BSNavmeshTriangle_Write(void*, void*);

bool BSPathingStream_Trait_BSNavmeshTriangle_Write(char* arStream, char* arVal)
{
    BSNavmeshTriangle_Write(arVal, arStream);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshTriangle_Write

// @f4 0x1424c1b00  bspathfinding/bspathingstream.h:64
namespace ns_BSPathingStream_Trait_BSNavmeshTriangleDoorPortal_Write {
// src: reasoned name

void BSNavmeshTriangleDoorPortal_Write(void*, void*);

bool BSPathingStream_Trait_BSNavmeshTriangleDoorPortal_Write(char* arStream, char* arVal)
{
    BSNavmeshTriangleDoorPortal_Write(arVal, arStream);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshTriangleDoorPortal_Write

// @f4 0x1424c1b20  bspathfinding/bspathingstream.h:64
// src: reasoned name

void BSNavmeshVertex_Write(void*, void*);

bool BSPathingStream_Trait_BSNavmeshVertex_Write(char* arStream, char* arVal)
{
    BSNavmeshVertex_Write(arVal, arStream);
    return 1;
}

// @f4 0x1424c1b40  bspathfinding/bspathingstream.h:64
class DispatchInterface_17 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface_25 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface_33 {
public:
    virtual void ReservedSlot0() = 0;
    virtual bool DoWrite(float) = 0;
};
class DispatchInterface_40 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface_4c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual bool DoWrite(uint32_t) = 0;
};

uint8_t BSPathingStream_Trait_BSNavmeshWaypoint_Write(uint64_t arStream, BSNavmeshWaypoint* arVal)
{
    const float value2 = arVal->Position.x;
    reinterpret_cast<DispatchInterface_17*>(arStream)->DoWrite(value2);
    const float value5 = arVal->Position.y;
    reinterpret_cast<DispatchInterface_25*>(arStream)->DoWrite(value5);
    const float value8 = arVal->Position.z;
    reinterpret_cast<DispatchInterface_33*>(arStream)->DoWrite(value8);
    const uint16_t value11 = arVal->usTriangleIndex;
    reinterpret_cast<DispatchInterface_40*>(arStream)->Invoke(static_cast<uint32_t>(value11));
    const uint32_t value14 = arVal->uiFlags;
    reinterpret_cast<DispatchInterface_4c*>(arStream)->DoWrite(value14);
    return 1;
}

// @f4 0x1424c1ba0  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSNavmeshEdgeExtraInfo {
extern "C" void BSNavmeshEdgeExtraInfo_Write(void* elem, void* dst);

uint8_t BSPathingStream_Trait_Write_BSNavmeshEdgeExtraInfo(void* arStream, layout::BSTArray_BSNavmeshEdgeExtraInfo* arVal)
{
    uint32_t count = arVal->iSize;
    reinterpret_cast<BSPathingStreamWrite*>(arStream)->DoWrite(count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSNavmeshEdgeExtraInfo_Write(reinterpret_cast<uint8_t*>(arVal->pBuffer) + off, arStream);
            off += 12;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSNavmeshEdgeExtraInfo

// @f4 0x1424c1c00  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSNavmeshTriangle {
extern "C" void BSNavmeshTriangle_Write(void* elem, void* dst);

uint8_t BSPathingStream_Trait_Write_BSNavmeshTriangle(void* arStream, layout::BSTArray_BSNavmeshTriangle* arVal)
{
    uint32_t count = arVal->iSize;
    reinterpret_cast<BSPathingStreamWrite*>(arStream)->DoWrite(count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSNavmeshTriangle_Write(reinterpret_cast<uint8_t*>(arVal->pBuffer) + off, arStream);
            off += 24;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSNavmeshTriangle

// @f4 0x1424c1c60  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSNavmeshTriangleDoorPortal {
// A container that can reserve space for a set of incoming items and then
// adopts each of them through a per-item helper.
struct BSPathingStreamWrite {
    virtual void first() = 0;
    virtual void second() = 0;
    virtual void third() = 0;
    virtual void fourth() = 0;
    virtual bool DoWrite(uint32_t count) = 0;
};

struct AdoptableItem {
    uint8_t bytes[16];
};

struct BSTArray_BSNavmeshTriangleDoorPortal {
    AdoptableItem* pBuffer;
    uint8_t pad[8];
    uint32_t iSize;
};

void BSNavmeshTriangleDoorPortal_Write(AdoptableItem* item, BSPathingStreamWrite* container);

bool BSPathingStream_Trait_Write_BSNavmeshTriangleDoorPortal(BSPathingStreamWrite* arStream, BSTArray_BSNavmeshTriangleDoorPortal* arVal) {
    uint32_t isize = arVal->iSize;
    arStream->DoWrite(isize);
    for (uint32_t i = 0; i < isize; ++i) {
        BSNavmeshTriangleDoorPortal_Write(&arVal->pBuffer[i], arStream);
    }
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSNavmeshTriangleDoorPortal

// @f4 0x1424c1cc0  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSNavmeshVertex {
struct BSTArray_BSNavmeshVertex { void* pBuffer; char pad08[0x8]; unsigned int iSize; };   // the members used here

extern "C" void BSNavmeshVertex_Write(void* elem, void* dst);

uint8_t BSPathingStream_Trait_Write_BSNavmeshVertex(void* arStream, BSTArray_BSNavmeshVertex* arVal)
{
    uint32_t count = arVal->iSize;
    reinterpret_cast<BSPathingStreamWrite*>(arStream)->DoWrite(count);
    if (count) {
        uint64_t off = 0;
        uint64_t n = count;
        do {
            BSNavmeshVertex_Write(reinterpret_cast<uint8_t*>(arVal->pBuffer) + off, arStream);
            off += 12;
            --n;
        } while (n);
    }
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSNavmeshVertex

// @f4 0x1424c1d20  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSNavmeshWaypoint {
struct BSNavmeshWaypoint
{
    float x;
    float y;
    float z;
    uint16_t usTriangleIndex;
    uint16_t unk0e;
    uint32_t uiFlags;
};

struct BSTArray_BSNavmeshWaypoint
{
    BSNavmeshWaypoint* pBuffer;
    uint64_t Verts_Ptr;
    uint32_t iSize;
};

struct BSPathingStreamWrite
{
    virtual void unk00() = 0;
    virtual void unk08(float value) = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(uint32_t value) = 0;
    virtual void unk28() = 0;
    virtual void unk30(uint32_t value) = 0;
};

bool BSPathingStream_Trait_Write_BSNavmeshWaypoint(BSPathingStreamWrite* arStream, BSTArray_BSNavmeshWaypoint* arVal)
{
    uint32_t isize = arVal->iSize;
    arStream->unk20(isize);

    for (uint32_t i = 0; i < isize; i++)
    {
        BSNavmeshWaypoint* vertex = &arVal->pBuffer[i];
        arStream->unk08(vertex->x);
        arStream->unk08(vertex->y);
        arStream->unk08(vertex->z);
        arStream->unk30(vertex->usTriangleIndex);
        arStream->unk20(vertex->uiFlags);
    }

    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSNavmeshWaypoint

// @f4 0x1424c1dd0  bspathfinding/bspathingstreamhelper.h:226
namespace ns_BSPathingStream_Trait_Write_BSNavmeshCoverEdge {
struct BSPathingStreamWrite
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual bool DoWrite(uint32_t count) = 0;
};

struct BSTArray_BSNavmeshCoverEdge
{
    void** pBuffer;
    uint8_t unknown008[0x8];
    uint32_t iSize;
};

void BSNavmeshCoverEdge_Write(void** entry, BSPathingStreamWrite* object);

bool BSPathingStream_Trait_Write_BSNavmeshCoverEdge(BSPathingStreamWrite* arStream, BSTArray_BSNavmeshCoverEdge* arVal)
{
    uint32_t isize = arVal->iSize;
    arStream->DoWrite(isize);
    for (uint32_t i = 0; i < isize; ++i)
        BSNavmeshCoverEdge_Write(&arVal->pBuffer[i], arStream);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_BSNavmeshCoverEdge

// @f4 0x1424c1e30  bspathfinding/bspathingstreamhelper.h:272
namespace ns_BSPathingStream_Trait_Write_BSTHashMap_ushort {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

// src: reasoned names (slot 4 writes 32 bits, slot 6 writes 16 bits)
class BSPathingStreamWrite
{
public:
    virtual ~BSPathingStreamWrite();
    virtual void FUN_vslot01();
    virtual void FUN_vslot02();
    virtual void FUN_vslot03();
    virtual void WriteUInt32(unsigned int auiValue);
    virtual void FUN_vslot05();
    virtual void WriteUInt16(unsigned short ausValue);
};

namespace BSPathingStream
{
    template <class T>
    struct Trait
    {
        static bool Write(BSPathingStreamWrite& arStream, const T& arVal);
    };

    typedef BSTHashMap<unsigned short, unsigned short, BSTDefaultScatterTable> ShortMap;

    // src: PC_PDB_2019 0x1424c1e30
    template <>
    bool Trait<ShortMap>::Write(BSPathingStreamWrite& arStream, const ShortMap& arVal)
    {
        arStream.WriteUInt32(arVal.QSize());
        for (ShortMap::const_iterator it = arVal.begin(); it != arVal.end(); ++it)
        {
            unsigned short usKey = 0;
            unsigned short usValue = 0;
            if (it.operator->())
            {
                usKey = it->kKey;
                usValue = it->kValue;
            }
            arStream.WriteUInt16(usKey);
            arStream.WriteUInt16(usValue);
        }
        return true;
    }
}
}   // namespace ns_BSPathingStream_Trait_Write_BSTHashMap_ushort

// @f4 0x1424c1f10  bspathfinding/bspathingstream.h:64
namespace ns_BSPathingStream_Trait_BSNavmeshCoverEdge_Write {
// src: reasoned name

void BSNavmeshCoverEdge_Write(void*, void*);

bool BSPathingStream_Trait_BSNavmeshCoverEdge_Write(char* arStream, char* arVal)
{
    BSNavmeshCoverEdge_Write(arVal, arStream);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSNavmeshCoverEdge_Write

// @f4 0x142b38f70  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSNavmesh {
extern float fHk2BSScaleSC_BSNavmesh;
extern float fBS2HkScaleSC_BSNavmesh;

void init_bhkConvert_fBS2HkScaleSC_BSNavmesh()
{
	fBS2HkScaleSC_BSNavmesh = 1.0f / fHk2BSScaleSC_BSNavmesh;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSNavmesh

// @f4 0x142b38f90  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSNavmesh {
extern float fBS2HkScaleSC_BSNavmesh;
extern float vBS2HkScaleSC_BSNavmesh;
extern float vBS2HkScaleSC_m128_f32_1_BSNavmesh;
extern float vBS2HkScaleSC_m128_f32_2_BSNavmesh;

void init_bhkConvert_vBS2HkScaleSC_BSNavmesh()
{
	vBS2HkScaleSC_BSNavmesh = fBS2HkScaleSC_BSNavmesh;
	vBS2HkScaleSC_m128_f32_1_BSNavmesh = fBS2HkScaleSC_BSNavmesh;
	vBS2HkScaleSC_m128_f32_2_BSNavmesh = fBS2HkScaleSC_BSNavmesh;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSNavmesh

// @f4 0x142b38fc0  bshavok/bhkconvert.h:55
extern float fHk2BSScaleSC_BSNavmesh;
extern float vHk2BSScaleSC_BSNavmesh;
extern float vHk2BSScaleSC_m128_f32_1_BSNavmesh;
extern float vHk2BSScaleSC_m128_f32_2_BSNavmesh;

void init_bhkConvert_vHk2BSScaleSC_BSNavmesh()
{
	vHk2BSScaleSC_BSNavmesh = fHk2BSScaleSC_BSNavmesh;
	vHk2BSScaleSC_m128_f32_1_BSNavmesh = fHk2BSScaleSC_BSNavmesh;
	vHk2BSScaleSC_m128_f32_2_BSNavmesh = fHk2BSScaleSC_BSNavmesh;
}
