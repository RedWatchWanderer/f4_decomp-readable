// Functions of bspathfinding/BSPathBuilder in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"
#include "BSTSingletonImplicit.h"
#include "BSPathingLocation.h"
#include <intrin.h>

// @f4 0x142523780
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSPathBuilder_AddNodesFromNavMesh {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSNavmesh;
class BSNavmeshInfo;
class MovementMessage;

template <class T, template<class> class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *operator->() const { return pPtr; }
  T *pPtr;
};

template <class K, class V> class BSTScrapHashMap;

struct BSFastNavmeshTriHandle {
  BSNavmesh *pNavmesh;
  unsigned short usTriangle;
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
};
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
  int iEdgeIndex;
};

extern BSPathingLocation *BSPathingLocation_ctor_BSPathingLocation(BSPathingLocation *self, const BSPathingLocation &arOther);
extern BSPathingLocation *BSPathingLocation_ctor_BSFastNavmeshTriLocation(BSPathingLocation *self, const BSFastNavmeshTriLocation &arTriLocation);
extern void BSPathingLocation_dtor(BSPathingLocation *self);
extern void BSPathingLocation_SetLocation(BSPathingLocation *self, const NiPoint3 &arLocation);
extern void BSPathingLocation_SetTriangleIndex(BSPathingLocation *self, unsigned short aiTriIndex);
extern void BSPathingLocation_SetNavMeshInfo(BSPathingLocation *self, const BSNavmeshInfo *apNavMeshInfo);
extern BSPathingLocation &BSPathingLocation_operator_assign(BSPathingLocation *self, const BSPathingLocation &arLoc);

// Each smoothing location owns its cell until the search leaves its scope.
struct ScopedLocation : BSPathingLocation {
  explicit ScopedLocation(const BSPathingLocation &arOther) { BSPathingLocation_ctor_BSPathingLocation(this, arOther); }
  explicit ScopedLocation(const BSFastNavmeshTriLocation &arTriLocation) { BSPathingLocation_ctor_BSFastNavmeshTriLocation(this, arTriLocation); }
  ~ScopedLocation() { BSPathingLocation_dtor(this); }
};

class BSPathingNode {
public:
  BSPathingLocation Location;
  BSTSmartPointer<MovementMessage> spActionAtNode;
  NiPoint3 Tangent;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  BSTArray() {}
  explicit BSTArray(unsigned int auiReserveSize) {
    InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserveSize, sizeof(T));
  }
  ~BSTArray() {
    T *pItem = static_cast<T *>(this->QBuffer());
    if (pItem) {
      if (size) {
        size_t uiCount = size;
        do {
          pItem->~T();
          ++pItem;
        } while (--uiCount);
      }
      this->Deallocate();
      size = 0;
    }
  }
  T &operator[](unsigned int auiIndex) { return static_cast<T *>(this->QBuffer())[auiIndex]; }
  unsigned int GetSize() const { return size; }
  T *GetLast() { return !size ? 0 : &static_cast<T *>(this->QBuffer())[size - 1]; }
  void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
  explicit BSScrapArray(unsigned int auiReserveSize) : BSTArray<T, BSScrapArrayAllocator>(auiReserveSize) {}
};

template <class T, unsigned int N> class BSTSmallArray {
public:
  unsigned int uiCapacity;
  union {
    T *pHeapBuffer;
    char LocalBuffer[sizeof(T) * N];
  };
  unsigned int uiSize;
};

class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  BSTSmartPointer<MovementMessage> spActionAtNode;
};

class BSPathingSolution {
public:
  unsigned int uiRefCount;
  BSTSmallArray<BSVirtualPathingNode, 2> VirtualPathingNodes;
  int iFirstLoadedVirtualNodeIndex;
  int iLastLoadedVirtualNodeIndex;
  BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
  float fGoalRadius;
  bool bIncompletePath;
  bool bRequestGoalUnused;
};

class IPathBuilderTracker {
public:
  virtual void reserved0();
  virtual void reserved1();
  virtual void reserved2();
  virtual void ReportTriangles(const BSScrapArray<BSFastNavmeshTriLocation> &arNodes,
                                  const BSScrapArray<BSFastNavmeshEdgeHandle> &arLinks);
  void Message(const char *apFormatString, ...);
};
// Separate tracker entry points report errors and warnings.
extern void IPathBuilderTracker_Error(IPathBuilderTracker *self, const char *apFormatString, ...);
extern void IPathBuilderTracker_Warning(IPathBuilderTracker *self, const char *apFormatString, ...);

class NullPathBuilderTracker : public IPathBuilderTracker {};
struct PathFilter {
  virtual ~PathFilter();
  volatile long refCount;
};

struct BSPathSmootherRayCastParams {
  float fCost;
  PathFilter *pFilter;
  bool bCheckHeight;
  bool bUseCost;
  BSPathSmootherRayCastParams() : pFilter(0) {}
  ~BSPathSmootherRayCastParams() {
    PathFilter *p = pFilter;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
};

struct IPathSmootherRayCast {
  virtual ~IPathSmootherRayCast();
};
class PathSmootherRayCastUsePreferredTris : public IPathSmootherRayCast {
public:
  PathSmootherRayCastUsePreferredTris(const BSPathSmootherRayCastParams &arParams);
  virtual ~PathSmootherRayCastUsePreferredTris();
  unsigned char rayCastData[0x18];
};

struct BSPathingAvoidNodeArray;
class BSPathingRequest {
public:
  IPathBuilderTracker &GetPathBuilderTracker() const;
  void GetSmoothingParameters(BSPathSmootherRayCastParams &arOutParams) const;

  unsigned char beforeGoal[0x58];
  BSPathingLocation GoalLocation;               // Goal.Location, 0x58
  unsigned char beforeAvoidNodes[0x10];
  BSPathingAvoidNodeArray *spAvoidNodeArray;    // Restrictions.spAvoidNodeArray, 0x98
  unsigned char beforeRetryCount[0x18];
  unsigned short uiRetryCount;                  // SearchParameters.uiRetryCount, 0xb8
  unsigned short uiSearchFlags;                 // SearchParameters.uiFlags
  bool TestSearchFlag(unsigned int bit) const { return ((uiSearchFlags >> bit) & 1) != 0; }
  unsigned char beforeOptionalStarts[0x64];
  BSTArray<int, BSTArrayHeapAllocator> OptionalStartArray;   // 0x120
};

class BSPathing {
public:
  bool PiecewiseSmoothPath(BSPathingRequest &arRequest, BSPathingSolution &arSolution,
                           IPathSmootherRayCast &arPreferredRayCast, const NiPoint3 &arStartLocation,
                           const NiPoint3 &arGoalLocation, BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodes,
                           const BSScrapArray<BSFastNavmeshTriLocation> &arNodes,
                           const BSScrapArray<BSFastNavmeshEdgeHandle> &arLinks) const;
};
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
extern bool bUseStraightLineCheckFirst_uValue_str;
extern unsigned int uSmallNavmeshInfoPathSC_uValue_str;
// The distance check reads its extra radius from memory on each pass.
extern const float real_43800000;

// BSNavmesh::QNavmeshInfo
extern BSNavmeshInfo *BSNavmesh_QNavmeshInfo(const BSNavmesh *self);
// `anonymous namespace'::AddLoadedPathMeshes
extern void AddLoadedPathMeshes_BSPathBuilder(BSScrapArray<const BSNavmeshInfo *> &arOutAllowedMeshesA,
                          const BSPathingSolution &arPathSoFar, unsigned int auiFirstLoadedVirtualNode,
                          unsigned int auiLastLoadedVirtualNode,
                          const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes);
// `anonymous namespace'::AddConnectedPreferredMeshes
extern void AddConnectedPreferredMeshes_BSPathBuilder(BSScrapArray<const BSNavmeshInfo *> &arOutAllowedMeshesA,
                          const BSNavmeshInfo &arOriginInfo, const NiPoint3 &arOrigin,
                          const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes);
// `anonymous namespace'::UseAllLoadedNavmeshes
extern void UseAllLoadedNavmeshes_BSPathBuilder(BSScrapArray<const BSNavmeshInfo *> &arOutAllowedMeshesA,
                          const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes);
// `anonymous namespace'::CheckEndLocationAgainstHighLevelPath
enum CHECK_END_LOCATION_RESULT { CHECK_END_FAR, CHECK_END_CLOSE, CHECK_END_WITHIN_RADIUS };
extern CHECK_END_LOCATION_RESULT CheckEndLocationAgainstHighLevelPath_BSPathingRequest_BSPathingSolution_u_int_NiPoint3_float(const BSPathingRequest &arRequest,
                                               const BSPathingSolution &arPathSoFar,
                                               unsigned int auiLastLoadedVirtualNode,
                                               const NiPoint3 &arEndLocation, float afAdditionalRadius);
// `anonymous namespace'::MakePathFromNodeCenters
extern void MakePathFromNodeCenters_BSScrapArray_BSFastNavmeshTriLocation_BSPathingSolution(const BSScrapArray<BSFastNavmeshTriLocation> &arNodes, BSPathingSolution &arPathSoFar);

class IPathBuilder {
public:
  virtual ~IPathBuilder();
};

class BSPathBuilder : public IPathBuilder {
  enum ADD_NODES_FROM_NAVMESH_RESULT {
    ADD_NODES_NONE = -1,
    ADD_NODES_SUCCESS = 0,
    ADD_NODES_INCOMPLETE = 1,
    ADD_NODES_FAILED = 2
  };

  bool TryBuildStraightPath(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation);
  bool RunNavMeshSearch(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation,
                        const BSScrapArray<BSFastNavmeshEdgeHandle> &arBadNodes,
                        BSScrapArray<BSFastNavmeshTriLocation> &aNodes,
                        BSScrapArray<BSFastNavmeshEdgeHandle> &aLinks,
                        const BSScrapArray<const BSNavmeshInfo *> &arDetailedPathInfos);
  ADD_NODES_FROM_NAVMESH_RESULT
  AddNodesFromNavMesh(BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation,
                      unsigned int aiFirstVirtualNodeIndex, unsigned int aiLastVirtualNodeIndex,
                      const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes);
  IPathBuilderTracker &GetTracker() {
    return spRequest.pPtr ? spRequest->GetPathBuilderTracker()
                          : BSTSingletonImplicit<NullPathBuilderTracker>::QInstance();
  }

  BSPathingLocation StartLocation;
  BSTSmartPointer<BSPathingRequest> spRequest;
  BSTSmartPointer<BSPathingSolution> spSolution;
  ScrapHeap *pScrapHeap;
  bool bPathUpdate;
};

// src: PC_PDB_2019 0x142523780
BSPathBuilder::ADD_NODES_FROM_NAVMESH_RESULT BSPathBuilder::AddNodesFromNavMesh(
    BSPathingLocation &aStartLocation, BSPathingLocation &aGoalLocation, unsigned int aiFirstVirtualNodeIndex,
    unsigned int aiLastVirtualNodeIndex,
    const BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> > &aspLoadedNavmeshes) {
  ADD_NODES_FROM_NAVMESH_RESULT eResult = ADD_NODES_NONE;
  if (bUseStraightLineCheckFirst_uValue_str && !spRequest->spAvoidNodeArray && !(spRequest->GoalLocation.uiClientData & 0xC)) {
    GetTracker().Message("Running straight-line check first");
    if (TryBuildStraightPath(aStartLocation, aGoalLocation)) {
      GetTracker().Message("Straight-line check succeeded");
      eResult = ADD_NODES_SUCCESS;
    } else {
      GetTracker().Message("Straight-line check failed, using navmesh search");
    }
  }
  if (eResult == ADD_NODES_NONE) {
    GetTracker().Message("Running navmesh search");

    BSScrapArray<BSFastNavmeshEdgeHandle> BadNodes(32);
    unsigned short usNumPasses = spRequest->uiRetryCount;
    if (usNumPasses > 5)
      usNumPasses = 5;
    else if (usNumPasses < 1)
      usNumPasses = 1;
    BSScrapArray<const BSNavmeshInfo *> detailedPathInfos(spSolution->VirtualPathingNodes.uiSize);

    const unsigned short iNumPasses = usNumPasses;
    bool bDone = false;
    for (unsigned short usPass = 0; usPass < iNumPasses; ++usPass) {
      if (bDone)
        break;
      GetTracker().Message("Pass %u of %u", usPass, iNumPasses);
      BSScrapArray<BSFastNavmeshTriLocation> nodes(32);
      BSScrapArray<BSFastNavmeshEdgeHandle> links(32);
      ScopedLocation smoothingStartLocation(aStartLocation);
      ScopedLocation smoothingGoalLocation(aGoalLocation);
      bool bAttemptSmoothing = true;

      if (usPass == 0) {
        AddLoadedPathMeshes_BSPathBuilder(detailedPathInfos, *spSolution.pPtr, aiFirstVirtualNodeIndex, aiLastVirtualNodeIndex,
                      aspLoadedNavmeshes);
        if (detailedPathInfos.size == 0) {
          UseAllLoadedNavmeshes_BSPathBuilder(detailedPathInfos, aspLoadedNavmeshes);
        } else if (detailedPathInfos.size <= uSmallNavmeshInfoPathSC_uValue_str) {
          const BSNavmeshInfo *pStartInfo = detailedPathInfos[0];
          const BSNavmeshInfo *pGoalInfo = detailedPathInfos[detailedPathInfos.size - 1];
          if (pStartInfo && pGoalInfo) {
            AddConnectedPreferredMeshes_BSPathBuilder(detailedPathInfos, *pStartInfo, aStartLocation.Location, aspLoadedNavmeshes);
            AddConnectedPreferredMeshes_BSPathBuilder(detailedPathInfos, *pGoalInfo, aGoalLocation.Location, aspLoadedNavmeshes);
          }
        }
      } else if (usPass == 1) {
        UseAllLoadedNavmeshes_BSPathBuilder(detailedPathInfos, aspLoadedNavmeshes);
      }

      if (detailedPathInfos.size == 0) {
        bAttemptSmoothing = false;
        eResult = ADD_NODES_FAILED;
        IPathBuilderTracker_Error(&GetTracker(), "Search did not find any loaded navmeshes to use for detailed path");
        bDone = true;
      } else {
        bool bSearchSucceeded =
            RunNavMeshSearch(aStartLocation, aGoalLocation, BadNodes, nodes, links, detailedPathInfos);
        if (bSearchSucceeded)
          GetTracker().Message("Triangle search succeeded and returned %u triangles", nodes.GetSize());
        else
          GetTracker().Message("Triangle search failed, but returned %u triangles", nodes.GetSize());

        if (nodes.GetSize()) {
          if (spRequest->OptionalStartArray.size > 0) {
            BSPathingLocation_SetLocation(&smoothingStartLocation, nodes[0].Location);
            BSPathingLocation_SetTriangleIndex(&smoothingStartLocation, nodes[0].usTriangle);
            BSPathingLocation_SetNavMeshInfo(&smoothingStartLocation, BSNavmesh_QNavmeshInfo(nodes[0].pNavmesh));
          }
          ScopedLocation lastLoc(nodes[nodes.GetSize() - 1]);
          if (!bSearchSucceeded) {
            CHECK_END_LOCATION_RESULT eEnd = CheckEndLocationAgainstHighLevelPath_BSPathingRequest_BSPathingSolution_u_int_NiPoint3_float(*spRequest.pPtr, *spSolution.pPtr,
                                                           aiLastVirtualNodeIndex, lastLoc.Location, real_43800000);
            if (eEnd == CHECK_END_WITHIN_RADIUS) {
              BSPathingLocation_operator_assign(&smoothingGoalLocation, lastLoc);
              GetTracker().Message("Incomplete triangle path ends within goal radius, will attempt to smooth it");
            } else if (eEnd == CHECK_END_CLOSE) {
              GetTracker().Message("Incomplete triangle path is close to goal radius, will attempt to smooth it");
            } else if (usPass == 0) {
              bAttemptSmoothing = false;
              IPathBuilderTracker_Warning(&GetTracker(), "Triangle Search failed, will try to use more navmeshes");
            } else {
              bDone = true;
              IPathBuilderTracker_Error(&GetTracker(), "Triangle search failed and incomplete path ends too far from goal point");
            }
          }
        } else {
          bAttemptSmoothing = false;
          if (usPass == 0) {
            IPathBuilderTracker_Warning(&GetTracker(),
                          "Triangle Search failed and returned 0 triangles, will try to use more navmeshes");
          } else {
            eResult = ADD_NODES_FAILED;
            bDone = true;
            IPathBuilderTracker_Error(&GetTracker(), "Triangle search failed and returned 0 triangles");
          }
        }
        GetTracker().ReportTriangles(nodes, links);
      }
      bDone = bDone || usPass == iNumPasses - 1;

      if (bAttemptSmoothing) {
        GetTracker().Message("Running Pathsmoother");
        unsigned int uiPrevNodeCount = spSolution->CurrentPathingNodes.size;
        unsigned int uiPrevBadNodeCount = BadNodes.GetSize();
        bool bSmoothed;
        {
          BSPathSmootherRayCastParams params;
          spRequest->GetSmoothingParameters(params);
          PathSmootherRayCastUsePreferredTris preferredRayCast(params);
          bSmoothed = BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->PiecewiseSmoothPath(*spRequest.pPtr, *spSolution.pPtr, preferredRayCast,
                                                         smoothingStartLocation.Location,
                                                         smoothingGoalLocation.Location, BadNodes, nodes, links);
        }
        if (bSmoothed)
          GetTracker().Message("Path Smoothing completed");
        else
          IPathBuilderTracker_Warning(&GetTracker(), "Path Smoothing failed and returned %u bad nodes", BadNodes.GetSize());

        if (spSolution->CurrentPathingNodes.size > 1) {
          BSPathingNode *pLastNode = spSolution->CurrentPathingNodes.GetLast();
          if (CheckEndLocationAgainstHighLevelPath_BSPathingRequest_BSPathingSolution_u_int_NiPoint3_float(*spRequest.pPtr, *spSolution.pPtr, aiLastVirtualNodeIndex, pLastNode->Location.Location,
                            0.0f) == CHECK_END_WITHIN_RADIUS) {
            bDone = true;
            eResult = ADD_NODES_SUCCESS;
            if (!bSmoothed)
              GetTracker().Message("End of smoothed path is within goal radius, path completed");
          } else if (!bDone && (usPass <= 0 || BadNodes.GetSize() > uiPrevBadNodeCount)) {
            bDone = false;
            while (spSolution->CurrentPathingNodes.size != uiPrevNodeCount) {
              BSPathingSolution *solution = spSolution.pPtr;
              solution->CurrentPathingNodes.Remove(solution->CurrentPathingNodes.size - 1, 1);
            }
            GetTracker().Message("Trying the search again");
          } else {
            bDone = true;
            if (spRequest->uiSearchFlags & 1) {
              eResult = ADD_NODES_INCOMPLETE;
              IPathBuilderTracker_Warning(&GetTracker(), "End of smoothed path is NOT within goal radius, path is incomplete");
            } else {
              while (spSolution->CurrentPathingNodes.size != uiPrevNodeCount) {
                BSPathingSolution *solution = spSolution.pPtr;
                solution->CurrentPathingNodes.Remove(solution->CurrentPathingNodes.size - 1, 1);
              }
              eResult = ADD_NODES_FAILED;
              IPathBuilderTracker_Error(&GetTracker(), "End of smoothed path is NOT within goal radius, and incomplete paths "
                                           "are not allowed, path failed");
            }
          }
        } else if (bDone) {
          if (spRequest->TestSearchFlag(2)) {
            MakePathFromNodeCenters_BSScrapArray_BSFastNavmeshTriLocation_BSPathingSolution(nodes, *spSolution.pPtr);
            if (spSolution->CurrentPathingNodes.size > 1) {
              BSPathingNode *pLastNode = spSolution->CurrentPathingNodes.GetLast();
              IPathBuilderTracker_Warning(&GetTracker(), "Smoothing failed but request allows ignoring it, using triangle centers");
              if (CheckEndLocationAgainstHighLevelPath_BSPathingRequest_BSPathingSolution_u_int_NiPoint3_float(*spRequest.pPtr, *spSolution.pPtr, aiLastVirtualNodeIndex,
                                pLastNode->Location.Location, 0.0f) == CHECK_END_WITHIN_RADIUS) {
                eResult = ADD_NODES_SUCCESS;
                GetTracker().Message("Last triangle center is within goal radius, path succeeded");
              } else if (spRequest->uiSearchFlags & 1) {
                eResult = ADD_NODES_INCOMPLETE;
                IPathBuilderTracker_Warning(&GetTracker(), "Last triangle center is NOT within goal radius, path incomplete");
              } else {
                while (spSolution->CurrentPathingNodes.size != uiPrevNodeCount) {
                  BSPathingSolution *solution = spSolution.pPtr;
                  solution->CurrentPathingNodes.Remove(solution->CurrentPathingNodes.size - 1, 1);
                }
                eResult = ADD_NODES_FAILED;
                IPathBuilderTracker_Error(&GetTracker(), "Last triangle center is NOT within goal radius, and incomplete paths "
                                             "are not allowed, path failed");
              }
            } else {
              eResult = ADD_NODES_FAILED;
              IPathBuilderTracker_Error(&GetTracker(), "No triangle path, Smoothing Failed");
            }
          } else {
            eResult = ADD_NODES_FAILED;
            IPathBuilderTracker_Error(&GetTracker(), "Smoothing Failed, no more attempts");
          }
        }
      }
    }
  }
  return eResult;
}
}   // namespace ns_BSPathBuilder_AddNodesFromNavMesh
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
