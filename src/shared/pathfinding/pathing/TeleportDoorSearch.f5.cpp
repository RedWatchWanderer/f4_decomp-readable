// Functions of shared/pathfinding/pathing/TeleportDoorSearch in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "TESObjectREFR.h"
#include <new>
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/BSPathingLockData.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/AStarSearchBase.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "enums/CREATE_ASTARNODE_RESULT.h"

// @f4 0x14077cb60  shared/pathfinding/pathing/TeleportDoorSearch.cpp:126
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS

class TeleportDoorSearch;
class TESWorldSpace;
class TESObjectCELL;

struct ParentSpaceNode {
  bool bWorldSpace;
  TESWorldSpace *pWorldSpace;
  TESObjectCELL *pInteriorCell;
};

struct TeleportLink {
  TESObjectREFR *pDoor;
  NiPoint3 DoorTeleportLocation;
};

template <class Data, class Link> class AStarNode {
public:
  float fCost, fHeuristic;
  Data NodeData;
  Link ParentLink;
  unsigned __int64 iKey;
  AStarNode *pParentAStarNode;
  AStarNode **ppPrevNode;
  AStarNode *pNextNode;
  void unlink() {
    if (ppPrevNode)
      *ppPrevNode = pNextNode;
    if (pNextNode)
      pNextNode->ppPrevNode = ppPrevNode;
    ppPrevNode = 0;
    pNextNode = 0;
  }
  AStarNode()
      : fCost(0), fHeuristic(0), iKey(0), pParentAStarNode(0), ppPrevNode(0),
        pNextNode(0) {}
};

typedef AStarNode<ParentSpaceNode, TeleportLink> Node;
template <class T, int N>
class BSTSmallArray
    : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N>> {
  typedef BSTSmallArrayHeapAllocator<sizeof(T) * N> Storage;
  struct Buffer {
    unsigned flagsAndCapacity;
    union {
      T local[N];
      T *heap;
    };
  };

public:
  void Add(const T &value) {
    Buffer &buffer = *reinterpret_cast<Buffer *>(this->ExtendedBuffer);
    unsigned index =
        this->AddUninitialized(BSTArrayAllocatorFunctor<Storage>(this),
                               buffer.flagsAndCapacity & 0x7fffffff, sizeof(T));
    if (index != ~0u) {
      T *data =
          buffer.flagsAndCapacity & 0x80000000 ? buffer.local : buffer.heap;
      new (data + index) T(value);
    }
  }
};

typedef BSTSmallArray<Node *, 1> Connections;


template <class T, class Allocator, unsigned PageSize>
class BSTObjectArena : public Allocator {
  struct Page {
    T items[PageSize];
    Page *pNext;
  };
  Page *pHead, **ppTail, *pCurr, *pAvail;
  T *pCurrAddPos, *pCurrHeadPos;
  unsigned Size;
  void *Reserve();

public:
  BSTObjectArena()
      : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0),
        pCurrAddPos(0), pCurrHeadPos(0), Size(0) {}
  ~BSTObjectArena();
  T *Create() { return new (Reserve()) T; }

  struct const_iterator {
    const T *pPos;
    const Page *pPage;
    const_iterator(const T *pos, const Page *page) : pPos(pos), pPage(page) {}
    const_iterator(const const_iterator &rhs) : pPos(rhs.pPos), pPage(rhs.pPage) {}
    const T &operator*() const { return *pPos; }
    bool operator!=(const const_iterator &rhs) const { return pPos != rhs.pPos; }
    const_iterator &operator++() {
      if (++pPos >= pPage->items + PageSize) {
        pPage = pPage->pNext;
        if (pPage)
          pPos = pPage->items;
      }
      return *this;
    }
  };
  const_iterator end() const {
    const T *pos = pCurrAddPos;
    if (pCurr && pos >= pCurr->items + PageSize && pCurr->pNext)
      pos = pCurr->pNext->items;
    return const_iterator(pos, 0);
  }
  const_iterator begin() const {
    return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? pCurrHeadPos : 0, pHead);
  }
};

template <class Data, class Link, int N> class AStarNodeHeap {
public:
  BSTObjectArena<AStarNode<Data, Link>, BSTObjectArenaHeapAlloc, N> Arena;
  AStarNode<Data, Link> *AllocateNode() { return Arena.Create(); }
};
template <class Data, class Link> struct DefaultConstructNodeHelper {
  typedef AStarNodeHeap<Data, Link, 512> Heap;
  Heap &rHeap;
  explicit DefaultConstructNodeHelper(Heap &arHeap) : rHeap(arHeap) {}
  AStarNode<Data, Link> *Create() const { return rHeap.AllocateNode(); }
};
struct NodeIndex;
// The insertion passes the map policy and the addresses of both stack slots.
extern bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2(NodeIndex *self, const unsigned __int64 &arKey,
                          Node *const &arValue);
struct NodeIndex {
  struct Entry {
    unsigned __int64 First;
    Node *Second;
  };
  struct Page {
    Entry Entries[84];
    Page *pNodes[85];
    unsigned uiUsedEntries;
  };
  unsigned uiActiveEntry, uiAllocatedSize;
  Page *pRoot, *pAvailNodes;
  bool Find(unsigned __int64 k, Node *&out) const {
    for (Page *page = pRoot; page;) {
      const unsigned count = page->uiUsedEntries;
      unsigned low = 0, high = count;
      while (low < high) {
        unsigned mid = (low + high) / 2;
        if (k <= page->Entries[mid].First)
          high = mid;
        else
          low = mid + 1;
      }
      if (high < count && page->Entries[high].First == k) {
        out = page->Entries[high].Second;
        return true;
      }
      page = page->pNodes[high];
    }
    return false;
  }
};

template <class Data, class Link, int N>
class AStarSearch : public AStarSearchBase {
protected:
  virtual ~AStarSearch();
  AStarNodeHeap<Data, Link, 512> NodeHeap;
  struct NodeMap {
    char traits[8];
    NodeIndex policy;
  } AStarNodeMap;
  char searchData[0x158 - 0x68];
  enum NodeResult { Created, Improved, Unchanged };
  template <class Helper>
  __forceinline NodeResult
  GetOrCreateAStarNode(unsigned __int64 key, float cost, const Helper &arHelper,
                       Node *&pnode) {
    NodeIndex &index = AStarNodeMap.policy;
    if (index.Find(key, pnode)) {
      if (cost >= pnode->fCost)
        return Unchanged;
      pnode->unlink();
      pnode->fCost = cost;
      return Improved;
    }
    pnode = arHelper.Create();
    pnode->iKey = key;
    pnode->fCost = cost;
    BSTBTreePolicy_SetAtImpl_uint64_AStarNode_ParentSpaceNode_TeleportDoorSearch_2(&index, key, pnode);
    return Created;
  }
  __forceinline NodeResult GetOrCreateAStarNode(unsigned __int64 aiKey,
                                                float afCost,
                                                Node *&arpRetNode) {
    DefaultConstructNodeHelper<Data, Link> constructNodeHelper(NodeHeap);
    return GetOrCreateAStarNode(aiKey, afCost, constructNodeHelper, arpRetNode);
  }
};

typedef BSTObjectArena<TESObjectREFR *, BSTObjectArenaScrapAlloc, 32> DoorList;
class TESWorldSpace {
public:
  unsigned FindTeleportDoorsForLocation(const NiPoint3 &, float, DoorList &) const;
  void BuildTeleportDoorList(DoorList &) const;
};
class TESObjectCELL {
public:
  unsigned FindTeleportDoorsForLocation(const NiPoint3 &, float, DoorList &);
  void BuildTeleportDoorList(DoorList &);
};
class DoorTeleportData {
public:
  TESWorldSpace *GetTeleportWorldSpace();
  TESObjectCELL *GetTeleportCell();
  const NiPoint3 &GetTeleportPosition();
};

extern DoorTeleportData *TESObjectREFR_GetTeleport(const TESObjectREFR *self);
extern bool TESObjectREFR_GetMinUseDoor(const TESObjectREFR *self);
extern float TESObjectREFR_GetDistanceFromPoint(const TESObjectREFR *self, const NiPoint3 &aPt);
struct CanOpenLock {
  TeleportDoorSearch *__this;
};
extern bool TeleportDoorSearch_lambda_61c32295_operator_call(const CanOpenLock *self, unsigned int formID);
extern const float fMinimalUsePathingCostSC_uValue_str;

namespace BSPathing {
enum TELEPORT_DOOR_PATH_RESTRICTION { TELEPORT_DOOR_PATH_NONE, TELEPORT_DOOR_PATH_START_SPACE_ONLY, TELEPORT_DOOR_PATH_INTERIORS_ONLY };
enum DOOR_LOCK_DISPOSITION { DOOR_LOCK_DISPOSITION_NORMAL, DOOR_LOCK_DISPOSITION_IGNORELOCKS, DOOR_LOCK_DISPOSITION_LOCKS_ARE_MINIMAL_USE, DOOR_LOCK_DISPOSITION_RADIO };
}

class TeleportDoorSearch : public AStarSearch<ParentSpaceNode, TeleportLink, 1> {
public:
  virtual bool GetNodeConnections(const Node *apNode, Connections &aRetNodes);
  ParentSpaceNode StartNode;
  BSPathingLocation StartLocation;
  ParentSpaceNode GoalNode;
  BSPathing::TELEPORT_DOOR_PATH_RESTRICTION Restrictions;
  float fMaxDist;
  BSPathingLockData *pLockData;
  BSPathing::DOOR_LOCK_DISPOSITION DoorLockDisposition;
};

// src: PC_PDB_2019 0x14077cb60
bool TeleportDoorSearch::GetNodeConnections(const Node *apNode, Connections &aRetNodes) {
  DoorList doorList;
  const float distLeft = fMaxDist - apNode->fCost;
  const NiPoint3 &startPt = apNode->pParentAStarNode ? apNode->ParentLink.DoorTeleportLocation : StartLocation.Location;
  if (apNode->NodeData.bWorldSpace) {
    TESWorldSpace *space = apNode->NodeData.pWorldSpace;
    if (fMaxDist != 0.0f)
      space->FindTeleportDoorsForLocation(startPt, distLeft, doorList);
    else
      space->BuildTeleportDoorList(doorList);
  } else {
    TESObjectCELL *cell = apNode->NodeData.pInteriorCell;
    if (fMaxDist != 0.0f)
      cell->FindTeleportDoorsForLocation(startPt, distLeft, doorList);
    else
      cell->BuildTeleportDoorList(doorList);
  }

  if (DoorLockDisposition == BSPathing::DOOR_LOCK_DISPOSITION_IGNORELOCKS || DoorLockDisposition == BSPathing::DOOR_LOCK_DISPOSITION_RADIO || pLockData) {
    for (TESObjectREFR *pdoor : doorList) {
      if (static_cast<unsigned char>(pdoor->iFormFlags >> 11) & 1)
        continue;
      DoorTeleportData *teleport = TESObjectREFR_GetTeleport(pdoor);
      TESWorldSpace *world = teleport->GetTeleportWorldSpace();
      TESObjectCELL *cell = world ? 0 : teleport->GetTeleportCell();
      switch (Restrictions) {
      case BSPathing::TELEPORT_DOOR_PATH_START_SPACE_ONLY:
        if (world && world != StartNode.pWorldSpace)
          continue;
        break;
      case BSPathing::TELEPORT_DOOR_PATH_INTERIORS_ONLY:
        if (!cell)
          continue;
        break;
      }

      float fdoorAdditionalCost;
      {
        CanOpenLock canOpenLock = {this};
        fdoorAdditionalCost = 0.0f;
        switch (DoorLockDisposition) {
        case BSPathing::DOOR_LOCK_DISPOSITION_NORMAL:
          if (!TeleportDoorSearch_lambda_61c32295_operator_call(&canOpenLock, pdoor->GetFormID()))
            continue;
          break;
        case BSPathing::DOOR_LOCK_DISPOSITION_LOCKS_ARE_MINIMAL_USE:
          if (!TeleportDoorSearch_lambda_61c32295_operator_call(&canOpenLock, pdoor->GetFormID()))
            fdoorAdditionalCost = fMinimalUsePathingCostSC_uValue_str;
          break;
        }
      }
      if (DoorLockDisposition != BSPathing::DOOR_LOCK_DISPOSITION_RADIO && TESObjectREFR_GetMinUseDoor(pdoor))
        fdoorAdditionalCost = fMinimalUsePathingCostSC_uValue_str;
      float cost = apNode->fCost + TESObjectREFR_GetDistanceFromPoint(pdoor, startPt) + fdoorAdditionalCost;
      unsigned __int64 key = world ? reinterpret_cast<unsigned __int64>(world) : reinterpret_cast<unsigned __int64>(cell);
      Node *pnode;
      switch (GetOrCreateAStarNode(key, cost, pnode)) {
      case Created:
        if (world) {
          pnode->NodeData.bWorldSpace = true;
          pnode->NodeData.pInteriorCell = 0;
          pnode->NodeData.pWorldSpace = world;
        } else {
          pnode->NodeData.bWorldSpace = false;
          pnode->NodeData.pWorldSpace = 0;
          pnode->NodeData.pInteriorCell = cell;
        }
        pnode->fHeuristic = 1.0f;
        // Both new and cheaper connections use this door.
      case ASTAR_MUST_SET_LINKDATA:
        pnode->ParentLink.pDoor = pdoor;
        {
          NiPoint3 &position = pnode->ParentLink.DoorTeleportLocation;
          position = teleport->GetTeleportPosition();
        }
        aRetNodes.Add(pnode);
        break;
      case ASTAR_OLD_COST_IS_BETTER:
        break;
      }
    }
  }
  return true;
}
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
