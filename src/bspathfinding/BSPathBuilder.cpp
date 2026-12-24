// Functions of bspathfinding/BSPathBuilder in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdarg.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stddef.h>

// @f4 0x1425203f0
namespace ns_CheckLineOfSightFilterMisc_CanCrossEdge {
struct BSNavmeshTriangle
{
    uint16_t auiVertices[3];
    uint16_t auiEdges[3];
    uint32_t uiUnk0C;
    uint32_t uiFlags10;
    uint8_t uiFlags14;
    uint8_t uiPad15[3];
};

struct BSNavmesh
{
    uint64_t uiUnk00;
    uint64_t uiUnk08;
    uint64_t uiUnk10;
    uint64_t uiUnk18;
    uint64_t uiUnk20;
    BSNavmeshTriangle* pTriangles;
};

struct BSFastNavmeshTriHandle
{
    BSNavmesh* pNavmesh;
    uint16_t uiTriIndex;

    const BSNavmeshTriangle& GetTriangle() const
    {
        return pNavmesh->pTriangles[uiTriIndex];
    }
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int32_t iEdgeIndex;
};

namespace BSPathing
{
struct CheckLineOfSightFilter
{
    virtual bool CanCrossEdge(const BSFastNavmeshEdgeHandle&, const BSFastNavmeshEdgeHandle& hMatchingEdge) = 0;
};
}

struct CheckLineOfSightFilterMisc : BSPathing::CheckLineOfSightFilter
{
    bool bIsLargeCreature;

    virtual bool CanCrossEdge(const BSFastNavmeshEdgeHandle&, const BSFastNavmeshEdgeHandle& hMatchingEdge);
};

// src: PC_PDB_2019 0x1425203f0
bool CheckLineOfSightFilterMisc::CanCrossEdge(const BSFastNavmeshEdgeHandle&, const BSFastNavmeshEdgeHandle& hMatchingEdge)
{
    const BSNavmeshTriangle& rTri = hMatchingEdge.GetTriangle();
    if ((rTri.uiFlags14 & 4) == 0 &&
        (!bIsLargeCreature || (rTri.uiFlags14 & 1) == 0) &&
        (static_cast<uint8_t>(rTri.uiFlags10 >> 31) & 1) == 0 &&
        (rTri.uiFlags14 & 8) == 0)
    {
        return true;
    }
    return false;
}
}   // namespace ns_CheckLineOfSightFilterMisc_CanCrossEdge

// @f4 0x142520440
namespace ns_IPathBuilder_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IPathBuilder_vftable[];
}

void IPathBuilder_dtor(void* self)
{
    *(void**)self = IPathBuilder_vftable;
}
}   // namespace ns_IPathBuilder_dtor

// @f4 0x142520460
namespace ns_IPathBuilderTracker_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IPathBuilderTracker_vftable[];
}

void IPathBuilderTracker_dtor(void* self)
{
    *(void**)self = IPathBuilderTracker_vftable;
}
}   // namespace ns_IPathBuilderTracker_dtor

// @f4 0x142520480
namespace ns_IPathBuilderTracker_Message {
struct Log {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Print(uint32_t level, const char* format, va_list arguments);
};

// Formats a message with the log's third virtual function at level 0.
void IPathBuilderTracker_Message(Log* log, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    log->Print(0, format, arguments);
}
}   // namespace ns_IPathBuilderTracker_Message

// @f4 0x1425204b0
namespace ns_IPathBuilderTracker_Warning {
struct Log {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Print(uint32_t level, const char* format, va_list arguments);
};

// Formats a message with the log's third virtual function at level 1.
void IPathBuilderTracker_Warning(Log* log, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    log->Print(1, format, arguments);
}
}   // namespace ns_IPathBuilderTracker_Warning

// @f4 0x1425204f0
namespace ns_IPathBuilderTracker_Error {
struct Log {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Print(uint32_t level, const char* format, va_list arguments);
};

// Formats a message with the log's third virtual function at level 2.
void IPathBuilderTracker_Error(Log* log, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    log->Print(2, format, arguments);
}
}   // namespace ns_IPathBuilderTracker_Error

// @f4 0x142520530
namespace ns_IPathBuilderTracker_MessageWithPathingLocation {
struct Log {
    virtual void Unused0();
    virtual void Print(void* channel, uint32_t level, const char* format, va_list arguments);
};

// Formats a message on the given channel with the log's second virtual function at level 0.
void IPathBuilderTracker_MessageWithPathingLocation(Log* log, void* channel, const char* format, ...)
{
    va_list arguments;
    va_start(arguments, format);
    log->Print(channel, 0, format, arguments);
}
}   // namespace ns_IPathBuilderTracker_MessageWithPathingLocation

// @f4 0x142520570
namespace ns_NullPathBuilderTracker_dtor {
// BSTArrayBase::IAllocatorFunctor constructor. // src: RTTI (vtable ??_7IAllocatorFunctor@BSTArrayBase@@6B@)

extern "C" {
    extern char IPathBuilderTracker_vftable[];
}

void NullPathBuilderTracker_dtor(void* self)
{
    *(void**)self = IPathBuilderTracker_vftable;
}
}   // namespace ns_NullPathBuilderTracker_dtor

// @f4 0x142520590
namespace ns_NullPathBuilderTracker_TrackMessageWithPathingLocation {
class NullPathBuilderTracker;

void NullPathBuilderTracker_TrackMessageWithPathingLocation(NullPathBuilderTracker*)
{
}
}   // namespace ns_NullPathBuilderTracker_TrackMessageWithPathingLocation

// @f4 0x1425205a0
namespace ns_NullPathBuilderTracker_TrackMessage {
class NullPathBuilderTracker;

void NullPathBuilderTracker_TrackMessage(NullPathBuilderTracker*)
{
}
}   // namespace ns_NullPathBuilderTracker_TrackMessage

// @f4 0x1425205b0
namespace ns_NullPathBuilderTracker_TrackNavmeshSearchResult {
class NullPathBuilderTracker;

void NullPathBuilderTracker_TrackNavmeshSearchResult(NullPathBuilderTracker*)
{
}
}   // namespace ns_NullPathBuilderTracker_TrackNavmeshSearchResult

// @f4 0x1425205c0
namespace ns_BSPathBuilder_ctor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct BSPathBuilder;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct BSPathBuilder
{
    BSPathBuilder(Object2* aspRequest, Object4* aspSolution);
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x2f];
    Object6* m38; // +0x38
    void* m40; // +0x40
    void* m48; // +0x48
    unsigned char m50; // +0x50
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object4
{
    Object5* m0; // +0x0
};

struct Object5
{
    int m0; // +0x0
};

struct Object6
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0x47];
    unsigned char m58; // +0x58
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSPathBuilder_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSPathingLocation_ctor(void*, void*, void*);
void* BSPathingLocation_operator_assign(void*, void*);
void* BSPathingLocation_ResolveNavMeshLocation(void*);
void* BSPathingLocation_ClearTriangleData(void*);

// src: PC_PDB_2019 0x1425205c0
BSPathBuilder::BSPathBuilder(Object2* aspRequest, Object4* aspSolution)
{
    this->m0 = BSPathBuilder_vftable;
    BSPathingLocation_ctor(&this->m8, aspRequest, aspSolution);
    this->m38 = (Object6*)aspRequest->m0;
    if (aspRequest->m0 != 0)
    {
        _InterlockedIncrement((long*)&aspRequest->m0->m8);
    }
    this->m40 = aspSolution->m0;
    if (aspSolution->m0 != 0)
    {
        _InterlockedIncrement((long*)&aspSolution->m0->m0);
    }
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result3 = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    Object6* value6 = this->m38;
    this->m50 = 0;
    this->m48 = result3;
    BSPathingLocation_ClearTriangleData(&value6->m10);
    BSPathingLocation_ClearTriangleData(&this->m38->m58);
    BSPathingLocation_operator_assign(&this->m8, &this->m38->m10);
    BSPathingLocation_ResolveNavMeshLocation(&this->m8);
}
}   // namespace ns_BSPathBuilder_ctor

// @f4 0x1425206a0
namespace ns_BSPathBuilder_dtor {
extern "C" void BSPathingSolution_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSPathingLocation_dtor(void* self);
extern "C" void* BSPathBuilder_vftable;
extern "C" void* IPathBuilder_vftable;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct RefCounted2 {
    uint8_t unk00[8];
    volatile long refCount;
};

struct Cls {
    void* vtable;
    uint8_t unk08[0x30];
    void* unk38;
    void* unk40;
};

extern "C" void BSPathBuilder_dtor(Cls* self)
{
    void* rsi = self->unk40;
    self->vtable = &BSPathBuilder_vftable;
    if (rsi != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted*>(rsi)->refCount) == 0) {
            BSPathingSolution_dtor(rsi);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rsi, false);
        }
    }
    void* rcx = self->unk38;
    if (rcx != nullptr) {
        if (_InterlockedDecrement(&reinterpret_cast<RefCounted2*>(rcx)->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rcx);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rcx, 1);
        }
    }
    BSPathingLocation_dtor(&self->unk08);
    self->vtable = &IPathBuilder_vftable;
}
}   // namespace ns_BSPathBuilder_dtor

// @f4 0x142520bf0
namespace ns_BSPathBuilder_CheckSearchFinished {
class BSPathBuilder;

bool BSPathBuilder_CheckSearchFinished(const BSPathBuilder*)
{
    return true;
}
}   // namespace ns_BSPathBuilder_CheckSearchFinished

// @f4 0x142520c00
namespace ns_BSPathBuilder_UpdateDetailedPath {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingRequest;
class MovementMessage;
class ScrapHeap;
class IPathBuilderTracker;
template<class T> class BSTArray;
class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
    BSPathingLocation(const NiPoint3& arLocation, const BSPathingLocation& arOther) throw();
    ~BSPathingLocation() throw();
};
class BSVirtualPathingNode {
public:
    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
    void SetLocation(BSPathingLocation& arLocation) throw();
};
template<class T, unsigned N> class BSTSmallArray {
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        T* heap;
        char storage[N * sizeof(T)];
    };
public:
    BSTArrayBase count;
    T& operator[](unsigned i) { return (local ? reinterpret_cast<T*>(storage) : heap)[i]; }
};
class BSPathingNode;
class BSPathingNodeArray {
public:
    void* data;
    unsigned capacity, pad;
    unsigned size;
};
class BSPathingSolution {
public:
    unsigned refCount;
    BSTSmallArray<BSVirtualPathingNode,2> VirtualPathingNodes;
    unsigned uiCurrentVirtualNode;
    int iLastLoadedNode;
    BSPathingNodeArray DetailedPathNodes;
    unsigned pad;
    bool bComplete;
    void ClearCurrentDetailedPath() throw();
};
IPathBuilderTracker& BSPathingRequest_GetPathBuilderTracker(BSPathingRequest*) throw();
IPathBuilderTracker& BSTSingletonImplicit_NullPathBuilderTracker_QInstance() throw();
void IPathBuilderTracker_Message(IPathBuilderTracker*, const char*, ...) throw();
extern const char str_Update_Path_starting_at_virtual_node_u_t[];
void BSTArray_BSPathingNode_BSTArrayHeapAllocator_Remove(void* self, unsigned aiIndex, unsigned aiHowMany) throw();

namespace BSPathing {
enum UPDATE_DETAILED_PATH_RESULT { UDPR_FAILED = -1, UDPR_NO_CHANGE = 0, UDPR_CLEARED = 1, UDPR_BUILT = 2 };
}

class IPathBuilder {
public:
    virtual ~IPathBuilder();
};
class BSPathBuilder : public IPathBuilder {
    BSPathingLocation StartLocation;
    BSPathingRequest* spRequest;
    BSPathingSolution* spSolution;
    ScrapHeap* pScrapHeap;
    bool bPathUpdate;

    IPathBuilderTracker& GetLog() const { return spRequest ? BSPathingRequest_GetPathBuilderTracker(spRequest) : BSTSingletonImplicit_NullPathBuilderTracker_QInstance(); }
    bool FindLoadedNodeIndices(unsigned aiFirstHighLevelNode, int& arFirstLoadedNodeIndex, int& arLastLoadedNodeIndex) throw();
    bool BuildDetailedPathForLoadedVirtualNodes() throw();
    bool BuildDetailedPath(unsigned aiFirstHighLevelNode) throw();
public:
    BSPathing::UPDATE_DETAILED_PATH_RESULT UpdateDetailedPath(unsigned aiCurrentVirtualNodeIndex, const NiPoint3& aCurrentActorLocation);
};

// src: PC_PDB_2019 0x142520c00
BSPathing::UPDATE_DETAILED_PATH_RESULT BSPathBuilder::UpdateDetailedPath(unsigned aiCurrentVirtualNodeIndex, const NiPoint3& aCurrentActorLocation) {
    unsigned numNodes = spSolution->VirtualPathingNodes.count.size;
    IPathBuilderTracker_Message(&GetLog(), str_Update_Path_starting_at_virtual_node_u_t, aiCurrentVirtualNodeIndex, numNodes - 1);
    int inewFirstLoadedNodeIndex = -1;
    int inewLastLoadedNodeIndex = -1;
    if (!FindLoadedNodeIndices(aiCurrentVirtualNodeIndex, inewFirstLoadedNodeIndex, inewLastLoadedNodeIndex)) {
        if (spSolution->DetailedPathNodes.size == 0)
            return BSPathing::UDPR_NO_CHANGE;
        spSolution->ClearCurrentDetailedPath();
        return BSPathing::UDPR_CLEARED;
    }
    if (spSolution->DetailedPathNodes.size > 0) {
        const int iLastLoaded = inewLastLoadedNodeIndex;
        if (spSolution->iLastLoadedNode >= iLastLoaded)
            return BSPathing::UDPR_NO_CHANGE;
        spSolution->uiCurrentVirtualNode = aiCurrentVirtualNodeIndex;
        BSPathingLocation actorLocation(aCurrentActorLocation, spSolution->VirtualPathingNodes[aiCurrentVirtualNodeIndex].Location);
        spSolution->VirtualPathingNodes[aiCurrentVirtualNodeIndex].SetLocation(actorLocation);
        unsigned numDetailed = spSolution->DetailedPathNodes.size;
        BSTArray_BSPathingNode_BSTArrayHeapAllocator_Remove(&spSolution->DetailedPathNodes, numDetailed - 1, 1);
        spSolution->iLastLoadedNode = iLastLoaded;
        bPathUpdate = true;
        if (!BuildDetailedPathForLoadedVirtualNodes() || spSolution->bComplete)
            return BSPathing::UDPR_FAILED;
        BSTArray_BSPathingNode_BSTArrayHeapAllocator_Remove(&spSolution->DetailedPathNodes, numDetailed - 1, 1);
    }
    else if (!BuildDetailedPath(aiCurrentVirtualNodeIndex))
        return BSPathing::UDPR_FAILED;
    return BSPathing::UDPR_BUILT;
}
}   // namespace ns_BSPathBuilder_UpdateDetailedPath

// @f4 0x142520dd0
namespace ns_BSPathBuilder_UpdatePathMoveToLow {
void BSPathingSolution_ClearCurrentDetailedPath(void* target);

// Calls BSPathingSolution_ClearCurrentDetailedPath on the object's pointer at offset 0x40 and returns 1.
uint32_t BSPathBuilder_UpdatePathMoveToLow(char* object)
{
    BSPathingSolution_ClearCurrentDetailedPath(*reinterpret_cast<void**>(object + 0x40));
    return 1;
}
}   // namespace ns_BSPathBuilder_UpdatePathMoveToLow

// @f4 0x142520df0
namespace ns_BSPathBuilder_UpdatePathMoveToHigh {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x40];
    Object2* m40;
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8;
    uint8_t padc[0x4];
    void* m10;
    uint8_t pad18[0x68];
    unsigned int m80;
};

void BSPathingLocation_ClearTriangleData(void*);
void BSVirtualPathingNode_UpdateNode(void*);
unsigned char BSPathBuilder_FindLoadedNodeIndices(void*, int, void*, void*);
unsigned char BSPathBuilder_BuildDetailedPath(void*, int);

int BSPathBuilder_UpdatePathMoveToHigh(Object* apArg1, int apArg2)
{
    int tmp;
    int tmp2;
    tmp2 = -1;
    tmp = -1;
    if ((BSPathBuilder_FindLoadedNodeIndices(apArg1, apArg2, &tmp2, &tmp)) == 0)
    {
        return 0;
    }
    Object2* value = apArg1->m40;
    int value5 = 0;
    int cur2 = 0;
    if (value->m80 > (unsigned int)cur2)
    {
        do
        {
            void* value4;
            if ((value->m8 & 0x80000000) != 0)
            {
                value4 = (uint8_t*)value + 0x10;
            }
            else
            {
                value4 = value->m10;
            }
            BSPathingLocation_ClearTriangleData((uint8_t*)value4 + (((unsigned __int64)(unsigned int)cur2) * 0x38));
            value = apArg1->m40;
            cur2 = cur2 + 1;
        } while ((unsigned int)cur2 < value->m80);
    }
    int value10 = tmp2;
    int value11 = tmp;
    if (tmp2 <= tmp)
    {
        int value6 = tmp2;
        int value7 = tmp;
        int cur3 = value6;
        do
        {
            void* value9;
            if ((apArg1->m40->m8 & 0x80000000) != 0)
            {
                value9 = &apArg1->m40->m10;
            }
            else
            {
                value9 = apArg1->m40->m10;
            }
            BSVirtualPathingNode_UpdateNode((uint8_t*)value9 + (((unsigned __int64)(unsigned int)cur3) * 0x38));
            cur3 = cur3 + 1;
        } while ((cur3) <= value7);
        value10 = cur3;
        value11 = value7;
    }
    return ((BSPathBuilder_BuildDetailedPath(apArg1, apArg2)) == 0 ? -1 : 2);
}
}   // namespace ns_BSPathBuilder_UpdatePathMoveToHigh

// @f4 0x142522140
namespace ns_BSPathBuilder_BuildHighLevelPath {

struct PathingLocation {
    float position[3];
    void* cell;
    void* world;
    void* navmesh;
    uint16_t triangle;
    uint8_t flags, status;
};
struct NavmeshInfo { uint32_t id; };
struct PathingLog;
struct PathingRequest {
    uint8_t requestState[0x58];
    PathingLocation goal;
};
struct PathPointList;
PathingLocation* BSPathingLocation_ctor_2(PathingLocation*, const PathingLocation*);
uint32_t BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(PathPointList*, PathingLocation*);
PathingLog* BSPathingRequest_GetPathBuilderTracker(const PathingRequest*);
PathingLog* BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
void IPathBuilderTracker_Message(PathingLog*, const char*, ...);
void IPathBuilderTracker_Warning(PathingLog*, const char*, ...);
void IPathBuilderTracker_Error(PathingLog*, const char*, ...);
extern bool bCreateDebugInfo_uValue_str, BSPathBuilder_bCreateDebugText;

struct PathPointList {
    uint32_t capacity;
    union {
        void* heap;
        uint8_t localPoints[2][0x38];
    } storage;
    uint32_t size;
    void Append(const PathingLocation& source) {
        PathingLocation copy;
        BSTArray_Add_BSVirtualPathingNode_112_BSPathingLocation(this, BSPathingLocation_ctor_2(&copy, &source));
    }
};
struct PathingResult {
    void* state;
    PathPointList points;
};
struct NavmeshInfoSearch {
    void* state;
    PathingLocation start;
    PathingRequest* request;
    PathingResult* result;
    PathingLog* Log() const {
        return request ? BSPathingRequest_GetPathBuilderTracker(request) : BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
    }
    bool FindPath(const NavmeshInfo* startMesh, const NavmeshInfo* goalMesh);
};
bool BSPathBuilder_BuildNavMeshInfoPath(NavmeshInfoSearch*, const NavmeshInfo*, const NavmeshInfo*);

// src: the NavmeshInfo Search diagnostics and the direct path for two locations on one mesh.
bool NavmeshInfoSearch::FindPath(const NavmeshInfo* startMesh, const NavmeshInfo* goalMesh)
{
    if (startMesh && goalMesh) {
        if (startMesh == goalMesh) {
            const uint32_t startID = startMesh->id;
            IPathBuilderTracker_Message(Log(), "Start and Goal are on the same Navmesh: 0x%08x", startID);
            result->points.Append(start);
            result->points.Append(request->goal);
            return true;
        }
        IPathBuilderTracker_Message(Log(), "Start and Goal are on different Navmeshes");
        if (BSPathBuilder_BuildNavMeshInfoPath(this, startMesh, goalMesh)) {
            const uint32_t count = result->points.size;
            IPathBuilderTracker_Message(Log(), "NavmeshInfo Search Succeeded and returned %u virtual navmesh infos", count);
            return true;
        }
        IPathBuilderTracker_Error(Log(), "NavmeshInfo Search Failed");
        return false;
    }
    if (bCreateDebugInfo_uValue_str || BSPathBuilder_bCreateDebugText) {
        if (!startMesh) {
            if (!goalMesh)
                IPathBuilderTracker_Warning(Log(), "Neither Start or Goal Locations are on the navmesh");
            else
                IPathBuilderTracker_Warning(Log(), "Start Location is not on the navmesh");
        } else {
            IPathBuilderTracker_Warning(Log(), "Goal Location is not on the navmesh");
        }
    }
    return false;
}
}   // namespace ns_BSPathBuilder_BuildHighLevelPath

// @f4 0x1425244a0
namespace ns_BSPathBuilder_BuildStraightPathForVirtualNodes {
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct NiPoint3
{
    float x;
    float y;
    float z;
};

struct BSPathingLocation
{
    uint8_t unk00[0x2b];
    uint8_t flags;
    uint8_t unk2c[4];
};

struct ActionReference
{
    uint64_t unk00;
};

struct VirtualNode : BSPathingLocation
{
    ActionReference action;
};

struct PathNode
{
    uint8_t unk00[0x48];
};

struct NavMeshInfo
{
    uint32_t unk00;
    NiPoint3 location;
};

struct PathData
{
    uint64_t unk00;
    uint32_t flags;
    uint32_t unk0c;
    VirtualNode* nodeBase;
    uint8_t unk18[0x78];
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct PathBuilder
{
    uint8_t unk00[0x40];
    PathData* path;
};

static inline VirtualNode* GetLocations(PathData* path)
{
    if ((path->flags & 0x80000000u) != 0)
        return reinterpret_cast<VirtualNode*>(reinterpret_cast<uintptr_t>(path) + 0x10);
    return path->nodeBase;
}

BSPathingLocation* BSPathingLocation_ctor_2(BSPathingLocation* dest, const BSPathingLocation* src);
NavMeshInfo* BSPathingLocation_GetBestNavMeshInfo(const BSPathingLocation* location);
void BSPathingLocation_SetLocation(BSPathingLocation* location, const NiPoint3* position);
void BSPathingLocation_dtor(BSPathingLocation* location);
uint32_t BSTArray_Add_BSPathingNode(BSTArrayHeapAllocator* nodes,const BSPathingLocation* location, const NiPoint3* position);
bool BSVirtualPathingNode_IsVirtualTeleportDoorNode(const VirtualNode* node);
void BSPathingNode_SetActionAtNode(PathNode* node, const ActionReference* action);

bool BSPathBuilder_BuildStraightPathForVirtualNodes(PathBuilder* builder, uint32_t start, uint32_t end)
{
    BSPathingLocation location;
    BSPathingLocation nodeLocation;

    for (uint32_t index = start; index <= end; ++index)
    {
        VirtualNode* locations = GetLocations(builder->path);
        BSPathingLocation_ctor_2(&location, &locations[index]);

        locations = GetLocations(builder->path);
        if ((locations[index].flags & 2) == 0)
        {
            NavMeshInfo* info = BSPathingLocation_GetBestNavMeshInfo(&location);
            BSPathingLocation_SetLocation(&location, &info->location);
        }

        NiPoint3 offset;
        offset.x = NiPoint3_ZERO;
        offset.y = NiPoint3_ZERO_y;
        offset.z = NiPoint3_ZERO_z;

        PathData* path = builder->path;
        BSPathingLocation* added = BSPathingLocation_ctor_2(&nodeLocation, &location);
        BSTArray_Add_BSPathingNode(&path->allocator, added, &offset);
        BSPathingLocation_dtor(&location);
    }

    VirtualNode* endNode = &GetLocations(builder->path)[end];
    if (BSVirtualPathingNode_IsVirtualTeleportDoorNode(endNode))
    {
        PathData* path = builder->path;
        VirtualNode* locations = GetLocations(path);
        PathNode* lastNode;
        if (path->base.size == 0)
            lastNode = 0;
        else
            lastNode = &static_cast<PathNode*>(path->allocator.data)[path->base.size - 1];
        BSPathingNode_SetActionAtNode(lastNode, &locations[end].action);
    }
    return true;
}
}   // namespace ns_BSPathBuilder_BuildStraightPathForVirtualNodes

// @f4 0x142524650
namespace ns_BSPathBuilder_BuildPathToNavMeshSearchStart {
struct PathingLocation {
    float position[3];
    void* cell;
    void* world;
    void* navmesh;
    uint16_t triangle;
    uint8_t flags, status;
    bool IsStartNode() const { return (status & 2) != 0; }
};
struct PathPoint {
    PathingLocation location;
    uint64_t links;
};
struct PointList {
    void* state;
    uint32_t capacity;
    union {
        PathPoint* heap;
        PathPoint inlinePoints[2];
    } storage;
    uint32_t size;
    uint32_t pathFlags;
    int splitIndex;

    PathingLocation& At(uint32_t index) {
        return (capacity & 0x80000000u ? storage.inlinePoints : storage.heap)[index].location;
    }
};
struct PathingRequest {
    char settings[0xdc];
    uint8_t traversalFlags;
};
struct PathingLog;
struct SearchNodes;
struct SearchContext;
struct NavmeshManager;
struct FindTriangleForLocationTraversableFilter {
    void* methods;
    float minimum, maximum;
    uint8_t flags;
};
struct StartNodeSearch {
    char state[0x38];
    PathingRequest* request;
    PointList* path;
    void* searchData;
    bool skipPrevious;
    PathingLog* Log() const;
};

void BSPathingLocation_ctor(PathingLocation*);
void BSPathingLocation_dtor(PathingLocation*);
PathingLocation* BSPathingLocation_ctor_2(PathingLocation*, const PathingLocation*);
bool BSPathBuilder_FindEntryPoint(StartNodeSearch*, PathingLocation&, PathingLocation&, PathingLocation&);
void BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation(SearchNodes*, PathingLocation*);
void FindTriangleForLocationTraversableFilter_ctor(FindTriangleForLocationTraversableFilter*, uint8_t, float, float);
bool BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(PathingLocation*, FindTriangleForLocationTraversableFilter&);
bool BSPathingLocation_HasNavMeshData(PathingLocation*);
bool BSPathingLocation_IsTraversable(PathingLocation*, uint8_t);
PathingLog* BSPathingRequest_GetPathBuilderTracker(const PathingRequest*);
PathingLog* BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
void IPathBuilderTracker_Warning(PathingLog*, const char*, ...);
void IPathBuilderTracker_Error(PathingLog*, const char*, ...);
extern NavmeshManager* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
int BSPathing_FindClosestEdges_BSPathfind(NavmeshManager*, PathingLocation&, uint8_t, int, SearchContext*);
int BSPathBuilder_BuildPathToValidNavMeshTriangle(StartNodeSearch*, PathingLocation&, SearchNodes*, bool, SearchContext*);
inline PathingLog* StartNodeSearch::Log() const {
    return request ? BSPathingRequest_GetPathBuilderTracker(request) : BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
}
inline void AppendLocation(SearchNodes* nodes, const PathingLocation& location) {
    PathingLocation copy;
    BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation(nodes, BSPathingLocation_ctor_2(&copy, &location));
}

// src: reasoned from the search diagnostics and the traversal filter used for the start location.
int FindStartTriangle(StartNodeSearch& search, int index, SearchNodes* nodes, SearchContext* context) {
    PathingLocation& point = search.path->At(index);
    if (index != 0 && !search.skipPrevious) {
        PathingLocation& previous = search.path->At(index - 1);
        if (index > search.path->splitIndex) {
            if (!previous.IsStartNode())
                goto checkCurrent;
        } else if (point.IsStartNode()) {
            goto checkCurrent;
        }
        PathingLocation start;
        BSPathingLocation_ctor(&start);
        if (BSPathBuilder_FindEntryPoint(&search, previous, point, start)) {
            AppendLocation(nodes, start);
            BSPathingLocation_dtor(&start);
            return 1;
        }
        BSPathingLocation_dtor(&start);
    }
checkCurrent:
    if (point.IsStartNode()) {
        FindTriangleForLocationTraversableFilter filter;
        FindTriangleForLocationTraversableFilter_ctor(&filter, search.request->traversalFlags, 0.0f, 64.0f);
        if (BSPathingLocation_ResolveNavMeshInfo_FindTriangleForLocationFilter(&point, filter)) {
            if (!BSPathingLocation_HasNavMeshData(&point) || !BSPathingLocation_IsTraversable(&point, search.request->traversalFlags)) {
                IPathBuilderTracker_Warning(search.Log(), "Start node isn't on the navmesh");
                switch (BSPathing_FindClosestEdges_BSPathfind(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, point, search.request->traversalFlags, 10, context)) {
                case 1: break;
                case 2: return BSPathBuilder_BuildPathToValidNavMeshTriangle(&search, point, nodes, true, context);
                default: return 2;
                }
            }
            AppendLocation(nodes, point);
            return 1;
        }
    } else {
        IPathBuilderTracker_Error(search.Log(), "Could not find a valid start triangle for the search");
    }
    return 2;
}
}   // namespace ns_BSPathBuilder_BuildPathToNavMeshSearchStart

// @f4 0x1425251a0
namespace ns_BSPathBuilder_GetStartLocation {
class BSNavmeshInfo;
class BSPathingCell;
class BSPathingRequest;
class MovementMessage;
class ScrapHeap;
class MovementLog;
template<class T> class BSTArray;
class BSPathingLocation {
public:
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
};
class BSVirtualPathingNode {
public:
    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
};
template<class T, unsigned N> class BSTSmallArray {
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        T* heap;
        T storage[N];
    };
public:
    BSTArrayBase count;
    const T& operator[](unsigned i) const { return (local ? storage : heap)[i]; }
};
class BSPathingSolution {
public:
    unsigned refCount;
    BSTSmallArray<BSVirtualPathingNode,2> VirtualPathingNodes;
    unsigned FindNodeIndex(const BSVirtualPathingNode* node) const {
        for (unsigned i=0; i<VirtualPathingNodes.count.size; ++i)
            if (&VirtualPathingNodes[i] == node)
                return i;
        return ~0u;
    }
};
MovementLog* BSPathingRequest_GetPathBuilderTracker(BSPathingRequest*);
MovementLog* BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
void IPathBuilderTracker_Message(MovementLog*, const char*, ...);
unsigned BSPathingSolution_GetVirtualPathingNodeIndex(BSPathingSolution*, const BSVirtualPathingNode*);
class BSPathBuilder;
bool BSPathBuilder_FindEntryPoint(BSPathBuilder*, BSVirtualPathingNode*, BSVirtualPathingNode*, BSPathingLocation*);
bool BSPathBuilder_FindClosestOpenEdge(BSPathBuilder*, BSVirtualPathingNode*, BSVirtualPathingNode*, BSPathingLocation*, bool);
extern const char str_VirtualNode_u_has_no_location_Attempting[], str_VirtualNode_u_has_no_location_Attempting_2[], str_VirtualNode_u_has_actual_location_data_F[];

class IPathBuilder {
public:
    virtual ~IPathBuilder();
};
class BSPathBuilder : public IPathBuilder {
    BSPathingLocation StartLocation;
    BSPathingRequest* spRequest;
    BSPathingSolution* spSolution;
    ScrapHeap* pScrapHeap;
    bool bPathUpdate;

    MovementLog* GetLog() const { return spRequest ? BSPathingRequest_GetPathBuilderTracker(spRequest) : BSTSingletonImplicit_NullPathBuilderTracker_QInstance(); }
    bool GetStartLocation(BSVirtualPathingNode* apPrevNode, BSVirtualPathingNode* apCurrentNode, BSPathingLocation* apRetPathingLocation);
};

// src: PC_PDB_2019 0x1425251a0
bool BSPathBuilder::GetStartLocation(BSVirtualPathingNode* apPrevNode, BSVirtualPathingNode* apCurrentNode, BSPathingLocation* apRetPathingLocation) {
    if (apPrevNode) {
        if (apPrevNode->Location.uiClientData & 1) {
            IPathBuilderTracker_Message(GetLog(), str_VirtualNode_u_has_no_location_Attempting, spSolution->FindNodeIndex(apPrevNode),
                          spSolution->FindNodeIndex(apCurrentNode), spSolution->FindNodeIndex(apPrevNode));
            if (BSPathBuilder_FindEntryPoint(this, apPrevNode, apCurrentNode, apRetPathingLocation))
                goto found;
        }
        if (!(apPrevNode->Location.uiClientData & 2))
            goto tryCurrent;
        {
            BSPathingSolution* solution = spSolution;
            MovementLog* log = GetLog();
            IPathBuilderTracker_Message(log, str_VirtualNode_u_has_no_location_Attempting_2, BSPathingSolution_GetVirtualPathingNodeIndex(solution, apCurrentNode), BSPathingSolution_GetVirtualPathingNodeIndex(solution, apPrevNode));
            if (!BSPathBuilder_FindClosestOpenEdge(this, apCurrentNode, apPrevNode, apRetPathingLocation, true))
                goto tryCurrent;
        }
    found:
        return true;
    }
tryCurrent:
    if (apCurrentNode->Location.uiClientData & 2) {
        IPathBuilderTracker_Message(GetLog(), str_VirtualNode_u_has_actual_location_data_F, spSolution->FindNodeIndex(apCurrentNode));
        return BSPathBuilder_FindClosestOpenEdge(this, apCurrentNode, apCurrentNode, apRetPathingLocation, true);
    }
    return false;
}
}   // namespace ns_BSPathBuilder_GetStartLocation

// @f4 0x1425253f0
namespace ns_BSPathBuilder_GetEndLocation {
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
};
class BSVirtualPathingNode {
public:
  BSPathingLocation Location;
  void *spActionAtNode;
};
template <class T, unsigned N> struct NodeArrayStorage {
  unsigned capacity;
  union {
    T *heap;
    T local[N];
  };
  const T &operator[](unsigned i) const {
    return (capacity >> 31 ? local : heap)[i];
  }
};
struct BSPathingSolution {
  unsigned references;
  struct NodeArray : NodeArrayStorage<BSVirtualPathingNode, 2>, BSTArrayBase {
  } VirtualPathingNodes;
  unsigned indexOf(const BSVirtualPathingNode *node) const {
    for (unsigned i = 0; i < VirtualPathingNodes.size; ++i)
      if (&VirtualPathingNodes[i] == node)
        return i;
    return ~0u;
  }
};
class BSPathingRequest;
struct PathLog;
extern PathLog *BSPathingRequest_GetPathBuilderTracker(BSPathingRequest *);
extern PathLog *BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
extern void IPathBuilderTracker_Message(PathLog *, const char *, ...);
extern unsigned BSPathingSolution_GetVirtualPathingNodeIndex(BSPathingSolution *, BSVirtualPathingNode *);
class BSPathBuilder {
  void *interfaceTable;
  BSPathingLocation StartLocation;
  BSPathingRequest *spRequest;
  BSPathingSolution *spSolution;
  void *pScrapHeap;
  bool bPathUpdate;

  PathLog *log() const {
    return spRequest ? BSPathingRequest_GetPathBuilderTracker(spRequest) : BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
  }
  bool FindExitPoint(BSVirtualPathingNode *, BSVirtualPathingNode *,
                     BSPathingLocation &);
  bool BSPathBuilder_FindClosestOpenEdge(BSVirtualPathingNode *, const NiPoint3 &,
                     BSPathingLocation *, bool);
  bool GetEndLocation(BSVirtualPathingNode *, BSVirtualPathingNode *,
                      BSPathingLocation *);
};

// src: PC_PDB_2019 0x1425253f0
bool BSPathBuilder::GetEndLocation(BSVirtualPathingNode *apCurrentNode,
                                   BSVirtualPathingNode *apNextNode,
                                   BSPathingLocation *apRetPathingLocation) {
  bool success = false;
  if (apNextNode) {
    if (apNextNode->Location.uiClientData & 1) {
      IPathBuilderTracker_Message(
          log(),
          "VirtualNode %u has no location, Attempting to Find an exit point "
          "from Virtual Node %u to the NavMesh of Virtual Node %u",
          spSolution->indexOf(apNextNode), spSolution->indexOf(apCurrentNode),
          spSolution->indexOf(apNextNode));
      success = FindExitPoint(apCurrentNode, apNextNode, *apRetPathingLocation);
    }
    if (!success && (apNextNode->Location.uiClientData & 2)) {
      BSPathingSolution *solution = spSolution;
      PathLog *logger = log();
      IPathBuilderTracker_Message(logger,
                    "VirtualNode %u has no location, Attempting to use the "
                    "location of VirtualNode %u to find closest open edge",
                    BSPathingSolution_GetVirtualPathingNodeIndex(solution, apCurrentNode),
                    BSPathingSolution_GetVirtualPathingNodeIndex(solution, apNextNode));
      success = BSPathBuilder_FindClosestOpenEdge(apCurrentNode, apNextNode->Location.Location,
                              apRetPathingLocation, false);
    }
    if (success)
      return true;
  }
  if (apCurrentNode->Location.uiClientData & 2) {
    IPathBuilderTracker_Message(
        log(),
        "VirtualNode %u has actual location data, Finding closest open edge",
        spSolution->indexOf(apCurrentNode));
    return BSPathBuilder_FindClosestOpenEdge(apCurrentNode, apCurrentNode->Location.Location,
                         apRetPathingLocation, false);
  }
  return false;
}
}   // namespace ns_BSPathBuilder_GetEndLocation

// @f4 0x142526f00
namespace ns_BSPathBuilder_TryBuildStraightPath {
// Vtables of the line of sight filter interface and of the triangle flag adapter.  src: RTTI
extern const unsigned char BSPathing_CheckLineOfSightFilter_vftable[];
extern const unsigned char CheckLineOfSightTriangleFlagFiltersAdapter_vftable[];
// The pathing singleton.  src: PDB 1.10.155
extern void* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;

struct CheckLineOfSightFilter_vtbl;
struct CheckLineOfSightFilter {
    CheckLineOfSightFilter_vtbl* __vftable;
};

struct BSNavmeshFlagFilters;
struct BSPathingLocation;

// Adapts the triangle flag filters of a request for the line of sight test.  src: PDB 1.10.155
struct CheckLineOfSightTriangleFlagFiltersAdapter : CheckLineOfSightFilter {
    const BSNavmeshFlagFilters* rFlagFilters;
};

// Block state of a small inline array.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore {
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union BufferValue {
        uint8_t InternalA[8];
        void* pExternal;
    } Buffer;
};

// The inline storage of a small array, overlaid by the block state.  src: PDB 1.10.155
union BSTArrayExtendedBuffer {
    BSTSmallArrayHeapAllocatorCore Core;
    uint8_t BufferSpaceExtension[0x48];
};

// The block of a small inline array.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocator {
    BSTArrayExtendedBuffer ExtendedBuffer;
};

// A forced or forbidden navmesh flag with the cost of every outcome.  src: PDB 1.10.155
struct FlagCosts {
    uint32_t uiFlag;
    float fHasFlagCost;
    float fDoesntHaveFlagCost;
    float fChangedFlagCost;
};

// The inline four-entry flag cost array of a filter set.  src: PDB 1.10.155
struct FlagCostsArray : BSTSmallArrayHeapAllocator, BSTArrayBase {
};

// The navmesh flags a search must have and must not have.  src: PDB 1.10.155
struct BSNavmeshFlagFilters {
    FlagCostsArray FlagCostsA;
    uint32_t uiMustHaveFlags;
    uint32_t uiCantHaveFlags;
};

// One intrusive smart pointer, only read here.  src: PDB 1.10.155
struct BSTSmartPointerValue {
    void* pPtr;
};

// Builds and validates paths on the navmesh.  src: PDB 1.10.155
struct BSPathBuilder {
    char pad_00[0x38];
    BSTSmartPointerValue spRequest;
    BSTSmartPointerValue spSolution;

    bool TryBuildStraightPath(BSPathingLocation* aStartLocation, BSPathingLocation* aGoalLocation);
};

// Array count constructor and destructor.  src: BSTArray.h
void BSTArrayBase_ctor(BSTArrayBase* apCount);
void BSTArrayBase_dtor(BSTArrayBase* apCount);

// Frees the block of a small array allocator.  src: PDB 1.10.155
void BSTSmallArrayHeapAllocatorCore_Deallocate(BSTSmallArrayHeapAllocatorCore* apCore);

// Fills the flag filters from the current request.  src: PDB 1.10.155
void CreateFilters(BSTSmartPointerValue* apRequest, BSNavmeshFlagFilters* apFilters);

// Builds a straight path between two locations.  src: PDB 1.10.155
bool BSPathing_BuildStraightPath(void* apPathing, void* apStart, void* apGoal, void* apRequest,
                   CheckLineOfSightFilter* apFilter, void* apSolution);

// Tries a straight line between the start and the goal, filtered by the request's flags.  src: PDB 1.10.155
bool BSPathBuilder::TryBuildStraightPath(BSPathingLocation* aStartLocation, BSPathingLocation* aGoalLocation)
{
    CheckLineOfSightTriangleFlagFiltersAdapter triangleFlagsAdapter;
    BSNavmeshFlagFilters flagFilters;
    BSTSmallArrayHeapAllocatorCore* pCore;
    bool result;

    pCore = &flagFilters.FlagCostsA.ExtendedBuffer.Core;
    pCore->uiAllocSize = 0;
    pCore->uiUsingInternalBuffer = 1;
    BSTArrayBase_ctor(&flagFilters.FlagCostsA);
    flagFilters.uiMustHaveFlags = 0;
    flagFilters.uiCantHaveFlags = 0;
    CreateFilters(&this->spRequest, &flagFilters);
    triangleFlagsAdapter.__vftable = (CheckLineOfSightFilter_vtbl*)CheckLineOfSightTriangleFlagFiltersAdapter_vftable;
    triangleFlagsAdapter.rFlagFilters = &flagFilters;
    result = BSPathing_BuildStraightPath(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, aStartLocation, aGoalLocation, this->spRequest.pPtr,
                           &triangleFlagsAdapter, this->spSolution.pPtr);
    triangleFlagsAdapter.__vftable = (CheckLineOfSightFilter_vtbl*)BSPathing_CheckLineOfSightFilter_vftable;
    if (pCore->uiUsingInternalBuffer != 0 || pCore->Buffer.pExternal != nullptr)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(pCore);
        flagFilters.FlagCostsA.size = 0;
    }
    BSTArrayBase_dtor(&flagFilters.FlagCostsA);
    return result;
}
}   // namespace ns_BSPathBuilder_TryBuildStraightPath

// @f4 0x142527580
namespace ns_BSPathBuilder_RunPathSmoother {
struct NavigationQuery;
struct NavigationMesh;
struct PathSmoother;
struct TrianglePath;
struct PathEndpoints;
struct PathOptions;
struct SmoothedPath;
struct PathSegments;

struct PreferredTriangles
{
    virtual ~PreferredTriangles();
    long referenceCount;
};

struct RayCastSettings
{
    uint32_t flags;
    PreferredTriangles* preferredTriangles;
    bool useWater;
    bool restrictToPreferred;

    void Release()
    {
        PreferredTriangles* triangles = preferredTriangles;
        if (triangles && !_InterlockedDecrement(&triangles->referenceCount))
            delete triangles;
    }
};

struct PreferredTriangleRayCast
{
    const void* dispatch;
    RayCastSettings settings;
};

struct PathSmoothingJob
{
    uint64_t pathSearchState[7];
    NavigationQuery* query;
    NavigationMesh* mesh;

    NavigationQuery* Query() const { return query; }
    NavigationMesh* Mesh() const { return mesh; }

    bool BSPathBuilder_RunPathSmoother(const TrianglePath* path, const PathEndpoints* endpoints, const PathOptions* options,
                       SmoothedPath* result, PathSegments* segments);
};

extern PathSmoother* BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS;
void BSPathingRequest_GetSmoothingParameters(NavigationQuery* query, RayCastSettings* settings);
PreferredTriangleRayCast* PathSmootherRayCastUsePreferredTris_ctor(PreferredTriangleRayCast* rayCast, const RayCastSettings* settings);
void PathSmootherRayCastUsePreferredTris_dtor(PreferredTriangleRayCast* rayCast);
bool BSPathing_PiecewiseSmoothPath_IPathSmootherRayCast_BSPathfind_2(PathSmoother* smoother, NavigationQuery* query, NavigationMesh* mesh,
                   PreferredTriangleRayCast* rayCast, const TrianglePath* path, const PathEndpoints* endpoints,
                   const PathOptions* options, SmoothedPath* result, PathSegments* segments);

bool PathSmoothingJob::BSPathBuilder_RunPathSmoother(const TrianglePath* path, const PathEndpoints* endpoints, const PathOptions* options,
                                    SmoothedPath* result, PathSegments* segments)
{
    RayCastSettings settings;
    settings.preferredTriangles = 0;
    BSPathingRequest_GetSmoothingParameters(Query(), &settings);

    PreferredTriangleRayCast rayCast;
    PathSmootherRayCastUsePreferredTris_ctor(&rayCast, &settings);
    const bool success = BSPathing_PiecewiseSmoothPath_IPathSmootherRayCast_BSPathfind_2(BSTSingletonExplicit_BSPathing_QinstancePtr_pInstanceS, Query(), Mesh(), &rayCast, path, endpoints, options, result, segments);
    PathSmootherRayCastUsePreferredTris_dtor(&rayCast);
    settings.Release();
    return success;
}
}   // namespace ns_BSPathBuilder_RunPathSmoother

// @f4 0x142527660
#pragma push_macro("NIPOINT3_ZERO")
namespace ns_BSPathBuilder_ValidateCurvatureOrClearTangentAtNode {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
    return *this;
  }
};
#define NIPOINT3_ZERO (*reinterpret_cast<const NiPoint3 *>(&NiPoint3_ZERO))
extern const float NiPoint3_ZERO[3];

class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
  NiPoint3A() {}
  NiPoint3A(const NiPoint3 &p) {
    x = p.x;
    y = p.y;
    z = p.z;
  }
  NiPoint3A(__m128 v) { _mm_store_ps(&x, v); }
  NiPoint3A &operator=(const NiPoint3A &p) {
    _mm_store_ps(&x, p.Get());
    return *this;
  }
  __m128 Get() const { return _mm_load_ps(&x); }
  NiPoint3A operator-(const NiPoint3A &p) const {
    return NiPoint3A(_mm_sub_ps(Get(), p.Get()));
  }
  NiPoint3A operator-() const {
    return NiPoint3A(_mm_sub_ps(_mm_setzero_ps(), Get()));
  }
  float Dot(const NiPoint3A &p) const {
    __m128 m = _mm_mul_ps(Get(), p.Get());
    __m128 t = _mm_shuffle_ps(m, m, 0x99);
    m = _mm_add_ss(m, t);
    t = _mm_shuffle_ps(t, t, 0x55);
    m = _mm_add_ss(m, t);
    return _mm_cvtss_f32(m);
  }
  float SqrLength() const { return Dot(*this); }
};

extern float fSmallVectorSqrLengthS_BSPathBuilder;

struct BSPathingNode {
  char location[0x38];
  NiPoint3 kTangent;
  char pad[0x48 - 0x44];
};

class BSPathingSolution {
public:
  bool FindPointOnPath(float afCurrentParameter, float afDist, bool abForward,
                       float &arfNewSplineT, NiPoint3A &arNewPoint,
                       float afTolerance) const;
  bool ComputeLocationFromParameter(float afCurrentSplineParameter,
                                    NiPoint3A &arOutLoc) const;
  bool FindTangentOnPath(float afCurrentParameter,
                         NiPoint3 &arReturnTangent) const;
  char pad[0x90];
  BSPathingNode *pNodes;
  unsigned uiCapacity;
  unsigned uiPad;
  unsigned uiSize;
  BSPathingNode *GetNode(unsigned i) { return &pNodes[i]; }
};

class BSPathBuilder {
public:
  bool ValidateCurvatureOrClearTangentAtNode(BSPathingSolution &arPath,
                                             unsigned aNodeToCheckC,
                                             float aRadiusC);
};

// src: PC_PDB_2019 0x142527660
bool BSPathBuilder::ValidateCurvatureOrClearTangentAtNode(
    BSPathingSolution &arPath, unsigned aNodeToCheckC, float aRadiusC) {
  bool bForward = aNodeToCheckC != arPath.uiSize - 1;
  float unusedParameter = 0;
  NiPoint3A radiusAwayPoint(NIPOINT3_ZERO);
  NiPoint3A parameterLocation(NIPOINT3_ZERO);
  NiPoint3A parameterTangent(NIPOINT3_ZERO);
  float fParameter = (float)aNodeToCheckC;
  if (arPath.FindPointOnPath(fParameter, aRadiusC, bForward, unusedParameter,
                             radiusAwayPoint, 1.0f) &&
      arPath.ComputeLocationFromParameter(fParameter, parameterLocation) &&
      arPath.FindTangentOnPath(fParameter, parameterTangent)) {
    NiPoint3A dir = radiusAwayPoint - parameterLocation;
    if (!bForward)
      dir = -dir;
    if (dir.SqrLength() > fSmallVectorSqrLengthS_BSPathBuilder &&
        parameterTangent.SqrLength() > fSmallVectorSqrLengthS_BSPathBuilder &&
        !(parameterTangent.Dot(dir) >= 0)) {
      BSPathingNode *pNode = arPath.GetNode(aNodeToCheckC);
      if (pNode)
        pNode->kTangent = NIPOINT3_ZERO;
      return false;
    }
  }
  return true;
}
}   // namespace ns_BSPathBuilder_ValidateCurvatureOrClearTangentAtNode
#pragma pop_macro("NIPOINT3_ZERO")

// @f4 0x142527840
namespace ns_AddLoadedPathMeshes {
class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
void BSCRC32_GenerateCRC_2(uint32_t& auiCRC, uint32_t auiKey, uint32_t auiSeed);

// One navmesh of the pathing graph.  src: PC_PDB_2019 BSNavmeshInfo
class BSNavmeshInfo {
public:
    uint32_t NavMeshID;
};

// A BSScrapArray<const BSNavmeshInfo*>.  src: PC_PDB_2019 BSScrapArray
class Unknown_InfoArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t GetItemIndex(const BSNavmeshInfo* const& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<const BSNavmeshInfo* const*>(pBuffer)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const BSNavmeshInfo* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(const BSNavmeshInfo*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            const BSNavmeshInfo** slot = static_cast<const BSNavmeshInfo**>(pBuffer) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// A point on a navmesh.  src: PC_PDB_2019 BSPathingLocation
struct Unknown_Location {
    float x;
    float y;
    float z;
    uint32_t unk0c;
    const BSNavmeshInfo* pNavMesh;
    void* pNavMeshes;
    void* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// src: PC_PDB_2019 BSVirtualPathingNode
struct BSVirtualPathingNode {
    Unknown_Location Location;
    void* spActionAtNode;
};

// A BSTSmallArray<BSVirtualPathingNode, 2>.
class Unknown_NodeArray {
public:
    const BSVirtualPathingNode& operator[](uint32_t auiIndex) const
    {
        const BSVirtualPathingNode* pNodes;
        if (uiCapacityAndFlag & 0x80000000) {
            pNodes = reinterpret_cast<const BSVirtualPathingNode*>(&LocalNodes);
        } else {
            pNodes = pHeapNodes;
        }
        return pNodes[auiIndex];
    }

    uint32_t uiCapacityAndFlag;
    union {
        BSVirtualPathingNode* pHeapNodes;
        BSVirtualPathingNode LocalNodes[2];
    };
    BSTArrayBase kBase;
};

// A path being built.  src: PC_PDB_2019 BSPathingSolution (VirtualPathingNodes, a BSTSmallArray<BSVirtualPathingNode,2>, at 0x08)
class BSPathingSolution {
public:
    uint32_t uiRefCount;
    Unknown_NodeArray VirtualPathingNodes;
    int32_t iFirstLoadedVirtualNodeIndex;
    int32_t iLastLoadedVirtualNodeIndex;
};

class BSNavmesh;

// One slot of the loaded-navmesh table.
struct Unknown_Entry {
    uint32_t uiKey;
    BSNavmesh* spValue;
    Unknown_Entry* pNext;
};

// A BSTScrapHashMap<unsigned int, BSTSmartPointer<BSNavmesh> >.  src: PC_PDB_2019 BSTScrapHashMap
class Unknown_Map {
public:
    bool Contains(uint32_t auiKey) const
    {
        uint32_t uiHash;
        BSCRC32_GenerateCRC_2(uiHash, auiKey, 0);
        bool bFound = false;
        if (pEntries) {
            const Unknown_Entry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->uiKey == auiKey) {
                        bFound = true;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return bFound;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    const Unknown_Entry* pSentinel;
    void* pAllocator;
    Unknown_Entry* pEntries;
};

// Adds the loaded navmeshes of the path's loaded nodes to arOutAllowedMeshesA, once each.
// src: PC_PDB_2019 0x142527840 (`anonymous namespace'::AddLoadedPathMeshes)
void AddLoadedPathMeshes(Unknown_InfoArray& arOutAllowedMeshesA, const BSPathingSolution& arPathSoFar, uint32_t auiFirstLoadedVirtualNode, uint32_t auiLastLoadedVirtualNode, const Unknown_Map& aspLoadedNavmeshes)
{
    for (uint32_t i = auiFirstLoadedVirtualNode; i <= auiLastLoadedVirtualNode; ++i) {
        const BSNavmeshInfo* pInfo = arPathSoFar.VirtualPathingNodes[i].Location.pNavMesh;
        if (aspLoadedNavmeshes.Contains(pInfo->NavMeshID)) {
            if (arOutAllowedMeshesA.GetItemIndex(pInfo) == (uint32_t)-1) {
                arOutAllowedMeshesA.Add(pInfo);
            }
        }
    }
}
}   // namespace ns_AddLoadedPathMeshes

// @f4 0x1425279d0
namespace ns_AddConnectedPreferredMeshes {
struct vc0 {
    virtual float s0();
};

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern unsigned char BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS[];
extern unsigned char BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS[];
void BSCRC32_GenerateCRC_2(__int64, int, int);
void BSTArrayBase_ctor(__int64);
void BSTArrayBase_InitialReserve(__int64, __int64, int, int);
__int64 BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);
__int64 BSNavmeshInfoMap_FindPreferredConnectedNavmeshInfosFromPoint(__int64, __int64, __int64, float, __int64);
void AddUnique_BSNavmeshInfo_BSScrapArrayAllocator(__int64, __int64);

__int64 AddConnectedPreferredMeshes(__int64 a0, __int64 a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[6]; } lframe;
    __int64 v1008;
    __int64 v1013;
    __int64 v1014;
    __int64 v1028;
    __int64 v1029;
    unsigned int v1030;
    unsigned int v1031;
    __int64 v1032;
    __int64 v1033;
    __int64 v1047;
    __int64 v1049;
    float v1057;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;
    __int64 v1066;
    float v1067;
    unsigned int v1081;
    __int64 v1082;
    __int64 v1083;
    unsigned int v1084;
    __int64 v1085;
    unsigned int v1086;
    __int64 v1087;
    unsigned int v1088;
    __int64 v1102;
    unsigned int v1103;
    __int64 v1104;
    int v_lh1;
    __int64 v1105;
    __int64 v1106;
    __int64 v1107;
    __int64 v1108;
    __int64 v1109;
    __int64 v1110;
    __int64 v1111;
    __int64 v1126;
    __int64 v1140;
    __int64 t18;
    __int64 t19;
    __int64 t25;
    v1008 = (unsigned int)(*(unsigned short*)((char*)((__int64)(a1)) + 58));
    if ((unsigned short)*(unsigned short*)((char*)((__int64)(a1)) + 88) < (unsigned short)(v1008)) {
        v1013 = (unsigned int)((unsigned int)0);
        v1014 = (__int64)((__int64)&lframe + (__int64)40);
        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1013);
        *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1013);
        *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1013));
        BSTArrayBase_ctor((__int64)(v1014));
        v1028 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
        *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1028);
        v1029 = (__int64)((__int64)&lframe + (__int64)16);
        v1030 = (unsigned int)((unsigned int)(v1013) + (unsigned int)8);
        v1031 = (unsigned int)((unsigned int)(v1013) + (unsigned int)32);
        v1032 = (__int64)((__int64)&lframe);
        v1033 = (__int64)((__int64)&lframe + (__int64)40);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1029);
        BSTArrayBase_InitialReserve((__int64)(v1033), (__int64)(v1032), (int)((int)(v1031)), (int)((int)(v1030)));
        v1047 = (__int64)((__int64)(*(__int64*)BSTSingletonExplicit_BSPathingCellManager_QinstancePtr_pInstanceS));
        (*(__int64*)((char*)(v1047)));
        v1049 = (__int64)((__int64)(*(__int64*)BSTSingletonExplicit_BSNavmeshInfoMap_QinstancePtr_pInstanceS));
        v1057 = (float)((vc0*)(v1047))->s0();
        v1063 = (__int64)((__int64)&lframe + (__int64)16);
        v1064 = (__int64)(a2);
        v1065 = (__int64)(a1);
        v1066 = (__int64)(v1049);
        v1067 = (float)(v1057);
        BSNavmeshInfoMap_FindPreferredConnectedNavmeshInfosFromPoint((__int64)(v1066), (__int64)(v1065), (__int64)(v1064), (float)(v1067), (__int64)(v1063));
        v1081 = (unsigned int)((unsigned int)(v1013));
        if ((unsigned int)*(int*)((char*)((__int64)&lframe) + 40) > (unsigned int)(v1013)) {
            do {
                v1082 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
                v1083 = (unsigned int)(v1081);
                v1084 = (unsigned int)((unsigned int)0);
                v1085 = (__int64)(*(__int64*)((char*)(v1082) + (v1083)*8));
                v1086 = (unsigned int)(*(int*)((char*)(v1085)));
                v1087 = (__int64)((__int64)&v_lh1);
                v1088 = (unsigned int)(v1086);
                BSCRC32_GenerateCRC_2((__int64)(v1087), (int)((int)(v1088)), (int)((int)(v1084)));
                v1102 = (__int64)(*(__int64*)((char*)(a3) + 40));
                if (v1102 != (__int64)0) {
                    v1103 = (unsigned int)(*(int*)((char*)(a3) + 12));
                    v1104 = (unsigned int)(v_lh1);
                    v1105 = (unsigned int)(v1103 - (unsigned int)1);
                    v1106 = (__int64)(v1105 & v1104);
                    t18 = (__int64)(v1106 << (int)1);
                    v1107 = (__int64)(v1106 + t18);
                    t19 = (__int64)(v1107 << (int)3);
                    v1108 = (__int64)(v1102 + t19);
                    if (v1108 != (__int64)0) {
                        if ((__int64)*(__int64*)((char*)(v1108) + 16) != v1013) {
                            LocalL:;
                            if ((int)*(int*)((char*)(v1108)) != (int)(v1086)) {
                                v1108 = (__int64)(*(__int64*)((char*)(v1108) + 16));
                                if (v1108 == (__int64)0) goto LCopy;
                                if (v1108 != (__int64)*(__int64*)((char*)(a3) + 24)) goto LocalL;
                                goto LCopy;
                            }
                            v1109 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
                            v1110 = (__int64)(a0);
                            t25 = (__int64)(v1083 << (int)3);
                            v1111 = (__int64)(v1109 + t25);
                            AddUnique_BSNavmeshInfo_BSScrapArrayAllocator((__int64)(v1110), (__int64)(v1111));
                        }
                    }
                }
                LCopy:;
                v1081 = (unsigned int)(v1081 + (unsigned int)1);
            } while (v1081 < (unsigned int)*(int*)((char*)((__int64)&lframe) + 40));
        }
        if ((__int64)*(__int64*)((char*)((__int64)&lframe) + 24) != v1013) {
            v1126 = (__int64)((__int64)&lframe + (__int64)16);
            BSScrapArrayAllocator_Deallocate((__int64)(v1126));
            *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1013));
        }
        v1140 = (__int64)((__int64)&lframe + (__int64)40);
        v1008 = (__int64)BSTArrayBase_dtor((__int64)(v1140));
    }
    return (__int64)(v1008);
}
}   // namespace ns_AddConnectedPreferredMeshes

// @f4 0x142527db0
namespace ns_SetAllowedNavmeshArray {
extern uint32_t uSmallNavmeshInfoPathSC_uValue_str;
void AddLoadedPathMeshes(uint64_t, uint64_t, uint32_t, uint32_t, uint64_t);
void AddConnectedPreferredMeshes(uint64_t, uint64_t, uint64_t, uint64_t);
void UseAllLoadedNavmeshes(uint64_t, uint64_t);

void SetAllowedNavmeshArray(short arg1,int64_t arg2,uint64_t arg3,uint32_t arg4, uint64_t arg5,uint32_t arg6,uint64_t arg7,uint64_t arg8)
{
  uint32_t value1;
  int64_t value2;
  int64_t value3;

  if (arg1 == 0) {
    AddLoadedPathMeshes((uint64_t)(arg2), (uint64_t)(arg3), (uint32_t)(arg4), (uint32_t)(arg6), (uint64_t)(arg8));
    value1 = *(uint32_t *)(arg2 + 0x18);
    if (value1 == 0) {
      UseAllLoadedNavmeshes((uint64_t)(arg2), (uint64_t)(arg8));
      return;
    }
    if (value1 <= uSmallNavmeshInfoPathSC_uValue_str) {
      value2 = **(int64_t **)(arg2 + 8);
      value3 = (*(int64_t **)(arg2 + 8))[value1 - 1];
      if ((value2 != 0) && (value3 != 0)) {
        AddConnectedPreferredMeshes((uint64_t)(arg2), (uint64_t)(value2), (uint64_t)(arg5), (uint64_t)(arg8));
        AddConnectedPreferredMeshes((uint64_t)(arg2), (uint64_t)(value3), (uint64_t)(arg7), (uint64_t)(arg8));
      }
    }
  }
  else if (arg1 == 1) {
    UseAllLoadedNavmeshes((uint64_t)(arg2), (uint64_t)(arg8));
    return;
  }
  return;
}
}   // namespace ns_SetAllowedNavmeshArray

// @f4 0x142527e80
namespace ns_MakePathFromNodeCenters {
struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    uint8_t pad10[0x8];
    uint32_t m18;
};

struct Object2
{
    uint8_t pad0[0x90];
    unsigned char m90;
};

struct Entry
{
    void* m0;
    uint32_t pad8[0x8];
    uint8_t m10[0x10];
};

struct StackObj20
{
    float m0;
    float m4;
    float m8;
};

extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
void* BSTArray_Add_BSPathingNode(void*, void*, void*);
void* BSPathingLocation_ctor_2(void*, void*);
void* BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo(void*, void*, void*);
void* BSPathingLocation_dtor(void*);
void* BSNavmesh_QNavmeshInfo(void*);

void MakePathFromNodeCenters(Object* arNodes, Object2* arPathSoFar)
{
    unsigned char loc[48];
    unsigned char tmp2[48];
    StackObj20 point;
    uint32_t i = 0;
    if ((&arNodes->m18)[0] > i)
    {
        uint8_t* pathBase = (uint8_t*)arPathSoFar + 0x90;
        do
        {
            void* entries = arNodes->m8;
            uint64_t offset = (uint64_t)i << 5;
            BSPathingLocation_ctor_NiPoint3_BSNavmeshInfo(loc, (uint8_t*)entries + 0x10 + offset, (BSNavmesh_QNavmeshInfo(*(void**)((uint8_t*)entries + offset))));
            point.m0 = NiPoint3_ZERO;
            point.m4 = NiPoint3_ZERO_y;
            point.m8 = NiPoint3_ZERO_z;
            void* copy = BSPathingLocation_ctor_2(tmp2, loc);
            BSTArray_Add_BSPathingNode(pathBase, copy, &point);
            BSPathingLocation_dtor(loc);
        } while (++i < arNodes->m18);
    }
}
}   // namespace ns_MakePathFromNodeCenters

// @f4 0x142527f60
namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable[];
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern float NiPoint3_ZERO;
int BSTArrayBase_AddUninitialized(void*, void*, int, int);
void* BSPathingLocation_ctor_2(void*, void*);
void BSPathingLocation_dtor(void*);
void BSPathingNode_ctor_BSPathingLocation_NiPoint3(void*, void*, const float&);

int BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation(Object* apArg1, void* apArg2)
{
    StackObj20 tmp;
    unsigned char tmp2[48];
    int value = apArg1->m10;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    unsigned int result = BSTArrayBase_AddUninitialized(&apArg1->m18, &tmp, value, 0x48);
    tmp.m0 = BSTArrayBase_IAllocatorFunctor_vftable;
    if (result != -1)
    {
        void* result2 = BSPathingLocation_ctor_2(tmp2, apArg2);
        uint64_t offset = (uint64_t)result * 9;
        if (((uint8_t*)apArg1->m8 + offset * 8) != 0)
        {
            BSPathingNode_ctor_BSPathingLocation_NiPoint3((uint8_t*)apArg1->m8 + offset * 8, result2, NiPoint3_ZERO);
        }
        BSPathingLocation_dtor(result2);
    }
    BSPathingLocation_dtor(apArg2);
    return result;
}
}   // namespace ns_BSTArray_BSPathingNode_BSScrapArrayAllocator_Add_BSPathingLocation

// @f4 0x142528010
namespace ns_BSTArray_ConstructItems_BSPathBuilder {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};

namespace BSPathBuilderMeander {
struct NodeData {
    unsigned nodeIndex;
    NiPoint3 position;
};
}
class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pData;
    unsigned int uiCapacity;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class A>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A aP0);
};

template<> template<>
// src: PC_PDB_2019 0x142528010
void BSTArray<BSPathBuilderMeander::NodeData, BSScrapArrayAllocator>::ConstructItems<const BSPathBuilderMeander::NodeData&>(
    unsigned int aiStartIndex, unsigned int aiCount, const BSPathBuilderMeander::NodeData& aP0)
{
    typedef BSPathBuilderMeander::NodeData Item;
    Item* next = static_cast<Item*>(pData) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++next)
        new (next) Item(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_BSPathBuilder

// @f4 0x1425281a0
namespace ns_BSTArray_ConstructItems_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation {
extern uint8_t NiPoint3_ZERO[];
extern void BSPathingLocation_dtor(uint64_t);
extern void BSPathingNode_ctor_BSPathingLocation_NiPoint3(uint64_t, uint64_t, uint64_t);

void BSTArray_ConstructItems_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation(int64_t argument1,uint64_t argument2,uint32_t argument3,uint64_t argument4)
{
  int64_t value1;
  uint64_t value2;

  value1 = *(int64_t *)(argument1 + 8) + (argument2 & 0xffffffff) * 0x48;
  if (argument3 != 0) {
    value2 = (uint64_t)argument3;
    do {
      if (value1 != 0) {
        BSPathingNode_ctor_BSPathingLocation_NiPoint3((uint64_t)(value1), (uint64_t)(argument4), (uint64_t)(NiPoint3_ZERO));
      }
      value1 = value1 + 0x48;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  BSPathingLocation_dtor((uint64_t)(argument4));
  return;
}
}   // namespace ns_BSTArray_ConstructItems_BSPathingNode_BSScrapArrayAllocator_BSPathingLocation

// @f4 0x142528200
namespace ns_Find_bool_ArrayEqualFunctor_bool_bool_BSScrapArrayAllocator_bool {
struct Find_bool_ArrayEqualFunctor_bool_bool_BSScrapArrayAllocator_bool_Struct {
    uint64_t unk00;
    uint8_t* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t count;
};

extern "C" uint32_t Find_bool_ArrayEqualFunctor_bool_bool_BSScrapArrayAllocator_bool(Find_bool_ArrayEqualFunctor_bool_bool_BSScrapArrayAllocator_bool_Struct* self, uint8_t* value, uint32_t start)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = start;
    if (start < count) {
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            uint8_t* data = self->data;
            uint8_t v = *value;
            if (data[i] == v) {
                idx = i;
            }
            ++i;
        } while (i < count);
    }
    return idx;
}
}   // namespace ns_Find_bool_ArrayEqualFunctor_bool_bool_BSScrapArrayAllocator_bool

// @f4 0x142528250
namespace ns_Find_bool_BSScrapArrayAllocator_bool {
struct Array {
    void* unused0;
    uint8_t* data;
    void* unused10;
    uint32_t count;
};

// Returns the index of the first byte from `start` on that equals the key byte, or -1.
int Find_bool_BSScrapArrayAllocator_bool(const Array* array, const uint8_t* key, uint32_t start)
{
    int found = -1;
    for (uint32_t i = start; i < array->count && found == -1; ++i) {
        if (array->data[i] == *key) {
            found = i;
        }
    }
    return found;
}
}   // namespace ns_Find_bool_BSScrapArrayAllocator_bool

// @f4 0x1425282a0
namespace ns_BSTScatterTableKernel_GetAt_BSNavmesh_NoOpPreviousValueFunctor {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_BSNavmesh_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSNavmesh_NoOpPreviousValueFunctor

// @f4 0x142528300
namespace ns_BSTScatterTableBase_KillTable_BSNavmesh {
// A shared object released by reference count.  src: reasoned name
struct SharedObject
{
    virtual ~SharedObject();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry
{
    uint64_t unk00;                  // 0x00
    SharedObject* value;   // 0x08
    MapEntry* next;        // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                  // 0x00
    uint32_t count;                  // 0x04
    uint32_t unk08;                  // 0x08
    uint32_t unk0c;                  // 0x0c
    uint32_t unk10;                  // 0x10
    uint32_t unk14;                  // 0x14
    void* allocator;                 // 0x18
    MapEntry* buckets;     // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, SharedObject** value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_BSNavmesh(HashMap* map, EntryCallback callback, bool freeBuckets)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    SharedObject* object = entry->value;
                    entry->next = 0;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSNavmesh

// @f4 0x1425283c0
namespace ns_AutoRegisterPathBuilderFactory_ctor_BSPathingRequest {
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);
extern "C" void* BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase();
extern "C" bool BSTScatterTableKernel_SetAt_QuestPathingRequest_2(void* table, void* buckets, uint32_t hash, const uint32_t* key, void** subject, uint8_t* result);
extern "C" void BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(void* table);

// The class virtual table installed by the factory.  src: RTTI (class key)
extern "C" uint8_t AutoRegisterPathBuilderFactory_vftable_BSPathingRequest[];

// The path builder registry: a header, then the counted table whose bucket block sits at 0x618.  src: reasoned name
struct PathRegistry {
    char pad00[0x618];
    void* buckets;  // 0x618
};

// The factory object registered by this constructor.  src: reasoned name
struct PathBuilderFactory {
    void* vtable;  // 0x00
};

// Registers the factory for the given class id, growing the table until it accepts it.  src: reasoned name
PathBuilderFactory* PathBuilderFactory_Init(PathBuilderFactory* self, uint32_t classId)
{
    *(void**)self = AutoRegisterPathBuilderFactory_vftable_BSPathingRequest;
    void* subject = self;
    __declspec(align(8)) uint32_t hash;
    // one-byte out flag of the table insert; only its address is passed
    uint8_t result;
    uint32_t key = classId;

    PathRegistry* registry = (PathRegistry*)((char*)BSTSingletonImplicit_QInstance_IPathBuilderFactoryBase() + 8);

    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t h = hash;

    while (!BSTScatterTableKernel_SetAt_QuestPathingRequest_2(registry, registry->buckets, h, &classId, &subject, &result))
        BSTScatterTableBase_Rehash_IPathBuilderFactoryBase(registry);

    return self;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_ctor_BSPathingRequest

// @f4 0x142528480
namespace ns_BSScrapArray_int_ctor_BSPathBuilder {
void BSTArray_int_BSScrapArrayAllocator_ctor(void* apThis);

void* BSScrapArray_int_ctor_BSPathBuilder(void* apThis)
{
	BSTArray_int_BSScrapArrayAllocator_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_int_ctor_BSPathBuilder

// @f4 0x1425284a0
namespace ns_BSScrapArray_BSPathBuilder_ApplyMeanderSettings_5_NodeData_ctor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BSPathBuilder_ApplyMeanderSettings_5_NodeData_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BSPathBuilder_ApplyMeanderSettings_5_NodeData_ctor

// @f4 0x1425284d0
namespace ns_BSScrapArray_BSPathBuilder_ApplyMeanderSettings_41_NodeLocationData_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSScrapArray_BSPathBuilder_ApplyMeanderSettings_41_NodeLocationData_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSScrapArray_BSPathBuilder_ApplyMeanderSettings_41_NodeLocationData_ctor

// @f4 0x142528500
namespace ns_BSScrapArray_BSPathBuilder_VirtualNodeSegment_ctor {
void BSTArray_BSPathBuilder_VirtualNodeSegment_BSScrapArrayAllocator_ctor(void* apThis);

void* BSScrapArray_BSPathBuilder_VirtualNodeSegment_ctor(void* apThis)
{
	BSTArray_BSPathBuilder_VirtualNodeSegment_BSScrapArrayAllocator_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_BSPathBuilder_VirtualNodeSegment_ctor

// @f4 0x142528520
namespace ns_BSScrapArray_BSPathBuilder_ApplyMeanderSettings_5_WaveSettings_ctor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BSPathBuilder_ApplyMeanderSettings_5_WaveSettings_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BSPathBuilder_ApplyMeanderSettings_5_WaveSettings_ctor

// @f4 0x142528550
namespace ns_BSScrapArray_bool_ctor_BSPathBuilder {
void BSTArray_bool_BSScrapArrayAllocator_ctor_BSPathBuilder(void* apThis);

void* BSScrapArray_bool_ctor_BSPathBuilder(void* apThis)
{
	BSTArray_bool_BSScrapArrayAllocator_ctor_BSPathBuilder(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_bool_ctor_BSPathBuilder

// @f4 0x142528570
namespace ns_BSTArray_int_BSScrapArrayAllocator_ctor_BSPathBuilder {
extern "C" {
    extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct Functor {
    void* vtbl;
    void* target;
};

struct Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
Arr* __fastcall Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    Functor fn;
    fn.vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (a > b) ? a : b, 4)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace ns_BSTArray_int_BSScrapArrayAllocator_ctor_BSPathBuilder

// @f4 0x142528600
namespace ns_BSTArray_ctor_NodeData {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_ctor_NodeData(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_ctor_NodeData

// @f4 0x142528630
namespace ns_BSTArray_ctor_NodeLocationData {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_ctor_NodeLocationData(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_ctor_NodeLocationData

// @f4 0x142528660
namespace ns_BSTArray_BSPathBuilder_VirtualNodeSegment_BSScrapArrayAllocator_ctor {
extern "C" {
    extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct Functor {
    void* vtbl;
    void* target;
};

struct Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
Arr* __fastcall Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    Functor fn;
    fn.vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (a > b) ? a : b, 12)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace ns_BSTArray_BSPathBuilder_VirtualNodeSegment_BSScrapArrayAllocator_ctor

// @f4 0x1425286f0
namespace ns_BSTArray_ctor_WaveSettings {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSTArray_ctor_WaveSettings(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSTArray_ctor_WaveSettings

// @f4 0x142528720
namespace ns_BSTArray_bool_BSScrapArrayAllocator_ctor_BSPathBuilder {
extern "C" {
    extern void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
    void __fastcall BSTArrayBase_ctor(void* scrap);
    bool __fastcall BSTArrayBase_InitialReserve(void* scrap, void* functor, uint32_t count, uint32_t elemSz);
}

struct Functor {
    void* vtbl;
    void* target;
};

struct Arr {
    void* data;
    uint64_t f08;
    uint32_t f10;
    uint8_t pad14[4];
    uint32_t size;

    // src: reasoned name
    Arr* __fastcall InitCap(uint32_t a, uint32_t b);
};

// Initializes scrap array fields and reserves capacity up to max(a, b).
Arr* __fastcall Arr::InitCap(uint32_t a, uint32_t b) {
    data = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&size);
    Functor fn;
    fn.vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    size = 0;
    fn.target = this;
    if (BSTArrayBase_InitialReserve(&size, &fn, (a > b) ? a : b, 1)) {
        if (b != 0) {
            size = b;
        }
    }
    return this;
}
}   // namespace ns_BSTArray_bool_BSScrapArrayAllocator_ctor_BSPathBuilder

// @f4 0x1425287b0
namespace ns_BSTDefaultScrapScatterTable_ctor_BSNavmesh {
void BSTScatterTableBase_ctor_BSNavmesh(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BSNavmesh(void* apThis)
{
	BSTScatterTableBase_ctor_BSNavmesh(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSNavmesh

// @f4 0x1425287d0
namespace ns_BSTHashMapBase_ctor_BSNavmesh {
struct WrappedMemberOwner;
void BSTScatterTableBase_ctor_BSNavmesh(void* member);

struct WrappedMemberOwner
{
    void* unk00;
    void* member;

    WrappedMemberOwner* BSTHashMapBase_ctor_BSNavmesh();
};

// Initializes the member at +8 and returns the object; real name unknown.
WrappedMemberOwner* WrappedMemberOwner::BSTHashMapBase_ctor_BSNavmesh()
{
    BSTScatterTableBase_ctor_BSNavmesh(&member);
    return this;
}
}   // namespace ns_BSTHashMapBase_ctor_BSNavmesh

// @f4 0x1425287f0
namespace ns_BSTScatterTableBase_ctor_BSNavmesh {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_BSNavmesh;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_BSNavmesh),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSNavmesh

// @f4 0x142528930
namespace ns_BSTScatterTableScrapAllocator_ctor_BSNavmesh {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSNavmesh(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSNavmesh

// @f4 0x142528970
namespace ns_BSTScrapHashMap_ctor_BSNavmesh {
void BSTScatterTableBase_ctor_BSNavmesh(void*);

void* BSTScrapHashMap_ctor_BSNavmesh(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSNavmesh(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_ctor_BSNavmesh

// @f4 0x1425289f0
namespace ns_BSPathBuilder_ApplyMeanderSettings_NodeLocationData_ctor {
void BSPathingLocation_ctor(void* apThis);

void* BSPathBuilder_ApplyMeanderSettings_NodeLocationData_ctor(void* apThis)
{
	BSPathingLocation_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSPathBuilder_ApplyMeanderSettings_NodeLocationData_ctor

// @f4 0x142528a20
namespace ns_BSScrapArray_BSPathBuilder_ApplyMeanderSettings_5_NodeData_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSPathBuilder_ApplyMeanderSettings_5_NodeData_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSPathBuilder_ApplyMeanderSettings_5_NodeData_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSPathBuilder_ApplyMeanderSettings_5_NodeData_dtor

// @f4 0x142528a50
namespace ns_BSScrapArray_BSPathBuilder_ApplyMeanderSettings_41_NodeLocationData_dtor {
extern void BSPathingLocation_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSScrapArray_BSPathBuilder_ApplyMeanderSettings_41_NodeLocationData_dtor(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingLocation_dtor(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace ns_BSScrapArray_BSPathBuilder_ApplyMeanderSettings_41_NodeLocationData_dtor

// @f4 0x142528ab0
namespace ns_BSScrapArray_BSPathBuilder_VirtualNodeSegment_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSPathBuilder_VirtualNodeSegment_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSPathBuilder_VirtualNodeSegment_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSPathBuilder_VirtualNodeSegment_dtor

// @f4 0x142528ae0
namespace ns_BSScrapArray_BSPathBuilder_ApplyMeanderSettings_5_WaveSettings_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSPathBuilder_ApplyMeanderSettings_5_WaveSettings_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSPathBuilder_ApplyMeanderSettings_5_WaveSettings_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSPathBuilder_ApplyMeanderSettings_5_WaveSettings_dtor

// @f4 0x142528b10
namespace ns_BSTArray_dtor_NodeData {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_NodeData();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_NodeData()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_NodeData

// @f4 0x142528b40
namespace ns_BSTArray_dtor_NodeLocationData {
extern void BSPathingLocation_dtor(void* elem);
extern void BSScrapArrayAllocator_Deallocate(void* self);
extern void BSTArrayBase_dtor(void* base);

void BSTArray_dtor_NodeLocationData(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* data = *reinterpret_cast<uint8_t**>(base + 0x8);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(base + 0x18);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSPathingLocation_dtor(data);
                data += 0x40;
                --n;
            } while (n != 0);
        }
        BSScrapArrayAllocator_Deallocate(self);
        *reinterpret_cast<uint32_t*>(base + 0x18) = 0;
    }
    BSTArrayBase_dtor(base + 0x18);
}
}   // namespace ns_BSTArray_dtor_NodeLocationData

// @f4 0x142528ba0
namespace ns_BSTArray_BSPathBuilder_VirtualNodeSegment_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_BSPathBuilder_VirtualNodeSegment_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_BSPathBuilder_VirtualNodeSegment_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_BSPathBuilder_VirtualNodeSegment_BSScrapArrayAllocator_dtor

// @f4 0x142528bd0
namespace ns_BSTArray_dtor_WaveSettings {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_WaveSettings();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_WaveSettings()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_WaveSettings

// @f4 0x142528c20
namespace ns_BSTScatterTableBase_dtor_BSNavmesh {
// A shared object released by reference count.  src: reasoned name
struct SharedObject
{
    virtual ~SharedObject();
    volatile long refCount;   // 0x08
};

// One chained hash-table slot.  src: reasoned name
struct MapEntry
{
    uint64_t unk00;                  // 0x00
    SharedObject* value;   // 0x08
    MapEntry* next;        // 0x10
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                  // 0x00
    uint32_t count;                  // 0x04
    uint32_t unk08;                  // 0x08
    uint32_t unk0c;                  // 0x0c
    uint32_t unk10;                  // 0x10
    uint32_t unk14;                  // 0x14
    void* allocator;                 // 0x18
    MapEntry* buckets;     // 0x20
};

void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSTScatterTableKernel_NoOpFunctor_BSNavmesh(MapEntry* entry, SharedObject** value);

void BSTScatterTableBase_dtor_BSNavmesh(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BSNavmesh(entry, &entry->value);
                    SharedObject* object = entry->value;
                    entry->next = 0;
                    if (object && _InterlockedDecrement(&object->refCount) == 0)
                        delete object;
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSNavmesh

// @f4 0x142528e00
namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_BSPathingRequest {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IPathBuilderFactoryBase, vtable slot 0 is its scalar deleting destructor)
class IPathBuilderFactoryBase
{
public:
	virtual ~IPathBuilderFactoryBase() {}

	void* AutoRegisterPathBuilderFactory_scalar_deleting_dtor_BSPathingRequest(unsigned int flags);
};

void* IPathBuilderFactoryBase::AutoRegisterPathBuilderFactory_scalar_deleting_dtor_BSPathingRequest(unsigned int flags)
{
	this->IPathBuilderFactoryBase::~IPathBuilderFactoryBase();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_scalar_deleting_dtor_BSPathingRequest

// @f4 0x142528e50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSNavmesh {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" int32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

typedef void (*FUN_VTABLE_DTOR)(void*, int);

struct RefCounted {
    void** vtable;
    volatile long refCount;
};

struct BSTScatterTableEntry_scalar_deleting_dtor_PathingCellInfo_Struct {
    uint64_t unk00;
    RefCounted* ptr08;
    uint64_t unk10;
};

extern "C" BSTScatterTableEntry_scalar_deleting_dtor_PathingCellInfo_Struct* BSTScatterTableEntry_scalar_deleting_dtor_BSNavmesh(BSTScatterTableEntry_scalar_deleting_dtor_PathingCellInfo_Struct* self, int32_t flags)
{
    self->unk10 = 0;
    RefCounted* obj = self->ptr08;
    if (obj != nullptr) {
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR dtor = reinterpret_cast<FUN_VTABLE_DTOR>(obj->vtable[0]);
            dtor(obj, 1);
        }
    }
    if ((flags & 1) != 0) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSNavmesh

// @f4 0x142528ed0
namespace ns_BSPathBuilder_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathBuilder_dtor(void*, int);

void* BSPathBuilder_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPathBuilder_dtor(apArg1, apArg2);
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
}   // namespace ns_BSPathBuilder_scalar_deleting_dtor

// @f4 0x142528f30
namespace ns_CheckLineOfSightTriangleFlagFiltersAdapter_scalar_deleting_dtor {
// The event sink's virtual table.
extern const void* const BSPathing_CheckLineOfSightFilter_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct TriggerEnterEventSink
{
    const void* const* vtable; // 0x00
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, TriggerEnterEventSink* object, int mode);

void* CheckLineOfSightTriangleFlagFiltersAdapter_scalar_deleting_dtor(TriggerEnterEventSink* sink, uint32_t flags)
{
    sink->vtable = BSPathing_CheckLineOfSightFilter_vftable;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, 0);
    }
    return sink;
}
}   // namespace ns_CheckLineOfSightTriangleFlagFiltersAdapter_scalar_deleting_dtor

// @f4 0x142528f80
namespace ns_BSPathBuilder_ApplyMeanderSettings_NodeLocationData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPathingLocation_dtor(void*, int);

void* BSPathBuilder_ApplyMeanderSettings_NodeLocationData_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSPathingLocation_dtor(apArg1, apArg2);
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
}   // namespace ns_BSPathBuilder_ApplyMeanderSettings_NodeLocationData_scalar_deleting_dtor

// @f4 0x142528fe0
namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Add_BSPathBuilder {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Add_BSPathBuilder();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Add_BSPathBuilder()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 32);
}
}   // namespace ns_BSTArray_BSFastNavmeshTriLocation_BSScrapArrayAllocator_Add_BSPathBuilder

// @f4 0x142529020
namespace ns_BSTArray_Add_NodeData {
// `BSPathBuilder::ApplyMeanderSettings(void)'::`5'::NodeData
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
};
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::NodeData, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeDataArrayScrap::Add(const BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData*>(data)[index]) BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_NodeData

// @f4 0x1425290a0
namespace ns_BSTArray_BSPathBuilder_VirtualNodeSegment_BSScrapArrayAllocator_Add {
// BSPathBuilder::VirtualNodeSegment
struct BSPathBuilder_VirtualNodeSegment {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};
class ScrapHeap;

// BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>
struct BSPathBuilder_VirtualNodeSegmentArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPathBuilder_VirtualNodeSegment& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPathBuilder_VirtualNodeSegmentArrayScrap::Add(const BSPathBuilder_VirtualNodeSegment& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathBuilder_VirtualNodeSegment));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPathBuilder_VirtualNodeSegment*>(data)[index]) BSPathBuilder_VirtualNodeSegment(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSPathBuilder_VirtualNodeSegment_BSScrapArrayAllocator_Add

// @f4 0x142529120
namespace ns_BSTArray_Add_WaveSettings {
// `BSPathBuilder::ApplyMeanderSettings(void)'::`5'::WaveSettings
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings {
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
};
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::WaveSettings, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettingsArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettingsArrayScrap::Add(const BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings*>(data)[index]) BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings(item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_WaveSettings

// @f4 0x1425291a0
namespace ns_BSTArray_bool_BSScrapArrayAllocator_Add_BSPathBuilder {
class ScrapHeap;

// BSTArray<bool, BSScrapArrayAllocator>
struct BoolArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(bool&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t BoolArrayScrap::Add(bool&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(bool));
    new (&static_cast<bool*>(data)[index]) bool(static_cast<bool&&>(item));
    return index;
}
}   // namespace ns_BSTArray_bool_BSScrapArrayAllocator_Add_BSPathBuilder

// @f4 0x142529200
namespace ns_BSTArray_AddUninitialized_NodeData {
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeData;  // `BSPathBuilder::ApplyMeanderSettings(void)'::`5'::NodeData
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::NodeData, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathBuilder_ApplyMeanderSettingsVoid_5_NodeDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::NodeData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NodeData

// @f4 0x142529240
namespace ns_BSTArray_AddUninitialized_VirtualNodeSegment {
struct BSPathBuilder_VirtualNodeSegment;  // BSPathBuilder::VirtualNodeSegment
class ScrapHeap;

// BSTArray<BSPathBuilder::VirtualNodeSegment, BSScrapArrayAllocator>
struct BSPathBuilder_VirtualNodeSegmentArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathBuilder_VirtualNodeSegmentArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(BSPathBuilder::VirtualNodeSegment) */);
}
}   // namespace ns_BSTArray_AddUninitialized_VirtualNodeSegment

// @f4 0x142529280
namespace ns_BSTArray_AddUninitialized_WaveSettings {
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettings;  // `BSPathBuilder::ApplyMeanderSettings(void)'::`5'::WaveSettings
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::WaveSettings, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettingsArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSPathBuilder_ApplyMeanderSettingsVoid_5_WaveSettingsArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 12  /* sizeof(`BSPathBuilder::ApplyMeanderSettings(void)'::`5'::WaveSettings) */);
}
}   // namespace ns_BSTArray_AddUninitialized_WaveSettings

// @f4 0x142529340
namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderBSPathingRequest {
class Request
{
public:
    virtual ~Request();
    virtual uint32_t GetType();
    volatile long references;       // 0x08
};

struct HeapPath
{
    volatile long references;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*) throw();
void BSPathingSolution_dtor(HeapPath*) throw();
uint32_t BSPathingRequest_GetClassType() throw();

struct Inner
{
    char pad00[8];
};

bool PathBuilderBSPathingRequest_BuildPath(Inner* inner, Request** request, HeapPath** path);

struct Factory
{
    char pad00[8];
    Inner inner;       // 0x08

    bool AutoRegisterPathBuilderFactory_BuildPath_PathBuilderBSPathingRequest(Request** request, HeapPath** path);
};

bool Factory::AutoRegisterPathBuilderFactory_BuildPath_PathBuilderBSPathingRequest(Request** request, HeapPath** path)
{
    bool result;
    if (*request && (*request)->GetType() == BSPathingRequest_GetClassType())
    {
        Request* object = *request;
        Request* temp = object;
        if (object)
            _InterlockedIncrement(&object->references);
        result = PathBuilderBSPathingRequest_BuildPath(&inner, &temp, path);
        if (object && _InterlockedDecrement(&object->references) == 0)
            delete object;
    }
    else
        result = false;
    HeapPath* heap = *path;
    if (heap && _InterlockedDecrement(&heap->references) == 0)
    {
        BSPathingSolution_dtor(heap);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(heap, false);
    }
    return result;
}
}   // namespace ns_AutoRegisterPathBuilderFactory_BuildPath_PathBuilderBSPathingRequest

// @f4 0x142529420
namespace ns_PathBuilderBSPathingRequest_BuildPath {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, unsigned*) throw();

struct HeapPath
{
    volatile long references;
};
void BSPathingSolution_dtor(HeapPath*) throw();

class Request
{
public:
    virtual void* Delete(uint32_t flags) throw();
    volatile long references;       // 0x08
};

struct Location
{
    char pad[0x30];
};
void BSPathingLocation_dtor(Location*) throw();

class BSPathBuilder
{
public:
    virtual ~BSPathBuilder() throw();
    Location location;    // 0x08
    Request* request;     // 0x38
    HeapPath* solution;   // 0x40
};

BSPathBuilder::~BSPathBuilder() throw()
{
    HeapPath* heap = solution;
    if (heap && _InterlockedDecrement(&heap->references) == 0)
    {
        BSPathingSolution_dtor(heap);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Instance_cbuffer.Deallocate(heap, false);
    }
    Request* r = request;
    if (r && _InterlockedDecrement(&r->references) == 0)
        r->Delete(1);
    BSPathingLocation_dtor(&location);
}

void BSPathBuilder_ctor(void* self) throw();
bool BSPathBuilder_BuildPath(void* self) throw();

bool PathBuilderBSPathingRequest_BuildPath()
{
    uint64_t storage[0x60 / 8];
    BSPathBuilder_ctor(storage);
    bool result = BSPathBuilder_BuildPath(storage);
    ((BSPathBuilder*)storage)->BSPathBuilder::~BSPathBuilder();
    return result;
}
}   // namespace ns_PathBuilderBSPathingRequest_BuildPath

// @f4 0x1425294e0
namespace ns_CheckLineOfSightTriangleFlagFiltersAdapter_CanCrossEdge {
struct Element
{
    uint8_t unknown000[0x14];
    uint8_t flags;
    uint8_t unknown015[3];
};

struct Container
{
    uint8_t unknown000[0x28];
    Element* elements;
};

struct Reference
{
    Container* container;
    uint16_t index;
};

struct Filter
{
    uint8_t unknown000[0x50];
    uint32_t required;
    uint32_t forbidden;
};

struct Object
{
    uint8_t unknown000[8];
    Filter* filter;
};

bool CheckLineOfSightTriangleFlagFiltersAdapter_CanCrossEdge(Object* object, Reference* source, Reference* target)
{
    Element* targetElement = &target->container->elements[target->index];
    Element* sourceElement = &source->container->elements[source->index];
    if (sourceElement != NULL && targetElement != NULL)
    {
        Filter* filter = object->filter;
        uint8_t flags = targetElement->flags;
        if ((filter->forbidden & flags) == 0)
        {
            if ((filter->required & flags) == filter->required)
                return true;
        }
    }
    return false;
}
}   // namespace ns_CheckLineOfSightTriangleFlagFiltersAdapter_CanCrossEdge

// @f4 0x142529530
namespace ns_BSTArray_Clear_NodeData {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_NodeData(bool enable);
};

void NiCamera::BSTArray_Clear_NodeData(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_NodeData

// @f4 0x142529560
namespace ns_BSTArray_Clear_NodeLocationData {
extern "C" void BSPathingLocation_dtor(void*);
extern "C" void BSScrapArrayAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_NodeLocationData(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSPathingLocation_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSScrapArrayAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_NodeLocationData

// @f4 0x1425295d0
namespace ns_BSTArray_BSPathBuilder_VirtualNodeSegment_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_BSPathBuilder_VirtualNodeSegment_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_BSPathBuilder_VirtualNodeSegment_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_BSPathBuilder_VirtualNodeSegment_BSScrapArrayAllocator_Clear

// @f4 0x142529600
namespace ns_BSTArray_Clear_WaveSettings {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_WaveSettings(bool enable);
};

void NiCamera::BSTArray_Clear_WaveSettings(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_WaveSettings

// @f4 0x142529630
namespace ns_BSTArray_ConstructDefaultItems_BSPathBuilder {
// `BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData (64 bytes)
struct BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData {
    // `BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData::NodeLocationData  // src: modding community (Buffout 4 PDB)
    void BSPathingLocation_ctor();

    uint8_t bytes[64];
};
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void ConstructDefaultItems(uint32_t start, uint32_t count);  // BSTArray::ConstructDefaultItems  // src: modding community (Buffout 4 PDB)
};

// Default-constructs count items from start, in place (placement new: the address is tested for null first).
void BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationDataArrayScrap::ConstructDefaultItems(uint32_t start, uint32_t count)
{
    BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData* item = &static_cast<BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        if (item) {
            item->BSPathingLocation_ctor();
        }
        ++item;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_BSPathBuilder

// @f4 0x142529690
namespace ns_BSNavmeshInfo_ContainsAdjacentMesh {
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
};

class BSNavmeshInfo {
public:
    bool ContainsAdjacentMesh(uint32_t meshID) const;

private:
    uint32_t GetAdjacentMesh(uint16_t index) const
    {
        uint32_t adjacentMesh = 0;
        if (index < staticAdjacentCount) {
            if (staticAdjacentMeshes)
                adjacentMesh = staticAdjacentMeshes[index];
        } else {
            const uint16_t dynamicIndex = static_cast<uint16_t>(index - staticAdjacentCount);
            if (dynamicIndex < dynamicAdjacentMeshes.size)
                adjacentMesh = dynamicAdjacentMeshes[dynamicIndex];
        }
        return adjacentMesh;
    }

    char beforeAdjacentMeshes[0x18];
    uint32_t* staticAdjacentMeshes;
    BSTArray<uint32_t> dynamicAdjacentMeshes;
    char beforeStaticAdjacentCount[0x3a - 0x38];
    uint16_t staticAdjacentCount;
};

// src: PC_PDB_2019 0x142529690
bool BSNavmeshInfo::ContainsAdjacentMesh(uint32_t meshID) const
{
    const uint16_t count = static_cast<uint16_t>(staticAdjacentCount + dynamicAdjacentMeshes.size);
    bool adjacent = false;
    for (uint16_t index = 0; !adjacent && index < count; ++index)
        adjacent = GetAdjacentMesh(index) == meshID;
    return adjacent;
}
}   // namespace ns_BSNavmeshInfo_ContainsAdjacentMesh

// @f4 0x142529720
namespace ns_CreateFilters {
template<unsigned int Bytes> class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndLocal;
    union { void* heap; uint64_t local[Bytes / 8]; };
    void* data() { return capacityAndLocal & 0x80000000u ? local : heap; }
};
struct FlagCost { unsigned int flag; float distance, time, cost; };
struct CostArray : BSTSmallArrayHeapAllocator<64>, BSTArrayBase {

};
struct Filters { CostArray costs; uint32_t required, excluded; };
struct Request {
    char requestData[0xdc];
    unsigned char movementFlags;
    bool BSPathingRequest_GetLargeCreature() const;
};
void CreateFilters(Request* const& request, Filters& filters) {
    const unsigned char flags = request->movementFlags;
    bool noWater = !(flags & 2) && !(flags & 4) && !(flags & 8);
    bool noLand = !(flags & 1);
    if (noLand)
        filters.required |= 4;
    if (noWater)
        filters.excluded |= 4;
    if (!noLand && !noWater)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<64> > allocator(&filters.costs);
        uint32_t index = filters.costs.AddUninitialized(allocator, filters.costs.capacityAndLocal & 0x7fffffff, sizeof(FlagCost));
        FlagCost& entry = static_cast<FlagCost*>(filters.costs.data())[index];
        entry.flag = 4;
        entry.distance = 1.0f;
        entry.time = 1.0f;
        entry.cost = 1.0f;
    }
    if (request->BSPathingRequest_GetLargeCreature())
        filters.excluded |= 1;
    if (!(request->movementFlags & 8))
        filters.excluded |= 0x10;
}
}   // namespace ns_CreateFilters

// @f4 0x142529840
namespace ns_BSTArray_DestructItems_BSPathBuilder {
// `BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData (64 bytes)
struct BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData {
    // `BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData::~NodeLocationData  // src: modding community (Buffout 4 PDB)
    void BSPathingLocation_dtor();

    uint8_t bytes[64];
};
class ScrapHeap;

// BSTArray<`BSPathBuilder::ApplyMeanderSettings(void)'::`41'::NodeLocationData, BSScrapArrayAllocator>
struct BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationDataArrayScrap::DestructItems(uint32_t start, uint32_t count)
{
    BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData* item = &static_cast<BSPathBuilder_ApplyMeanderSettingsVoid_41_NodeLocationData*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->BSPathingLocation_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_BSPathBuilder

// @f4 0x142529900
namespace ns_BSTScatterTableKernel_GetAt_BSNavmesh_BSTScatterTableScrapAllocator {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSNavmesh_BSTScatterTableScrapAllocator(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSNavmesh_BSTScatterTableScrapAllocator(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSNavmesh_BSTScatterTableScrapAllocator

// @f4 0x142529a60
namespace ns_BSPathingSolution_GetVirtualPathingNodeIndex {
struct CollectionEntry
{
    uint64_t descriptorData[7];
};

struct EntryCollection
{
    const void* dispatch;
    uint32_t capacity : 31;
    uint32_t usesInlineStorage : 1;
    union
    {
        CollectionEntry* allocated;
        CollectionEntry inlineEntries[2];
    } storage;
    uint32_t count;

    uint32_t BSPathingSolution_GetVirtualPathingNodeIndex(const CollectionEntry* entry) const;
};

uint32_t EntryCollection::BSPathingSolution_GetVirtualPathingNodeIndex(const CollectionEntry* entry) const
{
    for (uint32_t index = 0; index < count; ++index)
    {
        const CollectionEntry* entries = usesInlineStorage ? storage.inlineEntries : storage.allocated;
        if (&entries[index] == entry)
            return index;
    }
    return uint32_t(-1);
}
}   // namespace ns_BSPathingSolution_GetVirtualPathingNodeIndex

// @f4 0x142529ab0
namespace ns_BSVirtualPathingNode_HasActualLocation {
struct Object
{
    uint32_t BSVirtualPathingNode_HasActualLocation() const;

    uint8_t unk00[0x2B];
    uint8_t unkBits : 1; // 0x2B
    uint8_t flag : 1;    // bit 1
};

// Returns flag bit 1.
uint32_t Object::BSVirtualPathingNode_HasActualLocation() const
{
    return flag;
}
}   // namespace ns_BSVirtualPathingNode_HasActualLocation

// @f4 0x142529ac0
namespace ns_BSVirtualPathingNode_HasNavMesh {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAt2BBy1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[43]) & 0x1;
}
}   // namespace ns_BSVirtualPathingNode_HasNavMesh

// @f4 0x142529ad0
namespace ns_BSNavmeshInfo_HasPrefferedConnections {
// Answers whether the 16-bit count at offset 0x58 is below the 16-bit limit at offset 0x3A.
bool BSNavmeshInfo_HasPrefferedConnections(const void* object)
{
    const char* bytes = static_cast<const char*>(object);
    return *reinterpret_cast<const unsigned short*>(bytes + 0x58) < *reinterpret_cast<const unsigned short*>(bytes + 0x3A);
}
}   // namespace ns_BSNavmeshInfo_HasPrefferedConnections

// @f4 0x142529ae0
namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSNavmesh(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSNavmesh

// @f4 0x142529b00
namespace ns_BSTArray_InitialReserve_BSPathBuilder {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_BSPathBuilder(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_BSPathBuilder(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 12);
}
}   // namespace ns_BSTArray_InitialReserve_BSPathBuilder

// @f4 0x142529b40
namespace ns_BSTArray_int_BSScrapArrayAllocator_InitialSetup {
class BSScrapArrayAllocator
{
public:
    void *data;
    uint64_t capacity;
    void *heap;
};

struct ScrapArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

bool BSTArrayBase_InitialReserve(BSTArrayBase *base, BSTArrayBase::IAllocatorFunctor *allocator, uint32_t capacity, uint32_t itemSize);

void BSTArray_int_BSScrapArrayAllocator_InitialSetup(ScrapArray *array, uint32_t capacity, uint32_t size)
{
    array->base.size = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    if (BSTArrayBase_InitialReserve(&array->base, &allocator, capacity > size ? capacity : size, 4) && size)
        array->base.size = size;
}
}   // namespace ns_BSTArray_int_BSScrapArrayAllocator_InitialSetup

// @f4 0x142529ba0
namespace ns_BSTArray_InitialSetup_BSPathBuilder {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayForCByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0xc) && count) {
        entries->size = count;
    }
}
}   // namespace ns_BSTArray_InitialSetup_BSPathBuilder

// @f4 0x142529c00
namespace ns_BSTArray_bool_BSScrapArrayAllocator_InitialSetup {
extern const void* const BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, void*, uint32_t, uint32_t);

// src: REASONED resets the count and reserves at least the new count before restoring it on success.
void ResetAndReserveScrapArrayFor1ByteEntries(uint8_t* fields, uint32_t minimum, uint32_t count) {
    uint32_t capacity = minimum > count ? minimum : count;
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x18);
    entries->size = 0;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable, fields};
    if (BSTArrayBase_InitialReserve(entries, callback, capacity, 0x1) && count) {
        entries->size = count;
    }
}
}   // namespace ns_BSTArray_bool_BSScrapArrayAllocator_InitialSetup

// @f4 0x142529c60
namespace ns_BSTArray_Insert_BSPathBuilder {
struct Elem
{
    uint32_t a, b, c, d;
};

class BSScrapArrayAllocator
{
public:
    void* heap;                 // 0x00
    Elem* data;       // 0x08
    uint32_t capacity;          // 0x10
};

class ScrapArray : public BSScrapArrayAllocator
{
public:
    BSTArrayBase base;          // 0x18
};

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_Insert_BSPathBuilder(ScrapArray* array, uint32_t index, const Elem* item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    void* data = array->data;
    uint32_t cap = array->capacity;
    bool ok = BSTArrayBase_InsertUninitialized(&array->base, &functor, data, cap, index, sizeof(Elem));
    if (ok) {
        new (array->data + index) Elem(*item);
    }
    return ok;
}
}   // namespace ns_BSTArray_Insert_BSPathBuilder

// @f4 0x142529cf0
namespace ns_BSTArray_InsertUninitialized_BSPathBuilder {
uint32_t BSTArrayBase_InsertUninitialized(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTArray_InsertUninitialized_BSPathBuilder(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    uint32_t result3 = BSTArrayBase_InsertUninitialized((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace ns_BSTArray_InsertUninitialized_BSPathBuilder

// @f4 0x142529d30
namespace ns_BSTArray_MoveItems_BSPathBuilder {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_MoveItems_BSPathBuilder(char* apThis, uint32_t auiDest, uint32_t auiSource, uint32_t auiCount)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	pArray->kBase.MoveItems(pArray->kAlloc.data, auiDest, auiSource, auiCount, 0x10);
}
}   // namespace ns_BSTArray_MoveItems_BSPathBuilder

// @f4 0x142529d60
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSNavmesh {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSNavmesh()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSNavmesh

// @f4 0x142529d70
namespace ns_BSPathingRequest_QActorAttributes {
struct Obj { char m_pad[1]; };
Obj* BSPathingRequest_QActorAttributes(Obj* self) { return (Obj*)((char*)self + 0xc0); }
}   // namespace ns_BSPathingRequest_QActorAttributes

// @f4 0x142529d80
namespace ns_BSPathingRequest_QAllowUnattachedCell {
// An object with packed flags at +0xba.  src: reasoned name
struct Flags {
    char unknown000[0xba];
    uint16_t bits;

    uint32_t BSPathingRequest_QAllowUnattachedCell() const;
};

// The 1-bit field at bit 8.
uint32_t Flags::BSPathingRequest_QAllowUnattachedCell() const
{
    return (bits >> 8) & 1;
}
}   // namespace ns_BSPathingRequest_QAllowUnattachedCell

// @f4 0x142529d90
namespace ns_BSTHashMapBase_QContainsKey_BSNavmesh {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BSNavmesh(void*);

void BSTHashMapBase_QContainsKey_BSNavmesh(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BSNavmesh(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSNavmesh

// @f4 0x142529da0
namespace ns_BSTScatterTableKernel_QContainsKey_BSNavmesh {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_QContainsKey_BSNavmesh(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BSNavmesh

// @f4 0x142529e00
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSNavmesh {
struct HashEntry
{
    uint32_t key;                     // 0x00
    char pad04[0xc];
    HashEntry* next;        // 0x10: null when the slot is empty
};

struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry* sentinel;    // 0x10: end of a chain
    char pad18[0x8];
    HashEntry* entries;     // 0x20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint32_t key, uint32_t seed);

static inline HashEntry* Find(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key)
{
    HashEntry* result = 0;
    if (entries)
    {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

// True when the table holds an entry for the key.
bool BSTScatterTableBase_QContainsKeyImpl_BSNavmesh(HashTable* table, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry* entry = Find(table, table->entries, hash, key);
    return entry ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSNavmesh

// @f4 0x142529ed0
namespace ns_BSTArray_Remove_BSPathBuilder {
void BSTArray_Remove_BSPathBuilder(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x18);
    if (count == base->size) {
        if (*reinterpret_cast<void**>(raw + 0x8) != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(*reinterpret_cast<void**>(raw + 0x8), index, index + count, base->size - index - count, 0x10);
        base->size -= count;
    }
}
}   // namespace ns_BSTArray_Remove_BSPathBuilder

// @f4 0x142529f40
namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_RemoveLast {
void BSPathingLocation_dtor(void* item);  // destroys one 0x38-byte item

struct Item {
    char bytes[0x38];
};

struct Array {
    Item* data;
    void* unused8;
    uint32_t count;
};

// Removes the last 0x38-byte item of the array: destroys it with BSPathingLocation_dtor, then lowers the count.
void BSTArray_BSPathingStart_BSTArrayHeapAllocator_RemoveLast(Array* array)
{
    BSPathingLocation_dtor(&array->data[array->count - 1]);
    --array->count;
}
}   // namespace ns_BSTArray_BSPathingStart_BSTArrayHeapAllocator_RemoveLast

// @f4 0x142529fe0
namespace ns_BSTArray_SetSize_BSPathBuilder {
extern "C" {
bool __fastcall BSScrapArrayAllocator_Allocate(void*, uint32_t, uint32_t);
bool __fastcall BSScrapArrayAllocator_Reallocate(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);
void __fastcall BSTArray_ConstructDefaultItems_BSPathBuilder(void*, uint32_t, uint32_t);
void __fastcall BSTArray_DestructItems_BSPathBuilder(void*, uint32_t, uint32_t);
void __fastcall BSPathingLocation_dtor(void*);
}

struct ArrElem {
    uint8_t data[0x40];
    __forceinline ~ArrElem() {
        BSPathingLocation_dtor(this);
    }
};

struct ArrAlloc {
    void* scrapHeap;
    ArrElem* data;
    uint32_t capacity;
    uint32_t pad;
};

struct DynArray : public ArrAlloc {
    uint32_t size;

    __forceinline void Clear() {
        if (data) {
            ArrElem* p = data;
            uint32_t count = size;
            if (count != 0) {
                size_t i = count;
                do {
                    p->~ArrElem();
                    ++p;
                } while (--i);
            }
            size = 0;
        }
    }

    // Resizes the array, allocating/reallocating and constructing or destructing elements.
    // src: PC_PDB_2019 0x142529fe0
    bool BSTArray_SetSize_BSPathBuilder(uint32_t newSize);
};

bool DynArray::BSTArray_SetSize_BSPathBuilder(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        Clear();
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            ok = BSScrapArrayAllocator_Allocate(this, newSize, sizeof(ArrElem));
        } else {
            ok = BSScrapArrayAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(ArrElem));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems_BSPathBuilder(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems_BSPathBuilder(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems_BSPathBuilder(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_BSPathBuilder

// @f4 0x142b3b8e0
namespace ns_init_DEG_15_BSPathBuilder {
extern float DEG_1_BSPathBuilder;
extern float real_41700000;
extern float DEG_15_BSPathBuilder;

void init_DEG_15_BSPathBuilder()
{
	DEG_15_BSPathBuilder = real_41700000 * DEG_1_BSPathBuilder;
}
}   // namespace ns_init_DEG_15_BSPathBuilder

// @f4 0x142b3b900
namespace ns_init_DEG_1_BSPathBuilder {
extern float DEG_TO_RAD_BSPathBuilder;
extern float DEG_1_BSPathBuilder;

void init_DEG_1_BSPathBuilder()
{
    DEG_1_BSPathBuilder = DEG_TO_RAD_BSPathBuilder;
}
}   // namespace ns_init_DEG_1_BSPathBuilder

// @f4 0x142b3b920
namespace ns_init_autoRegisterPathBuilderBSPathingRequest {
extern char autoRegisterPathBuilderBSPathingRequest;
int BSPathingRequest_GetClassType();
void AutoRegisterPathBuilderFactory_ctor_BSPathingRequest(void* apThis, int aiValue);
void atexit_autoRegisterPathBuilderBSPathingRequest();
int atexit_atonexit(void (*apFunc)());

void init_autoRegisterPathBuilderBSPathingRequest()
{
	AutoRegisterPathBuilderFactory_ctor_BSPathingRequest(&autoRegisterPathBuilderBSPathingRequest, BSPathingRequest_GetClassType());
	atexit_atonexit(atexit_autoRegisterPathBuilderBSPathingRequest);
}
}   // namespace ns_init_autoRegisterPathBuilderBSPathingRequest

// @f4 0x142b3b950
namespace ns_init_bCreateDebugInfo {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bCreateDebugInfo;   // INISetting "bCreateDebugInfo:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bCreateDebugInfo();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bCreateDebugInfo:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bCreateDebugInfo:Pathfinding" (the key of the setting at bCreateDebugInfo)
void InitINISetting_bCreateDebugInfo_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bCreateDebugInfo);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bCreateDebugInfo);
}
}   // namespace ns_init_bCreateDebugInfo

// @f4 0x142b3b9b0
namespace ns_init_bUseRayCasts {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseRayCasts;   // INISetting "bUseRayCasts:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseRayCasts();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseRayCasts:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseRayCasts:Pathfinding" (the key of the setting at bUseRayCasts)
void InitINISetting_bUseRayCasts_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseRayCasts);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bUseRayCasts);
}
}   // namespace ns_init_bUseRayCasts

// @f4 0x142b3ba10
namespace ns_init_bUseStraightLineCheckFirst {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseStraightLineCheckFirst;   // INISetting "bUseStraightLineCheckFirst:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseStraightLineCheckFirst();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseStraightLineCheckFirst:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseStraightLineCheckFirst:Pathfinding" (the key of the setting at bUseStraightLineCheckFirst)
void InitINISetting_bUseStraightLineCheckFirst_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseStraightLineCheckFirst);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bUseStraightLineCheckFirst);
}
}   // namespace ns_init_bUseStraightLineCheckFirst

// @f4 0x142b3ba70
namespace ns_init_bUseTangentSmoothingSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bUseTangentSmoothingSC;   // INISetting "bUseTangentSmoothing:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bUseTangentSmoothingSC();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseTangentSmoothing:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bUseTangentSmoothing:Pathfinding" (the key of the setting at bUseTangentSmoothingSC)
void InitINISetting_bUseTangentSmoothing_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bUseTangentSmoothingSC);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bUseTangentSmoothingSC);
}
}   // namespace ns_init_bUseTangentSmoothingSC

// @f4 0x142b3bad0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathBuilder {
extern float DEG_15_BSPathBuilder;
extern float fMaxAngleToConsiderForwardC_BSPathBuilder;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathBuilder()
{
    fMaxAngleToConsiderForwardC_BSPathBuilder = DEG_15_BSPathBuilder;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPathBuilder

// @f4 0x142b3baf0
namespace ns_init_Movement_Constants_fSmallAngleS_BSPathBuilder {
extern float DEG_1_BSPathBuilder;
extern float fSmallAngleS_BSPathBuilder;

void init_Movement_Constants_fSmallAngleS_BSPathBuilder()
{
    fSmallAngleS_BSPathBuilder = DEG_1_BSPathBuilder;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSPathBuilder

// @f4 0x142b3bb10
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPathBuilder {
extern float DEG_1_BSPathBuilder;
extern float fSmallAngleSpeedS_BSPathBuilder;

void init_Movement_Constants_fSmallAngleSpeedS_BSPathBuilder()
{
    fSmallAngleSpeedS_BSPathBuilder = DEG_1_BSPathBuilder;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPathBuilder

// @f4 0x142b3bb30
namespace ns_init_uSmallNavmeshInfoPathSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting uSmallNavmeshInfoPathSC;   // INISetting "uiSmallNavmeshInfoPathSC:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_uSmallNavmeshInfoPathSC();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "uiSmallNavmeshInfoPathSC:Pathfinding": registers it with the INISettingCollection.
// src: STRING "uiSmallNavmeshInfoPathSC:Pathfinding" (the key of the setting at uSmallNavmeshInfoPathSC)
void InitINISetting_uiSmallNavmeshInfoPathSC_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&uSmallNavmeshInfoPathSC);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_uSmallNavmeshInfoPathSC);
}
}   // namespace ns_init_uSmallNavmeshInfoPathSC

// @f4 0x142c02cf0
namespace ns_atexit_autoRegisterPathBuilderBSPathingRequest {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IPathBuilderFactoryBase_vftable;
extern void* autoRegisterPathBuilderBSPathingRequest;

void atexit_autoRegisterPathBuilderBSPathingRequest()
{
    autoRegisterPathBuilderBSPathingRequest = &IPathBuilderFactoryBase_vftable;
}
}   // namespace ns_atexit_autoRegisterPathBuilderBSPathingRequest

// @f4 0x142c02d00
namespace ns_atexit_bCreateDebugInfo {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bCreateDebugInfo;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bCreateDebugInfo:Pathfinding" (the key of the setting at bCreateDebugInfo)
void DestroyINISetting_bCreateDebugInfo_Pathfinding()
{
	bCreateDebugInfo = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bCreateDebugInfo));
	Setting_dtor(&bCreateDebugInfo);
}
}   // namespace ns_atexit_bCreateDebugInfo

// @f4 0x142c02d40
namespace ns_atexit_bUseRayCasts {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bUseRayCasts;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseRayCasts:Pathfinding" (the key of the setting at bUseRayCasts)
void DestroyINISetting_bUseRayCasts_Pathfinding()
{
	bUseRayCasts = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseRayCasts));
	Setting_dtor(&bUseRayCasts);
}
}   // namespace ns_atexit_bUseRayCasts

// @f4 0x142c02d80
namespace ns_atexit_bUseStraightLineCheckFirst {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bUseStraightLineCheckFirst;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseStraightLineCheckFirst:Pathfinding" (the key of the setting at bUseStraightLineCheckFirst)
void DestroyINISetting_bUseStraightLineCheckFirst_Pathfinding()
{
	bUseStraightLineCheckFirst = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseStraightLineCheckFirst));
	Setting_dtor(&bUseStraightLineCheckFirst);
}
}   // namespace ns_atexit_bUseStraightLineCheckFirst

// @f4 0x142c02dc0
namespace ns_atexit_bUseTangentSmoothingSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bUseTangentSmoothingSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseTangentSmoothing:Pathfinding" (the key of the setting at bUseTangentSmoothingSC)
void DestroyINISetting_bUseTangentSmoothing_Pathfinding()
{
	bUseTangentSmoothingSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseTangentSmoothingSC));
	Setting_dtor(&bUseTangentSmoothingSC);
}
}   // namespace ns_atexit_bUseTangentSmoothingSC

// @f4 0x142c02e00
namespace ns_atexit_uSmallNavmeshInfoPathSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* uSmallNavmeshInfoPathSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "uiSmallNavmeshInfoPathSC:Pathfinding" (the key of the setting at uSmallNavmeshInfoPathSC)
void DestroyINISetting_uiSmallNavmeshInfoPathSC_Pathfinding()
{
	uSmallNavmeshInfoPathSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&uSmallNavmeshInfoPathSC));
	Setting_dtor(&uSmallNavmeshInfoPathSC);
}
}   // namespace ns_atexit_uSmallNavmeshInfoPathSC
