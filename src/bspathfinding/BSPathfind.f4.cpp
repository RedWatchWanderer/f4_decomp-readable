// Functions of bspathfinding/BSPathfind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include <float.h>
#include "NiPoint3.h"
#include <new>
#include "MemoryManager.h"
#include "Setting.h"

// @f4 0x14248c440
namespace ns_BSPathingLockDataUtils_CanActorOpenClosedDoorsOnNavmeshTriangle {
struct BSIntrusiveRefCounted {
    long refCount;
};

class BSPathingDoor : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingDoor();
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    operator bool() const { return ptr != nullptr; }
    T* get() const { return ptr; }

private:
    T* ptr;
};

typedef BSTSmartPointer<BSPathingDoor> PathingDoorPtr;

class BSPathingLockData : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingLockData();
    virtual unsigned int GetTypeCRC() const;
    virtual bool CanTraverse(const PathingDoorPtr& door, float& cost) const;
    virtual bool CanTraverse(const PathingDoorPtr& door, float& cost, bool& requiresUnlock) const;
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    void Deallocate();

protected:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    unsigned int capacity;
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase* array); // BSTArrayBase constructor.
extern "C" void BSTArrayBase_dtor(BSTArrayBase* array); // BSTArrayBase destructor.

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    const T* GetData() const { return static_cast<const T*>(this->data); }

protected:
    void DestructItems(unsigned int start, unsigned int count)
    {
        if (count) {
            T* items = static_cast<T*>(this->data) + start;
            size_t remaining = count;
            do {
                items->~T();
                ++items;
            } while (--remaining);
        }
    }
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class BSNavmesh {
public:
    bool GetClosedDoorInfoForTriangle(unsigned short triangle, BSScrapArray<PathingDoorPtr>& doors);
};

namespace BSPathingLockDataUtils {
// src: PC_PDB_2019 0x14248c440
bool CanActorOpenClosedDoorsOnNavmeshTriangle(BSNavmesh& navmesh, unsigned short triangle,
    const BSTSmartPointer<BSPathingLockData>& lockData, float& cost)
{
    bool canOpen = static_cast<bool>(lockData);
    if (canOpen) {
        BSScrapArray<PathingDoorPtr> doors;
        if (navmesh.GetClosedDoorInfoForTriangle(triangle, doors)) {
            for (unsigned int i = 0; canOpen && i < doors.size; ++i) {
                const BSPathingLockData* actorLock = lockData.get();
                const PathingDoorPtr* doorData = doors.GetData();
                float doorCost = 0.0f;
                canOpen = actorLock->CanTraverse(doorData[i], doorCost);
                cost += doorCost;
            }
        }
    }
    return canOpen;
}
}
}   // namespace ns_BSPathingLockDataUtils_CanActorOpenClosedDoorsOnNavmeshTriangle

// @f4 0x14248c870
namespace ns_BSPathing_BuildPath {
extern __declspec(thread) unsigned etMemContextS_2;

struct BSTSmartPointerIntrusiveRefCount;

class BSPathingSolution {
public:
    long refCount;
    char pad[0xa8];
    bool bIncompletePath;
    bool IsValid() const;
};

class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
    virtual unsigned int GetTypeID() const;
    long refCount;
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : ptr(aRhs.ptr)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
    }
    T* ptr;
};

class IPathBuilderFactoryBase {
public:
    virtual ~IPathBuilderFactoryBase();
    virtual bool BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                           BSTSmartPointer<BSPathingSolution> aspRetSolution) const;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int& aiCRC, unsigned int auiData, unsigned int aInitialValue);
struct FactoryEntry {
    unsigned int key;
    IPathBuilderFactoryBase* value;
    FactoryEntry* next;
};

class BSTFactoryManager {
public:
    char pad00[0xc];
    unsigned int uiCapacity;
    char pad10[0x8];
    FactoryEntry* pSentinel;
    char pad20[0x600];
    FactoryEntry* pEntries;

    __forceinline const FactoryEntry* Find(unsigned int aKey) const
    {
        unsigned int uiHash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(uiHash, aKey, 0);
        if (!pEntries)
            return 0;
        const FactoryEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        const FactoryEntry* pFound = 0;
        if (pEntry && pEntry->next) {
            do {
                if (pEntry->key == aKey) {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->next;
            } while (pEntry && pEntry != pSentinel);
        }
        return pFound;
    }
    __forceinline IPathBuilderFactoryBase* Get(unsigned int aKey) const
    {
        const FactoryEntry* pEntry = Find(aKey);
        return pEntry ? pEntry->value : 0;
    }
};

extern BSTFactoryManager& BSTSingletonImplicit_QInstance_QuestPathingRequest_2();
extern bool BSPathingSolution_IsValid(const BSPathingSolution* self);

struct MemoryContext {
    unsigned previous;
    MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 0x4a; }
    ~MemoryContext() { etMemContextS_2 = previous; }
};

class BSPathing {
public:
    bool BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                   const BSTSmartPointer<BSPathingSolution>& aspSolution);
};

// src: PC_PDB_2019 0x14248c870
bool BSPathing::BuildPath(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                          const BSTSmartPointer<BSPathingSolution>& aspSolution)
{
    MemoryContext context;
    bool bResult = false;
    if (aspRequest.ptr && aspSolution.ptr) {
        unsigned int uiTypeID = aspRequest.ptr->GetTypeID();
        IPathBuilderFactoryBase* pBuilder = BSTSingletonImplicit_QInstance_QuestPathingRequest_2().Get(uiTypeID);
        if (pBuilder) {
            bResult = pBuilder->BuildPath(aspRequest, aspSolution);
            if (bResult || aspSolution.ptr->bIncompletePath) {
                if (!BSPathingSolution_IsValid(aspSolution.ptr))
                    bResult = false;
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSPathing_BuildPath

// @f4 0x14248cb90
namespace ns_BSPathing_FindClosestEdges_BSPathfind {
extern __declspec(thread) uint32_t etMemContextS_2;

class Unknown_Object;
class Unknown_Extra;

// The member at 0x00 of Unknown_Query; built out of line.
struct Unknown_Head {
    uint64_t unk00;
};

// The query filled in by the global collector and then handed on.
struct Unknown_Query {
    Unknown_Head head;
    void* unk08;
    void** unk10;
    uint64_t unk18;
    __m128i unk20;
    uint64_t unk30;
    uint32_t unk38;
};

// The global collector.
class Unknown145a060e0 {
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18(Unknown_Object* object, float radius, Unknown_Query* query);
};

extern Unknown145a060e0* BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;
extern float fFindClosestEdgesRadius_uValue_str;

void BSPathingLocation_ResolveNavMeshInfo_void(Unknown_Object* object);
bool BSPathingLocation_HasNavMeshData(Unknown_Object* object);
bool BSPathingLocation_IsTraversable(Unknown_Object* object, bool flag);
void BSTObjectArenaScrapAllocBase_ctor(Unknown_Head* head);
bool FindClosestEdgesInternal_BSPathfind_2(Unknown_Object* object, bool flag, uint32_t value, Unknown_Query* query, float radius, Unknown_Extra* extra);
void BSTObjectArena_dtor_BGSProcedureRange(Unknown_Query* query);

struct ContextScope {
    ContextScope(uint32_t value) : saved(etMemContextS_2) { etMemContextS_2 = value; }
    ~ContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

class Unknown14248cb90 {
public:
    uint32_t BSPathing_FindClosestEdges_BSPathfind(Unknown_Object* object, bool flag, uint32_t value, Unknown_Extra* extra);
};

// Returns 1 when the object is handled directly, otherwise collects a query around it and returns 2 when that query
// is handled, 0 when not.
uint32_t Unknown14248cb90::BSPathing_FindClosestEdges_BSPathfind(Unknown_Object* object, bool flag, uint32_t value, Unknown_Extra* extra)
{
    ContextScope context(0x47);
    BSPathingLocation_ResolveNavMeshInfo_void(object);
    uint32_t result;
    if (BSPathingLocation_HasNavMeshData(object) && BSPathingLocation_IsTraversable(object, flag)) {
        result = 1;
    } else {
        float radius = fFindClosestEdgesRadius_uValue_str;
        Unknown_Query query;
        BSTObjectArenaScrapAllocBase_ctor(&query.head);
        query.unk08 = 0;
        query.unk10 = &query.unk08;
        query.unk18 = 0;
        query.unk20 = _mm_setzero_si128();
        query.unk30 = 0;
        query.unk38 = 0;
        BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->Unk18(object, radius, &query);
        result = FindClosestEdgesInternal_BSPathfind_2(object, flag, value, &query, radius, extra) ? 2 : 0;
        BSTObjectArena_dtor_BGSProcedureRange(&query);
    }
    return result;
}
}   // namespace ns_BSPathing_FindClosestEdges_BSPathfind

// @f4 0x14248ce70
namespace ns_BSPathing_FindClosestOpenEdge_BSPathfind {
// src: PC_PDB_2019 0x14248ce70

struct BSNavmesh;
struct BSNavmeshTriangle;

class NiPoint3
{
public:
    NiPoint3& operator=(NiPoint3 const& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

class BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSNavmeshEdgeHandle
{
    BSNavmeshEdgeHandle& operator=(BSNavmeshEdgeHandle const& arOther)
    {
        pMesh = arOther.pMesh;
        usTriangle = arOther.usTriangle;
        uiEdge = arOther.uiEdge;
        return *this;
    }

    void*          pMesh;       // 0x00
    unsigned short usTriangle;  // 0x08
    __declspec(align(8)) unsigned int uiEdge;  // 0x10
};

struct BSNavmeshEdgeLocation
{
    BSNavmeshEdgeHandle Handle;    // 0x00
    NiPoint3            Location;  // 0x18
};

// The functor's dispatch table, owned by the navmesh pathfinding unit.
extern void* const FindClosestOpenEdgeFunctor_vftable[];

// Decides whether an edge that reaches the query point lies inside the search radius.
class FindClosestOpenEdgeFunctor
{
public:
    FindClosestOpenEdgeFunctor(NiPoint3 const& arLocation, float afMaxRadius)
    {
        pDispatch = FindClosestOpenEdgeFunctor_vftable;
        Location = arLocation;
        fMaxRadius = afMaxRadius;
        fClosestDistanceSq = FLT_MAX;
    }

    void* const*          pDispatch;            // 0x00
    NiPoint3              Location;             // 0x08
    float                 fMaxRadius;           // 0x14
    BSNavmeshEdgeLocation ClosestEdge;          // 0x18
    float                 fClosestDistanceSq;   // 0x40
};

// Depth of the edge query this thread is running, tracked in a thread-local slot.
extern "C" __declspec(thread) int etMemContextS_2_global;

// Marks the edge query as running on this thread for as long as the search lasts.
class NavmeshEdgeQueryScope
{
public:
    NavmeshEdgeQueryScope()
    {
        iSavedQueryState = etMemContextS_2_global;
        etMemContextS_2_global = 0x47;
    }
    ~NavmeshEdgeQueryScope() { etMemContextS_2_global = iSavedQueryState; }

    int iSavedQueryState;
};

typedef bool (*BSEdgePredicate)(BSNavmesh* apMesh, unsigned short ausTriangle, int aiSubIndex,
                                BSNavmeshTriangle const* apTriangle, unsigned char aucTraversalFlags);

bool ForEachEdgeWithinRadius_BSPathfind_2(BSEdgePredicate apPredicate, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const& aspMesh,
                   NiPoint3 const& arLocation, float afMaxRadius, unsigned char aucTraversalFlags,
                   FindClosestOpenEdgeFunctor& arFunctor);

bool GatherOpenEdges_BSNavmesh_u_short_int_BSNavmeshTriangle_u_char(BSNavmesh* apMesh, unsigned short ausTriangle, int aiSubIndex,
                   BSNavmeshTriangle const* apTriangle, unsigned char aucTraversalFlags);

class BSPathing
{
public:
    bool FindClosestOpenEdge(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const& aspMesh,
                             NiPoint3 const& arLocation, float afMaxRadius, unsigned char aucActorTraversalFlags,
                             BSNavmeshEdgeLocation& arRetEdge);
};

bool BSPathing::FindClosestOpenEdge(BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> const& aspMesh,
                                    NiPoint3 const& arLocation, float afMaxRadius, unsigned char aucActorTraversalFlags,
                                    BSNavmeshEdgeLocation& arRetEdge)
{
    NavmeshEdgeQueryScope guard;

    FindClosestOpenEdgeFunctor findClosestEdgeFunctor(arLocation, afMaxRadius);
    ForEachEdgeWithinRadius_BSPathfind_2(GatherOpenEdges_BSNavmesh_u_short_int_BSNavmeshTriangle_u_char, aspMesh, arLocation, afMaxRadius, aucActorTraversalFlags, findClosestEdgeFunctor);

    bool bFoundEdge = findClosestEdgeFunctor.fMaxRadius * findClosestEdgeFunctor.fMaxRadius >
                      findClosestEdgeFunctor.fClosestDistanceSq;
    if (bFoundEdge)
    {
        arRetEdge.Handle = findClosestEdgeFunctor.ClosestEdge.Handle;
        arRetEdge.Location = findClosestEdgeFunctor.ClosestEdge.Location;
    }

    return bFoundEdge;
}
}   // namespace ns_BSPathing_FindClosestOpenEdge_BSPathfind

// @f4 0x14248de30
namespace ns_BSPathing_CheckLineOfSight_BSPathfind_2 {
// src: PC_PDB_2019 0x14248de30
// bool BSPathing::CheckLineOfSight(BSPathingLocation& aStartLocation, const NiPoint3& aGoalLocation,
//     BSPathingLocation* apReturnIntersectionLocation, BSPathing::CheckLineOfSightFilter* apFilter)
// Walks the navmesh triangles along the straight line from the start location towards the goal and reports whether
// the goal is reachable; the point where the walk stopped is returned through apReturnIntersectionLocation.

extern __declspec(thread) int32_t etMemContextS_2;

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    void Leave() { etMemContextS_2 = previous; }
};

struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

class BSNavmesh {
public:
    virtual void DeleteThis(uint32_t flags);  // slot 0: deleting destructor

    long refCount;  // 08
};

class BSNavmeshInfo;

template <class T>
struct NavmeshPointer {
    T* object;

    NavmeshPointer() : object(0) {}

    ~NavmeshPointer() {
        if (object) {
            Release(object);
        }
    }

    static void Release(T* pointer) {
        if (_InterlockedDecrement(&pointer->refCount) == 0) {
            pointer->DeleteThis(1);
        }
    }
};

class BSPathingLocation {
public:
    NiPoint3 Location;     // 00
    uint8_t unknown0c[0x24];
};

BSPathingLocation* BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo_u_short(BSPathingLocation* location, const NiPoint3& position, const BSNavmeshInfo* info, uint16_t triangle);  // BSPathingLocation::BSPathingLocation
void BSPathingLocation_dtor(BSPathingLocation* location);                                                     // BSPathingLocation::~BSPathingLocation
BSPathingLocation* BSPathingLocation_operator_assign(BSPathingLocation* location, const BSPathingLocation* other);        // BSPathingLocation::operator=
bool BSPathingLocation_GetNavMeshAndTriangle_BSPathingLocation(BSPathingLocation* location, NavmeshPointer<BSNavmesh>& navmesh, uint16_t& triangle);  // GetNavMeshAndTriangle
bool BSPathingLocation_ResolveNavMeshInfo_void(BSPathingLocation* location);                                                     // ResolveNavMeshInfo
const BSNavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh* navmesh);

// A point on one triangle of a navmesh.
struct NavmeshTriangleLocation {
    BSNavmesh* navmesh;    // 00
    uint16_t triangle;     // 08
    uint16_t padding0a;
    uint32_t padding0c;
    int32_t edge;          // 10
    uint32_t padding14;
    NiPoint3 position;     // 18
    uint32_t padding24;
};

class BSScrapArrayAllocator {
public:
    void* scrapHeap;       // 00
    void* data;            // 08
    uint32_t capacity;     // 10
};

void BSTArrayBase_ctor(BSTArrayBase* base);                                                              // BSTArrayBase::BSTArrayBase
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);  // InitialReserve
void BSTArrayBase_dtor(BSTArrayBase* base);                                                              // BSTArrayBase::~BSTArrayBase
void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator* allocator);                                                // BSScrapArrayAllocator::Deallocate

struct NavmeshKeepArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    NavmeshKeepArray() {
        allocator.scrapHeap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, 32, sizeof(NavmeshPointer<BSNavmesh>));
    }

    ~NavmeshKeepArray() {
        NavmeshPointer<BSNavmesh>* items = static_cast<NavmeshPointer<BSNavmesh>*>(allocator.data);
        if (items) {
            uint32_t size = base.size;
            for (uint32_t index = 0; index < size; ++index) {
                items->~NavmeshPointer<BSNavmesh>();
                ++items;
            }
            BSScrapArrayAllocator_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};

namespace BSPathing {
class CheckLineOfSightFilter;
}

struct RayCast {
    NavmeshTriangleLocation* start;   // 00
    const NiPoint3* goal;             // 08
};

struct TraverseAdapter {
    NavmeshKeepArray* keepMeshes;     // 00
};

struct FindMatchingEdgeFunctor {
    BSPathing::CheckLineOfSightFilter* filter;  // 00
};

bool BSNavmeshRaycast_Cast_BSPathfind_2(RayCast* ray, TraverseAdapter* adapter, FindMatchingEdgeFunctor* functor, NavmeshTriangleLocation* end);

class BSPathingSystem {
public:
    bool BSPathing_CheckLineOfSight_BSPathfind_2(BSPathingLocation& aStartLocation, const NiPoint3& aGoalLocation,
        BSPathingLocation* apReturnIntersectionLocation, BSPathing::CheckLineOfSightFilter* apFilter);
};

bool BSPathingSystem::BSPathing_CheckLineOfSight_BSPathfind_2(BSPathingLocation& aStartLocation, const NiPoint3& aGoalLocation,
    BSPathingLocation* apReturnIntersectionLocation, BSPathing::CheckLineOfSightFilter* apFilter) {
    AllocationContextScope context;
    context.Enter(0x47);
    bool clear = false;
    if (apReturnIntersectionLocation) {
        BSPathingLocation_operator_assign(apReturnIntersectionLocation, &aStartLocation);
    }
    if (BSPathingLocation_ResolveNavMeshInfo_void(&aStartLocation)) {
        NavmeshPointer<BSNavmesh> spmesh;
        uint16_t ustri = 0xffff;
        if (BSPathingLocation_GetNavMeshAndTriangle_BSPathingLocation(&aStartLocation, spmesh, ustri)) {
            NavmeshTriangleLocation startLoc;
            startLoc.navmesh = spmesh.object;
            startLoc.triangle = ustri;
            startLoc.edge = -1;
            startLoc.position = aStartLocation.Location;
            RayCast rayCast = { &startLoc, &aGoalLocation };
            NavmeshKeepArray keepMeshes;
            TraverseAdapter traverseAdapter = { &keepMeshes };
            FindMatchingEdgeFunctor findMatchingEdgeFunctor = { apFilter };
            NavmeshTriangleLocation hitLoc;
            clear = BSNavmeshRaycast_Cast_BSPathfind_2(&rayCast, &traverseAdapter, &findMatchingEdgeFunctor, &hitLoc);
            if (apReturnIntersectionLocation) {
                BSPathingLocation endLoc;
                BSPathingLocation_operator_assign(apReturnIntersectionLocation, BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo_u_short(&endLoc, hitLoc.position, BSNavmesh_QNavmeshInfo(hitLoc.navmesh), hitLoc.triangle));
                BSPathingLocation_dtor(&endLoc);
            }
        }
    }
    context.Leave();
    return clear;
}
}   // namespace ns_BSPathing_CheckLineOfSight_BSPathfind_2

// @f4 0x14248e060
namespace ns_BSPathing_CheckLineOfSight_BSPathfind_3 {
enum MEM_CONTEXT { kPathingMemory = 0x47 };
extern __declspec(thread) MEM_CONTEXT etMemContextS_2;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }
    ~AutoMemContext() { etMemContextS_2 = previousContext; }

private:
    MEM_CONTEXT previousContext;
};

struct BSIntrusiveRefCounted {
    volatile long refCount;
};

class BSNavmesh : public BSIntrusiveRefCounted {
public:
    virtual ~BSNavmesh();
};

struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    ~BSTSmartPointer()
    {
        Policy::Release(pointer);
    }
    T* get() const { return pointer; }

private:
    T* pointer;
};

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation {
public:
    BSPathingLocation();
    ~BSPathingLocation();
    bool GetNavMeshAndTriangle(BSTSmartPointer<BSNavmesh>& navmesh, uint16_t& triangle) const;

private:
    NiPoint3 position;
    const BSNavmeshInfo* navmeshInfo;
    const void* navmeshInfos;
    BSPathingCell* cell;
    uint16_t triangleIndex;
    uint8_t flags;
    uint8_t userData;
};

class BSPathing {
public:
    struct CheckLineOfSightFilter;
    bool CheckLineOfSight(BSPathingLocation& start, const NiPoint3& end, BSPathingLocation* result,
        CheckLineOfSightFilter* filter);
    bool CheckLineOfSight(BSPathingLocation& start, const NiPoint3& end, BSNavmesh* endNavmesh,
        uint16_t endTriangle, BSPathingLocation* result, CheckLineOfSightFilter* filter);
};

// src: PC_PDB_2019 0x14248e060
bool BSPathing::CheckLineOfSight(BSPathingLocation& start, const NiPoint3& end, BSNavmesh* endNavmesh,
    uint16_t endTriangle, BSPathingLocation* result, CheckLineOfSightFilter* filter)
{
    AutoMemContext context(kPathingMemory);
    BSPathingLocation endLocation;
    BSPathingLocation* location = result ? result : &endLocation;
    bool visible = CheckLineOfSight(start, end, location, filter);
    if (visible) {
        BSTSmartPointer<BSNavmesh> navmesh;
        uint16_t triangle = UINT16_MAX;
        visible = location->GetNavMeshAndTriangle(navmesh, triangle) && navmesh.get() == endNavmesh &&
            triangle == endTriangle;
    }
    return visible;
}
}   // namespace ns_BSPathing_CheckLineOfSight_BSPathfind_3

// @f4 0x14248e6b0
namespace ns_BSPathing_ComputeLineOfSightMap {
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 74; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
class MemoryManager;
extern unsigned MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool);
static inline MemoryManager *manager() {
  if (MemoryManager_Instance_uiinitFence != 2)
    MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
  return &MemoryManager_Instance_cbuffer;
}
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
};
class BSPathingLOSMap {
public:
  char NavMeshToOffsetMap[48];
  signed char *pTriangleScores;
  char NavMeshes[24];
  unsigned iTotalTriangleCount, iTotalTrianglesSeen, iTotalTrianglesUnseen;
  char extrema[4];
  NiPoint3 Center;
  float fRadius;
  long iRefCount;
  BSPathingLOSMap(NiPoint3, float);
  ~BSPathingLOSMap();
  static void *operator new(size_t n) {
    return MemoryManager_Allocate(manager(), n, 0, false);
  }
  static void operator delete(void *p) { MemoryManager_Deallocate(manager(), p, false); }
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  explicit BSTSmartPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->iRefCount);
  }
  ~BSTSmartPointer() {
    T *held = ptr;
    if (held && !_InterlockedDecrement(&held->iRefCount))
      delete held;
  }
  T *operator->() const { return ptr; }
};
class BSPathingLOSGridMap {
public:
  char gridData[64];
  BSPathingLocation Center;
  float fRadius, fSightRadius;
  NiPoint3 GetCenter() const { return Center.Location; }
  float GetRadius() const { return fRadius; }
  bool SetLOSMapFromSeenTriangles(BSTSmartPointer<BSPathingLOSMap> &);
  bool SetSeenTrianglesFromLOSMap(BSTSmartPointer<BSPathingLOSMap> &);
};
template <class T> class BSScrapArray {
public:
  void *heap;
  T *data;
  unsigned capacity, state, size;
  T &operator[](unsigned i) const { return data[i]; }
};
class BSPathing {
public:
  bool ComputeLineOfSightMapForLocation(BSPathingLocation &,
                                        BSTSmartPointer<BSPathingLOSMap> &,
                                        bool, float, float);
  bool ComputeLineOfSightMap(BSTSmartPointer<BSPathingLOSGridMap> &,
                             BSScrapArray<BSPathingLocation> &,
                             BSScrapArray<float> *);
};
// src: PC_PDB_2019 0x14248e6b0
bool BSPathing::ComputeLineOfSightMap(
    BSTSmartPointer<BSPathingLOSGridMap> &aspGridMap,
    BSScrapArray<BSPathingLocation> &aLocations,
    BSScrapArray<float> *apHeadings) {
  MemoryContext context;
  if (aspGridMap->fRadius <= 0.0f)
    return false;
  BSTSmartPointer<BSPathingLOSMap> spLosMap(
      new BSPathingLOSMap(aspGridMap->GetCenter(), aspGridMap->GetRadius()));
  aspGridMap->SetLOSMapFromSeenTriangles(spLosMap);
  __int64 count = aLocations.size;
  int locationIndex = 0;
  for (__int64 index = 0; index < count; ++locationIndex, ++index) {
    BSPathingLocation &location =
        aLocations[static_cast<unsigned>(locationIndex)];
    float heading = apHeadings ? apHeadings->data[index] : -1.0f;
    ComputeLineOfSightMapForLocation(location, spLosMap, true,
                                     aspGridMap->fSightRadius, heading);
  }
  unsigned seen = 0, unseen = 0;
  for (unsigned j = 0; j < spLosMap->iTotalTriangleCount; ++j) {
    signed char score = spLosMap->pTriangleScores[j];
    if (score != 127) {
      if (score > 0)
        ++seen;
      else
        ++unseen;
    }
  }
  spLosMap->iTotalTrianglesSeen = seen;
  spLosMap->iTotalTrianglesUnseen = unseen;
  aspGridMap->SetSeenTrianglesFromLOSMap(spLosMap);
  return true;
}
}   // namespace ns_BSPathing_ComputeLineOfSightMap

// @f4 0x1424913f0
namespace ns_BSPathing_MakeSimpleRequestFromPath {
// src: PC_PDB_2019 0x1424913f0

extern __declspec(thread) int32_t etMemContextS_2;

struct AutoMemContext
{
    int32_t iPrevContext;

    AutoMemContext(int32_t aiContext)
        : iPrevContext(etMemContextS_2)
    {
        etMemContextS_2 = aiContext;
    }

    ~AutoMemContext()
    {
        etMemContextS_2 = iPrevContext;
    }
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObj)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apObj->uiRefCount));
    }

    static void Release(T* apObj)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObj->uiRefCount)) == 0)
            apObj->DeleteThis();
    }
};

template <class T, template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;

    T* operator->() const
    {
        return pPtr;
    }

    BSTSmartPointer& operator=(T* apNew)
    {
        T* pOld = pPtr;
        if (apNew != pOld)
        {
            if (apNew)
                Policy<T>::Acquire(apNew);
            pPtr = apNew;
            if (pOld)
                Policy<T>::Release(pOld);
        }
        return *this;
    }
};

class BSPathingCell;
class BSNavmeshInfo;
class MovementMessage;
class BSPathingAvoidNodeArray;
class BSPathingLockData;

class BSPathingLocation
{
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;

    BSPathingLocation& operator=(const BSPathingLocation& aRhs);
};

struct BSVirtualPathingNode
{
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
};

class BSPathingSolution
{
public:
    uint32_t uiRefCount;
    uint32_t uiPad04;
    uint32_t uiCapacityFlags;
    uint32_t uiPad0c;
    union
    {
        BSVirtualPathingNode* pExternal;
        uint8_t kInternalBuffer[sizeof(BSVirtualPathingNode) * 2];
    };
    uint32_t uiSize;

    const BSVirtualPathingNode* GetData() const
    {
        return (uiCapacityFlags & 0x80000000u)
            ? reinterpret_cast<const BSVirtualPathingNode*>(kInternalBuffer)
            : pExternal;
    }

    const BSPathingLocation& GetLastLocation() const
    {
        uint32_t uiCount = uiSize;
        return GetData()[uiCount - 1].Location;
    }
};

struct BSPathingStart
{
    BSPathingLocation Location;
    float fTangent;
};

struct BSPathingGoal
{
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

struct BSPathingSearchAreaRestrictions
{
    NiPoint3 Center;
    float fRadius;
};

struct BSPathingRestrictions
{
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

struct BSPathingSearchParameters
{
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    uint16_t uiRetryCount;
    uint16_t uiFlags;
};

struct BSPathingActorAttributes
{
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData, BSTSmartPointerIntrusiveRefCount> spLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};

struct BSPathingMovementParameters
{
    uint64_t uiReserved00;
    uint64_t uiReserved08;
    uint64_t uiReserved10;
    uint32_t uiFlags;

    void SetFlag(uint32_t auiFlag)
    {
        uiFlags |= auiFlag;
    }
};

class BSPathingRequest
{
public:
    virtual ~BSPathingRequest();

    void DeleteThis()
    {
        delete this;
    }

    uint32_t uiRefCount;
    uint32_t uiPad0c;
    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingMovementParameters MovementParameters;
    BSPathingActorAttributes ActorAttributes;
    uint64_t aTrailingData[8];

    BSPathingRequest();

    void SetStartLocation(const BSPathingLocation& aLocation)
    {
        uint8_t uiSaved = Start.Location.uiClientData;
        Start.Location = aLocation;
        Start.Location.uiClientData = uiSaved;
    }

    void SetGoalLocation(const BSPathingLocation& aLocation)
    {
        uint8_t uiSaved = Goal.Location.uiClientData;
        Goal.Location = aLocation;
        Goal.Location.uiClientData = uiSaved;
    }

    static void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    static void operator delete(void* apMem)
    {
        MemoryManager::Instance().Deallocate(apMem, false);
    }
};

class BSPathing
{
public:
    virtual ~BSPathing();

    bool MakeSimpleRequestFromPath(
        const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspPath,
        BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRetRequest) const;
};

bool BSPathing::MakeSimpleRequestFromPath(
    const BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount>& aspPath,
    BSTSmartPointer<BSPathingRequest, BSTSmartPointerIntrusiveRefCount>& aspRetRequest) const
{
    AutoMemContext kMemContext(0x4a);

    bool bResult = false;
    BSPathingSolution* pPath = aspPath.pPtr;
    if (pPath && pPath->uiSize > 1)
    {
        aspRetRequest = new BSPathingRequest();
        aspRetRequest->SetStartLocation(aspPath->GetData()[0].Location);
        aspRetRequest->SetGoalLocation(aspPath->GetLastLocation());
        aspRetRequest->MovementParameters.SetFlag(0x800);
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSPathing_MakeSimpleRequestFromPath

// @f4 0x142492800
namespace ns_BSPathing_PiecewiseSmoothPath_BSPathfind {
struct RefCountedObj
{
    virtual ~RefCountedObj();
    volatile long refCount;
};

struct BSPathSmootherRayCastParams
{
    uint64_t field00;
    RefCountedObj* ptr;
    uint64_t field10;

    BSPathSmootherRayCastParams() : ptr(0) {}
    ~BSPathSmootherRayCastParams()
    {
        RefCountedObj* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
        {
            delete p;
        }
    }
};

struct PathSmootherRayCastUsePreferredTris;
void PathSmootherRayCastUsePreferredTris_ctor(PathSmootherRayCastUsePreferredTris* self, const BSPathSmootherRayCastParams& params);
void PathSmootherRayCastUsePreferredTris_dtor(PathSmootherRayCastUsePreferredTris* self);

struct PathSmootherRayCastUsePreferredTris
{
    uint8_t data[0x28];

    explicit PathSmootherRayCastUsePreferredTris(const BSPathSmootherRayCastParams& params)
    {
        PathSmootherRayCastUsePreferredTris_ctor(this, params);
    }

    ~PathSmootherRayCastUsePreferredTris()
    {
        PathSmootherRayCastUsePreferredTris_dtor(this);
    }
};

struct BSPathingRequest;
struct BSPathingSolution;
struct NiPoint3;
struct NodesArray;
struct LinksArray;
struct BSPathing;

void BSPathingRequest_GetSmoothingParameters(const BSPathingRequest* req, BSPathSmootherRayCastParams& outParams);
bool BSPathing_PiecewiseSmoothPath_BSPathfind_2(
    const BSPathing* pathing,
    BSPathingRequest& arRequest,
    BSPathingSolution& arSolution,
    PathSmootherRayCastUsePreferredTris& arSmoother,
    const NiPoint3& arStartLocation,
    const NiPoint3& arGoalLocation,
    const NodesArray& arNodes,
    const LinksArray& arLinks);

struct BSPathing
{
    // src: PC_PDB_2019 0x142492800
    bool PiecewiseSmoothPath(
        BSPathingRequest& arRequest,
        BSPathingSolution& arSolution,
        const NiPoint3& arStartLocation,
        const NiPoint3& arGoalLocation,
        const NodesArray& arNodes,
        const LinksArray& arLinks) const;
};

bool BSPathing::PiecewiseSmoothPath(
    BSPathingRequest& arRequest,
    BSPathingSolution& arSolution,
    const NiPoint3& arStartLocation,
    const NiPoint3& arGoalLocation,
    const NodesArray& arNodes,
    const LinksArray& arLinks) const
{
    BSPathSmootherRayCastParams params;
    BSPathingRequest_GetSmoothingParameters(&arRequest, params);
    PathSmootherRayCastUsePreferredTris smoother(params);
    return BSPathing_PiecewiseSmoothPath_BSPathfind_2(this, arRequest, arSolution, smoother, arStartLocation, arGoalLocation, arNodes, arLinks);
}
}   // namespace ns_BSPathing_PiecewiseSmoothPath_BSPathfind

// @f4 0x1424929c0
namespace ns_BSPathing_PiecewiseSmoothPath_BSPathfind_3 {
class BSPathingNode;
class BSPathingSolution;
class NiPoint3;
class ScrapHeap;
struct BSFastNavmeshEdgeHandle;
struct BSFastNavmeshTriLocation;
struct IPathingNodeGenerator;
struct IPathSmootherRayCast;
struct ISmoothingRayValidator;
struct TrianglePathSegment;
struct TrianglePathSplitData;

class BSPathingRequest {
public:
    float GetActorRadius() const { return actorRadius; }

private:
    unsigned char requestFields[0xc0];
    float actorRadius;
};

class BSScrapArrayAllocator {
protected:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// The shared array-base header does not declare this constructor.
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray();
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct GenerateNodeForArcParameters {
    GenerateNodeForArcParameters();

    float arcSettings[4];
};

struct ITrianglePathSplitter {
    virtual ~ITrianglePathSplitter() {}
    virtual bool ShouldSplit(const BSFastNavmeshTriLocation& current, const BSFastNavmeshEdgeHandle& edge,
                             const BSFastNavmeshTriLocation& next, TrianglePathSplitData& split) = 0;
    virtual bool GetRayValidatorAndNodeGeneratorForSegment(const TrianglePathSegment& segment,
                                                          BSScrapArray<BSPathingNode>& nodes,
                                                          ISmoothingRayValidator*& validator,
                                                          IPathingNodeGenerator*& generator) = 0;
};

struct TrianglePathWaterAndLedgeSplitter : ITrianglePathSplitter {
    TrianglePathWaterAndLedgeSplitter(const BSPathingRequest& request, float radius)
        : request(request), actorRadius(radius)
    {}

    virtual ~TrianglePathWaterAndLedgeSplitter();
    virtual bool ShouldSplit(const BSFastNavmeshTriLocation& current, const BSFastNavmeshEdgeHandle& edge,
                             const BSFastNavmeshTriLocation& next, TrianglePathSplitData& split);
    virtual bool GetRayValidatorAndNodeGeneratorForSegment(const TrianglePathSegment& segment,
                                                          BSScrapArray<BSPathingNode>& nodes,
                                                          ISmoothingRayValidator*& validator,
                                                          IPathingNodeGenerator*& generator);

    const BSPathingRequest& request;
    float actorRadius;
    GenerateNodeForArcParameters arcParameters;
    BSScrapArray<ISmoothingRayValidator*> rayValidators;
    BSScrapArray<IPathingNodeGenerator*> nodeGenerators;
};

class BSPathing {
public:
    bool PiecewiseSmoothPath(BSPathingRequest& request, BSPathingSolution& solution, IPathSmootherRayCast& rayCast,
                             const NiPoint3& start, const NiPoint3& goal,
                             BSScrapArray<BSFastNavmeshEdgeHandle>& segmentEdges,
                             const BSScrapArray<BSFastNavmeshTriLocation>& triangles,
                             const BSScrapArray<BSFastNavmeshEdgeHandle>& edges) const;
    bool PiecewiseSmoothPath(BSPathingRequest& request, BSPathingSolution& solution, IPathSmootherRayCast& rayCast,
                             ITrianglePathSplitter& splitter, const NiPoint3& start, const NiPoint3& goal,
                             BSScrapArray<BSFastNavmeshEdgeHandle>& segmentEdges,
                             const BSScrapArray<BSFastNavmeshTriLocation>& triangles,
                             const BSScrapArray<BSFastNavmeshEdgeHandle>& edges) const;
};

// src: PC_PDB_2019 0x1424929c0
bool BSPathing::PiecewiseSmoothPath(BSPathingRequest& request, BSPathingSolution& solution,
                                    IPathSmootherRayCast& rayCast, const NiPoint3& start, const NiPoint3& goal,
                                    BSScrapArray<BSFastNavmeshEdgeHandle>& segmentEdges,
                                    const BSScrapArray<BSFastNavmeshTriLocation>& triangles,
                                    const BSScrapArray<BSFastNavmeshEdgeHandle>& edges) const
{
    TrianglePathWaterAndLedgeSplitter splitter(request, request.GetActorRadius());
    return PiecewiseSmoothPath(request, solution, rayCast, splitter, start, goal, segmentEdges, triangles, edges);
}
}   // namespace ns_BSPathing_PiecewiseSmoothPath_BSPathfind_3

// @f4 0x142498480
namespace ns_ForEachEdgeWithinRadius_BSPathfind {
struct QueueAllocator {
  void *heap;
  void BSTObjectArenaScrapAllocBase_ctor();
  QueueAllocator() { BSTObjectArenaScrapAllocBase_ctor(); }
};
template <class T> struct ChunkQueue {
  struct Chunk {
    T entries[32];
    Chunk *next;
  };
  struct Iterator {
    T *entry;
    Chunk *block;
    Iterator(T *p, Chunk *c) : entry(p), block(c) {}
    T &operator*() const { return *entry; }
    bool operator!=(const Iterator &other) const {
      return entry != other.entry;
    }
    Iterator &operator++() {
      if (++entry >= block->entries + 32) {
        block = block->next;
        if (block)
          entry = block->entries;
      }
      return *this;
    }
  };
  QueueAllocator allocator;
  Chunk *head, **tailLink, *tail, *freeBlocks;
  T *write, *read;
  unsigned count;
  ChunkQueue()
      : head(0), tailLink(&head), tail(0), freeBlocks(0), write(0), read(0),
        count(0) {}
  Iterator end() const {
    T *limit = write;
    if (tail && limit >= tail->entries + 32 && tail->next)
      limit = tail->next->entries;
    return Iterator(limit, 0);
  }
  Iterator begin() const {
    return read == write ? end() : Iterator(head ? read : 0, head);
  }
};

class BSNavmesh {
public:
  struct Methods {
    void (*destroy)(BSNavmesh *, unsigned);
  } *methods;
  long references;
};
struct MeshRef {
  BSNavmesh *ptr;
  MeshRef(const MeshRef &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->references);
  }
};
struct MeshQueue : ChunkQueue<MeshRef> {
  void BSTObjectArena_dtor_BGSProcedureRange();
};
class BSPathingLocation {
public:
  NiPoint3 Location;
};
struct MeshWorld {
  struct Methods {
    void *other[7];
    void (*nearby)(MeshWorld *, const BSPathingLocation &, float, MeshQueue &);
  } *methods;
};
extern MeshWorld *BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS;
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 71; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
extern const void *FindTriangleForLocationTraversableFilter_vftable[];
struct FindTriangleForLocationTraversableFilter {
  const void **methods;
  float distance, height;
  unsigned char flags;
  FindTriangleForLocationTraversableFilter(unsigned char traversal)
      : methods(FindTriangleForLocationTraversableFilter_vftable), distance(0.0f), height(64.0f),
        flags(traversal) {
    if (traversal & 8)
      distance = FLT_MAX;
  }
};
bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(BSPathingLocation *,
                   FindTriangleForLocationTraversableFilter &);
struct BSNavmeshTriangle;
namespace BSPathing {
struct EdgeFoundVisitor;
}
typedef bool SelectEdge(BSNavmesh *, unsigned short, int,
                        const BSNavmeshTriangle &, unsigned char);
bool ForEachEdgeWithinRadius_BSPathfind_2(SelectEdge &, const MeshRef &, const NiPoint3 &, float,
                   unsigned char, BSPathing::EdgeFoundVisitor &);
namespace {
// src: PC_PDB_2019 0x142498480
template <class F>
void ForEachEdgeWithinRadius(F &arSelectionFunctor,
                             BSPathingLocation &arLocation, float afRadius,
                             unsigned char aucActorTraversalFlags,
                             BSPathing::EdgeFoundVisitor &arVisitor) {
  MemoryContext context;
  FindTriangleForLocationTraversableFilter filter(aucActorTraversalFlags);
  bool more = BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(&arLocation, filter);
  if (more) {
    MeshQueue meshesA;
    BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS->methods->nearby(BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS, arLocation, afRadius,
                                   meshesA);
    for (const MeshRef &source : meshesA) {
      MeshRef cur(source);
      BSNavmesh *owned = cur.ptr;
      if (!more) {
        if (owned && !_InterlockedDecrement(&owned->references))
          cur.ptr->methods->destroy(cur.ptr, 1);
        break;
      }
      more = ForEachEdgeWithinRadius_BSPathfind_2(arSelectionFunctor, cur, arLocation.Location,
                           afRadius, aucActorTraversalFlags, arVisitor);
      if (owned && !_InterlockedDecrement(&owned->references))
        cur.ptr->methods->destroy(cur.ptr, 1);
    }
    meshesA.BSTObjectArena_dtor_BGSProcedureRange();
  }
}
template void
ForEachEdgeWithinRadius<SelectEdge>(SelectEdge &, BSPathingLocation &, float,
                                    unsigned char,
                                    BSPathing::EdgeFoundVisitor &);
} // namespace
}   // namespace ns_ForEachEdgeWithinRadius_BSPathfind

// @f4 0x14249b1f0
namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_ConstructDefaultItems {
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
    BSScrapArrayAllocator() : pScrapHeap(nullptr), pBuffer(nullptr), uiAllocSize(0) {}
};

extern void BSTArrayBase_ctor(BSTArrayBase*);
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned, unsigned);
public:
    BSTArray() { BSTArrayBase_ctor(this); }
};

struct PathEndpoint {
    unsigned char triangleLocation[32];
    void* pathData;
    PathEndpoint() : pathData(nullptr) {}
};
struct SegmentTriangle;
struct SegmentEdge;
struct TrianglePathSegment {
    PathEndpoint start, end;
    BSTArray<SegmentTriangle, BSScrapArrayAllocator> triangles;
    BSTArray<SegmentEdge, BSScrapArrayAllocator> edges;
};
template<>
// src: PC_PDB_2019 0x14249b1f0
void BSTArray<TrianglePathSegment, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    TrianglePathSegment* next = static_cast<TrianglePathSegment*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) TrianglePathSegment;
}
}   // namespace ns_BSTArray_TrianglePathSegment_BSScrapArrayAllocator_ConstructDefaultItems

// @f4 0x14249b410
namespace ns_GatherOpenEdges_BSNavmesh_u_short_int_BSNavmeshTriangle_u_char {
struct BSNavmeshTriangle {
	unsigned short Vertices[3];
	unsigned short Triangles[3];
	float fHeight;
	unsigned int TriangleFlags;
	unsigned char ucTraversalFlags;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount>
class BSTSmartPointer {
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer()
	{
		T* p = pPtr;
		if (p && _InterlockedExchangeAdd(&p->uiRefCount, -1) - 1 == 0)
			delete p;
	}
	T* operator->() const { return pPtr; }
	T* pPtr;
};

class BSNavmesh {
public:
	virtual ~BSNavmesh();
	volatile long uiRefCount;
	char pad0c[0x28 - 0x0c];
	BSNavmeshTriangle* pTriangles;
	unsigned int uiTrianglesCapacity;
	unsigned int uiTrianglesSize;

	bool GetMatchingTri(unsigned short ausTri, int aiEdge, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>& arspMesh, unsigned short& arusTri);
};

__declspec(noalias) bool TraversalFlagsAreCompatible(unsigned char a, unsigned char b);

// src: PC_PDB_2019 0x14249b410 (`anonymous namespace'::GatherOpenEdges)
bool GatherOpenEdges_BSNavmesh_u_short_int_BSNavmeshTriangle_u_char(BSNavmesh* apNavmesh, unsigned short ausTri, int aiEdge, const BSNavmeshTriangle& arTriangle, unsigned char aucActorTraversalFlags)
{
	bool bOpen = arTriangle.Triangles[aiEdge] == 0xFFFF;
	if (!bOpen) {
		bOpen = true;
		BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spotherMesh;
		unsigned short usotherTri = 0xFFFF;
		if (apNavmesh->GetMatchingTri(ausTri, aiEdge, spotherMesh, usotherTri)) {
			const BSNavmeshTriangle* pTri = &spotherMesh->pTriangles[usotherTri];
			if (pTri)
				bOpen = !TraversalFlagsAreCompatible(aucActorTraversalFlags, pTri->ucTraversalFlags);
		}
	}
	return bOpen;
}
}   // namespace ns_GatherOpenEdges_BSNavmesh_u_short_int_BSNavmeshTriangle_u_char

// @f4 0x142c01fd0
namespace ns_atexit_fTangentMagnitudeForPathEndpoints {
// src: PC_PDB_2019 0x142b38b10: fTangentMagnitudeForPathEndpoints. One definition, two functions: its dynamic initializer 0x142b38b10 and its atexit
// destructor 0x142c01fd0.
SettingT<INISettingCollection> fTangentMagnitudeForPathEndpoints("fTangentMagnitudeForPathEndpoints:Pathfinding", 1.0f);
}   // namespace ns_atexit_fTangentMagnitudeForPathEndpoints
