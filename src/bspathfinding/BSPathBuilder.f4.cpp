// Functions of bspathfinding/BSPathBuilder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <float.h>
#include <intrin.h>
#include <math.h>

// @f4 0x142520750
namespace ns_BSPathBuilder_BuildPath {
class BSNavmesh;
class BSNavmeshInfo;
class BSPathingCell;
class NiPoint3;
struct FindTriangleForLocationFilter;

class BSPathingLocation {
public:
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation&);
    void ClearTriangleData();
    bool ResolveNavMeshInfo(FindTriangleForLocationFilter&);
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter&);
    const BSNavmeshInfo* GetBestNavMeshInfo() const;
    bool HasNavMeshData() const;

    enum FacingMode { kFaceAngle = 1 };
    union FacingFlags {
        uint8_t value;
        struct {
            uint8_t mode : 2;
            uint8_t options : 6;
        } bits;
    };

    void SetFacingMode(FacingMode mode) { facing.bits.mode = mode; }

    float position[3];
    const BSNavmeshInfo* primaryNavmesh;
    const BSNavmeshInfo* secondaryNavmesh;
    BSPathingCell* cell;
    uint16_t triangleIndex;
    uint8_t navmeshFlags;
    FacingFlags facing;
};

class BSPathingStart : public BSPathingLocation {
public:
    void SetLocation(const BSPathingLocation& location) {
        const uint8_t facingFlags = facing.value;
        BSPathingLocation::operator=(location);
        facing.value = facingFlags;
    }

    float facingAngle;
};

struct FindTriangleForLocationFilter {
    virtual ~FindTriangleForLocationFilter() {}
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, uint16_t, const NiPoint3&) = 0;
};

struct FindTriangleForLocationTraversableFilter : FindTriangleForLocationFilter {
    FindTriangleForLocationTraversableFilter(uint8_t traversalFlags, float maxRise, float maxDrop);
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, uint16_t, const NiPoint3&);

    float maxRise;
    float maxDrop;
    uint8_t traversalFlags;
};

struct FindTriangleForLocationWaterFilter : FindTriangleForLocationTraversableFilter {
    FindTriangleForLocationWaterFilter(float waterHeight, uint8_t traversalFlags, float maxRise, float maxDrop);
    virtual bool IsValidTri(const NiPoint3&, const BSNavmesh&, uint16_t, const NiPoint3&);

    float waterHeight;
    bool allowSwimming;
};

class BSPathingCellManager {
    // The base interface entries before GetWaterHeight are not used here.
    virtual void UnmappedSlot0() = 0;
    virtual void UnmappedSlot1() = 0;
    virtual void UnmappedSlot2() = 0;
    virtual void UnmappedSlot3() = 0;
    virtual void UnmappedSlot4() = 0;
    virtual void UnmappedSlot5() = 0;
    virtual void UnmappedSlot6() = 0;
    virtual void UnmappedSlot7() = 0;
    virtual void UnmappedSlot8() = 0;

public:
    virtual float GetWaterHeight(const BSPathingLocation&) const = 0;
};

extern BSPathingCellManager* BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;
extern __declspec(thread) uint32_t etMemContextS_2;

class ScopedPathingMemoryContext {
public:
    ScopedPathingMemoryContext() : savedContext(etMemContextS_2) { etMemContextS_2 = kPathing; }
    ~ScopedPathingMemoryContext() { etMemContextS_2 = savedContext; }

private:
    enum { kPathing = 74 };
    uint32_t savedContext;
};

class IPathBuilderTracker {
public:
    void Message(const char*, ...);
    void MessageWithPathingLocation(const BSPathingLocation&, const char*, ...);
};

class NullPathBuilderTracker : public IPathBuilderTracker {};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

void IPathBuilderTracker_Error(IPathBuilderTracker*, const char*, ...);

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    IPathBuilderTracker& GetPathBuilderTracker() const;

    struct OptionalStarts : BSTArrayHeapAllocator, BSTArrayBase {
        BSPathingStart& Back() const { return static_cast<BSPathingStart*>(data)[size - 1]; }
        void PopBack() {
            Back().~BSPathingStart();
            --size;
        }
    };

    uint32_t intrusiveRefCount;
    BSPathingStart start;
    float startParameters[4];
    BSPathingLocation destination;
    uint8_t destinationAndActorParameters[0x32];
    uint16_t searchFlags;
    uint8_t smoothingParameters[0x20];
    uint8_t traversalFlags;
    uint8_t avoidanceParameters[0x43];
    OptionalStarts optionalStarts;

    bool SnapDestinationToNavmesh() const {
        const unsigned int snapDestinationBit = 10;
        return ((searchFlags >> snapDestinationBit) & 1) != 0;
    }
};

class BSPathingSolution {
public:
    uint32_t intrusiveRefCount;
    uint8_t virtualPathStorage[0x7c];
    uint32_t virtualNodeCount;
    uint8_t detailedPathStorage[0x28];
    bool allowPartialPath;
};

class BSPathBuilder {
public:
    virtual ~BSPathBuilder();
    virtual bool BuildPath();

private:
    bool BuildHighLevelPath(const BSNavmeshInfo*, const BSNavmeshInfo*);
    bool BuildDetailedPath(uint32_t);

    static IPathBuilderTracker& GetTracker(const BSPathingRequest* pathRequest) {
        if (pathRequest) {
            return pathRequest->GetPathBuilderTracker();
        }
        return BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
    }

    BSPathingLocation origin;
    BSPathingRequest* request;
    BSPathingSolution* solution;
};

static_assert(sizeof(BSPathingLocation) == 0x30, "pathing location layout");
static_assert(sizeof(BSPathingStart) == 0x38, "optional path start layout");
static_assert(sizeof(FindTriangleForLocationTraversableFilter) == 0x18, "traversal filter layout");
static_assert(sizeof(FindTriangleForLocationWaterFilter) == 0x20, "water filter layout");

// src: PC_PDB_2019 0x142520750
bool BSPathBuilder::BuildPath() {
    ScopedPathingMemoryContext memoryContext;
    bool builtPath = false;

    if (request && solution) {
        origin.ClearTriangleData();
        request->destination.ClearTriangleData();

        const float maxDrop = 64.0f;
        const uint8_t originTraversalFlags = request->traversalFlags;
        const float originWaterHeight = BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->GetWaterHeight(origin);
        FindTriangleForLocationWaterFilter originFilter(originWaterHeight, originTraversalFlags, 0.0f, maxDrop);

        const uint8_t destinationTraversalFlags = request->traversalFlags;
        const float destinationWaterHeight = BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->GetWaterHeight(request->destination);
        FindTriangleForLocationWaterFilter destinationFilter(
            destinationWaterHeight, destinationTraversalFlags, 0.0f, maxDrop);

        if (solution->virtualNodeCount == 0) {
            const BSNavmeshInfo* originNavmesh = nullptr;
            const BSNavmeshInfo* destinationNavmesh = nullptr;

            GetTracker(request).Message("Building New Path");
            GetTracker(request).MessageWithPathingLocation(origin, "Request Origin: ");
            BSPathingRequest* destinationRequest = request;
            GetTracker(destinationRequest).MessageWithPathingLocation(
                destinationRequest->destination, "Request Destination: ");
            GetTracker(request).Message("Resolving Navmesh Infos");

            if (origin.ResolveNavMeshInfo(originFilter)) {
                originNavmesh = origin.GetBestNavMeshInfo();
            }
            while (!origin.HasNavMeshData() && request->optionalStarts.size > 0) {
                request->start.SetLocation(request->optionalStarts.Back());
                origin = request->optionalStarts.Back();
                if (request->optionalStarts.Back().facing.bits.mode == BSPathingLocation::kFaceAngle) {
                    BSPathingRequest* currentRequest = request;
                    currentRequest->start.facingAngle = currentRequest->optionalStarts.Back().facingAngle;
                    currentRequest->start.SetFacingMode(BSPathingLocation::kFaceAngle);
                }
                request->optionalStarts.PopBack();

                if (origin.ResolveNavMeshInfo(originFilter)) {
                    originNavmesh = origin.GetBestNavMeshInfo();
                }
            }

            if (request->SnapDestinationToNavmesh()) {
                FindTriangleForLocationTraversableFilter closestFilter(request->traversalFlags, 0.0f, maxDrop);
                request->destination.ResolveToClosestNavmeshAndTriangle(closestFilter);
            }
            if (request->destination.ResolveNavMeshInfo(destinationFilter)) {
                destinationNavmesh = request->destination.GetBestNavMeshInfo();
            }

            GetTracker(request).MessageWithPathingLocation(origin, "Request Origin: ");
            destinationRequest = request;
            GetTracker(destinationRequest).MessageWithPathingLocation(
                destinationRequest->destination, "Request Destination: ");

            builtPath = BuildHighLevelPath(originNavmesh, destinationNavmesh) && solution->virtualNodeCount > 1;
            if (!builtPath) {
                if (request) {
                    IPathBuilderTracker_Error(&request->GetPathBuilderTracker(), "Cannot build High-level path");
                } else {
                    IPathBuilderTracker_Error(&BSTSingletonImplicit<NullPathBuilderTracker>::QInstance(),
                                  "Cannot build High-level path");
                }
            }
        } else if (solution->virtualNodeCount > 1) {
            origin.ResolveNavMeshInfo(originFilter);
            request->destination.ResolveNavMeshInfo(destinationFilter);
            builtPath = true;
        } else {
            solution->allowPartialPath = false;
        }

        if (builtPath || solution->allowPartialPath) {
            GetTracker(request).Message("Building Detailed Path");
            const bool builtDetailedPath = BuildDetailedPath(0);
            builtPath = builtPath && builtDetailedPath;
        }
    }
    return builtPath;
}
}   // namespace ns_BSPathBuilder_BuildPath

// @f4 0x142525640
namespace ns_BSPathBuilder_CheckClosestEdgeToGoal {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator+=(const NiPoint3 &k) {
    x += k.x;
    y += k.y;
    z += k.z;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &k) {
    x -= k.x;
    y -= k.y;
    z -= k.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3(const NiPoint3 &rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
};
extern const NiPoint3 NiPoint3_ZERO_2, NiPoint3_INFINITY_POINT3;
class BSNavmeshInfo;
class BSPathingLocation {
public:
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  const void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation(const NiPoint3 &, const BSNavmeshInfo *, unsigned short);
  BSPathingLocation(const BSPathingLocation &);
  ~BSPathingLocation();
};
class BSPathingNode {
public:
  BSPathingLocation Location;
  void *spActionAtNode;
  NiPoint3 Tangent;
  ~BSPathingNode();
};
struct BSNavmeshEdgeLocation {
  const BSNavmeshInfo *meshInfo;
  unsigned short triangle;
  unsigned locationFlags;
  int edge;
  BSNavmeshEdgeLocation(const BSNavmeshEdgeLocation &v)
      : meshInfo(v.meshInfo), triangle(v.triangle),
        locationFlags(v.locationFlags), edge(v.edge) {}
};
template <class T> class BSScrapArray {
public:
  void *heap;
  T *data;
  size_t capacity;
  BSTArrayBase count;
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
class BSNavmesh {
public:
  void *methods;
  size_t references;
  NiPoint3 *Vertices;
  size_t vertexCapacity, vertexCount;
  BSNavmeshTriangle *Triangles;
};
class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  void *spActionAtNode;
};
struct BSPathingSolution {
  size_t referenceCount;
  unsigned capacity;
  union {
    BSVirtualPathingNode *heap;
    unsigned char local[2 * sizeof(BSVirtualPathingNode)];
  };
  const BSVirtualPathingNode &node(unsigned i) const {
    return (capacity >> 31
                ? reinterpret_cast<const BSVirtualPathingNode *>(local)
                : heap)[i];
  }
};
struct BSPathingGoal {
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
};
struct BSPathingRequest {
  void *methods;
  size_t referenceCount;
  char Start[56];
  BSPathingGoal Goal;
};
extern bool BSNavmeshInfo_GetNavMesh_BSNavmesh(const BSNavmeshInfo *, BSNavmesh *&);
extern bool BSNavmesh_GetEdgeVertices_u_short_int_NiPoint3_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *);
extern void BSNavmeshMath_ProjectPointOntoSegment_NiPoint3_NiPoint3_NiPoint3_NiPoint3(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          NiPoint3 &);
extern unsigned BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation(void *, BSPathingLocation);
class BSPathBuilder {
  void *interfaceTable;
  BSPathingLocation StartLocation;
  BSPathingRequest *spRequest;
  BSPathingSolution *spSolution;
  bool CheckClosestEdgeToGoal(unsigned,
                              const BSScrapArray<BSNavmeshEdgeLocation> &,
                              BSScrapArray<BSPathingNode> &);
};

// src: PC_PDB_2019 0x142525640
bool BSPathBuilder::CheckClosestEdgeToGoal(
    unsigned aiLastVirtualNodeIndex,
    const BSScrapArray<BSNavmeshEdgeLocation> &aEndEdges,
    BSScrapArray<BSPathingNode> &aEndNodes) {
  BSNavmeshEdgeLocation newClosestEdge = aEndEdges.data[0];
  NiPoint3 vert1(NiPoint3_ZERO_2), vert2(NiPoint3_ZERO_2);
  BSNavmesh *pmesh = 0;
  if (BSNavmeshInfo_GetNavMesh_BSNavmesh(newClosestEdge.meshInfo, pmesh)) {
    BSNavmesh_GetEdgeVertices_u_short_int_NiPoint3_NiPoint3(pmesh, newClosestEdge.triangle, newClosestEdge.edge, &vert1,
                  &vert2);
    NiPoint3 goalLoc(
        spSolution->node(aiLastVirtualNodeIndex).Location.Location);
    NiPoint3 pointOnEdge(NiPoint3_INFINITY_POINT3);
    BSNavmeshMath_ProjectPointOntoSegment_NiPoint3_NiPoint3_NiPoint3_NiPoint3(goalLoc, vert1, vert2, pointOnEdge);
    float dx = pointOnEdge.x - goalLoc.x;
    float dy = pointOnEdge.y - goalLoc.y;
    float radius = spRequest->Goal.fGoalRadius;
    if (!(dx * dx + dy * dy >= radius * radius) &&
        pointOnEdge.z - goalLoc.z > -64.0f &&
        !(pointOnEdge.z - goalLoc.z >= 180.0f)) {
      const BSNavmeshTriangle &tri = pmesh->Triangles[newClosestEdge.triangle];
      NiPoint3 center(pmesh->Vertices[tri.Vertices[0]]);
      center += pmesh->Vertices[tri.Vertices[1]];
      center += pmesh->Vertices[tri.Vertices[2]];
      center *= 0.333333f;
      center -= pointOnEdge;
      center *= 0.1f;
      pointOnEdge += center;
      BSPathingNode *node = aEndNodes.data;
      if (node) {
        unsigned count = aEndNodes.count.size;
        if (count) {
          size_t n = count;
          do {
            node->~BSPathingNode();
            ++node;
          } while (--n);
        }
        aEndNodes.count.size = 0;
      }
      BSPathingLocation location(pointOnEdge, newClosestEdge.meshInfo,
                                 newClosestEdge.triangle);
      BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation(&aEndNodes, location);
      return true;
    }
  }
  return false;
}
}   // namespace ns_BSPathBuilder_CheckClosestEdgeToGoal

// @f4 0x1425266f0
namespace ns_BSPathBuilder_FindClosestOpenEdge_BSPathingLocation_BSPathingLocation_bool {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}

    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    NiPoint3& operator+=(const NiPoint3& point) {
        x += point.x;
        y += point.y;
        z += point.z;
        return *this;
    }

    NiPoint3& operator*=(float scale) {
        x *= scale;
        y *= scale;
        z *= scale;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& point) const {
        NiPoint3 difference;
        difference.x = x - point.x;
        difference.y = y - point.y;
        difference.z = z - point.z;
        return difference;
    }

    NiPoint3 operator*(float scale) const {
        NiPoint3 product;
        product.x = x * scale;
        product.y = y * scale;
        product.z = z * scale;
        return product;
    }

    float SqrLength() const { return x * x + y * y + z * z; }

    float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO_2;

class BSNavmesh;
class BSNavmeshInfo;
class BSPathingCell;
class ScrapHeap;

extern void BSTArrayBase_ctor(BSTArrayBase* array);
extern void BSTArrayBase_dtor(BSTArrayBase* array);

template <class T>
class BSScrapArray {
public:
    BSScrapArray() {
        allocator.heap = nullptr;
        allocator.data = nullptr;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&array);
    }

    ~BSScrapArray() {
        if (allocator.data) {
            allocator.Deallocate();
            array.size = 0;
        }
        BSTArrayBase_dtor(&array);
    }

    unsigned int GetSize() const { return array.size; }
    const T& operator[](unsigned int index) const { return static_cast<T*>(allocator.data)[index]; }

private:
    BSScrapArrayAllocator allocator;
    BSTArrayBase array;
};

class BSPathingLocation {
public:
    BSPathingLocation(const NiPoint3& point, const BSNavmeshInfo* meshInfo, unsigned short triangleIndex);
    BSPathingLocation(const BSPathingLocation& location);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& location);

    bool GetNavMeshInfos(BSScrapArray<const BSNavmeshInfo*>& meshInfos) const;

    NiPoint3 position;
    const BSNavmeshInfo* navMeshInfo;
    void* navMeshInfos;
    BSPathingCell* cell;
    unsigned short triangleIndex;
    unsigned short flags;
};

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSNavmesh*& mesh) const;
};

struct BSNavmeshVertex : NiPoint3 {};

struct BSNavmeshTriangle {
    unsigned short vertexIndices[3];
    unsigned short adjacentTriangleIndices[3];
    uint32_t flags;
    uint64_t extra;
};

struct BSNavmeshEdgeVertices {
    const BSNavmeshVertex* first;
    const BSNavmeshVertex* second;
};

class BSNavmesh {
public:
    bool FindClosestOpenEdgeForLocation(const NiPoint3& point, float radius, unsigned short* triangleIndex,
                                        int* edgeIndex, bool searchBelow);
    BSNavmeshEdgeVertices GetEdgeVertices(unsigned short triangleIndex, int edgeIndex);

    NiPoint3 GetTriangleCenter(unsigned short triangleIndex) const {
        const BSNavmeshTriangle& triangle = triangles[triangleIndex];
        NiPoint3 center = vertices[triangle.vertexIndices[0]];
        center += vertices[triangle.vertexIndices[1]];
        center += vertices[triangle.vertexIndices[2]];
        center *= 0.333333f;
        return center;
    }

private:
    char base[0x10];
    BSNavmeshVertex* vertices;
    char vertexArrayState[0x10];
    BSNavmeshTriangle* triangles;
};

class BSNavmeshMath {
public:
    static bool Find2DIntersection(const NiPoint3& start, const NiPoint3& end, const NiPoint3& edgeStart,
                                   const NiPoint3& edgeEnd, NiPoint3* intersection);
};

class IPathBuilderTracker {
public:
    void MessageWithPathingLocation(const BSPathingLocation& location, const char* message, ...);
};

extern void IPathBuilderTracker_Error(IPathBuilderTracker* tracker, const char* message, ...);

class NullPathBuilderTracker : public IPathBuilderTracker {};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BSPathingRequest {
public:
    IPathBuilderTracker& GetPathBuilderTracker() const;

    char requestState[0x8c];
    float openEdgeSearchRadius;
};

class BSPathBuilder {
private:
    bool FindClosestOpenEdge(BSPathingLocation location, BSPathingLocation& result, bool searchBelow);

    IPathBuilderTracker& GetPathBuilderTracker() const {
        return request ? request->GetPathBuilderTracker() : BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
    }

    char builderState[0x38];
    BSPathingRequest* request;
};

// src: PC_PDB_2019 0x1425266f0
bool BSPathBuilder::FindClosestOpenEdge(BSPathingLocation location, BSPathingLocation& result, bool searchBelow) {
    GetPathBuilderTracker().MessageWithPathingLocation(location, "Finding the closest open edge to Location ");

    NiPoint3 closestPoint = NiPoint3_ZERO_2;
    float closestDistanceSquared = FLT_MAX;
    int closestMeshIndex = -1;
    unsigned short closestTriangleIndex = 0xffff;
    BSScrapArray<const BSNavmeshInfo*> meshInfos;
    location.GetNavMeshInfos(meshInfos);

    const unsigned int meshCount = meshInfos.GetSize();
    for (unsigned int meshIndex = 0; meshIndex < meshCount; meshIndex++) {
        BSNavmesh* mesh = nullptr;
        unsigned short triangleIndex;
        int edgeIndex;
        if (!meshInfos[meshIndex]->GetNavMesh(mesh) ||
            !mesh->FindClosestOpenEdgeForLocation(location.position, request->openEdgeSearchRadius,
                                                  &triangleIndex, &edgeIndex, searchBelow)) {
            continue;
        }

        const BSNavmeshEdgeVertices edge = mesh->GetEdgeVertices(triangleIndex, edgeIndex);
        const NiPoint3 center = mesh->GetTriangleCenter(triangleIndex);
        NiPoint3 point = center;
        if (BSNavmeshMath::Find2DIntersection(location.position, center, *edge.first, *edge.second, &point)) {
            point += (center - point) * 0.1f;
        }

        const float distanceSquared = (point - location.position).SqrLength();
        if (distanceSquared >= closestDistanceSquared) {
            continue;
        }
        closestTriangleIndex = triangleIndex;
        closestPoint = point;
        closestDistanceSquared = distanceSquared;
        closestMeshIndex = static_cast<int>(meshIndex);
    }

    if (closestMeshIndex == -1) {
        IPathBuilderTracker_Error(&GetPathBuilderTracker(), "Could not find any open edges nearby");
        return false;
    }

    result = BSPathingLocation(closestPoint, meshInfos[static_cast<unsigned int>(closestMeshIndex)], closestTriangleIndex);
    GetPathBuilderTracker().MessageWithPathingLocation(result, "Closest open edge is at ");
    return true;
}
}   // namespace ns_BSPathBuilder_FindClosestOpenEdge_BSPathingLocation_BSPathingLocation_bool

// @f4 0x1425270f0
namespace ns_BSPathBuilder_RunNavMeshSearch {
struct BSFastNavmeshEdgeHandle;
class BSNavmeshInfo;
class BSPathingAvoidNodeArray;
class BSTSmallArrayHeapAllocatorCore;
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  void Copy(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &p) const {
    NiPoint3 r(x - p.x, y - p.y, z - p.z);
    return r;
  }
  NiPoint3 operator*(float f) const {
    NiPoint3 r(x * f, y * f, z * f);
    return r;
  }
  float Length() const { return sqrtf(x * x + y * y + z * z); }
};
class BSNavmesh {
public:
  typedef NiPoint3 Vertex;
  struct Triangle {
    unsigned short vertices[3];
    char rest[18];
  };
  virtual ~BSNavmesh();
  virtual unsigned GetID() const;
  long refCount;
  const Vertex *pVertices;
  char pad18[16];
  const Triangle *pTriangles;
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *mesh;
  unsigned short triangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 position;
  unsigned __int64 Key() const {
    return static_cast<unsigned __int64>(mesh->GetID() << 16) | triangle;
  }
};
template <class T> class BSScrapArray;
extern void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(void *self);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore *self);
extern void BSTArrayBase_dtor(BSTArrayBase *self);
extern void BSTArray_dtor_NavMeshSearchClosePoint_3(void *self);

class BSPathingLockData {
public:
  virtual ~BSPathingLockData();
  long refCount;
};

class BSTSmallArrayHeapAllocatorCore {
public:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    void *heap;
    char stack[64];
  };
  void Deallocate() { BSTSmallArrayHeapAllocatorCore_Deallocate(this); }
};

struct NavmeshSearchHighLevelSolutionFilter {
  const BSScrapArray<const BSNavmeshInfo *> &rHighLevelSolution;
  struct NavmeshArray {
    char storage[272];
    ~NavmeshArray() { BSTArray_dtor_NavMeshSearchClosePoint_3(this); }
  } LockMeshes;
};
struct NavmeshSearchLedgeFilter {
  char pad;
};
struct NavmeshSearchDistFromCenterFilter {
  const NiPoint3 *rCenter;
  float fSqrRadius;
};
struct NavmeshSearchDoorFilter {
  BSPathingLockData *spActorLockData;
  bool bCanOpenDoors;
  bool IgnoreLocks;
  ~NavmeshSearchDoorFilter() {
    BSPathingLockData *p = spActorLockData;
    if (p && !_InterlockedDecrement(&p->refCount))
      delete p;
  }
};
struct NavmeshSearchBadNodeFilter {
  const BSScrapArray<BSFastNavmeshEdgeHandle> *rBadNodes;
  float fBadNodeCostMultiplier;
};
struct NavmeshSearchTriangleFlagFilter {
  BSTSmallArrayHeapAllocatorCore allocator;
  BSTArrayBase base;
  unsigned uiMustHaveFlags;
  unsigned uiCantHaveFlags;
  ~NavmeshSearchTriangleFlagFilter() {
    if (allocator.local || allocator.heap) {
      allocator.Deallocate();
      base.size = 0;
    }
    BSTArrayBase_dtor(&base);
  }
};
struct NavmeshSearchAvoidNodeFilter {
  BSPathingAvoidNodeArray *spAvoidNodes;
  ~NavmeshSearchAvoidNodeFilter() {
    if (spAvoidNodes)
      BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(spAvoidNodes);
  }
};
struct NavmeshSearchEdgeLengthFilter {
  float fMaxEdgeLength;
};
class BSPathingRequest;
struct INavmeshSearchFilterSet {
public:
  virtual ~INavmeshSearchFilterSet();
};
class BSNavmeshSearchFilters : public INavmeshSearchFilterSet {
public:
  BSNavmeshSearchFilters(
      const BSPathingRequest &arRequest,
      const BSScrapArray<const BSNavmeshInfo *> &arHighLevelSolution,
      const BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodes);
  NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;
  NavmeshSearchLedgeFilter LedgeFilter;
  NavmeshSearchDistFromCenterFilter DistFromCenterFilter;
  NavmeshSearchDoorFilter DoorFilter;
  NavmeshSearchBadNodeFilter BadNodeFilter;
  NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;
  NavmeshSearchAvoidNodeFilter AvoidNodeFilter;
  NavmeshSearchEdgeLengthFilter EdgeLengthFilter;
};

extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[], FindTriangleForLocationFilter_vftable[];
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, const void *, unsigned, unsigned);
class BSScrapArrayAllocator {
public:
  void *heap, *data;
  unsigned capacity;
  void Deallocate();
};
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
  struct Functor {
    void *vtable;
    BSScrapArrayAllocator *array;
  };

public:
  explicit BSScrapArray(unsigned n) {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, &f, n, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  unsigned GetSize() const { return size; }
  void append() {
    Functor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(f), capacity,
                     sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
  }
  T &back() { return static_cast<T *>(data)[size - 1]; }
};
class BSPathingLocation {
public:
  NiPoint3 point;
  char locationData[36];
};
struct OptionalStart {
  BSPathingLocation location;
  float costs[2];
};
class BSPathingRequest {
public:
  char request[0xdc];
  unsigned char traversal;
  char goalData[0x120 - 0xdd];
  OptionalStart *starts;
  size_t capacity;
  unsigned count;
};
struct FindTriangleForLocationFilter {
  void *vtable;
  ~FindTriangleForLocationFilter() { vtable = FindTriangleForLocationFilter_vftable; }
};
struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilter {
  char data[16];
  FindTriangleForLocationTraversableFilter(unsigned char, float, float);
};
class BSNavmeshSearch {
public:
  char openAndClosedNodes[432];
  BSNavmeshSearch();
  virtual ~BSNavmeshSearch();
};
class IPathBuilderTracker {
public:
  void Message(const char *, ...);
  void Warning(const char *, ...);
  void Error(const char *, ...);
};
extern IPathBuilderTracker &BSPathingRequest_GetPathBuilderTracker(BSPathingRequest *);
extern IPathBuilderTracker &BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
extern void IPathBuilderTracker_Message(IPathBuilderTracker *, const char *, ...);
extern void Warning(IPathBuilderTracker *, const char *, ...);
extern void Error(IPathBuilderTracker *, const char *, ...);
extern bool BSPathingLocation_GetNavMeshAndTriangle_BSNavmesh_u_short(const BSPathingLocation *, BSNavmesh *&,
                          unsigned short &);
extern bool BSPathingLocation_HasNavMeshData(const BSPathingLocation *);
extern bool BSPathingLocation_ForceResolveNavMeshInfo(BSPathingLocation *, FindTriangleForLocationFilter &);
extern bool BSNavmeshSearch_BuildNodePath(BSNavmeshSearch *, const BSFastNavmeshTriLocation &,
                          const BSFastNavmeshTriLocation &,
                          BSScrapArray<BSFastNavmeshTriLocation> &,
                          BSScrapArray<BSFastNavmeshEdgeHandle> &,
                          INavmeshSearchFilterSet &,
                          const BSScrapArray<BSFastNavmeshTriLocation> *);
class BSPathBuilder {
  void *vtable;
  BSPathingLocation StartLocation;
  BSPathingRequest *spRequest;
  IPathBuilderTracker *tracker() {
    return &(spRequest ? BSPathingRequest_GetPathBuilderTracker(spRequest) : BSTSingletonImplicit_NullPathBuilderTracker_QInstance());
  }
  bool RunNavMeshSearch(BSPathingLocation &, BSPathingLocation &,
                        const BSScrapArray<BSFastNavmeshEdgeHandle> &,
                        BSScrapArray<BSFastNavmeshTriLocation> &,
                        BSScrapArray<BSFastNavmeshEdgeHandle> &,
                        const BSScrapArray<const BSNavmeshInfo *> &);
};
// src: PC_PDB_2019 0x1425270f0
bool BSPathBuilder::RunNavMeshSearch(
    BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation,
    const BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodes,
    BSScrapArray<BSFastNavmeshTriLocation> &aNodes,
    BSScrapArray<BSFastNavmeshEdgeHandle> &aLinks,
    const BSScrapArray<const BSNavmeshInfo *> &arDetailedPathInfos) {
  BSFastNavmeshTriLocation startNode, goalNode;
  if (BSPathingLocation_GetNavMeshAndTriangle_BSNavmesh_u_short(&aStartLocation, startNode.mesh, startNode.triangle)) {
    startNode.position.Copy(aStartLocation.point);
    if (BSPathingLocation_GetNavMeshAndTriangle_BSNavmesh_u_short(&aGoalLocation, goalNode.mesh, goalNode.triangle)) {
      goalNode.position.Copy(aGoalLocation.point);
      tracker()->Message("Running A* search");
      IPathBuilderTracker *startTracker = tracker();
      IPathBuilderTracker_Message(startTracker, "Start triangle: 0x%08x, %u",
                    startNode.mesh->GetID(), startNode.triangle);
      IPathBuilderTracker *goalTracker = tracker();
      IPathBuilderTracker_Message(goalTracker, "Goal triangle: 0x%08x, %u",
                    goalNode.mesh->GetID(), goalNode.triangle);
      BSNavmeshSearchFilters standardFilters(*spRequest, arDetailedPathInfos,
                                             arBadNodes);
      BSNavmeshSearch navmeshSearch;
      BSScrapArray<BSFastNavmeshTriLocation> optionalStarts(spRequest->count);
      FindTriangleForLocationTraversableFilter filter(spRequest->traversal, 0,
                                                      64.0f);
      for (unsigned i = 0; i < spRequest->count; ++i) {
        if (BSPathingLocation_ForceResolveNavMeshInfo(&spRequest->starts[i].location, filter) &&
            BSPathingLocation_HasNavMeshData(&spRequest->starts[i].location)) {
          optionalStarts.append();
          BSPathingLocation_GetNavMeshAndTriangle_BSNavmesh_u_short(&spRequest->starts[i].location,
                        optionalStarts.back().mesh,
                        optionalStarts.back().triangle);
          optionalStarts.back().position.Copy(
              spRequest->starts[i].location.point);
        }
      }
      bool success = BSNavmeshSearch_BuildNodePath(&navmeshSearch, startNode, goalNode, aNodes,
                                   aLinks, standardFilters, &optionalStarts);
      if (success)
        tracker()->Message("A* search succeeded and returned %u triangles",
                           aNodes.GetSize());
      else
        tracker()->Warning("A* search failed and returned %u triangles",
                                 aNodes.GetSize());
      return success;
    }
    tracker()->Error(
        "A* search failed because the goal navmesh isn't loaded");
  } else {
    tracker()->Error(
        "A* search failed because the start navmesh isn't loaded");
  }
  return false;
}
}   // namespace ns_BSPathBuilder_RunNavMeshSearch
