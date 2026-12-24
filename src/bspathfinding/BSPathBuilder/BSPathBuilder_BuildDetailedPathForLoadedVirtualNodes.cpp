#include "f4_common.h"
#include "BSTArray.h"
// src: symbol map
struct BSTArrayBase;

extern const uint8_t BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const char str_Using_navmeshes_to_build_detailed_path_b[];
extern const char str_Using_dummy_nodes_to_build_detailed_path[];

struct ScrapAllocator {
    void* unk00;
    void* data;
    uint32_t capacity;
    uint32_t unk14;
};

struct SegmentArray {
    ScrapAllocator allocator;
    BSTArrayBase base;
};

struct Functor {
    const void* unk00;
    ScrapAllocator* allocator;
};

struct Tracker {
};

struct PathRequest {
    uint8_t unk00[0xba];
    uint8_t flagBA;
    uint8_t unkBB[0x45];
};

struct Waypoint {
    uint8_t unk00[0xa0];
    uint32_t count;
    uint8_t unkA4[8];
    uint8_t flag;
};

struct Builder {
    uint8_t unk00[0x38];
    PathRequest* request;
    Waypoint* waypoint;
};

struct VirtualNodeSegment {
    uint32_t start;
    uint32_t end;
    uint8_t flag;
    uint8_t unk09[3];
};
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Functor& functor, uint32_t count, uint32_t itemSize);
void BSScrapArrayAllocator_Deallocate(ScrapAllocator* allocator);

bool BSPathBuilder_FindVirtualNodeSegments(Builder* builder, SegmentArray* segments);
Tracker* BSPathingRequest_GetPathBuilderTracker(PathRequest* request);
Tracker* BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
void IPathBuilderTracker_Message(Tracker* tracker, const char* message, uint32_t first, uint32_t second);
void IPathBuilderTracker_Warning(Tracker* tracker, const char* message, uint32_t first, uint32_t second);
bool BSPathBuilder_BuildNavMeshPathForVirtualNodes(Builder* builder, uint32_t first, uint32_t second);
bool BSPathBuilder_BuildStraightPathForVirtualNodes(Builder* builder, uint32_t first, uint32_t second);

static inline Tracker* GetTracker(Builder* builder)
{
    return builder->request ? BSPathingRequest_GetPathBuilderTracker(builder->request) : BSTSingletonImplicit_NullPathBuilderTracker_QInstance();
}

bool BSPathBuilder_BuildDetailedPathForLoadedVirtualNodes(Builder* builder)
{
    Functor functor;
    SegmentArray array;

    array.allocator.unk00 = 0;
    array.allocator.data = 0;
    array.allocator.capacity = 0;
    BSTArrayBase_ctor(&array.base);
    functor.unk00 = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    ScrapAllocator* allocatorSlot = &array.allocator;
    array.base.size = 0;
    functor.allocator = allocatorSlot;
    BSTArrayBase_InitialReserve(&array.base, functor, 0, 12);

    bool result;
    if (!BSPathBuilder_FindVirtualNodeSegments(builder, &array))
        goto failure;

    {
        bool detailed = (builder->request->flagBA >> 1) & 1;
        for (uint32_t index = 0; index < array.base.size; ++index)
        {
            VirtualNodeSegment* data = static_cast<VirtualNodeSegment*>(array.allocator.data);
            VirtualNodeSegment* segment = &data[index];
            if (segment->flag == 0)
                goto straightPath;
            if (index == 0)
                goto navMeshPath;
            if (data[index - 1].flag == 0)
                goto navMeshPath;
            if (!detailed)
                goto setWaypointFlag;
        navMeshPath:
            {
                Tracker* tracker = GetTracker(builder);
                IPathBuilderTracker_Message(tracker, str_Using_navmeshes_to_build_detailed_path_b, segment->start, segment->end);
                if (BSPathBuilder_BuildNavMeshPathForVirtualNodes(builder, segment->start, segment->end))
                    continue;
                if (!detailed)
                    goto failure;
            }
        straightPath:
            {
                Tracker* tracker = GetTracker(builder);
                IPathBuilderTracker_Warning(tracker, str_Using_dummy_nodes_to_build_detailed_path, segment->start, segment->end);
                if (!BSPathBuilder_BuildStraightPathForVirtualNodes(builder, segment->start, segment->end))
                    goto failure;
            }
        }
        result = true;
        goto cleanup;
    }

setWaypointFlag:
    {
        Waypoint* waypoint = builder->waypoint;
        waypoint->flag = waypoint->count > 1;
    }

failure:
    result = false;

cleanup:
    if (array.allocator.data)
    {
        BSScrapArrayAllocator_Deallocate(&array.allocator);
        array.base.size = 0;
    }
    BSTArrayBase_dtor(&array.base);
    return result;
}
