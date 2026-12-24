// Functions of bspathfinding/BSPathBuilder in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdlib.h>
#include <float.h>
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include <new>

// @f4 0x142524c70
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathBuilder_BuildPathToValidNavMeshTriangle {
#define BSTARRAY_SPECIAL_MEMBERS

class BSNavmeshInfo;
class BSPathingCell;
class MovementMessage;
template <class T, class Allocator> class BSTArray;

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer();
    BSTSmartPointer& operator=(const BSTSmartPointer& aOther)
    {
        if (aOther.pPtr != pPtr)
        {
            T* pOld = pPtr;
            T* pNew = aOther.pPtr;
            if (pNew)
                _InterlockedIncrement(&pNew->uiRefCount);
            pPtr = pNew;
            if (pOld && _InterlockedDecrement(&pOld->uiRefCount) == 0)
                delete pOld;
        }
        return *this;
    }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (layout)
class BSPathingLocation
{
public:
    BSPathingLocation();
    BSPathingLocation(const BSPathingLocation& arLocation);
    ~BSPathingLocation();
    BSPathingLocation& operator=(const BSPathingLocation& arLocation);

    NiPoint3 Location;                                                   // 0x00
    const BSNavmeshInfo* pNavMesh;                                       // 0x10
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;   // 0x18
    BSTSmartPointer<BSPathingCell> spCell;                               // 0x20
    unsigned short usTriangle;                                           // 0x28
    unsigned char uiFlags;                                               // 0x2a
    unsigned char uiClientData;                                          // 0x2b
};

struct BSNavmeshEdgeLocation
{
    const BSNavmeshInfo* pNavMesh;
    unsigned short usTriangle;
    uint16_t uiUnknown0A;   // meaning unknown
    uint32_t uiUnknown0C;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    NiPoint3 Location;
};

class BSPathingNode
{
public:
    ~BSPathingNode();

    BSPathingLocation Location;              // 0x00
    BSTSmartPointer<MovementMessage> spAction;   // 0x30
    NiPoint3 Tangent;                        // 0x38
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->data)
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }

    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& arArray) const;

    template <class Arg>
    uint32_t Add(Arg aItem);

    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(this->data) + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (layouts of the members up to ActorAttributes)
class BSPathingStart
{
public:
    BSPathingLocation Location;   // 0x00
    float fTangent;               // 0x30  src: reasoned
};

class BSPathingGoal
{
public:
    NiPoint3 TargetPoint;             // 0x00
    float fTargetAngleTolerance;      // 0x0c
    BSPathingLocation Location;       // 0x10
    float fZDelta;                    // 0x40
    float fGoalRadius;                // 0x44
    float fNormalizedSpeedAtGoal;     // 0x48
};

class BSPathingRestrictions
{
public:
    unsigned __int64 uiUnknown00, uiUnknown08, uiUnknown10;   // meaning unknown
};

class BSPathingSearchParameters
{
public:
    unsigned __int64 uiUnknown00, uiUnknown08;   // meaning unknown
};

class BSPathingActorAttributes
{
public:
    float fRadius;                    // 0x00  src: reasoned
    float fHeight;                    // 0x04  src: reasoned
    float fFloatHeight;               // 0x08  src: reasoned
    void* pUnknown10;                 // 0x10  meaning unknown
    unsigned int uiData;              // 0x18  src: reasoned
    unsigned char ucTraversalFlags;   // 0x1c  src: reasoned
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    BSPathingStart Start;                          // 0x10
    BSPathingGoal Goal;                            // 0x48
    BSPathingRestrictions Restrictions;            // 0x98
    BSPathingSearchParameters SearchParameters;    // 0xb0
    BSPathingActorAttributes ActorAttributes;      // 0xc0
};

enum RAYCASTPATH_RESULT
{
    RAYCASTPATH_IN_PROGRESS = 0,   // src: reasoned
    RAYCASTPATH_SUCCESS = 1,       // src: reasoned
    RAYCASTPATH_FAILED = 2         // src: reasoned
};

class BSPathing
{
public:
    enum FIND_CLOSEST_EDGES_RESULT
    {
        FIND_CLOSEST_EDGES_NONE = 0,        // src: reasoned
        FIND_CLOSEST_EDGES_ON_NAVMESH = 1,  // src: reasoned
        FIND_CLOSEST_EDGES_FOUND = 2        // src: reasoned
    };

    FIND_CLOSEST_EDGES_RESULT FindClosestEdges(BSPathingLocation& arLocation, unsigned char aucTraversalFlags,
                                               unsigned int auiMaxEdges, BSScrapArray<BSNavmeshEdgeLocation>& arEdges);
};

namespace BSPathManagerUtils
{
    bool QIsTaskletThread();
}

class BSPathManager
{
public:
    static BSPathManager* QInstance();
    RAYCASTPATH_RESULT GetRayCastPathToNavMesh(const BSTSmartPointer<BSPathingRequest>& aspRequest,
                                               const BSScrapArray<BSNavmeshEdgeLocation>& arEdges,
                                               const BSPathingLocation& arStartLocation,
                                               BSScrapArray<BSPathingNode>& arRetPath, bool abStart);
};

// src: PC_PDB_2019 0x142524c70 (BSRayCastPathRequest, a callee name); layout reasoned from this function's stack use
struct BSRayCastPathRequest
{
    ~BSRayCastPathRequest();

    unsigned int uiMode;                                               // 0x00
    BSTSmartPointer<BSPathingRequest> spRequest;                       // 0x08
    BSPathingLocation GoalLocation;                                    // 0x10
    BSPathingLocation StartLocation;                                   // 0x40
    BSTArray<BSNavmeshEdgeLocation, BSTArrayHeapAllocator> EdgesA;     // 0x70
};

// src: reasoned (layout from this function's stack use)
struct BSRayCastPath
{
    unsigned __int64 uiUnknown00;                              // meaning unknown
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> PathA;      // 0x08
};

class BSPathingSearchRayCast
{
public:
    BSPathingSearchRayCast(float afTimeLimit);
    virtual ~BSPathingSearchRayCast();
    RAYCASTPATH_RESULT BuildPath(BSRayCastPathRequest& arRequest, BSRayCastPath& arRetPath);

    // layout from the constructor 0x142555620; names are guesses
    BSPathingLocation CurrentLocation;      // 0x08
    BSPathingLocation NextLocation;         // 0x38
    void* pUnknown68;                       // 0x68  meaning unknown
    unsigned __int64 uiUnknown70, uiUnknown78, uiUnknown80, uiUnknown88;   // meaning unknown
    unsigned int uiUnknown90;               // 0x90  meaning unknown
    unsigned __int64 uiUnknown98;           // 0x98  meaning unknown
    unsigned __int64 uiUnknownA0;           // 0xa0  meaning unknown
    unsigned __int64 uiStartTime;           // 0xa8  set from a timer call when a time limit is given
    __int64 iTimeLimit;                     // 0xb0  the constructor's float scaled to timer units
    float fUnknownB8;                       // 0xb8  256.0 by default
    float fUnknownBC;                       // 0xbc  32.0 by default
    float fUnknownC0;                       // 0xc0  meaning unknown
    unsigned __int64 uiUnknownC8;           // 0xc8  meaning unknown
};

class IPathBuilder
{
public:
    virtual ~IPathBuilder();
};

class BSPathBuilder : public IPathBuilder
{
public:
    RAYCASTPATH_RESULT BuildPathToValidNavMeshTriangle(BSPathingLocation& aStartLocation, BSScrapArray<BSPathingNode>& aRetPath,
                                                       bool abStart, BSScrapArray<BSNavmeshEdgeLocation>& aRetEdges);

private:
    bool FindClosestOpenEdge(BSPathingLocation aLocation, BSPathingLocation& arRetLocation, bool abStart);

public:
    BSPathingLocation StartLocation;          // 0x08
    BSTSmartPointer<BSPathingRequest> spRequest;   // 0x38
};

extern bool bUseRayCasts_uValue_str;
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;   // BSPathing::pInstanceS
extern float real_7f7fffff;

// src: PC_PDB_2019 0x142524c70
RAYCASTPATH_RESULT BSPathBuilder::BuildPathToValidNavMeshTriangle(BSPathingLocation& aStartLocation,
                                                                  BSScrapArray<BSPathingNode>& aRetPath, bool abStart,
                                                                  BSScrapArray<BSNavmeshEdgeLocation>& aRetEdges)
{
    if (bUseRayCasts_uValue_str)
    {
        switch (BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->FindClosestEdges(aStartLocation, spRequest->ActorAttributes.ucTraversalFlags, 10, aRetEdges))
        {
        case BSPathing::FIND_CLOSEST_EDGES_FOUND:
            if (BSPathManagerUtils::QIsTaskletThread())
            {
                return BSPathManager::QInstance()->GetRayCastPathToNavMesh(spRequest, aRetEdges, aStartLocation, aRetPath,
                                                                           abStart);
            }
            else
            {
                BSRayCastPathRequest rayCastRequest;
                rayCastRequest.StartLocation = aStartLocation;
                rayCastRequest.uiMode = !abStart;
                rayCastRequest.spRequest = spRequest;
                aRetEdges.CopyTo(rayCastRequest.EdgesA);

                BSRayCastPath retPath;
                BSPathingSearchRayCast rayCastSearch(real_7f7fffff);
                RAYCASTPATH_RESULT eResult = RAYCASTPATH_SUCCESS;
                RAYCASTPATH_RESULT eSearchResult = rayCastSearch.BuildPath(rayCastRequest, retPath);
                while (eSearchResult == RAYCASTPATH_IN_PROGRESS)
                    eSearchResult = rayCastSearch.BuildPath(rayCastRequest, retPath);

                if (eSearchResult == RAYCASTPATH_SUCCESS)
                    retPath.PathA.CopyTo(aRetPath);
                else
                    eResult = RAYCASTPATH_FAILED;
                return eResult;
            }
        case BSPathing::FIND_CLOSEST_EDGES_ON_NAVMESH:
            aRetPath.Add(aStartLocation);
            return RAYCASTPATH_SUCCESS;
        case BSPathing::FIND_CLOSEST_EDGES_NONE:
            return RAYCASTPATH_FAILED;
        }
        return RAYCASTPATH_FAILED;
    }

    RAYCASTPATH_RESULT eResult;
    BSPathingLocation goalLoc;
    if (FindClosestOpenEdge(aStartLocation, goalLoc, abStart))
    {
        aRetPath.Add(aStartLocation);
        aRetPath.Add(goalLoc);
        eResult = RAYCASTPATH_SUCCESS;
    }
    else
    {
        eResult = RAYCASTPATH_FAILED;
    }
    return eResult;
}
}   // namespace ns_BSPathBuilder_BuildPathToValidNavMeshTriangle
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142524f60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathBuilder_BuildStraightPathUsingRayCasts {
#define BSTARRAY_SPECIAL_MEMBERS

enum RAYCASTPATH_RESULT { Pending, Success, Failure };
class BSPathingLocation {
public:
  NiPoint3 Location;
  const class BSNavmeshInfo *pNavMesh;
  const void *pNavMeshes;
  class BSPathingCell *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation();
  BSPathingLocation &operator=(const BSPathingLocation &);
  ~BSPathingLocation();
};
class BSPathingNode {
public:
  BSPathingLocation Location;
  void *spActionAtNode;
  NiPoint3 Tangent;
  ~BSPathingNode();
};
template <class T> class BSScrapArray;
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long refs;
};
template <class T> struct PathArray : BSTArrayHeapAllocator, BSTArrayBase {
  __forceinline ~PathArray() {
    T *node = static_cast<T *>(data);
    if (node) {
      if (size) {
        size_t count = size;
        do {
          node->~T();
          ++node;
        } while (--count);
      }
      Deallocate();
      size = 0;
    }
  }
};
struct EdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
  ~EdgeArray() { if (data) { Deallocate(); size = 0; } }
};
struct RequestPtr {
  BSPathingRequest *ptr;
  RequestPtr() : ptr(0) {}
  ~RequestPtr() {
    BSPathingRequest *old = ptr;
    if (old && !_InterlockedDecrement(&old->refs)) delete old;
  }
  void assign(BSPathingRequest *next) {
    BSPathingRequest *old = ptr;
    if (next != old) {
      if (next) _InterlockedIncrement(&next->refs);
      ptr = next;
      if (old && !_InterlockedDecrement(&old->refs)) delete old;
    }
  }
};
struct BSRayCastPathRequest {
  int eType;
  RequestPtr spInitialPathRequest;
  BSPathingLocation StartLocation, GoalLocation;
  EdgeArray Edges;

};
struct BSRayCastPath {
  int eType;
  RAYCASTPATH_RESULT eResult;
  PathArray<BSPathingNode> Nodes;
};
class BSPathingSearchRayCast {
public:
  virtual ~BSPathingSearchRayCast();
  char searchState[192];
  BSPathingSearchRayCast(float);
  RAYCASTPATH_RESULT BuildPath(BSRayCastPathRequest &, BSRayCastPath &);
};

class BSPathManager;
extern BSPathManager BSPathManager_QInstance_instance;
extern unsigned BSPathManager_QInstance_local_static_guard;
extern void BSPathManager_ctor(BSPathManager *);
extern void atexit_BSPathManager_QInstance_instance();
extern bool bUseRayCasts_uValue_str;
namespace BSPathManagerUtils { bool QIsTaskletThread(); }
extern RAYCASTPATH_RESULT BSPathManager_GetRayCastPath(BSPathManager *, const RequestPtr &, const BSPathingLocation &, const BSPathingLocation &, BSScrapArray<BSPathingNode> &);
extern bool BSTArray_CopyTo_BSTArray_BSPathingNode_BSScrapArrayAllocator(const PathArray<BSPathingNode> *, BSScrapArray<BSPathingNode> &);
class BSPathBuilder {
  void *pathBuilderVirtuals;
  BSPathingLocation StartLocation;
  RequestPtr spRequest;
  RAYCASTPATH_RESULT BuildStraightPathUsingRayCasts(BSPathingLocation &, BSPathingLocation &, BSScrapArray<BSPathingNode> &);
};

RAYCASTPATH_RESULT BSPathBuilder::BuildStraightPathUsingRayCasts(BSPathingLocation &aStartLocation,
    BSPathingLocation &aGoalLocation, BSScrapArray<BSPathingNode> &aRetPath) {
  if (bUseRayCasts_uValue_str) {
    if (BSPathManagerUtils::QIsTaskletThread()) {
      if (!(BSPathManager_QInstance_local_static_guard & 1)) {
        BSPathManager_QInstance_local_static_guard |= 1;
        BSPathManager_ctor(&BSPathManager_QInstance_instance);
        atexit(atexit_BSPathManager_QInstance_instance);
      }
      return BSPathManager_GetRayCastPath(&BSPathManager_QInstance_instance, spRequest, aStartLocation, aGoalLocation, aRetPath);
    }
    BSRayCastPathRequest request;
    request.StartLocation = aStartLocation;
    request.GoalLocation = aGoalLocation;
    request.eType = 2;
    request.spInitialPathRequest.assign(spRequest.ptr);
    BSRayCastPath path;
    BSPathingSearchRayCast search(FLT_MAX);
    if (search.BuildPath(request, path) == Success) {
      BSTArray_CopyTo_BSTArray_BSPathingNode_BSScrapArrayAllocator(&path.Nodes, aRetPath);
      return Success;
    }
    return Failure;
  }
  return Failure;
}
}   // namespace ns_BSPathBuilder_BuildStraightPathUsingRayCasts
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142527000
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathBuilder_CheckStraightPath {
#define BSTARRAY_SPECIAL_MEMBERS
class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned capacity : 31;
    unsigned local : 1;
    union { void* heap; uint64_t inlineFilters[8]; };
    void Deallocate();
};
class FilterStorage : public BSTSmallArrayHeapAllocatorCore {
public:
    FilterStorage() {
        BSTSmallArrayHeapAllocatorCore* core = this;
        core->capacity = 0;
        core->local = 1;
    }
};
struct TriangleFilters : FilterStorage, BSTArrayBase {
    void* context;
    TriangleFilters() : context(0) {}
    ~TriangleFilters() {
        if (local) {
            Deallocate();
            size = 0;
        } else if (heap) {
            Deallocate();
            size = 0;
        }
    }
};
class BSPathingLocation {public: float position[3]; const void* navMesh; const void* navMeshes; void* cell; unsigned short triangle; unsigned char flags, clientData;};
class BSPathingRequest;
struct RequestPtr { BSPathingRequest* request; void CreateFilters(TriangleFilters&) const; };
class BSPathingSolution;
class BSPathing { public:
    struct CheckLineOfSightFilter { virtual ~CheckLineOfSightFilter() {} };
    bool BuildStraightPath(BSPathingLocation&, BSPathingLocation&, const BSPathingRequest&, CheckLineOfSightFilter&, BSPathingSolution*) const;
};
namespace {
class CheckLineOfSightTriangleFlagFiltersAdapter : public BSPathing::CheckLineOfSightFilter {
public:
    explicit CheckLineOfSightTriangleFlagFiltersAdapter(TriangleFilters& filters) : flags(filters) {}
    TriangleFilters& flags;
};
}
extern BSPathing* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
class BSPathBuilder { public: virtual ~BSPathBuilder(); BSPathingLocation StartLocation; RequestPtr spRequest;
    bool CheckStraightPath(BSPathingLocation&, BSPathingLocation&) const;
};
// src: PC_PDB_2019 0x142527000
bool BSPathBuilder::CheckStraightPath(BSPathingLocation& aStartLocation, BSPathingLocation& aGoalLocation) const {
    TriangleFilters flagFilters;
    spRequest.CreateFilters(flagFilters);
    CheckLineOfSightTriangleFlagFiltersAdapter triangleFlagsAdapter(flagFilters);
    return BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->BuildStraightPath(aStartLocation, aGoalLocation, *spRequest.request, triangleFlagsAdapter, 0);
}
}   // namespace ns_BSPathBuilder_CheckStraightPath
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x142527b60
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_UseAllLoadedNavmeshes {
#define BSTARRAY_SPECIAL_MEMBERS

class BSNavmeshInfo;
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
};

// src: PC_PDB_2019 0x1424acdf0 (BSNavmesh::QNavmeshInfo)
BSNavmeshInfo* BSNavmesh_QNavmeshInfo(BSNavmesh* apNavmesh);

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apObject)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&apObject->uiRefCount));
    }

    static void Release(T* apObject)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&apObject->uiRefCount)) == 0)
            delete apObject;
    }
};

template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    BSTSmartPointer& operator=(const BSTSmartPointer& arOther)
    {
        T* pOld = pPtr;
        T* pNew = arOther.pPtr;
        if (pOld != pNew)
        {
            if (pNew)
                RefManager<T>::Acquire(pNew);
            pPtr = pNew;
            if (pOld)
                RefManager<T>::Release(pOld);
        }
        return *this;
    }

    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject)
            RefManager<T>::Release(pObject);
    }

    T* pPtr;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    K Key;
    V Value;
};

template <class K, class V, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<K, V>
{
    BSTScatterTableEntry* pNext;
};

template <class K> struct BSTScatterTableDefaultHashPolicy {};

template <class Entry> struct BSTScatterTableScrapAllocator
{
    ScrapHeap* pScrapHeap;
};

template <class K, class V, template <class, class> class Storage, class Hash, class Alloc, unsigned N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
    typedef Hash HashPolicy;
    typedef Alloc Allocator;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::HashPolicy
{
public:
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    typename Traits::Entry* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::Allocator
{
public:
    typedef typename Traits::Entry Entry;

    struct ConstIterator
    {
        const Entry* pCurrent;
        const Entry* pEnd;

        void operator++()
        {
            do
            {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
        }

        bool operator!=(const ConstIterator& arOther) const
        {
            return pCurrent != arOther.pCurrent;
        }

        explicit ConstIterator(const Entry* apEnd) : pCurrent(apEnd), pEnd(apEnd) {}
        explicit ConstIterator(const BSTScatterTableBase& arTable)
            : pCurrent(0), pEnd(0)
        {
            Entry* pTable = arTable.pTable;
            if (pTable)
            {
                pCurrent = pTable;
                pEnd = pTable + arTable.uiSize;
                while (pCurrent < pEnd ? pCurrent->pNext == 0 : false) // Q14: Keep the initial scan test at the loop head.
                    ++pCurrent;
            }
        }
    };

    ConstIterator begin() const { return ConstIterator(*this); }
    ConstIterator end() const { return ConstIterator(pTable ? pTable + this->uiSize : 0); }

    Entry* pTable;
};

template <class K, class V>
struct BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<K>,
          BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class K, class V, class Table>
struct BSTHashMapTraits
{
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class K, class V>
class BSTScrapHashMap : public BSTHashMapBase<BSTHashMapTraits<K, V, BSTDefaultScrapScatterTable<K, V> > >
{
};

namespace
{
// src: PC_PDB_2019 0x142527b60
void UseAllLoadedNavmeshes(
    BSScrapArray<const BSNavmeshInfo*>& arOutAllowedMeshesA,
    const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> >& aspLoadedNavmeshes)
{
    if (arOutAllowedMeshesA.QBuffer())
        arOutAllowedMeshesA.size = 0;

    typedef BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> > NavmeshMap;
    for (NavmeshMap::ConstIterator it = aspLoadedNavmeshes.begin(); it != aspLoadedNavmeshes.end(); ++it)
    {
        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spNavmesh;
        if (it.pCurrent && it.pCurrent->Value.pPtr) // Q14: Test the incoming pointer before assigning the smart pointer.
            spNavmesh = it.pCurrent->Value;
        const BSNavmeshInfo* pInfo = BSNavmesh_QNavmeshInfo(spNavmesh.pPtr);
        uint32_t uiIndex = arOutAllowedMeshesA.AddUninitialized(
            BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&arOutAllowedMeshesA),
            arOutAllowedMeshesA.QAllocSize(), sizeof(pInfo));
        if (uiIndex != uint32_t(-1))
            new (static_cast<const BSNavmeshInfo**>(arOutAllowedMeshesA.QBuffer()) + uiIndex)
                const BSNavmeshInfo*(pInfo);
    }
}
}
}   // namespace ns_UseAllLoadedNavmeshes
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
