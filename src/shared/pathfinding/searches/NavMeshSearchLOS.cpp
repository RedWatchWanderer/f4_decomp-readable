// Functions of shared/pathfinding/searches/NavMeshSearchLOS in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"
#include <string.h>
#include <cstdint>
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "BSTArray_inst.h"
#include "types/BSNavmesh.h"
#include "types/PathingRequestLOS.h"

// @f4 0x14078a8d0  shared/pathfinding/searches/NavMeshSearchLOS.cpp:46
namespace ns_NavMeshSearchLOS_ctor {
// Base search object built by NavmeshSearchBase_AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_ctor (an AStarSearch over navmesh triangles); fields named by offset.
class NavmeshSearchBase_AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_ctor
{
public:
    NavmeshSearchBase_AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_ctor();
    virtual ~NavmeshSearchBase_AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_ctor();

    int unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    int unk40;
    void* unk48;
    int unk50;
    int unk54;
    void* unk58;
    void* unk60;
    float unk68;
    void* unk70;
    void* unk78;
    void* unk80;
    void* unk88;
    void* unk90;
    void* unk98;
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    void* unkC0;
    void* unkC8;
    void* unkD0;
    void* unkD8;
    void* unkE0;
    void* unkE8;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    int unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    bool unk160;
};

struct NullPtr { NullPtr() : ptr(0) {} void* ptr; };

struct SubC0
{
    SubC0() : unk08(0), unk10(0), unk18(0) { unk00 = -3; unk20 = 3.402823466e+38f; }
    signed char unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    float unk20;
};

// src: RTTI (??_7NavMeshSearchLOS@@6B@)
class BSNavmesh;
class NavMeshSearchLOS : public NavmeshSearchBase_AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_ctor
{
public:
    NavMeshSearchLOS();
    virtual ~NavMeshSearchLOS();

    NullPtr spCurrentRequest;
    BSNavmesh* StartNode_pNavMesh;
    void* unk178;
    void* unk180;
    void* unk188;
    NullPtr spLOSMap;
    bool bHasGoalNode;
    BSNavmesh* GoalNode_pNavMesh;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    SubC0 unk1C0;
};

NavMeshSearchLOS::NavMeshSearchLOS()
    : bHasGoalNode(false)
{
}
}   // namespace ns_NavMeshSearchLOS_ctor

// @f4 0x14078a940  shared/pathfinding/searches/NavMeshSearchLOS.cpp:51
namespace ns_NavMeshSearchLOS_dtor {
extern "C" void BSPathingLOSMap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(void* self);
extern "C" void* NavMeshSearchLOS_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSPathingLOSMap {
    uint8_t unk00[0x70];
    volatile long iRefCount;
};

struct NavMeshSearchLOS {
    void* vtable;
    uint8_t unk08[0x160];
    PathingRequestLOS* spCurrentRequest;
    uint8_t unk170[0x20];
    BSPathingLOSMap* spLOSMap;
};

struct RefCounted2 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void NavMeshSearchLOS_dtor(NavMeshSearchLOS* self)
{
    BSPathingLOSMap* rdi = self->spLOSMap;
    self->vtable = &NavMeshSearchLOS_vftable;
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&rdi->iRefCount) == 0) {
            BSPathingLOSMap_dtor(rdi);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
        }
    }
    void* rcx = self->spCurrentRequest;
    if (rcx != nullptr) {
        RefCounted2* rc = reinterpret_cast<RefCounted2*>(rcx);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            delete reinterpret_cast<PathingRequestLOS*>(rcx);
        }
    }
    AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(self);
}
}   // namespace ns_NavMeshSearchLOS_dtor

// @f4 0x14078b7b0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator {
// The array object: the heap block, then the live element count.
struct BSTArray_BSFastNavmeshEdgeHandle
{
    BSTArrayHeapAllocator storage;
    uint32_t iSize;
};

void BSTArrayBase_SetAllocSize(uint32_t* size, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                   uint32_t capacity, uint32_t required, uint32_t itemSize);

// Grows the array when it has no room for `additional` more 24-byte elements.
void AllocateSufficient_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator(BSTArray_BSFastNavmeshEdgeHandle* arArray, uint32_t auiNumToAdd)
{
    const uint32_t required = arArray->iSize + auiNumToAdd;
    const uint32_t capacity = arArray->storage.capacity;
    if (required > capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&arArray->storage);
        BSTArrayBase_SetAllocSize(&arArray->iSize, &allocator, capacity, required, 24);
    }
}
}   // namespace ns_AllocateSufficient_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator

// @f4 0x14078b7f0  bscore/bstarrayalg.inl:404
namespace ns_ArrayReverse_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator {
extern "C" void BSTArrayInternal_SwapElements(void* a, void* b, void* c, uint32_t size);

struct BSTArray_BSFastNavmeshEdgeHandle {
    void* pBuffer;
};

extern "C" void ArrayReverse_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator(BSTArray_BSFastNavmeshEdgeHandle* arArray, uint32_t auiStart, uint32_t auiEnd)
{
    if (auiStart >= auiEnd) {
        return;
    }
    uint32_t i = auiStart;
    uint32_t j = auiEnd;
    do {
        void* base = arArray->pBuffer;
        void* a = static_cast<uint8_t*>(base) + static_cast<uint64_t>(j) * 0x18;
        void* b = static_cast<uint8_t*>(base) + static_cast<uint64_t>(i) * 0x18;
        uint8_t tmp[0x18];
        BSTArrayInternal_SwapElements(b, a, tmp, 0x18);
        ++i;
        --j;
    } while (i < j);
}
}   // namespace ns_ArrayReverse_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator

// @f4 0x14078b890  bspathfinding/astarsearch.h:450
namespace ns_AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

class BSNavmesh;


// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& other) : pNavMesh(other.pNavMesh), usTriangle(other.usTriangle) {}

    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a navmesh triangle.  src: PC_PDB_2019 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// An edge of a navmesh triangle.  src: PC_PDB_2019 BSFastNavmeshEdgeHandle
struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int32_t iEdgeIndex;
};

// A node of the search.  src: PC_PDB_2019 AStarNode<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle>
struct AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle {
    float fCost;
    float fHeuristic;
    BSFastNavmeshTriLocation NodeData;
    BSFastNavmeshEdgeHandle ParentLink;
    uint64_t iKey;
    AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* pParentAStarNode;
    AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle** ppPrevNode;
    AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* pNextNode;
};

// A BSTArray on the heap allocator.
template <class T>
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void Reserve(uint32_t count)
    {
        uint32_t newCapacity = size + count;
        if (newCapacity > capacity) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = this;
            BSTArrayBase_SetAllocSize(this, functor, capacity, newCapacity, sizeof(T));
        }
    }

    void Push(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                new (slot) T(item);
            }
        }
    }
};

typedef Unknown_Array<BSFastNavmeshTriLocation> Unknown_NodeArray;
typedef Unknown_Array<BSFastNavmeshEdgeHandle> Unknown_LinkArray;

// The out-of-line add and the reversals of the two arrays.  src: f4decomp_symbols.json
uint32_t BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Add(Unknown_NodeArray* array, const BSFastNavmeshTriLocation& item);
void Reverse_BSFastNavmeshTriLocation_BSTArrayHeapAllocator(Unknown_NodeArray& array);
void Reverse_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator(Unknown_LinkArray& array);

// The A* search over parent spaces.  src: PC_PDB_2019 AStarSearch<BSFastNavmeshTriLocation,BSFastNavmeshEdgeHandle,3>
class Unknown_Search {
public:
    void AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3(const AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* apFinalNode, Unknown_NodeArray& arReturnArray, Unknown_LinkArray& arReturnLinkArray);
};

// Walks back from the final node to the start and returns the navmesh points passed through and the edges crossed, in
// order from the start.
// src: PC_PDB_2019 0x14078b890
void Unknown_Search::AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3(const AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* apFinalNode, Unknown_NodeArray& arReturnArray, Unknown_LinkArray& arReturnLinkArray)
{
    if (apFinalNode) {
        arReturnArray.Clear();
        arReturnLinkArray.Clear();
        arReturnArray.Reserve(32);
        arReturnLinkArray.Reserve(32);
        const AStarNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle* pcurrent = apFinalNode;
        while (pcurrent->pParentAStarNode) {
            arReturnArray.Push(pcurrent->NodeData);
            arReturnLinkArray.Push(pcurrent->ParentLink);
            pcurrent = pcurrent->pParentAStarNode;
        }
        BSTArray_BSFastNavmeshTriLocation_BSTArrayHeapAllocator_Add(&arReturnArray, pcurrent->NodeData);
        Reverse_BSFastNavmeshTriLocation_BSTArrayHeapAllocator(arReturnArray);
        Reverse_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator(arReturnLinkArray);
    }
}
}   // namespace ns_AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3

// @f4 0x14078ba70  bscore/bstarrayalg.inl:415
namespace ns_Reverse_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator {
struct Entry
{
    uint64_t pNavMesh;
    uint64_t value;
    uint64_t metadata;
};

void BSTArrayInternal_SwapElements(void* left, void* right, void* scratch, size_t size);

struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    void Reverse_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator();
};

void EntryArray::Reverse_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator()
{
    uint32_t right = count;
    if (right > 1)
    {
        Entry scratch;
        uint32_t left = 0;
        --right;
        while (left < right)
        {
            BSTArrayInternal_SwapElements(entries + left, entries + right, &scratch, sizeof(Entry));
            ++left;
            --right;
        }
    }
}
}   // namespace ns_Reverse_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator

// @f4 0x14078bad0  bspathfinding/astarsearch.h:404
namespace ns_AStarSearch_Search_BSFastNavmeshTriLocation {
bool BSPathManagerUtils_QIsTaskletThread();
int64_t BSPrecisionTimer_GetTimer();

struct AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3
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

void AStarSearch_BuildPathStart_BSFastNavmeshTriLocation(AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3* self);
bool AStarSearch_BuildPathStep_BSFastNavmeshTriLocation(AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3* self);
void AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3(AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3* self, void* item, void* arg1, void* arg2);

bool AStarSearch_Search_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle(AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3* self, void* aReturnArray, void* aReturnLinkArray, bool abReturnBestPathIfFailed)
{
    self->bIsRunningInTasklet = BSPathManagerUtils_QIsTaskletThread();
    AStarSearch_BuildPathStart_BSFastNavmeshTriLocation(self);
    bool bretValue;
    void* item;
    do {
        if (!self->pLastSearchedNode || (self->SearchTimer_iTargetTime && BSPrecisionTimer_GetTimer() - self->SearchTimer_iStartTime > self->SearchTimer_iTargetTime))
            goto timeout;
    } while (!AStarSearch_BuildPathStep_BSFastNavmeshTriLocation(self));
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
        AStarSearch_GetPathToNode_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3(self, item, aReturnArray, aReturnLinkArray);
    return bretValue;
}
}   // namespace ns_AStarSearch_Search_BSFastNavmeshTriLocation

// @f4 0x14078bbc0  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_BSPathingLOSMap_BSTSmartPointerIntrusiveRefCount_dtor {
extern "C" void BSPathingLOSMap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSTSmartPointer_BSPathingLOSMap {
    void* pPtr;
};

struct BSPathingLOSMap {
    uint8_t unk00[0x70];
    volatile long iRefCount;
};

extern "C" void BSTSmartPointer_BSPathingLOSMap_BSTSmartPointerIntrusiveRefCount_dtor(BSTSmartPointer_BSPathingLOSMap* self)
{
    BSPathingLOSMap* obj = static_cast<BSPathingLOSMap*>(self->pPtr);
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->iRefCount) == 0) {
            BSPathingLOSMap_dtor(obj);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_BSTSmartPointer_BSPathingLOSMap_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x14078bc40  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_NavMeshSearchLOS {
extern "C" void BSPathingLOSMap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSTSmartPointer_BSPathingLOSMap {
    void* pPtr;
};

struct RefCounted {
    uint8_t unk00[0x70];
    volatile long refCount;
};

extern "C" BSTSmartPointer_BSPathingLOSMap* BSTSmartPointer_operator_assign_NavMeshSearchLOS(BSTSmartPointer_BSPathingLOSMap* self, void* apRhs)
{
    void* ptmp = self->pPtr;
    if (apRhs != ptmp) {
        if (apRhs != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(apRhs)->refCount);
        }
        self->pPtr = apRhs;
        if (ptmp != nullptr) {
            if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(ptmp)->refCount) == 0) {
                BSPathingLOSMap_dtor(ptmp);
                if (MemoryManager_Instance_uiinitFence != 2U) {
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                }
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptmp, false);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_NavMeshSearchLOS

// @f4 0x14078bcb0  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_PathingRequestLOS {
// A reference-counted object; slot 0 is its deleting destructor.
struct PathingRequestLOS {
    virtual ~PathingRequestLOS();
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct BSTSmartPointer_PathingRequestLOS {
    PathingRequestLOS* pPtr;

    BSTSmartPointer_PathingRequestLOS* BSTSmartPointer_operator_assign_PathingRequestLOS(const BSTSmartPointer_PathingRequestLOS& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
BSTSmartPointer_PathingRequestLOS* BSTSmartPointer_PathingRequestLOS::BSTSmartPointer_operator_assign_PathingRequestLOS(const BSTSmartPointer_PathingRequestLOS& aRhs)
{
    PathingRequestLOS* newObject = aRhs.pPtr;
    PathingRequestLOS* ptmp = pPtr;
    if (newObject != ptmp)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        pPtr = newObject;
        if (ptmp != NULL && _InterlockedDecrement(&ptmp->uiRefCount) == 0)
        {
            delete ptmp;
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_PathingRequestLOS

// @f4 0x14078bd40
namespace ns_BSPathingLOSMap_scalar_deleting_dtor {
// BSPathingLOSMap::`scalar deleting destructor' // src: PDB 1.10.155

struct BSPathingLOSMap; // src: PDB 1.10.155

void __fastcall BSPathingLOSMap_dtor(BSPathingLOSMap* thisptr);
void __fastcall MemoryManager_UpdateInitState(unsigned char* cbuffer, unsigned* uiInitFence);
void __fastcall MemoryManager_Deallocate(unsigned char* cbuffer, void* ptr, int a3);

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

BSPathingLOSMap* __fastcall BSPathingLOSMap_scalar_deleting_dtor(BSPathingLOSMap* thisptr, int deallocate) {
  BSPathingLOSMap_dtor(thisptr);
  if (deallocate & 1) {
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisptr, 0);
  }
  return thisptr;
}
}   // namespace ns_BSPathingLOSMap_scalar_deleting_dtor

// @f4 0x14078bda0
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void NavMeshSearchLOS_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* NavMeshSearchLOS_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    NavMeshSearchLOS_dtor(apArg1, apArg2);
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

// @f4 0x14078be20  bscore/BSTArray.inl:584
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned __int64 pNavMesh;
	unsigned short usTriangle;
	char pad0a[0x6];
	unsigned int iEdgeIndex;
};

struct Elem2_0
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned int u10;
	char pad14[0x4];
};

unsigned int BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Add(Object* apThis, Arg1* apArg1)
{
	unsigned int capacity2 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int iindex = apThis->k10.AddUninitialized(kLocalm18, capacity2, 0x18);
	unsigned int v1 = (unsigned int)iindex;
	if ((unsigned int)iindex != 0xffffffff)
	{
	Elem2_0* v2 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)v1];
	if (v2)
	{
	v2->u0 = apArg1->pNavMesh;
	v2->u8 = (unsigned short)apArg1->usTriangle;
	v2->u10 = apArg1->iEdgeIndex;
	}
	}
	return v1;
}

// @f4 0x14078bea0  bscore/BSTArray.inl:731
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_AddUninitialized {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle

// BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSFastNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFastNavmeshEdgeHandleArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 24  /* sizeof(BSFastNavmeshEdgeHandle) */);
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14078bee0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Clear {
struct BSFastNavmeshEdgeHandle;  // BSFastNavmeshEdgeHandle

// BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator>
struct BSFastNavmeshEdgeHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSFastNavmeshEdgeHandleArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Clear

// @f4 0x14078bf30  bspathfinding/BSPathingLOSMap.h:165
namespace ns_BSPathingLOSMap_GetAt {
// src: PC_PDB_2019 0x14078bf30
// Shared/Pathfinding/Searches/NavMeshSearchLOS.cpp
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;

class BSPathingLOSMap
{
public:
    char GetAt(unsigned int aNavMeshID, unsigned short ausTriangle) const;

    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> NavMeshToOffsetMap;
    char* pTriangleScores;
    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> NavMeshes;
    unsigned int iTotalTriangleCount;
    unsigned int iTotalTrianglesSeen;
    unsigned int iTotalTrianglesUnseen;
    char iMaxScore;
    char iMinScore;
    NiPoint3 Center;
    float fRadius;
    unsigned int iRefCount;
};

char BSPathingLOSMap::GetAt(unsigned int aNavMeshID, unsigned short ausTriangle) const
{
    unsigned int ioffset;
    if (NavMeshToOffsetMap.GetValue(aNavMeshID, ioffset) && ioffset + ausTriangle < iTotalTriangleCount)
        return pTriangleScores[ioffset + ausTriangle];
    return 0x7F;
}
}   // namespace ns_BSPathingLOSMap_GetAt

// @f4 0x14078c0c0  bssystem/BSTSmartPointer.h:428
namespace ns_BSTSmartPointerIntrusiveRefCount_BSPathingLOSMap_Release {
extern "C" void BSPathingLOSMap_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSPathingLOSMap {
    uint8_t unk00[0x70];
    volatile long iRefCount;
};

extern "C" void BSTSmartPointerIntrusiveRefCount_BSPathingLOSMap_Release(BSPathingLOSMap* apPtr)
{
    if (apPtr == nullptr) {
        return;
    }
    if (_InterlockedDecrement(&apPtr->iRefCount) == 0) {
        BSPathingLOSMap_dtor(apPtr);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apPtr, false);
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_BSPathingLOSMap_Release

// @f4 0x14078c130  bscore/BSTArray.inl:451
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_SetAllocSize {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_SetAllocSize(uint32_t aiAllocSize)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, aiAllocSize, 24);
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x14078c170  bscore/BSTArray.inl:1300
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Swap {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct BSTArray_BSFastNavmeshEdgeHandle
{
    Entry* pBuffer;
};

void BSTArrayInternal_SwapElements(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Swap(BSTArray_BSFastNavmeshEdgeHandle* object, uint32_t aiIndex1, uint32_t aiIndex2)
{
    uint8_t result[0x18];
    BSTArrayInternal_SwapElements(&object->pBuffer[aiIndex1], &object->pBuffer[aiIndex2], result, 0x18);
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Swap

// @f4 0x142a65db0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_NavMeshSearchLOS {
extern float DEG_1_NavMeshSearchLOS;
extern float DEG_15_NavMeshSearchLOS;

// Derives one global setting from another at startup.
void init_DEG_15_NavMeshSearchLOS()
{
    DEG_15_NavMeshSearchLOS = DEG_1_NavMeshSearchLOS * 15.0f;
}
}   // namespace ns_init_DEG_15_NavMeshSearchLOS

// @f4 0x142a65dd0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_NavMeshSearchLOS;
extern float DEG_1_NavMeshSearchLOS;

void init_DEG_1_NavMeshSearchLOS()
{
    DEG_1_NavMeshSearchLOS = DEG_TO_RAD_NavMeshSearchLOS;
}

// @f4 0x142a65df0  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshSearchLOS {
extern float DEG_15_NavMeshSearchLOS;
extern float fMaxAngleToConsiderForwardC_NavMeshSearchLOS;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshSearchLOS()
{
    fMaxAngleToConsiderForwardC_NavMeshSearchLOS = DEG_15_NavMeshSearchLOS;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshSearchLOS

// @f4 0x142a65e10  bspathfinding/MovementDefines.h:205
extern float DEG_1_NavMeshSearchLOS;
extern float fSmallAngleS_NavMeshSearchLOS;

void init_Movement_Constants_fSmallAngleS_NavMeshSearchLOS()
{
    fSmallAngleS_NavMeshSearchLOS = DEG_1_NavMeshSearchLOS;
}

// @f4 0x142a65e30  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NavMeshSearchLOS {
extern float DEG_1_NavMeshSearchLOS;
extern float fSmallAngleSpeedS_NavMeshSearchLOS;

void init_Movement_Constants_fSmallAngleSpeedS_NavMeshSearchLOS()
{
    fSmallAngleSpeedS_NavMeshSearchLOS = DEG_1_NavMeshSearchLOS;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_NavMeshSearchLOS
