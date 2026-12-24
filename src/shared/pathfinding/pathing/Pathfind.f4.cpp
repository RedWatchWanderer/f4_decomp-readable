// Functions of shared/pathfinding/pathing/Pathfind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <math.h>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <float.h>
#include <new>
#include "Setting.h"
#include "TESForm.h"
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "BSIntrusiveRefCounted.h"

// @f4 0x140768510
namespace ns_Pathing_GetSelectedDebugRef {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;     // 0x08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

class TESForm
{
public:
    virtual ~TESForm();
    uint32_t GetFormID() const { return formID; }

    char pad08[0x0C];
    uint32_t formID;                // 0x14
    char pad18[0x08];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    uint32_t uiHandle;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H
{
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

extern BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > Main_hDebugTextReference;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;

class Pathing
{
public:
    virtual unsigned int GetSelectedDebugRef() const;
};

// src: PC_PDB_2019 0x140768510
unsigned int Pathing::GetSelectedDebugRef() const
{
    unsigned int result = 0;
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(Main_hDebugTextReference, spRef);
    if (spRef && spRef != TESObjectREFR_pPlayerRefr)
        result = spRef->GetFormID();
    return result;
}
}   // namespace ns_Pathing_GetSelectedDebugRef

// @f4 0x140768b50
namespace ns_Pathing_FindClosestPointOnNavmesh_Pathfind_2 {
struct NiPoint3 {
    __forceinline NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class NiRefObject {
public:
    virtual void DeleteThis(uint32_t flags);

    __forceinline void DecRefCount() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis(1);
        }
    }

    volatile long refCount;
};

template<class T> struct NiPointer {
    __forceinline ~NiPointer() {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

struct PathQuery {
    NiPoint3 point;
    uint8_t unk0c[0x24];
};

void BSPathingLocation_ctor_BSPathingLocation_2(PathQuery* query, void* start, void* end);
bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(PathQuery* query, void* filter);
bool BSPathingLocation_GetNavMeshAndTriangle_BSPathingLocation(PathQuery* query, NiRefObject** result, uint32_t* extra);
void BSPathingLocation_dtor(PathQuery* query);

struct PathFinder {
    bool Pathing_FindClosestPointOnNavmesh_Pathfind_2(void* end, void* start, void* filter, NiPoint3* point);
};

// Finds a point on the path between start and end.
bool PathFinder::Pathing_FindClosestPointOnNavmesh_Pathfind_2(void* end, void* start, void* filter, NiPoint3* point) {
    bool found = false;
    PathQuery query;
    BSPathingLocation_ctor_BSPathingLocation_2(&query, start, end);
    if (BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(&query, filter)) {
        uint32_t extra;
        NiPointer<NiRefObject> result;
        result.object = 0;
        if (BSPathingLocation_GetNavMeshAndTriangle_BSPathingLocation(&query, &result.object, &extra)) {
            *point = query.point;
            found = true;
        }
    }
    BSPathingLocation_dtor(&query);
    return found;
}
}   // namespace ns_Pathing_FindClosestPointOnNavmesh_Pathfind_2

// @f4 0x140768f60
namespace ns_Pathing_FindClosePointViaNavMesh {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingRequest;

class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() throw() {}
  NiPoint3(float ax, float ay, float az) throw() : x(ax), y(ay), z(az) {}
  NiPoint3(const NiPoint3 &o) throw() : x(o.x), y(o.y), z(o.z) {}
  NiPoint3 &operator=(const NiPoint3 &o) throw() {
    x = o.x;
    y = o.y;
    z = o.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &o) const throw() {
    return NiPoint3(x - o.x, y - o.y, z - o.z);
  }
  NiPoint3 operator+(const NiPoint3 &o) const throw() {
    return NiPoint3(x + o.x, y + o.y, z + o.z);
  }
  NiPoint3 operator*(float s) const throw() {
    return NiPoint3(x * s, y * s, z * s);
  }
  NiPoint3 &operator+=(const NiPoint3 &o) throw() {
    x += o.x;
    y += o.y;
    z += o.z;
    return *this;
  }
  NiPoint3 &operator*=(float s) throw() {
    x *= s;
    y *= s;
    z *= s;
    return *this;
  }
  float SqrLength() const throw() { return x * x + y * y + z * z; }
  float Length() const throw() { return sqrtf(x * x + y * y + z * z); }
  __forceinline float Unitize() throw() {
    float length = Length();
    if (length > 1e-6f) {
      float inv = 1.0f / length;
      x *= inv;
      y *= inv;
      z *= inv;
    } else {
      x = 0.0f;
      y = 0.0f;
      z = 0.0f;
      length = 0.0f;
    }
    return length;
  }
};

extern BSNavmeshInfo *BSNavmesh_QNavmeshInfo(const class BSNavmesh *) throw();

class BSNavmesh {
public:
  virtual ~BSNavmesh() throw();
  void DeleteThis() throw() { delete this; }
  BSNavmeshInfo *QNavmeshInfo() const throw() { return BSNavmesh_QNavmeshInfo(this); }
  volatile long refCount;
  NiPoint3 *vertices;
  char pad[0x10];
  struct Triangle {
    uint16_t vertex[3];
    char rest[18];
  } *triangles;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() throw() : ptr(0) {}
  BSTSmartPointer(T *p) throw() : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~BSTSmartPointer() throw() {
    T *p = ptr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      p->DeleteThis();
  }
  T *operator->() const throw() { return ptr; }
  T &operator*() const throw() { return *ptr; }
  operator T *() const throw() { return ptr; }
};

struct BSFastNavmeshTriHandle {
  BSNavmesh *navmesh;
  unsigned short triangle;
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &rhs)
      : navmesh(rhs.navmesh), triangle(rhs.triangle) {}
  BSFastNavmeshTriHandle(BSNavmesh *m, unsigned short t)
      : navmesh(m), triangle(t) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 center;
  BSFastNavmeshTriLocation(BSNavmesh *p, unsigned short t, const NiPoint3 &pos)
      : BSFastNavmeshTriHandle(p, t), center(pos) {}
  BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation &o)
      : BSFastNavmeshTriHandle(o), center(o.center) {}
};
static_assert(sizeof(BSFastNavmeshTriLocation) == 32, "node stride");
struct BSFastNavmeshEdgeHandle {
  char edgeData[24];
};
struct FindTriangleForLocationFilter {
  virtual bool Accept() throw();
  ~FindTriangleForLocationFilter() throw() {}
  float distance;
  float height;
};

struct FindTriangleForLocationTraversableFilter;
extern void FindTriangleForLocationTraversableFilter_ctor(FindTriangleForLocationTraversableFilter *,
                          unsigned char, float, float) throw();

struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilter {
  FindTriangleForLocationTraversableFilter(unsigned char traversal, float a,
                                           float b) throw();
  unsigned char flags;
};

class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh;
  void *pNavMeshes;
  void *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;

  BSPathingLocation &operator=(const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
extern bool BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(BSPathingLocation *,
                          FindTriangleForLocationFilter &) throw();
extern bool BSPathingLocation_GetNavMeshAndTriangle_BSPathingLocation(const BSPathingLocation *,
                          BSTSmartPointer<BSNavmesh> &,
                          unsigned short &) throw();
class BSPathingRequest {
public:
  virtual ~BSPathingRequest() throw();
  long refCount;
  unsigned alignment;
  BSPathingLocation Start;
  char startSettings[24];
  BSPathingLocation Goal;
  char pathSettings[0xdc - 0x88];
  unsigned char traversal;
  char searchParameters[0x140 - 0xdd];
  void DeleteThis() throw() { delete this; }
};
class PathingRequestClosePoint : public BSPathingRequest {
public:
  char parameters[0x42];
  bool bUseGoal;
};
class BSScrapArrayAllocator {
public:
  void *heap;
  void *data;
  unsigned capacity;
  BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
  void Deallocate();
};
extern void BSTArrayBase_ctor(BSTArrayBase *);
extern void BSTArrayBase_dtor(BSTArrayBase *);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned);
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  explicit BSScrapArray(unsigned reserve) {
    BSTArrayBase_ctor(this);
    size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> f(this);
    BSTArrayBase_InitialReserve(this, f, reserve, sizeof(T));
  }
  ~BSScrapArray() {
    if (data) {
      Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &back() { return static_cast<T *>(data)[size - 1]; }
};
class NavMeshSearchClosePoint;
extern void NavMeshSearchClosePoint_ctor(NavMeshSearchClosePoint *);
extern void NavMeshSearchClosePoint_dtor(NavMeshSearchClosePoint *);
class NavMeshSearchClosePoint {
public:
  void *searchState[58];
  NavMeshSearchClosePoint() { NavMeshSearchClosePoint_ctor(this); }
  ~NavMeshSearchClosePoint() { NavMeshSearchClosePoint_dtor(this); }
  bool BuildNodePath(const BSTSmartPointer<PathingRequestClosePoint> &,
                     const BSFastNavmeshTriLocation &,
                     BSScrapArray<BSFastNavmeshTriLocation> &,
                     BSScrapArray<BSFastNavmeshEdgeHandle> &);
};
extern void BSNavmeshMath_RandomPointOnTriangle(const NiPoint3 &, const NiPoint3 &, const NiPoint3 &,
                          NiPoint3 &);
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned id) : previous(etMemContextS_2) { etMemContextS_2 = id; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
class Pathing {
public:
  bool
  FindClosePointViaNavMesh(const BSTSmartPointer<PathingRequestClosePoint> &,
                           NiPoint3 *);
};
// src: PC_PDB_2019 0x140768f60
bool Pathing::FindClosePointViaNavMesh(
    const BSTSmartPointer<PathingRequestClosePoint> &aspRequest,
    NiPoint3 *apRetPt) {
  MemoryContext ctx(71);
  FindTriangleForLocationTraversableFilter filter(aspRequest->traversal, 0.0f,
                                                  64.0f);
  if (!BSPathingLocation_ResolveToClosestNavmeshAndTriangle_FindTriangleForLocationFilter(&aspRequest->Start, filter))
    return false;
  BSTSmartPointer<BSNavmesh> spNavMesh;
  unsigned short stri = 0xffff;
  if (!BSPathingLocation_GetNavMeshAndTriangle_BSPathingLocation(&aspRequest->Start, spNavMesh, stri))
    return false;
  BSFastNavmeshTriLocation startNode(spNavMesh.ptr, stri,
                                     aspRequest->Start.Location);
  NavMeshSearchClosePoint closePointSearch;
  BSScrapArray<BSFastNavmeshTriLocation> nodes(32);
  BSScrapArray<BSFastNavmeshEdgeHandle> links(32);
  if (!closePointSearch.BuildNodePath(aspRequest, startNode, nodes, links))
    return false;
  if (aspRequest->bUseGoal) {
    if ((aspRequest->Goal.uiFlags & 2u) <= 0)
      *apRetPt = aspRequest->Goal.Location;
  } else {
    BSFastNavmeshTriLocation endNode = nodes.back();
    BSNavmesh::Triangle &tri = endNode.navmesh->triangles[endNode.triangle];
    NiPoint3 verts[3] = {endNode.navmesh->vertices[tri.vertex[0]],
                         endNode.navmesh->vertices[tri.vertex[1]],
                         endNode.navmesh->vertices[tri.vertex[2]]};
    BSNavmeshMath_RandomPointOnTriangle(verts[0], verts[1], verts[2], *apRetPt);
  }
  return true;
}
}   // namespace ns_Pathing_FindClosePointViaNavMesh

// @f4 0x14076ab60
namespace ns_Pathing_BuildTeleportDoorPath {
class BSPathingLocation {
public:
    NiPoint3 position;
};

namespace BSPathing {
enum TELEPORT_DOOR_PATH_RESTRICTION : int;
enum DOOR_LOCK_DISPOSITION : int;
}
class BSPathingLockData;

enum MEM_CONTEXT { kPathingContext = 0x4a };
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }
private:
    MEM_CONTEXT previous;
};

// BSTArrayBase::SetAllocSize is not yet declared by the shared header.
extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase&, const BSTArrayBase::IAllocatorFunctor&, unsigned, unsigned, unsigned);

template <class T> class BSTArray {
public:
    bool SetAllocSize(unsigned count) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        return BSTArrayBase_SetAllocSize(array, functor, allocator.capacity, count, sizeof(T));
    }

private:
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

class TESObjectREFR;
struct TeleportLink {
    TESObjectREFR* door;
    NiPoint3 position;
};

class TeleportPath {
public:
    void Clear();
    BSTArray<TeleportLink> departures;
    BSTArray<TeleportLink> arrivals;
    NiPoint3 start;
    NiPoint3 goal;
};

class TeleportDoorSearch {
public:
    TeleportDoorSearch();
    virtual ~TeleportDoorSearch();
    bool BuildNodePath(const BSPathingLocation&, const BSPathingLocation&, TeleportPath*,
                       BSPathing::TELEPORT_DOOR_PATH_RESTRICTION, float, BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION);
private:
    unsigned char searchState[0x1c8];
};

class Pathing {
public:
    bool BuildTeleportDoorPath(const BSPathingLocation&, const BSPathingLocation&, TeleportPath*,
                               BSPathing::TELEPORT_DOOR_PATH_RESTRICTION, float, BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION);
};

// src: PC_PDB_2019 0x14076ab60
bool Pathing::BuildTeleportDoorPath(const BSPathingLocation& start, const BSPathingLocation& goal, TeleportPath* path,
                                    BSPathing::TELEPORT_DOOR_PATH_RESTRICTION restriction, float maxDistance,
                                    BSPathingLockData* locks, BSPathing::DOOR_LOCK_DISPOSITION lockDisposition) {
    AutoMemContext context(kPathingContext);
    TeleportDoorSearch search;
    path->Clear();
    path->departures.SetAllocSize(10);
    path->arrivals.SetAllocSize(10);
    if (search.BuildNodePath(start, goal, path, restriction, maxDistance, locks, lockDisposition)) {
        path->start = start.position;
        path->goal = goal.position;
        return true;
    }
    return false;
}
}   // namespace ns_Pathing_BuildTeleportDoorPath

// @f4 0x14076aea0
namespace ns_Pathing_BuildLowPath {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();
    long refCount;

    void Delete() throw() { DeleteThis(); }
    void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
    void DecRefCount() throw()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            Delete();
    }
};

class NiAVObject;

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle {
public:
    unsigned handle;
};

template <class T, class Handle>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& o) { handle = o.handle; }
    bool operator==(const BSPointerHandle& o) const { return handle == o.handle; }
};

class TESForm { public: virtual ~TESForm(); char record[0x18]; };
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > RefHandle;
template <class T>
class NiPointer {
public:
    T* ptr;
    NiPointer() throw() : ptr(0) {}
    NiPointer(const NiPointer& o) throw() : ptr(o.ptr)
    {
        if (ptr)
            ptr->IncRefCount();
    }
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->DecRefCount();
    }
    void Set(T* value) throw()
    {
        T* old = ptr;
        if (old != value) {
            if (value)
                value->IncRefCount();
            ptr = value;
            if (old)
                old->DecRefCount();
        }
    }
};

// One slot of the handle manager's table.
struct HandleEntry {
    unsigned state;
    BSHandleRefObject* object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
    {
        unsigned value = aHandle.handle;
        if (!value) {
            spSmartPointerOut.Set(0);
        } else {
            unsigned index = value & 0x1fffff;
            HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
            spSmartPointerOut.Set(static_cast<T*>(entry.object));
            if (!(entry.state & 0x4000000) || ((entry.state ^ value) & 0x3e00000) != 0 ||
                (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) != index) {
                spSmartPointerOut.Set(0);
            }
        }
        return spSmartPointerOut.ptr != 0;
    }
};

class DoorPointer : public NiPointer<TESObjectREFR> {
public:
    DoorPointer(const RefHandle& door) {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(door, *this);
    }
};
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& location) : x(location.x), y(location.y), z(location.z) {}
};
class TESWorldSpace;
class TESObjectCELL;
class BSPathingCell {};
class PathingCell : public BSPathingCell {
public:
    TESWorldSpace* GetWorldSpace() const;
    TESObjectCELL* GetInteriorCell() const;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer { public: T* ptr; };
typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> CellPtr;
class BSNavmeshInfo {
public:
    char connectivity[0x50];
    CellPtr spCell;
};
struct FindTriangleForLocationFilter {
    void* table;
    float minDelta, maxDelta;
};
extern char FindTriangleForLocationFilterCheckDeltaZ_vftable[], FindTriangleForLocationFilter_vftable[];
class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    CellPtr spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    BSPathingLocation(const NiPoint3&, const CellPtr&);
    ~BSPathingLocation();
    const BSNavmeshInfo* GetNavmesh() const { return pNavMesh; }
    const CellPtr& GetCell() const;
    bool ResolveNavMeshInfo();
    bool ResolveToClosestNavmeshAndTriangle(FindTriangleForLocationFilter&);
    const BSNavmeshInfo* GetBestNavMeshInfo() const;
    void SetNavMeshInfo(const BSNavmeshInfo*);
    void SetTriangleIndex(unsigned short);
};
class PathingDoor {
public:
    RefHandle QDoor() const;
};
class DoorTeleportData;
extern DoorTeleportData* TESObjectREFR_GetTeleport(const TESObjectREFR*);
extern const NiPoint3& DoorTeleportData_GetTeleportPosition(DoorTeleportData*);
struct ParentSpaceNode {
    bool bIsWorldSpace;
    TESWorldSpace* pWorldSpace;
    TESObjectCELL* pCell;
    ParentSpaceNode(bool worldSpace, TESObjectCELL* cell, TESWorldSpace* world)
        : bIsWorldSpace(worldSpace), pWorldSpace(world), pCell(cell) {}
};
struct TeleportLink {
    TESObjectREFR* pPathNodeDoor;
    NiPoint3 m_kDestinationPosition;
    TeleportLink(TESObjectREFR* door, const NiPoint3& position)
        : pPathNodeDoor(door), m_kDestinationPosition(position) {}
};
extern char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[];
template <class T> class PathArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    __forceinline void append(const T& value) {
        struct Functor { void* table; BSTArrayHeapAllocator* heap; };
        Functor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
        unsigned index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.table = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != ~0u)
            new (static_cast<T*>(data) + index) T(value);
    }
};
class TeleportPath {
public:
    PathArray<ParentSpaceNode> Spaces;
    PathArray<TeleportLink> Doors;
    NiPoint3 Start, End;
    bool bWorldMapOnly;
};
template <class T> struct ScrapArray : BSScrapArrayAllocator, BSTArrayBase {
    T& operator[](unsigned i) const { return static_cast<T*>(data)[i]; }
};
extern void BSTArray_dtor_TESScriptFunctions(ScrapArray<PathingDoor*>*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
struct BSScrapNavmeshInfoPath {
    ScrapArray<const BSNavmeshInfo*> meshes;
    ScrapArray<PathingDoor*> doors;
    BSScrapNavmeshInfoPath();
    ~BSScrapNavmeshInfoPath() {
        BSTArray_dtor_TESScriptFunctions(&doors);
        if (meshes.data) {
            meshes.Deallocate();
            meshes.size = 0;
        }
        BSTArrayBase_dtor(&meshes);
    }
};
class BSPathingLockData;
class BSPathing {
public:
    enum DOOR_LOCK_DISPOSITION { kDefaultLockDisposition };
    bool BuildNavmeshInfoPathUsingPrecomputedPaths(BSPathingLockData* apActorLockData, const NiPoint3& arStartLocation,
    const BSNavmeshInfo* apStartMesh, const NiPoint3& arGoalLocation, const BSNavmeshInfo* apGoalMesh,
    BSScrapNavmeshInfoPath& arOutNavmeshInfoPath, BSPathing::DOOR_LOCK_DISPOSITION aeDoorLockDisposition);
};

class TeleportDoorSearch {
public:
    unsigned __int64 searchState[(0x1d0-8)/8];
    TeleportDoorSearch();
    virtual ~TeleportDoorSearch();
};
extern bool TeleportDoorSearch_BuildNodePath(TeleportDoorSearch*, const BSPathingLocation&, const BSPathingLocation&,
    TeleportPath*, int, float, BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION);
class Pathing : public BSPathing {
public:
    bool BuildLowPath(BSPathingLocation& aOrigin, BSPathingLocation& aDestination, TeleportPath* apRetPath,
        BSPathingLockData* apActorLockData, DOOR_LOCK_DISPOSITION aeDoorLockDisp, bool abRunTeleportSearchIfNoNavmeshPath);
};

// src: PC_PDB_2019 0x14076aea0
bool Pathing::BuildLowPath(BSPathingLocation& aOrigin, BSPathingLocation& aDestination, TeleportPath* apRetPath,
    BSPathingLockData* apActorLockData, DOOR_LOCK_DISPOSITION aeDoorLockDisp, bool abRunTeleportSearchIfNoNavmeshPath) {
    bool found = false;
    if (aOrigin.ResolveNavMeshInfo() && aDestination.ResolveNavMeshInfo()) {
        if (aDestination.usTriangle == 0xffff) {
            BSPathingLocation scraplocation(aDestination.Location, aDestination.GetCell());
            FindTriangleForLocationFilter filter = {FindTriangleForLocationFilterCheckDeltaZ_vftable, FLT_MAX, FLT_MAX};
            if (scraplocation.ResolveToClosestNavmeshAndTriangle(filter)) {
                aDestination.SetNavMeshInfo(scraplocation.GetBestNavMeshInfo());
                aDestination.SetTriangleIndex(scraplocation.usTriangle);
                aDestination.Location.x = scraplocation.Location.x;
                aDestination.Location.y = scraplocation.Location.y;
                aDestination.Location.z = scraplocation.Location.z;
            }
            filter.table = FindTriangleForLocationFilter_vftable;
        }
        BSScrapNavmeshInfoPath infoPath;
        found = BuildNavmeshInfoPathUsingPrecomputedPaths(apActorLockData, aOrigin.Location, aOrigin.GetNavmesh(),
            aDestination.Location, aDestination.GetNavmesh(), infoPath, aeDoorLockDisp);
        if (found) {
            PathingCell* cell = static_cast<PathingCell*>(infoPath.meshes[0]->spCell.ptr);
            ParentSpaceNode space(cell->GetWorldSpace() != 0, cell->GetInteriorCell(), cell->GetWorldSpace());
            apRetPath->Spaces.append(space);
            for (unsigned i = 0; i < infoPath.doors.size; ++i) {
                if (infoPath.doors[i]) {
                    DoorPointer spdoor(infoPath.doors[i]->QDoor());
                    TeleportLink link(spdoor.ptr, DoorTeleportData_GetTeleportPosition(TESObjectREFR_GetTeleport(spdoor.ptr)));
                    apRetPath->Doors.append(link);
                    PathingCell* cell = static_cast<PathingCell*>(infoPath.meshes[i + 1]->spCell.ptr);
                    ParentSpaceNode nextSpace(cell->GetWorldSpace() != 0, cell->GetInteriorCell(), cell->GetWorldSpace());
                    apRetPath->Spaces.append(nextSpace);
                }
            }
            apRetPath->Start = aOrigin.Location;
            apRetPath->End = aDestination.Location;
        }
    }
    if (!found && abRunTeleportSearchIfNoNavmeshPath) {
        TeleportDoorSearch teleSearch;
        found = TeleportDoorSearch_BuildNodePath(&teleSearch, aOrigin, aDestination, apRetPath, 0, 0.0f, apActorLockData, aeDoorLockDisp);
    }
    return found;
}
}   // namespace ns_Pathing_BuildLowPath

// @f4 0x14076b7e0
namespace ns_Pathing_ComputeLowPathDistance {
class BSPathingLocation;
class BSPathingLockData;

namespace BSPathing {
	enum DOOR_LOCK_DISPOSITION { DOOR_LOCK_DISPOSITION_0, DOOR_LOCK_DISPOSITION_1 };
}

class TeleportPath {
public:
	TeleportPath() throw();
	~TeleportPath() throw();
	float ComputeLength() throw();
	char data[0x50];
};

class Pathing {
public:
	bool BuildLowPath(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation, TeleportPath* apPath, BSPathingLockData* apLockData, BSPathing::DOOR_LOCK_DISPOSITION aeDisposition, bool abFlag);
	bool ComputeLowPathDistance(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation, float* apReturnDistance);
};

// src: PC_PDB_2019 0x14076b7e0
bool Pathing::ComputeLowPathDistance(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation, float* apReturnDistance)
{
	TeleportPath tp;
	bool result;
	if (BuildLowPath(aStartLocation, aGoalLocation, &tp, 0, BSPathing::DOOR_LOCK_DISPOSITION_1, true)) {
		*apReturnDistance = tp.ComputeLength();
		result = true;
	} else {
		*apReturnDistance = 0.0f;
		result = false;
	}
	return result;
}
}   // namespace ns_Pathing_ComputeLowPathDistance

// @f4 0x14076bfd0
namespace ns_Pathing_GetPathingCell_Pathfind {
// Files the allocations of a scope under one memory context.
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSPathingCell {
public:
    unsigned char unknown0[0x10];
    unsigned int uiWorldSpaceID;   // 0x10: 0 for an interior
    int iCellKey;                  // 0x14
};

// Which pathing cell: the worldspace and the cell's key in it.
struct PathingCellInfo {
    unsigned int uiWorldSpaceID;
    int iCellKey;
};

class TESWorldSpace {
public:
    static int GetKeyForWorldCoord(const NiPoint3& aCoord);
};

class BSPathing {
public:
    virtual ~BSPathing();

    unsigned char unknown8[0x30];
};

class BSPathingCellManager {
public:
    virtual bool GetPathingCell(const NiPoint3& aLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspHintCell,
                                BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell) = 0;
};

class Pathing : public BSPathing, public BSPathingCellManager {
public:
    virtual bool GetPathingCell(const NiPoint3& aLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspHintCell,
                                BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
    bool GetPathingCell(const PathingCellInfo& aCellInfo, BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell);
};

// src: PC_PDB_2019 0x14076bfd0
// The pathing cell at aLocation, in the hint cell's worldspace (or the hint cell itself for an interior), under memory
// context 71.
bool Pathing::GetPathingCell(const NiPoint3& aLocation, const BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspHintCell,
                             BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount>& aspRetCell)
{
    MemoryContextScope kContext(71);
    BSPathingCell* pHintCell = aspHintCell.pPtr;
    if (pHintCell)
    {
        PathingCellInfo newCellInfo = {};
        newCellInfo.uiWorldSpaceID = aspHintCell.pPtr->uiWorldSpaceID;
        newCellInfo.iCellKey = aspHintCell.pPtr->uiWorldSpaceID ? TESWorldSpace::GetKeyForWorldCoord(aLocation) : aspHintCell.pPtr->iCellKey;
        return GetPathingCell(newCellInfo, aspRetCell);
    }
    return false;
}
}   // namespace ns_Pathing_GetPathingCell_Pathfind

// @f4 0x14076d890
namespace ns_BSTObjectArena_Add_Pathfind {
class BSIntrusiveRefCounted {
public:
    volatile long uiRefCount;
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();

    BSIntrusiveRefCounted refCount;     // 0x08
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->refCount.uiRefCount); }

    template <class T>
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->refCount.uiRefCount) == 0)
            delete apObject;
    }
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }

    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager::Acquire(arOther.pPtr);
    }

    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            RefManager::Release(object);
    }

    T* pPtr;
};

struct BSTObjectArenaScrapAlloc {
    void* pAllocator;
};

template <class T, class Allocator, unsigned int PageSize>
class BSTObjectArena : public Allocator {
public:
    struct Page;

    template <class P0>
    unsigned int Add(P0 aP0);

private:
    void* Reserve();

public:
    Page* pHead;            // 0x08
    Page** ppTail;          // 0x10
    Page* pCurr;            // 0x18
    Page* pAvail;           // 0x20
    char* pCurrAddPos;      // 0x28
    char* pCurrHeadPos;     // 0x30
    unsigned int Size;      // 0x38
};

// src: PC_PDB_2019 0x14076d890
template <>
template <>
unsigned int BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32>::Add<BSTSmartPointer<NavMesh> >(BSTSmartPointer<NavMesh> aP0)
{
    void* memory = Reserve();
    if (memory)
        new (memory) BSTSmartPointer<BSNavmesh>(aP0);
    return Size - 1;
}
}   // namespace ns_BSTObjectArena_Add_Pathfind

// @f4 0x14076df00
namespace ns_BSTArray_ConstructItems_u_int_u_int_PathingCoverLocation {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

class BSNavmeshInfo;
class BSPathingCell;
template <class T, class A> class BSTArray;

class BSPathingLocation {
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    BSPathingLocation(const BSPathingLocation&);
};

class PathingCoverLocation : public BSPathingLocation {
public:
    virtual ~PathingCoverLocation();
    NiPoint3 LeftVertex, RightVertex, EdgeDirection;
    unsigned char cCoverHeight;
    bool bStandCover, bHigherThanCrouch, bLeftEdgeOpen, bRightEdgeOpen;
    unsigned char cEdge, cState;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    unsigned capacity;
};

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template <class P>
    void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template <> template <>
// src: PC_PDB_2019 0x14076df00
void BSTArray<PathingCoverLocation, BSScrapArrayAllocator>::ConstructItems<const PathingCoverLocation&>(unsigned aiStartIndex, unsigned aiCount, const PathingCoverLocation& aP0)
{
    PathingCoverLocation* next = static_cast<PathingCoverLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) PathingCoverLocation(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_PathingCoverLocation

// @f4 0x140770770
namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_Pathfind {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh {
    virtual ~BSNavmesh();
    volatile long refCount;
};

struct BSNavmeshBounds {
    NiPoint3 minPt;
    NiPoint3 maxPt;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds();
    ~BSNavmeshBounds();
};

struct BSNavmeshInfo {
    uint32_t NavMeshID;
    NiPoint3 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap {
    virtual void vf0();
    virtual void vf1();
    virtual const BSNavmeshInfo* GetNavmeshInfo(uint32_t id);
};

struct BSPathing;
struct Functor;

extern "C" {
extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

int FetchConnectedNavmeshPtrFunctor_operator_call_Pathfind_2(Functor* functor, const BSNavmeshInfo* info);
void BSNavmeshBounds_ctor(BSNavmeshBounds* bounds);
void BSNavmeshBounds_dtor(BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetBounds(const BSNavmeshInfo* info, BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(const BSNavmeshInfo* info, BSNavmesh** outMesh);
bool BSNavmesh_GetBounds(const BSNavmesh* mesh, NiPoint3* outMin, NiPoint3* outMax);
bool BSPathing_DoAABBsOverlap(BSPathing* pathing, const NiPoint3* minA, const NiPoint3* maxA, const NiPoint3* minB, const NiPoint3* maxB);
}

inline BSNavmeshBounds::BSNavmeshBounds() {
    BSNavmeshBounds_ctor(this);
}

inline BSNavmeshBounds::~BSNavmeshBounds() {
    BSNavmeshBounds_dtor(this);
}

struct NavmeshSmartPtr {
    BSNavmesh* ptr;

    NavmeshSmartPtr() : ptr(0) {}
    ~NavmeshSmartPtr() {
        BSNavmesh* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x140770770
bool ForEachConnectedNavmeshWithinRadiusRecursive(
    const BSNavmeshInfo* apNavmeshInfo,
    const NiPoint3& arAABBMin,
    const NiPoint3& arAABBMax,
    Functor& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FetchConnectedNavmeshPtrFunctor_operator_call_Pathfind_2(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap* pMap = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            const BSNavmeshInfo* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds bounds;
                if (BSNavmeshInfo_GetBounds(pAdj, &bounds)) {
                    if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr spmesh;
                    if (BSNavmeshInfo_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(pAdj, &spmesh.ptr)) {
                        NiPoint3 boundsMin;
                        NiPoint3 boundsMax;
                        if (BSNavmesh_GetBounds(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_Pathfind

// @f4 0x1407709c0
namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_Pathfind_2 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh {
    virtual ~BSNavmesh();
    volatile long refCount;
};

struct BSNavmeshBounds {
    NiPoint3 minPt;
    NiPoint3 maxPt;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds();
    ~BSNavmeshBounds();
};

struct BSNavmeshInfo {
    uint32_t NavMeshID;
    NiPoint3 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap {
    virtual void vf0();
    virtual void vf1();
    virtual const BSNavmeshInfo* GetNavmeshInfo(uint32_t id);
};

struct BSPathing;
struct Functor;

extern "C" {
extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

int FetchConnectedNavmeshPtrFunctor_operator_call_Pathfind_3(Functor* functor, const BSNavmeshInfo* info);
void BSNavmeshBounds_ctor(BSNavmeshBounds* bounds);
void BSNavmeshBounds_dtor(BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetBounds(const BSNavmeshInfo* info, BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(const BSNavmeshInfo* info, BSNavmesh** outMesh);
bool BSNavmesh_GetBounds(const BSNavmesh* mesh, NiPoint3* outMin, NiPoint3* outMax);
bool BSPathing_DoAABBsOverlap(BSPathing* pathing, const NiPoint3* minA, const NiPoint3* maxA, const NiPoint3* minB, const NiPoint3* maxB);
}

inline BSNavmeshBounds::BSNavmeshBounds() {
    BSNavmeshBounds_ctor(this);
}

inline BSNavmeshBounds::~BSNavmeshBounds() {
    BSNavmeshBounds_dtor(this);
}

struct NavmeshSmartPtr {
    BSNavmesh* ptr;

    NavmeshSmartPtr() : ptr(0) {}
    ~NavmeshSmartPtr() {
        BSNavmesh* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x1407709c0
bool ForEachConnectedNavmeshWithinRadiusRecursive(
    const BSNavmeshInfo* apNavmeshInfo,
    const NiPoint3& arAABBMin,
    const NiPoint3& arAABBMax,
    Functor& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FetchConnectedNavmeshPtrFunctor_operator_call_Pathfind_3(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap* pMap = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            const BSNavmeshInfo* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds bounds;
                if (BSNavmeshInfo_GetBounds(pAdj, &bounds)) {
                    if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr spmesh;
                    if (BSNavmeshInfo_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(pAdj, &spmesh.ptr)) {
                        NiPoint3 boundsMin;
                        NiPoint3 boundsMax;
                        if (BSNavmesh_GetBounds(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_Pathfind_2

// @f4 0x140770c10
namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_Pathfind_3 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh {
    virtual ~BSNavmesh();
    volatile long refCount;
};

struct BSNavmeshBounds {
    NiPoint3 minPt;
    NiPoint3 maxPt;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds();
    ~BSNavmeshBounds();
};

struct BSNavmeshInfo {
    uint32_t NavMeshID;
    NiPoint3 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap {
    virtual void vf0();
    virtual void vf1();
    virtual const BSNavmeshInfo* GetNavmeshInfo(uint32_t id);
};

struct BSPathing;
struct Functor;

extern "C" {
extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

int FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator_operator_call(Functor* functor, const BSNavmeshInfo* info);
void BSNavmeshBounds_ctor(BSNavmeshBounds* bounds);
void BSNavmeshBounds_dtor(BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetBounds(const BSNavmeshInfo* info, BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(const BSNavmeshInfo* info, BSNavmesh** outMesh);
bool BSNavmesh_GetBounds(const BSNavmesh* mesh, NiPoint3* outMin, NiPoint3* outMax);
bool BSPathing_DoAABBsOverlap(BSPathing* pathing, const NiPoint3* minA, const NiPoint3* maxA, const NiPoint3* minB, const NiPoint3* maxB);
}

inline BSNavmeshBounds::BSNavmeshBounds() {
    BSNavmeshBounds_ctor(this);
}

inline BSNavmeshBounds::~BSNavmeshBounds() {
    BSNavmeshBounds_dtor(this);
}

struct NavmeshSmartPtr {
    BSNavmesh* ptr;

    NavmeshSmartPtr() : ptr(0) {}
    ~NavmeshSmartPtr() {
        BSNavmesh* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x140770c10
bool ForEachConnectedNavmeshWithinRadiusRecursive(
    const BSNavmeshInfo* apNavmeshInfo,
    const NiPoint3& arAABBMin,
    const NiPoint3& arAABBMax,
    Functor& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FetchConnectedNavmeshinfoFunctor_BSScrapArrayAllocator_operator_call(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap* pMap = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            const BSNavmeshInfo* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds bounds;
                if (BSNavmeshInfo_GetBounds(pAdj, &bounds)) {
                    if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr spmesh;
                    if (BSNavmeshInfo_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(pAdj, &spmesh.ptr)) {
                        NiPoint3 boundsMin;
                        NiPoint3 boundsMax;
                        if (BSNavmesh_GetBounds(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_Pathfind_3

// @f4 0x140770e60
namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_Pathfind_4 {
class NiPoint3 {
public:
    float x;
    float y;
    float z;
};

struct BSNavmesh {
    virtual ~BSNavmesh();
    volatile long refCount;
};

struct BSNavmeshBounds {
    NiPoint3 minPt;
    NiPoint3 maxPt;
    uint64_t f18;
    uint64_t f20;
    uint32_t f28;
    uint32_t pad2c;

    BSNavmeshBounds();
    ~BSNavmeshBounds();
};

struct BSNavmeshInfo {
    uint32_t NavMeshID;
    NiPoint3 ApproxLocation;
    void* pConnectedDoorsA;
    uint32_t* pAdjacentMeshesA;
    BSTArrayHeapAllocator AdjacentDynamicMeshesAlloc;
    BSTArrayBase AdjacentDynamicMeshesBase;
    uint32_t pad34;
    uint16_t usConnectedDoorCount;
    uint16_t usAdjacentMeshCount;

    uint16_t GetAdjacentMeshCount() const {
        return (uint16_t)(usAdjacentMeshCount + (uint16_t)AdjacentDynamicMeshesBase.size);
    }

    uint32_t GetAdjacentMeshID(uint16_t idx) const {
        uint32_t id = 0;
        if (idx < usAdjacentMeshCount) {
            if (pAdjacentMeshesA) {
                id = pAdjacentMeshesA[idx];
            }
        } else {
            uint16_t dynIdx = (uint16_t)(idx - usAdjacentMeshCount);
            if (dynIdx < AdjacentDynamicMeshesBase.size) {
                id = static_cast<uint32_t*>(AdjacentDynamicMeshesAlloc.data)[dynIdx];
            }
        }
        return id;
    }
};

struct BSNavmeshInfoMap {
    virtual void vf0();
    virtual void vf1();
    virtual const BSNavmeshInfo* GetNavmeshInfo(uint32_t id);
};

struct BSPathing;
struct Functor;

extern "C" {
extern BSNavmeshInfoMap* BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

int FetchConnectedNavmeshinfoFunctor_BSTArrayHeapAllocator_operator_call(Functor* functor, const BSNavmeshInfo* info);
void BSNavmeshBounds_ctor(BSNavmeshBounds* bounds);
void BSNavmeshBounds_dtor(BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetBounds(const BSNavmeshInfo* info, BSNavmeshBounds* bounds);
bool BSNavmeshInfo_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(const BSNavmeshInfo* info, BSNavmesh** outMesh);
bool BSNavmesh_GetBounds(const BSNavmesh* mesh, NiPoint3* outMin, NiPoint3* outMax);
bool BSPathing_DoAABBsOverlap(BSPathing* pathing, const NiPoint3* minA, const NiPoint3* maxA, const NiPoint3* minB, const NiPoint3* maxB);
}

inline BSNavmeshBounds::BSNavmeshBounds() {
    BSNavmeshBounds_ctor(this);
}

inline BSNavmeshBounds::~BSNavmeshBounds() {
    BSNavmeshBounds_dtor(this);
}

struct NavmeshSmartPtr {
    BSNavmesh* ptr;

    NavmeshSmartPtr() : ptr(0) {}
    ~NavmeshSmartPtr() {
        BSNavmesh* p = ptr;
        if (p && _InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0) {
            delete p;
        }
    }
};

// Recursively traverses connected navmeshes overlapping the query AABB and invokes the functor.
// src: PC_PDB_2019 0x140770e60
bool ForEachConnectedNavmeshWithinRadiusRecursive(
    const BSNavmeshInfo* apNavmeshInfo,
    const NiPoint3& arAABBMin,
    const NiPoint3& arAABBMax,
    Functor& arFunctor)
{
    bool bContinue = (apNavmeshInfo != 0);
    if (bContinue && FetchConnectedNavmeshinfoFunctor_BSTArrayHeapAllocator_operator_call(&arFunctor, apNavmeshInfo) == 1) {
        for (uint16_t i = 0; bContinue && i < apNavmeshInfo->GetAdjacentMeshCount(); ++i) {
            BSNavmeshInfoMap* pMap = BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS;
            const BSNavmeshInfo* pAdj = pMap->GetNavmeshInfo(apNavmeshInfo->GetAdjacentMeshID(i));
            if (pAdj) {
                BSNavmeshBounds bounds;
                if (BSNavmeshInfo_GetBounds(pAdj, &bounds)) {
                    if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &bounds.minPt, &bounds.maxPt, &arAABBMin, &arAABBMax)) {
                        bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                    }
                } else {
                    NavmeshSmartPtr spmesh;
                    if (BSNavmeshInfo_GetNavMesh_BSTSmartPointer_BSNavmesh_BSTSmartPointerIntrusiveRefCount(pAdj, &spmesh.ptr)) {
                        NiPoint3 boundsMin;
                        NiPoint3 boundsMax;
                        if (BSNavmesh_GetBounds(spmesh.ptr, &boundsMin, &boundsMax)) {
                            if (BSPathing_DoAABBsOverlap(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, &boundsMin, &boundsMax, &arAABBMin, &arAABBMax)) {
                                bContinue = bContinue && ForEachConnectedNavmeshWithinRadiusRecursive(pAdj, arAABBMin, arAABBMax, arFunctor);
                            }
                        }
                    }
                }
            }
        }
    }
    return bContinue;
}
}   // namespace ns_ForEachConnectedNavmeshWithinRadiusRecursive_Pathfind_4

// @f4 0x140771420
namespace ns_NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSScrapArrayAllocator {
// The engine's reader/writer lock.  src: f4decomp_symbols.json (BSReadWriteLock::LockForRead, UnlockRead)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

// NavMeshArray::ArrayAccessLock.  src: PC_PDB_2019 (NavMeshArray static member)
extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class BSNavmeshInfo;
class BSNavmesh;

// BSNavmesh::QNavmeshInfo.  src: PC_PDB_2019 0x1424acdf0
BSNavmeshInfo* BSNavmesh_QNavmeshInfo(const BSNavmesh* navmesh);

// The shared navmesh base: vtable, then the intrusive reference count.  src: PC_PDB_2019 0x1424acdf0
class BSNavmesh {
public:
    virtual ~BSNavmesh();


    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRef()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long*>(&refCount))) {
            delete this;
        }
    }

    uint32_t refCount;
};

// A navmesh form: the form header, then the BSNavmesh at 0x28.
class Unknown_Form {
public:
    virtual ~Unknown_Form();

    void* unk08;
    uint32_t formFlags;
    uint32_t unk14;
    void* unk18;
    void* unk20;
};

class NavMesh : public Unknown_Form, public BSNavmesh {
public:
    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};

// A smart pointer on the navmesh's intrusive count.
template <class T>
class Unknown_Ptr {
public:
    template <class U>
    Unknown_Ptr(const Unknown_Ptr<U>& other) : object(other.object)
    {
        if (other.object) {
            other.object->IncRef();
        }
    }
    ~Unknown_Ptr()
    {
        T* held = object;
        if (held) {
            held->DecRef();
        }
    }
    T* operator->() const { return object; }

    T* object;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// A BSScrapArray<BSNavmeshInfo*>.
class Unknown_InfoArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(BSNavmeshInfo* info)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSNavmeshInfo*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BSNavmeshInfo**>(data) + index) BSNavmeshInfo*(info);
        }
    }
};

// Collects the navmesh info of every navmesh it is given.
struct Unknown_Fetch {
    void operator()(const Unknown_Ptr<BSNavmesh>& navmesh) { infos->Add(BSNavmesh_QNavmeshInfo(navmesh.object)); }

    Unknown_InfoArray* infos;
};

// A position in the array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of smart pointers to navmeshes on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Ptr<NavMesh> Item;

    Unknown_Iterator<Item> begin()
    {
        Item* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Item*>(data);
        }
        return Unknown_Iterator<Item>(first);
    }
    Unknown_Iterator<Item> end()
    {
        Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Item*>(data) + size;
        }
        return Unknown_Iterator<Item>(last);
    }
};

// Every navmesh form, under a reader/writer lock.  src: PC_PDB_2019 0x140771420
class NavMeshArray {
public:
    void ForEachNonDeleted(Unknown_Fetch& arFunctor);

    Unknown_Array NavMeshes;
};

// Hands every navmesh that is not deleted to the functor, holding the array lock for reading.
// src: PC_PDB_2019 0x140771420
void NavMeshArray::ForEachNonDeleted(Unknown_Fetch& arFunctor)
{
    NavMeshArray_ArrayAccessLock.LockForRead();
    for (auto& navmesh : NavMeshes) {
        if (!navmesh->IsDeleted()) {
            arFunctor(navmesh);
        }
    }
    NavMeshArray_ArrayAccessLock.UnlockRead();
}
}   // namespace ns_NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSScrapArrayAllocator

// @f4 0x140771570
namespace ns_NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSTArrayHeapAllocator {
// The engine's reader/writer lock.  src: f4decomp_symbols.json (BSReadWriteLock::LockForRead, UnlockRead)
class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t writerThread;
    uint32_t lockCount;
};

// NavMeshArray::ArrayAccessLock.  src: PC_PDB_2019 (NavMeshArray static member)
extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

class BSNavmeshInfo;
class BSNavmesh;

// BSNavmesh::QNavmeshInfo.  src: PC_PDB_2019 0x1424acdf0
BSNavmeshInfo* BSNavmesh_QNavmeshInfo(const BSNavmesh* navmesh);

// The shared navmesh base: vtable, then the intrusive reference count.  src: PC_PDB_2019 0x1424acdf0
class BSNavmesh {
public:
    virtual ~BSNavmesh();


    void IncRef() { _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    void DecRef()
    {
        if (!_InterlockedDecrement(reinterpret_cast<long*>(&refCount))) {
            delete this;
        }
    }

    uint32_t refCount;
};

// A navmesh form: the form header, then the BSNavmesh at 0x28.
class Unknown_Form {
public:
    virtual ~Unknown_Form();

    void* unk08;
    uint32_t formFlags;
    uint32_t unk14;
    void* unk18;
    void* unk20;
};

class NavMesh : public Unknown_Form, public BSNavmesh {
public:
    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};

// A smart pointer on the navmesh's intrusive count.
template <class T>
class Unknown_Ptr {
public:
    template <class U>
    Unknown_Ptr(const Unknown_Ptr<U>& other) : object(other.object)
    {
        if (other.object) {
            other.object->IncRef();
        }
    }
    ~Unknown_Ptr()
    {
        T* held = object;
        if (held) {
            held->DecRef();
        }
    }
    T* operator->() const { return object; }

    T* object;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<BSNavmeshInfo*>.
class Unknown_InfoArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(BSNavmeshInfo* info)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(BSNavmeshInfo*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<BSNavmeshInfo**>(data) + index) BSNavmeshInfo*(info);
        }
    }
};

// Collects the navmesh info of every navmesh it is given.
struct Unknown_Fetch {
    void operator()(const Unknown_Ptr<BSNavmesh>& navmesh) { infos->Add(BSNavmesh_QNavmeshInfo(navmesh.object)); }

    Unknown_InfoArray* infos;
};

// A position in the array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of smart pointers to navmeshes on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Ptr<NavMesh> Item;

    Unknown_Iterator<Item> begin()
    {
        Item* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Item*>(data);
        }
        return Unknown_Iterator<Item>(first);
    }
    Unknown_Iterator<Item> end()
    {
        Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Item*>(data) + size;
        }
        return Unknown_Iterator<Item>(last);
    }
};

// Every navmesh form, under a reader/writer lock.  src: PC_PDB_2019 0x140771570
class NavMeshArray {
public:
    void ForEachNonDeleted(Unknown_Fetch& arFunctor);

    Unknown_Array NavMeshes;
};

// Hands every navmesh that is not deleted to the functor, holding the array lock for reading.
// src: PC_PDB_2019 0x140771570
void NavMeshArray::ForEachNonDeleted(Unknown_Fetch& arFunctor)
{
    NavMeshArray_ArrayAccessLock.LockForRead();
    for (auto& navmesh : NavMeshes) {
        if (!navmesh->IsDeleted()) {
            arFunctor(navmesh);
        }
    }
    NavMeshArray_ArrayAccessLock.UnlockRead();
}
}   // namespace ns_NavMeshArray_ForEachNonDeleted_FetchNavmeshInfo_BSTArrayHeapAllocator

// @f4 0x1407716c0
namespace ns_NavMeshArray_ForEachNonDeleted_Pathfind {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    STOP = 0,
    CONTINUE = 1
};
}

// The lock that guards the loaded navmeshes.
extern BSReadWriteLock NavMeshArray_ArrayAccessLock;

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount)); }
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            delete apObject;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (pPtr)
            RefManager<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }
    template <class U>
    BSTSmartPointer(const BSTSmartPointer<U, RefManager>& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            RefManager<U>::Acquire(arOther.pPtr);
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (BSNavmesh: virtual destructor, then the intrusive count at 0x08)
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
};

// src: PC_PDB_2019 (TESChildCell)
class TESChildCell
{
public:
    virtual ~TESChildCell();
};

// src: PC_PDB_2019 (NavMesh: TESForm, TESChildCell at 0x20, BSNavmesh at 0x28)
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

typedef BSTArray<BSTSmartPointer<NavMesh>, BSTArrayHeapAllocator> NavMeshPtrArray;
typedef BSTArray<BSTSmartPointer<BSNavmesh>, BSTArrayHeapAllocator> BSNavmeshPtrArray;

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct HeapAllocatorFunctor
{
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArray::Add for an array of smart pointers.
template <class T>
inline uint32_t AddItem(BSTArray<T, BSTArrayHeapAllocator>& arArray, const T& arItem)
{
    HeapAllocatorFunctor kFunctor;
    kFunctor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    kFunctor.allocator = &arArray;
    uint32_t uiCapacity = arArray.capacity;
    uint32_t uiIndex = arArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(kFunctor), uiCapacity, sizeof(T));
    kFunctor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (uiIndex != 0xffffffff)
        ::new (&static_cast<T*>(arArray.data)[uiIndex]) T(arItem);
    return uiIndex;
}

// src: PC_PDB_2019 (BSTArrayConstIterator<T>)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }

    const T* pCurrent;
};

// src: PC_PDB_2019 (BSTArrayIterator<T>)
template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
public:
    BSTArrayIterator(T* apItem) : BSTArrayConstIterator<T>(apItem) {}
    ~BSTArrayIterator() {}
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }
};

template <class T>
inline BSTArrayIterator<T> BeginOf(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data));
}

template <class T>
inline BSTArrayIterator<T> EndOf(BSTArray<T, BSTArrayHeapAllocator>& arArray)
{
    return BSTArrayIterator<T>(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data) + arArray.size);
}

// BSTArray::ForEach.
template <class T, class F>
inline BSContainer::ForEachResult ForEachItem(BSTArray<T, BSTArrayHeapAllocator>& arArray, F& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::CONTINUE;
    for (BSTArrayIterator<T> kIter = BeginOf(arArray), kEnd = EndOf(arArray); kIter != kEnd; ++kIter)
    {
        eResult = arFunctor(*kIter);
        if (eResult != BSContainer::CONTINUE)
            break;
    }
    return eResult;
}

// Collects the navmeshes into an array of smart pointers.
template <class Array>
struct FetchNavmeshPtr
{
    BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh>& aspNavmesh)
    {
        AddItem(rArray, aspNavmesh);
        return BSContainer::CONTINUE;
    }

    Array& rArray;
};

class NavMeshArray
{
public:
    // Passes each navmesh that is not deleted on to the functor.
    template <class F>
    struct NonDeletedWrapper
    {
        NonDeletedWrapper(F& arFunctor) : rFunctor(arFunctor) {}
        BSContainer::ForEachResult operator()(BSTSmartPointer<NavMesh>& aspNavMesh)
        {
            if (!aspNavMesh->IsDeleted())
                return rFunctor(aspNavMesh);
            return BSContainer::CONTINUE;
        }

        F& rFunctor;
    };

    void ForEachNonDeleted(FetchNavmeshPtr<BSNavmeshPtrArray>& arFunctor);

    NavMeshPtrArray NavMeshes;   // 0x00
};

// NavMeshArray::ForEachNonDeleted<FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh>>>>  // src: PC_PDB_2019 0x1407716c0
void NavMeshArray::ForEachNonDeleted(FetchNavmeshPtr<BSNavmeshPtrArray>& arFunctor)
{
    NavMeshArray_ArrayAccessLock.LockForRead();
    NonDeletedWrapper<FetchNavmeshPtr<BSNavmeshPtrArray> > kWrapper(arFunctor);
    ForEachItem(NavMeshes, kWrapper);
    NavMeshArray_ArrayAccessLock.UnlockRead();
}
}   // namespace ns_NavMeshArray_ForEachNonDeleted_Pathfind

// @f4 0x140773350
namespace ns_FetchConnectedNavmeshPtrFunctor_operator_call_Pathfind {
class ScrapHeap;
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BSNavmesh:public BSIntrusiveRefCounted {public:virtual ~BSNavmesh();};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy>class BSTSmartPointer {
public:T* pPtr;
 BSTSmartPointer():pPtr(0){}
 BSTSmartPointer(const BSTSmartPointer& other):pPtr(other.pPtr){if(other.pPtr)_InterlockedIncrement(reinterpret_cast<long*>(&other.pPtr->uiRefCount));}
 ~BSTSmartPointer(){T* object=pPtr;if(object&&_InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount))==0)delete object;}
 bool operator==(const BSTSmartPointer& other)const{return pPtr==other.pPtr;}
};
template<class T,class Allocator>class BSTArray:public Allocator,public BSTArrayBase {
public:
 T& operator[](unsigned int index)const{return static_cast<T*>(this->data)[index];}
 unsigned int Find(const T& value)const {
  unsigned int found=~0u;
  for(unsigned int index=0;index<this->size&&found==~0u;++index)if((*this)[index]==value)found=index;
  return found;
 }
 unsigned int Add(const T& value) {
  BSTArrayAllocatorFunctor<Allocator> allocator(this);
  unsigned int index=AddUninitialized(allocator,this->capacity,sizeof(T));
  if(index!=~0u)new(static_cast<T*>(this->data)+index)T(value);
  return index;
 }
};
template<class T>class BSScrapArray:public BSTArray<T,BSScrapArrayAllocator> {};
class BSPathingDoor;class BSPathingCell;class BSCompressedNavmeshBounds;
class BSNavmeshInfo {
public:
 unsigned int NavMeshID;NiPoint3 ApproxLocation;
 BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
 unsigned int* pAdjacentMeshesA;
 BSTArray<unsigned int,BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
 unsigned short usConnectedDoorCount,usAdjacentMeshCount;float fPreferredPercent;
 BSNavmesh* pNavMesh;BSCompressedNavmeshBounds* pBounds;
 BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount> spCell;
 unsigned short usPreferredStartIndex;unsigned char uiFlags;
 bool GetNavMesh(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>&)const;
};
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
namespace {
 template<class Array>struct FetchConnectedNavmeshPtrFunctor {Array& rArray;BSContainer::ForEachResult operator()(const BSNavmeshInfo& arInfo);};
 typedef BSScrapArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> > NavmeshArray;
 // src: PC_PDB_2019 0x140773350
 template<>BSContainer::ForEachResult FetchConnectedNavmeshPtrFunctor<NavmeshArray>::operator()(const BSNavmeshInfo& arInfo) {
  BSContainer::ForEachResult result=BSContainer::kStop;
  BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> spmesh;
  if(arInfo.GetNavMesh(spmesh)&&rArray.Find(spmesh)==~0u) {
   rArray.Add(spmesh);
   result=BSContainer::kContinue;
  }
  return result;
 }
}
}   // namespace ns_FetchConnectedNavmeshPtrFunctor_operator_call_Pathfind

// @f4 0x140773450
namespace ns_FetchConnectedNavmeshPtrFunctor_operator_call_Pathfind_2 {
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BSNavmesh:public BSIntrusiveRefCounted {public:virtual ~BSNavmesh();};
struct BSTSmartPointerIntrusiveRefCount {};
template<class T,class Policy>class BSTSmartPointer {
public:T* pPtr;
 BSTSmartPointer():pPtr(0){}
 BSTSmartPointer(const BSTSmartPointer& other):pPtr(other.pPtr){if(other.pPtr)_InterlockedIncrement(reinterpret_cast<long*>(&other.pPtr->uiRefCount));}
 ~BSTSmartPointer(){T* object=pPtr;if(object&&_InterlockedDecrement(reinterpret_cast<long*>(&object->uiRefCount))==0)delete object;}
 bool operator==(const BSTSmartPointer& other)const{return pPtr==other.pPtr;}
};
template<class T,class Allocator>class BSTArray:public Allocator,public BSTArrayBase {
public:
 T& operator[](unsigned int index)const{return static_cast<T*>(this->data)[index];}
 unsigned int Find(const T& value)const {
  unsigned int found=~0u;
  for(unsigned int index=0;index<this->size&&found==~0u;++index)if((*this)[index]==value)found=index;
  return found;
 }
 unsigned int Add(const T& value) {
  BSTArrayAllocatorFunctor<Allocator> allocator(this);
  unsigned int index=AddUninitialized(allocator,this->capacity,sizeof(T));
  if(index!=~0u)new(static_cast<T*>(this->data)+index)T(value);
  return index;
 }
};
class BSPathingDoor;class BSPathingCell;class BSCompressedNavmeshBounds;
class BSNavmeshInfo {
public:
 unsigned int NavMeshID;NiPoint3 ApproxLocation;
 BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
 unsigned int* pAdjacentMeshesA;
 BSTArray<unsigned int,BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
 unsigned short usConnectedDoorCount,usAdjacentMeshCount;float fPreferredPercent;
 BSNavmesh* pNavMesh;BSCompressedNavmeshBounds* pBounds;
 BSTSmartPointer<BSPathingCell,BSTSmartPointerIntrusiveRefCount> spCell;
 unsigned short usPreferredStartIndex;unsigned char uiFlags;
 bool GetNavMesh(BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>&)const;
};
namespace BSContainer {enum ForEachResult {kStop,kContinue};}
namespace {
 template<class Array>struct FetchConnectedNavmeshPtrFunctor {Array& rArray;BSContainer::ForEachResult operator()(const BSNavmeshInfo& arInfo);};
 typedef BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator> NavmeshArray;
 // src: PC_PDB_2019 0x140773450
 template<>BSContainer::ForEachResult FetchConnectedNavmeshPtrFunctor<NavmeshArray>::operator()(const BSNavmeshInfo& arInfo) {
  BSContainer::ForEachResult result=BSContainer::kStop;
  BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount> spmesh;
  if(arInfo.GetNavMesh(spmesh)&&rArray.Find(spmesh)==~0u) {
   rArray.Add(spmesh);
   result=BSContainer::kContinue;
  }
  return result;
 }
}
}   // namespace ns_FetchConnectedNavmeshPtrFunctor_operator_call_Pathfind_2

// @f4 0x140773540
namespace ns_FetchConnectedNavmeshPtrFunctor_operator_call_Pathfind_3 {
namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* object) { object->IncRef(); }
    template <class T>
    static __forceinline void Release(T* object)
    {
        if (!object->DecRef())
            delete object;
    }
};

template <class T, class Manager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            Manager::Acquire(other.pPtr);
    }
    ~BSTSmartPointer()
    {
        T* object = pPtr;
        if (object)
            Manager::Release(object);
    }

    T* pPtr;
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();

    void IncRef() { _InterlockedIncrement(&iRefCount); }
    unsigned int DecRef() { return _InterlockedDecrement(&iRefCount); }

    volatile long iRefCount;
};

class BSPathingDoor;
class BSPathingCell;
class BSCompressedNavmeshBounds;

template <class T, class Allocator>
class BSTArray;
class BSTArrayHeapAllocator;

class BSNavmeshInfo {
public:
    bool GetNavMesh(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspNavMesh) const;

    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    uint64_t AdjacentDynamicMeshesA[3];
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;
};

struct BSTObjectArenaScrapAlloc {
    void* pHeap;
};

template <class T, class Alloc, int N>
class BSTObjectArena : public Alloc {
public:
    struct Page {
        char data[N * sizeof(T)];
        Page* pNext;
    };

    class const_iterator {
    public:
        const_iterator(const T* apElement, const Page* apPage) : pElement(apElement), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pElement != arOther.pElement; }
        const T& operator*() const { return *pElement; }
        const_iterator& operator++()
        {
            ++pElement;
            if (reinterpret_cast<const char*>(pElement) >= pPage->data + sizeof(pPage->data)) {
                pPage = pPage->pNext;
                if (pPage)
                    pElement = reinterpret_cast<const T*>(pPage->data);
            }
            return *this;
        }

        const T* pElement;
        const Page* pPage;
    };

    const T* EndPos() const
    {
        const char* pPos = pCurrAddPos;
        if (pCurr && pPos >= pCurr->data + sizeof(pCurr->data)) {
            Page* pNext = pCurr->pNext;
            if (pNext)
                pPos = pNext->data;
        }
        return reinterpret_cast<const T*>(pPos);
    }
    const_iterator end() const { return const_iterator(EndPos(), 0); }
    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    void Add(const T& arValue)
    {
        void* pMem = Reserve();
        if (pMem)
            new (pMem) T(arValue);
    }

private:
    void* Reserve();

public:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int uiSize;
};

template <class T, class U>
struct ArrayEqualFunctor {
    bool operator()(const T& arLeft, const U& arRight) const { return arLeft.pPtr == arRight.pPtr; }
};

template <class T, class Functor, class Alloc, class U, int N>
unsigned int Find(const BSTObjectArena<T, Alloc, N>& arArena, const U& arItem, const Functor& arFunctor)
{
    unsigned int index = 0;
    for (typename BSTObjectArena<T, Alloc, N>::const_iterator it = arArena.begin(), itEnd = arArena.end(); it != itEnd; ++it) {
        if (arFunctor(*it, arItem))
            return index;
        ++index;
    }
    return 0xffffffff;
}

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaScrapAlloc, 32> NavmeshArena;

namespace {
template <class Collection>
struct FetchConnectedNavmeshPtrFunctor {
    BSContainer::ForEachResult operator()(const BSNavmeshInfo& arInfo);

    Collection& rCollection;
};
}

// src: PC_PDB_2019 0x140773540
template <>
BSContainer::ForEachResult FetchConnectedNavmeshPtrFunctor<NavmeshArena>::operator()(const BSNavmeshInfo& arInfo)
{
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
    BSContainer::ForEachResult result = BSContainer::kStop;
    if (arInfo.GetNavMesh(spmesh) && Find(rCollection, spmesh, ArrayEqualFunctor<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>>()) == 0xffffffff) {
        rCollection.Add(spmesh);
        result = BSContainer::kContinue;
    }
    return result;
}
}   // namespace ns_FetchConnectedNavmeshPtrFunctor_operator_call_Pathfind_3

// @f4 0x140773b20
namespace ns_NavMeshArray_NonDeletedWrapper_operator_call_Pathfind_3 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSContainer::ForEachResult
enum Unknown_Result {
    kStop = 0,
    kContinue = 1
};

// The base of every game form.  src: PC_PDB_2019 TESForm (layout)
class Unknown_Form {
public:
    virtual ~Unknown_Form();

    bool GetDeleted() const { return (iFormFlags >> 5) & 1; }

    void* SourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

// TESChildCell.  src: PC_PDB_2019 NavMesh (bases)
class Unknown_ChildCell {
public:
    virtual ~Unknown_ChildCell();
};

// BSNavmesh, reference-counted with its count at 0x08.  src: PC_PDB_2019 NavMesh (bases)
class Unknown_Navmesh {
public:
    virtual ~Unknown_Navmesh();

    uint32_t refCount;
};

// NavMesh.  src: PC_PDB_2019 NavMesh (layout)
class Unknown_NavMesh : public Unknown_Form, public Unknown_ChildCell, public Unknown_Navmesh {
};

class Unknown_NavMeshPtr;

// BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>.
class Unknown_NavmeshPtr {
public:
    explicit Unknown_NavmeshPtr(const Unknown_NavMeshPtr& other);
    Unknown_NavmeshPtr(const Unknown_NavmeshPtr& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    ~Unknown_NavmeshPtr()
    {
        if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
            delete object;
        }
    }

    Unknown_Navmesh* object;
};

// BSTSmartPointer<NavMesh, BSTSmartPointerIntrusiveRefCount>.
class Unknown_NavMeshPtr {
public:
    Unknown_NavMesh* get() const { return object; }

    Unknown_NavMesh* object;
};

inline Unknown_NavmeshPtr::Unknown_NavmeshPtr(const Unknown_NavMeshPtr& other) : object(other.get())
{
    if (other.get()) {
        _InterlockedIncrement(reinterpret_cast<long*>(&other.get()->refCount));
    }
}

// A BSTArray<BSTSmartPointer<BSNavmesh>, BSTArrayHeapAllocator>.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const Unknown_NavmeshPtr& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown_NavmeshPtr));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (static_cast<Unknown_NavmeshPtr*>(data) + index) Unknown_NavmeshPtr(item);
        }
    }
};

// `anonymous namespace'::FetchNavmeshPtr<BSTArray<BSTSmartPointer<BSNavmesh> > >: the array the navmeshes go to.
struct Unknown_Fetch {

    Unknown_Array* array;
};

// NavMeshArray::NonDeletedWrapper<FetchNavmeshPtr<...> >.  src: PC_PDB_2019 0x140773b20
struct Unknown_Wrapper {
    // NonDeletedWrapper::operator()  src: PC_PDB_2019 0x140773b20
    Unknown_Result NavMeshArray_NonDeletedWrapper_operator_call_Pathfind_3(Unknown_NavMeshPtr& aspNavmesh);

    const Unknown_Fetch& functor;
};

// Adds the navmesh to the fetch functor's array unless it is deleted.
Unknown_Result Unknown_Wrapper::NavMeshArray_NonDeletedWrapper_operator_call_Pathfind_3(Unknown_NavMeshPtr& aspNavmesh)
{
    if (!aspNavmesh.get()->GetDeleted()) {
        Unknown_NavmeshPtr item(aspNavmesh);
        functor.array->Add(item);
    }
    return kContinue;
}
}   // namespace ns_NavMeshArray_NonDeletedWrapper_operator_call_Pathfind_3

// @f4 0x140773bf0
namespace ns_NavMeshArray_NonDeletedWrapper_operator_call_Pathfind_4 {
class BSIntrusiveRefCounted
{
public:
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject) { _InterlockedIncrement(&apObject->uiRefCount); }
    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(&apObject->uiRefCount) == 0) {
            delete apObject;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    template <class Y>
    BSTSmartPointer(Y* const& apObject) : pObject(apObject)
    {
        if (apObject) {
            RefManager<Y>::Acquire(apObject);
        }
    }
    BSTSmartPointer(const BSTSmartPointer& arPointer) : pObject(arPointer.pObject)
    {
        if (pObject) {
            RefManager<T>::Acquire(pObject);
        }
    }
    ~BSTSmartPointer()
    {
        if (pObject) {
            RefManager<T>::Release(pObject);
        }
    }

    T* pObject;
};

struct BSTObjectArenaScrapAlloc;

template <class T, class Allocator, uint32_t PAGE_SIZE>
class BSTObjectArena
{
public:
    void Add(const T& aItem) { new (Reserve()) T(aItem); }

private:
    void* Reserve();
};

class TESForm
{
public:
    virtual ~TESForm();

    bool IsDeleted() const { return (formFlags >> 5) & 1; }

    void* sourceFiles;
    uint32_t formFlags;  // 10
    uint32_t formID;     // 14
    char pad18[0x8];
};

class TESChildCell
{
public:
    virtual ~TESChildCell();
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh
{
};

typedef BSTObjectArena<BSTSmartPointer<BSNavmesh>, BSTObjectArenaScrapAlloc, 32> NavmeshArena;

struct NavmeshCollector
{
    NavmeshArena*& arena;
};

int NavMeshArray_NonDeletedWrapper_operator_call_Pathfind_4(NavmeshCollector& collector, NavMesh* const& navmesh)
{
    if (!navmesh->IsDeleted()) {
        collector.arena->Add(BSTSmartPointer<BSNavmesh>(navmesh));
    }
    return 1;
}
}   // namespace ns_NavMeshArray_NonDeletedWrapper_operator_call_Pathfind_4

// @f4 0x140773c70
namespace ns_NavMeshArray_NonDeletedWrapper_FetchNavmeshPtrIntoScrapMap_operator_call {
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

namespace BSContainer {
enum ForEachResult {
    kStop,
    kContinue
};
}

template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Acquire(T* apObject) { apObject->IncRefCount(); }
    template <class T>
    static void Release(T* apObject)
    {
        if (apObject->DecRefCount() == 0)
            delete apObject;
    }
};

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr)
    {
        if (pPtr)
            RefCountPolicy::Acquire(pPtr);
    }
    template <class Y>
    BSTSmartPointer(const BSTSmartPointer<Y, RefCountPolicy>& other) : pPtr(other.pPtr)
    {
        if (other.pPtr)
            RefCountPolicy::Acquire(other.pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCountPolicy::Release(pPtr);
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& other)
    {
        T* previous = pPtr;
        if (previous != other.pPtr) {
            T* object = other.pPtr;
            if (object)
                RefCountPolicy::Acquire(object);
            pPtr = object;
            if (previous)
                RefCountPolicy::Release(previous);
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

class BSNavmesh {
public:
    virtual ~BSNavmesh();
    virtual unsigned int GetID() const;

    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    long DecRefCount() { return _InterlockedDecrement(&uiRefCount); }

    volatile long uiRefCount;
};

class TESChildCell {
public:
    virtual ~TESChildCell();
};

class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {
public:
    bool IsDeleted() const { return (iFormFlags >> 5) & 1; }
};

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        new (&entry.second) V(value);
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
class BSTScatterTableScrapAllocator {
public:
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140771a60
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    __forceinline void SetAt(typename Kernel::Key key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMap<K, V, BSTDefaultScatterTable> {
public:
    void SetAt(K key, const V& value) { this->table.SetAt(key, value); }
};

namespace {
struct FetchNavmeshPtrIntoScrapMap {
    __forceinline BSContainer::ForEachResult operator()(const BSTSmartPointer<BSNavmesh>& aspNavmesh)
    {
        rMap.SetAt(aspNavmesh->GetID(), aspNavmesh);
        return BSContainer::kContinue;
    }

    BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >& rMap;
};
}

class NavMeshArray {
public:
    template <class Functor>
    struct NonDeletedWrapper {
        BSContainer::ForEachResult operator()(BSTSmartPointer<NavMesh>& aspNavmesh);

        Functor& rFunctor;
    };
};

// src: PC_PDB_2019 0x140773c70
template <>
BSContainer::ForEachResult NavMeshArray::NonDeletedWrapper<FetchNavmeshPtrIntoScrapMap>::operator()(BSTSmartPointer<NavMesh>& aspNavmesh)
{
    if (!aspNavmesh->IsDeleted())
        rFunctor(aspNavmesh);
    return BSContainer::kContinue;
}
}   // namespace ns_NavMeshArray_NonDeletedWrapper_FetchNavmeshPtrIntoScrapMap_operator_call
