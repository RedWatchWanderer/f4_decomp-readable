// Functions of bspathfinding/BSPathSmootherPOV in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include <string.h>
#include <atomic>
#include <stddef.h>
#include <math.h>
#include <type_traits>
#include "shared/AngleSinCos.h"
#include "shared/ArrayCount.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/LookupKey.h"
#include "shared/SortList.h"
#include "shared/Sorter.h"
#include "shared/AStarNode.h"
#include "shared/AStarSearchBase.h"
#include "shared/BSFastNavmeshTriHandle.h"
#include "shared/BSPrecisionTimer.h"
#include "shared/BSPathingRequest.h"
#include "shared/BSTArrayIterator.h"
#include "fields/BSPathSmootherPOVSearch.h"
#include "types/BSPathSmootherPOVLink.h"
#include "types/BSFastNavmeshEdgeHandle.h"
#include "types/Sphere.h"
#include "types/AngleSinCosArc.h"
#include "types/BSPathSmootherPOVNode.h"
#include "types/BSPathSmootherPOV.h"
#include "types/BSFastNavmeshEdgeLocation.h"
#include "types/BSNavmesh.h"
#include "types/BSFastNavmeshTriLocation.h"
#include "types/IPathSmootherRayCast.h"
#include "types/ISmoothingRayValidator.h"
#include "enums/BSContainer.h"
#include "enums/CREATE_ASTARNODE_RESULT.h"
#include "types/ScrapHeap.h"
#include "layout/AStarNode_BSPathSmootherPOVNode.h"
#include "layout/AStarQueue_BSPathSmootherPOVNode.h"
#include "layout/AStarSearch_BSPathSmootherPOVNode.h"
#include "layout/BSPathSmootherPOVNode.h"
#include "layout/BSPrecisionTimer.h"

template <class L, class R> struct ArrayEqualFunctor;

// @f4 0x1424cc740  bspathfinding/BSPathSmootherPOV.cpp:75
namespace ns_BSPathSmootherPOVSearch_ctor {
struct BSPathSmootherPOVSearch;

class BSNavmesh;
class ScrapHeap;
class BSPathSmootherPOV;
class IPathSmootherTracker;
struct BSPathSmootherPOVSearch
{
    void* m0; // +0x0
    uint8_t pad8[0x1a8];
    void* rRequest; // +0x1b0
    BSNavmesh* StartTriLocation_pNavMesh; // +0x1b8
    unsigned short StartTriLocation_usTriangle; // +0x1c0
    uint8_t pad1c2[0x6];
    float StartTriLocation_Location_x; // +0x1c8
    float StartTriLocation_Location_y; // +0x1cc
    float StartTriLocation_Location_z; // +0x1d0
    uint8_t pad1d4[0x4];
    BSNavmesh* GoalTriLocation_pNavMesh; // +0x1d8
    unsigned short GoalTriLocation_usTriangle; // +0x1e0
    uint8_t pad1e2[0x6];
    float GoalTriLocation_Location_x; // +0x1e8
    float GoalTriLocation_Location_y; // +0x1ec
    float GoalTriLocation_Location_z; // +0x1f0
    uint8_t pad1f4[0x4];
    void* rPreferredRayCast; // +0x1f8
    void* rRayValidator; // +0x200
    void* rNodeGenerator; // +0x208
    void* rTriangles; // +0x210
    void* rEdges; // +0x218
    void* rBadNodes; // +0x220
    ScrapHeap* LeftPOVs_pScrapHeap; // +0x228
    void* LeftPOVs_pBuffer; // +0x230
    int LeftPOVs_uiAllocSize; // +0x238
    uint8_t pad23c[0x4];
    unsigned char m240; // +0x240
    uint8_t pad241[0x7];
    ScrapHeap* RightPOVs_pScrapHeap; // +0x248
    void* RightPOVs_pBuffer; // +0x250
    int RightPOVs_uiAllocSize; // +0x258
    uint8_t pad25c[0x4];
    unsigned char m260; // +0x260
    uint8_t pad261[0x7];
    ScrapHeap* AvoidNodePOVs_pScrapHeap; // +0x268
    void* AvoidNodePOVs_pBuffer; // +0x270
    int AvoidNodePOVs_uiAllocSize; // +0x278
    uint8_t pad27c[0x4];
    unsigned char m280; // +0x280
    uint8_t pad281[0x7];
    ScrapHeap* StartEdgeHelperPOVs_pScrapHeap; // +0x288
    void* StartEdgeHelperPOVs_pBuffer; // +0x290
    int StartEdgeHelperPOVs_uiAllocSize; // +0x298
    uint8_t pad29c[0x4];
    unsigned char m2a0; // +0x2a0
    uint8_t pad2a1[0x7];
    ScrapHeap* GoalEdgeHelperPOVs_pScrapHeap; // +0x2a8
    void* GoalEdgeHelperPOVs_pBuffer; // +0x2b0
    int GoalEdgeHelperPOVs_uiAllocSize; // +0x2b8
    uint8_t pad2bc[0x4];
    unsigned char m2c0; // +0x2c0
    uint8_t pad2c1[0x7];
    ScrapHeap* AvoidNodeHelpers_pScrapHeap; // +0x2c8
    void* AvoidNodeHelpers_pBuffer; // +0x2d0
    int AvoidNodeHelpers_uiAllocSize; // +0x2d8
    uint8_t pad2dc[0x4];
    unsigned char m2e0; // +0x2e0
    uint8_t pad2e1[0x7];
    BSPathSmootherPOV* pStartPov; // +0x2e8
    BSPathSmootherPOV* pGoalPov; // +0x2f0
    IPathSmootherTracker* pTracker; // +0x2f8
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern unsigned char BSPathSmootherPOVSearch_vftable[];
void BSTArrayBase_ctor(void*);
void AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_ctor(void*, void*, void*, void*);

void* BSPathSmootherPOVSearch_ctor(BSPathSmootherPOVSearch* apArg1, void* arRequest, void* arBadNodes, void* arTriSolution, void* arLinks, void* arPreferredRayCast, void* arRayValidator, void* arNodeGenerator)
{
    AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_ctor(apArg1, arRequest, arBadNodes, arTriSolution);
    apArg1->rRequest = arRequest;
    apArg1->m0 = BSPathSmootherPOVSearch_vftable;
    apArg1->StartTriLocation_pNavMesh = 0;
    apArg1->StartTriLocation_usTriangle = 0xffff;
    apArg1->StartTriLocation_Location_x = NiPoint3_ZERO;
    apArg1->StartTriLocation_Location_y = NiPoint3_ZERO_y;
    (&apArg1->StartTriLocation_Location_z)[0] = NiPoint3_ZERO_z;
    apArg1->GoalTriLocation_usTriangle = 0xffff;
    apArg1->GoalTriLocation_pNavMesh = 0;
    apArg1->GoalTriLocation_Location_x = NiPoint3_ZERO;
    apArg1->GoalTriLocation_Location_y = NiPoint3_ZERO_y;
    (&apArg1->GoalTriLocation_Location_z)[0] = NiPoint3_ZERO_z;
    apArg1->rPreferredRayCast = arPreferredRayCast;
    apArg1->rTriangles = arTriSolution;
    apArg1->rRayValidator = arRayValidator;
    apArg1->rBadNodes = arBadNodes;
    apArg1->rNodeGenerator = arNodeGenerator;
    (&apArg1->rEdges)[0] = arLinks;
    apArg1->LeftPOVs_pScrapHeap = 0;
    apArg1->LeftPOVs_pBuffer = 0;
    apArg1->LeftPOVs_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m240);
    apArg1->RightPOVs_pScrapHeap = 0;
    apArg1->RightPOVs_pBuffer = 0;
    apArg1->RightPOVs_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m260);
    apArg1->AvoidNodePOVs_pScrapHeap = 0;
    apArg1->AvoidNodePOVs_pBuffer = 0;
    apArg1->AvoidNodePOVs_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m280);
    apArg1->StartEdgeHelperPOVs_pScrapHeap = 0;
    apArg1->StartEdgeHelperPOVs_pBuffer = 0;
    apArg1->StartEdgeHelperPOVs_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m2a0);
    apArg1->GoalEdgeHelperPOVs_pScrapHeap = 0;
    apArg1->GoalEdgeHelperPOVs_pBuffer = 0;
    apArg1->GoalEdgeHelperPOVs_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m2c0);
    apArg1->AvoidNodeHelpers_pScrapHeap = 0;
    apArg1->AvoidNodeHelpers_pBuffer = 0;
    apArg1->AvoidNodeHelpers_uiAllocSize = 0;
    BSTArrayBase_ctor(&apArg1->m2e0);
    apArg1->pStartPov = 0;
    apArg1->pGoalPov = 0;
    apArg1->pTracker = 0;
    return apArg1;
}
}   // namespace ns_BSPathSmootherPOVSearch_ctor

// @f4 0x1424cce60  bspathfinding/BSPathSmootherPOV.cpp:1021
namespace ns_BSPathSmootherPOVSearch_GetNodeConnections {
// src: PC_PDB_2019 0x1424cce60

struct BSPathSmootherPOV
{
    int32_t eType;   // 0x00
};


struct BSPathSmootherPOVNode
{
    BSPathSmootherPOV* rPOV;   // 0x00
    char unk08[8];             // 0x08
};

template <class Node, class Link>
class AStarNode
{
public:
    float fCost;        // 0x00
    float fHeuristic;   // 0x04
    Node NodeData;      // 0x08
};

template <class T>
class BSScrapArray
{
public:
    T* pScrapHeap;             // 0x00
    uint32_t size;       // 0x08
    uint32_t capacity;   // 0x0c
    char unk10[16];      // 0x10
};

template <class T, int N>
class BSTSmallArray
{
public:
    T* data;
    uint32_t size;
    uint32_t capacity;
    T inlineData[N];
};

class BSPathSmootherPOVSearch
{
public:
    virtual bool GetNodeConnections(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                    BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes);

private:
    bool CheckAndAddNodeConnection(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                   const BSPathSmootherPOV& aPov,
                                   BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes);
    void CheckAndAddNodeConnections(const BSScrapArray<BSPathSmootherPOV*>& aPovs,
                                    const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                    BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes);

    char unk08[0x220];                                            // 0x08
    BSScrapArray<BSPathSmootherPOV*> LeftPOVs;                    // 0x228
    BSScrapArray<BSPathSmootherPOV*> RightPOVs;                   // 0x248
    BSScrapArray<BSPathSmootherPOV*> AvoidNodePOVs;               // 0x268
    BSScrapArray<BSPathSmootherPOV*> StartEdgeHelperPOVs;         // 0x288
    BSScrapArray<BSPathSmootherPOV*> GoalEdgeHelperPOVs;          // 0x2a8
    BSScrapArray<BSPathSmootherPOV*> AvoidNodeHelpers;            // 0x2c8
    char unk2e8[8];                                               // 0x2e8
    BSPathSmootherPOV* pGoalPov;                                  // 0x2f0
};

bool BSPathSmootherPOVSearch::GetNodeConnections(const AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode,
                                                 BSTSmallArray<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*, 12>& arRetNodes)
{
    CheckAndAddNodeConnection(apNode, *pGoalPov, arRetNodes);

    int32_t ePovType = apNode->NodeData.rPOV->eType;
    if (ePovType == 0)
    {
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
    }
    else if (ePovType == 1)
    {
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
    }
    else if (ePovType == 2)
    {
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(StartEdgeHelperPOVs, apNode, arRetNodes);
    }
    else
    {
        CheckAndAddNodeConnections(RightPOVs, apNode, arRetNodes);
        CheckAndAddNodeConnections(LeftPOVs, apNode, arRetNodes);
    }

    CheckAndAddNodeConnections(AvoidNodePOVs, apNode, arRetNodes);
    CheckAndAddNodeConnections(GoalEdgeHelperPOVs, apNode, arRetNodes);
    CheckAndAddNodeConnections(AvoidNodeHelpers, apNode, arRetNodes);
    return true;
}
}   // namespace ns_BSPathSmootherPOVSearch_GetNodeConnections

// @f4 0x1424ccf70  bspathfinding/BSPathSmootherPOV.cpp:1298
namespace ns_BSPathSmootherPOVSearch_IsGoalNode {
class BSPathSmootherPOVSearch;

// src: RTTI (slot 2 of BSPathSmootherPOVSearch's vtable). Answers whether the state
// record the argument points to (its pointer at +0x8) has the value 3 in its first field.
bool BSPathSmootherPOVSearch_IsGoalNode(BSPathSmootherPOVSearch* object, layout::AStarNode_BSPathSmootherPOVNode* apNode)
{
    return apNode->NodeData.rPOV->eType == 3;
}
}   // namespace ns_BSPathSmootherPOVSearch_IsGoalNode

// @f4 0x1424ccf90  bspathfinding/BSPathSmootherPOV.cpp:168
namespace ns_BSPathSmootherPOVSearch_BuildPOVList {
class BSPathSmootherPOVSearch;
void BSPathSmootherPOVSearch_AddStartPOV(void*);
void BSPathSmootherPOVSearch_AddPOVsFromTrianglePath(void*);
void BSPathSmootherPOVSearch_AddPOVsFromAvoidNodes(void*);
void BSPathSmootherPOVSearch_AddPOVsFromStaticAvoidNodes(void*);
void BSPathSmootherPOVSearch_AddGoalPOV(void*);
void BSPathSmootherPOVSearch_AddGoalPOVsForGoalsOnNavMeshEdge(void*);

void BSPathSmootherPOVSearch_BuildPOVList(BSPathSmootherPOVSearch* apArg1)
{
    BSPathSmootherPOVSearch_AddStartPOV(apArg1);
    BSPathSmootherPOVSearch_AddPOVsFromTrianglePath(apArg1);
    BSPathSmootherPOVSearch_AddGoalPOV(apArg1);
    BSPathSmootherPOVSearch_AddPOVsFromAvoidNodes(apArg1);
    BSPathSmootherPOVSearch_AddPOVsFromStaticAvoidNodes(apArg1);
    BSPathSmootherPOVSearch_AddGoalPOVsForGoalsOnNavMeshEdge(apArg1);
}
}   // namespace ns_BSPathSmootherPOVSearch_BuildPOVList

// @f4 0x1424ccfe0  bspathfinding/BSPathSmootherPOV.cpp:180
namespace ns_BSPathSmootherPOVSearch_ClearPOVList {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator(uint64_t, uint8_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
uint64_t MemoryManager_GetThreadScrapHeap(uint64_t);
void ScrapHeap_Deallocate(uint64_t, uint64_t);

void BSPathSmootherPOVSearch_ClearPOVList(int64_t self)

{
  uint64_t value1;
  uint64_t threadScrapHeap;

  ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator((uint64_t)(self + 0x228),(uint8_t)(1));
  ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator((uint64_t)(self + 0x248),(uint8_t)(1));
  ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator((uint64_t)(self + 0x268),(uint8_t)(1));
  ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator((uint64_t)(self + 0x288),(uint8_t)(1));
  ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator((uint64_t)(self + 0x2a8),(uint8_t)(1));
  ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator((uint64_t)(self + 0x2c8),(uint8_t)(1));
  value1 = *(uint64_t *)&((fields::BSPathSmootherPOVSearch *)self)->pStartPov;
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  threadScrapHeap = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)));
  ScrapHeap_Deallocate((uint64_t)(threadScrapHeap),(uint64_t)(value1));
  value1 = *(uint64_t *)&((fields::BSPathSmootherPOVSearch *)self)->pGoalPov;
  *(uint64_t *)&((fields::BSPathSmootherPOVSearch *)self)->pStartPov = 0;
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
  }
  threadScrapHeap = MemoryManager_GetThreadScrapHeap((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)));
  ScrapHeap_Deallocate((uint64_t)(threadScrapHeap),(uint64_t)(value1));
  *(uint64_t *)&((fields::BSPathSmootherPOVSearch *)self)->pGoalPov = 0;
  return;
}
}   // namespace ns_BSPathSmootherPOVSearch_ClearPOVList

// @f4 0x1424cd0e0  bspathfinding/BSPathSmootherPOV.cpp:197
namespace ns_BSPathSmootherPOVSearch_AddStartPOV {
struct Object;
struct BSPathSmootherPOVSearch;
struct BSPathSmootherPOV;
struct IPathSmootherTracker;

struct Object
{
    unsigned int m0; // +0x0
    float m4; // +0x4
    float m8; // +0x8
    float mc; // +0xc
    int m10; // +0x10
    uint8_t pad14[0x1c];
    int m30; // +0x30
    uint8_t pad34[0x4];
    void* m38; // +0x38
};

struct BSPathSmootherPOVSearch
{
    uint8_t pad0[0x1c8];
    int StartTriLocation_Location_x; // +0x1c8
    int StartTriLocation_Location_y; // +0x1cc
    int StartTriLocation_Location_z; // +0x1d0
    uint8_t pad1d4[0x114];
    BSPathSmootherPOV* pStartPov; // +0x2e8
    uint8_t pad2f0[0x8];
    IPathSmootherTracker* pTracker; // +0x2f8
    void AddStartPOV();
};

struct BSPathSmootherPOV
{
    uint8_t pad0[0x4];
    int SphereData_Center_x; // +0x4
    int SphereData_Center_y; // +0x8
    int SphereData_Center_z; // +0xc
    int SphereData_fRadius; // +0x10
};

struct IPathSmootherTracker
{
    virtual void vf0();
    virtual void* AddPOV(void*);
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void* MemoryManager_UpdateInitState(void*, void*);
Object* ScrapHeap_Allocate(void*, int, int);

void BSPathSmootherPOVSearch::AddStartPOV()
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result2 = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    Object* result3 = (Object*)(ScrapHeap_Allocate(result2, 0x40, 0x40 - 0x38));
    Object* value4;
    if (result3 != 0)
    {
        result3->m0 = 0xffffffff;
        result3->m4 = NiPoint3_ZERO;
        result3->m8 = NiPoint3_ZERO_y;
        (&result3->mc)[0] = NiPoint3_ZERO_z;
        result3->m10 = 0;
        result3->m30 = 0x3f800000;
        result3->m38 = 0;
        value4 = result3;
    }
    else
    {
        value4 = 0;
    }
    pStartPov = (BSPathSmootherPOV*)value4;
    value4->m0 = 2;
    BSPathSmootherPOV* value5 = pStartPov;
    pStartPov->SphereData_Center_x = StartTriLocation_Location_x;
    value5->SphereData_Center_y = StartTriLocation_Location_y;
    value5->SphereData_Center_z = StartTriLocation_Location_z;
    pStartPov->SphereData_fRadius = 0;
    if (pTracker != 0)
    {
        pTracker->AddPOV(&pStartPov->SphereData_Center_x); return;
    }
}
}   // namespace ns_BSPathSmootherPOVSearch_AddStartPOV

// @f4 0x1424ce500  bspathfinding/BSPathSmootherPOV.cpp:212
namespace ns_BSPathSmootherPOVSearch_AddGoalPOV {
extern char     MemoryManager_Instance_cbuffer[];  // MemoryManager instance
extern uint32_t MemoryManager_Instance_uiinitFence;    // MemoryManager init state

class ScrapHeap
{
public:
	void* Allocate(size_t aSize, size_t aAlignment) throw();
};

class MemoryManager
{
public:
	static MemoryManager& GetSingleton() throw()
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
	}
	ScrapHeap* GetThreadScrapHeap() throw();

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state) throw();
};

class NiPoint3
{
public:
	NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
	float x, y, z;
};

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

struct BSPathSmootherPOV
{
	BSPathSmootherPOV() : eType(0xFFFFFFFF), SphereData_Center(NiPoint3_ZERO), SphereData_fRadius(0), fCostFactor(1.0f), pAvoidNode(0) {}

	static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(aSize, 8); }
	static void operator delete(void*) {}

	uint32_t eType;        // 00
	NiPoint3 SphereData_Center;     // 04
	uint32_t SphereData_fRadius;        // 10
	uint8_t unk14[0x1C];   // 14
	float fCostFactor;         // 30
	uint32_t pad34;        // 34
	BSPathSmootherPOV* pAvoidNode;         // 38
};

class IPathSmootherTracker
{
public:
	virtual void Unk00();
	virtual void AddPOV(const NiPoint3& arPosition);  // 08
};

class BSPathSmootherPOVSearch
{
public:
	void AddGoalPOV();

	uint8_t unk000[0x1E8];
	NiPoint3 GoalTriLocation_Location;                        // 1E8
	uint8_t unk1F4[0xFC];
	BSPathSmootherPOV* pGoalPov;                  // 2F0
	IPathSmootherTracker* pTracker;   // 2F8
};

// src: PC_PDB_2019 0x1424ce500
void BSPathSmootherPOVSearch::AddGoalPOV()
{
	pGoalPov = new BSPathSmootherPOV();
	pGoalPov->eType = ::BSPathSmootherPOV::POV_TYPE_GOAL;
	pGoalPov->SphereData_Center = GoalTriLocation_Location;
	pGoalPov->SphereData_fRadius = 0;
	if (pTracker)
		pTracker->AddPOV(pGoalPov->SphereData_Center);
}
}   // namespace ns_BSPathSmootherPOVSearch_AddGoalPOV

// @f4 0x1424cf300  bspathfinding/BSPathSmootherPOV.cpp:963
namespace ns_BSPathSmootherPOVSearch_CreatePathingNodes {
struct AngleSinCos {
    AngleSinCos(const AngleSinCos& angle) : fCos(angle.fCos), fSin(angle.fSin) {}

    float fCos;
    float fSin;
};

enum ANGLE_DIRECTION : int {};

struct AngleSinCosArc {
    // Body of the kept constructor at 0x1424d3940.
    AngleSinCosArc(const AngleSinCos& start, const AngleSinCos& end, ANGLE_DIRECTION dir)
        : Start(start), End(end), Dir(dir) {}

    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;
};







struct BSPathSmootherPOVNode {
    const BSPathSmootherPOV& uiUnknown00;  // meaning unknown
    ANGLE_DIRECTION uiUnknown08;  // meaning unknown
};

struct BSPathSmootherPOVLink {
    AngleSinCos uiUnknown00;  // meaning unknown
    AngleSinCos uiUnknown08;  // meaning unknown
    BSFastNavmeshEdgeLocation uiUnknown10;  // meaning unknown
    BSFastNavmeshEdgeLocation uiUnknown38;  // meaning unknown
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }
};

struct IPathingNodeGenerator {
    virtual ~IPathingNodeGenerator();
    virtual bool AddPathingNode(const BSFastNavmeshEdgeLocation&, const NiPoint3&);
    virtual bool GenerateNodesForArc(const AngleSinCosArc&, const BSPathSmootherPOV&,
                                     const BSFastNavmeshEdgeLocation&, const BSFastNavmeshEdgeLocation&) = 0;
    virtual bool GenerateNodesForSegment(const BSFastNavmeshEdgeLocation&, const BSFastNavmeshEdgeLocation&) = 0;
};


template<class T, class Alloc, unsigned PageSize>
class BSTObjectArena : public Alloc {
    struct Page;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned Size;
};

template<class N, class E, unsigned Count>
class AStarNodeHeap : public BSTObjectArena<AStarNode<N, E>, BSTObjectArenaHeapAlloc, Count> {};

template<class K, class V, class Entry, class Alloc, unsigned Bytes, unsigned Flags>
class BSTBTreePolicy : public Alloc {
    struct Node;
    uint32_t uiUnknown00;  // meaning unknown
    uint32_t uiUnknown04;  // meaning unknown
    Node* uiUnknown08;  // meaning unknown
    Node* uiUnknown10;  // meaning unknown
};

template<class K, class V, class Table>
struct BSTHashMapTraits { typedef Table table_type; };

template<class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type {};

template<class K, class V, class Entry, class Alloc, unsigned Bytes, unsigned Flags>
class BSTBTree : public BSTHashMapBase<BSTHashMapTraits<K, V,
    BSTBTreePolicy<K, V, Entry, Alloc, Bytes, Flags> > > {};

template<class N, class E>
class AStarQueue {
    float uiUnknown00;  // meaning unknown
    AStarNode<N, E>* uiUnknown08[20];  // meaning unknown; queue buckets
};


template<int Bytes>
class BSTSmallArrayHeapAllocator {
    uint32_t uiUnknown00;  // meaning unknown
    union {
        void* uiUnknown08;  // meaning unknown
        unsigned char ExtendedBuffer[Bytes];  // Inline element storage used when the array has no heap allocation.
    };
};

template<class T, unsigned Capacity>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * Capacity> > {};


template<class N, class E, int Connections>
class AStarSearch : public AStarSearchBase {
    typedef AStarNode<N, E> Node;
    struct MapEntry;
    AStarNodeHeap<N, E, 512> NodeHeap;
    BSTBTree<uint64_t, Node*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarNodeMap;
    AStarQueue<N, E> SearchQueue;
    Node* pBestNodeSoFar;
    Node* pLastSearchedNode;
    Node* pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    BSTSmallArray<Node*, Connections> ConnectedNodes;
    bool bIsRunningInTasklet;

public:
    virtual ~AStarSearch();
};


class BSPathSmootherPOVSearch : public AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12> {
    void CreatePathingNodes(const BSScrapArray<BSPathSmootherPOVNode>& arNodes,
                            const BSScrapArray<BSPathSmootherPOVLink>& arLinks);

    BSPathingRequest& rRequest;
    BSFastNavmeshTriLocation StartTriLocation;
    BSFastNavmeshTriLocation GoalTriLocation;
    IPathSmootherRayCast& rPreferredRayCast;
    ISmoothingRayValidator& rRayValidator;
    IPathingNodeGenerator& rNodeGenerator;
};

// src: PC_PDB_2019 0x1424cf300
void BSPathSmootherPOVSearch::CreatePathingNodes(const BSScrapArray<BSPathSmootherPOVNode>& arNodes,
                                               const BSScrapArray<BSPathSmootherPOVLink>& arLinks)
{
    rNodeGenerator.AddPathingNode(arLinks[0].uiUnknown10, NiPoint3::ZERO);
    rNodeGenerator.GenerateNodesForSegment(arLinks[0].uiUnknown10, arLinks[0].uiUnknown38);
    if (arLinks.size - 1) {
        uint32_t linkIndex = 1;
        do {
            const BSPathSmootherPOVNode& node = arNodes[linkIndex];
            AngleSinCosArc arc(arLinks[linkIndex - 1].uiUnknown08, (*(const BSPathSmootherPOVLink*)(linkIndex * sizeof(BSPathSmootherPOVLink) + (uintptr_t)arLinks.data)).uiUnknown00, node.uiUnknown08);
            const BSPathSmootherPOVLink* links = &arLinks[0];
            rNodeGenerator.GenerateNodesForArc(arc, node.uiUnknown00, links[linkIndex - 1].uiUnknown38, links[linkIndex].uiUnknown10);
            rNodeGenerator.GenerateNodesForSegment(links[linkIndex].uiUnknown10, links[linkIndex].uiUnknown38);
            ++linkIndex;
        } while (linkIndex - 1 < arLinks.size - 1);
    }
    rNodeGenerator.AddPathingNode(arLinks[arLinks.size - 1].uiUnknown38, NiPoint3::ZERO);
}
}   // namespace ns_BSPathSmootherPOVSearch_CreatePathingNodes

// @f4 0x1424cf490  bspathfinding/BSPathSmootherPOV.cpp:1532
namespace NavEdges {
struct Point {
    float x, y, z;
    Point() {}
    float distanceSquared(const Point& p) const {
        float dx = x - p.x, dy = y - p.y, dz = z - p.z;
        return dx * dx + dy * dy + dz * dz;
    }
};
struct Mesh {
    bool BSNavmesh_GetEdgeVertices_NiPoint3(unsigned short triangle, int edge, Point& first, Point& second) const;
};
struct Edge {
    Mesh* mesh;
    unsigned short triangle;
    unsigned short flags;
    unsigned adjacency;
    int side;
    unsigned state;
    bool operator==(const Edge& other) const {
        return mesh == other.mesh && triangle == other.triangle && side == other.side;
    }
};
struct EdgeList {
    void* allocator;
    Edge* data;
    unsigned capacity, allocationState, count;
    void BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(const Edge& edge);
    void AddUnique_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator(const Edge& edge);
    void addUnique(const Edge& edge) {
        int index = -1;
        unsigned size = count;
        for (unsigned i = 0; i < size && index == -1; ++i)
            if (data[i] == edge)
                index = i;
        if (index == -1)
            BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_Add_NavMeshSearchClosePoint(edge);
    }
};
struct Obstacle {
    unsigned eType;
    Point SphereData_Center;
    float SphereData_fRadius;
};
struct Agent {
    char movement[0xc0];
    float ActorAttributes_fRadius;
};
struct Query {
    char searchState[0x1b0];
    Agent* rRequest;
    char pathState[0x60];
    EdgeList* rEdges;
    EdgeList* rBadNodes;
    char obstacleState[0x48];
    Obstacle** AvoidNodePOVs_pBuffer;
    unsigned AvoidNodePOVs_uiAllocSize, allocationState, AvoidNodePOVs_iSize;
};
bool BSPathSmootherPOVSearch_AddIntersectingPOVsAsBadNodes(Query* query) {
    bool selected = false;
    float diameter = query->rRequest->ActorAttributes_fRadius * 2.0f;
    float limit = diameter * diameter;
    for (unsigned i = 0; i < query->rEdges->count; ++i) {
        Point a, b;
        query->rEdges->data[i].mesh->BSNavmesh_GetEdgeVertices_NiPoint3(
            query->rEdges->data[i].triangle, query->rEdges->data[i].side, a, b);
        if (!(a.distanceSquared(b) >= limit)) {
            query->rBadNodes->addUnique(query->rEdges->data[i]);
            selected = true;
        } else {
            bool inside = false;
            for (unsigned j = 0; !inside && j < query->AvoidNodePOVs_iSize; ++j) {
                const Obstacle* ppov = query->AvoidNodePOVs_pBuffer[j];
                if (ppov->eType == 5) {
                    float reach = query->rRequest->ActorAttributes_fRadius + ppov->SphereData_fRadius;
                    float radiusSquared = reach * reach;
                    if (!(a.distanceSquared(ppov->SphereData_Center) >= radiusSquared) &&
                        !(b.distanceSquared(ppov->SphereData_Center) >= radiusSquared)) {
                        query->rBadNodes->AddUnique_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator(query->rEdges->data[i]);
                        selected = true;
                        inside = true;
                    }
                }
            }
        }
    }
    return selected;
}
}

// @f4 0x1424cff50  bspathfinding/BSPathSmootherPOV.cpp:1003
void BSPathSmootherPOVSearch_CheckAndAddNodeConnection(uint64_t, uint64_t, uint64_t, uint64_t);

void BSPathSmootherPOVSearch_CheckAndAddNodeConnections(uint64_t self,int64_t arArray,int64_t apNode,uint64_t arRetNodes)

{

  int64_t value1;

  int64_t index;

  uint64_t value3;

  if (*(uint32_t *)(arArray + 0x18) != 0) {

    value3 = (uint64_t)*(uint32_t *)(arArray + 0x18);

    index = 0;

    do {

      value1 = *(int64_t *)(index + *(int64_t *)(arArray + 8));

      if ((value1 != 0) && (value1 != *(int64_t *)(apNode + 8))) {

        BSPathSmootherPOVSearch_CheckAndAddNodeConnection((uint64_t)(self),(uint64_t)(apNode),(uint64_t)(value1),(uint64_t)(arRetNodes));

      }

      index = index + 8;

      value3 = value3 - 1;

    } while (value3 != 0);

  }

  return;

}

// @f4 0x1424d1540  bspathfinding/BSPathSmootherPOV.cpp:1089
namespace ns_FindValidTangents {
// src: PC_PDB_2019, direction argument to ComputeTangentPoints
enum ANGLE_DIRECTION
{
    AD_CCW,
    AD_CW
};


// src: PC_PDB_2019, sine and cosine components of a planar angle
struct AngleSinCos
{
    float fCos;
    float fSin;

    // src: reasoned from the sine and cosine of the angle
    void Set(float newSine, float newCosine)
    {
        fCos = newSine;
        fSin = newCosine;
    }
};

// src: PC_PDB_2019, fields used for tangent selection
struct BSPathSmootherPOV
{
    enum POV_TYPE
    {
        kStartCorner = 8,
        kGoalPortal = 9
    };

    // src: reasoned from the point types requiring an entry turn test
    bool IsCircle() const
    {
        return eType == ::BSPathSmootherPOV::POV_TYPE_LEFT_VERTEX || eType == ::BSPathSmootherPOV::POV_TYPE_RIGHT_VERTEX;
    }

    // src: reasoned from the direct corner traversal
    bool IsCorner() const
    {
        return eType == ::BSPathSmootherPOV::POV_TYPE_START;
    }

    POV_TYPE eType;
    Sphere SphereData;
};

// src: PC_PDB_2019
struct BSPathSmootherPOVNode
{
    const BSPathSmootherPOV& rPOV;
    ANGLE_DIRECTION eDir;
};

// src: PC_PDB_2019, angular fields of a link
struct BSPathSmootherPOVLink
{
    AngleSinCos ExitAngle;
    AngleSinCos EntryAngle;
};

// src: PC_PDB_2019 0x1424c8ce0
class BSNavmeshMath
{
public:
    // src: reasoned from the tangent directions, angles, and side indices
    struct CCTResult
    {
        unsigned int side;
        float directionX;
        float directionY;
        AngleSinCos angle;
    };

    struct CCTResults
    {
        unsigned int eType;
        CCTResult Results[2];
    };

    static int ComputeTangentPoints(const Sphere& from, const Sphere& to, ANGLE_DIRECTION direction, CCTResults& results);
};

extern const AngleSinCos AngleSinCos_AngleSinCosPI2;

namespace
{
    // src: PC_PDB_2019, output layout of FindValidTangents
    struct BSPathSmootherPOVTangent
    {
        float directionX;
        float directionY;
        AngleSinCos angle;
        unsigned int side;

        // src: reasoned from the start direction of the traversal
        void SetDirection(float x, float y)
        {
            directionX = x;
            directionY = y;
        }
    };

    // src: reasoned from the sine and cosine of the relative turn
    inline unsigned int GetTurnQuadrant(float directionX, float directionY, float sine, float cosine,
        ANGLE_DIRECTION direction)
    {
        float dot = directionX * sine + directionY * cosine;
        float cross = directionY * sine - directionX * cosine;
        unsigned int quadrant = 0;
        if (!(cross >= 0.0f))
            quadrant = 3;
        if (!(dot >= 0.0f))
            quadrant ^= 1;
        if (direction == AD_CW)
            quadrant -= 2;
        return quadrant;
    }

    // src: PC_PDB_2019 0x1424d1540
    unsigned int FindValidTangents(const BSPathSmootherPOVNode& arParentPOVNode,
        const BSPathSmootherPOVLink& arParentPOVLink, const BSPathSmootherPOV& arThisPOV,
        BSPathSmootherPOVTangent* const apOutTraversals)
    {
        unsigned int iretCount = 0;
        if ((arParentPOVNode.rPOV.IsCorner() ||
                arParentPOVNode.rPOV.eType == BSPathSmootherPOV::kStartCorner) &&
            (arThisPOV.eType == ::BSPathSmootherPOV::POV_TYPE_GOAL ||
                arThisPOV.eType == BSPathSmootherPOV::kGoalPortal))
        {
            iretCount = 1;
            apOutTraversals[0].SetDirection(0.0f, 1.0f);
            apOutTraversals[0].angle.fCos = 0.0f;
            apOutTraversals[0].angle.fSin = 1.0f;
            apOutTraversals[0].side = 0;
        }
        else
        {
            BSNavmeshMath::CCTResults tangentResults;
            unsigned int uiValidSideCount = BSNavmeshMath::ComputeTangentPoints(
                arParentPOVNode.rPOV.SphereData, arThisPOV.SphereData, arParentPOVNode.eDir, tangentResults);
            for (const BSNavmeshMath::CCTResult* tangent = tangentResults.Results; uiValidSideCount >= 1; ++tangent, --uiValidSideCount)
            {
                const AngleSinCos& entry = arParentPOVNode.rPOV.IsCorner()
                    ? AngleSinCos_AngleSinCosPI2
                    : arParentPOVLink.EntryAngle;
                float sine = entry.fCos;
                float cosine = entry.fSin;
                float directionX = tangent->directionX;
                float directionY = tangent->directionY;

                if (!arParentPOVNode.rPOV.IsCircle() ||
                    GetTurnQuadrant(directionX, directionY, sine, cosine, arParentPOVNode.eDir) <= 1)
                {
                    BSPathSmootherPOVTangent& out = apOutTraversals[iretCount++];
                    out.SetDirection(directionX, directionY);
                    out.angle.Set(tangent->angle.fCos, tangent->angle.fSin);
                    out.side = tangent->side;
                }
            }
        }
        return iretCount;
    }
}
}   // namespace ns_FindValidTangents

// @f4 0x1424d1800  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator {
// src: PC_PDB_2019 0x1424d1800
class BSScrapArrayAllocator { };

struct BSFastNavmeshTriHandle {
    uint64_t surfaceId;
    uint16_t vertexIndex;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdgeIndex;
};

template <class T, class Allocator>
struct BSTArray : Allocator {
    void* pScrapHeap;
    T* pBuffer;
    uint32_t uiAllocSize;
    uint32_t pad;
    BSTArrayBase entries;

    unsigned int Add(const T& value);
};

// Real name: AddUnique<BSFastNavmeshEdgeHandle,BSScrapArrayAllocator>
// src: PC_PDB_2019 0x1424d1800
unsigned int AddUnique_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator(BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& arArray,
                           BSFastNavmeshEdgeHandle const& arValue) {
    unsigned int index = 0xFFFFFFFF;
    unsigned int count = arArray.entries.size;
    for (unsigned int i = 0; i < count && index == 0xFFFFFFFF; ++i) {
        if (arArray.pBuffer[i].surfaceId == arValue.surfaceId &&
            arArray.pBuffer[i].vertexIndex == arValue.vertexIndex &&
            arArray.pBuffer[i].iEdgeIndex == arValue.iEdgeIndex)
            index = i;
    }
    unsigned int result = index;
    if (result == 0xFFFFFFFF)
        result = arArray.Add(arValue);
    return result;
}
}   // namespace ns_AddUnique_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator

// @f4 0x1424d1880  bscore/BSTObjectArena.h:169
namespace ns_BSTObjectArena_Allocate_BSPathSmootherPOVNode {
struct BSPathSmootherPOV
{
    unsigned __int64 unk00;
};

enum ANGLE_DIRECTION
{
    AD_CCW = 0
};

struct BSPathSmootherPOVNode
{
    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& arOther)
        : rPOV(arOther.rPOV)
        , eDir(arOther.eDir)
    {
    }

    const BSPathSmootherPOV& rPOV;
    ANGLE_DIRECTION eDir;
};

struct BSPathSmootherPOVLink
{
    unsigned __int64 unk00[12];
};

template <class Node, class Link>
class AStarNode
{
public:
    AStarNode(const Node& arNodeData)
        : fCost(0.0f)
        , fHeuristic(0.0f)
        , NodeData(arNodeData)
        , iKey(0)
        , pParentAStarNode(nullptr)
        , ppPrevNode(nullptr)
        , pNextNode(nullptr)
    {
    }

    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class Alloc, unsigned int Capacity>
class BSTObjectArena : public Alloc
{
private:
    struct Page
    {
        Page* pNext;
        unsigned __int64 unk08;
    };

    void* Reserve();

public:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    template <class U>
    T* Allocate(const U& arU0);
};

// src: PC_PDB_2019 0x1424d1880
template <class T, class Alloc, unsigned int Capacity>
template <class U>
T* BSTObjectArena<T, Alloc, Capacity>::Allocate(const U& arU0)
{
    return new (Reserve()) T(arU0);
}

template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*
BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::Allocate<BSPathSmootherPOVNode>(const BSPathSmootherPOVNode& arU0);
}   // namespace ns_BSTObjectArena_Allocate_BSPathSmootherPOVNode

// @f4 0x1424d1960  bscore/bstarrayalg.inl:49
namespace ns_ArrayPartitionRecursive_AngleSinCosArc {
class ScrapHeap;

enum ANGLE_DIRECTION : int;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

extern void BSTArrayInternal_SwapElements(void* apBuffer1, void* apBuffer2, void* apBufferTemp, unsigned int aiElemSize);

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T, A>&, const F&, unsigned, unsigned);

typedef int ArcOrder(const AngleSinCosArc&, const AngleSinCosArc&);

template <>
// src: PC_PDB_2019 0x1424d1960
unsigned ArrayPartitionRecursive<AngleSinCosArc, ArcOrder, BSScrapArrayAllocator>(BSTArray<AngleSinCosArc, BSScrapArrayAllocator>& arArray,
                                 ArcOrder& arFunctor, unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const AngleSinCosArc& pivot = arArray[aiLowIndex];
    unsigned char temporary[sizeof(AngleSinCosArc)];
    unsigned iright = aiHighIndex;
    while (left < iright) {
        while (left < iright && arFunctor(arArray[iright], pivot) > 0)
            --iright;
        while (left < iright && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < iright)
            BSTArrayInternal_SwapElements(&arArray[left], &arArray[iright], temporary, sizeof(temporary));
    }
    BSTArrayInternal_SwapElements(&arArray[aiLowIndex], &arArray[iright], temporary, sizeof(temporary));
    return iright;
}
}   // namespace ns_ArrayPartitionRecursive_AngleSinCosArc

// @f4 0x1424d1a50  bscore/bstarrayalg.inl:75
namespace ns_ArrayQuickSortRecursive_AngleSinCosArc {
uint32_t ArrayPartitionRecursive_AngleSinCosArc(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_AngleSinCosArc(Sorter* arArray, void* arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    if (aiLowIndex < aiHighIndex) {
        do {
            uint32_t pivotPosition = ArrayPartitionRecursive_AngleSinCosArc(arArray, arFunctor, aiLowIndex, aiHighIndex);
            if (pivotPosition != 0)
                ArrayQuickSortRecursive_AngleSinCosArc(arArray, arFunctor, aiLowIndex, pivotPosition - 1);
            if (pivotPosition >= arArray->count - 1)
                break;
            aiLowIndex = pivotPosition + 1;
        } while (aiLowIndex < aiHighIndex);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_AngleSinCosArc

// @f4 0x1424d1ae0  bscore/bstarrayalg.inl:404
namespace ns_ArrayReverse_BSPathSmootherPOVLink_BSScrapArrayAllocator {
struct BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator { char pad00[0x8]; void* pBuffer; };   // the members used here

void BSTArrayInternal_SwapElements(uint64_t, uint64_t, uint64_t, uint64_t);

void ArrayReverse_BSPathSmootherPOVLink_BSScrapArrayAllocator(BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator* arArray,uint32_t auiStart,uint32_t auiEnd)

{

  uint8_t value1 [96];

  if (auiStart < auiEnd) {

    do {

      BSTArrayInternal_SwapElements((uint64_t)((uint64_t)auiStart * 0x60 + reinterpret_cast<int64_t>(arArray->pBuffer)),(uint64_t)(

                    (uint64_t)auiEnd * 0x60 + reinterpret_cast<int64_t>(arArray->pBuffer)),(uint64_t)(value1),(uint64_t)(0x60));

      auiStart = auiStart + 1;

      auiEnd = auiEnd - 1;

    } while (auiStart < auiEnd);

  }

  return;

}
}   // namespace ns_ArrayReverse_BSPathSmootherPOVLink_BSScrapArrayAllocator

// @f4 0x1424d1b50  bscore/bstarrayalg.inl:404
namespace ns_ArrayReverse_BSPathSmootherPOVNode_BSScrapArrayAllocator {
struct Entry16 {
    uint64_t unk00;
    uint64_t unk08;
};

struct EntryArray {
    BSTArrayBase base;
    BSTArrayHeapAllocator allocator;
};

void BSTArrayInternal_SwapElements(void* dest, void* src, void* temp, uint32_t size);

void ArrayReverse_BSPathSmootherPOVNode_BSScrapArrayAllocator(EntryArray* arArray, uint32_t auiStart, uint32_t auiEnd)
{
    if (auiStart >= auiEnd)
        return;

    uint32_t i = auiStart;
    uint32_t j = auiEnd;
    do {
        Entry16 temp;
        BSTArrayInternal_SwapElements(
            static_cast<char*>(arArray->allocator.data) + (uint64_t)i * 16,
            static_cast<char*>(arArray->allocator.data) + (uint64_t)j * 16,
            &temp,
            sizeof(Entry16));
        ++i;
        --j;
    } while (i < j);
}
}   // namespace ns_ArrayReverse_BSPathSmootherPOVNode_BSScrapArrayAllocator

// @f4 0x1424d1bb0  bscore/bstarrayalg.h:137
namespace ns_ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator {
// src: reasoned name unknown; kept as the placeholder.

class ScrapHeap
{
public:
    void Deallocate(void* p);
};

class MemoryManager
{
public:
    ScrapHeap* GetThreadScrapHeap();
};

extern MemoryManager MemoryManager_Instance_cbuffer;   // the engine memory manager
extern int32_t MemoryManager_Instance_uiinitFence;         // its initialisation state
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// A scrap-heap array of scrap-heap blocks.
struct BlockArray : BSScrapArrayAllocator, BSTArrayBase
{
    void** begin() { return size == 0 ? 0 : (void**)data; }
    void** end() { return size == 0 ? 0 : (void**)data + size; }

    void ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator(bool freeMemory);
};

void BlockArray::ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator(bool abFreeMemory)
{
    for (void* block : *this)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.GetThreadScrapHeap()->Deallocate(block);
    }
    if (data)
    {
        if (abFreeMemory)
            Deallocate();
        size = 0;
    }
}
}   // namespace ns_ClearArray_BSPathSmootherPOV_BSScrapArrayAllocator

// @f4 0x1424d1c80  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_BSPathSmootherPOVNode {
// Applies one removal step through the shared array helper.  src: reasoned name
extern "C" void BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(void* self, void* entry, void* arg, bool flag);

// Releases one list node through the memory manager.  src: reasoned name
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* self, void* node);

// One node of the list: the link to the next node is far into the record.
// src: reasoned name
struct ListNode
{
    uint8_t unknown000[0x540];  // 0x000
    ListNode* next;             // 0x540
};

// The object cleared here.  src: reasoned name
struct BSTBTreePolicy
{
    uint32_t uiActiveEntry;        // 0x00
    uint8_t unknown004[0x04];
    uint64_t pRoot;         // 0x08
    ListNode* pAvailNodes;        // 0x10
};

// Clears the entry and, when asked, releases every node of the list.
// src: reasoned name
void BSTBTreePolicy_ClearEachImpl_BSPathSmootherPOVNode(BSTBTreePolicy* self, void* arFunctor, bool abFreeMemory)
{
    BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(self, &self->pRoot, arFunctor, abFreeMemory);

    if (abFreeMemory) {
        ListNode* pavail = self->pAvailNodes;
        while (pavail != NULL) {
            ListNode* pcurr = pavail;
            pavail = pavail->next;
            BSTObjectArenaHeapAlloc_Deallocate(self, pcurr);
        }
    }

    self->uiActiveEntry = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSPathSmootherPOVNode

// @f4 0x1424d1ce0  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode {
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

void BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(BSTBTreePolicy* pool, BSTBTreePolicy_Node** appNode, void* arFunctor, bool abFreeMemory)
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
				BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(pool, ppcurr, arFunctor, abFreeMemory);
				++ppcurr;
			} while (--uientry);
			BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(pool, ppcurr, arFunctor, abFreeMemory);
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
}   // namespace ns_BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode

// @f4 0x1424d1e70  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_BSPathSmootherPOVLink {
class BSNavmeshInfo;
class ScrapHeap;

struct MeshTriangle {
    BSNavmeshInfo *mesh;
    unsigned short triangle;
    MeshTriangle(const MeshTriangle &src) : mesh(src.mesh), triangle(src.triangle) {}
};

struct TriangleReference {
    MeshTriangle location;
    unsigned edge;
};

struct PathPosition {
    float x;
    float y;
    float z;
    PathPosition(const PathPosition &src) : x(src.x), y(src.y), z(src.z) {}
};

struct BSFastNavmeshEdgeLocation {
    TriangleReference triangle;
    PathPosition Location;
};

struct BSPathSmootherPOVLink {
    PathPosition ExitAngle;
    unsigned EntryAngle_fSin;
    BSFastNavmeshEdgeLocation ExitLocation;
    BSFastNavmeshEdgeLocation EntryLocation;
};

struct BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator {
    ScrapHeap *pScrapHeap;
    BSPathSmootherPOVLink *pBuffer;
};

void BSTArray_ConstructItems_BSPathSmootherPOVLink(BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator *storage, unsigned int aiStartIndex, unsigned int aiCount,
                   const BSPathSmootherPOVLink &aP0) {
    BSPathSmootherPOVLink *ploc = storage->pBuffer + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) BSPathSmootherPOVLink(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSPathSmootherPOVLink

// @f4 0x1424d21e0  bscore/BSTArray.inl:1380
namespace ns_BSTArray_ConstructItems_AngleSinCosArc {
class ScrapHeap;

struct AngleSinCos {
    float fCos, fSin;
    AngleSinCos(const AngleSinCos& rhs) : fCos(rhs.fCos), fSin(rhs.fSin) {}
};
enum ANGLE_DIRECTION : int;
struct AngleSinCosArc {
    AngleSinCos Start, End;
    ANGLE_DIRECTION Dir;
    AngleSinCosArc(const AngleSinCos& start, const AngleSinCos& end, ANGLE_DIRECTION dir)
        : Start(start), End(end), Dir(dir) {}
};

template<class T, class A>
class BSTArray : public A, public BSTArrayBase {
    template<class P, class Q, class R> void ConstructItems(unsigned, unsigned, P, Q, R);
};

typedef BSTArray<AngleSinCosArc, BSScrapArrayAllocator> ArcArray;

template<> template<>
// src: PC_PDB_2019 0x1424d21e0
void ArcArray::ConstructItems(unsigned aiStartIndex, unsigned aiCount,
                              AngleSinCos aP0, AngleSinCos aP1, ANGLE_DIRECTION aP2) {
    AngleSinCosArc* ploc = static_cast<AngleSinCosArc*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++ploc)
        new (ploc) AngleSinCosArc(aP0, aP1, aP2);
}
}   // namespace ns_BSTArray_ConstructItems_AngleSinCosArc

// @f4 0x1424d2370  bscore/bstarrayalg.h:197
// An array of pointer-sized items held after an 8-byte header:
// data +8, capacity +0x10, size +0x18.
struct PtrArray {
    void* unk00;
    void** data;       // +0x08
    uint32_t capacity; // +0x10
    uint32_t pad14;
    uint32_t size;     // +0x18
    int Find_BSNavmesh_BSScrapArrayAllocator(void* const& item, uint32_t start, const ArrayEqualFunctor<BSNavmesh*,BSNavmesh*>& arFunctor) const;
};

// Returns the index of the first item equal to item at or after start, or -1.
int PtrArray::Find_BSNavmesh_BSScrapArrayAllocator(void* const& item, uint32_t start, const ArrayEqualFunctor<BSNavmesh*,BSNavmesh*>& arFunctor) const
{
    int result = -1;
    for (uint32_t i = start; i < size && result == -1; ++i) {
        if (data[i] == item)
            result = i;
    }
    return result;
}

// @f4 0x1424d23c0  bscore/bstarrayalg.h:220
struct PointerArray {
    void* pScrapHeap;
    const void** pBuffer;
    signed char pad10[8];
    uint32_t iSize;
};

int Find_BSNavmesh_BSScrapArrayAllocator_BSNavmesh(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->iSize; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->pBuffer + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}

// @f4 0x1424d2410  bscore/bstarrayalg.h:197
namespace ns_Find_BSFastNavmeshEdgeHandle_ArrayEqualFunctor_BSScrapArrayAllocator {
struct BSFastNavmeshEdgeHandle
{
    uint64_t pNavMesh;
    uint16_t usTriangle;
    uint16_t unk0a;
    uint32_t unk0c;
    uint32_t iEdgeIndex;
    uint32_t unk14;
};

struct BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator
{
    uint64_t pScrapHeap;
    BSFastNavmeshEdgeHandle* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unk14;
    uint32_t iSize;
};

uint32_t Find_BSFastNavmeshEdgeHandle_ArrayEqualFunctor_BSScrapArrayAllocator(BSTArray_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator* arArray, const BSFastNavmeshEdgeHandle* arValue, uint32_t aiStartIndex,
    const ArrayEqualFunctor<BSFastNavmeshEdgeHandle,BSFastNavmeshEdgeHandle>& arFunctor)
{
    uint32_t found = 0xFFFFFFFF;
    uint32_t index = aiStartIndex;
    while (index < arArray->iSize && found == 0xFFFFFFFF)
    {
        const BSFastNavmeshEdgeHandle* item = &arArray->pBuffer[index];
        if (item->pNavMesh == arValue->pNavMesh &&
            item->usTriangle == arValue->usTriangle &&
            item->iEdgeIndex == arValue->iEdgeIndex)
        {
            found = index;
        }
        ++index;
    }
    return found;
}
}   // namespace ns_Find_BSFastNavmeshEdgeHandle_ArrayEqualFunctor_BSScrapArrayAllocator

// @f4 0x1424d2470  bscore/bstarrayalg.h:220
// 24-byte record addressed by the array; only the first three fields take part
// in the equality test performed here.
struct SearchRecord {
    uint64_t pNavMesh;
    uint16_t usTriangle;
    uint32_t mField0c;
    uint32_t iEdgeIndex;
    uint32_t mField14;
};

struct SearchKey {
    uint64_t pNavMesh;
    uint16_t usTriangle;
    uint32_t mField0c;
    uint32_t iEdgeIndex;
};

class RecordArray {
public:
    int Find_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_BSTArray(const SearchKey* key) const;

private:
    void* pScrapHeap;
    SearchRecord* pBuffer;
    uint32_t uiAllocSize;
    uint32_t mUnk14;
    uint32_t iSize;
};

int RecordArray::Find_BSFastNavmeshEdgeHandle_BSScrapArrayAllocator_BSTArray(const SearchKey* key) const
{
    int index = -1;
    for (uint32_t i = 0; i < iSize; ++i) {
        if (index != -1)
            break;
        const SearchRecord* rec = &pBuffer[i];
        if (rec->pNavMesh == key->pNavMesh &&
            rec->usTriangle == key->usTriangle &&
            rec->iEdgeIndex == key->iEdgeIndex)
            index = static_cast<int>(i);
    }
    return index;
}

// @f4 0x1424d24d0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_BSPathSmootherPOV {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

extern char MemoryManager_Instance_cbuffer[];          // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;    // MemoryManager uiinitFence

class ScrapHeap;

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

    void Deallocate(void* pBlock, bool alignedBlock);
    ScrapHeap* GetThreadScrapHeap();

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// src: PC_PDB_2019 (class and member names)
class ScrapHeap {
public:
    void Deallocate(void* pBlock);
};


namespace BSContainer {
    // Deletes each element it visits.  src: PC_PDB_2019 (class name)
    template <class T>
    struct ArrayElementDeleter {
        ForEachResult operator()(T*& arpElement)
        {
            delete arpElement;
            return Continue;
        }
    };
}

// A point of view along a smoothed path, kept on the thread's scrap heap.  src: PC_PDB_2019 (class name)
struct BSPathSmootherPOV {
    static void operator delete(void* pvMem) { MemoryManager::GetSingleton().GetThreadScrapHeap()->Deallocate(pvMem); }
};

// src: PC_PDB_2019 0x1424d24d0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator>::ForEach(BSContainer::ArrayElementDeleter<BSPathSmootherPOV>&);
}   // namespace ns_BSTArray_ForEach_BSPathSmootherPOV

// @f4 0x1424d2560  bspathfinding/astarsearch.h:610
namespace ns_AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper {
// src: PC_PDB_2019 0x1424d2560

enum CREATE_ASTARNODE_RESULT {
    ASTAR_CREATED_NEW_NODE = 0,
    ASTAR_MUST_SET_LINKDATA = 1,
    ASTAR_OLD_COST_IS_BETTER = 2
};

struct BSPathSmootherPOVNode {
    void* rPOV;
    unsigned int eDir;
};

struct AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink {
    float fCost;
    float fHeuristic;
    BSPathSmootherPOVNode NodeData;
    char pad[0x60];
    unsigned __int64 iKey;
    AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* pParentAStarNode;
    AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink** ppPrevNode;
    AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* pNextNode;
};

struct CopyConstructNodeHelper {
    void* rHeap;
    BSPathSmootherPOVNode* rNodeData;
};

struct Search {
    char pad[0x50];
    void* map;
};

bool BSTBTreePolicy_GetAtImpl_BSPathSmootherPOVNode(void* map, unsigned __int64 const& key, AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink*& out);
AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* BSTObjectArena_Reserve_BSPathSmootherPOVNode(void* arena);
void BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2(void* map, unsigned __int64 const& key, AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* const& out);

CREATE_ASTARNODE_RESULT AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(
    Search* self,
    unsigned __int64 aiKey,
    float afCost,
    CopyConstructNodeHelper const& arHelper,
    AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink*& arpRetNode)
{
    CREATE_ASTARNODE_RESULT result;
    if (BSTBTreePolicy_GetAtImpl_BSPathSmootherPOVNode(&self->map, aiKey, arpRetNode)) {
        AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* node = arpRetNode;
        if (afCost >= node->fCost) {
            result = ASTAR_OLD_COST_IS_BETTER;
        } else {
            if (node->ppPrevNode)
                *node->ppPrevNode = node->pNextNode;
            if (node->pNextNode)
                node->pNextNode->ppPrevNode = node->ppPrevNode;
            node->ppPrevNode = 0;
            node->pNextNode = 0;
            arpRetNode->fCost = afCost;
            result = ASTAR_MUST_SET_LINKDATA;
        }
    } else {
        BSPathSmootherPOVNode const* pData = arHelper.rNodeData;
        AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* zeroNode = 0;
        AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* node = BSTObjectArena_Reserve_BSPathSmootherPOVNode(arHelper.rHeap);
        if (node) {
            node->fCost = 0.0f;
            node->fHeuristic = 0.0f;
            node->NodeData.rPOV = pData->rPOV;
            unsigned int* pValue = &node->NodeData.eDir;
            *pValue = pData->eDir;
            node->iKey = 0;
            node->pParentAStarNode = 0;
            node->ppPrevNode = 0;
            node->pNextNode = 0;
        } else {
            node = zeroNode;
        }
        arpRetNode = node;
        node->iKey = aiKey;
        arpRetNode->fCost = afCost;
        BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2(&self->map, aiKey, arpRetNode);
        result = ASTAR_CREATED_NEW_NODE;
    }
    return result;
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper

// @f4 0x1424d2680  bspathfinding/astarsearch.h:450
namespace ns_AStarSearch_GetPathToNode_BSPathSmootherPOVNode {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

const uint32_t kUnknown_Reserve = 0x20;

// A BSScrapArray of items of the given size.
template <class T>
struct Unknown_Array {
    T* Data() const { return static_cast<T*>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void Reserve(uint32_t count)
    {
        uint32_t needed = base.size + count;
        if (needed > allocator.capacity) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &allocator;
            BSTArrayBase_SetAllocSize(&base, functor, allocator.capacity, needed, sizeof(T));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        }
    }

    uint32_t AddUninitialized()
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        return index;
    }

    void Push(const T& item)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xffffffff) {
            new (&Data()[index]) T(item);
        }
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// The key of a node.
struct BSPathSmootherPOVNode {
    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& other) : rPOV(other.rPOV), eDir(other.eDir) {}

    void* rPOV;
    uint32_t eDir;
};

// The value of a node (0x60 bytes).
struct BSPathSmootherPOVLink {
    uint64_t ExitAngle;
    uint64_t EntryAngle;
    uint64_t ExitLocation_pNavMesh;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t EntryLocation_pNavMesh;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
};

// A node of a singly linked list.
struct AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink {
    uint64_t unk00;
    BSPathSmootherPOVNode NodeData;
    BSPathSmootherPOVLink ParentLink;
    uint64_t iKey;
    AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* pParentAStarNode; // here a list link: next
};

typedef Unknown_Array<BSPathSmootherPOVNode> Unknown_Keys;
typedef Unknown_Array<BSPathSmootherPOVLink> Unknown_Values;

void BSTArray_ConstructItems_BSPathSmootherPOVLink(Unknown_Values* values, uint32_t index, uint32_t count, const BSPathSmootherPOVLink* source);
void Reverse_BSPathSmootherPOVNode_BSScrapArrayAllocator(Unknown_Keys* keys);
void ArrayReverse_BSPathSmootherPOVLink_BSScrapArrayAllocator(Unknown_Values* values, uint32_t first, uint32_t last);

class Unknown {
public:
    void AStarSearch_GetPathToNode_BSPathSmootherPOVNode(AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* node, Unknown_Keys* keys, Unknown_Values* values);
};

// Copies the keys and values of the list starting at node into the two arrays, then sorts them.
void Unknown::AStarSearch_GetPathToNode_BSPathSmootherPOVNode(AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* apFinalNode, Unknown_Keys* arReturnArray, Unknown_Values* arReturnLinkArray)
{
    if (apFinalNode) {
        arReturnArray->Clear();
        arReturnLinkArray->Clear();
        arReturnArray->Reserve(kUnknown_Reserve);
        arReturnLinkArray->Reserve(kUnknown_Reserve);
        while (apFinalNode->pParentAStarNode) {
            arReturnArray->Push(apFinalNode->NodeData);
            uint32_t index = arReturnLinkArray->AddUninitialized();
            if (index != 0xffffffff) {
                BSTArray_ConstructItems_BSPathSmootherPOVLink(arReturnLinkArray, index, 1, &apFinalNode->ParentLink);
            }
            apFinalNode = apFinalNode->pParentAStarNode;
        }
        arReturnArray->Push(apFinalNode->NodeData);
        Reverse_BSPathSmootherPOVNode_BSScrapArrayAllocator(arReturnArray);
        uint32_t count = arReturnLinkArray->base.size;
        if (count > 1) {
            ArrayReverse_BSPathSmootherPOVLink_BSScrapArrayAllocator(arReturnLinkArray, 0, count - 1);
        }
    }
}
}   // namespace ns_AStarSearch_GetPathToNode_BSPathSmootherPOVNode

// @f4 0x1424d2880  bscore/bstbtree.h:531
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV {
typedef unsigned __int64 Key;
typedef unsigned __int64 Value;
struct AStarSearch_MapEntry {
  Key First;
  Value Second;
  AStarSearch_MapEntry() {}
  AStarSearch_MapEntry(const AStarSearch_MapEntry &rhs) : First(rhs.First), Second(rhs.Second) {}
};
struct BSTBTreePolicy_Node {
  AStarSearch_MapEntry Entries[84];
  BSTBTreePolicy_Node *pNodes[85];
  unsigned uiUsedEntries;
};
struct Tree;
struct BSTBTreePolicy_EntryAccum {
  AStarSearch_MapEntry Entry;
  BSTBTreePolicy_Node *pNode;
  BSTBTreePolicy_EntryAccum() : pNode(0) {}
};
struct BSTBTreePolicy_PreviousValueInvokedDetect {
  AStarSearch_MapEntry *rHandler;
  unsigned uiUniqueKey;
};
extern void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPathSmootherPOVNode(BSTBTreePolicy_EntryAccum *, BSTBTreePolicy_Node *, unsigned);
extern void BSTBTreePolicy_MoveToNode_BSPathSmootherPOVNode(BSTBTreePolicy_Node *, unsigned, BSTBTreePolicy_Node *, unsigned, unsigned);
extern BSTBTreePolicy_Node *BSTBTreePolicy_NewNode_BSPathSmootherPOVNode(Tree *);
inline void putEntry(BSTBTreePolicy_Node *page, unsigned index, const BSTBTreePolicy_EntryAccum &p) {
  new (page->Entries + index) AStarSearch_MapEntry(p.Entry);
  page->pNodes[index + 1] = p.pNode;
}
extern void BSTBTreePolicy_ShiftRight_BSPathSmootherPOVNode(BSTBTreePolicy_Node *, unsigned, unsigned);
// src: the key length, paired records, child array, and median split.
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV(Tree *tree, BSTBTreePolicy_Node *apNode, unsigned &aruiHeightModified,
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
    bool success = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV(tree, apNode->pNodes[last], aruiHeightModified, accum, arKey,
                                 arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return success;
  } else {
    accum.Entry.First = arKey;
    accum.Entry.Second = arValue;
    aruiHeightModified = 1;
  }
  if (uiused < 84) {
    BSTBTreePolicy_ShiftRight_BSPathSmootherPOVNode(apNode, last, uiused);
    putEntry(apNode, last, accum);
    apNode->uiUsedEntries = uiused + 1;
    aruiHeightModified = 0;
  } else {
    BSTBTreePolicy_Node *pnewNode = BSTBTreePolicy_NewNode_BSPathSmootherPOVNode(tree);
    if (last < 42) {
      BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPathSmootherPOVNode(&arAccum, apNode, 41);
      BSTBTreePolicy_ShiftRight_BSPathSmootherPOVNode(apNode, last, 41);
      putEntry(apNode, last, accum);
      memcpy_s(pnewNode->Entries, 42 * sizeof(AStarSearch_MapEntry), apNode->Entries + 42,
               42 * sizeof(AStarSearch_MapEntry));
      memcpy_s(pnewNode->pNodes + 1, 42 * sizeof(BSTBTreePolicy_Node *),
               apNode->pNodes + 43, 42 * sizeof(BSTBTreePolicy_Node *));
    } else {
      unsigned distance = last - 42;
      if (distance) {
        BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPathSmootherPOVNode(&arAccum, apNode, 42);
        BSTBTreePolicy_MoveToNode_BSPathSmootherPOVNode(pnewNode, 0, apNode, 43, distance - 1);
        putEntry(pnewNode, distance - 1, accum);
        index = distance;
      } else
        arAccum = accum;
      if (index < 42)
        BSTBTreePolicy_MoveToNode_BSPathSmootherPOVNode(pnewNode, index, apNode, 42 + index, 42 - index);
    }
    apNode->uiUsedEntries = 42;
    pnewNode->uiUsedEntries = 42;
    pnewNode->pNodes[0] = arAccum.pNode;
    arAccum.pNode = pnewNode;
  }
  return true;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV

// @f4 0x1424d2bb0  bscore/bstbtree.h:461
namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2 {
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

bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV(BSTBTreePolicy* pool, BSTBTreePolicy_Node* base, int* count, BSTBTreePolicy_EntryAccum* result, void* first, void* second, BSTBTreePolicy_PreviousValueInvokedDetect* item, bool flag);
BSTBTreePolicy_Node* BSTObjectArenaHeapAlloc_Allocate(BSTBTreePolicy* pool, int size);

// Runs a lookup; when it reports new content, takes a block from the free list or allocates one, fills it and stores it in the slot.
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2(BSTBTreePolicy* pool, BSTBTreePolicy_Node** arpNode, void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
{
    BSTBTreePolicy_Node* pnode = *arpNode;
    BSTBTreePolicy_EntryAccum accum;
    accum.pNode = 0;
    int uiheightModified = 0;
    BSTBTreePolicy_PreviousValueInvokedDetect pvhid;
    pvhid.rHandler = arPreviousValue;
    pvhid.uiUniqueKey = 1;
    bool bresult = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV(pool, pnode, &uiheightModified, &accum, arKey, arValue, &pvhid, abRequireUnique);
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
}   // namespace ns_BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2

// @f4 0x1424d2ca0  bscore/bstbtree.h:507
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode {
// BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode: makes sure the pool has a current page (a free page when there is one, else a new 0x800-byte page from
// the pool's allocator, which adds 84 slots to its capacity), then inserts through BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2. The pool and its pages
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
    void BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode(void* first, void* second, void* third, bool flag);

    uint8_t unknown000[0x4];
    uint32_t uiAllocatedSize;
    Page* pRoot;
    Page* pAvailNodes;
};

Page* BSTObjectArenaHeapAlloc_Allocate(BSTBTreePolicy* pool, uint32_t size);   // allocates a page
void BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2(BSTBTreePolicy* pool, Page** current, void* first, void* second, void* third, bool flag);

void BSTBTreePolicy::BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode(void* arKey, void* arValue, void* arPreviousValue, bool abRequireUnique)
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
    BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2(this, &pRoot, arKey, arValue, arPreviousValue, abRequireUnique);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode

// @f4 0x1424d2d50  bscore/bstarrayalg.inl:99
namespace ns_QuickSort_AngleSinCosArc {
uint32_t ArrayPartitionRecursive_AngleSinCosArc(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_AngleSinCosArc(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_AngleSinCosArc(SortList* arArray, void* arFunctor)
{
    uint32_t count = arArray->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_AngleSinCosArc(arArray, arFunctor, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_AngleSinCosArc(arArray, arFunctor, 0, pivot - 1);
            if (pivot < arArray->count - 1)
                ArrayQuickSortRecursive_AngleSinCosArc(arArray, arFunctor, pivot + 1, last);
        }
    }
}
}   // namespace ns_QuickSort_AngleSinCosArc

// @f4 0x1424d2df0  bscore/bstarrayalg.inl:415
namespace ns_Reverse_BSPathSmootherPOVNode_BSScrapArrayAllocator {
void BSTArrayInternal_SwapElements(void* a, void* b, void* tmp, unsigned long long size);

struct Elem { char b[16]; };
struct BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator {
    char pad0[8];
    Elem* pBuffer;
    char pad10[8];
    unsigned int iSize;

    void Reverse_BSPathSmootherPOVNode_BSScrapArrayAllocator();
};

void BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator::Reverse_BSPathSmootherPOVNode_BSScrapArrayAllocator()
{
    unsigned int n = iSize;
    if (n > 1) {
        unsigned int lo = 0;
        unsigned int hi = n - 1;
        while (lo < hi) {
            char tmp[16];
            BSTArrayInternal_SwapElements(&pBuffer[lo], &pBuffer[hi], tmp, 16);
            ++lo;
            --hi;
        }
    }
}
}   // namespace ns_Reverse_BSPathSmootherPOVNode_BSScrapArrayAllocator

// @f4 0x1424d2e50  bscore/bstbtree.h:966
namespace ns_BSTBTreePolicy_Search_BSPathSmootherPOVNode {
struct AStarSearch_MapEntry
{
    unsigned __int64 First;
    unsigned __int64 Second;
};

struct BSTBTreePolicy_Node
{
    AStarSearch_MapEntry Entries[84];
    BSTBTreePolicy_Node* pNodes[85];
    unsigned int uiUsedEntries;

    bool Search(const unsigned __int64& arKey, unsigned __int64** out);
};

// src: PC_PDB_2019 0x1424d2e50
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
}   // namespace ns_BSTBTreePolicy_Search_BSPathSmootherPOVNode

// @f4 0x1424d2ef0  bspathfinding/astarsearch.h:404
namespace ns_AStarSearch_Search_BSPathSmootherPOVNode {
struct BSPathSmootherPOVNode;
struct BSPathSmootherPOVLink;

namespace BSPathManagerUtils
{
	bool QIsTaskletThread();
}


template <class Node, class Link, int N> class AStarSearch
{
public:
	virtual ~AStarSearch();

	template <class Alloc> bool Search(BSTArray<Node, Alloc>& aReturnArray, BSTArray<Link, Alloc>& aReturnLinkArray,
		bool abReturnBestPathIfFailed);

	AStarNode<Node, Link>* BuildNodePath();
	template <class Alloc> void GetPathToNode(const AStarNode<Node, Link>* apNode, BSTArray<Node, Alloc>& aReturnArray,
		BSTArray<Link, Alloc>& aReturnLinkArray);

	char pad008[0x110 - 0x8];
	AStarNode<Node, Link>* pBestNodeSoFar;
	AStarNode<Node, Link>* pLastSearchedNode;
	char pad120[0x1a8 - 0x120];
	bool bIsRunningInTasklet;
};

// src: PC_PDB_2019 0x1424d2ef0 (BSPathfinding/BSPathSmootherPOV.cpp)
template <class Node, class Link, int N> template <class Alloc> bool AStarSearch<Node, Link, N>::Search(
	BSTArray<Node, Alloc>& aReturnArray, BSTArray<Link, Alloc>& aReturnLinkArray, bool abReturnBestPathIfFailed)
{
	bIsRunningInTasklet = BSPathManagerUtils::QIsTaskletThread();
	AStarNode<Node, Link>* pNode = BuildNodePath();
	abReturnBestPathIfFailed = pNode ? true : (abReturnBestPathIfFailed ? (pNode = pBestNodeSoFar, false) : false);
	if (pNode && !pLastSearchedNode)
		GetPathToNode(pNode, aReturnArray, aReturnLinkArray);
	return abReturnBestPathIfFailed;
}

template bool AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::Search<BSScrapArrayAllocator>(
	BSTArray<BSPathSmootherPOVNode, BSScrapArrayAllocator>& aReturnArray,
	BSTArray<BSPathSmootherPOVLink, BSScrapArrayAllocator>& aReturnLinkArray, bool abReturnBestPathIfFailed);
}   // namespace ns_AStarSearch_Search_BSPathSmootherPOVNode

// @f4 0x1424d2f90  bscore/bstbtree.h:251
void* BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode(void* object, void* first, void* second, void* third, bool flag);

// Calls BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode with every argument passed through and the flag cleared.
void* BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV(void* object, void* arKey, void* arValue, void* arPreviousValue)
{
    return BSTBTreePolicy_InsertEntryAtRoot_BSPathSmootherPOVNode(object, arKey, arValue, arPreviousValue, false);
}

// @f4 0x1424d3000  bspathfinding/astarqueue.h:77
// Sets the first float to -1 and clears the 0xA0 bytes after it (from +0x8); returns the object.
char* AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_ctor(layout::AStarQueue_BSPathSmootherPOVNode* object)
{
    object->fMaxFitness = -1.0f;
    memset(reinterpret_cast<char*>(&object->Buckets), 0, 0xA0);
    return reinterpret_cast<char*>(object);
}

// @f4 0x1424d3030  bspathfinding/astarsearch.h:281
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_ctor {
// The shared header's own switch: it declares the array base's constructor, which the game's code calls.
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1424d3030 (function name)
// src: PDB 1.10.155 (class, base, member, method and parameter names, layouts)


// src: PDB 1.10.155 (members, Initialize with the body of the game's own copy 0x14000e110); the buffer union is not
// used here
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Initialize()
    {
        uiAllocSize = 0;
        uiUsingInternalBuffer = 1;
    }

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    uint64_t unknown008[0x1];
};

// src: PDB 1.10.155 (the buffer union, the constructor with the body of the game's own copy 0x14000d360); the union's
// byte view is not used here
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() { ExtendedBuffer.Core.Initialize(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        uint8_t unknown000[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (the base, the default constructor); the allocator's buffer holds the array's first items
template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

// src: PDB 1.10.155 (member, the constructor with the body of the game's own copy 0x14000d3e0)
struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base)
class AStarSearchBase : public BSIntrusiveRefCounted
{
};


// src: PDB 1.10.155 (base, members, the page type, the constructor with the body of the game's own copy 0x1424d3880)
template <class T, class PageAllocator, unsigned int PageItems>
class BSTObjectArena : protected PageAllocator
{
public:
    struct Page;

    BSTObjectArena()
        : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pCurrAddPos(0), pCurrHeadPos(0), Size(0)
    {
    }

private:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};


// src: PDB 1.10.155 (member, the constructor, as the game's own copy 0x1424d2fe0 builds it)
template <class SearchNode, class SearchLink, unsigned int ArenaItems>
class AStarNodeHeap
{
public:
    AStarNodeHeap() {}

private:
    BSTObjectArena<AStarNode<SearchNode, SearchLink>, BSTObjectArenaHeapAlloc, ArenaItems> Arena;
};

// src: PDB 1.10.155 (base, members, the node type and its members, the constructor with the body of the game's own copy
// 0x1424d37d0: the root node is allocated at once); the node holds as many entries as fit in a page, with one more child
// pointer than entries (the count's name is ours)
template <class KeyType, class StoredType, class EntryType, class NodeAllocator, unsigned int PageBytes,
          unsigned int Option>
class BSTBTreePolicy : protected NodeAllocator
{
public:
    static const unsigned int ENTRY_COUNT =
        (PageBytes - sizeof(void*) - sizeof(unsigned int)) / (sizeof(EntryType) + sizeof(void*));

    struct Node
    {
        EntryType Entries[ENTRY_COUNT];
        Node* pNodes[ENTRY_COUNT + 1];
        unsigned int uiUsedEntries;
    };

    BSTBTreePolicy() : uiActiveEntry(0), uiAllocatedSize(ENTRY_COUNT), pRoot(0), pAvailNodes(0)
    {
        Node* root = static_cast<Node*>(this->Allocate(PageBytes));
        root->uiUsedEntries = 0;
        root->pNodes[0] = 0;
        pRoot = root;
    }

private:    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

// src: PDB 1.10.155 (the traits of a map)
template <class KeyType, class StoredType, class Table>
struct BSTHashMapTraits
{
};

// src: PDB 1.10.155 (bases, the default constructor, as the game's own copy 0x1424d3820 builds it)
template <class Traits, class Table>
class BSTHashMapBase : public Traits, private Table
{
public:
    BSTHashMapBase() {}
};

// src: PDB 1.10.155 (base, the default constructor, as the game's own copy 0x1424d3770 builds it)
template <class KeyType, class StoredType, class EntryType, class NodeAllocator, unsigned int PageBytes,
          unsigned int Option>
class BSTBTree
    : public BSTHashMapBase<
          BSTHashMapTraits<KeyType, StoredType,
                           BSTBTreePolicy<KeyType, StoredType, EntryType, NodeAllocator, PageBytes, Option> >,
          BSTBTreePolicy<KeyType, StoredType, EntryType, NodeAllocator, PageBytes, Option> >
{
public:
    BSTBTree() {}
};

// src: PDB 1.10.155 (members, the constructor with the body of the game's own copy 0x1424d3000, Clear with the body of
// its copies (0x14078cc20))
template <class SearchNode, class SearchLink>
class AStarQueue
{
public:
    AStarQueue() : fMaxFitness(-1.0f) { Clear(); }

    void Clear() { memset(Buckets, 0, sizeof(Buckets)); }

private:
    float fMaxFitness;
    AStarNode<SearchNode, SearchLink>* Buckets[20];
};

// src: PDB 1.10.155 (members, the default constructor with the body of the game's own copy 0x1400e9b00)
class BSPrecisionTimer
{
public:
    BSPrecisionTimer() : iStartTime(0), iTargetTime(0) {}

private:
    __int64 iStartTime;
    __int64 iTargetTime;
};

// src: PDB 1.10.155 (members)
template <class FirstType, class SecondType>
struct BSTTuple
{
    FirstType First;
    SecondType Second;
};

// src: PDB 1.10.155 (base, members, the map entry type, the constructor, the virtual destructor and the two pure
// virtual functions in their slots); a private stand-in until include/ has it
template <class SearchNode, class SearchLink, unsigned int ConnectionCount>
class AStarSearch : public AStarSearchBase
{
public:
    struct MapEntry : protected BSTTuple<unsigned __int64, AStarNode<SearchNode, SearchLink>*>
    {
    };

    AStarSearch();
    virtual ~AStarSearch();

    virtual bool GetNodeConnections(const AStarNode<SearchNode, SearchLink>*,
                                    BSTSmallArray<AStarNode<SearchNode, SearchLink>*, ConnectionCount>&) = 0;
    virtual bool IsGoalNode(const AStarNode<SearchNode, SearchLink>*) = 0;

private:
    AStarNodeHeap<SearchNode, SearchLink, 512> NodeHeap;
    BSTBTree<unsigned __int64, AStarNode<SearchNode, SearchLink>*, MapEntry, BSTObjectArenaHeapAlloc, 2048, 0> AStarNodeMap;
    AStarQueue<SearchNode, SearchLink> SearchQueue;
    AStarNode<SearchNode, SearchLink>* pBestNodeSoFar;
    AStarNode<SearchNode, SearchLink>* pLastSearchedNode;
    AStarNode<SearchNode, SearchLink>* pStartAStarNode;
    BSPrecisionTimer SearchTimer;
    BSTSmallArray<AStarNode<SearchNode, SearchLink>*, ConnectionCount> ConnectedNodes;
    bool bIsRunningInTasklet;
};


// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for these node and link types. A new search: no nodes, an empty
// node map with its root node, an empty queue, no timer and no connections yet, not running in a tasklet.
template <>
AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::AStarSearch()
    : pBestNodeSoFar(0), pLastSearchedNode(0), pStartAStarNode(0), bIsRunningInTasklet(false)
{
}
}   // namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_ctor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1424d3120  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSPathSmootherPOV_ctor {
void BSTArrayBase_ctor(void* apThis);

void** BSScrapArray_BSPathSmootherPOV_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSPathSmootherPOV_ctor

// @f4 0x1424d3230  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BSFastNavmeshEdgeLocation_ctor_BSPathSmootherPOV {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct BSScrapArray_BSFastNavmeshEdgeLocation {
    void* pScrapHeap;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

BSScrapArray_BSFastNavmeshEdgeLocation* BSScrapArray_BSFastNavmeshEdgeLocation_ctor(BSScrapArray_BSFastNavmeshEdgeLocation* self)
{
    self->pScrapHeap = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSScrapArray_BSFastNavmeshEdgeLocation_ctor_BSPathSmootherPOV

// @f4 0x1424d3260  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BSPathSmootherPOVLink_ctor {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// BSScrapArrayAllocator  // src: PDB 1.10.155
class ScrapHeap;
struct __declspec(align(8)) BSScrapArrayAllocator
{
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const void* __vftable;
    BSScrapArrayAllocator* pAllocator;
};

// BSScrapArray<BSPathSmootherPOVLink>  // src: PDB 1.10.155
struct ScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// BSTArrayBase::BSTArrayBase  // src: PDB 1.10.155
void BSTArrayBase_ctor(BSTArrayBase* apBase);
// BSTArrayBase::InitialReserve  // src: PDB 1.10.155
void BSTArrayBase_InitialReserve(BSTArrayBase* apBase, ScrapAllocatorFunctor* apFunctor, uint32_t auiReserveSize, uint32_t auiElemSize);

// BSScrapArray<BSPathSmootherPOVLink>::BSScrapArray  // src: PDB 1.10.155
ScrapArray* BSScrapArray_BSPathSmootherPOVLink_ctor(ScrapArray* apArray, uint32_t auiReserveSize)
{
    apArray->allocator.pScrapHeap = nullptr;
    apArray->allocator.pBuffer = nullptr;
    apArray->allocator.uiAllocSize = 0;
    BSTArrayBase_ctor(&apArray->base);

    ScrapAllocatorFunctor arFunctor;
    arFunctor.__vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    arFunctor.pAllocator = &apArray->allocator;
    BSTArrayBase_InitialReserve(&apArray->base, &arFunctor, auiReserveSize, 0x60);
    return apArray;
}
}   // namespace ns_BSScrapArray_BSPathSmootherPOVLink_ctor

// @f4 0x1424d3420  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_ctor {
struct BSTArray_BSPathSmootherPOV_ptr_BSScrapArrayAllocator { ScrapHeap* pScrapHeap; void* pBuffer; unsigned int uiAllocSize; };   // the members used here

void BSTArrayBase_ctor(void* apThis);

void** BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_ctor(BSTArray_BSPathSmootherPOV_ptr_BSScrapArrayAllocator* apThis)
{
	apThis->pScrapHeap = nullptr;
	apThis->pBuffer = nullptr;
	apThis->uiAllocSize = 0;
	BSTArrayBase_ctor(reinterpret_cast<void**>(apThis) + 3);
	return reinterpret_cast<void**>(apThis);
}
}   // namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_ctor

// @f4 0x1424d3450  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSPathSmootherPOVNode {
void BSTArrayBase_ctor(void* array);  // the array base's constructor

// Sets the first field to 0x80000000 and constructs the array at +0x68; returns the object.
char* BSTArray_ctor_BSPathSmootherPOVNode(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0x80000000;
    BSTArrayBase_ctor(object + 0x68);
    return object;
}
}   // namespace ns_BSTArray_ctor_BSPathSmootherPOVNode

// @f4 0x1424d34f0  bscore/BSTArray.inl:56
namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_ctor {
class ScrapHeap;
class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
};

struct BSTArrayBaseInit_BSTArrayBase_ctor : public BSTArrayBase
{
    BSTArrayBaseInit_BSTArrayBase_ctor() throw();
    void BSTArrayBase_InitialReserve(BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize) throw();
};

class ScrapArray_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_ctor : public BSScrapArrayAllocator
{
public:
    ScrapArray_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_ctor(uint32_t capacity) throw();

    BSTArrayBaseInit_BSTArrayBase_ctor base;    // 0x18
};

ScrapArray_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_ctor::ScrapArray_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_ctor(uint32_t aiReserveSize) throw()
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    base.BSTArrayBase_InitialReserve(functor, aiReserveSize, 0x14);
}
}   // namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_ctor

// @f4 0x1424d3560  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_ctor_BSPathSmootherPOV {
void BSTArrayBase_ctor(void* apThis);

void** BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_ctor(void** apThis)
{
	apThis[0] = 0;
	apThis[1] = 0;
	*reinterpret_cast<int*>(apThis + 2) = 0;
	BSTArrayBase_ctor(apThis + 3);
	return apThis;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeLocation_BSScrapArrayAllocator_ctor_BSPathSmootherPOV

// @f4 0x1424d3770  bscore/bstbtree.h:1212
namespace ns_BSTBTree_ctor_BSPathSmootherPOVNode {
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

PoolOwner* BSTBTree_ctor_BSPathSmootherPOVNode(PoolOwner* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace ns_BSTBTree_ctor_BSPathSmootherPOVNode

// @f4 0x1424d37d0  bscore/bstbtree.h:212
namespace ns_BSTBTreePolicy_ctor_BSPathSmootherPOVNode {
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

BSTBTreePolicy* BSTBTreePolicy_ctor_BSPathSmootherPOVNode(BSTBTreePolicy* object)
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
}   // namespace ns_BSTBTreePolicy_ctor_BSPathSmootherPOVNode

// @f4 0x1424d3820  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSPathSmootherPOVNode {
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

PoolOwner* BSTHashMapBase_ctor_BSPathSmootherPOVNode(PoolOwner* self)
{
    self->pool.Init(0x54);
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSPathSmootherPOVNode

// @f4 0x1424d38a0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BSPathSmootherPOVNode {
void BSTArrayBase_ctor(void* array);  // the array base's constructor

// Marks the first field with 0x80000000, constructs the array at +0x68 and returns the object.
char* BSTSmallArray_ctor_BSPathSmootherPOVNode(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0x80000000;
    BSTArrayBase_ctor(object + 0x68);
    return object;
}
}   // namespace ns_BSTSmallArray_ctor_BSPathSmootherPOVNode

// @f4 0x1424d3bb0  bspathfinding/astarsearch.h:290
namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_dtor {
// The class's vtable, installed while its members are torn down.
// src: RTTI (AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>)
extern "C" char AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_vftable[];

// Releases the small array's storage.  src: traced callee
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* array);

// Trivial array-base destructor.  src: traced callee
extern "C" void BSTArrayBase_dtor(void* base);

// Destroys the members at 0x50 and 0x10.  src: traced callee
extern "C" void BSTBTreePolicy_dtor_BSPathSmootherPOVNode(void* member);
extern "C" void BSTObjectArena_dtor_BSPathSmootherPOVNode(void* member);

// A small array: flags at 0, an inline block or heap pointer at 8, and the
// element count at 0x68.  src: reasoned name
struct SmallArray {
    uint32_t flags;            // 0x000
    uint32_t capacity;         // 0x004
    void* data;                // 0x008
    uint8_t pad10[0x58];       // 0x010
    uint32_t count;            // 0x068
};

// The object being destroyed.  src: RTTI (AStarSearch)
struct AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12 {
    void* vtable;              // 0x000
    uint8_t pad08[0x08];       // 0x008
    uint8_t member10[1];       // 0x010
    uint8_t pad11[0x3f];       // 0x011
    uint8_t member50[1];       // 0x050
    uint8_t pad51[0xe7];       // 0x051
    SmallArray ConnectedNodes;          // 0x138
};

// Tears the object down, releasing its arrays and members.
// src: RTTI (AStarSearch)
void AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_dtor(AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12* self)
{
    *(void**)self = AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_vftable;

    SmallArray* array = &self->ConnectedNodes;
    void* data = (array->flags & 0x80000000u) != 0
        ? (void*)&array->data
        : array->data;
    if (data != NULL) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(array);
        array->count = 0;
    }
    BSTArrayBase_dtor(&array->count);

    BSTBTreePolicy_dtor_BSPathSmootherPOVNode(self->member50);
    BSTObjectArena_dtor_BSPathSmootherPOVNode(self->member10);
}
}   // namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_dtor

// @f4 0x1424d3c20
namespace ns_BSScrapArray_BSPathSmootherPOV_dtor {
struct BSScrapArray_BSPathSmootherPOV_ptr {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSPathSmootherPOV_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_BSPathSmootherPOV_ptr* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_BSPathSmootherPOV_ptr::BSScrapArray_BSPathSmootherPOV_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSPathSmootherPOV_dtor

// @f4 0x1424d3c50
namespace ns_BSScrapArray_BSNavmesh_dtor {
struct BSScrapArray_BSNavmesh_ptr {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSNavmesh_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_BSNavmesh_ptr* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_BSNavmesh_ptr::BSScrapArray_BSNavmesh_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSNavmesh_dtor

// @f4 0x1424d3c80
namespace ns_BSScrapArray_AngleSinCosArc_dtor {
struct BSScrapArray_AngleSinCosArc {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_AngleSinCosArc_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_AngleSinCosArc* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_AngleSinCosArc::BSScrapArray_AngleSinCosArc_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_AngleSinCosArc_dtor

// @f4 0x1424d3cb0
namespace ns_BSScrapArray_BSPathSmootherPOVLink_dtor {
struct BSScrapArray_BSPathSmootherPOVLink {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSPathSmootherPOVLink_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_BSPathSmootherPOVLink* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_BSPathSmootherPOVLink::BSScrapArray_BSPathSmootherPOVLink_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSPathSmootherPOVLink_dtor

// @f4 0x1424d3ce0
namespace ns_BSScrapArray_BSPathSmootherPOVNode_dtor {
struct BSScrapArray_BSPathSmootherPOVNode {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSPathSmootherPOVNode_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_BSPathSmootherPOVNode* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_BSPathSmootherPOVNode::BSScrapArray_BSPathSmootherPOVNode_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSPathSmootherPOVNode_dtor

// @f4 0x1424d3d10
namespace ns_BSScrapArray_PathEdgeVert_dtor {
struct BSScrapArray_PathEdgeVert {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_PathEdgeVert_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_PathEdgeVert* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_PathEdgeVert::BSScrapArray_PathEdgeVert_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_PathEdgeVert_dtor

// @f4 0x1424d3d40
namespace ns_BSScrapArray_StaticAvoidNode_dtor {
struct BSScrapArray_StaticAvoidNode {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_StaticAvoidNode_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSScrapArray_StaticAvoidNode* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSScrapArray_StaticAvoidNode::BSScrapArray_StaticAvoidNode_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_StaticAvoidNode_dtor

// @f4 0x1424d3d70  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_dtor {
struct BSTArray_BSPathSmootherPOV_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_BSPathSmootherPOV_ptr_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_BSPathSmootherPOV_ptr_BSScrapArrayAllocator::BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_dtor

// @f4 0x1424d3da0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSPathSmootherPOVNode {
// BSTArray_dtor_BSPathSmootherPOVNode: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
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
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct BSTArray {
    void BSTArray_dtor_BSPathSmootherPOVNode();

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 68
};

void BSTArray::BSTArray_dtor_BSPathSmootherPOVNode()
{
    if (ExtendedBuffer.Data()) {
        ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_dtor_BSPathSmootherPOVNode

// @f4 0x1424d3de0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSNavmesh_BSScrapArrayAllocator_dtor {
struct BSTArray_BSNavmesh_ptr_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSNavmesh_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_BSNavmesh_ptr_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_BSNavmesh_ptr_BSScrapArrayAllocator::BSTArray_BSNavmesh_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSNavmesh_BSScrapArrayAllocator_dtor

// @f4 0x1424d3e10  bscore/BSTArray.inl:155
namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_dtor {
struct BSTArray_AngleSinCosArc_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_AngleSinCosArc_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_AngleSinCosArc_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_AngleSinCosArc_BSScrapArrayAllocator::BSTArray_AngleSinCosArc_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_dtor

// @f4 0x1424d3e40  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_dtor {
struct BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator::BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_dtor

// @f4 0x1424d3e70  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_dtor {
struct BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator::BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_dtor

// @f4 0x1424d3ea0  bscore/BSTArray.inl:155
namespace ns_BSTArray_PathEdgeVert_BSScrapArrayAllocator_dtor {
struct BSTArray_PathEdgeVert_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_PathEdgeVert_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_PathEdgeVert_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_PathEdgeVert_BSScrapArrayAllocator::BSTArray_PathEdgeVert_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_PathEdgeVert_BSScrapArrayAllocator_dtor

// @f4 0x1424d3ed0  bscore/BSTArray.inl:155
namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_dtor {
struct BSTArray_StaticAvoidNode_BSScrapArrayAllocator {
    void* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_StaticAvoidNode_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(BSTArray_StaticAvoidNode_BSScrapArrayAllocator* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void BSTArray_StaticAvoidNode_BSScrapArrayAllocator::BSTArray_StaticAvoidNode_BSScrapArrayAllocator_dtor()
{
    if (pBuffer) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_StaticAvoidNode_BSScrapArrayAllocator_dtor

// @f4 0x1424d3f30  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_BSPathSmootherPOVNode {
// One key/value slot of a tree node.
struct TreeEntry {
    uint64_t key;
    uint64_t value;
};

// Tree node: 84 entries, 85 children, entry count.
struct BSTBTreePolicy_Node {
    TreeEntry Entries[84];
    BSTBTreePolicy_Node* pNodes[85];  // +0x540; children[0] links free nodes
    uint32_t uiUsedEntries;          // +0x7e8
};

// Empty visitor handed to the subtree release.
struct TreeClearVisitor {
};

// Ordered tree with a pool of free nodes.
struct BSTBTreePolicy {
    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    BSTBTreePolicy_Node* pRoot;       // +0x08
    BSTBTreePolicy_Node* pAvailNodes;  // +0x10

    void BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(BSTBTreePolicy_Node** child, TreeClearVisitor& visitor, bool release);
    void BSTObjectArenaHeapAlloc_Deallocate(BSTBTreePolicy_Node* node);
    void BSTBTreePolicy_dtor_BSPathSmootherPOVNode();
};

// Releases every node: the root's subtrees, the root, then the free-node list.
void BSTBTreePolicy::BSTBTreePolicy_dtor_BSPathSmootherPOVNode() {
    BSTBTreePolicy_Node* node = pRoot;
    if (node) {
        uint32_t count = node->uiUsedEntries;
        if (count) {
            TreeClearVisitor visitor;
            BSTBTreePolicy_Node** child = node->pNodes;
            do {
                BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(child, visitor, true);
                ++child;
            } while (--count);
            BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(child, visitor, true);
        }
        BSTObjectArenaHeapAlloc_Deallocate(node);
        uiAllocatedSize -= 0x54;
    }
    BSTBTreePolicy_Node** slot = &pRoot;
    *slot = 0;
    BSTBTreePolicy_Node* freeNode = pAvailNodes;
    while (freeNode) {
        BSTBTreePolicy_Node* current = freeNode;
        freeNode = freeNode->pNodes[0];
        BSTObjectArenaHeapAlloc_Deallocate(current);
    }
    uiActiveEntry = 0;
}
}   // namespace ns_BSTBTreePolicy_dtor_BSPathSmootherPOVNode

// @f4 0x1424d3ff0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSPathSmootherPOVNode {
struct Slot {
    uint64_t f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15, f16, f17, f18;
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
    void BSTObjectArena_dtor_BSPathSmootherPOVNode();
};

// src: reasoned name (BlockQueue destructor)
void BSTObjectArena::BSTObjectArena_dtor_BSPathSmootherPOVNode() {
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
}   // namespace ns_BSTObjectArena_dtor_BSPathSmootherPOVNode

// @f4 0x1424d40f0
namespace ns_BSTSmallArray_dtor_BSPathSmootherPOVNode {
// BSTSmallArray_dtor_BSPathSmootherPOVNode: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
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
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct BSTSmallArray {
    void BSTSmallArray_dtor_BSPathSmootherPOVNode();

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 68
};

void BSTSmallArray::BSTSmallArray_dtor_BSPathSmootherPOVNode()
{
    if (ExtendedBuffer.Data()) {
        ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_dtor_BSPathSmootherPOVNode

// @f4 0x1424d4140  bspathfinding/bspathsmootherpovdata.h:89
namespace ns_BSPathSmootherPOV_operator_new {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSPathSmootherPOV_operator_new(size_t aiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate(heap, aiSize, 8);
}
}   // namespace ns_BSPathSmootherPOV_operator_new

// @f4 0x1424d4190  bspathfinding/bspathsmootherpovdata.h:93
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSPathSmootherPOV_operator_delete(void* apPOV)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, apPOV);
}

// @f4 0x1424d43a0  bscore/bstarrayalg.h:114
namespace ns_BSContainer_ArrayElementDeleter_BSPathSmootherPOV_operator_call {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);
void ScrapHeap_Deallocate(void*, void*);

uint32_t BSContainer_ArrayElementDeleter_BSPathSmootherPOV_operator_call(void*, void* apThing)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), apThing);
    return BSContainer::Continue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_BSPathSmootherPOV_operator_call

// @f4 0x1424d4420
namespace ns_AStarNode_scalar_deleting_dtor_BSPathSmootherPOVNode {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AStarNode_scalar_deleting_dtor_BSPathSmootherPOVNode(void* apArg1, unsigned char apArg2)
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
}   // namespace ns_AStarNode_scalar_deleting_dtor_BSPathSmootherPOVNode

// @f4 0x1424d4470
namespace ns_AStarSearch_scalar_deleting_dtor_BSPathSmootherPOVNode {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_dtor(void*, int);

void* AStarSearch_scalar_deleting_dtor_BSPathSmootherPOVNode(void* apArg1, int apArg2)
{
    AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_dtor(apArg1, apArg2);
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
}   // namespace ns_AStarSearch_scalar_deleting_dtor_BSPathSmootherPOVNode

// @f4 0x1424d44d0
namespace ns_BSPathSmootherPOVSearch_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathSmootherPOVSearch_dtor(void*, int);

void* BSPathSmootherPOVSearch_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPathSmootherPOVSearch_dtor(apArg1, apArg2);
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
}   // namespace ns_BSPathSmootherPOVSearch_scalar_deleting_dtor

// @f4 0x1424d4750  bspathfinding/astarqueue.h:101
namespace ns_AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode {

// src: PC_PDB_2019 (AStarNode<Node, Link>, reduced to the fields used here)
template <class Node, class Link>
class AStarNode
{
public:
    float fCost;                     // 00
    float fHeuristic;                // 04
    char NodeData[0x78 - 0x08];      // 08 NodeData, ParentLink
    unsigned __int64 iKey;           // 78
    AStarNode* pParentAStarNode;     // 80
    AStarNode** ppPrevNode;          // 88
    AStarNode* pNextNode;            // 90
};

// src: PC_PDB_2019 (AStarQueue<Node, Link>): open list bucketed by fitness (cost + heuristic), each bucket sorted.
template <class Node, class Link>
class AStarQueue
{
public:
    enum { kNumBuckets = 20 };

    void AddNode(AStarNode<Node, Link>* apNode);

    float fMaxFitness;                               // 00
    AStarNode<Node, Link>* Buckets[kNumBuckets];     // 08
};

// src: PC_PDB_2019 0x1424d4750
template <class Node, class Link>
void AStarQueue<Node, Link>::AddNode(AStarNode<Node, Link>* apNode)
{
    float fFitness = apNode->fHeuristic + apNode->fCost;
    unsigned int ibucket;
    if (fFitness >= fMaxFitness)
        ibucket = kNumBuckets - 1;
    else
        ibucket = (unsigned int)(fFitness * (float)(kNumBuckets - 1) / fMaxFitness);

    AStarNode<Node, Link>** ppNode = &Buckets[ibucket];
    while (*ppNode) {
        if ((*ppNode)->fHeuristic + (*ppNode)->fCost >= fFitness)
            break;
        ppNode = &(*ppNode)->pNextNode;
    }

    if (*ppNode)
        (*ppNode)->ppPrevNode = &apNode->pNextNode;
    apNode->pNextNode = *ppNode;
    apNode->ppPrevNode = ppNode;
    *ppNode = apNode;
}

template void AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::AddNode(
    AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* apNode);
}   // namespace ns_AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode

// @f4 0x1424d47e0  bspathfinding/astarsearch.h:338
namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddNode {
// Looks up or inserts an entry for a_key; a newly inserted entry gets a_value stored at +4 and is linked into the list
// at +0x68. Returns the entry, or null when the lookup fails.

struct AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink
{
	float fCost;  // 00
	float fHeuristic;     // 04
};

struct EntryList
{
	void AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode(AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* a_entry);
};

struct LookupContext
{
	void* rHeap;  // 00
	void* rNodeData;     // 08
};

struct Table
{
	int32_t AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(uint64_t a_key, float a_weight, LookupContext* a_context, AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink** a_entry);
	AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddNode(uint64_t a_key, void* a_data, float a_weight, float a_value);

	uint64_t unk00;     // 00
	uint64_t unk08;     // 08
	uint64_t unk10;     // 10
	uint64_t NodeHeap_Arena_ppTail;     // 18
	uint64_t NodeHeap_Arena_pCurr;     // 20
	uint64_t NodeHeap_Arena_pAvail;     // 28
	uint64_t NodeHeap_Arena_pCurrAddPos;     // 30
	uint64_t NodeHeap_Arena_pCurrHeadPos;     // 38
	uint64_t unk40;     // 40
	uint64_t unk48;     // 48
	uint64_t unk50;     // 50
	uint64_t AStarNodeMap_pRoot;     // 58
	uint64_t AStarNodeMap_pAvailNodes;     // 60
	EntryList unk68;    // 68
};

AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* Table::AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddNode(uint64_t aiKey, void* aNodeData, float afCost, float afHeuristic)
{
	AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* pastarNode = 0;
	LookupContext context = { &unk10, aNodeData };
	switch (AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(aiKey, afCost, &context, &pastarNode)) {
	case ASTAR_CREATED_NEW_NODE:
		pastarNode->fHeuristic = afHeuristic;
		unk68.AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode(pastarNode);
		return pastarNode;
	case ASTAR_MUST_SET_LINKDATA:
		return pastarNode;
	case ASTAR_OLD_COST_IS_BETTER:
		return 0;
	default:
		return 0;
	}
}
}   // namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddNode

// @f4 0x1424d4860  bspathfinding/astarsearch.h:312
namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode {
void AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode_2(void* object, void* first, void* second, float start, float value);

// Calls AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode_2 with a start of 0 and the given value, passing the other arguments through.
void AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode(void* object, void* aiKey, void* aNodeData, float afHeuristic)
{
    AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode_2(object, aiKey, aNodeData, 0.0f, afHeuristic);
}
}   // namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode

// @f4 0x1424d4880  bspathfinding/astarsearch.h:323
namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode_2 {
struct AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink {
    float fCost;
    float fHeuristic;
};

struct CopyConstructNodeHelper {
    void* rHeap;
    void* rNodeData;
};

struct AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12;
uint32_t AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12* tree, void* key, float weight, CopyConstructNodeHelper* search, AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink** node);

struct NodeHeap;
void AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode(NodeHeap* heap, AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* node);

struct AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12 {
    AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode_2(void* key, void* data, float weight, float value);

    uint8_t unk000[0x10];
    uint8_t nodes[0x58];
    uint8_t heap[0xb8];
    AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* pStartAStarNode;
};

// Finds or inserts the node for the key; a new node takes the value and joins the heap.
AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12::AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode_2(void* aiKey, void* aNodeData, float afCost, float afHeuristic) {
    AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* result = 0;
    AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* node = 0;
    CopyConstructNodeHelper search;
    search.rHeap = nodes;
    search.rNodeData = aNodeData;
    switch (AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(this, aiKey, afCost, &search, &node)) {
    case ASTAR_CREATED_NEW_NODE:
        node->fHeuristic = afHeuristic;
        AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_AddNode(reinterpret_cast<NodeHeap*>(heap), node);
    case ASTAR_MUST_SET_LINKDATA:
        result = node;
        break;
    case ASTAR_OLD_COST_IS_BETTER:
        result = 0;
        break;
    }
    if (!pStartAStarNode) {
        pStartAStarNode = result;
    }
    return result;
}
}   // namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_AddStartNode_2

// @f4 0x1424d4ad0  bscore/bstbtree.h:151
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPathSmootherPOVNode {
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

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPathSmootherPOVNode(Dest* object, BSTBTreePolicy_Node* apNode, uint32_t auiIndex)
{
    memcpy_s(object, 16, &apNode->Entries[auiIndex], 16);
    object->pNode = apNode->unknown540[auiIndex + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSPathSmootherPOVNode

// @f4 0x1424d4b20  bspathfinding/astarnodeheap.h:110
namespace ns_AStarNodeHeap_AllocateNode_BSPathSmootherPOVNode {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct BSPathSmootherPOV
{
    unsigned __int64 unk00;
};

enum ANGLE_DIRECTION
{
    AD_CCW = 0
};

struct BSPathSmootherPOVNode
{
    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& arOther)
        : rPOV(arOther.rPOV)
        , eDir(arOther.eDir)
    {
    }

    const BSPathSmootherPOV& rPOV;
    ANGLE_DIRECTION eDir;
};

struct BSPathSmootherPOVLink
{
    unsigned __int64 unk00[12];
};

template <class Node, class Link>
class AStarNode
{
public:
    AStarNode(const Node& arNodeData)
        : fCost(0.0f)
        , fHeuristic(0.0f)
        , NodeData(arNodeData)
        , iKey(0)
        , pParentAStarNode(nullptr)
        , ppPrevNode(nullptr)
        , pNextNode(nullptr)
    {
    }

    float fCost;
    float fHeuristic;
    Node NodeData;
    Link ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

struct BSTObjectArenaHeapAlloc
{
};

template <class T, class Alloc, unsigned int Capacity>
class BSTObjectArena : public Alloc
{
private:
    struct Page
    {
        Page* pNext;
        unsigned __int64 unk08;
    };

    void* Reserve();

public:
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;

    template <class U>
    T* Allocate(const U& arU0);
};

// src: PC_PDB_2019 0x1424d4b20
template <class T, class Alloc, unsigned int Capacity>
template <class U>
T* BSTObjectArena<T, Alloc, Capacity>::Allocate(const U& arNodeData)
{
    return new (Reserve()) T(arNodeData);
}

template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*
BSTObjectArena<AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>, BSTObjectArenaHeapAlloc, 512>::Allocate<BSPathSmootherPOVNode>(const BSPathSmootherPOVNode& arU0);
}   // namespace ns_AStarNodeHeap_AllocateNode_BSPathSmootherPOVNode

// @f4 0x1424d4b80  bspathfinding/astarsearch.h:489
namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_BuildNodePath {


template <class N, class L>
class AStarQueue
{
public:
    AStarNode<N, L>* PopFront();
    __int64 data[0x15];
};

class BSPrecisionTimer
{
public:
    static __int64 GetTimer();

    __int64 iStartTime;      // 0x00
    __int64 iTargetTime;      // 0x08
};


template <class N, class L, int Size>
class AStarSearch : public AStarSearchBase
{
public:
    virtual ~AStarSearch();
    AStarNode<N, L>* BuildNodePath();
    bool BuildPathStep();

    char pad10[0x68 - 0x10];
    AStarQueue<N, L> SearchQueue;           // 0x68
    AStarNode<N, L>* pBestNodeSoFar;        // 0x110
    AStarNode<N, L>* pLastSearchedNode;     // 0x118
    AStarNode<N, L>* pStartAStarNode;       // 0x120
    BSPrecisionTimer SearchTimer;           // 0x128
};

// src: PC_PDB_2019 0x1424d4b80
template <>
AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* AStarSearch<BSPathSmootherPOVNode, BSPathSmootherPOVLink, 12>::BuildNodePath()
{
    if (!pLastSearchedNode)
        pBestNodeSoFar = pLastSearchedNode = SearchQueue.PopFront();
    AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>* result = 0;
    bool done = false;
    while (!done)
    {
        if (!pLastSearchedNode)
            done = true;
        else if (SearchTimer.iTargetTime && BSPrecisionTimer::GetTimer() - SearchTimer.iStartTime > SearchTimer.iTargetTime)
            done = true;
        else if (BuildPathStep())
        {
            result = pBestNodeSoFar;
            done = true;
        }
    }
    return result;
}
}   // namespace ns_AStarSearch_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_BuildNodePath

// @f4 0x1424d4c00  bspathfinding/astarsearch.h:502
void* AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_PopFront(void* member);

// Creates the object's cached entry from its member at +0x68 (AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_PopFront) unless it exists; stores it at +0x118
// and +0x110.
void AStarSearch_BuildPathStart_BSPathSmootherPOVNode(layout::AStarSearch_BSPathSmootherPOVNode* object)
{
    if (!object->pLastSearchedNode) {
        void* entry = AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_PopFront(&object->SearchQueue);
        object->pLastSearchedNode = reinterpret_cast<layout::AStarNode_BSPathSmootherPOVNode*>(entry);
        object->pBestNodeSoFar = reinterpret_cast<layout::AStarNode_BSPathSmootherPOVNode*>(entry);
    }
}

// @f4 0x1424d4e20  bspathfinding/astarsearch.h:237
int64_t BSPrecisionTimer_GetTimer();  // the current tick count

// Answers whether the timer's limit (+0x130) is set and more ticks than that have passed since its start (+0x128).
bool AStarSearch_CheckSearchTimer_BSPathSmootherPOVNode(layout::AStarSearch_BSPathSmootherPOVNode* object)
{
    int64_t limit = object->SearchTimer.iTargetTime;
    if (limit && BSPrecisionTimer_GetTimer() - object->SearchTimer.iStartTime > object->SearchTimer.iTargetTime) {
        return true;
    }
    return false;
}

// @f4 0x1424d4e60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSPathSmootherPOV_BSScrapArrayAllocator_Clear

// @f4 0x1424d4e90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_BSPathSmootherPOVNode {
// BSTArray_Clear_BSPathSmootherPOVNode: empties a small array that has a block: frees the block when asked, and zeroes the count.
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
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
};

struct BSTArray {
    void BSTArray_Clear_BSPathSmootherPOVNode(bool a_freeMemory);

    SmallArrayAllocator ExtendedBuffer;  // 00
    BSTArrayBase              base;       // 68
};

void BSTArray::BSTArray_Clear_BSPathSmootherPOVNode(bool abFreeMemory)
{
    if (ExtendedBuffer.Data()) {
        if (abFreeMemory) {
            ExtendedBuffer.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSPathSmootherPOVNode

// @f4 0x1424d4ed0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSNavmesh_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSNavmesh_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSNavmesh_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSNavmesh_BSScrapArrayAllocator_Clear

// @f4 0x1424d4f00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_AngleSinCosArc_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_AngleSinCosArc_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_Clear

// @f4 0x1424d4f30  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_Clear

// @f4 0x1424d4f60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Clear(bool abFreeMemory)
{
    if (unk08) {
        if (abFreeMemory) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Clear

// @f4 0x1424d4f90  bscore/BSTArray.inl:1188
struct BufferHolder
{
    void* pScrapHeap;
    void* pBuffer;
    int uiAllocSize;
    int unk14;
    int iSize;
    void BSScrapArrayAllocator_Deallocate();
    void BSTArray_PathEdgeVert_BSScrapArrayAllocator_Clear(bool release);
};

// Empties the holder when it has a buffer: frees the buffer first when release is set, then clears the count.
void BufferHolder::BSTArray_PathEdgeVert_BSScrapArrayAllocator_Clear(bool release)
{
    if (pBuffer)
    {
        if (release)
            BSScrapArrayAllocator_Deallocate();
        iSize = 0;
    }
}

// @f4 0x1424d4fc0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSPathSmootherPOVNode {
struct Item {
    uint8_t data[0x98];
};

struct Page {
    Item cBuffer[512];
    Page* pNext;
};


struct BSTObjectArena {
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    Item* pCurrAddPos;
    Item* pCurrHeadPos;
    uint32_t Size;

    // src: reasoned name
    void Clear(bool freeChunks);
};


extern "C" void __fastcall BSTObjectArenaHeapAlloc_Deallocate(BSTObjectArena* q, Page* page);

// Drains remaining items and releases or recycles queued pages.
void BSTObjectArena::Clear(bool abFreeMemory) {
    while (Size != 0) {
        ++pCurrHeadPos;
        if (pCurrHeadPos >= pHead->cBuffer + 512) {
            Page* nxt = pHead->pNext;
            if (pHead == pCurr) {
                pCurrAddPos = NULL;
                pCurrHeadPos = NULL;
                ppTail = &pHead;
                pCurr = NULL;
            } else {
                pCurrHeadPos = (Item*)nxt;
            }
            if (abFreeMemory) {
                BSTObjectArenaHeapAlloc_Deallocate(this, pHead);
            } else {
                pHead->pNext = pAvail;
                pAvail = pHead;
            }
            pHead = nxt;
        }
        --Size;
    }
    while (pHead) {
        Page* nxt = pHead->pNext;
        if (pHead == pCurr) {
            pCurrAddPos = NULL;
            pCurrHeadPos = NULL;
            ppTail = &pHead;
            pCurr = NULL;
        } else {
            pCurrHeadPos = (Item*)nxt;
        }
        if (abFreeMemory) {
            BSTObjectArenaHeapAlloc_Deallocate(this, pHead);
        } else {
            pHead->pNext = pAvail;
            pAvail = pHead;
        }
        pHead = nxt;
    }
    pCurr = NULL;
    pCurrAddPos = NULL;
    pCurrHeadPos = NULL;
    ppTail = &pHead;
    if (abFreeMemory) {
        while (pAvail) {
            Page* pnext = pAvail->pNext;
            BSTObjectArenaHeapAlloc_Deallocate(this, pAvail);
            pAvail = pnext;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSPathSmootherPOVNode

// @f4 0x1424d50f0  bscore/BSTObjectArena.h:346
void BSTObjectArena_RemoveHeadPage_BSPathSmootherPOVNode(void* allocator, bool);

// Steps the allocator's cursor (+0x28) by one 0x98-byte item; past the end of the 0x13000-byte block (+0x0) moves on
// with BSTObjectArena_RemoveHeadPage_BSPathSmootherPOVNode. Lowers the count at +0x30 either way.
void BSTObjectArena_ClearFront_BSPathSmootherPOVNode(char** allocator, bool abFreeMemory)
{
    char* blockEnd = allocator[0] + 0x13000;
    char*& cursor = allocator[5];
    cursor += 0x98;
    if (cursor >= blockEnd) {
        BSTObjectArena_RemoveHeadPage_BSPathSmootherPOVNode(allocator, abFreeMemory);
    }
    --*reinterpret_cast<uint32_t*>(allocator + 6);
}

// @f4 0x1424d5130  bscore/bstbtree.h:401
namespace ns_BSTBTreePolicy_ClearImpl_BSPathSmootherPOVNode {
// BSTBTreePolicy_ClearImpl_BSPathSmootherPOVNode: empties a block pool: BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode clears what hangs from its root; when asked to release, every block
// of its chain (linked at +0x540) is given back (BSTObjectArenaHeapAlloc_Deallocate); the count goes to 0. The pool and its blocks are
// private stand-ins in own words.

struct PoolBlock
{
    uint8_t unknown000[0x540];
    PoolBlock* next;
};

struct PoolRoot
{
    uint8_t unknown000[0x8];
};

struct BSTBTreePolicy
{
    void BSTBTreePolicy_ClearImpl_BSPathSmootherPOVNode(bool abFreeMemory);
    void BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(PoolRoot* root, uint32_t* scratch, bool release);
    void BSTObjectArenaHeapAlloc_Deallocate(PoolBlock* block);   // gives a block back

    uint32_t uiActiveEntry;
    uint8_t unknown004[0x4];
    PoolRoot pRoot;
    PoolBlock* pAvailNodes;
};

void BSTBTreePolicy::BSTBTreePolicy_ClearImpl_BSPathSmootherPOVNode(bool abFreeMemory)
{
    uint32_t scratch;
    BSTBTreePolicy_ClearNode_BSPathSmootherPOVNode(&pRoot, &scratch, abFreeMemory);
    if (abFreeMemory)
    {
        PoolBlock* block = pAvailNodes;
        while (block)
        {
            PoolBlock* freed = block;
            block = block->next;
            BSTObjectArenaHeapAlloc_Deallocate(freed);
        }
    }
    uiActiveEntry = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSPathSmootherPOVNode

// @f4 0x1424d5190  bspathfinding/astarsearch.h:695
namespace ns_CopyConstructNodeHelper_Create_BSPathSmootherPOVNode {
// src: PC_PDB_2019 0x1424d5190


enum ANGLE_DIRECTION
{
    AD_CCW,
    AD_CW
};

struct BSPathSmootherPOVNode
{
    const BSPathSmootherPOV* rPOV;  // +0x00
    ANGLE_DIRECTION eDir;           // +0x08

    BSPathSmootherPOVNode(const BSPathSmootherPOVNode& arOther)
        : rPOV(arOther.rPOV), eDir(arOther.eDir)
    {
    }
};


template <class TNode, class TLink>
class AStarNode;

template <class TNode, class TLink, int uiBlockSize>
class AStarNodeHeap;

// One page buffer of AStarNode objects; Reserve hands out the next slot.
template <class T, class TAlloc, int uiBlockSize>
class BSTObjectArena
{
    template <class TNode, class TLink, int uiHeapBlockSize>
    friend class AStarNodeHeap;

private:
    void* Reserve();
};

template <class TNode, class TLink, int uiBlockSize>
class AStarNodeHeap
{
public:
    AStarNode<TNode, TLink>* Reserve()
    {
        return static_cast<AStarNode<TNode, TLink>*>(Arena.Reserve());
    }

private:
    BSTObjectArena<AStarNode<TNode, TLink>, BSTObjectArenaHeapAlloc, uiBlockSize> Arena;  // +0x00
};

template <class TNode, class TLink>
class AStarNode
{
public:
    AStarNode(const TNode& arNodeData)
        : fCost(0.0f),
          fHeuristic(0.0f),
          NodeData(arNodeData),
          iKey(0),
          pParentAStarNode(0),
          ppPrevNode(0),
          pNextNode(0)
    {
    }

    float fCost;                   // +0x00
    float fHeuristic;              // +0x04
    TNode NodeData;                // +0x08
    TLink ParentLink;              // +0x18
    unsigned __int64 iKey;         // +0x78
    AStarNode* pParentAStarNode;   // +0x80
    AStarNode** ppPrevNode;        // +0x88
    AStarNode* pNextNode;          // +0x90
};

template <class TNode, class TLink>
struct CopyConstructNodeHelper
{
    AStarNodeHeap<TNode, TLink, 512>& rHeap;  // +0x00
    const TNode& rNodeData;                   // +0x08

    AStarNode<TNode, TLink>* Create() const;
};

template <class TNode, class TLink>
AStarNode<TNode, TLink>* CopyConstructNodeHelper<TNode, TLink>::Create() const
{
    // Q14: the pointer local keeps the node data live across Reserve, as the original does.
    const TNode* pData = &rNodeData;
    AStarNode<TNode, TLink>* pNode = rHeap.Reserve();
    return pNode ? new (pNode) AStarNode<TNode, TLink>(*pData) : 0;
}

template struct CopyConstructNodeHelper<BSPathSmootherPOVNode, BSPathSmootherPOVLink>;
}   // namespace ns_CopyConstructNodeHelper_Create_BSPathSmootherPOVNode

// @f4 0x1424d51f0  bscore/bstbtree.h:1122
namespace ns_BSTBTreePolicy_DeleteNode_BSPathSmootherPOVNode {
void BSTObjectArenaHeapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BSPathSmootherPOVNode(void* apArg1, void* apNode, uint8_t abFreeMemory)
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
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSPathSmootherPOVNode

// @f4 0x1424d52a0  bspathfinding/AngleSinCos.h:198

extern float AngleSinCos_fAngleSinCosDefaultToleranceC;

static inline float InverseSquareRoot(float value)
{
    const float half = value * 0.5f;
    union { float f; int i; } u;
    u.f = value;

    u.i = 0x5f3759df - (u.i >> 1);
    const float estimate = u.f;
    return estimate * (1.5f - half * estimate * estimate);
}

// src: PC_PDB_2019 0x1424d52a0
void AngleSinCos::DivideBy2()
{
    const float fcos = fCos + 1.0f;
    const float fsin = fSin;
    const float inverseLength = InverseSquareRoot(fsin * fsin + fcos * fcos);
    if (inverseLength >= AngleSinCos_fAngleSinCosDefaultToleranceC * AngleSinCos_fAngleSinCosDefaultToleranceC)
    {
        fCos = fcos * inverseLength;
        fSin = fsin * inverseLength;
    }
    else
    {
        fCos = 0.0f;
        fSin = 1.0f;
    }
}

// @f4 0x1424d5340  bspathfinding/AngleSinCos.h:180
// src: reasoned - atan2f(self[1], self[0])
float AngleSinCos_GetAngle(AngleSinCos* self)
{
    return atan2f(self->fSin, self->fCos);
}

// @f4 0x1424d53f0  bscore/bstbtree.h:338
namespace ns_BSTBTreePolicy_GetAtImpl_BSPathSmootherPOVNode {
struct AStarSearch_MapEntry
{
    uint64_t First;    // 00
    uint64_t Second;  // 08
};

struct BSTBTreePolicy_Node
{
    AStarSearch_MapEntry Entries[84];   // 000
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
bool BSTBTreePolicy_GetAtImpl_BSPathSmootherPOVNode(const BSTBTreePolicy* map, const uint64_t& arKey, uint64_t& arValue)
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
}   // namespace ns_BSTBTreePolicy_GetAtImpl_BSPathSmootherPOVNode

// @f4 0x1424d5570  bspathfinding/AngleSinCos.h:480
float AngleSinCosArc_GetAngleLength(void* object, float value);

// Returns AngleSinCosArc_GetAngleLength's result for the value, scaled by the value again.
float AngleSinCosArc_GetLength(void* object, float afRadius)
{
    return AngleSinCosArc_GetAngleLength(object, afRadius) * afRadius;
}

// @f4 0x1424d56b0  bspathfinding/astarsearch.h:733
namespace ns_AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOV {
struct CopyConstructNodeHelper {
    void* rHeap;
    void* rNodeData;
};

void AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(void* object, void* first, void* second, CopyConstructNodeHelper* pair, void* fourth);

// Calls AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper with a local pair of the object's member at +0x10 and the third argument.
void AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOV(char* object, void* aiKey, void* afCost, void* arNodeData, void* arpRetNode)
{
    CopyConstructNodeHelper constructNodeHelper;
    constructNodeHelper.rHeap = object + 0x10;
    constructNodeHelper.rNodeData = arNodeData;
    AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_12_CopyConstructNodeHelper(object, aiKey, afCost, &constructNodeHelper, arpRetNode);
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_BSPathSmootherPOV

// @f4 0x1424d5860  bscore/BSTArray.inl:1478
namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_MoveItems {
struct Array : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// Moves `count` 0x14-byte items of the array at +0x8 from index `source` to index `target`.
void BSTArray_AngleSinCosArc_BSScrapArrayAllocator_MoveItems(char* object, uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    Array* array = reinterpret_cast<Array*>(object + 8);
    array->MoveItems(array->data, aiDestIndex, aiSrcIndex, aiCount, 0x14);
}
}   // namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_MoveItems

// @f4 0x1424d5890  bscore/bstbtree.h:952
namespace ns_BSTBTreePolicy_MoveToNode_BSPathSmootherPOVNode {
// BSTBTreePolicy_MoveToNode_BSPathSmootherPOVNode: copies a run of slots from one store to another: count entries of the first array (16 bytes each)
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

void BSTBTreePolicy_MoveToNode_BSPathSmootherPOVNode(BSTBTreePolicy_Node* apDestNode, uint32_t auiDestIndex, const BSTBTreePolicy_Node* apSourceNode, uint32_t auiSourceIndex,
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
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSPathSmootherPOVNode

// @f4 0x1424d5930  bscore/bstbtree.h:1100
namespace ns_BSTBTreePolicy_NewNode_BSPathSmootherPOVNode {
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

BSTBTreePolicy_Node* BSTBTreePolicy_NewNode_BSPathSmootherPOVNode(BSTBTreePolicy* container)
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
}   // namespace ns_BSTBTreePolicy_NewNode_BSPathSmootherPOVNode

// @f4 0x1424d5990  bspathfinding/astarqueue.h:131
namespace ns_AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_PopFront {


template <class TNode, class TEdge>
class AStarNode {
public:
    float fCost;
    float fHeuristic;
    TNode NodeData;
    TEdge ParentLink;
    unsigned __int64 iKey;
    AStarNode* pParentAStarNode;
    AStarNode** ppPrevNode;
    AStarNode* pNextNode;
};

template <class TNode, class TEdge>
class AStarQueue {
public:
    float fMaxFitness;
    AStarNode<TNode, TEdge>* Buckets[20];

    // src: PC_PDB_2019 0x1424d5990
    AStarNode<TNode, TEdge>* PopFront();
};

template <class TNode, class TEdge>
AStarNode<TNode, TEdge>* AStarQueue<TNode, TEdge>::PopFront()
{
    AStarNode<TNode, TEdge>* pret = 0;
    for (unsigned int i = 0; i < 20; ++i) {
        AStarNode<TNode, TEdge>** p = Buckets + i;
        if (*p) {
            pret = *p;
            if (pret->pNextNode) {
                pret->pNextNode->ppPrevNode = p;
                *p = (*p)->pNextNode;
            } else {
                *p = 0;
            }
            pret->ppPrevNode = 0;
            pret->pNextNode = 0;
            break;
        }
    }
    return pret;
}

template AStarNode<BSPathSmootherPOVNode, BSPathSmootherPOVLink>*
AStarQueue<BSPathSmootherPOVNode, BSPathSmootherPOVLink>::PopFront();
}   // namespace ns_AStarQueue_BSPathSmootherPOVNode_BSPathSmootherPOVLink_PopFront

// @f4 0x1424d5a00  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_QAllocSize {
struct BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int uiAllocSize;
};
int BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_QAllocSize(const BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator* record)
{
    return record->uiAllocSize;
}
}   // namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_QAllocSize

// @f4 0x1424d5a10  bscore/BSTArray.inl:367
namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_QAllocSize {
struct BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int uiAllocSize;
};
int BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_QAllocSize(const BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator* record)
{
    return record->uiAllocSize;
}
}   // namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_QAllocSize

// @f4 0x1424d5a20  bspathfinding/bspathsmootherpovdata.h:66
bool BSPathSmootherPOV_QAvoidActor(const BSPathSmootherPOV* value)
{
    return value->eType == 0x5u;
}

// @f4 0x1424d5a30  bspathfinding/AStarNode.h:192
namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QCost {
struct AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink {
    float fCost;
};

float AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QCost(AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink* self) {
    return self->fCost;
}
}   // namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QCost

// @f4 0x1424d5a40  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_QEmpty_AStarNode {
// BSTObjectArena_QEmpty_AStarNode: whether the 32-bit value at +0x30 is zero.
// src: reasoned (name unknown)
struct BSTObjectArena {
    uint64_t pHead;  // 00
    uint64_t ppTail;  // 08
    uint64_t pCurr;  // 10
    uint64_t pAvail;  // 18
    uint64_t pCurrAddPos;  // 20
    uint64_t pCurrHeadPos;  // 28
    uint32_t Size;  // 30

    bool BSTObjectArena_QEmpty_AStarNode();
};

bool BSTObjectArena::BSTObjectArena_QEmpty_AStarNode()
{
    return Size == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_AStarNode

// @f4 0x1424d5a50  bspathfinding/AStarNode.h:221
// Returns the sum of the two floats at the start of the object (the second plus the first).
float AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QFitness(const layout::AStarNode_BSPathSmootherPOVNode* pair)
{
    return pair->fHeuristic + pair->fCost;
}

// @f4 0x1424d5a60  bspathfinding/bspathsmootherpovdata.h:59
bool BSPathSmootherPOV_QGoal(const BSPathSmootherPOV* value)
{
    return value->eType == 0x3u;
}

// @f4 0x1424d5a70  bspathfinding/bspathsmootherpovdata.h:69
bool BSPathSmootherPOV_QGoalAvoidHelper(const BSPathSmootherPOV* value)
{
    return value->eType == 0x9u;
}

// @f4 0x1424d5a80  bspathfinding/bspathsmootherpovdata.h:65
bool BSPathSmootherPOV_QGoalEdgeHelper(const BSPathSmootherPOV* value)
{
    return value->eType == 0x7u;
}

// @f4 0x1424d5a90  bspathfinding/AStarNode.h:206
struct LocalS { float fCost; float fHeuristic; };
float AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QHeuristic(LocalS* self) { return self->fHeuristic; }

// @f4 0x1424d5aa0  bscore/bstsingleton.h:341
extern void* BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS;

bool BSTSingletonExplicit_IStaticAvoidNodeManager_QInitialized()
{
    return BSTSingletonExplicit_IStaticAvoidNodeManager_QinstancePtr_pInstanceS != 0;
}

// @f4 0x1424d5ab0  bspathfinding/astarsearch.h:139
namespace ns_AStarSearch_MapEntry_QKey {
struct AStarSearch_MapEntry
{
    uint64_t First; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t AStarSearch_MapEntry_QKey(const AStarSearch_MapEntry* object)
{
    return object->First;
}
}   // namespace ns_AStarSearch_MapEntry_QKey

// @f4 0x1424d5ac0  bscore/bstbtree.h:180
// Returns pointer `index` of the pointer table at offset 0x540 of the object.
void* BSTBTreePolicy_Node_QLeftEntryNode_uint64(void* object, unsigned int index)
{
    return reinterpret_cast<void**>(static_cast<char*>(object) + 0x540)[index];
}

// @f4 0x1424d5ad0  bspathfinding/bspathsmootherpovdata.h:60
namespace ns_BSPathSmootherPOV_QLeftVert {
struct BSPathSmootherPOV {
    int eType;
    bool QLeftVert();
};

bool BSPathSmootherPOV::QLeftVert() { return eType == ::BSPathSmootherPOV::POV_TYPE_LEFT_VERTEX; }
}   // namespace ns_BSPathSmootherPOV_QLeftVert

// @f4 0x1424d5ae0  bspathfinding/AStarNode.h:154
namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QNodeData {
struct UnkObject {
    uint64_t unk00;
    unsigned char NodeData[0x10];
};

void* AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QNodeData(UnkObject* self) {
    return self->NodeData;
}
}   // namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QNodeData

// @f4 0x1424d5af0  bspathfinding/AStarNode.h:179
namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QParentLink {
struct UnkObject {
    uint64_t unk00;
    uint64_t NodeData_rPOV;
    uint64_t unk10;
    unsigned char ParentLink[0x60];
};

void* AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QParentLink(UnkObject* self) {
    return self->ParentLink;
}
}   // namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QParentLink

// @f4 0x1424d5b00  bspathfinding/AStarNode.h:173
namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QParentLink_2 {
struct UnkObject {
    uint64_t unk00;
    uint64_t NodeData_rPOV;
    uint64_t unk10;
    unsigned char ParentLink[0x60];
};

void* AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QParentLink_2(UnkObject* self) {
    return self->ParentLink;
}
}   // namespace ns_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOVLink_QParentLink_2

// @f4 0x1424d5b10  bscore/bstbtree.h:184
// Returns the pointer that follows entry `index` in the pointer table at offset 0x540 of the object.
void* BSTBTreePolicy_Node_QRightEntryNode_uint64(void* object, unsigned int index)
{
    return reinterpret_cast<void**>(static_cast<char*>(object) + 0x540)[index + 1];
}

// @f4 0x1424d5b20  bspathfinding/bspathsmootherpovdata.h:61
bool BSPathSmootherPOV_QRightVert(const BSPathSmootherPOV* value)
{
    return value->eType == 0x1u;
}

// @f4 0x1424d5b30  bspathfinding/astarsearch.h:211
// Answers whether the object's pointer at offset 0x118 is null.
bool AStarSearch_QSearchFinished(layout::AStarSearch_BSPathSmootherPOVNode* object)
{
    return object->pLastSearchedNode == 0;
}

// @f4 0x1424d5b40  bspathfinding/astarsearch.h:210
struct Obj {
    char m_pad_0x0[0x118];
    void* pLastSearchedNode;
};

bool AStarSearch_QSearchStarted(Obj* self) { return self->pLastSearchedNode != 0; }

// @f4 0x1424d5b50  bspathfinding/bspathsmootherpovdata.h:58
bool BSPathSmootherPOV_QStart(const BSPathSmootherPOV* value)
{
    return value->eType == 0x2u;
}

// @f4 0x1424d5b60  bspathfinding/bspathsmootherpovdata.h:68
bool BSPathSmootherPOV_QStartAvoidHelper(const BSPathSmootherPOV* value)
{
    return value->eType == 0x8u;
}

// @f4 0x1424d5b70  bspathfinding/bspathsmootherpovdata.h:64
bool BSPathSmootherPOV_QStartEdgeHelper(const BSPathSmootherPOV* value)
{
    return value->eType == 0x6u;
}

// @f4 0x1424d5b80  bspathfinding/astarsearch.h:141
namespace ns_AStarSearch_MapEntry_QValue {
struct AStarSearch_MapEntry {
    uint64_t First;
    void* Second;
};

void* AStarSearch_MapEntry_QValue(AStarSearch_MapEntry* self) {
    return self->Second;
}
}   // namespace ns_AStarSearch_MapEntry_QValue

// @f4 0x1424d5b90  bspathfinding/bspathsmootherpovdata.h:62
bool BSPathSmootherPOV_QVert(const BSPathSmootherPOV* value)
{
    return static_cast<unsigned int>(value->eType) <= 0x1u;
}

// @f4 0x1424d5ba0  bscore/BSTArray.inl:1146
namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_RemoveFast {
class BSTArray_AngleSinCosArc_BSScrapArrayAllocator
{
public:
	void BSTArray_AngleSinCosArc_BSScrapArrayAllocator_RemoveFast(uint32_t index, uint32_t count);

	char pad00[0x8];
	void* pBuffer;                 // 0x08
	char pad10[0x18 - 0x10];
	BSTArrayBase base;          // 0x18
};

void BSTArray_AngleSinCosArc_BSScrapArrayAllocator::BSTArray_AngleSinCosArc_BSScrapArrayAllocator_RemoveFast(uint32_t aiIndex, uint32_t aiHowMany)
{
	uint32_t moved = aiHowMany;
	uint32_t tail = base.size - aiIndex - aiHowMany;
	if (tail < moved)
		moved = tail;
	uint32_t newEnd = base.size - moved;
	base.MoveItems(pBuffer, aiIndex, newEnd, moved, 0x14);
	base.size -= aiHowMany;
}
}   // namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_RemoveFast

// @f4 0x1424d5c00  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSPathSmootherPOVNode {
// The page allocator of an object arena: pages from the game heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaHeapAlloc {
public:
    // BSTObjectArenaHeapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void BSTObjectArenaHeapAlloc_Deallocate(void* block);
};

// A stand-in for AStarNode<BSPathSmootherPOVNode,BSPathSmootherPOVLink> (152 bytes, read from the page size).  src: reasoned
struct AStarNodeBSPathSmootherPOVNodeBSPathSmootherPOVLinkItem {
    uint8_t bytes[0x98];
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

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pCurrAddPos;
    T* pCurrHeadPos;
    uint32_t Size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<AStarNodeBSPathSmootherPOVNodeBSPathSmootherPOVLinkItem, BSTObjectArenaHeapAlloc, 512>::RemoveHeadPage(bool abFreeMemory)
{
    Page* page = pHead;
    Page* pnext = page->pNext;
    if (page == pCurr) {
        ppTail = &pHead;
        pCurrAddPos = 0;
        pCurrHeadPos = 0;
        pCurr = 0;
    } else {
        pCurrHeadPos = pnext->cBuffer;
    }
    if (abFreeMemory) {
        BSTObjectArenaHeapAlloc_Deallocate(page);
        pHead = pnext;
    } else {
        page->pNext = pAvail;
        pAvail = pHead;
        pHead = pnext;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSPathSmootherPOVNode

// @f4 0x1424d5cd0  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSPathSmootherPOVNode {
struct ArenaEntry
{
    std::aligned_storage<0x98, 8>::type entryState;
};

struct BSTObjectArena_Page
{
    ArenaEntry cBuffer[512];
    BSTObjectArena_Page* pNext;
};

struct BSTObjectArena
{
    BSTObjectArena_Page* pHead;
    BSTObjectArena_Page** ppTail;
    BSTObjectArena_Page* pCurr;
    BSTObjectArena_Page* pAvail;
    ArenaEntry* pCurrAddPos;
    ArenaEntry* pCurrHeadPos;
    uint32_t Size;
};

BSTObjectArena_Page* BSTObjectArenaHeapAlloc_Allocate(BSTObjectArena* arena, uint32_t size);

ArenaEntry* BSTObjectArena_Reserve_BSPathSmootherPOVNode(BSTObjectArena* arena)
{
    BSTObjectArena_Page* active = arena->pCurr;
    if (!active || arena->pCurrAddPos == active->cBuffer + 512)
    {
        BSTObjectArena_Page* block = arena->pAvail;
        if (block)
        {
            arena->pAvail = block->pNext;
        }
        else
        {
            block = BSTObjectArenaHeapAlloc_Allocate(arena, sizeof(BSTObjectArena_Page));
        }

        if (block)
        {
            block->pNext = 0;
            *arena->ppTail = block;
            arena->ppTail = &block->pNext;
        }

        arena->pCurr = block;
        arena->pCurrAddPos = block ? block->cBuffer : 0;
        if (!arena->pCurrHeadPos)
        {
            arena->pCurrHeadPos = arena->pCurrAddPos;
        }
    }

    ArenaEntry* presult = arena->pCurrAddPos;
    ++arena->Size;
    arena->pCurrAddPos = presult + 1;
    return presult;
}
}   // namespace ns_BSTObjectArena_Reserve_BSPathSmootherPOVNode

// @f4 0x1424d5e50  bscore/bstbtree.h:259
namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2 {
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
void* BSTObjectArenaHeapAlloc_Allocate(BSTBTreePolicy* tree, uint32_t blockSize);
bool BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV(BSTBTreePolicy* tree, BSTBTreePolicy_Node* node, uint32_t& splitNeeded,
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
            node = (BSTBTreePolicy_Node*)BSTObjectArenaHeapAlloc_Allocate(this, 0x800);
            uiAllocatedSize += 0x54;
        }
        return node;
    }
};

bool BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2(BSTBTreePolicy* tree, const TreeKey& arKey, const uint64_t& arValue) {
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
    bool inserted = BSTBTreePolicy_InsertEntry_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV(tree, oldRoot, splitNeeded, split, arKey, arValue, position, false);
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
}   // namespace ns_BSTBTreePolicy_SetAtImpl_uint64_AStarNode_BSPathSmootherPOVNode_BSPathSmootherPOV_2

// @f4 0x1424d6010  bscore/bstbtree.h:883
namespace ns_BSTBTreePolicy_ShiftRight_BSPathSmootherPOVNode {
extern "C" __declspec(dllimport) int __cdecl memmove_s(void* destination, size_t destinationSize, const void* source,
                                                        size_t count);

// Shifts count elements starting at index up by one slot.
template <class T>
inline void ShiftUp(T* items, uint32_t index, uint32_t count)
{
    memmove_s(items + index + 1, count * sizeof(T), items + index, count * sizeof(T));
}

// A 16-byte entry.
struct Entry16
{
    uint64_t first;
    uint64_t second;
};

// Two parallel fixed arrays: 16-byte entries and their 8-byte keys.
struct BSTBTreePolicy_Node
{
    Entry16 Entries[84];
    uint64_t pad540;
    uint64_t keys[84];  // 0x548

    void BSTBTreePolicy_ShiftRight_BSPathSmootherPOVNode(uint32_t first, uint32_t last);
};

// Shifts the entries and keys in [first, last) up by one slot.
void BSTBTreePolicy_Node::BSTBTreePolicy_ShiftRight_BSPathSmootherPOVNode(uint32_t auiStart, uint32_t auiEnd)
{
    uint32_t count = auiEnd - auiStart;
    if (count != 0)
    {
        ShiftUp(Entries, auiStart, count);
        size_t index = auiStart;
        memmove_s(&keys[index + 1], count * sizeof(uint64_t), &keys[index], count * sizeof(uint64_t));
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSPathSmootherPOVNode

// @f4 0x1424d6090  bscore/BSTArray.inl:1300
namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_Swap {
struct BSTArray_AngleSinCosArc_BSScrapArrayAllocator { char pad00[0x8]; void* pBuffer; };   // the members used here

struct Item {
    char bytes[0x14];
};

void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Swaps two 0x14-byte items of the array whose storage is at +0x8, through a scratch item on the stack.
void BSTArray_AngleSinCosArc_BSScrapArrayAllocator_Swap(BSTArray_AngleSinCosArc_BSScrapArrayAllocator* array, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Item* items = reinterpret_cast<Item*>(array->pBuffer);
    char scratch[0x14];
    BSTArrayInternal_SwapElements(&items[aiIndex1], &items[aiIndex2], scratch, 0x14);
}
}   // namespace ns_BSTArray_AngleSinCosArc_BSScrapArrayAllocator_Swap

// @f4 0x1424d60d0  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_Swap {
struct BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator { char pad00[0x8]; void* pBuffer; };   // the members used here

struct Item {
    char bytes[0x60];
};

void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Swaps two 0x60-byte items of the array whose storage is at +0x8, through a scratch item on the stack.
void BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_Swap(BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator* array, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Item* items = reinterpret_cast<Item*>(array->pBuffer);
    char scratch[0x60];
    BSTArrayInternal_SwapElements(&items[aiIndex1], &items[aiIndex2], scratch, 0x60);
}
}   // namespace ns_BSTArray_BSPathSmootherPOVLink_BSScrapArrayAllocator_Swap

// @f4 0x1424d6120  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Swap {
struct BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator { char pad00[0x8]; void* pBuffer; };   // the members used here

struct Item {
    char bytes[0x10];
};

void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Swaps two 16-byte items of the array whose storage is at +0x8, through a scratch item on the stack.
void BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Swap(BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator* array, uint32_t aiIndex1, uint32_t aiIndex2)
{
    Item* items = reinterpret_cast<Item*>(array->pBuffer);
    char scratch[0x10];
    BSTArrayInternal_SwapElements(&items[aiIndex1], &items[aiIndex2], scratch, 0x10);
}
}   // namespace ns_BSTArray_BSPathSmootherPOVNode_BSScrapArrayAllocator_Swap

// @f4 0x1424d6160  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_AngleSinCosArc_20_Swap {
extern "C" void BSTArrayInternal_SwapElements(void* first, void* second, void* temporary, uint32_t size);

// src: reasoned name — swaps one 20-byte element through a temporary buffer.
void SwapElement(void* apItem1, void* apItem2)
{
    char tempBuffer[0x14];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 0x14);
}
}   // namespace ns_BSTArrayInternal_SwapItems_AngleSinCosArc_20_Swap

// @f4 0x1424d6180  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BSPathSmootherPOVLink_96_Swap {
void BSTArrayInternal_SwapElements(void* target, void* source, void* scratch, uint32_t itemSize);

// Calls BSTArrayInternal_SwapElements for 0x60-byte items with room for one item on the stack.
void BSTArrayInternal_SwapItems_BSPathSmootherPOVLink_96_Swap(void* apItem1, void* apItem2)
{
    char tempBuffer[0x60];
    BSTArrayInternal_SwapElements(apItem1, apItem2, tempBuffer, 0x60);
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSPathSmootherPOVLink_96_Swap

// @f4 0x1424d61a0  bscore/BSTArray.inl:1231
namespace ns_BSTArrayInternal_SwapItems_BSPathSmootherPOVNode_16_Swap {
// A 16-byte array element.
struct Element16
{
    uint64_t first;
    uint64_t second;
};

struct ArrayStorage;

void BSTArrayInternal_SwapElements(ArrayStorage* array, uint32_t index, Element16* scratch, uint32_t itemSize);

// Calls the shared array code for 16-byte elements, giving it a scratch element on the stack.
void BSTArrayInternal_SwapItems_BSPathSmootherPOVNode_16_Swap(ArrayStorage* apItem1, uint32_t apItem2)
{
    Element16 tempBuffer;
    BSTArrayInternal_SwapElements(apItem1, apItem2, &tempBuffer, sizeof(tempBuffer));
}
}   // namespace ns_BSTArrayInternal_SwapItems_BSPathSmootherPOVNode_16_Swap

// @f4 0x142b39260  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSPathSmootherPOV {
extern float DEG_1_BSPathSmootherPOV;
extern float DEG_15_BSPathSmootherPOV;

void init_DEG_15_BSPathSmootherPOV()
{
	DEG_15_BSPathSmootherPOV = 15.0f * DEG_1_BSPathSmootherPOV;
}
}   // namespace ns_init_DEG_15_BSPathSmootherPOV

// @f4 0x142b39280  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSPathSmootherPOV {
extern float DEG_TO_RAD_BSPathSmootherPOV;
extern float DEG_1_BSPathSmootherPOV;

void init_DEG_1_BSPathSmootherPOV()
{
    DEG_1_BSPathSmootherPOV = DEG_TO_RAD_BSPathSmootherPOV;
}
}   // namespace ns_init_DEG_1_BSPathSmootherPOV

// @f4 0x142b392a0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathSmootherPOV {
extern float DEG_15_BSPathSmootherPOV;
extern float fMaxAngleToConsiderForwardC_BSPathSmootherPOV;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathSmootherPOV()
{
    fMaxAngleToConsiderForwardC_BSPathSmootherPOV = DEG_15_BSPathSmootherPOV;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathSmootherPOV

// @f4 0x142b39330  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSPathSmootherPOV {
extern float DEG_1_BSPathSmootherPOV;
extern float fSmallAngleS_BSPathSmootherPOV;

void init_Movement_Constants_fSmallAngleS_BSPathSmootherPOV()
{
    fSmallAngleS_BSPathSmootherPOV = DEG_1_BSPathSmootherPOV;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSPathSmootherPOV

// @f4 0x142b39350  bspathfinding/MovementDefines.h:208
extern float DEG_1_BSPathSmootherPOV;
extern float fSmallAngleSpeedS_BSPathSmootherPOV;

void init_Movement_Constants_fSmallAngleSpeedS_BSPathSmootherPOV()
{
    fSmallAngleSpeedS_BSPathSmootherPOV = DEG_1_BSPathSmootherPOV;
}
