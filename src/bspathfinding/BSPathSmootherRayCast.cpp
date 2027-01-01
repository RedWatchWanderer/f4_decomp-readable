// Functions of bspathfinding/BSPathSmootherRayCast in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <atomic>
#include <stdint.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "BSTSmartPointer_BSPathingCell_BSTSmartPointerIntrusiveRefCount.h"
#include <xmmintrin.h>
#include "shared/HashMap.h"
#include "shared/MapEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/Extra.h"
#include "shared/Scratch.h"
#include "MemoryManager.h"
#include "shared/ScatterTableEntry.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "types/BSNavmeshTriangle.h"
#include "types/EdgeFilterFunctor.h"
#include "types/BSNavmeshVertex.h"
#include "types/BSFastNavmeshEdgeLocation.h"
#include "types/BSNavmesh.h"

// @f4 0x14252a0e0  bspathfinding/BSPathSmootherRayCast.cpp:21
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IPathSmootherRayCast_vftable[];
}

void IPathSmootherRayCast_dtor(void* self)
{
    *(void**)self = IPathSmootherRayCast_vftable;
}

// @f4 0x14252a100  bspathfinding/BSPathSmootherRayCast.cpp:335
namespace ns_PathSmootherRayCastUsePreferredTris_ctor {
struct BSPathingLockData
{
    uint8_t unknown000[8];
    long uiRefCount;
};

struct BSPathSmootherRayCastParams
{
    uint32_t fPreferredCostMultiplier;
    uint8_t unknown004[4];
    BSPathingLockData* spActorLockData_pPtr;
    uint8_t ucTraversalFlags;
    uint8_t IgnoreLocks;
};

struct PathSmootherRayCastUsePreferredTris
{
    virtual void unknown000();
    uint32_t Params_fPreferredCostMultiplier;
    uint8_t unknown00c[4];
    BSPathingLockData* Params_spActorLockData_pPtr;
    uint8_t Params_ucTraversalFlags;
    uint8_t Params_IgnoreLocks;

    PathSmootherRayCastUsePreferredTris(const BSPathSmootherRayCastParams* source)
    {
        Params_fPreferredCostMultiplier = source->fPreferredCostMultiplier;
        Params_spActorLockData_pPtr = source->spActorLockData_pPtr;
        if (source->spActorLockData_pPtr != nullptr)
            _InterlockedIncrement(&source->spActorLockData_pPtr->uiRefCount);
        Params_ucTraversalFlags = source->ucTraversalFlags;
        Params_IgnoreLocks = source->IgnoreLocks;
    }
};

PathSmootherRayCastUsePreferredTris* PathSmootherRayCastUsePreferredTris_ctor(PathSmootherRayCastUsePreferredTris* object, const BSPathSmootherRayCastParams& arParams)
{
    __assume(object != nullptr);
    return new (object) PathSmootherRayCastUsePreferredTris(&arParams);
}
}   // namespace ns_PathSmootherRayCastUsePreferredTris_ctor

// @f4 0x14252a140  bspathfinding/BSPathSmootherRayCast.cpp:341
namespace ns_PathSmootherRayCastUsePreferredTris_dtor {
extern "C" void* PathSmootherRayCastUsePreferredTris_vftable;
extern "C" void* IPathSmootherRayCast_vftable;

struct BSPathingLockData {
    virtual ~BSPathingLockData();
    volatile long uiRefCount;
};

struct PathSmootherRayCastUsePreferredTris {
    void* vtable;
    uint64_t unk08;
    BSPathingLockData* Params_spActorLockData;
};

extern "C" void PathSmootherRayCastUsePreferredTris_dtor(PathSmootherRayCastUsePreferredTris* self)
{
    self->vtable = &PathSmootherRayCastUsePreferredTris_vftable;
    BSPathingLockData* ref = self->Params_spActorLockData;
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->uiRefCount) == 0) {
            delete ref;
        }
    }
    self->vtable = &IPathSmootherRayCast_vftable;
}
}   // namespace ns_PathSmootherRayCastUsePreferredTris_dtor

// @f4 0x14252a190  bspathfinding/BSPathSmootherRayCast.cpp:352
namespace ns_PathSmootherRayCastUsePreferredTris_CheckSegmentAgainstNavMesh {
struct PathSmootherRayCastUsePreferredTris;

bool CheckSegmentAgainstNavMesh_FlaggedPreferredTrianglesArePreferredFunctor(void* start, void* end, void* path, void* triangles, uint32_t* hit, void* options);

// src: RTTI (slot 1 of PathSmootherRayCastUsePreferredTris's vtable). Casts the ray
// with CheckSegmentAgainstNavMesh_FlaggedPreferredTrianglesArePreferredFunctor against the preferred triangles at +0x8, into a scratch hit value.
bool PathSmootherRayCastUsePreferredTris_CheckSegmentAgainstNavMesh(PathSmootherRayCastUsePreferredTris* object, void* arStartLocation, void* arEndLocation, void* arReturnLocation, void* arfRetCost)
{
    uint32_t hit;
    return CheckSegmentAgainstNavMesh_FlaggedPreferredTrianglesArePreferredFunctor(arStartLocation, arEndLocation, arReturnLocation, reinterpret_cast<char*>(object) + 8, &hit, arfRetCost);
}
}   // namespace ns_PathSmootherRayCastUsePreferredTris_CheckSegmentAgainstNavMesh

// @f4 0x14252a1e0  bspathfinding/BSPathSmootherRayCast.cpp:372
namespace ns_PathSmootherRayCastUseTrianglePath_ctor {
struct NavTriangle;
extern void BSCRC32_GenerateCRC_uint64(unsigned *, NavTriangle *, unsigned);
template <class T> struct TriangleMap {
  void BSTScatterTableBase_ctor_BSNavmeshTriangle(unsigned);
  explicit TriangleMap(unsigned count) { BSTScatterTableBase_ctor_BSNavmeshTriangle(count); }
  struct Entry {
    NavTriangle *key;
    T value;
    Entry *next;
    Entry(NavTriangle *source, T data, Entry *link)
        : key(source), value(data), next(link) {}
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, NavTriangle *key, T value) {
    do {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
};

struct NavTriangle {
  unsigned short vertices[3], neighbors[3];
  float height;
  unsigned flags;
  signed char traversalFlags;
};
struct NavPoint {
  float x, y, z;
};
struct NavMesh {
  char meshState[0x28];
  NavTriangle *Triangles_pBuffer;
};
struct PathStep {
  NavMesh *mesh;
  unsigned short index;
  __declspec(align(8)) NavPoint point;
};
struct TrianglePath {
  void *state;
  PathStep *steps;
  unsigned capacity, allocation, count;
};
struct BSPathingLockData {
  virtual ~BSPathingLockData();
  volatile long uiRefCount;
};
struct BSPathSmootherRayCastParams {
  float fPreferredCostMultiplier;
  BSPathingLockData *spActorLockData;
  unsigned char ucTraversalFlags, IgnoreLocks;
  BSPathSmootherRayCastParams(const BSPathSmootherRayCastParams &other)
      : fPreferredCostMultiplier(other.fPreferredCostMultiplier), spActorLockData(other.spActorLockData) {
    if (other.spActorLockData)
      _InterlockedIncrement(&other.spActorLockData->uiRefCount);
    ucTraversalFlags = other.ucTraversalFlags;
    IgnoreLocks = other.IgnoreLocks;
  }
};

extern void BSTScatterTableBase_Rehash_BSNavmeshTriangle(TriangleMap<unsigned> *);
struct NavLocation;
class PathSmootherRayCastUseTrianglePath {
  virtual ~PathSmootherRayCastUseTrianglePath();
  virtual bool PathSmootherRayCastUseTrianglePath_CheckSegmentAgainstNavMesh(const NavLocation &, const NavPoint &,
                             NavLocation &, float &);
  TrianglePath *rTrianglePath;
  void *indexOwner;
  TriangleMap<unsigned> table;
  BSPathSmootherRayCastParams Params;

public:
  PathSmootherRayCastUseTrianglePath(TrianglePath *, const BSPathSmootherRayCastParams &);
};
// src: RTTI PathSmootherRayCastUseTrianglePath and its triangle index.
PathSmootherRayCastUseTrianglePath::PathSmootherRayCastUseTrianglePath(
    TrianglePath *source, const BSPathSmootherRayCastParams &arParams)
    : rTrianglePath(source), table(source->count * 2), Params(arParams) {
  for (unsigned value = 0; value < rTrianglePath->count; ++value) {
    NavTriangle *key =
        rTrianglePath->steps[value].mesh->Triangles_pBuffer + rTrianglePath->steps[value].index;
    if (!key)
      continue;
    TriangleMap<unsigned> &map = table;
    unsigned firstHash;
    BSCRC32_GenerateCRC_uint64(&firstHash, key, 0);
    const unsigned hash = firstHash;
    typedef TriangleMap<unsigned>::Entry Entry;
    for (;;) {
      Entry *cells = map.entries;
      if (cells) {
        const unsigned mask = map.capacity - 1;
        Entry *entry = cells + (size_t(hash) & mask);
        if (!entry->next) {
          new (entry) Entry(key, value, map.sentinel);
          --map.freeCount;
          break;
        }
        if (map.updateExisting(entry, key, value))
          break;
        Entry *slot = map.getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32_GenerateCRC_uint64(&homeHash, entry->key, 0);
          Entry *home = cells + (size_t(homeHash) & (map.capacity - 1));
          if (entry == home) {
            new (slot) Entry(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            entry->next = map.sentinel;
            entry->key = key;
            entry->value = value;
          }

          break;
        }
      }
      BSTScatterTableBase_Rehash_BSNavmeshTriangle(&map);
    }
  }
}
}   // namespace ns_PathSmootherRayCastUseTrianglePath_ctor

// @f4 0x14252a410  bspathfinding/BSPathSmootherRayCast.cpp:385
namespace ns_PathSmootherRayCastUseTrianglePath_dtor {
uint64_t BSTScatterTableBase_dtor_BSNavmeshTriangle(uint64_t);
class BSPathingLockData {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char PathSmootherRayCastUseTrianglePath_vftable[];
extern unsigned char IPathSmootherRayCast_vftable[];

uint64_t PathSmootherRayCastUseTrianglePath_dtor(uint64_t self)
{
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(PathSmootherRayCastUseTrianglePath_vftable);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0x48);
    if (value2 == 0) {
        const uint64_t callResult1 = BSTScatterTableBase_dtor_BSNavmeshTriangle(self + 0x18);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IPathSmootherRayCast_vftable);
        return reinterpret_cast<uintptr_t>(IPathSmootherRayCast_vftable);
    }
    const uint32_t atomicValue3 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue3 != 0) {
        const uint64_t callResult1 = BSTScatterTableBase_dtor_BSNavmeshTriangle(self + 0x18);
        *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IPathSmootherRayCast_vftable);
        return reinterpret_cast<uintptr_t>(IPathSmootherRayCast_vftable);
    }
    const uint64_t callResult1 = reinterpret_cast<BSPathingLockData*>(value2)->Invoke(1);
    BSTScatterTableBase_dtor_BSNavmeshTriangle(self + 0x18);
    *reinterpret_cast<uint64_t*>(self) = reinterpret_cast<uintptr_t>(IPathSmootherRayCast_vftable);
    return reinterpret_cast<uintptr_t>(IPathSmootherRayCast_vftable);
}
}   // namespace ns_PathSmootherRayCastUseTrianglePath_dtor

// @f4 0x14252a460  bspathfinding/BSPathSmootherRayCast.cpp:396
namespace ns_PathSmootherRayCastUseTrianglePath_CheckSegmentAgainstNavMesh {
// The record the array element describes.  src: reasoned name
struct ElementRecord {
    void* rTriangleToPathTriIndexMap;    // +0x00
    void* rPathTriangles;   // +0x08
    uint32_t uiLastTriIndex; // +0x10
    uint32_t pad14;
};

// The owner of the element and the shared array.  src: reasoned name
struct PathSmootherRayCastUseTrianglePath {
    char pad00[8];
    void* rTrianglePath;   // +0x08
    void* first;    // +0x10
    char pad18[0x28];
    void* array;    // +0x40
};

// Adds the record to the shared list.  src: reasoned name
extern "C" void CheckSegmentAgainstNavMesh_PathTriangleArePreferredFunctor(void* first, void* second, void* third, void* array,
                              ElementRecord* record, void* last);

// Adds an element built from the owner's two values.  src: reasoned name
void PathSmootherRayCastUseTrianglePath_CheckSegmentAgainstNavMesh(PathSmootherRayCastUseTrianglePath* self, void* arStartLocation, void* arEndLocation, void* arReturnLocation,
                   void* arfRetCost)
{
    ElementRecord pathTriFunctor;
    pathTriFunctor.rTriangleToPathTriIndexMap = &self->first;
    pathTriFunctor.rPathTriangles = self->rTrianglePath;
    pathTriFunctor.uiLastTriIndex = 0xFFFFFFFF;

    CheckSegmentAgainstNavMesh_PathTriangleArePreferredFunctor(arStartLocation, arEndLocation, arReturnLocation, &self->array, &pathTriFunctor, arfRetCost);
}
}   // namespace ns_PathSmootherRayCastUseTrianglePath_CheckSegmentAgainstNavMesh

// @f4 0x14252a4c0  bspathfinding/BSPathSmootherRayCast.cpp:410
void CheckArcAgainstNavMesh_PathSmootherActorWidthCast_ArcCastFunctor(void** object, void* first, void* second, void* third, void* fourth);

// Calls CheckArcAgainstNavMesh_PathSmootherActorWidthCast_ArcCastFunctor with the address of a local copy of the object pointer, passing the other four arguments through.
void PathSmootherActorWidthCast_CheckArcAgainstNavMesh(void* object, void* arEntryLocation, void* arSphere, void* arArc, void* arReturnLocation)
{
    void* target = object;
    CheckArcAgainstNavMesh_PathSmootherActorWidthCast_ArcCastFunctor(&target, arEntryLocation, arSphere, arArc, arReturnLocation);
}

// @f4 0x14252af20  bspathfinding/BSPathSmootherRayCast.cpp:605
namespace ns_PathSmootherActorWidthCast_CheckSegmentAgainstNavMesh {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer(const NiPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->refCount);
    }
    ~NiPointer() throw()
    {
        T* old = pPtr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }

    T* pPtr;
};

struct EdgeFilterFunctor {
    EdgeFilterFunctor(const NiPointer<NiRefObject>& a_object, uint8_t a_flagA, uint8_t a_flagB)
        : object(a_object), ucTraversalFlags(a_flagA), IgnoreLocks(a_flagB)
    {
    }

    NiPointer<NiRefObject> object;
    uint8_t ucTraversalFlags;
    uint8_t IgnoreLocks;
};

struct SearchRange {
    void* rStartLocation;
    void* rGoalLocation;
};

class PathSmootherActorWidthCast
{
public:
    bool PathSmootherActorWidthCast_CheckSegmentAgainstNavMesh(void* first, void* second, BSFastNavmeshEdgeLocation& arReturnLocation);

    void* vtable;
    EdgeFilterFunctor shared;
};

bool BSNavmeshRaycast_Cast_EdgeFilterFunctor(SearchRange* range, void* result, EdgeFilterFunctor* shared, BSFastNavmeshEdgeLocation&) throw();

// src: reasoned name
bool PathSmootherActorWidthCast::PathSmootherActorWidthCast_CheckSegmentAgainstNavMesh(void* arStartLocation, void* arEndLocation,
    BSFastNavmeshEdgeLocation& arReturnLocation)
{
    SearchRange rayCast = {arStartLocation, arEndLocation};
    EdgeFilterFunctor edgeFunctor(shared.object, shared.ucTraversalFlags, shared.IgnoreLocks);
    void* findMatchingEdgeFunctor;
    return BSNavmeshRaycast_Cast_EdgeFilterFunctor(&rayCast, &findMatchingEdgeFunctor, &edgeFunctor, arReturnLocation);
}
}   // namespace ns_PathSmootherActorWidthCast_CheckSegmentAgainstNavMesh

// @f4 0x14252b030  bspathfinding/BSPathSmootherRayCast.cpp:669
namespace ns_BSPathSmootherRayCast_SimpleCheckArcAgainstNavMesh {
typedef int (*ElementCallback)(void* context, void* element);

int BSPathSmootherRayCast_SimpleStraightLineRayCast(void* context, void* element);
int CheckArcAgainstNavMesh(ElementCallback callback, void* first, void* second, void* third, void* fourth);

// Runs the walk with the default element callback.
int BSPathSmootherRayCast_SimpleCheckArcAgainstNavMesh(void* arEntryLocation, void* arSphere, void* arArc, void* arReturnLocation)
{
    return CheckArcAgainstNavMesh(BSPathSmootherRayCast_SimpleStraightLineRayCast, arEntryLocation, arSphere, arArc, arReturnLocation);
}
}   // namespace ns_BSPathSmootherRayCast_SimpleCheckArcAgainstNavMesh

// @f4 0x14252b060  bspathfinding/BSPathSmootherRayCast.cpp:655
namespace ns_BSPathSmootherRayCast_SimpleStraightLineRayCast {
struct Object;
struct Arg;

// src: reasoned name
struct Pack {
    Object* rStartLocation;
    Arg* rGoalLocation;
};


void BSNavmeshRaycast_Cast_NullEdgeTraversalFunctor(Pack* pack, Scratch* first, Scratch* second, Extra* extra);

// Runs the worker on the pair with one scratch slot.
void BSPathSmootherRayCast_SimpleStraightLineRayCast(Object* arStartLocation, Arg* arEndLocation, Extra* arReturnLocation)
{
    Pack raycast = { arStartLocation, arEndLocation };
    Scratch scratch;
    BSNavmeshRaycast_Cast_NullEdgeTraversalFunctor(&raycast, &scratch, &scratch, arReturnLocation);
}
}   // namespace ns_BSPathSmootherRayCast_SimpleStraightLineRayCast

// @f4 0x14252b090  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BSNavmeshTriangle_BSPathSmootherRayCast: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BSNavmeshTriangle_BSPathSmootherRayCast(uint64_t* aData, uint32_t aInitialValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aData, aInitialValue);
    return hash;
}

// @f4 0x14252b0b0  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_BSNavmeshTriangle_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSNavmeshTriangle_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_BSNavmeshTriangle_BSIntToType

// @f4 0x14252bb70  bspathfinding/BSNavmeshRaycast.h:78
namespace ns_BSNavmeshRaycast_Cast_FindMatchingEdgeFunctorUseHandles_EdgeFilterFunctor {

// One navmesh triangle: its three vertex indices and the triangles across its three edges.
struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t neighbours[3];
    uint32_t flags;
    uint32_t coverFlags;
    uint32_t extraInfo;
};

struct BSNavmeshVertexArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSNavmeshTriangleArray : BSTArrayHeapAllocator, BSTArrayBase {
};

struct BSFastNavmeshEdgeHandle;

// The kind of extra information an edge carries; -1 when it has none.  src: modding community (Buffout 4 PDB)
enum EDGE_EXTRA_INFO_TYPE {
    EIT_INVALID = -1
};

// A navmesh of one cell.  src: RTTI
class BSNavmesh : public NiRefObject {
public:
    // BSNavmesh::FindExitEdge  // src: modding community (Buffout 4 PDB)
    int FindExitEdge(uint16_t triangle, NiPoint3& from, NiPoint3& to, NiPoint3& exitPoint);
    // BSNavmesh::GetEdgeVertices  // src: modding community (Buffout 4 PDB)
    bool GetEdgeVertices(uint16_t triangle, int edge, NiPoint3* start, NiPoint3* end);
    // BSNavmesh::ComputeTriangleZForLocation  // src: modding community (Buffout 4 PDB)
    bool ComputeTriangleZForLocation(uint16_t triangle, NiPoint3& location, float& z);
    // BSNavmesh::GetEdgeType  // src: modding community (Buffout 4 PDB)
    static EDGE_EXTRA_INFO_TYPE GetEdgeType(BSFastNavmeshEdgeHandle& edge);
    // BSNavmesh::GetMatchingEdge  // src: modding community (Buffout 4 PDB)
    static bool GetMatchingEdge(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge);

    BSNavmeshVertexArray Vertices;
    BSNavmeshTriangleArray Triangles;
};

// A triangle of a navmesh.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle() {}
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : navmesh(other.navmesh), triangle(other.triangle) {}
    BSFastNavmeshTriHandle& operator=(const BSFastNavmeshTriHandle& other)
    {
        navmesh = other.navmesh;
        triangle = other.triangle;
        return *this;
    }

    BSNavmesh* navmesh;
    uint16_t triangle;
};

// One edge (0-2) of a navmesh triangle.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

// An edge and a point on it.  src: modding community (Buffout 4 PDB)
struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
};

namespace BSNavmeshMath {
// BSNavmeshMath::LineSegmentToLine2DIntersection  // src: modding community (Buffout 4 PDB)
bool LineSegmentToLine2DIntersection(NiPoint3& segmentStart, NiPoint3& segmentEnd, NiPoint3& lineStart, NiPoint3& lineEnd, float& t);
}

// Finds the matching edge of the neighbouring triangle through the edge handles.  src: modding community (Buffout 4 PDB)
struct FindMatchingEdgeFunctorUseHandles {
    bool operator()(BSFastNavmeshEdgeHandle& edge, BSFastNavmeshEdgeHandle& matchingEdge)
    {
        return BSNavmesh::GetMatchingEdge(edge, matchingEdge);
    }
};

// Decides edge by edge whether a path may cross.  src: modding community (Buffout 4 PDB)
struct EdgeFilterFunctor {
    bool operator()(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType)
    {
        return EdgeFilterFunctor_operator_call(from, to, edgeType);
    }

    // EdgeFilterFunctor::operator()  // src: modding community (Buffout 4 PDB)
    bool EdgeFilterFunctor_operator_call(BSFastNavmeshEdgeLocation& from, BSFastNavmeshEdgeHandle& to, EDGE_EXTRA_INFO_TYPE edgeType);
};

// A ray along a navmesh, from a location on it to a point.  src: modding community (Buffout 4 PDB)
class BSNavmeshRaycast {
public:
    // BSNavmeshRaycast::Cast  // src: modding community (Buffout 4 PDB)
    template <class MatchEdgeFunctor, class TraversalFunctor>
    bool Cast(MatchEdgeFunctor& matchEdge, TraversalFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);

    BSFastNavmeshEdgeLocation* rStartLocation;
    NiPoint3* rGoalLocation;
};

// How far past an edge the ray steps into the next triangle, as a fraction of the way to its centre.
extern const float BSNavmeshRaycast_fEpsilonSC;

// Walks the ray from triangle to triangle until it reaches the end point, a closed edge, or the step limit; result
// gets the last edge reached (or the end point, with its height on the navmesh, when the walk succeeds).
template <class MatchEdgeFunctor, class TraversalFunctor>
bool BSNavmeshRaycast::Cast(MatchEdgeFunctor& arFindMatchingEdgeFunctor, TraversalFunctor& arTraverseFunctor, BSFastNavmeshEdgeLocation& arOutLocation)
{
    bool bres = rStartLocation->navmesh != NULL;
    if (bres) {
        NiPoint3 rayStart = rStartLocation->Location;
        NiPoint3 rayEnd = *rGoalLocation;
        BSFastNavmeshEdgeLocation hcurrentEdge = *rStartLocation;
        uint32_t uisafetyCounter = 0;
        do {
            hcurrentEdge.iEdgeIndex = hcurrentEdge.navmesh->FindExitEdge(hcurrentEdge.triangle, rayStart, rayEnd, hcurrentEdge.Location);
            if (hcurrentEdge.iEdgeIndex == -1) {
                break;
            }
            bres = ++uisafetyCounter < 1000;
            if (!bres) {
                break;
            }
            EDGE_EXTRA_INFO_TYPE edgeType = BSNavmesh::GetEdgeType(hcurrentEdge);
            BSFastNavmeshEdgeHandle hmatchingEdge;
            bres = arFindMatchingEdgeFunctor(hcurrentEdge, hmatchingEdge) && arTraverseFunctor(hcurrentEdge, hmatchingEdge, edgeType);
            if (!bres) {
                break;
            }
            if (edgeType != EIT_INVALID) {
                NiPoint3 edgeVert0;
                NiPoint3 edgeVert1;
                bres = hmatchingEdge.navmesh->GetEdgeVertices(hmatchingEdge.triangle, hmatchingEdge.iEdgeIndex, &edgeVert0, &edgeVert1);
                if (!bres) {
                    break;
                }
                float fsegmentParameter = 0.5f;
                BSNavmeshMath::LineSegmentToLine2DIntersection(edgeVert0, edgeVert1, rayStart, rayEnd, fsegmentParameter);
                if (fsegmentParameter > 1.0f) {
                    fsegmentParameter = 1.0f;
                } else if (!(fsegmentParameter >= 0.0f)) {
                    fsegmentParameter = 0.0f;
                }
                rayStart = edgeVert0 + (edgeVert1 - edgeVert0) * fsegmentParameter;

                // Step slightly into the new triangle, toward its centre.
                BSNavmeshTriangle& triangle = static_cast<BSNavmeshTriangle*>(hmatchingEdge.navmesh->Triangles.data)[hmatchingEdge.triangle];
                NiPoint3* vertices = static_cast<NiPoint3*>(hmatchingEdge.navmesh->Vertices.data);
                NiPoint3 centre = vertices[triangle.vertices[0]];
                centre += vertices[triangle.vertices[1]];
                centre += vertices[triangle.vertices[2]];
                centre *= 0.333333f;
                rayStart += (centre - rayStart) * BSNavmeshRaycast_fEpsilonSC;

                // When the end point is behind the edge, the walk ends here.
                NiPoint3 edgeDirection = edgeVert1 - edgeVert0;
                NiPoint3 toTarget = rayEnd - rayStart;
                if (!(toTarget.y * edgeDirection.x - toTarget.x * edgeDirection.y > 0.0f)) {
                    rayEnd = rayStart;
                }
            }
            static_cast<BSFastNavmeshEdgeHandle&>(hcurrentEdge) = hmatchingEdge;
        } while (hcurrentEdge.iEdgeIndex != -1);

        arOutLocation = hcurrentEdge;
        if (bres) {
            arOutLocation.iEdgeIndex = -1;
            float z = rayEnd.z;
            hcurrentEdge.navmesh->ComputeTriangleZForLocation(hcurrentEdge.triangle, rayEnd, z);
            arOutLocation.Location.x = rayEnd.x;
            arOutLocation.Location.y = rayEnd.y;
            arOutLocation.Location.z = z;
        }
    }
    return bres;
}

template bool BSNavmeshRaycast::Cast<FindMatchingEdgeFunctorUseHandles, EdgeFilterFunctor>(
    FindMatchingEdgeFunctorUseHandles& matchEdge, EdgeFilterFunctor& canTraverse, BSFastNavmeshEdgeLocation& result);
}   // namespace ns_BSNavmeshRaycast_Cast_FindMatchingEdgeFunctorUseHandles_EdgeFilterFunctor

// @f4 0x14252bff0  bspathfinding/BSPathSmootherRayCast.cpp:208
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CheckArcAgainstNavMesh {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct AngleSinCos {
    float fCos;
    float fSin;
    AngleSinCos() {}
    AngleSinCos(float c, float s) : fCos(c), fSin(s) {}
    AngleSinCos(const AngleSinCos& o) : fCos(o.fCos), fSin(o.fSin) {}
    AngleSinCos& operator=(const AngleSinCos& o) { fCos = o.fCos; fSin = o.fSin; return *this; }
    AngleSinCos Rotate(float cosine, float sine) const {
        return AngleSinCos(fCos * cosine - fSin * sine, fCos * sine + fSin * cosine);
    }
};

struct Sphere {
    NiPoint3 Center;
    float fRadius;
};

struct AngleSinCosArc {
    AngleSinCos Start;
    AngleSinCos End;
    int Dir;
    inline bool WithinRange(const AngleSinCos& arAngle) const {
        float c1 = Start.fCos, s1 = Start.fSin;
        float c2 = End.fCos, s2 = End.fSin;
        float a1 = c1 * arAngle.fSin - s1 * arAngle.fCos;
        float a2 = arAngle.fCos * s2 - arAngle.fSin * c2;
        float b1 = c1 * s2 - s1 * c2;
        float d1 = c1 * arAngle.fCos + s1 * arAngle.fSin;
        float d2 = c2 * arAngle.fCos + s2 * arAngle.fSin;
        if (Dir == 0) {
            if (b1 >= 0.0f) return (a1 >= 0.0f && a2 >= 0.0f && d1 > -2.0f);
            return (a1 >= 0.0f || a2 >= 0.0f || d2 > 2.0f);
        } else {
            if (b1 <= 0.0f) return (a1 <= 0.0f && a2 <= 0.0f && d1 > -2.0f);
            return (a1 <= 0.0f || a2 <= 0.0f || d2 > 2.0f);
        }
    }
};

struct BSFastNavmeshTriangle {
    void* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriangle() {}
    BSFastNavmeshTriangle(const BSFastNavmeshTriangle& o) : pNavMesh(o.pNavMesh), usTriangle(o.usTriangle) {}
    BSFastNavmeshTriangle& operator=(const BSFastNavmeshTriangle& o) { pNavMesh = o.pNavMesh; usTriangle = o.usTriangle; return *this; }
};

struct BSFastNavmeshEdge {
    BSFastNavmeshTriangle tri;
    int iEdgeIndex;
};

struct BSFastNavmeshEdgeLocation {
    BSFastNavmeshEdge edge;
    NiPoint3 Location;
    BSFastNavmeshEdgeLocation& operator=(const BSFastNavmeshEdgeLocation& o) {
        edge.tri.pNavMesh = o.edge.tri.pNavMesh;
        edge.tri.usTriangle = o.edge.tri.usTriangle;
        edge.iEdgeIndex = o.edge.iEdgeIndex;
        Location = o.Location;
        return *this;
    }
};

extern float fArccastAngleIncC;
extern float BSNavmeshRaycast_fEpsilonSC;
static unsigned uiArccastAngleCountC = 0;

static inline NiPoint3 PointOnCircle(const NiPoint3& center, float radius, const AngleSinCos& direction) {
    NiPoint3 pt;
    pt.x = direction.fCos * radius + center.x;
    pt.y = direction.fSin * radius + center.y;
    pt.z = center.z;
    return pt;
}

// src: PC_PDB_2019 0x14252bff0
typedef bool (__cdecl *TraceFn)(const BSFastNavmeshEdgeLocation&, const NiPoint3&, BSFastNavmeshEdgeLocation&);
bool CheckArcAgainstNavMesh(TraceFn arRayCheckFunctor, const BSFastNavmeshEdgeLocation& arEntryLocation,
                   const Sphere& arSphere, const AngleSinCosArc& arArc, BSFastNavmeshEdgeLocation& arReturnLocation) {
    float angle = fArccastAngleIncC;
    if (arArc.Dir)
        angle = -angle;
    float cosine = cosf(angle);
    float sine = sinf(angle);
    const float& startCos = arArc.Start.fCos;
    AngleSinCos currentGoalAngle(cosine * startCos - sine * arArc.Start.fSin, sine * startCos + cosine * arArc.Start.fSin);
    NiPoint3 sphereCenter = arSphere.Center;
    float radius = arSphere.fRadius;
    NiPoint3 currentGoalLoc = PointOnCircle(sphereCenter, radius, currentGoalAngle);
    BSFastNavmeshEdgeLocation currentStartLocation;
    currentStartLocation = arEntryLocation;
    currentStartLocation.edge.iEdgeIndex = -1;
    BSFastNavmeshEdgeLocation currentEndLocation;
    unsigned steps = 0;
    float frayEndThreshold = BSNavmeshRaycast_fEpsilonSC * BSNavmeshRaycast_fEpsilonSC;
    while (arArc.WithinRange(currentGoalAngle) && steps < uiArccastAngleCountC) {
        currentStartLocation.edge.iEdgeIndex = -1;
        if (!arRayCheckFunctor(currentStartLocation, currentGoalLoc, currentEndLocation)) {
            arReturnLocation = currentEndLocation;
            steps = uiArccastAngleCountC;
        } else {
            NiPoint3 goalDelta = currentGoalLoc - currentEndLocation.Location;
            if (goalDelta.SqrXYLength() > frayEndThreshold) {
                sphereCenter.x += goalDelta.x;
                sphereCenter.y += goalDelta.y;
                sphereCenter.z += goalDelta.z;
            }
            currentStartLocation = currentEndLocation;
            currentGoalLoc.z = sphereCenter.z;
            float nc = currentGoalAngle.fCos * cosine - currentGoalAngle.fSin * sine;
            float ns = currentGoalAngle.fCos * sine + currentGoalAngle.fSin * cosine;
            currentGoalAngle.fCos = nc;
            currentGoalAngle.fSin = ns;
            currentGoalLoc.x = nc * radius + sphereCenter.x;
            currentGoalLoc.y = ns * radius + sphereCenter.y;
            ++steps;
        }
    }
    bool result;
    if (steps == uiArccastAngleCountC) {
        result = false;
        arReturnLocation = currentEndLocation;
    } else {
        NiPoint3 lastGoalLoc = PointOnCircle(sphereCenter, radius, arArc.End);
        currentStartLocation.edge.iEdgeIndex = -1;
        result = arRayCheckFunctor(currentStartLocation, lastGoalLoc, currentEndLocation);
        arReturnLocation = currentEndLocation;
    }
    return result;
}
}   // namespace ns_CheckArcAgainstNavMesh
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14252ccd0  bscore/BSTScatterTable.h:342

struct TableEntry {
    void* Key;
    uint32_t Value;
    TableEntry* pNext;
};

struct Table {
    uint32_t field_00;
    uint32_t uiSize;
    uint64_t field_08;
    TableEntry* pTerminator;
};

// Looks up a key in a chained table and copies the found value out.
bool BSTScatterTableKernel_GetAt_BSPathSmootherRayCast(Table* table, TableEntry* entries, uint32_t hash, void** key, uint32_t* result)
{
    TableEntry* found = 0;
    if (entries) {
        TableEntry* node = &entries[(table->uiSize - 1) & hash];
        if (node && node->pNext) {
            do {
                if (node->Key == *key) {
                    found = node;
                    break;
                }
                node = node->pNext;
            } while (node && node != table->pTerminator);
        }
    }
    bool hit = found != 0;
    if (hit) {
        *result = found->Value;
    }
    return hit;
}

// @f4 0x14252cd40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSNavmeshTriangle {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

typedef void (*EntryDestructor)(uint64_t* key, uint64_t* value);

struct BSTScatterTableBase
{
    uint32_t pad00;
    uint32_t uiSize;    // 0x04
    uint32_t uiFree;   // 0x08
    uint32_t uiLastFree;  // 0x0c
    uint8_t pad10[0x10];
    MapEntry* pTable;    // 0x20

    void BSTScatterTableBase_KillTable_BSNavmeshTriangle(EntryDestructor destroy, bool release);
};

// Destroys every used slot; optionally frees the table, then resets the free counters.
void BSTScatterTableBase::BSTScatterTableBase_KillTable_BSNavmeshTriangle(EntryDestructor aFunctor, bool abFreeMemory)
{
    if (pTable)
    {
        MapEntry* pentry = pTable;
        uint32_t uisize = uiSize;
        while (uisize)
        {
            --uisize;
            if (pentry->next)
            {
                aFunctor(&pentry->key, &pentry->value);
                pentry->next = 0;
            }
            ++pentry;
        }
        if (abFreeMemory)
        {
            GameHeapFree(pTable);
            uiSize = 0;
            pTable = 0;
        }
    }
    else
    {
        uiSize = 0;
    }
    uiFree = uiSize;
    uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSNavmeshTriangle

// @f4 0x14252ce00  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshTriangle_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int
{
    uint64_t Key;
    uint32_t Value;
    BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* pTerminator;
};

extern BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* BSTScatterTableKernel_GetNewEntry_BSNavmeshTriangle(BSTScatterTableKernel* table, BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* entry, const uint64_t* key, const uint32_t* value, BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* next)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* start, const uint64_t* key)
{
    BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BSNavmeshTriangle_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint32_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Construct(phead, aKey, aValue, table->pTerminator);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* pentry = BSTScatterTableKernel_GetNewEntry_BSNavmeshTriangle(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Construct(pentry, aKey, aValue, phead->pNext);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Construct(phead, aKey, aValue, table->pTerminator);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshTriangle_NoOpPreviousValueFunctor

// @f4 0x14252cf70  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshTriangle_uint_BSTScatterTableKernel {
void BSTScatterTableBase_Rehash_BSNavmeshTriangle(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSNavmeshTriangle_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSNavmeshTriangle_uint_BSTScatterTableKernel(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSNavmeshTriangle_NoOpPreviousValueFunctor(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSNavmeshTriangle(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshTriangle_uint_BSTScatterTableKernel

// @f4 0x14252d000  bscore/BSTScatterTable.h:1679
namespace ns_BSTDefaultScatterTable_BSNavmeshTriangle_unsigned_int_ctor {
void BSTScatterTableBase_ctor_BSNavmeshTriangle(void*, unsigned int);

void* BSTDefaultScatterTable_BSNavmeshTriangle_unsigned_int_ctor(void* apArg1, unsigned int auiSize)
{
    BSTScatterTableBase_ctor_BSNavmeshTriangle(apArg1, auiSize);
    return apArg1;
}
}   // namespace ns_BSTDefaultScatterTable_BSNavmeshTriangle_unsigned_int_ctor

// @f4 0x14252d020  bscore/bsthashmap.h:455
namespace ns_BSTHashMap_BSNavmeshTriangle_unsigned_int_BSTDefaultScatterTable_ctor {
struct SpatialHash {
    uint32_t entryCount;
    uint32_t bucketCount;
    uint32_t freeCount;
    uint32_t freeBucket;
    const void* emptyBucket;
    void* allocator;
    void* buckets;
};

extern SpatialHash* BSTScatterTableBase_ctor_BSNavmeshTriangle(SpatialHash* table, uint32_t capacity);

struct SpatialHashOwner {
    void* allocator;
    SpatialHash table;
    SpatialHashOwner* BSTHashMap_BSNavmeshTriangle_unsigned_int_BSTDefaultScatterTable_ctor(uint32_t capacity);
};

SpatialHashOwner* SpatialHashOwner::BSTHashMap_BSNavmeshTriangle_unsigned_int_BSTDefaultScatterTable_ctor(uint32_t auiBaseSize) {
    BSTScatterTableBase_ctor_BSNavmeshTriangle(&table, auiBaseSize);
    return this;
}
}   // namespace ns_BSTHashMap_BSNavmeshTriangle_unsigned_int_BSTDefaultScatterTable_ctor

// @f4 0x14252d040  bscore/bsthashmap.h:153
void BSTScatterTableBase_ctor_BSNavmeshTriangle(void*, unsigned int);

void* BSTHashMapBase_ctor_BSNavmeshTriangle(void* apArg1, unsigned int auiBaseSize)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSNavmeshTriangle(ptr, auiBaseSize);
    return apArg1;
}

// @f4 0x14252d060  bscore/BSTScatterTable.h:1593
namespace ns_BSTScatterTable_ctor_BSNavmeshTriangle {
void BSTScatterTableBase_ctor_BSNavmeshTriangle(void*, unsigned int);

void* BSTScatterTable_ctor_BSNavmeshTriangle(void* apArg1, unsigned int auiSize)
{
    BSTScatterTableBase_ctor_BSNavmeshTriangle(apArg1, auiSize);
    return apArg1;
}
}   // namespace ns_BSTScatterTable_ctor_BSNavmeshTriangle

// @f4 0x14252d080  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSNavmeshTriangle {

// A chained scatter table with a fixed initial bucket count.  src: modding community
// (CommonLib's BSTScatterTable; the sentinel bytes 0xDEADBEEF at 0x1438a6de0)
struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    const void* pTerminator;
    uint64_t unk18;
    ScatterTableEntry* pTable;

    BSTScatterTableBase(uint32_t count);
};

// The four-byte marker every chain ends at.
extern uint8_t BSTScatterTableKernel_deadbeef_BSNavmeshTriangle[];

// Heap used by the table and the one-time heap initialiser.
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* heap, uint32_t* state);
void* MemoryManager_Allocate(void* heap, size_t bytes, uint32_t alignment, bool aligned);

BSTScatterTableBase::BSTScatterTableBase(uint32_t auiSize)
{
    uint32_t capacity;
    if (auiSize != 0) {
        capacity = 1;
        uint32_t shifts = 31;
        while (capacity < auiSize) {
            if (shifts-- == 0)
                break;
            capacity *= 2;
        }
    } else {
        capacity = 0;
    }

    this->uiSize = capacity;
    this->uiFree = capacity;
    this->uiLastFree = capacity;
    this->pTerminator = BSTScatterTableKernel_deadbeef_BSNavmeshTriangle;

    ScatterTableEntry* entries;
    if (auiSize != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = (ScatterTableEntry*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer,
            (size_t)capacity * sizeof(ScatterTableEntry), 0, false);
    } else {
        entries = 0;
    }
    this->pTable = entries;

    if (auiSize != 0 && entries != 0) {
        uint32_t remaining = this->uiSize;
        ScatterTableEntry* slot = entries;
        while (remaining--) {
            slot->next = 0;
            ++slot;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSNavmeshTriangle

// @f4 0x14252d270  bspathfinding/BSPathSmootherRayCast.cpp:122
namespace ns_PathSmootherCountPreferredPercentFunctor_ctor {


struct BSNavmesh
{
    char pad00[0x28];
    BSNavmeshTriangle* Triangles_pBuffer;  // 0x28
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;  // 0x00
    uint16_t usTriangle;            // 0x08
    char pad0a[6];

    const BSNavmeshTriangle* GetTriangle() const { return &pNavMesh->Triangles_pBuffer[usTriangle]; }
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;              // 0x10
};


struct PathTriangleArePreferredFunctor
{
    bool PathTriangleArePreferredFunctor_IsPreferred(const BSFastNavmeshTriHandle& arTri, const BSNavmeshTriangle* apTriangle);
};

struct PathSmootherCountPreferredPercentFunctor
{
    PathSmootherCountPreferredPercentFunctor(EdgeFilterFunctor& arBaseFunctor, const BSFastNavmeshTriLocation& arStartTri, PathTriangleArePreferredFunctor& arDetectionFunctor, float afPreferredCostFactor);

    EdgeFilterFunctor& rBaseFunctor;                        // 0x00
    PathTriangleArePreferredFunctor& rDetectionFunctor;  // 0x08
    NiPoint3 LastLocation;                                  // 0x10
    float fTotalCost;                                       // 0x1c
    float fPreferredCostFactor;                             // 0x20
    bool bCurrentIsPreferred;                                    // 0x24
};

// src: PC_PDB_2019 0x14252d270
PathSmootherCountPreferredPercentFunctor::PathSmootherCountPreferredPercentFunctor(EdgeFilterFunctor& arBaseFunctor, const BSFastNavmeshTriLocation& arStartTri, PathTriangleArePreferredFunctor& arDetectionFunctor, float afPreferredCostFactor)
    : rBaseFunctor(arBaseFunctor), rDetectionFunctor(arDetectionFunctor), LastLocation(arStartTri.Location), fTotalCost(0), fPreferredCostFactor(afPreferredCostFactor), bCurrentIsPreferred(false)
{
    const BSNavmeshTriangle* ptri = arStartTri.GetTriangle();
    if (ptri)
        bCurrentIsPreferred = rDetectionFunctor.PathTriangleArePreferredFunctor_IsPreferred(arStartTri, ptri);
    else
        bCurrentIsPreferred = false;
}
}   // namespace ns_PathSmootherCountPreferredPercentFunctor_ctor

// @f4 0x14252d370  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSNavmeshTriangle {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSNavmeshTriangle(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_BSNavmeshTriangle(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        for (uint32_t count = object->size; count-- != 0;) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_BSNavmeshTriangle(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSNavmeshTriangle

// @f4 0x14252d6b0  bspathfinding/BSPathSmootherRayCast.h:140
namespace ns_EdgeFilterFunctor_operator_call {
enum EDGE_EXTRA_INFO_TYPE : int
{
    EIT_LEDGE_UP = 1  // meaning unknown
};

template<> class BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>
{
public:
    BSPathingLockData* pPtr;
};



// Field names follow BSPathingLocation (pNavMesh, usTriangle) in the PC PDB.
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
};

class EdgeFilterFunctor
{
public:
    bool operator()(const BSFastNavmeshEdgeLocation& arSource,
                    const BSFastNavmeshEdgeHandle& arDest, EDGE_EXTRA_INFO_TYPE aEdgeType);

    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spActorLockData;
    unsigned char ucTraversalFlags;
    bool IgnoreLocks;
};

namespace BSPathingLockDataUtils
{
    bool CanActorOpenClosedDoorsOnNavmeshTriangle(
        BSNavmesh& navmesh, unsigned short triangle,
        const BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount>& lockData,
        float& cost);
}

// src: PC_PDB_2019 0x14252d6b0
bool EdgeFilterFunctor::operator()(const BSFastNavmeshEdgeLocation& arSource,
                                   const BSFastNavmeshEdgeHandle& arDest,
                                   EDGE_EXTRA_INFO_TYPE aEdgeType)
{
    BSNavmesh* navmesh = arDest.pNavMesh;
    const BSNavmeshTriangle* triangle = navmesh
        ? &static_cast<const BSNavmeshTriangle*>(navmesh->Triangles.data)[arDest.usTriangle]
        : nullptr;
    bool allowed = false;  // Q14: Keep a common result for both outcomes of the triangle lookup.
    if (triangle)
    {
        const unsigned char ucdstTriTraversalFlags = triangle->ucTraversalFlags;
        const unsigned char traversalFlags = ucTraversalFlags;

        const bool triangleBit2 = (ucdstTriTraversalFlags >> 2) & 1;
        const bool triangleBit0 = ucdstTriTraversalFlags & 1;
        const bool bdstTriIsLand = (ucdstTriTraversalFlags & 0x14) == 0;
        const bool triangleBit4 = (ucdstTriTraversalFlags >> 4) & 1;

        const bool traversalBit4Clear = !((traversalFlags >> 4) & 1);
        const bool traversalBit1Or3 = (traversalFlags & 2) || (traversalFlags & 8);
        const bool traversalBit0 = traversalFlags & 1;
        const bool bcanTraverseFloat = (traversalFlags >> 3) & 1;

        float fcost;
        allowed = aEdgeType != EIT_LEDGE_UP
            && (traversalBit4Clear || !triangleBit0)
            && (traversalBit1Or3 || !triangleBit2)
            && (traversalBit0 || !bdstTriIsLand)
            && (bcanTraverseFloat || !triangleBit4)
            && (!(ucdstTriTraversalFlags & 8)
                || BSPathingLockDataUtils::CanActorOpenClosedDoorsOnNavmeshTriangle(
                    *navmesh, arDest.usTriangle, spActorLockData, fcost)
                || IgnoreLocks);
    }
    return allowed;
}
}   // namespace ns_EdgeFilterFunctor_operator_call

// @f4 0x14252d7d0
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

void* BSTScatterTableEntry_scalar_deleting_dtor_BSNavmeshTriangle(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}

// @f4 0x14252d820
namespace ns_PathSmootherRayCastUsePreferredTris_scalar_deleting_dtor {
struct PathSmootherRayCastUsePreferredTris;
struct BSPathingLockData;

struct PathSmootherRayCastUsePreferredTris
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    BSPathingLockData* Params_spActorLockData; // +0x10
};

struct BSPathingLockData
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IPathSmootherRayCast_vftable[];
extern unsigned char PathSmootherRayCastUsePreferredTris_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PathSmootherRayCastUsePreferredTris_scalar_deleting_dtor(PathSmootherRayCastUsePreferredTris* apArg1, int apArg2)
{
    apArg1->m0 = PathSmootherRayCastUsePreferredTris_vftable;
    if (apArg1->Params_spActorLockData != 0)
    {
        BSPathingLockData* value = apArg1->Params_spActorLockData;
        if (_InterlockedDecrement((long*)&apArg1->Params_spActorLockData->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    apArg1->m0 = IPathSmootherRayCast_vftable;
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
}   // namespace ns_PathSmootherRayCastUsePreferredTris_scalar_deleting_dtor

// @f4 0x14252d8a0
namespace ns_PathSmootherRayCastUseTrianglePath_scalar_deleting_dtor {
struct PathSmootherRayCastUseTrianglePath;
struct BSPathingLockData;

struct PathSmootherRayCastUseTrianglePath
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x2f];
    BSPathingLockData* Params_spActorLockData; // +0x48
};

struct BSPathingLockData
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char IPathSmootherRayCast_vftable[];
extern unsigned char PathSmootherRayCastUseTrianglePath_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTScatterTableBase_dtor_BSNavmeshTriangle(void*);

void* PathSmootherRayCastUseTrianglePath_scalar_deleting_dtor(PathSmootherRayCastUseTrianglePath* apArg1, int apArg2)
{
    apArg1->m0 = PathSmootherRayCastUseTrianglePath_vftable;
    if (apArg1->Params_spActorLockData != 0)
    {
        BSPathingLockData* value = apArg1->Params_spActorLockData;
        if (_InterlockedDecrement((long*)&apArg1->Params_spActorLockData->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    BSTScatterTableBase_dtor_BSNavmeshTriangle(&apArg1->m18);
    apArg1->m0 = IPathSmootherRayCast_vftable;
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
}   // namespace ns_PathSmootherRayCastUseTrianglePath_scalar_deleting_dtor

// @f4 0x14252d930  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSNavmeshTriangle {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSNavmeshTriangle(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSNavmeshTriangle

// @f4 0x14252d9a0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSNavmeshTriangle {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSNavmeshTriangle(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSNavmeshTriangle

// @f4 0x14252da00  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSPathSmootherRayCast_2 {
struct BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int
{
    const void* Key;
    void* value;
    BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* pNext;
};

struct LookupTable
{
    uint32_t freeCount;
    uint32_t capacity;
    BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* entries;
    const BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* chainEnd;

    BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* BSTScatterTableKernel_GetAt_BSPathSmootherRayCast_2(BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* buckets, uint32_t hash, const void* const& key) const;
};

BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* LookupTable::BSTScatterTableKernel_GetAt_BSPathSmootherRayCast_2(BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* apTable, uint32_t aHashValue, const void* const& aKey) const
{
    BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* presult = 0;
    if (apTable)
    {
        const size_t index = size_t(capacity - 1) & size_t(aHashValue);
        BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* pentry = apTable + index;
        if (pentry && pentry->pNext)
        {
            const void* searchKey = aKey;
            do
            {
                if (pentry->Key == searchKey)
                {
                    presult = pentry;
                    break;
                }
                pentry = pentry->pNext;
            } while (pentry && pentry != chainEnd);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSPathSmootherRayCast_2

// @f4 0x14252da60  bscore/BSTScatterTable.h:1133
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl_BSNavmeshTriangle(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}

// @f4 0x14252db00  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BSNavmeshTriangle*, uint>: one slot of the hash table.
struct BSNavmeshTriangleUintEntry {
    void* Key;
    uint32_t Value;
    BSNavmeshTriangleUintEntry* pNext;
};

// BSTScatterTableKernel for keys BSNavmeshTriangle* and values uint: the counts of a hash table.
struct BSNavmeshTriangleUintEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSNavmeshTriangleUintEntry* GetNewEntry(BSNavmeshTriangleUintEntry* apTable);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSNavmeshTriangleUintEntry* BSNavmeshTriangleUintEntryKernel::GetNewEntry(BSNavmeshTriangleUintEntry* apTable)
{
    BSNavmeshTriangleUintEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}

// @f4 0x14252dc80  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_BSNavmeshTriangle_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_BSNavmeshTriangle_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_BSNavmeshTriangle_Hash

// @f4 0x14252dd20  bspathfinding/BSPathSmootherRayCast.cpp:73
namespace ns_PathTriangleArePreferredFunctor_IsPreferred {

// src: PC_PDB_2019 (the scatter table templates behind BSTHashMap)
template <class K, class V>
struct BSTScatterTableDefaultKVStorage;

template <class K, class V, template <class, class> class Storage>
struct BSTScatterTableEntry;

template <class K>
struct BSTScatterTableDefaultHashPolicy;


template <class K, class V, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
};

template <class Traits>
class BSTScatterTableBase
{
protected:
    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const;
};

// src: PC_PDB_2019 (BSTHashMap over the default scatter table)
template <class K, class V>
class BSTHashMap : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
public:
    bool GetAt(const K& arKey, V& arValue) const { return this->GetAtImpl(arKey, arValue); }

    char cData[0x30];
};


// src: PC_PDB_2019 (a path node: its triangle first, 32 bytes)
struct PathTriangleNode
{
    BSFastNavmeshTriHandle kTriangle;   // 0x00
    char cData10[0x10];
};

// src: PC_PDB_2019 (the path: its nodes at 0x08)
struct PathTriangles
{
    char cData00[0x8];
    PathTriangleNode* pNodes;   // 0x08
    char cData10[0x8];
    unsigned int uiNodeCount;   // 0x18
};

// src: PC_PDB_2019 (the preferred triangles: a map at 0x08 from triangle to path index)
struct PreferredTriangles
{
    char cData00[0x8];
    BSTHashMap<const BSNavmeshTriangle*, unsigned int> kIndexMap;   // 0x08
};

namespace
{
    // Prefers the triangles of a path, following it one triangle at a time.
    // src: PC_PDB_2019 (PathTriangleArePreferredFunctor; member names assumed)
    class PathTriangleArePreferredFunctor
    {
    public:
        bool IsPreferred(const BSFastNavmeshTriHandle& arTriHandle, const BSNavmeshTriangle& arTriangle);

        const PreferredTriangles* pPreferred;   // 0x00
        const PathTriangles* pPath;             // 0x08
        unsigned int uiIndex;                   // 0x10 (0xffffffff: not on the path)
    };

    // Whether the triangle is preferred: the next one on the path when following it, otherwise any triangle of the path.
    // src: PC_PDB_2019 0x14252dd20
    bool PathTriangleArePreferredFunctor::IsPreferred(const BSFastNavmeshTriHandle& arTriHandle, const BSNavmeshTriangle& arTriangle)
    {
        unsigned int& ruiIndex = uiIndex;
        unsigned int uiCurrent = ruiIndex;
        if (uiCurrent != 0xffffffff)
        {
            bool bPreferred;
            if (uiCurrent < pPath->uiNodeCount - 1 && arTriHandle == pPath->pNodes[uiCurrent + 1].kTriangle)
            {
                ++uiCurrent;
                bPreferred = true;
            }
            else
            {
                bPreferred = false;
                uiCurrent = 0xffffffff;
            }
            ruiIndex = uiCurrent;
            return bPreferred;
        }
        return pPreferred->kIndexMap.GetAt(&arTriangle, ruiIndex);
    }
}
}   // namespace ns_PathTriangleArePreferredFunctor_IsPreferred

// @f4 0x14252dda0  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSNavmeshTriangle {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSNavmeshTriangle()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSNavmeshTriangle

// @f4 0x14252ddb0  bscore/BSTScatterTable.h:1615
void* BSTScatterTableDefaultKVStorage_BSNavmeshTriangle_unsigned_int_QKey(void* value)
{
    return value;
}

// @f4 0x14252ddc0  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BSNavmeshTriangle(void* value)
{
    return value;
}

// @f4 0x14252ddd0  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSNavmeshTriangle {
extern char BSTScatterTableKernel_deadbeef_BSNavmeshTriangle;

char *BSTScatterTableKernel_QTerminatorAddr_BSNavmeshTriangle() { return &BSTScatterTableKernel_deadbeef_BSNavmeshTriangle; }
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BSNavmeshTriangle

// @f4 0x14252dde0  bscore/BSTScatterTable.h:1616
struct UnkObject {
    uint64_t Key;
    uint32_t Value;
};

void* BSTScatterTableDefaultKVStorage_BSNavmeshTriangle_unsigned_int_QValue(UnkObject* self) {
    return &self->Value;
}

// @f4 0x14252ddf0  bscore/BSTScatterTable.h:78
namespace ns_BSTScatterTableEntry_QValue_BSNavmeshTriangle {
struct Object
{
    void *field00;
    void *value;
};

void **BSTScatterTableEntry_QValue_BSNavmeshTriangle(Object *object)
{
    return &object->value;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BSNavmeshTriangle

// @f4 0x14252de00  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BSNavmeshTriangle {

struct BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int
{
	void* Key;
	void* value;
	BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* pTerminator;
	void* unk18;
	BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSNavmeshTriangle_BSTScatterTableHeapAllocator(BSTScatterTableBase* table, BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* entries, uint32_t hash, BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSNavmeshTriangle(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* entries = static_cast<BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry_BSNavmeshTriangle_ptr_unsigned_int* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BSNavmeshTriangle_BSTScatterTableHeapAllocator(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSNavmeshTriangle

// @f4 0x14252df50  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshTriangle_BSTScatterTableHeapAllocator {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSNavmeshTriangle(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSNavmeshTriangle_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BSNavmeshTriangle(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSNavmeshTriangle_BSTScatterTableHeapAllocator

// @f4 0x14252e0a0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshTriangle_uint_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSNavmeshTriangle_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSNavmeshTriangle(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSNavmeshTriangle_uint_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSNavmeshTriangle_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BSNavmeshTriangle(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSNavmeshTriangle_uint_BSTScatterTableHeapAllocator

// @f4 0x142b3bb90  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSPathSmootherRayCast {
extern float DEG_TO_RAD_BSPathSmootherRayCast;
extern float DEG_1_BSPathSmootherRayCast;

void init_DEG_1_BSPathSmootherRayCast()
{
    DEG_1_BSPathSmootherRayCast = DEG_TO_RAD_BSPathSmootherRayCast;
}
}   // namespace ns_init_DEG_1_BSPathSmootherRayCast

// @f4 0x142b3bbb0  bspathfinding/BSPathSmootherRayCast.cpp:31
namespace ns_init_fArccastAngleIncC {
extern float DEG_1_BSPathSmootherRayCast;
extern float fArccastAngleIncC;

void init_fArccastAngleIncC()
{
	fArccastAngleIncC = 15.0f * DEG_1_BSPathSmootherRayCast;
}
}   // namespace ns_init_fArccastAngleIncC

// @f4 0x142b3bbd0  bspathfinding/BSPathSmootherRayCast.cpp:34
namespace ns_init_uiArccastAngleCountC {
extern float TWOPI_BSPathSmootherRayCast;
extern float fArccastAngleIncC;
extern unsigned int uiArccastAngleCountC;

void init_uiArccastAngleCountC()
{
	unsigned __int64 v0 = (__int64)(TWOPI_BSPathSmootherRayCast / fArccastAngleIncC);
	float v1 = TWOPI_BSPathSmootherRayCast / fArccastAngleIncC;
	uiArccastAngleCountC = (unsigned int)(v0);
}
}   // namespace ns_init_uiArccastAngleCountC
