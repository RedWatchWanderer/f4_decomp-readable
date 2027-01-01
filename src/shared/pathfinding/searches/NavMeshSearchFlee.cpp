// Functions of shared/pathfinding/searches/NavMeshSearchFlee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <cstdint>
#include "types/PathingRequestFlee.h"

// @f4 0x1407891d0  shared/pathfinding/searches/NavMeshSearchFlee.cpp:42
namespace ns_NavMeshSearchFlee_ctor {
struct NavMeshSearchFlee
{
	void** pVtable;
	char pad08[0x160];
	unsigned __int64 spCurrentRequest;
	char pad170[0x30];
	unsigned char bFavorGoingTowardsGoal;
};
extern void* NavMeshSearchFlee_vftable[];
void AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_ctor(NavMeshSearchFlee* apThis);

NavMeshSearchFlee* NavMeshSearchFlee_ctor(NavMeshSearchFlee* apThis)
{
	AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_ctor(apThis);
	apThis->pVtable = NavMeshSearchFlee_vftable;
	apThis->spCurrentRequest = 0;
	apThis->bFavorGoingTowardsGoal = 0;
	return apThis;
}
}   // namespace ns_NavMeshSearchFlee_ctor

// @f4 0x140789210  shared/pathfinding/searches/NavMeshSearchFlee.cpp:47
namespace ns_NavMeshSearchFlee_dtor {
extern "C" void* NavMeshSearchFlee_vftable;
extern "C" void AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(void* self);

struct PathingRequestFlee {
    void* vtable;
    volatile long uiRefCount;
};

struct NavMeshSearchFlee {
    void* vtable;
    uint8_t unk08[0x160];
    PathingRequestFlee* spCurrentRequest;
};

extern "C" void NavMeshSearchFlee_dtor(NavMeshSearchFlee* self)
{
    self->vtable = &NavMeshSearchFlee_vftable;
    PathingRequestFlee* p = self->spCurrentRequest;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->uiRefCount) == 0) {
            delete reinterpret_cast< ::PathingRequestFlee*>(p);
        }
    }
    AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(self);
}
}   // namespace ns_NavMeshSearchFlee_dtor

// @f4 0x140789260  shared/pathfinding/searches/NavMeshSearchFlee.cpp:62

struct NiBound {
    void SetCenter(const NiPoint3& c)
    {
        center.x = c.x;
        center.y = c.y;
        center.z = c.z;
    }

    NiPoint3 center;
    float radius;
};

struct NiRefObject {
    virtual ~NiRefObject();

    uint32_t refCount;
};

struct TargetObject : NiRefObject {
    bool HasFlag(uint32_t mask) const { return (Goal_Location_uiFlags & mask) > 0; }

    NiPoint3 Start_Location_Location;
    uint8_t field_1c[0x3c];
    NiPoint3 Goal_Location_Location;
    uint8_t field_64[0x1e];
    uint8_t Goal_Location_uiFlags;
    uint8_t field_83[0x15];
    void* Restrictions_spAvoidNodeArray;
    uint8_t field_a0[0x1a];
    uint8_t field_ba;
    uint8_t field_bb[0x85];
    float fMinFleeDistance;
};

struct KeySource {
    virtual void vfunc_00();
    virtual uint32_t QNavmeshID();
};

struct TrackInfo {
    KeySource* pNavMesh;
    uint16_t usTriangle;
    uint16_t field_0a;
    uint32_t field_0c;
    uint32_t Location_x;
    uint32_t Location_y;
    uint32_t Location_z;
};

struct TrackPoint {
    uint8_t field_00[0x10];
    NiPoint3 position;
    uint8_t field_1c[0x4];
};

struct TrackList {
    TrackPoint& operator[](uint32_t index) { return static_cast<TrackPoint*>(allocator.data)[index]; }

    void* pScrapHeap;
    BSTArrayHeapAllocator allocator;
    BSTArrayBase array;
};

struct Tracker {
    float GetLimit() const
    {
        float limit = spCurrentRequest->fMinFleeDistance * 0.5f;
        if (limit >= 256.0f) {
            limit = 256.0f;
        }
        return limit;
    }

    uint8_t field_000[0x120];
    void* pStartAStarNode;
    uint8_t field_128[0x40];
    TargetObject* spCurrentRequest;
    KeySource* StartNode_pNavMesh;
    uint16_t StartNode_usTriangle;
    uint16_t field_17a;
    uint32_t field_17c;
    uint32_t StartNode_Location_x;
    uint32_t StartNode_Location_y;
    uint32_t StartNode_Location_z;
    uint32_t field_18c;
    NiBound bound;
    bool bFavorGoingTowardsGoal;
    NiPoint3 GoalLocation;
};

static inline float DistanceSquared(const NiPoint3& a, const NiPoint3& b)
{
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return dx * dx + dy * dy + dz * dz;
}

extern NiPoint3 NiPoint3_ZERO;

void BSPathingAvoidNodeArray_ComputeCenter(void* node, NiPoint3* point, NiPoint3* center);
void* AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_AddNode(Tracker* tracker, uint32_t key, TrackInfo* info, float delay, float duration);
void NavMeshSearchFlee_SetNodeData(Tracker* tracker, void* entry, KeySource* source, uint16_t id);
bool AStarSearch_Search_BSFastNavmeshTriLocation_BSScrapArrayAllocator(Tracker* tracker, TrackList* list, void* context, bool flag);

bool NavMeshSearchFlee_BuildNodePath(Tracker* tracker, TargetObject** targetRef, TrackInfo* info, TrackList* list, void* context)
{
    TargetObject* newTarget = *targetRef;
    TargetObject* oldTarget = tracker->spCurrentRequest;
    if (newTarget != oldTarget) {
        if (newTarget) {
            _InterlockedIncrement(reinterpret_cast<long*>(&newTarget->refCount));
        }
        tracker->spCurrentRequest = newTarget;
        if (oldTarget && _InterlockedDecrement(reinterpret_cast<long*>(&oldTarget->refCount)) == 0) {
            delete oldTarget;
        }
    }

    tracker->StartNode_pNavMesh = info->pNavMesh;
    tracker->StartNode_usTriangle = info->usTriangle;
    tracker->StartNode_Location_x = info->Location_x;
    tracker->StartNode_Location_y = info->Location_y;
    tracker->StartNode_Location_z = info->Location_z;

    NiPoint3 position = (*targetRef)->Start_Location_Location;
    tracker->bound.SetCenter(NiPoint3_ZERO);
    tracker->bound.radius = (*targetRef)->fMinFleeDistance;
    if (tracker->spCurrentRequest->Restrictions_spAvoidNodeArray) {
        BSPathingAvoidNodeArray_ComputeCenter(tracker->spCurrentRequest->Restrictions_spAvoidNodeArray, &position, &tracker->bound.center);
    }

    uint32_t typeBits = info->pNavMesh->QNavmeshID() << 16;
    uint32_t key = info->usTriangle | typeBits;
    void* entry = AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_AddNode(tracker, key, info, 0.0f, 0.0f);
    if (!tracker->pStartAStarNode) {
        tracker->pStartAStarNode = entry;
    }
    NavMeshSearchFlee_SetNodeData(tracker, entry, info->pNavMesh, info->usTriangle);

    if (!(*targetRef)->HasFlag(2)) {
        tracker->bFavorGoingTowardsGoal = true;
        tracker->GoalLocation = tracker->spCurrentRequest->Goal_Location_Location;
    }

    bool result = AStarSearch_Search_BSFastNavmeshTriLocation_BSScrapArrayAllocator(tracker, list, context, tracker->spCurrentRequest->field_ba & 1);
    if (!result && list->array.size != 0) {
        NiPoint3 last = (*list)[list->array.size - 1].position;
        float limit = tracker->GetLimit();
        if (DistanceSquared(position, last) > limit * limit) {
            result = true;
        }
    }
    return result;
}

// @f4 0x140789ef0  bssystem/BSTSmartPointer.h:194
// A reference-counted object; slot 0 is its deleting destructor.
struct RefCounted {
    virtual ~RefCounted();
    long uiRefCount;  // 08
};

// NiPointer / BSTSmartPointer.
struct SmartPointer {
    RefCounted* pPtr;

    SmartPointer* BSTSmartPointer_operator_assign_NavMeshSearchFlee(const SmartPointer& other);
};

// operator=: take a reference to the other pointer's object and release the old one.
SmartPointer* SmartPointer::BSTSmartPointer_operator_assign_NavMeshSearchFlee(const SmartPointer& other)
{
    RefCounted* newObject = other.pPtr;
    RefCounted* oldObject = pPtr;
    if (newObject != oldObject)
    {
        if (newObject != NULL)
        {
            _InterlockedIncrement(&newObject->uiRefCount);
        }
        pPtr = newObject;
        if (oldObject != NULL && _InterlockedDecrement(&oldObject->uiRefCount) == 0)
        {
            delete oldObject;
        }
    }
    return this;
}

// @f4 0x140789f40
namespace ns_NavMeshSearchFlee_scalar_deleting_dtor {
struct NavMeshSearchFlee;
struct PathingRequestFlee;

struct NavMeshSearchFlee
{
    void* m0; // +0x0
    uint8_t pad8[0x160];
    PathingRequestFlee* spCurrentRequest; // +0x168
};

struct PathingRequestFlee
{
    virtual void* vf0(int);
    int uiRefCount; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char NavMeshSearchFlee_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* NavMeshSearchFlee_scalar_deleting_dtor(NavMeshSearchFlee* apArg1, int apArg2)
{
    apArg1->m0 = NavMeshSearchFlee_vftable;
    if (apArg1->spCurrentRequest != 0)
    {
        PathingRequestFlee* value = apArg1->spCurrentRequest;
        if (_InterlockedDecrement((long*)&apArg1->spCurrentRequest->uiRefCount) == 0)
        {
            value->vf0(1);
        }
    }
    AStarSearch_BSFastNavmeshTriLocation_BSFastNavmeshEdgeHandle_3_dtor(apArg1);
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
}   // namespace ns_NavMeshSearchFlee_scalar_deleting_dtor

// @f4 0x142a65c70  bscore/bscoremath.h:47
extern float DEG_1_NavMeshSearchFlee;
extern float DEG_15_NavMeshSearchFlee;

// Derives one global setting from another at startup.
void init_DEG_15_NavMeshSearchFlee()
{
    DEG_15_NavMeshSearchFlee = DEG_1_NavMeshSearchFlee * 15.0f;
}

// @f4 0x142a65c90  bscore/bscoremath.h:44
extern float DEG_TO_RAD_NavMeshSearchFlee;
extern float DEG_1_NavMeshSearchFlee;

void init_DEG_1_NavMeshSearchFlee()
{
    DEG_1_NavMeshSearchFlee = DEG_TO_RAD_NavMeshSearchFlee;
}

// @f4 0x142a65cb0  bspathfinding/MovementDefines.h:247
extern float DEG_15_NavMeshSearchFlee;
extern float fMaxAngleToConsiderForwardC_NavMeshSearchFlee;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_NavMeshSearchFlee()
{
    fMaxAngleToConsiderForwardC_NavMeshSearchFlee = DEG_15_NavMeshSearchFlee;
}

// @f4 0x142a65cd0  bspathfinding/MovementDefines.h:205
extern float DEG_1_NavMeshSearchFlee;
extern float fSmallAngleS_NavMeshSearchFlee;

void init_Movement_Constants_fSmallAngleS_NavMeshSearchFlee()
{
    fSmallAngleS_NavMeshSearchFlee = DEG_1_NavMeshSearchFlee;
}

// @f4 0x142a65cf0  bspathfinding/MovementDefines.h:208
extern float DEG_1_NavMeshSearchFlee;
extern float fSmallAngleSpeedS_NavMeshSearchFlee;

void init_Movement_Constants_fSmallAngleSpeedS_NavMeshSearchFlee()
{
    fSmallAngleSpeedS_NavMeshSearchFlee = DEG_1_NavMeshSearchFlee;
}
