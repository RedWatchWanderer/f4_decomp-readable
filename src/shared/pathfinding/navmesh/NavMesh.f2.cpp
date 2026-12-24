// Functions of shared/pathfinding/navmesh/NavMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <float.h>
#include <math.h>

// @f4 0x14073e4e0
namespace ns_NavMesh_HavokPick {
struct Point3
{
    float x;
    float y;
    float z;
    Point3() {}
    Point3(const Point3& o) : x(o.x), y(o.y), z(o.z) {}
    Point3& operator=(const Point3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct HitObject
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void Release() = 0;

    union
    {
        long countAndFlags;
        struct
        {
            uint16_t count;
            uint16_t flags;
        };
    };
};

struct Query
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint32_t unkA8;
    uint32_t material;
    uint64_t unkB0;
    uint64_t unkB8;
    HitObject* hit;
    uint64_t unkC8;
    uint64_t unkD0;
};

void bhkPickData_ctor_CFilter_NiPoint3_NiPoint3(Query* query, uint32_t flags, const Point3* from, const Point3* to);
void* TESObjectCELL_GetbhkWorld(void* cell);
bool bhkWorld_PickObject(void* world, Query* query);
float bhkPickData_GetHitFraction_void(Query* query);
extern "C" float sqrtf(float value);
extern float real_bf800000;

static inline void RemoveReference(HitObject* o)
{
    if (o != 0 && o->flags != 0)
    {
        long current;
        long newRefCount;
        do
        {
            current = o->countAndFlags;
            newRefCount = (current & 0xffff0000) | ((current - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&o->countAndFlags, newRefCount, current) != current);
        if ((newRefCount & 0xffff) == 0)
            o->Release();
    }
}

// src: PC_PDB_2019 0x14073e4e0
float NavMesh_HavokPick(void* cell, const Point3* point1, const Point3* point2)
{
    float dx = point1->x - point2->x;
    float dy = point1->y - point2->y;
    float dz = point1->z - point2->z;
    Query query;
    bhkPickData_ctor_CFilter_NiPoint3_NiPoint3(&query, 0x6002a, point1, point2);

    void* world = TESObjectCELL_GetbhkWorld(cell);
    float result;
    if (bhkWorld_PickObject(world, &query))
    {
        float fraction = bhkPickData_GetHitFraction_void(&query);
        result = fraction * sqrtf(dy * dy + dx * dx + dz * dz);
        uint32_t surface = query.material & 0x7f;
    if (surface == 3 || surface == 26 || surface == 28)
            result = real_bf800000;
    }

    else
        result = real_bf800000;

    RemoveReference(query.hit);
    return result;
}
}   // namespace ns_NavMesh_HavokPick

// @f4 0x140741630
namespace ns_NavMesh_IsValidVertexLocation {
extern float real_56b5e621;

class NavMesh
{
public:
    static bool IsValidVertexLocation(NiPoint3 const& aLocation);
};

// src: PC_PDB_2019 0x140741630
bool NavMesh::IsValidVertexLocation(NiPoint3 const& aLocation)
{
    return _finite(aLocation.x) && fabsf(aLocation.x) <= real_56b5e621
        && _finite(aLocation.y) && fabsf(aLocation.y) <= real_56b5e621
        && _finite(aLocation.z) && fabsf(aLocation.z) <= real_56b5e621;
}
}   // namespace ns_NavMesh_IsValidVertexLocation
