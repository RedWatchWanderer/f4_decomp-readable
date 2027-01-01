// Functions of game/ai/combat/CombatPathingRequest in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include <float.h>
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>
#include <new>
#include <cstdint>
#include <cmath>
#include "shared/NavMeshInfo.h"
#include "shared/PathPoint.h"
#include "shared/SearchLimits.h"
#include "shared/SearchSettings.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/CombatPathingGoalPolicy.h"
#include "BSScrapArray.h"
#include "shared/CombatPathingSearchPolicyStandard.h"
#include "types/CombatPathingGoalPolicyMultiGoal.h"
#include "enums/BSContainer.h"

// @f4 0x1411f0ab0  bscore/bstarrayalg.h:197
namespace ns_Find_BSFastNavmeshTriLocation {

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

template<class T> class CombatFlagsT { T value; };
class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
    float fDistance;
    unsigned short usUserData;
    unsigned char ucGoalIndex;
    CombatFlagsT<char> Flags;
};

template<class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const { return static_cast<const T*>(this->data)[index]; }
};

template<class T, class U> struct ArrayEqualFunctor {
    bool operator()(const T& entry, const U& value) const {
        if (entry.pNavMesh != value.pNavMesh || entry.usTriangle != value.usTriangle)
            return false;
        return entry.Location == value.Location;
    }
};

template<class T, class F, class A, class U>
unsigned Find(const BSTArray<T, A>&, const U&, unsigned, const F&);

template<>
// src: PC_PDB_2019 0x1411f0ab0
unsigned Find<BSFastNavmeshTriLocation, ArrayEqualFunctor<BSFastNavmeshTriLocation, CombatNavmeshSearchNode>,
              BSTArrayHeapAllocator, CombatNavmeshSearchNode>(
    const BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>& arArray,
    const CombatNavmeshSearchNode& arValue, unsigned aiStartIndex,
    const ArrayEqualFunctor<BSFastNavmeshTriLocation, CombatNavmeshSearchNode>& arFunctor) {
    unsigned found = ~0u;
    const unsigned isize = arArray.size;
    for (unsigned i = aiStartIndex; i < isize && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace ns_Find_BSFastNavmeshTriLocation

// @f4 0x1411f0f50  bscore/BSTArray.h:700
namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_a9339ce2 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1
    };
}

struct StaticAvoidNode
{
    NiPoint3 Location;      // 0x00
    float fRadius;          // 0x0C
    unsigned int uiFlags;   // 0x10
};

struct CheckLocationBlockedPredicate
{
    bool operator()(const StaticAvoidNode& arNode) const
    {
        float fDeltaX = arLocation->x - arNode.Location.x;
        float fDeltaY = arLocation->y - arNode.Location.y;
        float fDeltaZ = arLocation->z - arNode.Location.z;
        float fDistSq = fDeltaX * fDeltaX + fDeltaY * fDeltaY + fDeltaZ * fDeltaZ;
        return fDistSq < arNode.fRadius * arNode.fRadius && sqrtf(fDistSq) + arNode.fRadius > *afRadius;
    }

    const NiPoint3* arLocation;   // 0x00
    float* afRadius;              // 0x08
};

struct lambda_a9339ce2bcea7d1e2378343965cdf82e
{
    BSContainer::ForEachResult operator()(const StaticAvoidNode& arNode) const
    {
        return (*arFunctor)(arNode) ? BSContainer::Stop : BSContainer::Continue;
    }

    const CheckLocationBlockedPredicate* arFunctor;   // 0x00
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin() const { return !this->size ? 0 : static_cast<T*>(this->data); }
    T* end() const { return !this->size ? 0 : static_cast<T*>(this->data) + this->size; }

    template <class F>
    BSContainer::ForEachResult ForEach(const F& functor) const;
};

typedef BSTArray<StaticAvoidNode, BSTArrayHeapAllocator> AvoidNodeArray;
typedef lambda_a9339ce2bcea7d1e2378343965cdf82e Functor;

// src: PC_PDB_2019 0x1411f0f50
template <>
template <>
BSContainer::ForEachResult AvoidNodeArray::ForEach<Functor>(const Functor& functor) const
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (StaticAvoidNode* pIt = begin(), *pEnd = end(); pIt != pEnd; ++pIt)
    {
        if (functor(*pIt) == BSContainer::Stop)
        {
            eResult = BSContainer::Stop;
            break;
        }
    }
    return eResult;
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSTArrayHeapAllocator_ForEach_lambda_a9339ce2

// @f4 0x1411f10d0  bscore/BSTScatterTable.h:1505
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e605f7e8 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
} // namespace BSContainer

class BSNavmeshInfo;

// src: PDB 1.10.155 (members, the size, 0x14)
struct StaticAvoidNode
{
    NiPoint3 Location;
    float fRadius;
    unsigned int uiFlags;
};

// src: PDB 1.10.155 (the captured members and their kinds, the call operator and its parameter)
struct lambda_e9f2ec19a750afb90d69d68b2b6cd245
{
    lambda_e9f2ec19a750afb90d69d68b2b6cd245(const NiPoint3 &location, float &radius)
        : arLocation(location), afRadius(radius)
    {
    }

    BSContainer::ForEachResult operator()(const StaticAvoidNode &arAvoidNode) const
    {
        const NiPoint3 kDiff = arLocation - arAvoidNode.Location;
        const float fSqrLength = kDiff.x * kDiff.x + kDiff.y * kDiff.y + kDiff.z * kDiff.z;
        if (fSqrLength < arAvoidNode.fRadius * arAvoidNode.fRadius &&
            sqrtf(fSqrLength) + arAvoidNode.fRadius > afRadius)
            return BSContainer::Stop;
        return BSContainer::Continue;
    }

    const NiPoint3 &arLocation;
    float &afRadius;
};


// src: PDB 1.10.155 (class template over the array allocator and base: begin, end and the member template ForEach)
template <class T, class TAllocator> class BSTArray : protected TAllocator, public BSTArrayBase
{
  public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T *>(this->QBuffer()));
    }
    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? 0 : static_cast<const T *>(this->QBuffer()) + size);
    }

    template <class TFunctor> BSContainer::ForEachResult ForEach(const TFunctor &functor) const
    {
        BSContainer::ForEachResult result = BSContainer::Continue;
        for (BSTArrayConstIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            if (functor(*iter) == BSContainer::Stop)
            {
                result = BSContainer::Stop;
                break;
            }
        }
        return result;
    }
};

// src: PDB 1.10.155 (members, the size, 0x20)
struct StaticAvoidNodeArray
{
    BSTArray<StaticAvoidNode, BSTArrayHeapAllocator> AvoidNodes;
    const BSNavmeshInfo &rNavmeshInfo;
};

// src: PDB 1.10.155 (the captured member and its kind, the call operator and its parameter)
struct lambda_a9339ce2bcea7d1e2378343965cdf82e
{
    lambda_a9339ce2bcea7d1e2378343965cdf82e(const lambda_e9f2ec19a750afb90d69d68b2b6cd245 &functor)
        : arFunctor(functor)
    {
    }

    BSContainer::ForEachResult operator()(const StaticAvoidNode &arAvoidNode) const
    {
        return arFunctor(arAvoidNode);
    }

    const lambda_e9f2ec19a750afb90d69d68b2b6cd245 &arFunctor;
};

// src: PDB 1.10.155 (the captured members and their kinds, the call operator and its parameter)
struct lambda_e605f7e88eeafd74738f9b7dda47583c
{
    lambda_e605f7e88eeafd74738f9b7dda47583c(BSContainer::ForEachResult &result,
                                            const lambda_e9f2ec19a750afb90d69d68b2b6cd245 &functor)
        : eresult(result), arFunctor(functor)
    {
    }

    BSContainer::ForEachResult operator()(const BSNavmeshInfo *, StaticAvoidNodeArray *apAvoidNodeArray) const
    {
        eresult = apAvoidNodeArray->AvoidNodes.ForEach(lambda_a9339ce2bcea7d1e2378343965cdf82e(arFunctor));
        return eresult;
    }

    BSContainer::ForEachResult &eresult;
    const lambda_e9f2ec19a750afb90d69d68b2b6cd245 &arFunctor;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultKVStorage: the key, the value, QKey and QValue)
template <class TLookup, class TStored> struct BSTScatterTableDefaultKVStorage
{
    const TLookup &QKey() const
    {
        return Key;
    }
    const TStored &QValue() const
    {
        return Value;
    }

    TLookup Key;
    TStored Value;
};

// src: PDB 1.10.155 (struct template BSTScatterTableDefaultHashPolicy)
template <class TLookup> struct BSTScatterTableDefaultHashPolicy
{
};


// src: PDB 1.10.155 (struct template BSTScatterTableEntry: the storage policy base, the link, QKey and QValue)
template <class TLookup, class TStored, template <class, class> class TStorage>
struct BSTScatterTableEntry : protected TStorage<TLookup, TStored>
{
    const TLookup &QKey() const
    {
        return TStorage<TLookup, TStored>::QKey();
    }
    const TStored &QValue() const
    {
        return TStorage<TLookup, TStored>::QValue();
    }

    BSTScatterTableEntry *pNext;
};

// src: PDB 1.10.155 (struct template BSTScatterTableTraits)
template <class TLookup, class TStored, template <class, class> class TStorage, class THashPolicy, class TAllocator,
          unsigned int CHUNK>
struct BSTScatterTableTraits
{
    typedef TLookup LookupType;
    typedef TStored StoredType;
    typedef BSTScatterTableEntry<TLookup, TStored, TStorage> EntryType;
    typedef THashPolicy HashPolicyType;
    typedef TAllocator AllocatorType;
};

// src: PDB 1.10.155 (class template BSTScatterTableKernel: the bases and the members)
template <class TTraits> class BSTScatterTableKernel : public TTraits, public TTraits::HashPolicyType
{
  public:
    typedef typename TTraits::EntryType EntryType;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    EntryType *pTerminator;
};

typedef BSTScatterTableEntry<const BSNavmeshInfo *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage>
    AvoidNodeEntry;
typedef BSTScatterTableTraits<const BSNavmeshInfo *, StaticAvoidNodeArray *, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const BSNavmeshInfo *>,
                              BSTScatterTableHeapAllocator<AvoidNodeEntry>, 8>
    AvoidNodeTraits;

// src: PDB 1.10.155 (class template BSTScatterTableBase: the bases and the table)
template <class TTraits>
class BSTScatterTableBase : protected BSTScatterTableKernel<TTraits>, public TTraits::AllocatorType
{
  public:
    typedef typename TTraits::EntryType EntryType;

    // src: PDB 1.10.155 (the const iterator: its constructors, the empty-slot test, the comparison and the
    // increment)
    struct ConstIterator
    {
        ConstIterator(EntryType *apTable, unsigned int auiSize) : pCurr(0), pEnd(0)
        {
            if (apTable)
            {
                pEnd = apTable + auiSize;
                pCurr = apTable;
                while (IsEmptySlot())
                    ++pCurr;
            }
        }
        ConstIterator(EntryType *apCurr, const EntryType *apEnd) : pCurr(apCurr), pEnd(apEnd)
        {
        }
        ConstIterator(const ConstIterator &arOther) : pCurr(arOther.pCurr), pEnd(arOther.pEnd)
        {
        }
        bool IsEmptySlot() const
        {
            return pCurr < pEnd && pCurr->pNext == 0;
        }
        bool operator!=(const ConstIterator &arOther) const
        {
            return pCurr != arOther.pCurr;
        }
        const ConstIterator &operator++()
        {
            // Q14: Advance before testing each slot, including the first.
            while (++pCurr < pEnd && !pCurr->pNext)
            {
            }
            return *this;
        }

        EntryType *pCurr;
        const EntryType *pEnd;
    };

  protected:
    template <class TFunctor> void ForEachImpl(const TFunctor &aFunctor) const;

  public:
    EntryType *pTable;
};

// src: PC_PDB_2019 0x1411f10d0
template <>
template <>
void BSTScatterTableBase<AvoidNodeTraits>::ForEachImpl<lambda_e605f7e88eeafd74738f9b7dda47583c>(
    const lambda_e605f7e88eeafd74738f9b7dda47583c &aFunctor) const
{
    ConstIterator iter(pTable, this->uiSize);
    ConstIterator iterEnd(pTable ? pTable + this->uiSize : 0, pTable ? pTable + this->uiSize : 0);
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    while (iter != iterEnd)
    {
        if (eResult != BSContainer::Continue)
            break;
        eResult = aFunctor(iter.pCurr->QKey(), iter.pCurr->QValue());
        ++iter;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e605f7e8
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")

// @f4 0x1411f37e0  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  unsigned __int64 iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(const CombatNavmeshSearchNode &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
struct CombatPathingSearchPolicyTunnel {
  char state[0x18];
  float fTunnelCost;
  float price(const CombatNavmeshSearchNode &parent, const CombatNavmeshSearchNode &location,
              const BSFastNavmeshEdgeHandle &edge, float length) const;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *spRequest;
  char goalState[0x1f8 - 0x178];
  CombatPathingSearchPolicyTunnel policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const CombatPathingSearchPolicyTunnel &,
                           const CombatNavmeshSearchNode &, const CombatNavmeshSearchNode &,
                           const BSFastNavmeshEdgeHandle &, float);
inline float CombatPathingSearchPolicyTunnel::price(const CombatNavmeshSearchNode &parent,
                                             const CombatNavmeshSearchNode &location,
                                             const BSFastNavmeshEdgeHandle &edge,
                                             float length) const {
  if (edge.surface.triangle == 0xffff)
    return fTunnelCost;
  return CombatPathingSearchPolicyStandard_CalculateCost(*this, parent, location, edge, length);
}
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the FlankDistant goal and Standard tunnel policy.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT *search, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *arNode,
                          const NiPoint3 &arLocation, unsigned short ausUserData) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *result = 0;
  TraversalFlags flags(arNode->NodeData.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->NodeData.depth;
  float lengthSoFar = arNode->NodeData.distance;
  Coverage covered = classify(*search->spRequest, arNode->NodeData.position);
  CombatNavmeshSearchNode goalNode(arNode->NodeData);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->NodeData.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *previousNode = arNode->pParentAStarNode ? arNode->pParentAStarNode : arNode;
    // Tunnel pricing tests the default-constructed edge's triangle index.
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(previousNode->NodeData.position));
    float fgoalCost =
        search->policy.price(previousNode->NodeData, goalNode, segmentKey, length);
    if (fgoalCost < real_7f7fffff) {
      goalNode.distance = previousNode->NodeData.distance + length;
      ++goalNode.depth;
      float accumulated = previousNode->fCost;
      AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(goalNode);
      node->fCost = accumulated + fgoalCost;
      node->fHeuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->pParentAStarNode = previousNode;
      node->ParentLink = arNode->ParentLink;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel

// @f4 0x1411f3a60  game/ai/combat/CombatPathBuilder.inl:266
namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard {
struct TraversalFlags;
struct Coverage {
  TraversalFlags flag() const;
  unsigned value;
  Coverage(bool v) : value(v) {}
};
struct TraversalFlags {
  enum { ParentFlags = 3, Covered = 4 };
  signed char bits;
  TraversalFlags(signed char b) : bits(b) {}
  operator signed char() const { return bits; }
  TraversalFlags operator|(TraversalFlags v) const {
    return TraversalFlags(bits | v.bits);
  }
};

inline TraversalFlags Coverage::flag() const {
  if (!static_cast<unsigned char>(value))
    return 0;
  return TraversalFlags::Covered;
}
struct NiPoint3 {
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
  NiPoint3 &operator=(const NiPoint3 &v) {
    x = v.x;
    y = v.y;
    z = v.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &v) const {
    return NiPoint3(x - v.x, y - v.y, z - v.z);
  }
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
  float distanceSquared(const NiPoint3 &p) const {
    NiPoint3 delta = *this - p;
    return delta.y * delta.y + delta.x * delta.x + delta.z * delta.z;
  }
};
struct PathTriangle {
  const struct NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle() {}
  PathTriangle &operator=(const PathTriangle &p) {
    mesh = p.mesh;
    triangle = p.triangle;
    return *this;
  }
  PathTriangle(const PathTriangle &p) : mesh(p.mesh), triangle(p.triangle) {}
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  NiPoint3 position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth;
  signed char flags;
  bool hasTraversalFlag() const {
    return ((static_cast<unsigned>(flags) >> 2) & 1) != 0;
  }
  CombatNavmeshSearchNode(const CombatNavmeshSearchNode &p)
      : surface(p.surface), position(p.position), distance(p.distance),
        edge(p.edge), depth(p.depth), flags(p.flags) {}
};
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  unsigned __int64 iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(const CombatNavmeshSearchNode &value)
      : fCost(0), fHeuristic(0), NodeData(value), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};
struct StandardCostPolicy {};
struct CombatNavmeshSearchT {
  char header[0x10];
  char pool[0x58];
  char openList[0x108];
  SearchSettings *spRequest;
  char goalState[0x1f8 - 0x178];
  StandardCostPolicy policy;
};
extern bool CombatPathingSearchArea_CheckPreferredLocation(CoverSet *, const NiPoint3 &, float);
inline Coverage classify(const SearchSettings &settings,
                         const NiPoint3 &point) {
  if (settings.cover && CombatPathingSearchArea_CheckPreferredLocation(settings.cover, point, settings.radius))
    return Coverage(true);
  return Coverage(false);
}
extern float CombatPathingSearchPolicyStandard_CalculateCost(const StandardCostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern void AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(void *, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *);
extern float fCombatPathingPreferredAreaCostMult_uValue_str;
extern const float real_7f7fffff;
// src: RTTI identifies the MultiGoal goal and Standard search policy.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT *search, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *arNode,
                          const NiPoint3 &arLocation, unsigned short ausUserData) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *result = 0;
  TraversalFlags flags(arNode->NodeData.flags | TraversalFlags::ParentFlags);
  unsigned char level = arNode->NodeData.depth;
  float lengthSoFar = arNode->NodeData.distance;
  Coverage covered = classify(*search->spRequest, arNode->NodeData.position);
  CombatNavmeshSearchNode goalNode(arNode->NodeData);
  goalNode.edge = ausUserData;
  goalNode.depth = level;
  goalNode.flags = covered.flag() | flags;
  goalNode.distance = lengthSoFar;
  goalNode.position = arLocation;
  const NiPoint3 candidatePoint = goalNode.position;
  float cost = arNode->NodeData.hasTraversalFlag() ? fCombatPathingPreferredAreaCostMult_uValue_str : 1.0f;
  cost *= real_7f7fffff;
  if (cost < real_7f7fffff) {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *previousNode = arNode->pParentAStarNode ? arNode->pParentAStarNode : arNode;
    BSFastNavmeshEdgeHandle segmentKey;
    float length =
        sqrtf(candidatePoint.distanceSquared(previousNode->NodeData.position));
    float fgoalCost = CombatPathingSearchPolicyStandard_CalculateCost(search->policy, previousNode->NodeData, goalNode,
                                  segmentKey, length);
    if (fgoalCost < FLT_MAX) {
      goalNode.distance = previousNode->NodeData.distance + length;
      ++goalNode.depth;
      float accumulated = previousNode->fCost;
      AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node =
          ::new (BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->pool)) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle(goalNode);
      node->fCost = accumulated + fgoalCost;
      node->fHeuristic = cost;
      AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_AddNode(search->openList, node);
      node->pParentAStarNode = previousNode;
      node->ParentLink = arNode->ParentLink;
      result = node;
    }
  }
  return result;
}
}   // namespace ns_CombatNavmeshSearchT_AddGoalNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard

// @f4 0x1411f3ce0  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel {
// CombatNavmeshSearchT<CombatPathingGoalPolicyFindTargetLocation,
// CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard>>, virtual slot 5:
// scores a neighbour location from the current node and queues it with its parent.

extern float fCombatPathingAddNodeMaxCost_uValue_str;

struct BSNavmesh
{
    virtual void Unk00();
    virtual int QNavmeshID();
};

struct CombatNavmeshSearchNode
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    char pad0a[6];
    float x, y, z;
};

struct BSFastNavmeshEdgeHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    char pad0a[6];
    unsigned int iEdgeIndex;
};

struct Node_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel
{
    float fCost;
    CombatNavmeshSearchNode location;
};

struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle
{
    char pad00[0x30];
    void* ParentLink_pNavMesh;
    unsigned short ParentLink_usTriangle;
    char pad3a[6];
    unsigned int ParentLink_iEdgeIndex;
    char pad44[0xc];
    Node_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel* pParentAStarNode;
};

struct CombatNavmeshSearchT;


struct Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel
{
    char pad00[0x18];
    float defaultCost;
};

float CombatPathingSearchPolicyStandard_CalculateCost(Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel* policy, CombatNavmeshSearchNode* from, CombatNavmeshSearchNode* to, BSFastNavmeshEdgeHandle* edge, float distance);
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(CombatNavmeshSearchT* search, unsigned int key, CombatNavmeshSearchNode* location, float cost, float distance);

struct CombatNavmeshSearchT
{
    char pad000[0x1e8];
    float Goal_Location_x, Goal_Location_y, Goal_Location_z;
    char pad1f4[0x4];
    Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel policy;
};

void CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT* self, CombatNavmeshSearchNode* arNode, BSFastNavmeshEdgeHandle* arLink, Node_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel* apParentNode, float afCostMult)
{
    CombatNavmeshSearchNode* parentNode = &apParentNode->location;
    float dx = parentNode->x - arNode->x;
    float dy = parentNode->y - arNode->y;
    float dz = parentNode->z - arNode->z;
    Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel* policy = &self->policy;
    float cost;
    if (arLink->usTriangle == 0xffff)
        cost = policy->defaultCost;
    else
        cost = CombatPathingSearchPolicyStandard_CalculateCost(policy, parentNode, arNode, arLink, sqrtf(dx * dx + dy * dy + dz * dz));
    if (cost > fCombatPathingAddNodeMaxCost_uValue_str)
        cost = fCombatPathingAddNodeMaxCost_uValue_str;
    else if (!(cost >= 0.0f))
        cost = 0.0f;
    float base = apParentNode->fCost;
    unsigned int id = arNode->pNavMesh->QNavmeshID();
    unsigned int uikey = arNode->usTriangle | (id << 16);
    float gx = arNode->x - self->Goal_Location_x;
    float gy = arNode->y - self->Goal_Location_y;
    float gz = arNode->z - self->Goal_Location_z;
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* pnode = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(self, uikey, arNode, base + cost * afCostMult, sqrtf(gx * gx + gy * gy + gz * gz));
    if (pnode)
    {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink_pNavMesh = arLink->pNavMesh;
        pnode->ParentLink_usTriangle = arLink->usTriangle;
        pnode->ParentLink_iEdgeIndex = arLink->iEdgeIndex;
    }
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel

// @f4 0x1411f3e40  game/ai/combat/CombatPathBuilder.inl:242
namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard {
// CombatNavmeshSearchT<goal policy, CombatPathingSearchPolicyStandard>, virtual slot 5:
// scores a neighbour location from the current node and queues it with its parent.

extern float fCombatPathingAddNodeMaxCost_uValue_str;

struct BSNavmesh
{
    virtual void Unk00();
    virtual int QNavmeshID();
};

struct CombatNavmeshSearchNode
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    char pad0a[6];
    float x, y, z;
};

struct BSFastNavmeshEdgeHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    char pad0a[6];
    unsigned int iEdgeIndex;
};

struct Node_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard
{
    float fCost;
    CombatNavmeshSearchNode location;
};

struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle
{
    char pad00[0x30];
    void* ParentLink_pNavMesh;
    unsigned short ParentLink_usTriangle;
    char pad3a[6];
    unsigned int ParentLink_iEdgeIndex;
    char pad44[0xc];
    Node_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard* pParentAStarNode;
};

struct CombatNavmeshSearchT;


struct Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard
{
    char pad00[0x18];
    float defaultCost;
};

float CombatPathingSearchPolicyStandard_CalculateCost(Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard* policy, CombatNavmeshSearchNode* from, CombatNavmeshSearchNode* to, BSFastNavmeshEdgeHandle* edge, float distance);
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(CombatNavmeshSearchT* search, unsigned int key, CombatNavmeshSearchNode* location, float cost, float distance);

struct CombatNavmeshSearchT
{
    char pad000[0x1e8];
    float Goal_Location_x, Goal_Location_y, Goal_Location_z;
    char pad1f4[0x4];
    Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard policy;
};

void CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT* self, CombatNavmeshSearchNode* arNode, BSFastNavmeshEdgeHandle* arLink, Node_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard* apParentNode, float afCostMult)
{
    CombatNavmeshSearchNode* parentNode = &apParentNode->location;
    float dx = parentNode->x - arNode->x;
    float dy = parentNode->y - arNode->y;
    float dz = parentNode->z - arNode->z;
    Policy_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard* policy = &self->policy;
    float cost = CombatPathingSearchPolicyStandard_CalculateCost(policy, parentNode, arNode, arLink, sqrtf(dx * dx + dy * dy + dz * dz));
    if (cost > fCombatPathingAddNodeMaxCost_uValue_str)
        cost = fCombatPathingAddNodeMaxCost_uValue_str;
    else if (!(cost >= 0.0f))
        cost = 0.0f;
    float base = apParentNode->fCost;
    unsigned int id = arNode->pNavMesh->QNavmeshID();
    unsigned int uikey = arNode->usTriangle | (id << 16);
    float gx = arNode->x - self->Goal_Location_x;
    float gy = arNode->y - self->Goal_Location_y;
    float gz = arNode->z - self->Goal_Location_z;
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle* pnode = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(self, uikey, arNode, base + cost * afCostMult, sqrtf(gx * gx + gy * gy + gz * gz));
    if (pnode)
    {
        pnode->pParentAStarNode = apParentNode;
        pnode->ParentLink_pNavMesh = arLink->pNavMesh;
        pnode->ParentLink_usTriangle = arLink->usTriangle;
        pnode->ParentLink_iEdgeIndex = arLink->iEdgeIndex;
    }
}
}   // namespace ns_CombatNavmeshSearchT_AddNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard

// @f4 0x1411f3f90  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel {
struct NiPoint3 { float x, y, z; };
struct LocalVt { void* f0; uint32_t (*QNavmeshID)(void*); };
struct Obj { LocalVt* vtbl; };
struct BSFastNavmeshTriLocation { Obj* pNavMesh; uint16_t usTriangle; uint8_t pad0a[6]; NiPoint3 Location; };
struct CombatNavmeshSearchNode {
    Obj* pNavMesh; uint16_t usTriangle, pad0a; uint32_t pad0c;
    NiPoint3 Location; uint32_t pad1c; float fDistance; uint16_t usUserData; uint8_t ucGoalIndex; uint8_t Flags;
};
struct CombatPathingRequest {
    uint8_t pad00[0xc0];
    float ActorAttributes_fRadius;
    uint8_t padc4[0x94];
    void* spSearchArea;
};
struct CombatNavmeshSearchT {
    uint8_t pad00[0x120];
    void* pStartAStarNode;
    uint8_t pad128[0x48];
    CombatPathingRequest* spRequest;
    uint8_t pad178[0x70];
    NiPoint3 Goal_Location;
    void InitStartNode(BSFastNavmeshTriLocation* src, float arg3);
};

extern "C" {
bool CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(CombatNavmeshSearchT* self, uint32_t packed, CombatNavmeshSearchNode* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT::InitStartNode(BSFastNavmeshTriLocation* arStartNode, float afCost)
{
    CombatPathingRequest* sub = this->spRequest;
    uint32_t hit = (sub->spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(sub->spSearchArea, &arStartNode->Location, sub->ActorAttributes_fRadius)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    Obj* obj = arStartNode->pNavMesh;
    uint16_t w = arStartNode->usTriangle;
    CombatNavmeshSearchNode node;
    float x = arStartNode->Location.x; float y = arStartNode->Location.y; float z = arStartNode->Location.z;
    node.usUserData = 0; node.ucGoalIndex = 0;
    node.Location.x = x; node.Location.y = y; node.Location.z = z;
    node.pNavMesh = obj; node.usTriangle = w;
    node.fDistance = 0.0f;
    node.Flags = fl;
    uint32_t hi = obj->vtbl->QNavmeshID(obj);
    uint32_t p = hi << 16;
    float dy = y - this->Goal_Location.y;
    float dx = x - this->Goal_Location.x;
    float dz = z - this->Goal_Location.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    uint32_t packed = w | p;
    void* res = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(this, packed, &node, afCost, dist);
    if (!this->pStartAStarNode) this->pStartAStarNode = res;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel

// @f4 0x1411f40e0  game/ai/combat/CombatPathBuilder.inl:219
namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard {
struct NiPoint3 { float x, y, z; };
struct LocalVt { void* f0; uint32_t (*QNavmeshID)(void*); };
struct Obj { LocalVt* vtbl; };
struct BSFastNavmeshTriLocation { Obj* pNavMesh; uint16_t usTriangle; uint8_t pad0a[6]; NiPoint3 Location; };
struct CombatNavmeshSearchNode {
    Obj* pNavMesh; uint16_t usTriangle, pad0a; uint32_t pad0c;
    NiPoint3 Location; uint32_t pad1c; float fDistance; uint16_t usUserData; uint8_t ucGoalIndex; uint8_t Flags;
};
struct CombatPathingRequest {
    uint8_t pad00[0xc0];
    float ActorAttributes_fRadius;
    uint8_t padc4[0x94];
    void* spSearchArea;
};
struct CombatNavmeshSearchT {
    uint8_t pad00[0x120];
    void* pStartAStarNode;
    uint8_t pad128[0x48];
    CombatPathingRequest* spRequest;
    uint8_t pad178[0x70];
    NiPoint3 Goal_Location;
    void InitStartNode(BSFastNavmeshTriLocation* src, float arg3);
};

extern "C" {
bool CombatPathingSearchArea_CheckPreferredLocation(void* obj, void* pos, float limit);
void* AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(CombatNavmeshSearchT* self, uint32_t packed, CombatNavmeshSearchNode* st, float farg, float dist);
}

// Initializes a navmesh search start node and records it when the slot is empty.
// src: RTTI
void CombatNavmeshSearchT::InitStartNode(BSFastNavmeshTriLocation* arStartNode, float afCost)
{
    CombatPathingRequest* sub = this->spRequest;
    uint32_t hit = (sub->spSearchArea && CombatPathingSearchArea_CheckPreferredLocation(sub->spSearchArea, &arStartNode->Location, sub->ActorAttributes_fRadius)) ? 1 : 0;
    uint8_t fl = ((uint8_t)hit) ? 4 : 0;
    Obj* obj = arStartNode->pNavMesh;
    uint16_t w = arStartNode->usTriangle;
    CombatNavmeshSearchNode node;
    float x = arStartNode->Location.x; float y = arStartNode->Location.y; float z = arStartNode->Location.z;
    node.usUserData = 0; node.ucGoalIndex = 0;
    node.Location.x = x; node.Location.y = y; node.Location.z = z;
    node.pNavMesh = obj; node.usTriangle = w;
    node.fDistance = 0.0f;
    node.Flags = fl;
    uint32_t hi = obj->vtbl->QNavmeshID(obj);
    uint32_t p = hi << 16;
    float dy = y - this->Goal_Location.y;
    float dx = x - this->Goal_Location.x;
    float dz = z - this->Goal_Location.z;
    float dist = sqrtf(dx * dx + dy * dy + dz * dz);
    uint32_t packed = w | p;
    void* res = AStarSearch_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_3_AddNode(this, packed, &node, afCost, dist);
    if (!this->pStartAStarNode) this->pStartAStarNode = res;
}
}   // namespace ns_CombatNavmeshSearchT_AddStartNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard

// @f4 0x1411f4c20  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  PathKey iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
struct AStarSearch_MapEntry {
  PathKey First;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *Second;
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
// A full page holds 84 ordered key and node pairs and 85 children.
struct BSTBTreePolicy {
  unsigned uiActiveEntry, uiAllocatedSize;
  BSTBTreePolicy_Node *pRoot;
  BSTBTreePolicy_Node *pAvailNodes;
  bool find(const PathKey &key, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node) const {
    for (BSTBTreePolicy_Node *page = pRoot; page;) {
      unsigned first = 0, last = page->uiUsedEntries;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->Entries[mid].First)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->uiUsedEntries && page->Entries[last].First == key) {
          node = page->Entries[last].Second;
          return true;
        }
      }
      page = page->pNodes[last];
    }
    return false;
  }
};
struct CombatPathingSearchPolicyTunnel;
extern float CombatPathingSearchPolicyStandard_CalculateCost(CombatPathingSearchPolicyTunnel &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
struct CombatPathingSearchPolicyTunnel {
  void *context[3];
  float fTunnelCost;
  float evaluateCost(const CombatNavmeshSearchNode &start, const CombatNavmeshSearchNode &dest,
                     const BSFastNavmeshEdgeHandle &edge, float length) {
    return edge.surface.triangle == 0xffff
               ? fTunnelCost
               : CombatPathingSearchPolicyStandard_CalculateCost(*this, start, dest, edge, length);
  }
};
struct Frontier {
  char pool[0x40];
  BSTBTreePolicy index;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *spRequest;
  char settings[0x70];
  PathPoint Goal_Location;

  CombatPathingSearchPolicyTunnel policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(BSTBTreePolicy *, const PathKey &, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *const &);

enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node, float cost) {
  if (cost >= node->fCost)
    return Unchanged;
  else {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *old = node;
    if (old->ppPrevNode)
      *old->ppPrevNode = old->pNextNode;
    if (old->pNextNode)
      old->pNextNode->ppPrevNode = old->ppPrevNode;
    old->ppPrevNode = 0;
    old->pNextNode = 0;
    node->fCost = cost;
    return Improved;
  }
}
// src: RTTI identifies the calling tunnel search specialization.
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(CombatNavmeshSearchT *search, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *source,
                          const CombatNavmeshSearchNode &arNode, const BSFastNavmeshEdgeHandle &arLink) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node = 0;
  if (source) {
    SearchLimits *limits = search->spRequest;
    if (limits->radius >= real_7f7fffff ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->NodeData.position));
      float distance = length + source->NodeData.distance;
      if (distance <= limits->distance) {
        float cost =
            search->policy.evaluateCost(source->NodeData, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          Frontier &frontier = search->frontierState;
          cost += source->fCost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (frontier.index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(frontier.pool);
            node = storage ? ::new (storage) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle : 0;
            node->iKey = key;
            node->fCost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&frontier.index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->NodeData = arNode;
            node->NodeData.distance = distance;
            node->fHeuristic =
                sqrtf(arNode.position.squaredDistance(search->Goal_Location));
            node->ParentLink = arLink;
            break;
          case Improved:
            node->ParentLink = arLink;
            node->NodeData.position = arNode.position;
            node->NodeData.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel

// @f4 0x1411f4fe0  game/ai/combat/CombatPathBuilder.inl:503
namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard {
struct PathTriangle {
  NavMeshInfo *mesh;
  unsigned short triangle;
  PathTriangle &operator=(const PathTriangle &t) {
    mesh = t.mesh;
    triangle = t.triangle;
    return *this;
  }
};
struct BSFastNavmeshEdgeHandle {
  PathTriangle surface;
  unsigned iEdgeIndex;
};
struct CombatNavmeshSearchNode {
  PathTriangle surface;
  PathPoint position;
  unsigned positionState;
  float distance;
  unsigned short edge;
  unsigned char depth, flags;
  CombatNavmeshSearchNode() : distance(0), edge(0), depth(0), flags(0) {}
  CombatNavmeshSearchNode &operator=(const CombatNavmeshSearchNode &p) {
    surface = p.surface;
    position = p.position;
    distance = p.distance;
    edge = p.edge;
    depth = p.depth;
    flags = p.flags;
    return *this;
  }
};
typedef unsigned __int64 PathKey;
struct AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle {
  float fCost, fHeuristic;
  CombatNavmeshSearchNode NodeData;
  BSFastNavmeshEdgeHandle ParentLink;
  PathKey iKey;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pParentAStarNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle **ppPrevNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *pNextNode;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}
};
struct AStarSearch_MapEntry {
  PathKey First;
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *Second;
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
struct BSTBTreePolicy {
  unsigned uiActiveEntry, uiAllocatedSize;
  BSTBTreePolicy_Node *pRoot;
  BSTBTreePolicy_Node *pAvailNodes;
  bool find(const PathKey &key, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node) const {
    for (BSTBTreePolicy_Node *page = pRoot; page;) {
      unsigned first = 0, last = page->uiUsedEntries;
      if (last) {
        do {
          unsigned mid = (first + last) / 2;
          if (key <= page->Entries[mid].First)
            last = mid;
          else
            first = mid + 1;
        } while (first < last);
        if (last < page->uiUsedEntries && page->Entries[last].First == key) {
          node = page->Entries[last].Second;
          return true;
        }
      }
      page = page->pNodes[last];
    }
    return false;
  }
};
struct CostPolicy {
  void *context[3];
  float fallback;
};
struct Frontier {
  char pool[0x40];
  BSTBTreePolicy index;
};
struct CombatNavmeshSearchT {
  char header[0x10];
  Frontier frontierState;
  char searchState[0x108];
  SearchLimits *spRequest;
  char settings[0x70];
  PathPoint Goal_Location;
  CostPolicy policy;
};
extern const float real_7f7fffff;
extern void *BSTObjectArena_Reserve_CombatNavmeshSearchNode(void *);
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(BSTBTreePolicy *, const PathKey &, AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *const &);
extern float CombatPathingSearchPolicyStandard_CalculateCost(CostPolicy &, const CombatNavmeshSearchNode &,
                           const CombatNavmeshSearchNode &, const BSFastNavmeshEdgeHandle &, float);
enum NodeUpdate { Created, Improved, Unchanged };
static NodeUpdate improve(AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *&node, float cost) {
  if (cost >= node->fCost)
    return Unchanged;
  else {
    AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *old = node;
    if (old->ppPrevNode)
      *old->ppPrevNode = old->pNextNode;
    if (old->pNextNode)
      old->pNextNode->ppPrevNode = old->ppPrevNode;
    old->ppPrevNode = 0;
    old->pNextNode = 0;
    node->fCost = cost;
    return Improved;
  }
}
AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard(CombatNavmeshSearchT *search,
                          AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *source, const CombatNavmeshSearchNode &arNode,
                          const BSFastNavmeshEdgeHandle &arLink) {
  AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle *node = 0;
  if (source) {
    SearchLimits *limits = search->spRequest;
    if (limits->radius >= FLT_MAX ||
        arNode.position.squaredDistance(limits->center) <=
            limits->radius * limits->radius) {
      float length =
          sqrtf(arNode.position.squaredDistance(source->NodeData.position));
      float distance = length + source->NodeData.distance;
      if (distance <= limits->distance) {
        float cost =
            CombatPathingSearchPolicyStandard_CalculateCost(search->policy, source->NodeData, arNode, arLink, length);
        if (cost < real_7f7fffff) {
          BSTBTreePolicy &index = search->frontierState.index;
          cost += source->fCost;
          PathKey key = (arNode.surface.mesh->GetID() << 16) |
                        static_cast<PathKey>(arNode.surface.triangle);
          NodeUpdate status;
          if (index.find(key, node)) {
            status = improve(node, cost);
          } else {
            void *storage = BSTObjectArena_Reserve_CombatNavmeshSearchNode(search->frontierState.pool);
            if (storage)
              node = ::new (storage) AStarNode_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle;
            else
              node = 0;
            node->iKey = key;
            node->fCost = cost;
            BSTBTreePolicy_SetAtImpl_uint64_AStarNode_CombatNavmeshSearchNode_CombatBehaviorChargingMovement_2(&index, key, node);
            status = Created;
          }
          switch (status) {
          case Created:
            node->NodeData = arNode;
            node->NodeData.distance = distance;
            node->fHeuristic =
                sqrtf(arNode.position.squaredDistance(search->Goal_Location));
            node->ParentLink = arLink;
            break;
          case Improved:
            node->ParentLink = arLink;
            node->NodeData.position = arNode.position;
            node->NodeData.distance = distance;
            break;
          default:
            node = 0;
            break;
          }
        }
      }
    }
  }
  return node;
}
}   // namespace ns_CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard

// @f4 0x1411f58b0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel {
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
extern int BSTArray_ForEach_lambda_3763d2dd(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_3763d2dd(this, visitor) == BSContainer::Continue;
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
class CombatPathingGoalPolicyMultiGoal : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
};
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
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411f58b0
template <>
bool CombatNavmeshSearchT<
    CombatPathingGoalPolicyMultiGoal,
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
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyTunnel

// @f4 0x1411f5ea0  game/ai/combat/CombatPathBuilder.inl:394
namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard {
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
extern int BSTArray_ForEach_lambda_3763d2dd(const ShapeCollection *, const ShapeVisitor &) throw();
struct ShapeCollection {
  bool Check(const SearchSphere &sphere) const {
    ShapeVisitor visitor = {sphere};
    return BSTArray_ForEach_lambda_3763d2dd(this, visitor) == BSContainer::Continue;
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
class CombatPathingGoalPolicyMultiGoal : public CombatPathingGoalPolicy {
  BSFastNavmeshTriLocation GoalLocation;
};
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
extern SearchNode *CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard(void *, const SearchNode *,
                                 const CombatNavmeshSearchNode &,
                                 const BSFastNavmeshEdgeHandle &) throw();
template <class G, class S>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public G, public S {
protected:
  virtual bool GetNodeConnections(const SearchNode *apNode,
                                  BSTSmallArray<SearchNode *, 3> &arNodes);
};

// src: PC_PDB_2019 0x1411f5ea0
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyMultiGoal,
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
        CombatNavmeshSearchT_CreateNode_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard(this, &source, nodeArray[i].first, nodeArray[i].second);
    if (node)
      arNodes.Add(node);
  }
  pLastSearchedNode->NodeData_Flags |= 1;
  return true;
}
}   // namespace ns_CombatNavmeshSearchT_GetNodeConnections_CombatPathingGoalPolicyMultiGoal_CombatPathingSearchPolicyStandard

// @f4 0x1411f6d90  game/ai/combat/CombatTunnelPath.inl:103
namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyMultiGoal {
extern "C" {
int CombatNavmeshSearchT_Search_CombatPathingGoalPolicyMultiGoal(void* self);
}


struct BSNavmeshTriangle {
    uint16_t Vertices[3];
    uint16_t pad[9];
};

struct BSNavmesh {
    uint8_t pad00[0x10];
    NiPoint3* Vertices_pBuffer;
    uint8_t pad18[0x10];
    BSNavmeshTriangle* Triangles_pBuffer;
};

struct CombatNavmeshSearchNode {
    BSNavmesh* mesh;
    uint16_t usTriangle;
    uint16_t pad0a;
    uint32_t pad0c;
    NiPoint3 Location;
    float f1c;
    float fDistance;
    uint16_t usUserData;
    uint8_t ucGoalIndex;
    uint8_t Flags;
};

struct BSFastNavmeshEdgeHandle {
    BSNavmesh* mesh;
    uint16_t u08;
    uint16_t pad0a;
    uint32_t pad0c;
    uint32_t iEdgeIndex;
    uint32_t pad14;
};

template <class T>
struct Array : BSTArrayHeapAllocator, BSTArrayBase {
    T* data_ptr() { return (T*)data; }
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
};

extern "C" {
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(Array<CombatNavmeshSearchNode>* arr, uint32_t idx, const CombatNavmeshSearchNode* item);
void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(Array<BSFastNavmeshEdgeHandle>* arr, uint32_t idx, const BSFastNavmeshEdgeHandle* item);
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(void* arr1a8, CombatNavmeshSearchNode* item);
}

template <class T0, class T1>
struct CombatNavmeshSearchTunnel {
    uint8_t pad000[0x178];
    Array<CombatNavmeshSearchNode> a178;
    Array<BSFastNavmeshEdgeHandle> a190;
    uint8_t a1a8[0x18];
    uint8_t pad1c0[0x54];
    uint8_t bTunneled;
    int UpdateSearchTunnel();
};

static inline uint32_t Find(Array<BSFastNavmeshEdgeHandle>* arr, uint16_t val) {
    uint32_t idx = (uint32_t)-1;
    uint32_t n = arr->size;
    for (uint32_t i = 0; i < n && idx == (uint32_t)-1; ++i) {
        if ((*arr)[i].u08 == val) {
            idx = i;
        }
    }
    return idx;
}

// src: RTTI
template <class T0, class T1>
int CombatNavmeshSearchTunnel<T0, T1>::UpdateSearchTunnel() {
    int eresult = CombatNavmeshSearchT_Search_CombatPathingGoalPolicyMultiGoal(this);
    if (this->bTunneled) {
        Array<BSFastNavmeshEdgeHandle>* linkArray = &this->a190;
        Array<CombatNavmeshSearchNode>* p178 = &this->a178;
        void* p1a8 = this->a1a8;
        uint32_t idx = Find(linkArray, 0xffff);
        if (idx < (uint32_t)-1) {
            CombatNavmeshSearchNode* arr = p178->data_ptr();
            BSNavmesh* mesh = arr[idx].mesh;
            const BSNavmeshTriangle& tri = mesh->Triangles_pBuffer[arr[idx].usTriangle];
            const NiPoint3* verts = mesh->Vertices_pBuffer;
            NiPoint3 s = verts[tri.Vertices[0]];
            for (int k = 1; k < 3; ++k) {
                s += verts[tri.Vertices[k]];
            }
            float cx = s.x * 0.333333f;
            float cy = s.y * 0.333333f;
            float cz = s.z * 0.333333f;
            if (idx == 0 && (arr[0].Location.x != cx || arr[0].Location.y != cy || arr[0].Location.z != cz)) {
                {
                    CombatNavmeshSearchNode tmp;
                    tmp.mesh = arr[0].mesh;
                    tmp.usTriangle = arr[0].usTriangle;
                    tmp.Location = arr[0].Location;
                    tmp.fDistance = arr[0].fDistance;
                    tmp.usUserData = arr[0].usUserData;
                    tmp.ucGoalIndex = arr[0].ucGoalIndex;
                    tmp.Flags = arr[0].Flags;
                    BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(p178, 0, &tmp);
                }
                {
                    BSFastNavmeshEdgeHandle tmp2;
                    tmp2.mesh = (*p178)[0].mesh;
                    tmp2.u08 = 0xffff;
                    tmp2.iEdgeIndex = 0xffff;
                    BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(linkArray, 0, &tmp2);
                }
                BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, p178->data_ptr());
                idx = 1;
            }
            CombatNavmeshSearchNode* elem = &p178->data_ptr()[idx];
            elem->Location.x = cx;
            elem->Location.y = cy;
            elem->Location.z = cz;
            BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Add(p1a8, elem);
        }
    }
    return eresult;
}

template int CombatNavmeshSearchTunnel<CombatPathingGoalPolicyMultiGoal, CombatPathingSearchPolicyStandard>::UpdateSearchTunnel();
}   // namespace ns_CombatNavmeshSearchTunnel_Search_CombatPathingGoalPolicyMultiGoal
