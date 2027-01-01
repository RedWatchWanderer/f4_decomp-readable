// Functions of shared/pathfinding/searches/NavMeshSearchFitSphere in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "NiPoint3.h"
#include <new>
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/AStarSearchBase.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshEdgeHandle.h"

// @f4 0x140785810  shared/pathfinding/searches/NavMeshSearchFitSphere.cpp:32
namespace ns_NavMeshSearchFitSphere_ctor {
struct BSTArrayHeapAllocator_ctor_ : BSTArrayHeapAllocator { BSTArrayHeapAllocator_ctor_() throw(); };
struct BSTArrayBase_ctor_ : BSTArrayBase { BSTArrayBase_ctor_() throw(); };

class BSPathingAvoidNodeArray;

struct NiPoint3
{
    NiPoint3() {}
    NiPoint3(const NiPoint3& rhs) : x(rhs.x), y(rhs.y), z(rhs.z) {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    float x, y, z;
};

extern NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTArrayHeapAllocator>
struct NavmeshPtrArray : BSTArrayHeapAllocator_ctor_, BSTArrayBase_ctor_
{
};

template <class L, class E, int N>
class AStarSearch
{
public:
    AStarSearch() throw();
    virtual ~AStarSearch();

    char pad08[0x168 - 8];
};

class NavMeshSearchFitSphere : public AStarSearch<BSFastNavmeshTriLocation, void*, 3>
{
public:
    NavMeshSearchFitSphere();
    virtual ~NavMeshSearchFitSphere();

    NiPoint3 SearchCenter;                      // 0x168
    float fSearchRadius;                        // 0x174
    float fSphereRadius;                        // 0x178
    NavmeshPtrArray keepMeshesAround;           // 0x180
    BSPathingAvoidNodeArray* pAvoidNodeArray;   // 0x198
    bool bAllowWaterTriangles;                  // 0x1a0
    unsigned char ucActorTraversalFlags;        // 0x1a1
};

// src: PC_PDB_2019 0x140785810
NavMeshSearchFitSphere::NavMeshSearchFitSphere()
    : SearchCenter(NiPoint3_ZERO), fSearchRadius(0.0f), fSphereRadius(0.0f), pAvoidNodeArray(0), bAllowWaterTriangles(true), ucActorTraversalFlags(3)
{
}
}   // namespace ns_NavMeshSearchFitSphere_ctor

// @f4 0x1407858b0  shared/pathfinding/searches/NavMeshSearchFitSphere.cpp:37
namespace ns_NavMeshSearchFitSphere_dtor {
struct Member180
{
	char data[0x8];
};

struct NavMeshSearchFitSphere
{
	void** pVtable;
	char pad08[0x178];
	Member180 keepMeshesAround;
};
extern void* NavMeshSearchFitSphere_vftable[];
void BSTArray_dtor_BSTSmartPointer_BSNavmesh(void* apThis);
void AStarSearch_BSFastNavmeshTriLocation_void_3_dtor(NavMeshSearchFitSphere* apThis);

void NavMeshSearchFitSphere_dtor(NavMeshSearchFitSphere* apThis)
{
	apThis->pVtable = NavMeshSearchFitSphere_vftable;
	BSTArray_dtor_BSTSmartPointer_BSNavmesh(&apThis->keepMeshesAround);
	AStarSearch_BSFastNavmeshTriLocation_void_3_dtor(apThis);
}
}   // namespace ns_NavMeshSearchFitSphere_dtor

// @f4 0x1407861e0  shared/pathfinding/searches/NavMeshSearchFitSphere.cpp:47
namespace ns_MakeUniqueID {
// Reasoned: a 32-bit key: virtual 0x08 in the high half, the given 16 bits in the low half.
class BSNavmesh
{
public:
    virtual void     Unk00();
    virtual uint32_t GetHigh(); // 0x08

    uint32_t MakeUniqueID(uint16_t low);
};

uint32_t BSNavmesh::MakeUniqueID(uint16_t ausTriangle)
{
    return (GetHigh() << 16) | ausTriangle;
}
}   // namespace ns_MakeUniqueID

// @f4 0x140786200  bscore/BSTObjectArena.h:169
namespace ns_BSTObjectArena_Allocate_NavMeshSearchFitSphere {
// The key an entry is found by.
struct EntryKey {
    EntryKey(const EntryKey& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}

    uint64_t pNavMesh;
    uint16_t usTriangle;
};

// What a new entry is made from.
struct BSFastNavmeshTriLocation {
    EntryKey key;
    NiPoint3 Location;
};

// One entry of the pool.
struct AStarNode_BSFastNavmeshTriLocation_void_ptr {
    AStarNode_BSFastNavmeshTriLocation_void_ptr(const BSFastNavmeshTriLocation& data) : next(0), key(data.key), NodeData_Location(data.Location)
    {
        links[0] = 0;
        links[1] = 0;
        links[2] = 0;
        links[3] = 0;
    }

    AStarNode_BSFastNavmeshTriLocation_void_ptr* next;
    EntryKey key;
    NiPoint3 NodeData_Location;
    uint32_t unknown24;
    uint64_t ParentLink;
    void* links[4];
};

struct EntryPool {
    AStarNode_BSFastNavmeshTriLocation_void_ptr* BSTObjectArena_Allocate_NavMeshSearchFitSphere(const BSFastNavmeshTriLocation& data);
};

AStarNode_BSFastNavmeshTriLocation_void_ptr* BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation(EntryPool* pool);

// Takes an entry from the pool and fills it from data.
AStarNode_BSFastNavmeshTriLocation_void_ptr* EntryPool::BSTObjectArena_Allocate_NavMeshSearchFitSphere(const BSFastNavmeshTriLocation& arU0)
{
    AStarNode_BSFastNavmeshTriLocation_void_ptr* entry = BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation(this);
    return entry ? new (entry) AStarNode_BSFastNavmeshTriLocation_void_ptr(arU0) : 0;
}
}   // namespace ns_BSTObjectArena_Allocate_NavMeshSearchFitSphere

// @f4 0x140786270  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_void_BSTArrayHeapAllocator {
struct Void;  // void
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<void*, BSTArrayHeapAllocator>
struct VoidPtrArray : BSTArrayHeapAllocator, BSTArrayBase {

};

// Grows the block so that count more items fit.  src: modding community (Buffout 4 PDB)
void AllocateSufficient(VoidPtrArray& arArray, uint32_t auiNumToAdd)
{
    uint32_t needed = arArray.size + auiNumToAdd;
    if (needed > arArray.capacity) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&arArray);
        BSTArrayBase_SetAllocSize(arArray, allocator, arArray.capacity, needed, sizeof(Void*));
    }
}
}   // namespace ns_AllocateSufficient_void_BSTArrayHeapAllocator

// @f4 0x1407862b0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSFastNavmeshTriLocation_BSTArrayHeapAllocator {
uint64_t BSTArrayBase_SetAllocSize(uint64_t, uint64_t, uint32_t, uint32_t, uint32_t);

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];

void AllocateSufficient_BSFastNavmeshTriLocation_BSTArrayHeapAllocator(uint64_t arArray, uint64_t auiNumToAdd)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arArray + 0x10);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arArray + 0x8);
    if ((value1 + static_cast<uint32_t>(auiNumToAdd)) <= value2) {
        return;
    }
    localState1.value2 = arArray;
    localState1.value1 = reinterpret_cast<uintptr_t>(BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
    BSTArrayBase_SetAllocSize((arArray + 16), reinterpret_cast<uintptr_t>(&localState1), value2, (value1 + static_cast<uint32_t>(auiNumToAdd)), 0x20);
    return;
}
}   // namespace ns_AllocateSufficient_BSFastNavmeshTriLocation_BSTArrayHeapAllocator

// @f4 0x140786330  bscore/bstarrayalg.inl:404
namespace ns_ArrayReverse_BSFastNavmeshTriLocation_BSTArrayHeapAllocator {
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* tmp, uint32_t size);

struct BSTArray_BSFastNavmeshTriLocation {
    void* pBuffer;
};

extern "C" void ArrayReverse_BSFastNavmeshTriLocation_BSTArrayHeapAllocator(BSTArray_BSFastNavmeshTriLocation* arArray, uint32_t auiStart, uint32_t auiEnd)
{
    if (auiStart >= auiEnd) {
        return;
    }
    uint8_t tmp[0x20];
    uint32_t i = auiStart;
    uint32_t j = auiEnd;
    do {
        uint8_t* base = static_cast<uint8_t*>(arArray->pBuffer);
        BSTArrayInternal_SwapElements(base + (static_cast<uint64_t>(i) << 5), base + (static_cast<uint64_t>(j) << 5), tmp, 0x20);
        ++i;
        --j;
    } while (i < j);
}
}   // namespace ns_ArrayReverse_BSFastNavmeshTriLocation_BSTArrayHeapAllocator

// @f4 0x140786390  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_BSFastNavmeshTriLocation_3 {
struct TraversalNode
{
    uint8_t Entries[0x540];
    TraversalNode* next;
};

struct BSTBTreePolicy
{
    uint32_t uiActiveEntry;
    TraversalNode* pRoot;
    TraversalNode* pAvailNodes;
};

struct TraversalVisitor;

void BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(BSTBTreePolicy* state, TraversalNode** root, TraversalVisitor* visitor, bool releaseNodes);
void BSTObjectArenaHeapAlloc_Deallocate(BSTBTreePolicy* state, TraversalNode* node);

void BSTBTreePolicy_ClearEachImpl_BSFastNavmeshTriLocation_3(BSTBTreePolicy* state, TraversalVisitor* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(state, &state->pRoot, arFunctor, abFreeMemory);
    if (abFreeMemory)
    {
        TraversalNode* pavail = state->pAvailNodes;
        while (pavail)
        {
            TraversalNode* pcurr = pavail;
            pavail = pcurr->next;
            BSTObjectArenaHeapAlloc_Deallocate(state, pcurr);
        }
    }
    state->uiActiveEntry = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSFastNavmeshTriLocation_3

// @f4 0x1407863f0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3 {
struct TreeEntry
{
	uint64_t key;
	uint64_t value;
};

struct BSTBTreePolicy_Node
{
	TreeEntry Entries[84];
	BSTBTreePolicy_Node* pNodes[85];   // children[0] doubles as the free-list link
	uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
	uint32_t uiActiveEntry;
	uint32_t uiAllocatedSize;
	uint64_t pRoot;
	BSTBTreePolicy_Node* pAvailNodes;
};

void BSTObjectArenaHeapAlloc_Deallocate(BSTBTreePolicy* pool, BSTBTreePolicy_Node* node);

void BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(BSTBTreePolicy* pool, BSTBTreePolicy_Node** appNode, void* arFunctor, bool abFreeMemory)
{
	BSTBTreePolicy_Node* pnode = *appNode;
	if (pnode)
	{
		uint32_t uientry = pnode->uiUsedEntries;
		if (uientry)
		{
			BSTBTreePolicy_Node** ppcurr = pnode->pNodes;
			do
			{
				BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(pool, ppcurr, arFunctor, abFreeMemory);
				++ppcurr;
			} while (--uientry);
			BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(pool, ppcurr, arFunctor, abFreeMemory);
		}
		if (abFreeMemory)
		{
			BSTObjectArenaHeapAlloc_Deallocate(pool, pnode);
			pool->uiAllocatedSize -= 84;
		}
		else
		{
			pnode->pNodes[0] = pool->pAvailNodes;
			pnode->uiUsedEntries = 0;
			pool->pAvailNodes = pnode;
		}
	}
	*appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3

// @f4 0x140786550  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSFastNavmeshTriLocation {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other)
        : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}
};
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, P aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140786550
void BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>::ConstructItems<const BSFastNavmeshTriLocation&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFastNavmeshTriLocation& aP0)
{
    BSFastNavmeshTriLocation* ploc = static_cast<BSFastNavmeshTriLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) BSFastNavmeshTriLocation(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSFastNavmeshTriLocation

// @f4 0x140786690  bspathfinding/astarsearch.h:610
namespace ns_AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_CopyConstructNodeHelper {
struct AStarNode_BSFastNavmeshTriLocation_void_ptr {
    float fCost;
    char pad[0x2c];
    uint64_t iKey;
    char pad2[8];
    AStarNode_BSFastNavmeshTriLocation_void_ptr** ppPrevNode;
    AStarNode_BSFastNavmeshTriLocation_void_ptr* pNextNode;
};

struct TimedMap {
    char pad[0x50];
    char table[1];
};

struct Pool;

bool BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_3(void* table, uint64_t* key, AStarNode_BSFastNavmeshTriLocation_void_ptr** out);
AStarNode_BSFastNavmeshTriLocation_void_ptr* CopyConstructNodeHelper_BSFastNavmeshTriLocation_void_Create(Pool* pool);
void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2(void* table, uint64_t* key, AStarNode_BSFastNavmeshTriLocation_void_ptr** out);

// Records a timestamp for a key; returns 0 if new, 1 if updated, 2 if not newer.
int AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_CopyConstructNodeHelper(TimedMap* self, uint64_t aiKey, float afCost, Pool* arHelper, AStarNode_BSFastNavmeshTriLocation_void_ptr** arpRetNode)
{
    void* table = self->table;
    int result;
    if (BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_3(table, &aiKey, arpRetNode)) {
        AStarNode_BSFastNavmeshTriLocation_void_ptr* node = *arpRetNode;
        if (afCost >= node->fCost) {
            result = 2;
        } else {
            if (node->ppPrevNode) {
                *node->ppPrevNode = node->pNextNode;
            }
            if (node->pNextNode) {
                node->pNextNode->ppPrevNode = node->ppPrevNode;
            }
            node->ppPrevNode = 0;
            node->pNextNode = 0;
            (*arpRetNode)->fCost = afCost;
            result = 1;
        }
    } else {
        *arpRetNode = CopyConstructNodeHelper_BSFastNavmeshTriLocation_void_Create(arHelper);
        (*arpRetNode)->iKey = aiKey;
        (*arpRetNode)->fCost = afCost;
        BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2(table, &aiKey, arpRetNode);
        result = 0;
    }
    return result;
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_CopyConstructNodeHelper

// @f4 0x140786760  bspathfinding/astarsearch.h:610
#pragma push_macro("LocalAStarNode")
#pragma push_macro("LocalAStarSearch")
#pragma push_macro("LocalBSFastNavmeshTriLocation")
#pragma push_macro("LocalBSTBTreePolicy")
#pragma push_macro("LocalBSTObjectArenaHeapAlloc")
#pragma push_macro("LocalBSTObjectArena")
namespace ns_AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_DefaultConstructNodeHelper {
// addr: 0x140786760
// src: Fallout AStarSearch::GetOrCreateAStarNode (PC_PDB_2019 0x140786760)
// AStarSearch<BSFastNavmeshTriLocation,void*,3>::GetOrCreateAStarNode<DefaultConstructNodeHelper<BSFastNavmeshTriLocation,void*> >
// Shared/Pathfinding/Searches/NavMeshSearchFitSphere.cpp
// Looks up the node for a key; lowers the cost of an existing node and unlinks it
// from its open list, or creates a fresh node and inserts it into the map.

#define LocalBSFastNavmeshTriLocation BSFastNavmeshTriLocation
struct LocalBSFastNavmeshTriLocation
{
    char pad00[0x28];
};

#define LocalAStarNode AStarNode
template <class T, class Edge>
class LocalAStarNode
{
public:
    float fCost;                             // +0x00
    float fHeuristic;                        // +0x04
    T NodeData;                              // +0x08
    unsigned __int64 iKey;                   // +0x30
    LocalAStarNode* pParentAStarNode;   // +0x38
    LocalAStarNode** ppPrevNode;        // +0x40
    LocalAStarNode* pNextNode;          // +0x48

    LocalAStarNode()
        : fCost(0.0f), fHeuristic(0.0f), iKey(0),
          pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) // unlinked
    { }

    static void* operator new(unsigned __int64, void* apWhere) // placement
    { return apWhere; }
    static void operator delete(void*, void*) // placement
    { }
};

typedef LocalAStarNode<LocalBSFastNavmeshTriLocation, void*> NavNode;

#define LocalBSTObjectArenaHeapAlloc BSTObjectArenaHeapAlloc
struct LocalBSTObjectArenaHeapAlloc
{
};

enum CREATE_ASTARNODE_RESULT
{
    ASTAR_CREATED_NEW_NODE = 0,
    ASTAR_MUST_SET_LINKDATA = 1,
    ASTAR_OLD_COST_IS_BETTER = 2
};

#define LocalAStarSearch AStarSearch
template <class T, class Data, int N>
class LocalAStarSearch;

struct DefaultConstructNodeHelper_BSFastNavmeshTriLocation_void_ptr;

#define LocalBSTObjectArena BSTObjectArena
template <class T, class Alloc, int Size>
class LocalBSTObjectArena
{
    friend CREATE_ASTARNODE_RESULT AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_DefaultConstructNodeHelper(LocalAStarSearch<LocalBSFastNavmeshTriLocation, void*, 3>* apThis, unsigned __int64 aiKey, float afCost,
        const DefaultConstructNodeHelper_BSFastNavmeshTriLocation_void_ptr& arHelper, NavNode*& arpRetNode);

private:
    void* Reserve();
};

struct DefaultConstructNodeHelper_BSFastNavmeshTriLocation_void_ptr
{
    LocalBSTObjectArena<NavNode, LocalBSTObjectArenaHeapAlloc, 512>& rHeap;  // +0x00

};

#define LocalBSTBTreePolicy BSTBTreePolicy
template <class K, class V, class Entry, class Alloc, int Order, int Flags>
class LocalBSTBTreePolicy
{
public:
    bool GetAtImpl(const K& arKey, V& arValue) const;
    bool SetAtImpl(const K& arKey, const V& arValue);
};

#define LocalAStarSearch AStarSearch
template <class T, class Data, int N>
class LocalAStarSearch
{
public:
    struct MapEntry;
    char pad00[0x50];
    LocalBSTBTreePolicy<unsigned __int64, NavNode*, MapEntry, LocalBSTObjectArenaHeapAlloc, 2048, 0> NodeMap;  // +0x50
};

typedef LocalAStarSearch<LocalBSFastNavmeshTriLocation, void*, 3> NavSearch;


CREATE_ASTARNODE_RESULT AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_DefaultConstructNodeHelper(NavSearch* apThis, unsigned __int64 aiKey, float afCost,
    const DefaultConstructNodeHelper_BSFastNavmeshTriLocation_void_ptr& arHelper, NavNode*& arpRetNode)
{
    CREATE_ASTARNODE_RESULT eResult;
    if (apThis->NodeMap.GetAtImpl(aiKey, arpRetNode))
    {
        if (afCost >= arpRetNode->fCost)
        {
            eResult = ASTAR_OLD_COST_IS_BETTER;
        }
        else
        {
            NavNode* pNode = arpRetNode;
            if (pNode->ppPrevNode)
                *pNode->ppPrevNode = pNode->pNextNode;
            if (pNode->pNextNode)
                pNode->pNextNode->ppPrevNode = pNode->ppPrevNode;
            pNode->ppPrevNode = nullptr;
            pNode->pNextNode = nullptr;
            arpRetNode->fCost = afCost;
            eResult = ASTAR_MUST_SET_LINKDATA;
        }
    }
    else
    {
        arpRetNode = new (arHelper.rHeap.Reserve()) NavNode();
        arpRetNode->iKey = aiKey;
        arpRetNode->fCost = afCost;
        apThis->NodeMap.SetAtImpl(aiKey, arpRetNode);
        eResult = ASTAR_CREATED_NEW_NODE;
    }
    return eResult;
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_DefaultConstructNodeHelper
#pragma pop_macro("LocalAStarNode")
#pragma pop_macro("LocalAStarSearch")
#pragma pop_macro("LocalBSFastNavmeshTriLocation")
#pragma pop_macro("LocalBSTBTreePolicy")
#pragma pop_macro("LocalBSTObjectArenaHeapAlloc")
#pragma pop_macro("LocalBSTObjectArena")

// @f4 0x140786a30  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct AStarSearch_BSFastNavmeshTriLocation_void_ptr_3_MapEntry {
  Key First;
  Value Second;
  AStarSearch_BSFastNavmeshTriLocation_void_ptr_3_MapEntry() {}
  AStarSearch_BSFastNavmeshTriLocation_void_ptr_3_MapEntry(const AStarSearch_BSFastNavmeshTriLocation_void_ptr_3_MapEntry &rhs) : First(rhs.First), Second(rhs.Second) {}
};
struct BSTBTreePolicy_EntryAccum;
struct BSTBTreePolicy_Node {
  void putEntry(unsigned index, const BSTBTreePolicy_EntryAccum &p);
  AStarSearch_BSFastNavmeshTriLocation_void_ptr_3_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
struct Tree;
struct BSTBTreePolicy_EntryAccum {
  AStarSearch_BSFastNavmeshTriLocation_void_ptr_3_MapEntry Entry;
  BSTBTreePolicy_Node *pNode;
  BSTBTreePolicy_EntryAccum() : pNode(0) {}
};
struct BSTBTreePolicy_PreviousValueInvokedDetect {
  AStarSearch_BSFastNavmeshTriLocation_void_ptr_3_MapEntry *rHandler;
  unsigned uiUniqueKey;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_3(BSTBTreePolicy_EntryAccum *, BSTBTreePolicy_Node *, unsigned);
extern void BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_3(BSTBTreePolicy_Node *, unsigned, BSTBTreePolicy_Node *, unsigned, unsigned);
extern BSTBTreePolicy_Node *BSTBTreePolicy_NewNode_BSFastNavmeshTriLocation_3(Tree *);
inline void BSTBTreePolicy_Node::putEntry(unsigned index, const BSTBTreePolicy_EntryAccum &p) {
  new (Entries + index) AStarSearch_BSFastNavmeshTriLocation_void_ptr_3_MapEntry(p.Entry);
  pNodes[index + 1] = p.pNode;
}
extern void BSTBTreePolicy_ShiftRight_BSFastNavmeshTriLocation_3(BSTBTreePolicy_Node *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere(Tree *tree, BSTBTreePolicy_Node *apNode, unsigned &aruiHeightModified,
                   BSTBTreePolicy_EntryAccum &arAccum, const Key &arKey, const Value &arValue,
                   BSTBTreePolicy_PreviousValueInvokedDetect &arPreviousValue, bool abRequireUnique) {
  unsigned index = 0;
  unsigned uiused = apNode->uiUsedEntries;
  unsigned uileft = 0, last = uiused;
  if (uiused) {
    do {
      unsigned mid = (uileft + last) / 2;
      if (arKey <= apNode->Entries[mid].First)
        last = mid;
      else
        uileft = mid + 1;
    } while (uileft < last);
    if (last < uiused && apNode->Entries[last].First == arKey) {
      arPreviousValue.uiUniqueKey = 0;
      if (!abRequireUnique) {
        apNode->Entries[last].Second = arValue;
        return true;
      }
      return false;
    }
  }
  BSTBTreePolicy_EntryAccum accum;
  if (apNode->pNodes[last]) {
    bool success = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere(tree, apNode->pNodes[last], aruiHeightModified, accum, arKey,
                                 arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return success;
  } else {
    accum.Entry.First = arKey;
    accum.Entry.Second = arValue;
    aruiHeightModified = 1;
  }
  if (uiused < 84) {
    BSTBTreePolicy_ShiftRight_BSFastNavmeshTriLocation_3(apNode, last, uiused);
    apNode->putEntry(last, accum);
    apNode->uiUsedEntries = uiused + 1;
    aruiHeightModified = 0;
  } else {
    BSTBTreePolicy_Node *pnewNode = BSTBTreePolicy_NewNode_BSFastNavmeshTriLocation_3(tree);
    if (last < 42) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_3(&arAccum, apNode, 41);
      BSTBTreePolicy_ShiftRight_BSFastNavmeshTriLocation_3(apNode, last, 41);
      apNode->putEntry(last, accum);
      memcpy_s(pnewNode->Entries, 42 * sizeof(AStarSearch_BSFastNavmeshTriLocation_void_ptr_3_MapEntry), apNode->Entries + 42,
               42 * sizeof(AStarSearch_BSFastNavmeshTriLocation_void_ptr_3_MapEntry));
      memcpy_s(pnewNode->pNodes + 1, 42 * sizeof(BSTBTreePolicy_Node *),
               apNode->pNodes + 43, 42 * sizeof(BSTBTreePolicy_Node *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_3(&arAccum, apNode, 42);
        BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_3(pnewNode, 0, apNode, 43, distance - 1);
        pnewNode->putEntry(distance - 1, accum);
        index = distance;
      } else
        arAccum = accum;
      if (index < 42)
        BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_3(pnewNode, index, apNode, 42 + index, 42 - index);
    }
    apNode->uiUsedEntries = 42;
    pnewNode->uiUsedEntries = 42;
    pnewNode->pNodes[0] = arAccum.pNode;
    arAccum.pNode = pnewNode;
  }
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere

// @f4 0x140786d60  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2 {
struct BSTBTreePolicy_Node {
    void* word0;
    void* word8;
    char pad10[0x530];
    BSTBTreePolicy_Node* next;
    void* word548;
    char pad550[0x298];
    int uiUsedEntries;
};

struct BSTBTreePolicy {
    int uiActiveEntry;
    int uiAllocatedSize;
    void* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;
};

struct BSTBTreePolicy_EntryAccum {
    void* Entry_First;
    void* Entry_Second;
    void* pNode;
};

struct BSTBTreePolicy_PreviousValueInvokedDetect {
    void* rHandler;
    int uiUniqueKey;
};

bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere(BSTBTreePolicy* pool, BSTBTreePolicy_Node* base, int* count, BSTBTreePolicy_EntryAccum* result, void* first, void* second, BSTBTreePolicy_PreviousValueInvokedDetect* item, bool flag);
BSTBTreePolicy_Node* BSTObjectArenaHeapAlloc_Allocate(BSTBTreePolicy* pool, int size);

// Runs a lookup; when it reports new content, takes a block from the free list or allocates one, fills it and stores it in the slot.
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2(BSTBTreePolicy* pool, BSTBTreePolicy_Node** arpNode, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    BSTBTreePolicy_Node* pnode = *arpNode;
    BSTBTreePolicy_EntryAccum accum;
    accum.pNode = 0;
    int uiheightModified = 0;
    BSTBTreePolicy_PreviousValueInvokedDetect pvhid;
    pvhid.rHandler = arPreviousValue;
    pvhid.uiUniqueKey = 1;
    bool bresult = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere(pool, pnode, &uiheightModified, &accum, arKey, arValue, &pvhid, abRequireUnique);
    if (uiheightModified != 0) {
        BSTBTreePolicy_Node* block = pool->pAvailNodes;
        if (block) {
            pool->pAvailNodes = block->next;
        } else {
            block = BSTObjectArenaHeapAlloc_Allocate(pool, 0x800);
            pool->uiAllocatedSize += 0x54;
        }
        block->uiUsedEntries = 1;
        block->next = pnode;
        block->word0 = accum.Entry_First;
        block->word8 = accum.Entry_Second;
        block->word548 = accum.pNode;
        *arpNode = block;
    }
    pool->uiActiveEntry += pvhid.uiUniqueKey;
    return bresult;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2

// @f4 0x140786e50  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_3 {
// BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_3: makes sure the pool has a current page (a free page when there is one, else a new 0x800-byte page from
// the pool's allocator, which adds 84 slots to its capacity), then inserts through BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2. The pool and its pages
// are private stand-ins in own words (the page layout as BSTBTreePolicy_MoveToNode_ParentSpaceNode copies it).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Page
{
    Slot slots[84];
    Page* next;
    uint64_t values[84];
    uint32_t count;
    uint8_t unknown7ec[0x14];
};

struct BSTBTreePolicy
{
    void BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_3(void* first, void* second, void* third, bool flag);

    uint8_t unknown000[0x4];
    uint32_t uiAllocatedSize;
    Page* pRoot;
    Page* pAvailNodes;
};

Page* BSTObjectArenaHeapAlloc_Allocate(BSTBTreePolicy* pool, uint32_t size);   // allocates a page
void BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2(BSTBTreePolicy* pool, Page** current, void* first, void* second, void* third, bool flag);

void BSTBTreePolicy::BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_3(void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    if (!pRoot)
    {
        Page* page = pAvailNodes;
        if (page)
        {
            pAvailNodes = page->next;
        }
        else
        {
            page = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(Page));
            uiAllocatedSize += 84;
        }
        page->count = 0;
        pRoot = page;
        page->next = 0;
    }
    BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2(this, &pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_3

// @f4 0x140786f50  bscore/bstarrayalg.inl:415
namespace ns_Reverse_BSFastNavmeshTriLocation_BSTArrayHeapAllocator {
extern "C" void BSTArrayInternal_SwapElements(void* dst, void* src, void* tmp, uint32_t size);

struct BSTArray_BSFastNavmeshTriLocation {
    void* pBuffer;
    uint32_t iAllocSize;
    uint32_t unk0c;
    uint32_t iSize;
};

extern "C" void Reverse_BSFastNavmeshTriLocation_BSTArrayHeapAllocator(BSTArray_BSFastNavmeshTriLocation* arArray)
{
    uint32_t count = arArray->iSize;
    if (count <= 1) {
        return;
    }
    uint32_t i = 0;
    uint32_t n = count - 1;
    if (n == 0) {
        return;
    }
    uint8_t tmp[0x20];
    do {
        uint8_t* base = static_cast<uint8_t*>(arArray->pBuffer);
        BSTArrayInternal_SwapElements(base + (static_cast<uint64_t>(i) << 5), base + (static_cast<uint64_t>(n) << 5), tmp, 0x20);
        ++i;
        --n;
    } while (i < n);
}
}   // namespace ns_Reverse_BSFastNavmeshTriLocation_BSTArrayHeapAllocator

// @f4 0x140786fb0  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_BSFastNavmeshTriLocation_3 {
struct AStarSearch_BSFastNavmeshTriLocation_void_ptr_3_MapEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BSTBTreePolicy_Node
{
    AStarSearch_BSFastNavmeshTriLocation_void_ptr_3_MapEntry Entries[84];
    BSTBTreePolicy_Node* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x140786fb0
bool BSTBTreePolicy_Node::Search(const unsigned __int64& arKey, unsigned __int64** arFunctor)
{
    const unsigned __int64* key = &arKey;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    BSTBTreePolicy_Node* pnode = this;
    unsigned int count;
    unsigned int uileft;
    unsigned int uiright;
    unsigned int uiindex;
    unsigned __int64 searchKey;

    do
    {
        count = pnode->uiUsedEntries;
        uileft = 0;
        uiright = count;
        if (count != 0)
        {
            searchKey = *key;
            do
            {
                uiindex = (uileft + uiright) >> 1;
                if (searchKey <= pnode->Entries[uiindex].First)
                    uiright = uiindex;
                else
                    uileft = uiindex + 1;
            } while (uileft < uiright);

            if (uiright < count && pnode->Entries[uiright].First == searchKey)
            {
                **arFunctor = pnode->Entries[uiright].Second;
                return true;
            }
        }
        pnode = pnode->pNodes[uiright];
    } while (pnode != nullptr);

    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_BSFastNavmeshTriLocation_3

// @f4 0x140787050  bspathfinding/astarsearch.h:404
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_Search_BSTArrayHeapAllocator {
bool BSPathManagerUtils_QIsTaskletThread();
int64_t BSPrecisionTimer_GetTimer();

struct AStarSearch_BSFastNavmeshTriLocation_void_ptr_3
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t NodeHeap_Arena_pHead;
    uint64_t NodeHeap_Arena_ppTail;
    uint64_t NodeHeap_Arena_pCurr;
    uint64_t NodeHeap_Arena_pAvail;
    uint64_t NodeHeap_Arena_pCurrAddPos;
    uint64_t NodeHeap_Arena_pCurrHeadPos;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t AStarNodeMap_pRoot;
    uint64_t AStarNodeMap_pAvailNodes;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    void* pBestNodeSoFar;
    int64_t pLastSearchedNode;
    int64_t pStartAStarNode;
    int64_t SearchTimer_iStartTime;
    int64_t SearchTimer_iTargetTime;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    bool bIsRunningInTasklet;
};

void AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStart(AStarSearch_BSFastNavmeshTriLocation_void_ptr_3* self);
bool AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStep(AStarSearch_BSFastNavmeshTriLocation_void_ptr_3* self);
void AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_3(AStarSearch_BSFastNavmeshTriLocation_void_ptr_3* self, void* item, void* arg1, void* arg2);

bool AStarSearch_BSFastNavmeshTriLocation_void_3_Search_BSTArrayHeapAllocator(AStarSearch_BSFastNavmeshTriLocation_void_ptr_3* self, void* aReturnArray, void* aReturnLinkArray, bool abReturnBestPathIfFailed)
{
    self->bIsRunningInTasklet = BSPathManagerUtils_QIsTaskletThread();
    AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStart(self);
    bool bretValue;
    void* item;
    do {
        if (!self->pLastSearchedNode || (self->SearchTimer_iTargetTime && BSPrecisionTimer_GetTimer() - self->SearchTimer_iStartTime > self->SearchTimer_iTargetTime))
            goto timeout;
    } while (!AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStep(self));
    item = self->pBestNodeSoFar;
    if (item) {
        bretValue = true;
        goto process;
    }
timeout:
    if (abReturnBestPathIfFailed) {
        item = self->pBestNodeSoFar;
        bretValue = false;
    } else {
        return false;
    }
process:
    if (item && !self->pLastSearchedNode)
        AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_3(self, item, aReturnArray, aReturnLinkArray);
    return bretValue;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_Search_BSTArrayHeapAllocator

// @f4 0x140787130  bscore/bstbtree.h:251
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_3(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere(Arg* a, Arg* arKey, Arg* arValue, Arg* arPreviousValue)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSFastNavmeshTriLocation_3(a, arKey, arValue, arPreviousValue, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere

// @f4 0x1407871d0  bspathfinding/astarqueue.h:77
extern "C" {
    void memset_2(void* dest, void* src, size_t count);
}

void* AStarQueue_BSFastNavmeshTriLocation_void_ctor(void* self) {
    struct Target {
        float first_float;
        uint64_t unk_field_1;
        uint64_t unk_field_2;
        uint64_t unk_field_3;
        uint64_t unk_field_4;
        uint64_t unk_field_5;
        uint64_t unk_field_6;
        uint64_t unk_field_7;
        uint64_t unk_field_8;
        uint64_t unk_field_9;
        uint64_t unk_field_10;
        uint64_t unk_field_11;
        uint64_t unk_field_12;
        uint64_t unk_field_13;
        uint64_t unk_field_14;
        uint64_t unk_field_15;
        uint64_t unk_field_16;
        uint64_t unk_field_17;
        uint64_t unk_field_18;
        uint64_t unk_field_19;
        uint64_t unk_field_20;
    };

    Target* target = (Target*)self;
    target->first_float = -1.0f;

    memset_2((uint8_t*)self + 8, nullptr, 0xa0);

    return self;
}

// @f4 0x140787200  bspathfinding/astarsearch.h:281
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_ctor {
struct BSTArrayBase_ctor_ : BSTArrayBase { BSTArrayBase_ctor_() throw(); };


// AStarNodeHeap<..., 512>
struct NodeHeapType
{
    NodeHeapType() : pHead(0), pSelf(this), p2(0), p3(0), p4(0), p5(0), n(0) {}
    void* pHead;
    void* pSelf;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    uint32_t n;
    char pad[12];
};

struct ArenaBlock
{
    char pad[0x540];
    void* head;
    char pad2[0x7e8 - 0x548];
    uint32_t count;
};

// BSTBTree<unsigned __int64, AStarNode*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0>
struct NodeMapType : public BSTObjectArenaHeapAlloc
{
    NodeMapType() : size(0), cap(0x54), pRoot(0), pFree(0)
    {
        ArenaBlock* block = (ArenaBlock*)Allocate(0x800);
        block->count = 0;
        block->head = 0;
        pRoot = block;
    }
    uint32_t size;
    uint32_t cap;
    void* pRoot;
    void* pFree;
};

struct SearchQueueType
{
    SearchQueueType() : best(-1.0f) { memset(data, 0, sizeof(data)); }
    float best;
    char pad[4];
    char data[0xa0];
};

class AStarSearchBase
{
public:
    AStarSearchBase() : state(0) {}
    uint32_t state;
};

struct SmallArrayType
{
    SmallArrayType() throw() : smallCap(0x80000000) {}
    uint32_t smallCap;
    char pad13c[0x1c];
    BSTArrayBase_ctor_ arr;
    uint32_t pad15c;
};

template <class L, class E, int N>
class AStarSearch : public AStarSearchBase
{
public:
    AStarSearch() throw();
    virtual ~AStarSearch();

    NodeHeapType NodeHeap;                  // 0x10
    NodeMapType AStarNodeMap;               // 0x50
    SearchQueueType SearchQueue;            // 0x68
    void* pBestNodeSoFar;                   // 0x110
    void* pLastSearchedNode;                // 0x118
    void* pStartAStarNode;                  // 0x120
    void* SearchTimer_iStartTime;                           // 0x128
    void* SearchTimer_iTargetTime;                           // 0x130
    SmallArrayType ConnectedNodes;          // 0x138
    bool bIsRunningInTasklet;               // 0x160
};

// src: PC_PDB_2019 0x140787200
template <>
AStarSearch<BSFastNavmeshTriLocation, void*, 3>::AStarSearch() throw()
    : pBestNodeSoFar(0), pLastSearchedNode(0), pStartAStarNode(0), SearchTimer_iStartTime(0), SearchTimer_iTargetTime(0)
{
    bIsRunningInTasklet = false;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_ctor

// @f4 0x1407872e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_AStarNode_BSFastNavmeshTriLocation {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_AStarNode_BSFastNavmeshTriLocation(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_AStarNode_BSFastNavmeshTriLocation

// @f4 0x140787310  bscore/BSTArray.inl:43
namespace ns_BSTArray_void_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_void_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_void_BSTArrayHeapAllocator_ctor

// @f4 0x140787330  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_ctor_NavMeshSearchFitSphere {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_ctor_NavMeshSearchFitSphere(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_ctor_NavMeshSearchFitSphere

// @f4 0x140787350  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_NavMeshSearchFitSphere {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_BSTSmartPointer_BSNavmesh(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_NavMeshSearchFitSphere

// @f4 0x140787370  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BSFastNavmeshTriLocation_3 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock
{
    void* entries[168];
    PoolBlock* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner
{
    void* header;
    BlockPool pool;
};

PoolOwner* BSTBTree_ctor_BSFastNavmeshTriLocation_3(PoolOwner* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace ns_BSTBTree_ctor_BSFastNavmeshTriLocation_3

// @f4 0x1407873d0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BSFastNavmeshTriLocation_3 {
struct BSTBTreePolicy_Node
{
    uint8_t unknown000[0x540];
    uint64_t unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    void* pRoot;
    void* pAvailNodes;
};

BSTBTreePolicy_Node* BSTObjectArenaHeapAlloc_Allocate(BSTBTreePolicy* object, uint32_t size);

BSTBTreePolicy* BSTBTreePolicy_ctor_BSFastNavmeshTriLocation_3(BSTBTreePolicy* object)
{
    object->uiActiveEntry = 0;
    object->pRoot = nullptr;
    object->pAvailNodes = nullptr;
    object->uiAllocatedSize = 0x54;
    BSTBTreePolicy_Node* pnode = BSTObjectArenaHeapAlloc_Allocate(object, 0x800);
    pnode->uiUsedEntries = 0;
    pnode->unknown540 = 0;
    object->pRoot = pnode;
    return object;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSFastNavmeshTriLocation_3

// @f4 0x140787420  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSFastNavmeshTriLocation_3 {
// Sets up a block pool holding 84 entries per block, takes its first block and resets it.

struct PoolBlock
{
    void* entries[168];
    PoolBlock* next;
    void* entryOwners[84];
    unsigned int count;
};

struct BlockPool;

PoolBlock* BSTObjectArenaHeapAlloc_Allocate(BlockPool* pool, unsigned int size);

struct BlockPool
{
    unsigned int used;
    unsigned int entriesPerBlock;
    PoolBlock* current;
    void* spare;

    void Init(unsigned int perBlock)
    {
        entriesPerBlock = perBlock;
        used = 0;
        current = 0;
        spare = 0;
        PoolBlock* block = BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
        block->count = 0;
        block->next = 0;
        current = block;
    }
};

struct PoolOwner
{
    void* header;
    BlockPool pool;
};

PoolOwner* BSTHashMapBase_ctor_BSFastNavmeshTriLocation_3(PoolOwner* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFastNavmeshTriLocation_3

// @f4 0x1407874a0  bscore/BSTSmallArray.inl:129
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_AStarNode_BSFastNavmeshTriLocation_void_3_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}

// @f4 0x1407875d0  bspathfinding/astarsearch.h:290
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_dtor {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTBTreePolicy_dtor_BSFastNavmeshTriLocation_3(void* self);
extern "C" void BSTObjectArena_dtor_AStarNode_BSFastNavmeshTriLocation(void* self);
extern "C" void* AStarSearch_BSFastNavmeshTriLocation_void_3_vftable;

struct Cls {
    void* vtable;
    uint8_t unk08[0x08];
    uint8_t unk10[0x128];
    uint32_t unk138;
    uint32_t unk13c;
    void* unk140;
    uint8_t unk148[0x10];
    uint32_t ConnectedNodes_iSize;
};

extern "C" void AStarSearch_BSFastNavmeshTriLocation_void_3_dtor(Cls* self)
{
    self->vtable = &AStarSearch_BSFastNavmeshTriLocation_void_3_vftable;
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 0x138;
    void* rax;
    if (*reinterpret_cast<uint32_t*>(rbx) & 0x80000000U) {
        rax = rbx + 8;
    } else {
        rax = *reinterpret_cast<void**>(rbx + 8);
    }
    if (rax != nullptr) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(rbx);
        *reinterpret_cast<uint32_t*>(rbx + 0x20) = 0;
    }
    BSTArrayBase_dtor(rbx + 0x20);
    BSTBTreePolicy_dtor_BSFastNavmeshTriLocation_3(reinterpret_cast<uint8_t*>(self) + 0x50);
    BSTObjectArena_dtor_AStarNode_BSFastNavmeshTriLocation(reinterpret_cast<uint8_t*>(self) + 0x10);
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_dtor

// @f4 0x140787640  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AStarNode_BSFastNavmeshTriLocation {
// BSTArray_dtor_AStarNode_BSFastNavmeshTriLocation: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct BSTArray {
    void BSTArray_dtor_AStarNode_BSFastNavmeshTriLocation();

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 20
};

void BSTArray::BSTArray_dtor_AStarNode_BSFastNavmeshTriLocation()
{
    if (ExtendedBuffer.Data()) {
        ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_AStarNode_BSFastNavmeshTriLocation

// @f4 0x140787680  bscore/BSTArray.inl:155
namespace ns_BSTArray_void_BSTArrayHeapAllocator_dtor {
struct Void;  // void
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<void*, BSTArrayHeapAllocator>
struct VoidPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_void_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void VoidPtrArray::BSTArray_void_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_void_BSTArrayHeapAllocator_dtor

// @f4 0x1407876c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_dtor {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSFastNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSFastNavmeshTriLocationArray::BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_dtor

// @f4 0x140787700  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTSmartPointer_BSNavmesh {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct BSNavmesh {
    virtual ~BSNavmesh();

    long uiRefCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_BSTSmartPointer_BSNavmesh(RefCountedItemArray* array)
{
    BSNavmesh** items = static_cast<BSNavmesh**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                BSNavmesh* item = *items;
                if (item && _InterlockedDecrement(&item->uiRefCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_BSTSmartPointer_BSNavmesh

// @f4 0x140787790  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_BSFastNavmeshTriLocation_3 {
struct Item
{
    uint64_t unk00;
    uint64_t unk08;
};

struct BSTBTreePolicy_Node
{
    Item Entries[84];
    BSTBTreePolicy_Node* pNodes[85];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;
};

void BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(BSTBTreePolicy* pool, BSTBTreePolicy_Node** link, uint32_t* out, bool flag);
void BSTObjectArenaHeapAlloc_Deallocate(BSTBTreePolicy* pool, BSTBTreePolicy_Node* block);

void BSTBTreePolicy_dtor_BSFastNavmeshTriLocation_3(BSTBTreePolicy* pool)
{
    BSTBTreePolicy_Node* block = pool->pRoot;
    if (block)
    {
        uint32_t count = block->uiUsedEntries;
        if (count)
        {
            uint32_t out;
            BSTBTreePolicy_Node** link = block->pNodes;
            uint32_t i = count;
            do
            {
                BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(pool, link, &out, true);
                ++link;
            } while (--i);
            BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(pool, link, &out, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(pool, block);
        pool->uiAllocatedSize -= 84;
    }
    pool->pRoot = 0;
    BSTBTreePolicy_Node** head = &pool->pAvailNodes;
    BSTBTreePolicy_Node* next = *head;
    while (next)
    {
        BSTBTreePolicy_Node* doomed = next;
        next = next->pNodes[0];
        BSTObjectArenaHeapAlloc_Deallocate(pool, doomed);
    }
    pool->uiActiveEntry = 0;
}
}   // namespace ns_BSTBTreePolicy_dtor_BSFastNavmeshTriLocation_3

// @f4 0x140787850  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_AStarNode_BSFastNavmeshTriLocation {
struct Slot {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7, f8, f9;
};

struct BSTObjectArena_Page {
    Slot cBuffer[512];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    Slot* pCurrAddPos;
    Slot* pCurrHeadPos;
    uint32_t Size;

    void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena_Page* blk);
    void BSTObjectArena_dtor_AStarNode_BSFastNavmeshTriLocation();
};

// src: reasoned name (BlockQueue destructor)
void BSTObjectArena::BSTObjectArena_dtor_AStarNode_BSFastNavmeshTriLocation() {
    while (Size != 0) {
        ++pCurrHeadPos;
        Slot* end = reinterpret_cast<Slot*>(&pHead->pNext);
        if (pCurrHeadPos >= end) {
            BSTObjectArena_Page* next = *reinterpret_cast<BSTObjectArena_Page**>(end);
            if (pHead == pCurr) {
                pCurrAddPos = 0;
                pCurrHeadPos = 0;
                ppTail = &pHead;
                pCurr = 0;
            } else {
                pCurrHeadPos = next->cBuffer;
            }
            BSTObjectArenaHeapAlloc_Deallocate(pHead);
            pHead = next;
        }
        --Size;
    }
    while (pHead) {
        BSTObjectArena_Page* next = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = 0;
            pCurrHeadPos = 0;
            ppTail = &pHead;
            pCurr = 0;
        } else {
            pCurrHeadPos = next->cBuffer;
        }
        BSTObjectArenaHeapAlloc_Deallocate(pHead);
        pHead = next;
    }
    pCurr = 0;
    pCurrAddPos = 0;
    pCurrHeadPos = 0;
    ppTail = &pHead;
    while (pAvail) {
        BSTObjectArena_Page* next = pAvail->pNext;
        BSTObjectArenaHeapAlloc_Deallocate(pAvail);
        pAvail = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_AStarNode_BSFastNavmeshTriLocation

// @f4 0x140787950
namespace ns_BSTSmallArray_AStarNode_BSFastNavmeshTriLocation_void_3_dtor {
// BSTSmallArray_AStarNode_BSFastNavmeshTriLocation_void_3_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct BSTSmallArray_AStarNode_BSFastNavmeshTriLocation_void__ptr_3 {
    void BSTSmallArray_AStarNode_BSFastNavmeshTriLocation_void_3_dtor();

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 20
};

void BSTSmallArray_AStarNode_BSFastNavmeshTriLocation_void__ptr_3::BSTSmallArray_AStarNode_BSFastNavmeshTriLocation_void_3_dtor()
{
    if (ExtendedBuffer.Data()) {
        ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_AStarNode_BSFastNavmeshTriLocation_void_3_dtor

// @f4 0x140787a40
namespace ns_AStarNode_BSFastNavmeshTriLocation_void_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AStarNode_BSFastNavmeshTriLocation_void_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_AStarNode_BSFastNavmeshTriLocation_void_scalar_deleting_dtor

// @f4 0x140787a90
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AStarSearch_BSFastNavmeshTriLocation_void_3_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AStarSearch_BSFastNavmeshTriLocation_void_3_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AStarSearch_BSFastNavmeshTriLocation_void_3_dtor(apArg1, apArg2);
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

// @f4 0x140787af0
namespace ns_NavMeshSearchFitSphere_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t NavMeshSearchFitSphere_vftable[];
void BSTArray_dtor_BSTSmartPointer_BSNavmesh(void* ptr);
void AStarSearch_BSFastNavmeshTriLocation_void_3_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NavMeshSearchFitSphere_scalar_deleting_dtor(void** self, uint32_t flags) {
    self[0] = NavMeshSearchFitSphere_vftable;
    BSTArray_dtor_BSTSmartPointer_BSNavmesh(reinterpret_cast<uint8_t*>(self) + 384);
    AStarSearch_BSFastNavmeshTriLocation_void_3_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NavMeshSearchFitSphere_scalar_deleting_dtor

// @f4 0x140787b70  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_AStarNode_BSFastNavmeshTriLocation_24 {
extern void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
extern uint32_t BSTArrayBase_AddUninitialized(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor {
    void* vftable;
    void* allocator;
};

struct SmallArray {
    uint32_t m_o0;
    uint32_t m_pad;
    uint64_t* m_o8;
    uint8_t m_pad2[0x10];
    uint8_t m_o20;
};

uint32_t BSTArray_Add_BSFastNavmeshTriLocation_24(SmallArray* pThis, uint64_t* aValue) {
    Functor functor;
    functor.vftable = &BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_24_vftable;
    functor.allocator = pThis;

    uint32_t iindex = BSTArrayBase_AddUninitialized(&pThis->m_o20, &functor, pThis->m_o0 & 0x7FFFFFFF, 8);
    if (iindex != 0xFFFFFFFF) {
        uint64_t* pData = (pThis->m_o0 & 0x80000000) ? (uint64_t*)&pThis->m_o8 : pThis->m_o8;
        uint64_t* pElem = pData + iindex;
        if (pElem) {
            *pElem = *aValue;
        }
    }
    return iindex;
}
}   // namespace ns_BSTArray_Add_AStarNode_BSFastNavmeshTriLocation_24

// @f4 0x140787bf0  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_void_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t iindex = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (iindex != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[iindex];
        if (slot) {
            *slot = item;
        }
    }
    return iindex;
}

// @f4 0x140787c50  bscore/BSTArray.inl:584
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Add {
struct BSFastNavmeshTriLocation
{
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle), Location_x(other.Location_x), Location_y(other.Location_y), Location_z(other.Location_z) {}

    uint64_t pNavMesh;     // 0
    uint16_t usTriangle;     // 8
    uint16_t padA; uint32_t padB;
    float Location_x;     // 0x10
    float Location_y;     // 0x14
    float Location_z;     // 0x18
};

struct Array : public BSTArrayHeapAllocator
{
    BSTArrayBase base;
};

uint32_t BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Add(Array* array, const BSFastNavmeshTriLocation* aValue)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    uint32_t iindex = array->base.AddUninitialized(functor, capacity, sizeof(BSFastNavmeshTriLocation));
    if (iindex != 0xffffffff)
        new ((BSFastNavmeshTriLocation*)array->data + iindex) BSFastNavmeshTriLocation(*aValue);
    return iindex;
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Add

// @f4 0x140787cd0  bspathfinding/astarqueue.h:101
namespace ns_AStarQueue_BSFastNavmeshTriLocation_void_AddNode {
// AStarQueue_BSFastNavmeshTriLocation_void_AddNode: inserts a node into a 20-bucket time list. The node's end time (start plus
// duration) picks the bucket (the last one when it is past the list's span), and the node goes in
// before the first node of that bucket that ends no earlier.

struct AStarNode_BSFastNavmeshTriLocation_void_ptr
{
    float fCost;
    float fHeuristic;
    unsigned char pad08[0x38];
    AStarNode_BSFastNavmeshTriLocation_void_ptr** ppPrevNode;
    AStarNode_BSFastNavmeshTriLocation_void_ptr* pNextNode;
};

struct AStarQueue_BSFastNavmeshTriLocation_void_ptr
{
    void AStarQueue_BSFastNavmeshTriLocation_void_AddNode(AStarNode_BSFastNavmeshTriLocation_void_ptr* a_node);

    float fMaxFitness;
    unsigned int pad04;
    AStarNode_BSFastNavmeshTriLocation_void_ptr* Buckets[20];
};

void AStarQueue_BSFastNavmeshTriLocation_void_ptr::AStarQueue_BSFastNavmeshTriLocation_void_AddNode(AStarNode_BSFastNavmeshTriLocation_void_ptr* apNode)
{
    float end = apNode->fCost + apNode->fHeuristic;
    unsigned int ibucket;
    if (end >= fMaxFitness) {
        ibucket = 19;
    } else {
        ibucket = static_cast<unsigned int>(static_cast<__int64>(end * 19.0f / fMaxFitness));
    }
    AStarNode_BSFastNavmeshTriLocation_void_ptr** link = &Buckets[ibucket];
    if (*link) {
        do {
            AStarNode_BSFastNavmeshTriLocation_void_ptr* node = *link;
            if (node->fCost + node->fHeuristic >= end) {
                break;
            }
            link = &node->pNextNode;
        } while (*link);
        if (*link) {
            (*link)->ppPrevNode = &apNode->pNextNode;
        }
    }
    AStarNode_BSFastNavmeshTriLocation_void_ptr* next = *link;
    apNode->ppPrevNode = link;
    apNode->pNextNode = next;
    *link = apNode;
}
}   // namespace ns_AStarQueue_BSFastNavmeshTriLocation_void_AddNode

// @f4 0x140787d50  bspathfinding/astarsearch.h:338
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_AddNode {
struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
    BSFastNavmeshTriLocation(const BSFastNavmeshTriLocation& other)
    {
        pNavMesh = other.pNavMesh;
        usTriangle = other.usTriangle;
        Location = other.Location;
    }
};

template<class Data, class Link>
class AStarNode
{
public:
    float fCost, fHeuristic;
    Data NodeData;
    Link ParentLink;
    uint64_t iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;

    explicit AStarNode(const Data& data)
        : fCost(0.0f), fHeuristic(0.0f), NodeData(data), iKey(0),
          pParentAStarNode(nullptr), ppPrevNode(nullptr), pNextNode(nullptr) {}

};

template<class Item, class Alloc, int Capacity>
class BSTObjectArena : public Alloc
{
    template<class, class, int> friend class AStarNodeHeap;
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
    void* Reserve();
};

template<class Data, class Link, int Capacity>
class AStarNodeHeap
{
    typedef AStarNode<Data, Link> Node;
    BSTObjectArena<Node, BSTObjectArenaHeapAlloc, Capacity> Arena;
public:
    Node* AllocateNode(const Data& data)
    {
        return new (Arena.Reserve()) Node(data);
    }
};

template<class Data, class Link>
struct CopyConstructNodeHelper
{
    AStarNodeHeap<Data, Link, 512>& rHeap;
    const Data& rNodeData;
    CopyConstructNodeHelper(AStarNodeHeap<Data, Link, 512>& arHeap, const Data& arNodeData)
        : rHeap(arHeap), rNodeData(arNodeData) {}

    AStarNode<Data, Link>* Create() const { return rHeap.AllocateNode(rNodeData); }
};

enum CREATE_ASTARNODE_RESULT
{
    ASTAR_CREATED_NEW_NODE, ASTAR_MUST_SET_LINKDATA, ASTAR_OLD_COST_IS_BETTER
};

template<class Key, class Value, class Entry, class Alloc, int PageSize, int Flags>
class BSTBTreePolicy : public Alloc
{
public:
    struct Node
    {
        Entry Entries[84];
        Node* pNodes[85];
        unsigned uiUsedEntries;
    };
    unsigned uiActiveEntry, uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
    struct ExtractValueFunctor
    {
        Value& rValueStore;
        void operator()(const Value& value) { rValueStore = value; }
    };

    template<class Functor>
    static bool Search(const Node* branch, const Key& key, Functor& extract)
    {
        do
        {
            unsigned count = branch->uiUsedEntries;
            unsigned low = 0, high = count;
            while (low < high)
            {
                unsigned middle = (low + high) / 2;
                if (key <= branch->Entries[middle].key)
                    high = middle;
                else
                    low = middle + 1;
            }

            if (high < count && branch->Entries[high].key == key)
            {
                extract(branch->Entries[high].value);
                return true;
            }
            branch = branch->pNodes[high];
        } while (branch);
        return false;
    }
    template<class Functor>
    bool SearchAtRoot(const Key& key, Functor& extract) const
    {
        return pRoot && Search(pRoot, key, extract);
    }
    bool GetAtImpl(const Key& key, Value& out) const
    {
        ExtractValueFunctor extract = { out };
        return SearchAtRoot(key, extract);
    }
    bool SetAtImpl(const Key&, const Value&);
};

template<class Key, class Value, class Policy>
struct BSTHashMapTraits {};

template<class Traits, class Policy>
class BSTHashMapBase : public Traits, public Policy {};

template<class Data, class Link>
class AStarQueue
{
public:
    void RemoveNode(AStarNode<Data, Link>* node)
    {
        if (node->ppPrevNode)
            *node->ppPrevNode = node->pNextNode;
        if (node->pNextNode)
            node->pNextNode->ppPrevNode = node->ppPrevNode;
        node->ppPrevNode = nullptr;
        node->pNextNode = nullptr;
    }
    void AddNode(AStarNode<Data, Link>*);
};


template<class Data, class Link, int N>
class AStarSearch : public AStarSearchBase
{
public:
    virtual ~AStarSearch();
    typedef AStarNode<Data, Link> Node;
    struct MapEntry
    {
        uint64_t key;
        Node* value;
    };
    typedef BSTBTreePolicy<uint64_t, Node*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> Policy;
    AStarNodeHeap<Data, Link, 512> NodeHeap;
    BSTHashMapBase<BSTHashMapTraits<uint64_t, Node*, Policy>, Policy> AStarNodeMap;
    AStarQueue<Data, Link> SearchQueue;
    template<class Helper>
    CREATE_ASTARNODE_RESULT GetOrCreateAStarNode(uint64_t aiKey, float afCost,
                                                 const Helper& arHelper, Node*& arpRetNode)
    {
        if (AStarNodeMap.GetAtImpl(aiKey, arpRetNode))
        {
            if (afCost >= arpRetNode->fCost)
                return ASTAR_OLD_COST_IS_BETTER;
            SearchQueue.RemoveNode(arpRetNode);
            arpRetNode->fCost = afCost;
            return ASTAR_MUST_SET_LINKDATA;
        }

        arpRetNode = arHelper.Create();
        arpRetNode->iKey = aiKey;
        arpRetNode->fCost = afCost;
        AStarNodeMap.SetAtImpl(aiKey, arpRetNode);
        return ASTAR_CREATED_NEW_NODE;
    }
    Node* AddNode(uint64_t, const Data&, float, float);
};

// src: PC_PDB_2019 0x140787d50
template<>
AStarNode<BSFastNavmeshTriLocation, void*>*
AStarSearch<BSFastNavmeshTriLocation, void*, 3>::AddNode(
    uint64_t aiKey, const BSFastNavmeshTriLocation& aNodeData, float afCost, float afHeuristic)
{
    Node* pastarNode = nullptr;
    switch (GetOrCreateAStarNode(aiKey, afCost,
        CopyConstructNodeHelper<BSFastNavmeshTriLocation, void*>(NodeHeap, aNodeData), pastarNode))
    {
    case ASTAR_CREATED_NEW_NODE:
        pastarNode->fHeuristic = afHeuristic;
        SearchQueue.AddNode(pastarNode);
        break;
    case ASTAR_MUST_SET_LINKDATA:
        break;
    default:
        pastarNode = nullptr;
        break;
    }
    return pastarNode;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_AddNode

// @f4 0x140787f10  bspathfinding/astarsearch.h:312
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_AddStartNode_NavMeshSearchFitSphere {
// Creates the object from the position.  src: traced callee
extern "C" void* AStarSearch_BSFastNavmeshTriLocation_void_3_AddNode(void* self, float f1, float f2, float f3,
                               float f4);

// The object holding the created instance.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x120];
    void* m_pField120;   // +0x120
};

// Creates the instance when it is not present yet.  src: reasoned name
//
// The third incoming float is passed as the callee's fifth (stack) argument
// while 0.0f fills the callee's fourth (xmm3) slot; that is what produces the
// incoming `movss [rsp+0x20], xmm3` followed by `xorps xmm3, xmm3`.
void AStarSearch_BSFastNavmeshTriLocation_void_3_AddStartNode_NavMeshSearchFitSphere(Self* self, float aiKey, float aNodeData, float afHeuristic)
{
    void* pObject = AStarSearch_BSFastNavmeshTriLocation_void_3_AddNode(self, aiKey, aNodeData, 0.0f, afHeuristic);
    if (self->m_pField120 == NULL)
        self->m_pField120 = pObject;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_AddStartNode_NavMeshSearchFitSphere

// @f4 0x140787f40  bspathfinding/astarsearch.h:323
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_AddStartNode_NavMeshSearchFitSphere_2 {
struct Object
{
    uint8_t unknown000[0x120];
    void* unknown120;
};

void* AStarSearch_BSFastNavmeshTriLocation_void_3_AddNode(Object* object, void* second, void* third, void* fourth, float value);

void AStarSearch_BSFastNavmeshTriLocation_void_3_AddStartNode_NavMeshSearchFitSphere_2(Object* object, void* aiKey, void* aNodeData, void* afCost, float afHeuristic)
{
    void* result = AStarSearch_BSFastNavmeshTriLocation_void_3_AddNode(object, aiKey, aNodeData, afCost, afHeuristic);
    if (object->unknown120 == nullptr)
        object->unknown120 = result;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_AddStartNode_NavMeshSearchFitSphere_2

// @f4 0x140787f80  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_AStarNode_BSFastNavmeshTriLocation {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x18>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_AStarNode_BSFastNavmeshTriLocation();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_AStarNode_BSFastNavmeshTriLocation()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x18> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_AStarNode_BSFastNavmeshTriLocation

// @f4 0x140787fc0  bscore/BSTArray.inl:731
namespace ns_BSTArray_void_BSTArrayHeapAllocator_AddUninitialized {
struct Void;  // void

// BSTArray<void*, BSTArrayHeapAllocator>
struct VoidPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t VoidPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(Void*));
}
}   // namespace ns_BSTArray_void_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140788000  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_AddUninitialized {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSFastNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFastNavmeshTriLocationArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSFastNavmeshTriLocation) */);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x140788040  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_3 {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Dest
{
    uint8_t unknown000[0x10];
    uint64_t pNode;
};

struct Record
{
    uint8_t unknown000[0x10];
};

struct BSTBTreePolicy_Node
{
    Record Entries[0x54];
    uint64_t unknown540[1];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_3(Dest* object, BSTBTreePolicy_Node* apNode, uint32_t auiIndex)
{
    memcpy_s(object, 16, &apNode->Entries[auiIndex], 16);
    object->pNode = apNode->unknown540[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSFastNavmeshTriLocation_3

// @f4 0x140788090  bscore/BSTObjectArena.h:160
namespace ns_BSTObjectArena_Allocate_NavMeshSearchFitSphere_2 {
struct AStarNode_BSFastNavmeshTriLocation_void_ptr {
    void* head; char pad[0x28]; void* iKey; void* pParentAStarNode; void* ppPrevNode; void* pNextNode;
    AStarNode_BSFastNavmeshTriLocation_void_ptr* Init() { head = 0; iKey = 0; pParentAStarNode = 0; ppPrevNode = 0; pNextNode = 0; return this; }
};
AStarNode_BSFastNavmeshTriLocation_void_ptr* BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation(void*);
AStarNode_BSFastNavmeshTriLocation_void_ptr* BSTObjectArena_Allocate_NavMeshSearchFitSphere_2(void* owner) {
    AStarNode_BSFastNavmeshTriLocation_void_ptr* n = BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation(owner);
    return n ? n->Init() : 0;
}
}   // namespace ns_BSTObjectArena_Allocate_NavMeshSearchFitSphere_2

// @f4 0x1407880d0  bspathfinding/astarnodeheap.h:110
namespace ns_AStarNodeHeap_BSFastNavmeshTriLocation_void_512_AllocateNode_NavMeshSearchFitSphere {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// The key an entry is found by.
struct EntryKey {
    EntryKey(const EntryKey& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}

    uint64_t pNavMesh;
    uint16_t usTriangle;
};

// What a new entry is made from.
struct BSFastNavmeshTriLocation {
    EntryKey key;
    NiPoint3 Location;
};

// One entry of the pool.
struct AStarNode_BSFastNavmeshTriLocation_void_ptr {
    AStarNode_BSFastNavmeshTriLocation_void_ptr(const BSFastNavmeshTriLocation& data) : next(0), key(data.key), NodeData_Location(data.Location)
    {
        links[0] = 0;
        links[1] = 0;
        links[2] = 0;
        links[3] = 0;
    }

    AStarNode_BSFastNavmeshTriLocation_void_ptr* next;
    EntryKey key;
    NiPoint3 NodeData_Location;
    uint32_t unknown24;
    uint64_t ParentLink;
    void* links[4];
};

struct EntryPool {
    AStarNode_BSFastNavmeshTriLocation_void_ptr* AStarNodeHeap_BSFastNavmeshTriLocation_void_512_AllocateNode(const BSFastNavmeshTriLocation& data);
};

AStarNode_BSFastNavmeshTriLocation_void_ptr* BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation(EntryPool* pool);

// Takes an entry from the pool and fills it from data.
// AStarNodeHeap<BSFastNavmeshTriLocation,void * __ptr64,512>::AllocateNode in the 2019 PC symbols; placeholder name kept (template: AStarNodeHeap<BSFastNavmeshTriLocation,void * __ptr64,512>::AllocateNode)
AStarNode_BSFastNavmeshTriLocation_void_ptr* EntryPool::AStarNodeHeap_BSFastNavmeshTriLocation_void_512_AllocateNode(const BSFastNavmeshTriLocation& arNodeData)
{
    AStarNode_BSFastNavmeshTriLocation_void_ptr* entry = BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation(this);
    return entry ? new (entry) AStarNode_BSFastNavmeshTriLocation_void_ptr(arNodeData) : 0;
}
}   // namespace ns_AStarNodeHeap_BSFastNavmeshTriLocation_void_512_AllocateNode_NavMeshSearchFitSphere

// @f4 0x140788140  bspathfinding/astarnodeheap.h:93
namespace ns_AStarNodeHeap_BSFastNavmeshTriLocation_void_512_AllocateNode_NavMeshSearchFitSphere_2 {
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct AStarNode_BSFastNavmeshTriLocation_void_ptr {
    AStarNode_BSFastNavmeshTriLocation_void_ptr() : location(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x28];
    void* iKey;  // src: reasoned
    void* pParentAStarNode;  // src: reasoned
    uint64_t ppPrevNode;  // src: reasoned
    uint64_t pNextNode;  // src: reasoned
};

// BSTObjectArena<AStarNode<...>,BSTObjectArenaHeapAlloc,512>: pages of nodes.  src: modding community (Buffout 4 PDB)
class TriVoidNodeArena {
public:
    // BSTObjectArena::Reserve  // src: modding community (Buffout 4 PDB)
    void* BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation();
};

// AStarNodeHeap<...,512>: hands out search nodes.  src: modding community (Buffout 4 PDB)
class TriVoidNodeHeap : public TriVoidNodeArena {
public:
    AStarNode_BSFastNavmeshTriLocation_void_ptr* AllocateNode();
};

// A new, cleared node.  src: modding community (Buffout 4 PDB, name); body src: reasoned
AStarNode_BSFastNavmeshTriLocation_void_ptr* TriVoidNodeHeap::AllocateNode()
{
    void* memory = BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation();
    return memory ? new (memory) AStarNode_BSFastNavmeshTriLocation_void_ptr : 0;
}
}   // namespace ns_AStarNodeHeap_BSFastNavmeshTriLocation_void_512_AllocateNode_NavMeshSearchFitSphere_2

// @f4 0x140788180  bspathfinding/astarsearch.h:489
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_BuildNodePath {
extern "C" void AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStart(void* self);
extern "C" bool AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStep(void* self);
extern "C" int64_t BSPrecisionTimer_GetTimer();

struct AStarSearch_BSFastNavmeshTriLocation_void_ptr_3
{
    uint8_t unk000[0x110];
    void* pBestNodeSoFar;
    void* pLastSearchedNode;
    uint8_t unk120[0x8];
    void* SearchTimer_iStartTime;
    void* SearchTimer_iTargetTime;
};

extern "C" void* AStarSearch_BSFastNavmeshTriLocation_void_3_BuildNodePath(AStarSearch_BSFastNavmeshTriLocation_void_ptr_3* self)
{
    AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStart(self);
    for (;;)
    {
        if (self->pLastSearchedNode == nullptr)
            break;
        if (self->SearchTimer_iTargetTime != nullptr)
        {
            int64_t diff = BSPrecisionTimer_GetTimer() - (int64_t)self->SearchTimer_iStartTime;
            if (diff > (int64_t)self->SearchTimer_iTargetTime)
                break;
        }
        if (!AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStep(self))
            continue;
        return self->pBestNodeSoFar;
    }
    return nullptr;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_BuildNodePath

// @f4 0x1407881e0  bspathfinding/astarsearch.h:502
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStart {
// addr: 0x1407881e0
// src: public PC_PDB_2019 0x1407881e0
// AStarSearch<BSFastNavmeshTriLocation,void *,3>::BuildPathStart

struct AStarNode {
    char pad00[0x40];
    void* ppPrevNode;
    AStarNode* pNextNode;
};

struct AStarSearch_BSFastNavmeshTriLocation_void_ptr_3 {
    char pad00[0x70];
    AStarNode* SearchQueue_Buckets[20];
    AStarNode* pBestNodeSoFar;
    AStarNode* pLastSearchedNode;
};

void AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStart(AStarSearch_BSFastNavmeshTriLocation_void_ptr_3* self) {
    if (self->pLastSearchedNode) return;
    AStarNode* e = 0;
    AStarNode** p = self->SearchQueue_Buckets;
    for (unsigned int i = 0; i < 20; ++i, ++p) {
        if (*p) {
            e = *p;
            if ((*p)->pNextNode) {
                (*p)->pNextNode->ppPrevNode = p;
                *p = (*p)->pNextNode;
            } else {
                *p = 0;
            }
            e->ppPrevNode = 0;
            e->pNextNode = 0;
            break;
        }
    }
    self->pLastSearchedNode = e;
    self->pBestNodeSoFar = e;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_BuildPathStart

// @f4 0x140788420  bspathfinding/astarsearch.h:237
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_CheckSearchTimer {
extern "C" uint64_t BSPrecisionTimer_GetTimer();

struct AStarSearch_BSFastNavmeshTriLocation_void_ptr_3 {
    uint8_t unk000[0x128];
    uint64_t SearchTimer_iStartTime;
    uint64_t SearchTimer_iTargetTime;
};

extern "C" bool AStarSearch_BSFastNavmeshTriLocation_void_3_CheckSearchTimer(AStarSearch_BSFastNavmeshTriLocation_void_ptr_3* self)
{
    if (self->SearchTimer_iTargetTime != 0) {
        uint64_t now = BSPrecisionTimer_GetTimer();
        if (static_cast<int64_t>(now - self->SearchTimer_iStartTime) > static_cast<int64_t>(self->SearchTimer_iTargetTime)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_CheckSearchTimer

// @f4 0x140788460  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AStarNode_BSFastNavmeshTriLocation {
// BSTArray_Clear_AStarNode_BSFastNavmeshTriLocation: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? &local : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
};

struct BSTArray {
    void BSTArray_Clear_AStarNode_BSFastNavmeshTriLocation(bool a_freeMemory);

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 20
};

void BSTArray::BSTArray_Clear_AStarNode_BSFastNavmeshTriLocation(bool abFreeMemory)
{
    if (ExtendedBuffer.Data()) {
        if (abFreeMemory) {
            ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AStarNode_BSFastNavmeshTriLocation

// @f4 0x1407884a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_void_BSTArrayHeapAllocator_Clear {
struct Void;  // void

// BSTArray<void*, BSTArrayHeapAllocator>
struct VoidPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void VoidPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_void_BSTArrayHeapAllocator_Clear

// @f4 0x1407884d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Clear {
struct BSFastNavmeshTriLocation;  // BSFastNavmeshTriLocation

// BSTArray<BSFastNavmeshTriLocation, BSTArrayHeapAllocator>
struct BSFastNavmeshTriLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSFastNavmeshTriLocationArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Clear

// @f4 0x140788500  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSTSmartPointer_BSNavmesh {
struct BSNavmesh
{
    virtual ~BSNavmesh();
    long uiRefCount;

    void Release()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }
};

struct BSTArray
{
    BSNavmesh** pBuffer;
    uint64_t allocationSize;
    uint32_t iSize;

    void BSTArray_Clear_BSTSmartPointer_BSNavmesh(bool releaseStorage);
};

void BSTArrayHeapAllocator_Deallocate(BSTArray* entries);

void BSTArray::BSTArray_Clear_BSTSmartPointer_BSNavmesh(bool abFreeMemory)
{
    BSNavmesh** entry = pBuffer;
    if (entry)
    {
        const uint32_t size = iSize;
        if (size)
        {
            size_t remaining = size;
            do
            {
                BSNavmesh* object = *entry;
                if (object)
                    object->Release();
                ++entry;
            } while (--remaining);
        }

        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this);
        iSize = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSTSmartPointer_BSNavmesh

// @f4 0x140788580  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_AStarNode_BSFastNavmeshTriLocation {
// src: reasoned name from the fixed-size entry storage and linked pages.
struct BSTObjectArena {
    struct Page {
        enum { entrySize = 80, entryCount = 512 };
        uint64_t cBuffer[entryCount][entrySize / sizeof(uint64_t)];
        Page* pNext;
    };

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    unsigned char* pCurrAddPos;
    unsigned char* pCurrHeadPos;
    uint32_t Size;
};

extern void BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena* queue, BSTObjectArena::Page* page);

// src: reasoned name from draining the queue and optionally releasing its pages.
void ClearPagedQueue80(BSTObjectArena* queue, bool abFreeMemory) {
    while (queue->Size != 0) {
        BSTObjectArena::Page* page = queue->pHead;
        queue->pCurrHeadPos += BSTObjectArena::Page::entrySize;
        BSTObjectArena::Page** end = &page->pNext;
        if (queue->pCurrHeadPos >= reinterpret_cast<unsigned char*>(end)) {
            BSTObjectArena::Page* next = *end;
            if (page == queue->pCurr) {
                queue->pCurrAddPos = nullptr;
                queue->pCurrHeadPos = nullptr;
                queue->ppTail = &queue->pHead;
                queue->pCurr = nullptr;
            } else {
                queue->pCurrHeadPos = reinterpret_cast<unsigned char*>(next);
            }

            if (abFreeMemory) {
                BSTObjectArenaHeapAlloc_Deallocate(queue, page);
            } else {
                *end = queue->pAvail;
                queue->pAvail = queue->pHead;
            }
            queue->pHead = next;
        }
        --queue->Size;
    }

    while (queue->pHead != nullptr) {
        BSTObjectArena::Page* next = queue->pHead->pNext;
        if (queue->pHead == queue->pCurr) {
            queue->pCurrAddPos = nullptr;
            queue->pCurrHeadPos = nullptr;
            queue->ppTail = &queue->pHead;
            queue->pCurr = nullptr;
        } else {
            queue->pCurrHeadPos = reinterpret_cast<unsigned char*>(next);
        }

        if (abFreeMemory) {
            BSTObjectArenaHeapAlloc_Deallocate(queue, queue->pHead);
        } else {
            queue->pHead->pNext = queue->pAvail;
            queue->pAvail = queue->pHead;
        }
        queue->pHead = next;
    }

    queue->pCurr = nullptr;
    queue->pCurrAddPos = nullptr;
    queue->pCurrHeadPos = nullptr;
    queue->ppTail = &queue->pHead;

    if (abFreeMemory) {
        while (queue->pAvail != nullptr) {
            BSTObjectArena::Page* pnext = queue->pAvail->pNext;
            BSTObjectArenaHeapAlloc_Deallocate(queue, queue->pAvail);
            queue->pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_AStarNode_BSFastNavmeshTriLocation

// @f4 0x1407886b0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_AStarNode_BSFastNavmeshTriLocation {

// A stand-in for AStarNode<BSFastNavmeshTriLocation,void*> (80 bytes, the front pointer's step).  src: reasoned
struct AStarNodeBSFastNavmeshTriLocationVoidItem {
    uint8_t bytes[0x50];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T cBuffer[N];
        Page* pNext;
    };

    // BSTObjectArena::RemoveHeadPage  // src: modding community (Buffout 4 PDB)
    void BSTObjectArena_RemoveHeadPage_AStarNode_BSFastNavmeshTriLocation(bool freePage);

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page.
// src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<AStarNodeBSFastNavmeshTriLocationVoidItem, BSTObjectArenaHeapAlloc, 512>::ClearFront(bool abFreeMemory)
{
    ++pCurrHeadPos;
    if (pCurrHeadPos >= pHead->cBuffer + 512) {
        BSTObjectArena_RemoveHeadPage_AStarNode_BSFastNavmeshTriLocation(abFreeMemory);
    }
    --Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_AStarNode_BSFastNavmeshTriLocation

// @f4 0x1407886f0  bscore/bstbtree.h:401
extern void BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BSFastNavmeshTriLocation_3(void* self, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BSFastNavmeshTriLocation_3(self, base + 0x8, &dummy, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x10); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x540);
            BSTObjectArenaHeapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x0) = 0;
}

// @f4 0x1407887c0  bspathfinding/astarsearch.h:666
namespace ns_DefaultConstructNodeHelper_BSFastNavmeshTriLocation_void_Create {
// A node of an A* search.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct AStarNode_BSFastNavmeshTriLocation_void_ptr {
    AStarNode_BSFastNavmeshTriLocation_void_ptr() : location(0), iKey(0), pParentAStarNode(0), ppPrevNode(0), pNextNode(0) {}

    void* location;  // src: reasoned
    uint8_t pad08[0x28];
    void* iKey;  // src: reasoned
    void* pParentAStarNode;  // src: reasoned
    uint64_t ppPrevNode;  // src: reasoned
    uint64_t pNextNode;  // src: reasoned
};

// BSTObjectArena<AStarNode<...>,BSTObjectArenaHeapAlloc,512>: pages of nodes.  src: modding community (Buffout 4 PDB)
class TriVoidNodeArena {
public:
    // BSTObjectArena::Reserve  // src: modding community (Buffout 4 PDB)
    void* BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation();
};

// DefaultConstructNodeHelper<...>: builds nodes in an arena.  src: modding community (Buffout 4 PDB)
class DefaultConstructNodeHelper_BSFastNavmeshTriLocation_void_ptr {
public:
    AStarNode_BSFastNavmeshTriLocation_void_ptr* Create();

    TriVoidNodeArena* rHeap;  // src: reasoned
};

// A new, cleared node.  src: modding community (Buffout 4 PDB, name); body src: reasoned
AStarNode_BSFastNavmeshTriLocation_void_ptr* DefaultConstructNodeHelper_BSFastNavmeshTriLocation_void_ptr::Create()
{
    void* memory = rHeap->BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation();
    return memory ? new (memory) AStarNode_BSFastNavmeshTriLocation_void_ptr : 0;
}
}   // namespace ns_DefaultConstructNodeHelper_BSFastNavmeshTriLocation_void_Create

// @f4 0x140788800  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_BSFastNavmeshTriLocation_3 {
void BSTObjectArenaHeapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BSFastNavmeshTriLocation_3(void* apArg1, void* apNode, uint8_t abFreeMemory)
{
    void* obj = apArg1;
    if (abFreeMemory != 0)
    {
        BSTObjectArenaHeapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 4)) -= 0x54;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x10));
        *((int32_t*)((uintptr_t)apNode + 0x7e8)) = 0;
        *((void**)((uintptr_t)apNode + 0x540)) = value;
        *((void**)((uintptr_t)obj + 0x10)) = apNode;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSFastNavmeshTriLocation_3

// @f4 0x140788870  bscore/BSTArray.inl:1452
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray
{
    NiRefObject** pBuffer;  // 00
};

void BSTArray_DestructItems_NavMeshSearchFitSphere(RefObjectPtrArray* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->pBuffer + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}

// @f4 0x1407888d0  bscore/bstbtree.h:338
namespace ns_BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_3 {
struct AStarSearch_BSFastNavmeshTriLocation_void_ptr_3_MapEntry
{
    uint64_t First;    // 00
    uint64_t Second;  // 08
};

struct BSTBTreePolicy_Node
{
    AStarSearch_BSFastNavmeshTriLocation_void_ptr_3_MapEntry Entries[84];   // 000
    BSTBTreePolicy_Node* pNodes[85];  // 540
    uint32_t uiUsedEntries;           // 7E8
};

struct BSTBTreePolicy
{
    uint64_t unk00;   // 00
    BSTBTreePolicy_Node* pRoot;  // 08
};

// Looks up key in a B-tree map (84 sorted entries and 85 children per node).
// On a hit, stores the entry's value and returns true.
bool BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_3(const BSTBTreePolicy* map, const uint64_t& arKey, uint64_t& arValue)
{
    if (map->pRoot)
    {
        BSTBTreePolicy_Node* node = map->pRoot;
        bool found = false;
        do
        {
            uint32_t count = node->uiUsedEntries;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (arKey <= node->Entries[mid].First)
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->Entries[hi].First == arKey)
            {
                arValue = node->Entries[hi].Second;
                found = true;
                break;
            }
            node = node->pNodes[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_GetAtImpl_BSFastNavmeshTriLocation_3

// @f4 0x1407889e0  bspathfinding/astarsearch.h:719
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_GetOrCreateAStarNode_NavMeshSearchFitSphere {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_DefaultConstructNodeHelper(void* object, void* source, void* count, void** results, void* context);

void AStarSearch_BSFastNavmeshTriLocation_void_3_GetOrCreateAStarNode_NavMeshSearchFitSphere(Entry* object, void* aiKey, void* afCost, void* arpRetNode)
{
    void* results[1];
    results[0] = &object->unknown010;
    AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_DefaultConstructNodeHelper(object, aiKey, afCost, results, arpRetNode);
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_GetOrCreateAStarNode_NavMeshSearchFitSphere

// @f4 0x140788a10  bspathfinding/astarsearch.h:733
namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_GetOrCreateAStarNode_NavMeshSearchFitSphere_2 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint8_t unknown010;
};

void AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_CopyConstructNodeHelper(void* object, void* source, void* count, void** results, void* context);

void AStarSearch_BSFastNavmeshTriLocation_void_3_GetOrCreateAStarNode_NavMeshSearchFitSphere_2(Entry* object, void* aiKey, void* afCost, void* arNodeData, void* arpRetNode)
{
    void* constructNodeHelper[2];
    constructNodeHelper[0] = &object->unknown010;
    constructNodeHelper[1] = arNodeData;
    AStarSearch_GetOrCreateAStarNode_BSFastNavmeshTriLocation_3_CopyConstructNodeHelper(object, aiKey, afCost, constructNodeHelper, arpRetNode);
}
}   // namespace ns_AStarSearch_BSFastNavmeshTriLocation_void_3_GetOrCreateAStarNode_NavMeshSearchFitSphere_2

// @f4 0x140788a40  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_3 {
// BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_3: copies a run of slots from one store to another: count entries of the first array (16 bytes each)
// and the matching count of entries of the second array (8 bytes each), from the source index to the destination
// index. The store and its entries are private stand-ins in own words (fields by offset).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct BSTBTreePolicy_Node
{
    Slot Entries[84];
    uint8_t unknown540[0x8];
    uint64_t values[84];
};

void BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_3(BSTBTreePolicy_Node* apDestNode, uint32_t auiDestIndex, const BSTBTreePolicy_Node* apSourceNode, uint32_t auiSourceIndex,
                   uint32_t auiCount)
{
    if (auiCount)
    {
        memcpy_s(&apDestNode->Entries[auiDestIndex], auiCount * sizeof(Slot), &apSourceNode->Entries[auiSourceIndex],
                 auiCount * sizeof(Slot));
        memcpy_s(&apDestNode->values[auiDestIndex], auiCount * sizeof(uint64_t), &apSourceNode->values[auiSourceIndex],
                 auiCount * sizeof(uint64_t));
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSFastNavmeshTriLocation_3

// @f4 0x140788ae0  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BSFastNavmeshTriLocation_3 {
struct BSTBTreePolicy_Node
{
    uint8_t unknown000[0x540];
    BSTBTreePolicy_Node* unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy
{
    uint8_t unknown000[4];
    uint32_t uiAllocatedSize;
    uint8_t unknown008[8];
    BSTBTreePolicy_Node* pAvailNodes;
};

extern BSTBTreePolicy_Node* BSTObjectArenaHeapAlloc_Allocate(BSTBTreePolicy* container, uint32_t size);

BSTBTreePolicy_Node* BSTBTreePolicy_NewNode_BSFastNavmeshTriLocation_3(BSTBTreePolicy* container)
{
    BSTBTreePolicy_Node* presult = container->pAvailNodes;
    if (presult != NULL)
    {
        container->pAvailNodes = presult->unknown540;
    }
    else
    {
        BSTBTreePolicy_Node* allocated = BSTObjectArenaHeapAlloc_Allocate(container, 0x800);
        container->uiAllocatedSize += 0x54;
        presult = allocated;
    }
    presult->unknown540 = NULL;
    presult->uiUsedEntries = 0;
    return presult;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BSFastNavmeshTriLocation_3

// @f4 0x140788cb0  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_AStarNode_BSFastNavmeshTriLocation {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* blk);
struct BSTObjectArena_Page {
    char cBuffer[0xa000];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
};
void BSTObjectArena_RemoveHeadPage_AStarNode_BSFastNavmeshTriLocation(BSTObjectArena* q, bool abFreeMemory) {
    BSTObjectArena_Page* h = q->pHead;
    BSTObjectArena_Page* pnext = h->pNext;
    if (h == q->pCurr) {
        q->ppTail = &q->pHead;
        q->pCurrAddPos = 0;
        q->pCurrHeadPos = 0;
        q->pCurr = 0;
    } else {
        q->pCurrHeadPos = (char*)pnext;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(q, h);
        q->pHead = pnext;
    } else {
        h->pNext = q->pAvail;
        q->pAvail = q->pHead;
        q->pHead = pnext;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_AStarNode_BSFastNavmeshTriLocation

// @f4 0x140788d60  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation {
extern "C" void* BSTObjectArenaHeapAlloc_Allocate(void*, uint32_t sz);
struct BSTObjectArena_Page {
    char cBuffer[0xa000];
    BSTObjectArena_Page* pNext;
};
struct BSTObjectArena {
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};
void* BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation(BSTObjectArena* q) {
    BSTObjectArena_Page* t = q->pCurr;
    if (!t || q->pCurrAddPos == (char*)t + 0xa000) {
        BSTObjectArena_Page* blk = q->pAvail;
        if (blk) {
            q->pAvail = blk->pNext;
        } else {
            blk = (BSTObjectArena_Page*)BSTObjectArenaHeapAlloc_Allocate(q, 0xa008);
        }
        if (blk) {
            blk->pNext = 0;
            *q->ppTail = blk;
            q->ppTail = &blk->pNext;
        }
        q->pCurr = blk;
        q->pCurrAddPos = (char*)blk;
        if (!q->pCurrHeadPos) {
            q->pCurrHeadPos = (char*)blk;
        }
    }
    void* presult = q->pCurrAddPos;
    q->Size++;
    q->pCurrAddPos += 0x50;
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_AStarNode_BSFastNavmeshTriLocation

// @f4 0x140788e10  bscore/BSTArray.inl:451
namespace ns_BSTArray_void_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_void_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_void_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 8);
}
}   // namespace ns_BSTArray_void_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140788e50  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 32);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x140788ea0  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2 {
struct Tree;

struct TreeKey {
    uint64_t low;
    uint64_t high;
};

struct BSTBTreePolicy_Node {
    TreeKey Entries[84];
    BSTBTreePolicy_Node* pNodes[85];
    uint32_t uiUsedEntries;
};

struct BSTBTreePolicy_EntryAccum {
    TreeKey Entry;
    BSTBTreePolicy_Node* pNode;
    BSTBTreePolicy_EntryAccum() : pNode(0) {}
};

struct BSTBTreePolicy_PreviousValueInvokedDetect {
    uint8_t* rHandler;
    uint32_t uiUniqueKey;
    BSTBTreePolicy_PreviousValueInvokedDetect(uint8_t* where) : rHandler(where), uiUniqueKey(1) {}
};

struct BSTBTreePolicy;
void* BSTObjectArenaHeapAlloc_Allocate(Tree*,uint32_t);
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere(BSTBTreePolicy* tree, BSTBTreePolicy_Node* node, uint32_t& splitNeeded,
                   BSTBTreePolicy_EntryAccum& split, const TreeKey& key, const uint64_t& value,
                   BSTBTreePolicy_PreviousValueInvokedDetect& position, bool replace);

struct BSTBTreePolicy {
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;
    BSTBTreePolicy_Node* pAvailNodes;

    BSTBTreePolicy_Node* AllocNode() {
        BSTBTreePolicy_Node* node = pAvailNodes;
        if (node) {
            pAvailNodes = node->pNodes[0];
        } else {
            node = (BSTBTreePolicy_Node*)BSTObjectArenaHeapAlloc_Allocate((Tree*)this, 0x800);
            uiAllocatedSize += 0x54;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2(BSTBTreePolicy* tree, const TreeKey& arKey, const uint64_t& arValue) {
    if (tree->pRoot == 0) {
        BSTBTreePolicy_Node* first = tree->AllocNode();
        first->uiUsedEntries = 0;
        tree->pRoot = first;
        first->pNodes[0] = 0;
    }
    BSTBTreePolicy_Node* oldRoot = tree->pRoot;
    BSTBTreePolicy_EntryAccum split;
    uint32_t splitNeeded = 0;
    uint8_t found;
    BSTBTreePolicy_PreviousValueInvokedDetect position(&found);
    bool inserted = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere(tree, oldRoot, splitNeeded, split, arKey, arValue, position, false);
    if (splitNeeded) {
        BSTBTreePolicy_Node* newRoot = tree->AllocNode();
        newRoot->uiUsedEntries = 1;
        newRoot->pNodes[0] = oldRoot;
        newRoot->Entries[0] = split.Entry;
        newRoot->pNodes[1] = split.pNode;
        tree->pRoot = newRoot;
    }
    tree->uiActiveEntry += position.uiUniqueKey;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSFastNavmeshTriLocation_NavMeshSearchFitSphere_2

// @f4 0x140789080  bscore/bstbtree.h:883
// Opens a gap at index first in two parallel arrays by shifting [first, last) up one slot.

void BSTBTreePolicy_ShiftRight_BSFastNavmeshTriLocation_3(void* owner, unsigned int first, unsigned int last)
{
    struct SlotEntry
    {
        unsigned long long key;
        unsigned long long value;
    };
    struct SlotTable
    {
        SlotEntry entries[84];
        unsigned long long header;
        void* refs[84];
    };

    SlotTable* table = static_cast<SlotTable*>(owner);
    unsigned int count = last - first;
    if (count != 0) {
        memmove_s(table->entries + first + 1, count * sizeof(SlotEntry), table->entries + first, count * sizeof(SlotEntry));
        memmove_s(table->refs + first + 1, count * sizeof(void*), table->refs + first, count * sizeof(void*));
    }
}

// @f4 0x140789120  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Swap {
struct BSTArray_BSFastNavmeshTriLocation { void* pBuffer; };   // the members used here

extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* out, uint32_t size);

extern "C" void BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Swap(BSTArray_BSFastNavmeshTriLocation* self, uint32_t aiIndex1, uint32_t aiIndex2)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self->pBuffer);
    uint8_t* dest = base + (static_cast<uint64_t>(aiIndex1) << 5);
    uint8_t* src = base + (static_cast<uint64_t>(aiIndex2) << 5);
    uint8_t out[0x20];
    BSTArrayInternal_SwapElements(dest, src, out, 0x20);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Swap

// @f4 0x140789170  bspathfinding/BSPathingActorAttributes.h:212
// src: reasoned name; flag predicate over two one-byte flag sets.
bool TraversalFlagsAreCompatible(uint8_t aucActorTraversalFlags, uint8_t aucNavmeshTraversalFlags)
{
    bool bactorCanTraverseNoLargeCreature = !((aucActorTraversalFlags >> 4) & 1);
    bool bactorCanTraverseFloat = ((aucActorTraversalFlags >> 3) & 1) != 0;
    bool c1 = ((aucActorTraversalFlags >> 1) & 1) != 0;
    bool bnavmeshIsNoLargeCreature = (aucNavmeshTraversalFlags & 1) != 0;
    bool bnavmeshIsWater = ((aucNavmeshTraversalFlags >> 2) & 1) != 0;
    bool d4 = (aucNavmeshTraversalFlags & 0x10) != 0;

    return (!d4 || bactorCanTraverseFloat) && (!bnavmeshIsNoLargeCreature || bactorCanTraverseNoLargeCreature) && (!bnavmeshIsWater || c1 || bactorCanTraverseFloat);
}
