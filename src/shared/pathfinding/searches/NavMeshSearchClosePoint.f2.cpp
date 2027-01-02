// Functions of shared/pathfinding/searches/NavMeshSearchClosePoint in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/BSNavmeshInfo.h"
#include "types/PathingRequestClosePoint.h"

// @f4 0x140781020  shared/pathfinding/searches/NavMeshSearchClosePoint.cpp:183
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_NavMeshSearchClosePoint_SetNodeData {
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSFastNavmeshTriLocation: the navmesh, the triangle and the point on it)
struct BSFastNavmeshTriLocation
{
    BSNavmesh* pNavMesh;            // 0x00
    unsigned short usTriangle; // 0x08
    char cData0A[6];
    NiPoint3 Location;        // 0x10
};


// src: PC_PDB_2019 (BSNavmeshTriangle: the flags byte at 0x14; bit 1 is reasoned as the "preferred" mark)
struct BSNavmeshTriangle
{
    char cData00[0x14];
    unsigned char ucTraversalFlags;     // 0x14
};

// src: PC_PDB_2019 (AStarNode<Location, Edge>: the node's score at 0x04 and its location at 0x08)
template <class Location, class Edge>
class AStarNode
{
public:
    unsigned int uiIndex;      // 0x00
    float fCost;               // 0x04
    Location kLocation;        // 0x08
};


// The score scale for a preferred triangle (in writable data; its name is not in the symbol map).
extern float fPreferredTriangleMultiplierSC_uValue_str;

// src: PC_PDB_2019 (NavMeshSearchClosePoint: the target point at 0x1AC and the search radius at 0x1B8)
class NavMeshSearchClosePoint
{
public:
    void SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode, const BSFastNavmeshTriLocation& arLocation, const BSNavmeshTriangle* apTriangle) const;

    char cData000[0x168];
    PathingRequestClosePoint* spCurrentRequest;   // 0x168
    char cData170[0x3C];
    NiPoint3 AvoidNodeCenter;                   // 0x1AC
    float fDistanceUpperBound;                      // 0x1B8
};

// The node's score: how far inside the search radius its point lies, scaled down on a preferred triangle and kept
// between 0 and the radius.
// src: PC_PDB_2019 0x140781020
void NavMeshSearchClosePoint::SetNodeData(AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle>* apNode, const BSFastNavmeshTriLocation& arTriLocation, const BSNavmeshTriangle* apTriangle) const
{
    apNode->kLocation.pNavMesh = arTriLocation.pNavMesh;
    apNode->kLocation.usTriangle = arTriLocation.usTriangle;
    apNode->kLocation.Location = arTriLocation.Location;
    const bool preferredTri = ((apTriangle->ucTraversalFlags >> 1) & 1) != 0;
    const bool bPreferHere = spCurrentRequest->bPreferredTrisOnly && preferredTri;
    const bool bPreferOther = spCurrentRequest->NonPreferredTrisOnly && !preferredTri;
    const float fScale = (bPreferHere || bPreferOther) ? fPreferredTriangleMultiplierSC_uValue_str : 1.0f;
    NiPoint3 avoidVector = arTriLocation.Location;
    avoidVector -= AvoidNodeCenter;
    const float fDistance = avoidVector.Length();
    const float fCost = (fDistanceUpperBound - fDistance) * fScale;
    apNode->fCost = fCost > fDistanceUpperBound ? fDistanceUpperBound : (fCost < 0.0f ? 0.0f : fCost);
}
}   // namespace ns_NavMeshSearchClosePoint_SetNodeData
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x140781560  shared/pathfinding/searches/NavMeshSearchClosePoint.cpp:291
namespace ns_NavMeshSearchClosePoint_IsGoalNode {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared2D(const NiPoint3 &other) const {
    float dx = x - other.x, dy = y - other.y;
    return dx * dx + dy * dy;
  }
};
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
  bool isWater() const { return (ucTraversalFlags & 2) != 0; }
};
class BSNavmesh {
public:
  char base[16];
  NiPoint3 *Vertices;
  char vertexArray[16];
  BSNavmeshTriangle *Triangles;
  BSNavmeshInfo *QNavmeshInfo() const throw();
};
struct BSFastNavmeshTriHandle {
  BSNavmesh *mesh;
  unsigned short triangle;
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &other)
      : mesh(other.mesh), triangle(other.triangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(const BSFastNavmeshTriHandle &tri,
                           const NiPoint3 &pt)
      : BSFastNavmeshTriHandle(tri), Location(pt) {}
};
template <class Data, class Link> class AStarNode {
public:
  float fCost, fHeuristic;
  Data NodeData;
};
typedef AStarNode<BSFastNavmeshTriLocation, BSFastNavmeshEdgeHandle> Node;

class BSPathingLocation {
public:
  NiPoint3 Location;
  const BSNavmeshInfo *pNavMesh;
  void *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation(const NiPoint3 &, const BSNavmeshInfo *) throw();
  BSPathingLocation(const BSFastNavmeshTriLocation &) throw();
  ~BSPathingLocation() throw();
  BSPathingLocation &operator=(const BSPathingLocation &) throw();
};
class BSPathingAvoidNodeArray {
public:
  float GetCostForPoint(const NiPoint3 &) const throw();
};
class PathingRequestClosePoint {
public:
  char base[16];
  BSPathingLocation Start_Location;
  char startData[0x18];
  BSPathingLocation Goal_Location;
  char destData[0x10];
  BSPathingAvoidNodeArray *Restrictions_spAvoidNodeArray;
  char traversalData[0x20];
  float ActorAttributes_fRadius;
  char actorData[0x18];
  unsigned char ActorAttributes_ucTraversalFlags;
  char requestData[0x148 - 0xdd];
  NiPoint3 MinDistLoc_Location;
  char settings[0x172 - 0x154];
  unsigned char MinDistLoc_uiFlags;
  char options[5];
  float fMinDistance, fMaxDistance;
  bool bPreferredTrisOnly, NonPreferredTrisOnly, bStochastic, bSucceeded;
  bool ignoresMinimum() const { return (MinDistLoc_uiFlags & 2) > 0; }
  bool ValidateGoal(const BSPathingLocation &,
                    const BSPathingLocation &) throw();
  void setGoal(const BSPathingLocation &goal) {
    unsigned char data = Goal_Location.uiClientData;
    Goal_Location = goal;
    Goal_Location.uiClientData = data;
  }
};
class BSPathing {
public:
  bool CheckSphere(BSPathingLocation &, float, unsigned char) const throw();
};
extern BSPathing *BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
class BSNavmeshMath {
public:
  static void RandomPointOnTriangle(const NiPoint3 &, const NiPoint3 &,
                                    const NiPoint3 &, NiPoint3 &) throw();
};
class NavMeshSearchClosePoint {
public:
  virtual bool IsGoalNode(const Node *);
  char searchState[0x160];
  PathingRequestClosePoint *spCurrentRequest;
  BSFastNavmeshTriLocation StartNode;
  float fMinDistance;
};
// src: PC_PDB_2019 0x140781560
bool NavMeshSearchClosePoint::IsGoalNode(const Node *apNode) {
  bool success = false;
  PathingRequestClosePoint &request = *spCurrentRequest;
  if (request.bStochastic) {
    const BSNavmeshTriangle &tri =
        apNode->NodeData.mesh->Triangles[apNode->NodeData.triangle];
    if ((!request.bPreferredTrisOnly && !request.NonPreferredTrisOnly) ||
        request.bPreferredTrisOnly == tri.isWater()) {
      float zdiff = apNode->NodeData.Location.z - request.Start_Location.Location.z;
      if ((zdiff >= 0.0f && zdiff <= 180.0f) || (zdiff < 0.0f && -zdiff <= 64.0f)) {
        float maxDist = request.fMaxDistance;
        float minDist = request.fMinDistance < maxDist * .5f
                            ? request.fMinDistance
                            : maxDist * .5f;
        maxDist *= maxDist;
        minDist *= minDist;
        const NiPoint3 &a = apNode->NodeData.mesh->Vertices[tri.Vertices[0]];
        const NiPoint3 &b = apNode->NodeData.mesh->Vertices[tri.Vertices[1]];
        const NiPoint3 &c = apNode->NodeData.mesh->Vertices[tri.Vertices[2]];
        unsigned tries = 0;
        if (request.ignoresMinimum())
          tries = 20;
        else {
          if (request.MinDistLoc_Location.distanceSquared2D(apNode->NodeData.Location) >=
              minDist)
            tries += 10;
          if (request.MinDistLoc_Location.distanceSquared2D(a) >= minDist)
            tries += 10;
          if (request.MinDistLoc_Location.distanceSquared2D(b) >= minDist)
            tries += 10;
          if (request.MinDistLoc_Location.distanceSquared2D(c) >= minDist)
            tries += 10;
        }
        for (unsigned i = 0; i < tries; ++i) {
          NiPoint3 goalPt;
          BSNavmeshMath::RandomPointOnTriangle(a, b, c, goalPt);
          if (!(request.Start_Location.Location.distanceSquared2D(goalPt) <= maxDist))
            continue;
          bool bminOkay = true;
          if (!request.ignoresMinimum())
            bminOkay = request.MinDistLoc_Location.distanceSquared2D(goalPt) >= minDist;
          if (bminOkay) {
            BSPathingLocation TempLoc(goalPt,
                                      apNode->NodeData.mesh->QNavmeshInfo());
            if (BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->CheckSphere(TempLoc, spCurrentRequest->ActorAttributes_fRadius,
                                           spCurrentRequest->ActorAttributes_ucTraversalFlags) &&
                spCurrentRequest->ValidateGoal(spCurrentRequest->Start_Location,
                                               TempLoc) &&
                (!spCurrentRequest->Restrictions_spAvoidNodeArray ||
                 spCurrentRequest->Restrictions_spAvoidNodeArray->GetCostForPoint(goalPt) <=
                     0.0f)) {
              BSFastNavmeshTriLocation goalTriLoc(apNode->NodeData, goalPt);
              BSPathingLocation goal(goalTriLoc);
              spCurrentRequest->setGoal(goal);
              spCurrentRequest->bSucceeded = true;
              success = true;
              break;
            }
          }
        }
      }
    }
  } else {
    if (request.bPreferredTrisOnly) {
      if (!apNode->NodeData.mesh->Triangles[apNode->NodeData.triangle]
               .isWater())
        return false;
    } else if (request.NonPreferredTrisOnly &&
               apNode->NodeData.mesh->Triangles[apNode->NodeData.triangle]
                   .isWater())
      return false;
    bool validGoal = false;
    if (sqrtf(request.Start_Location.Location.distanceSquared2D(
            apNode->NodeData.Location)) >= fMinDistance) {
      BSPathingLocation TempLoc(apNode->NodeData.Location,
                                apNode->NodeData.mesh->QNavmeshInfo());
      if (BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS->CheckSphere(TempLoc, spCurrentRequest->ActorAttributes_fRadius,
                                     spCurrentRequest->ActorAttributes_ucTraversalFlags)) {
        float cost = 0.0f;
        if (spCurrentRequest->Restrictions_spAvoidNodeArray)
          cost = spCurrentRequest->Restrictions_spAvoidNodeArray->GetCostForPoint(
              apNode->NodeData.Location);
        validGoal = cost <= 0.0f;
      }
    }
    success = validGoal;
  }
  return success;
}
}   // namespace ns_NavMeshSearchClosePoint_IsGoalNode

// @f4 0x140782000  bspathfinding/astarsearch.h:610
unsigned char BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(__int64, __int64, __int64);
__int64 BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(__int64);
void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2(__int64, __int64, __int64);

int AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_DefaultConstructNodeHelper(__int64 value, __int64 aiKey, float afCost, __int64 arHelper, __int64 arpRetNode)
{
    __int64 ptr;
    unsigned int result;
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value3 = value + 80;
    if (BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(value3, (__int64)&aiKey, arpRetNode) != 0) {
        ptr = *(__int64*)arpRetNode;
        if (!(afCost < *(float*)ptr)) {
            result = 2;
        } else {
            ptr2 = *(__int64*)(ptr + 0x50);
            if (ptr2 != 0) {
                *(__int64*)ptr2 = *(__int64*)(ptr + 0x58);
            }
            ptr3 = *(__int64*)(ptr + 0x58);
            if (ptr3 != 0) {
                *(__int64*)(ptr3 + 0x50) = *(__int64*)(ptr + 0x50);
            }
            *(__int64*)(ptr + 0x50) = 0;
            *(__int64*)(ptr + 0x58) = 0;
            *(float*)*(__int64*)arpRetNode = afCost;
            result = (unsigned int)0 + 1;
        }
    } else {
        ptr4 = BSTObjectArena_Reserve_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(*(__int64*)arHelper);
        if (ptr4 != 0) {
            *(__int64*)ptr4 = 0;
            *(__int64*)(ptr4 + 0x40) = 0;
            *(__int64*)(ptr4 + 0x48) = 0;
            *(__int64*)(ptr4 + 0x50) = 0;
            *(__int64*)(ptr4 + 0x58) = 0;
        } else {
            ptr4 = 0;
        }
        *(__int64*)arpRetNode = ptr4;
        *(__int64*)(ptr4 + 0x40) = aiKey;
        ptr5 = *(__int64*)arpRetNode;
        *(float*)ptr5 = afCost;
        BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchClosePoint_2(value3, (__int64)&aiKey, arpRetNode);
        result = 0;
    }
    return result;
}

// @f4 0x140784410  bspathfinding/astarsearch.h:521
namespace ns_AStarSearch_BuildPathStep_BSFastNavmeshTriLocation {
struct AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
    float fCost;
    float fHeuristic;
    uint8_t pad08[0x40];
    AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* pParentAStarNode;
    AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle** ppPrevNode;
    AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* pNextNode;
};

struct BSTSmallArray {
    uint32_t capacityFlags;
    uint32_t pad04;
    union {
        AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle** heapData;
        AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* inlineData[3];
    };
    uint32_t iSize;

    AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle** Data() {
        return (capacityFlags & 0x80000000u) ? inlineData : heapData;
    }
    void Clear() {
        if (Data()) {
            iSize = 0;
        }
    }
};

struct AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3 {
    virtual void V0() = 0;
    virtual void GetNeighbors(AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* n, BSTSmallArray* out) = 0;
    virtual bool IsGoal(AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* n) = 0;

    uint8_t pad08[0x60];
    uint8_t bucketState68[8];
    AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* SearchQueue_Buckets[20];
    AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* pBestNodeSoFar;
    AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* pLastSearchedNode;
    uint8_t pad120[0x18];
    BSTSmallArray ConnectedNodes;

    bool AdvanceSearch();
};

extern "C" void AStarQueue_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_AddNode(void* ctx, AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* n);

// Advances one search step over neighbors and selects the next open node.
// src: reasoned name
bool AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3::AdvanceSearch() {
    if (IsGoal(pLastSearchedNode)) {
        pBestNodeSoFar = pLastSearchedNode;
        pLastSearchedNode = 0;
        return true;
    }
    ConnectedNodes.Clear();
    GetNeighbors(pLastSearchedNode, &ConnectedNodes);
    for (uint32_t i = 0; i < ConnectedNodes.iSize; ++i) {
        AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* n = ConnectedNodes.Data()[i];
        float f0 = n->fCost;
        float f1 = n->fHeuristic;
        if (n->ppPrevNode) {
            *n->ppPrevNode = n->pNextNode;
        }
        if (n->pNextNode) {
            n->pNextNode->ppPrevNode = n->ppPrevNode;
        }
        n->ppPrevNode = 0;
        n->pNextNode = 0;
        AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* cur = pLastSearchedNode;
        if (cur->fCost > f0) {
            n->fCost = cur->fCost;
        }
        cur = pLastSearchedNode;
        if (cur->pParentAStarNode == n) {
            pLastSearchedNode = 0;
            break;
        }
        n->pParentAStarNode = cur;
        AStarQueue_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_AddNode(bucketState68, n);
        if (f1 < pBestNodeSoFar->fHeuristic) {
            pBestNodeSoFar = n;
        }
    }
    AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* next = 0;
    uint32_t i = 0;
    AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle** b = SearchQueue_Buckets;
    for (; i < 20; ++i, ++b) {
        if (*b) {
            next = *b;
            if (next->pNextNode) {
                next->pNextNode->ppPrevNode = b;
                *b = (*b)->pNextNode;
            } else {
                *b = 0;
            }
            next->ppPrevNode = 0;
            next->pNextNode = 0;
            break;
        }
    }
    pLastSearchedNode = next;
    return false;
}
}   // namespace ns_AStarSearch_BuildPathStep_BSFastNavmeshTriLocation
