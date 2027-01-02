// Functions of game/ai/combat/CombatCoverUtilities in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include <float.h>
#include "f4_common.h"
#include <intrin.h>
#include <cmath>
#include "BSTArray.h"
#include <math.h>
#include <new>
#include "NiPoint3.h"
#include "BSTArray_inst.h"
#include <stdint.h>
#include <stddef.h>
#include <cstdint>
#include "shared/AStarSearchBase.h"
#include "shared/BSPathingActorAttributes.h"
#include "shared/CombatTargetLocationSearch.h"
#include "shared/NavMeshInfo.h"
#include "shared/PathPoint.h"
#include "shared/SearchLimits.h"
#include "shared/CombatRange.h"
#include "shared/CombatCoverEdgeLocation.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "shared/CombatPathingGoalPolicyFindCover.h"
#include "BSScrapArray.h"
#include "fields/CombatEnterCoverPathController.h"
#include "fields/CombatPath.h"
#include "types/CombatState.h"
#include "types/CombatAnimation.h"
#include "enums/BSContainer.h"
#include "NiPointer.h"
#include "shared/bscoremath.h"

// @f4 0x141011200  game/ai/combat/CombatCoverUtilities.cpp:2747
namespace ns_CombatCoverActorUtilities_CheckCoverLocation {
struct CombatCoverEdge {
  char hEdgeAndVertices[0x30];
  NiPoint3 Normal, EdgeVector;
  float fLength;
  unsigned uiCoverKey;
  unsigned short usCoverEdgeIndexArray[2];
};
struct CombatFlagsT_int {
  unsigned Flags;
  bool Test(unsigned bit) const { return ((Flags >> bit) & 1) != 0; }
};
struct CombatCoverLocation {
  char refData[16];
  CombatCoverEdge CoverEdge;
  char CoverEdgeSegment[0x80 - 16 - sizeof(CombatCoverEdge)];
  NiPoint3 CoverLocation, AttackLocation, ThreatLocation;
  unsigned hActor, eActorStance;
  CombatFlagsT_int Flags;
  const NiPoint3 &position() const {
    return eActorStance >= 2 && eActorStance <= 5 ? AttackLocation
                                                  : CoverLocation;
  }
};
struct NiRefObject {
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long m_uiRefCount;
  void Release() {
    long remaining = _InterlockedDecrement(&m_uiRefCount);
    if (!(remaining & 0x3ff))
      DeleteThis();
  }
};
class Actor;
struct BSPointerHandle_Actor {
  unsigned iBits;
  BSPointerHandle_Actor(unsigned a) : iBits(a) {}
  BSPointerHandle_Actor(const BSPointerHandle_Actor &h) : iBits(h.iBits) {}
};
extern const BSPointerHandle_Actor BSUntypedPointerHandle_21_5_hNull;
struct CombatController {
  char state[0x48];
  CombatState *pCombatState;
  char targets[0x1c];
  BSPointerHandle_Actor hTarget;
  char cache[0x110];
  Actor *spCachedTarget;
};
struct MovementState {
  struct Methods {
    void *entries[16];
    float (*GetEyeHeight)(MovementState *);
  } *methods;
};
class TESObjectREFR {
public:
  char form[0x20];
  NiRefObject handle;
};
class Actor : public TESObjectREFR {
public:
  char refState[0x128 - sizeof(TESObjectREFR)];
  MovementState movement;
  char actorState[0x328 - 0x130];
  CombatController *pCombatController;
};
extern bool CombatCoverUtilities_CheckCoverEdge(const CombatCoverEdge &);
extern bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const BSPointerHandle_Actor &, Actor *&);
extern void CombatUtilities_CalculateAnticipatedLocation(TESObjectREFR *, float, NiPoint3 &);
extern const NiPoint3 &CombatState_GetTargetLocation(const CombatState *);
extern bool Actor_IsPointInAimCone(const Actor *, const NiPoint3 &, float);
extern bool CombatCoverActorUtilities_CheckCoverSafe(const Actor *, const CombatCoverLocation *,
                          const NiPoint3 &);
extern float DEG_90_CombatCoverUtilities;
struct ActorSource {
  Actor *direct;
  BSPointerHandle_Actor handle;
  ActorSource(const BSPointerHandle_Actor &h, Actor *a)
      : direct(a), handle(a ? BSUntypedPointerHandle_21_5_hNull : h) {}
};
struct CombatHandlePtr_Actor {
  Actor *spObject, *pObject;
  CombatHandlePtr_Actor(const ActorSource &source) : spObject(0) {
    if (source.handle.iBits) {
      BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(source.handle, spObject);
      pObject = spObject;
    } else
      pObject = source.direct;
  }
};
namespace CombatCoverActorUtilities {
// src: PC_PDB_2019 0x141011200
bool CheckCoverLocation(const Actor *apActor,
                        const CombatCoverLocation *apCoverLocation,
                        const CombatRange &arCoverRange) {
  bool valid = true;
  if (!apCoverLocation->Flags.Test(12) || apCoverLocation->Flags.Test(15) ||
      (apCoverLocation->Flags.Test(9) &&
       !CombatCoverUtilities_CheckCoverEdge(apCoverLocation->CoverEdge)))
    valid = false;
  else {

    CombatController *controller = apActor->pCombatController;
    if (controller && controller->pCombatState->bTargetSuspected) {
      CombatHandlePtr_Actor sptarget(ActorSource(BSPointerHandle_Actor(controller->hTarget),
                                    controller->spCachedTarget));
      Actor *owned = sptarget.spObject;
      Actor *target = sptarget.pObject;
      if (target) {
        NiPoint3 targetAnticipatedLocation;
        if (apActor->pCombatController->pCombatState->bTargetKnown)
          CombatUtilities_CalculateAnticipatedLocation(target, 0.5f, targetAnticipatedLocation);
        else
          targetAnticipatedLocation =
              CombatState_GetTargetLocation(apActor->pCombatController->pCombatState);
        NiPoint3 delta =
            targetAnticipatedLocation - apCoverLocation->position();
        float distance = delta.Dot(delta);
        if (!(distance >= arCoverRange.fMinRange * arCoverRange.fMinRange &&
              distance <= arCoverRange.fMaxRange * arCoverRange.fMaxRange))
          valid = false;
        if (valid && (targetAnticipatedLocation - apCoverLocation->position())
                             .Dot(apCoverLocation->CoverEdge.Normal) > 0.0f)
          valid = false;
        if (valid && (!apCoverLocation->Flags.Test(13) ||
                      Actor_IsPointInAimCone(target, apCoverLocation->position(),
                                    DEG_90_CombatCoverUtilities))) {
          float height =
              target->movement.methods->GetEyeHeight(&target->movement);
          if (!CombatCoverActorUtilities_CheckCoverSafe(apActor, apCoverLocation,
                             targetAnticipatedLocation +
                                 NiPoint3(0, 0, height)))
            valid = false;
        }
      }
      if (owned)
        owned->handle.Release();
    }
  }
  return valid;
}
} // namespace CombatCoverActorUtilities
}   // namespace ns_CombatCoverActorUtilities_CheckCoverLocation

// @f4 0x141012220  game/ai/combat/CombatCoverUtilities.cpp:3057
namespace ns_CombatPathingGoalPolicyFindCover_GetHeuristic {
struct CombatCoverSearch
{
    uint8_t unknown000[0x18];
    float SearchData_OptimalRange_fMinRange;
    float SearchData_OptimalRange_fMaxRange;
    uint8_t unknown020[0x2c];
    float SearchData_ThreatLocation_x;
    float SearchData_ThreatLocation_y;
    float SearchData_ThreatLocation_z;
};

struct CombatPathingGoalPolicyFindCover
{
    uint8_t unknown000[0x8];
    CombatCoverSearch* spCoverSearch;
};

struct CombatNavmeshSearchNode
{
    uint8_t unknown000[0x10];
    float Location_x;
    float Location_y;
    float Location_z;
};

float CombatPathingGoalPolicyFindCover_GetHeuristic(const CombatPathingGoalPolicyFindCover* object, const CombatNavmeshSearchNode& arNode)
{
    CombatCoverSearch* searchData = object->spCoverSearch;
    float dx = arNode.Location_x - searchData->SearchData_ThreatLocation_x;
    float dy = arNode.Location_y - searchData->SearchData_ThreatLocation_y;
    float dz = arNode.Location_z - searchData->SearchData_ThreatLocation_z;
    float fthreatDistanceSquared = dx * dx + dy * dy + dz * dz;
    float innerRadius = searchData->SearchData_OptimalRange_fMinRange;
    if (fthreatDistanceSquared < innerRadius * innerRadius)
        return innerRadius - sqrtf(fthreatDistanceSquared);
    float outerRadius = searchData->SearchData_OptimalRange_fMaxRange;
    if (fthreatDistanceSquared > outerRadius * outerRadius)
        return sqrtf(fthreatDistanceSquared) - outerRadius;
    return 0.0f;
}
}   // namespace ns_CombatPathingGoalPolicyFindCover_GetHeuristic

// @f4 0x141012930  game/ai/combat/CombatCoverUtilities.cpp:3204
typedef int64_t code_t(...);

uint64_t BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(uint64_t, uint64_t);
uint32_t CombatAnimation_Execute_Actor(int64_t a1, int32_t a2, uint32_t a3);
void CombatCoverActorUtilities_ExitCoverLocation(int64_t);

void CombatEnterCoverPathController_Fail(int64_t self,int64_t apPath)
{
  uint32_t i2;
  int64_t s18[2];
  float animValue;

  uint32_t h10 = ((fields::CombatPath *)apPath)->hActor_iBits;
  s18[0] = 0;
  BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange((uint64_t)&h10, (uint64_t)s18);
  int64_t l3 = s18[0];
  if (s18[0] != 0) {
    if (-FLT_MAX == ((fields::CombatEnterCoverPathController *)self)->fEnterCoverDistance) {
      CombatCoverActorUtilities_ExitCoverLocation(l3);
    }
    else if (-FLT_MAX == ((fields::CombatEnterCoverPathController *)self)->fCoverSprintDistanceMin) {
      animValue = 0.0f;
      CombatAnimation_Execute_Actor(l3, CombatAnimation::COVER_SPRINT_STOP, *(uint32_t *)&animValue);
    }
    int64_t *sub90 = (int64_t *)(l3 + 0x20);
    i2 = _InterlockedExchangeAdd((long *)(sub90 + 1), -1);
    if ((i2 - 1U & 0x3ff) != 0) {
      return;
    }
    (**(code_t **)(*sub90 + 8))(sub90);
  }
}

// @f4 0x141015300  bscore/bstarrayalg.h:197
namespace ns_Find_bhkCollisionQueryResultHandle {
extern "C" float fCombatCoverMantleCollisionQueryHeightThreshold_uValue_str;

// src: PDB 1.10.155
struct CoverQueryResult {
    uint64_t handle;  // +0
    float value;      // +8
};

// src: PDB 1.10.155
struct CoverQueryArray : BSTArrayHeapAllocator, BSTArrayBase {
};

unsigned int Find_bhkCollisionQueryResultHandle(const CoverQueryArray* arArray, const float* arValue,
                           unsigned int aiStartIndex, const void* arFunctor)
{
    unsigned int iSize = arArray->size;
    unsigned int result = 0xFFFFFFFFu;
    uint64_t index = aiStartIndex;
    if (aiStartIndex >= iSize)
        goto done;

    float fThreshold = fCombatCoverMantleCollisionQueryHeightThreshold_uValue_str;

    if ((int)(iSize - aiStartIndex) < 4)
        goto scalar;

    uint64_t byteOffset = 16 * index;

unrolled_top:
    if (result != 0xFFFFFFFFu)
        goto done;
    {
        const char* items = (const char*)arArray->data;
        if (!(*arValue - fThreshold <= *(const float*)(items + byteOffset + 8)))
            goto u2;
        result = aiStartIndex;
        if (aiStartIndex != 0xFFFFFFFFu)
            goto done;
u2:
        if (!(*arValue - fThreshold <= *(const float*)(items + byteOffset + 24)))
            goto u3;
        result = aiStartIndex + 1;
        if (result != 0xFFFFFFFFu)
            goto done;
u3:
        if (!(*arValue - fThreshold <= *(const float*)(items + byteOffset + 40)))
            goto u4;
        result = aiStartIndex + 2;
        if (result != 0xFFFFFFFFu)
            goto done;
u4:
        if (*arValue - fThreshold <= *(const float*)(items + byteOffset + 56))
            result = aiStartIndex + 3;
    }
    index += 4;
    byteOffset += 64;
    aiStartIndex += 4;
    if (aiStartIndex < iSize - 3)
        goto unrolled_top;

scalar:
    if (aiStartIndex >= iSize)
        goto done;
    {
        uint64_t scalarIndex = index;
scalar_top:
        if (result != 0xFFFFFFFFu)
            goto done;
        const CoverQueryResult* items = (const CoverQueryResult*)arArray->data;
        if (*arValue - fThreshold <= items[scalarIndex].value)
            result = aiStartIndex;
        ++aiStartIndex;
        ++scalarIndex;
        if (aiStartIndex < iSize)
            goto scalar_top;
    }

done:
    return result;
}
}   // namespace ns_Find_bhkCollisionQueryResultHandle

// @f4 0x141015490  game/ai/combat/CombatCoverUtilities.cpp:1633
// src: PC_PDB_2019 0x141015490

struct CoverSearchData
{
    uint32_t hActor;
    uint32_t Flags;

};

struct CoverEntry
{
    uint8_t grade;
    float weight;
};

struct CoverData
{
    uint32_t mode;
    CoverEntry* table;
    uint8_t unk10[0x1F8];
    uint32_t iSize;
    uint8_t unk20C[4];
    uint8_t ucMinHeight;
    uint8_t ucMaxHeight;
};

struct GradeFilter
{
    uint8_t MinValue;
    uint8_t MaxValue;
};

struct FloatRange
{
    float MinValue;
    float MaxValue;
};

extern "C" uint8_t CombatCoverSearchData_GetCoverHeight(CoverSearchData* search, int coverType);
extern "C" void BSTArray_Add_CoverSegment(void* output, uint16_t first, uint16_t last,
                   int coverType, uint8_t minGrade, uint8_t maxGrade);

void FindCoverSegments_BetweenFunctor(CoverSearchData* arSearchData, CoverData* arHeightArray,
                   int aeCoverType, uint16_t ausStartIndex,
                   const GradeFilter* arCheckHeightFunctor,
                   const FloatRange* arCheckSegmentFunctor, void* arSegmentArray)
{
    if (CombatCoverSearchData_GetCoverHeight(arSearchData, aeCoverType) >= 0xff)
        return;

    uint32_t flags = arSearchData->Flags;
    uint16_t i = 0;
    uint8_t mode = static_cast<uint8_t>(flags >> 11);

    unsigned int supported = 1u;
    if ((mode & 1) != 0) {
        supported = (unsigned int)(aeCoverType >= 6);
    } else if ((flags & 5) == 0) {
        if (aeCoverType < 3) return;
    }
    if (supported == 0) return;

    if (arHeightArray->ucMinHeight > arCheckHeightFunctor->MaxValue || arHeightArray->ucMaxHeight < arCheckHeightFunctor->MinValue)
        return;

    float sum = 0.0f;
    uint16_t bestIndex = 0xffff;
    uint8_t ucminHeight = 0xff;
    uint8_t maxGrade = 0;

    for (; static_cast<uint32_t>(i) < arHeightArray->iSize + 1; ++i)
    {
        if (static_cast<uint32_t>(i) < arHeightArray->iSize)
        {
            uint32_t indirect = arHeightArray->mode >> 31;
            CoverEntry* entries = reinterpret_cast<CoverEntry*>(&arHeightArray->table);
            if (!indirect)
                entries = arHeightArray->table;

            uint8_t grade = entries[i].grade;
            if (grade != 0 && grade >= arCheckHeightFunctor->MinValue && grade <= arCheckHeightFunctor->MaxValue)
            {
                bestIndex = (bestIndex < i) ? bestIndex : i;
                ucminHeight = (ucminHeight < grade) ? ucminHeight : grade;
                maxGrade = (maxGrade > grade) ? maxGrade : grade;

                CoverEntry* weights = reinterpret_cast<CoverEntry*>(&arHeightArray->table);
                if (!indirect)
                    weights = arHeightArray->table;
                sum += weights[i].weight;
                continue;
            }
        }

        if (bestIndex != 0xffff)
        {
            if (arCheckSegmentFunctor->MinValue <= sum && sum <= arCheckSegmentFunctor->MaxValue)
            {
                BSTArray_Add_CoverSegment(arSegmentArray, ausStartIndex + bestIndex,
                              ausStartIndex + static_cast<uint16_t>(i - 1),
                              aeCoverType, ucminHeight, maxGrade);
            }
            bestIndex = 0xffff;
            ucminHeight = 0xff;
            maxGrade = 0;
            sum = 0.0f;
        }
    }
}

// @f4 0x14101b510  game/ai/combat/CombatPathBuilder.inl:266
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
struct TraversalFlags;
struct Coverage
{
    TraversalFlags flag() const;
    unsigned value;
    Coverage(bool v) : value(v) {}
};
struct TraversalFlags
{
    enum
    {
        ParentFlags = 3,
        Covered = 4
    };
    signed char bits;
    TraversalFlags(signed char b) : bits(b) {}
    operator signed char() const { return bits; }
    TraversalFlags operator|(TraversalFlags v) const { return TraversalFlags(bits | v.bits); }
};

inline TraversalFlags Coverage::flag() const
{
    if (!static_cast<unsigned char>(value))
        return 0;
    return TraversalFlags::Covered;
}
struct PathTriangle
{
    struct NavMeshInfo* mesh;
    unsigned short triangle;
    PathTriangle() {}
    PathTriangle& operator=(const PathTriangle& p)
    {
        mesh = p.mesh;
        triangle = p.triangle;
        return *this;
    }
    PathTriangle(const PathTriangle& p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct CombatNavmeshSearchNode
{
    PathTriangle surface;
    NiPoint3 position;
    unsigned positionState;
    float distance;
    unsigned short edge;
    unsigned char depth;
    signed char flags;
    bool hasTraversalFlag() const { return ((static_cast<unsigned>(flags) >> 2) & 1) != 0; }
    CombatNavmeshSearchNode(const CombatNavmeshSearchNode& p)
        : surface(p.surface), position(p.position), distance(p.distance), edge(p.edge), depth(p.depth),
          flags(p.flags)
    {
    }
};
struct BSFastNavmeshEdgeHandle
{
    PathTriangle surface;
    unsigned iEdgeIndex;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle
{
    float fCost, fHeuristic;
    CombatNavmeshSearchNode NodeData;
    BSFastNavmeshEdgeHandle ParentLink;
    unsigned long long iKey;
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* pParentAStarNode;
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle** ppPrevNode;
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* pNextNode;
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(const CombatNavmeshSearchNode& value)
        : fCost(0), fHeuristic(0), NodeData(value), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0)
    {
    }
};
struct CombatPathingSearchArea;
extern bool CombatPathingSearchArea_CheckPreferredLocation(const CombatPathingSearchArea*, const NiPoint3&, float);
struct CombatPathingRequest
{
    char parameters[0xc0];
    float ActorAttributes_fRadius;
    char filters[0x94];
    CombatPathingSearchArea* spSearchArea;
    Coverage coverageAt(const NiPoint3& point) const
    {
        if (spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(spSearchArea, point, ActorAttributes_fRadius))
            return Coverage(true);
        return Coverage(false);
    }
};
struct InitialCost
{
    float fCost, fHeuristic;
};
struct CombatNavmeshSearch
{
    char searchState[0x118];
    InitialCost* pLastSearchedNode;
};
struct CombatCoverSearch
{
    char policyState[0x18];
    float SearchData_OptimalRange_fMinRange, SearchData_OptimalRange_fMaxRange;
    char pathState[0x2c];
    NiPoint3 SearchData_ThreatLocation;
    char coverState[0x60];
    CombatCoverEdgeLocation* CoverEdgeLocationArray_pBuffer;
    float rangeError(const NiPoint3& candidatePoint) const
    {
        float cost;
        NiPoint3 diff = candidatePoint - SearchData_ThreatLocation;
        float d = diff.y * diff.y + diff.x * diff.x + diff.z * diff.z;
        if (d < SearchData_OptimalRange_fMinRange * SearchData_OptimalRange_fMinRange)
            cost = SearchData_OptimalRange_fMinRange - sqrtf(d);
        else if (d > SearchData_OptimalRange_fMaxRange * SearchData_OptimalRange_fMaxRange)
            cost = sqrtf(d) - SearchData_OptimalRange_fMaxRange;
        else
            cost = 0;
        return cost;
    }
};
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyStandard&, const CombatNavmeshSearchNode&,
                           const CombatNavmeshSearchNode&, const BSFastNavmeshEdgeHandle&, float);
struct CombatPathingSearchPolicyTunnel : CombatPathingSearchPolicyStandard
{
    float fTunnelCost;
};
struct CombatNavmeshSearchT
{
    char header[0x10];
    char pool[0x58];
    char openList[0x108];
    CombatPathingRequest* spRequest;
    char searchData[0x58];
    CombatNavmeshSearch* pSearch;
    CombatCoverSearch* spCoverSearch;
    CombatPathingSearchPolicyTunnel policy;
};

extern unsigned CombatCoverSearch_CalculateCoverRank(const CombatCoverSearch*, const CombatCoverEdgeLocation&);
extern void* BSTObjectArena_Reserve_CombatNavmeshSearchNode(void*);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void* self, void* apNode);
extern float fCombatPathingPreferredAreaCostMult_uValue_str, fCombatCoverGoalHeuristicOutsideRangeMult_uValue_str, fCombatCoverGoalHeuristicOutsideRangePenalty_uValue_str, fCombatCoverGoalHeuristicCoverRankMult_uValue_str;
extern const float real_7f7fffff;

// src: RTTI identifies the FindCover tunnel search specialization.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFindCover(CombatNavmeshSearchT* search, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* arNode, const NiPoint3& arLocation,
                          unsigned short ausUserData)
{
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* result = 0;
    TraversalFlags flags(arNode->NodeData.flags | TraversalFlags::ParentFlags);
    unsigned char level = arNode->NodeData.depth;
    float lengthSoFar = arNode->NodeData.distance;
    Coverage covered = search->spRequest->coverageAt(arNode->NodeData.position);
    CombatNavmeshSearchNode goalNode(arNode->NodeData);
    goalNode.edge = ausUserData;
    goalNode.depth = level;
    goalNode.flags = covered.flag() | flags;
    goalNode.distance = lengthSoFar;
    goalNode.position = arLocation;
    const NiPoint3 candidatePoint = goalNode.position;
    bool hasTraversal = arNode->NodeData.hasTraversalFlag();
    float scale = hasTraversal ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
    float cost = 0;
    switch (goalNode.depth + 1)
    {
    case 1:
        cost = search->pSearch->pLastSearchedNode->fHeuristic;
        break;
    case 2: {
        CombatCoverSearch* goal = search->spCoverSearch;
        cost = goal->rangeError(candidatePoint);
        if (cost > 0)
        {
            cost *= fCombatCoverGoalHeuristicOutsideRangeMult_uValue_str;
            cost += fCombatCoverGoalHeuristicOutsideRangePenalty_uValue_str;
        }
        const unsigned index = ausUserData;
        CombatCoverEdgeLocation* entries = goal->CoverEdgeLocationArray_pBuffer;
        unsigned rank = CombatCoverSearch_CalculateCoverRank(goal, entries[index]);
        cost += (6u - rank) * fCombatCoverGoalHeuristicCoverRankMult_uValue_str;
        break;
    }
    }
    scale *= cost;
    if (scale < real_7f7fffff)
    {
        AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* previousNode = arNode->pParentAStarNode ? arNode->pParentAStarNode : arNode;
        NiPoint3 delta(candidatePoint - previousNode->NodeData.position);
        float length = sqrtf(delta.y * delta.y + delta.x * delta.x + delta.z * delta.z);
        // Tunnel pricing tests this local edge before the triangle index has been initialized.
        BSFastNavmeshEdgeHandle link;
        const CombatPathingSearchPolicyTunnel& policy = search->policy;
        float fgoalCost;
        if (link.surface.triangle == 0xffff)
        {
            fgoalCost = policy.fTunnelCost;
        }
        else
        {
            fgoalCost = CombatPathingSearchPolicyStandard_CalculateCost(policy, previousNode->NodeData, goalNode, link, length);
            // Only the pricing call receives the destination by reference.
            level = goalNode.depth;
        }
        if (fgoalCost < real_7f7fffff)
        {
            goalNode.distance = previousNode->NodeData.distance + length;
            goalNode.depth = level + 1;
            float accumulated = previousNode->fCost;
            AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* node = ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(goalNode);
            node->fCost = accumulated + fgoalCost;
            node->fHeuristic = scale;
            AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
            node->pParentAStarNode = previousNode;
            node->ParentLink = arNode->ParentLink;

            result = node;
        }
    }
    return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14101b890  game/ai/combat/CombatPathBuilder.inl:266
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS

// src: PC_PDB_2019 CombatNavmeshSearchT::AddGoalNode, and the project's
// verified Follow/Standard instantiation for its shared node and flag operations.

struct TraversalFlags;
struct PreferredLocationResult {
  TraversalFlags flag() const;
  unsigned value;
  PreferredLocationResult(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Preferred = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags PreferredLocationResult::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Preferred;
}
inline float distanceSquared(const NiPoint3& a, const NiPoint3& b) {
  NiPoint3 delta = a - b;
  return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
}
struct BSFastNavmeshTriHandle {
  const struct BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  BSFastNavmeshTriHandle() {}
  BSFastNavmeshTriHandle &operator=(const BSFastNavmeshTriHandle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshEdgeHandle {
  BSFastNavmeshTriHandle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  BSFastNavmeshTriHandle surface;
  NiPoint3 Location;
  unsigned char padding1C[4];
  float fDistance;
  unsigned short usUserData;
  unsigned char ucGoalIndex;
  signed char Flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(Flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), Location(p.Location), fDistance(p.fDistance),
        usUserData(p.usUserData), ucGoalIndex(p.ucGoalIndex), Flags(p.Flags) {}
};
template <class Node, class Link> struct AStarNode {
  float fCost, fHeuristic;
  Node NodeData;
  Link ParentLink;
  unsigned __int64 iKey;
  AStarNode *pParentAStarNode;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
  AStarNode(const CombatNavmeshSearchNode &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> CombatAStarNode;
struct CombatPathingSearchArea;
struct CombatPathingRequest {
  char parameters[0xc0];
  float ActorAttributes_fRadius;
  char filters[0x94];
  CombatPathingSearchArea *spSearchArea;
};
struct CombatNavmeshSearch {
  virtual CombatAStarNode* AddGoalNode(CombatAStarNode&, const NiPoint3&, unsigned short) = 0;
  unsigned int refCount;
  unsigned int alignment;
  char pool[0x58];
  char openList[0xb0];
  CombatAStarNode* lastSearchedNode;
  char searchState[0x170 - 0x120];
  CombatPathingRequest *settings;
  char goalState[0x1d0 - 0x178];
};

class CombatCoverSearch
{
public:
    unsigned int CalculateCoverRank(const CombatCoverEdgeLocation&) const;

    uint8_t pad00[0x18];
    float minimumRange;
    float maximumRange;
    uint8_t pad20[0x2c];
    NiPoint3 rangeOrigin;
    uint8_t pad58[0x60];
    BSTArray<CombatCoverEdgeLocation, BSTArrayHeapAllocator> coverLocations;
    const CombatCoverEdgeLocation& getLocation(unsigned short index) const {
      return (static_cast<const CombatCoverEdgeLocation*>(coverLocations.QBuffer()))[static_cast<size_t>(index)];
    }

};

struct CombatPathingGoalPolicyFindCover {
  CombatNavmeshSearch* goalSearch;
  const CombatCoverSearch* coverSearch;
  float GetHeuristic(const CombatNavmeshSearchNode& node) const;
  float GetGoalHeuristic(const CombatNavmeshSearchNode& node) const;
};
template<class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
  virtual CombatAStarNode* AddGoalNode(CombatAStarNode& source, const NiPoint3& position, unsigned short edge);
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CombatPathingSearchArea *, const NiPoint3 &, float);
inline PreferredLocationResult checkPreferredLocation(const CombatPathingRequest &settings,
                         const NiPoint3 &point) {
  if (settings.spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(settings.spSearchArea, point, settings.ActorAttributes_fRadius))
    return PreferredLocationResult(true);
  return PreferredLocationResult(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyStandard &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, CombatAStarNode *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str; // preferred-area cost multiplier
extern float fCombatCoverGoalHeuristicOutsideRangeMult_uValue_str; // range penalty scale
extern float fCombatCoverGoalHeuristicOutsideRangePenalty_uValue_str; // range penalty offset
extern float fCombatCoverGoalHeuristicCoverRankMult_uValue_str; // cost per cover rank
extern const float real_7f7fffff; // Maximum path cost (FLT_MAX)
inline float CombatPathingGoalPolicyFindCover::GetHeuristic(const CombatNavmeshSearchNode& node) const {
    const CombatCoverSearch& cover = *coverSearch;
    const float squared = distanceSquared(node.Location, cover.rangeOrigin);
    float delta;
    if (squared < cover.minimumRange * cover.minimumRange) { delta = cover.minimumRange; delta -= sqrtf(squared); }
    else if (squared > cover.maximumRange * cover.maximumRange) { delta = sqrtf(squared); delta -= cover.maximumRange; }
    else delta = 0.0f;
    return delta;
}
__forceinline float CombatPathingGoalPolicyFindCover::GetGoalHeuristic(const CombatNavmeshSearchNode& node) const {
  float estimate = 0.0f;
  switch (1 + static_cast<int>(node.ucGoalIndex)) {
  case 2: {
    estimate = GetHeuristic(node);
    if (estimate > 0.0f)
      estimate = estimate * fCombatCoverGoalHeuristicOutsideRangeMult_uValue_str + fCombatCoverGoalHeuristicOutsideRangePenalty_uValue_str;
    const unsigned int rank = coverSearch->CalculateCoverRank(static_cast<const CombatCoverEdgeLocation*>(coverSearch->coverLocations.QBuffer())[node.usUserData]);
    estimate += (6u - rank) * fCombatCoverGoalHeuristicCoverRankMult_uValue_str;
    break;
  }
  case 1:
    estimate = goalSearch->lastSearchedNode->fHeuristic;
    break;
  }
  return estimate;
}
// src: RTTI identifies the FindCover goal and Standard search policy.
template <>
CombatAStarNode* CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover, CombatPathingSearchPolicyStandard>::AddGoalNode(
    CombatAStarNode& arNode, const NiPoint3& arLocation, unsigned short ausUserData) {
  CombatAStarNode *result = 0;
  TraversalFlags flags(arNode.NodeData.Flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode.NodeData.ucGoalIndex;
  float lengthSoFar = arNode.NodeData.fDistance;
  PreferredLocationResult preferred = checkPreferredLocation(*this->settings, arNode.NodeData.Location);
  CombatNavmeshSearchNode goalNode(arNode.NodeData);
  goalNode.usUserData = ausUserData;
  goalNode.ucGoalIndex = level;
  goalNode.Flags = preferred.flag() | flags;
  goalNode.fDistance = lengthSoFar;
  goalNode.Location = arLocation;
  const NiPoint3 candidatePoint = goalNode.Location;
  float cost = (arNode.NodeData.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f) * GetGoalHeuristic(goalNode);
  if (!(cost >= FLT_MAX)) {
    CombatAStarNode *parent = arNode.pParentAStarNode ? arNode.pParentAStarNode : &arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(distanceSquared(candidatePoint, parent->NodeData.Location));
    float fgoalCost = CombatPathingSearchPolicyStandard_CalculateCost(*this, parent->NodeData, goalNode,
                                  segmentKey, length);
    if (!(fgoalCost >= real_7f7fffff)) {
      goalNode.fDistance = parent->NodeData.fDistance + length;
      ++goalNode.ucGoalIndex;
      float accumulated = parent->fCost;
      CombatAStarNode *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(this->pool)) CombatAStarNode(goalNode);
      node->fCost = accumulated + fgoalCost;
      node->fHeuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(this->openList, node);
      node->pParentAStarNode = parent;
      node->ParentLink = arNode.ParentLink;
      result = node;
    }
  }
  return result;
}

}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x14101c7f0  game/ai/combat/CombatDefs.h:123
struct Data
{
    float fMinRange;
    float fMaxRange;
};

float CombatRange_CalculateDistanceFromRangeSquared(Data* object, float afDistanceSquared)
{
    float first = object->fMinRange;
    float firstSquared = first * first;
    if (afDistanceSquared < firstSquared)
        return first - sqrtf(afDistanceSquared);
    float second = object->fMaxRange;
    float secondSquared = second * second;
    if (afDistanceSquared > secondSquared)
        return sqrtf(afDistanceSquared) - second;
    return 0.0f;
}

// @f4 0x14101e900  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : pNavMesh(m), usTriangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return pNavMesh == p.pNavMesh && usTriangle == p.usTriangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), Location(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), iEdgeIndex(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && iEdgeIndex == e.iEdgeIndex;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *parent;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *Vertices_pBuffer;
  char vertexStorage[16];
  BSNavmeshTriangle *Triangles_pBuffer;
  char triangleStorage[8];
  unsigned Triangles_iSize;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = Triangles_pBuffer[triangle];
    NiPoint3 center(Vertices_pBuffer[t.Vertices[0]]);
    center += Vertices_pBuffer[t.Vertices[1]];
    center += Vertices_pBuffer[t.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_e9b7368c(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_e9b7368c(this, visitor) == BSContainer::Continue;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float ActorAttributes_fRadius;
  char agentData[0x94];
  CombatPathingSearchArea *spSearchArea;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  char state[0x2f];
  unsigned char NodeData_Flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pLastSearchedNode;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatCoverSearch;
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
template <class S>
class CombatPathingSearchPolicyTunnel : public S {
public:
  bool GetNodeConnections(const SearchNode *apNode, ConnectionArray &arNodeArray) throw();
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x14101e900
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyFindCover,
    CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1) &&
      !CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>::
          GetNodeConnections(apNode, nodeArray)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.NodeData.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.pNavMesh, hmatchingEdge.surface.usTriangle,
                    hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float fvecSquaredLength = delta.dot(delta);
      float projection = (source.NodeData.position - point).dot(delta) /
                         (fvecSquaredLength > real_38d1b717 ? fvecSquaredLength : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.pNavMesh->GetCenter(dest.usTriangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->spSearchArea &&
          !spRequest->spSearchArea->Contains(point, spRequest->ActorAttributes_fRadius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.pNavMesh, dest.usTriangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyTunnel

// @f4 0x14101eef0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 &operator+=(const NiPoint3 &p) {
    x += p.x;
    y += p.y;
    z += p.z;
    return *this;
  }
  NiPoint3 &operator*=(float k) {
    x *= k;
    y *= k;
    z *= k;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  NiPoint3 operator*(float k) const { return NiPoint3(x * k, y * k, z * k); }
  float dot(const NiPoint3 &v) const { return x * v.x + y * v.y + z * v.z; }
};
struct PathTriangle {
  class BSNavmesh *pNavMesh;
  unsigned short usTriangle;
  PathTriangle() {}
  PathTriangle(BSNavmesh *m, unsigned short t) : pNavMesh(m), usTriangle(t) {}
  bool operator==(const PathTriangle &p) const {
    return pNavMesh == p.pNavMesh && usTriangle == p.usTriangle;
  }
  PathTriangle &operator=(const PathTriangle &p) {
    pNavMesh = p.pNavMesh;
    usTriangle = p.usTriangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : pNavMesh(p.pNavMesh), usTriangle(p.usTriangle) {}
};
struct BSFastNavmeshTriLocation : PathTriangle {
  NiPoint3 Location;
  BSFastNavmeshTriLocation(BSNavmesh *mesh, unsigned short index,
                           const NiPoint3 &point)
      : PathTriangle(mesh, index), Location(point) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
  BSFastNavmeshEdgeHandle(const PathTriangle &t, unsigned e)
      : surface(t), iEdgeIndex(e) {}
  bool operator==(const BSFastNavmeshEdgeHandle &e) const {
    return surface == e.surface && iEdgeIndex == e.iEdgeIndex;
  }
  BSFastNavmeshEdgeHandle() {}
};
class CombatNavmeshSearchNode {
public:
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
template <class Node, class Edge> class AStarNode {
public:
  float fCost, fHeuristic;
  Node NodeData;
  Edge ParentLink;
  unsigned __int64 iKey;
  AStarNode *parent;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
};
typedef AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle> SearchNode;
struct BSNavmeshTriangle {
  unsigned short Vertices[3];
  unsigned short Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
};
class BSNavmesh {
public:
  char header[16];
  NiPoint3 *Vertices_pBuffer;
  char vertexStorage[16];
  BSNavmeshTriangle *Triangles_pBuffer;
  char triangleStorage[8];
  unsigned Triangles_iSize;
  NiPoint3 GetCenter(unsigned short triangle) const {
    const BSNavmeshTriangle &t = Triangles_pBuffer[triangle];
    NiPoint3 center(Vertices_pBuffer[t.Vertices[0]]);
    center += Vertices_pBuffer[t.Vertices[1]];
    center += Vertices_pBuffer[t.Vertices[2]];
    center *= 0.333333f;
    return center;
  }
};
extern unsigned char CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;
struct SearchSphere {
  unsigned short id;
  unsigned char type, flags;
  NiPoint3 center;
  float radius;
  SearchSphere(const NiPoint3 &p, float r)
      : id(0), type(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), flags(0), center(p), radius(r) {}
};
struct ShapeVisitor {
  const SearchSphere &sphere;
};
struct ShapeCollection;
extern int BSTArray_ForEach_lambda_e9b7368c(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_e9b7368c(this, visitor) == BSContainer::Continue;
  }
};
class CombatPathingSearchArea {
public:
  char areaHeader[16];
  ShapeCollection shapes;
  bool Contains(const NiPoint3 &point, float radius) const {
    return shapes.Check(SearchSphere(point, radius));
  }
};

struct CombatPathingRequest {
  char settings[0xc0];
  float ActorAttributes_fRadius;
  char agentData[0x94];
  CombatPathingSearchArea *spSearchArea;
};
template <class T> class CombatFlagsT {
public:
  T bits;
  CombatFlagsT() : bits(0) {}
};
struct BlockedEdgeList {
  BSFastNavmeshEdgeHandle *edges;
  char allocator[8];
  unsigned size;
  bool contains(const BSFastNavmeshEdgeHandle &edge) const {
    int found = -1;
    for (unsigned i = 0; i < size && found == -1; ++i)
      if (edges[i] == edge)
        found = i;
    return found != -1;
  }
};
struct CombatPathBuilder {
  char requestState[0x60];
  BlockedEdgeList BadLinkArray;
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  char state[0x2f];
  unsigned char NodeData_Flags;
};
class CombatNavmeshSearch {
public:
  virtual ~CombatNavmeshSearch();
  char searchState[0x110];
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pLastSearchedNode;
  char searchData[0x48];
  CombatPathBuilder *blocked;
  CombatPathingRequest *spRequest;
  char scratch[0x58];
  CombatNavmeshSearchNode CreateSearchNode(const BSFastNavmeshTriLocation &,
                                           float, unsigned short, unsigned char,
                                           CombatFlagsT<char>) throw();
};
class CombatCoverSearch;
class CombatPathingSearchPolicyStandard {
public:
  CombatNavmeshSearch *search;
  char policy[16];
  bool CanCrossEdge(const BSFastNavmeshEdgeHandle &,
                    const BSFastNavmeshEdgeHandle &) const throw();
};
extern bool BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(const BSFastNavmeshEdgeHandle &,
                          BSFastNavmeshEdgeHandle &) throw();
extern bool BSNavmesh_GetEdgeVertices_NiPoint3(BSNavmesh *, unsigned short, int, NiPoint3 *,
                          NiPoint3 *) throw();
extern float fCombatPathingLocationCenterOffsetMult_uValue_str;
extern const float real_38d1b717;
template <class V, class K> struct BSTTuple {
  V first;
  K second;
};
extern void BSTArrayBase_ctor(BSTArrayBase *) throw();
extern void BSTArrayBase_dtor(BSTArrayBase *) throw();
extern void BSScrapArrayAllocator_Deallocate(BSScrapArrayAllocator *) throw();
extern bool BSTArrayBase_InitialReserve(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                          unsigned, unsigned) throw();
extern void *BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[], *BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable[], *BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned BSTArrayBase_AddUninitialized(BSTArrayBase *, BSTArrayBase::IAllocatorFunctor &,
                              unsigned, unsigned) throw();
struct ArrayFunctor {
  void **vtable;
  void *allocator;
};
template <class T> struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
  BSScrapArray() throw() {
    heap = 0;
    data = 0;
    capacity = 0;
    BSTArrayBase_ctor(this);
  }
  void Reserve(unsigned n) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, this};
    BSTArrayBase_InitialReserve(this, reinterpret_cast<IAllocatorFunctor &>(f), n, sizeof(T));
  }
  ~BSScrapArray() throw() {
    if (data) {
      BSScrapArrayAllocator_Deallocate(this);
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
  T &operator[](unsigned index) { return static_cast<T *>(data)[index]; }
};
typedef BSScrapArray<BSTTuple<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>>
    ConnectionArray;
extern unsigned BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(ConnectionArray *, CombatNavmeshSearchNode,
                              BSFastNavmeshEdgeHandle) throw();
template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned capacity;
  union {
    T local[N];
    T *heap;
  } storage;
  BSTArrayBase count;
  void Add(T value) throw() {
    ArrayFunctor f = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable, this};
    unsigned index = BSTArrayBase_AddUninitialized(
        &count, reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
        capacity & 0x7fffffff, sizeof(T));
    f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u) {
      T *place = (capacity & 0x80000000 ? storage.local : storage.heap) + index;
      if (place)
        new (place) T(value);
    }
  }
};
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x14101eef0
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFindCover,
                          CombatPathingSearchPolicyStandard>::
    GetNodeConnections(const SearchNode *apNode,
                       BSTSmallArray<SearchNode *, 3> &arNodes) {
  const SearchNode &source = *apNode;
  ConnectionArray nodeArray;
  nodeArray.Reserve(3);
  if (!(pLastSearchedNode->NodeData_Flags & 1)) {
    const PathTriangle &parent = source.parent ? source.parent->NodeData.surface
                                               : PathTriangle(0, 0xffff);
    for (unsigned i = 0; i < 3; ++i) {
      BSFastNavmeshEdgeHandle hedge(source.NodeData.surface, i), hmatchingEdge;
      if (!BSNavmesh_GetMatchingEdge_BSFastNavmeshEdgeHandle(hedge, hmatchingEdge))
        continue;
      PathTriangle dest = hmatchingEdge.surface;
      if (parent == dest || search->blocked->BadLinkArray.contains(hedge) ||
          !CanCrossEdge(hedge, hmatchingEdge))
        continue;
      NiPoint3 edgeVertexArray[2];
      BSNavmesh_GetEdgeVertices_NiPoint3(hmatchingEdge.surface.pNavMesh, hmatchingEdge.surface.usTriangle,
                    hmatchingEdge.iEdgeIndex, &edgeVertexArray[0],
                    &edgeVertexArray[1]);
      NiPoint3 point = edgeVertexArray[0];
      NiPoint3 delta = edgeVertexArray[1] - point;
      float fvecSquaredLength = delta.dot(delta);
      float projection = (source.NodeData.position - point).dot(delta) /
                         (fvecSquaredLength > real_38d1b717 ? fvecSquaredLength : real_38d1b717);
      if (projection > 1.f)
        projection = 1.f;
      else if (projection < 0.f)
        projection = 0.f;
      delta *= projection;
      point += delta;
      point += (dest.pNavMesh->GetCenter(dest.usTriangle) - point) * fCombatPathingLocationCenterOffsetMult_uValue_str;
      if (spRequest->spSearchArea &&
          !spRequest->spSearchArea->Contains(point, spRequest->ActorAttributes_fRadius))
        continue;
      BSTArray_Add_BSTTuple_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(&nodeArray,
                    CreateSearchNode(BSFastNavmeshTriLocation(
                                         dest.pNavMesh, dest.usTriangle, point),
                                     0.f, 0, 0, CombatFlagsT<char>()),
                    hedge);
    }
  }
  for (unsigned i = 0; i < nodeArray.size; ++i) {
    SearchNode *node =
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyFindCover_CombatPathingSearchPolicyStandard

// @f4 0x1410208d0  game/ai/combat/CombatPathUtilities.h:249
// Reasoned: whether the value at 0x28 has not passed the limit at 0x2c.
struct CombatPathingTweener_QFinished_Object
{
    bool CombatPathingTweener_QFinished() const;

    uint8_t unk00[0x28];
    float   fEndTime; // 0x28
    float   fCurrentTime; // 0x2c
};

bool CombatPathingTweener_QFinished_Object::CombatPathingTweener_QFinished() const
{
    return fEndTime <= fCurrentTime;
}

// @f4 0x141020930  game/ai/combat/CombatCoverUtilities.h:507

struct MovementTracker {
    bool CombatCoverLocation_QHasAttackLocation() const;

    uint8_t unk00[0x80];
    NiPoint3 CoverLocation;
    NiPoint3 AttackLocation;
};

// Returns whether the position changed.
bool MovementTracker::CombatCoverLocation_QHasAttackLocation() const {
    return CoverLocation != AttackLocation;
}
