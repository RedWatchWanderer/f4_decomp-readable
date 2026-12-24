// Functions of bsmain/BSCompoundFrustum in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <cmath>
#include <smmintrin.h>

// @f4 0x141cf1450
namespace ns_BSCompoundFrustum_AddPortal {
class __declspec(align(16)) NiPlane {
public:
    NiPlane(const NiPoint3& first, const NiPoint3& second, const NiPoint3& third);

    float Distance(const NiPoint3& point) const
    {
        return (normal.x * point.x + normal.y * point.y + normal.z * point.z) - constant;
    }

private:
    NiPoint3 normal;
    float constant;
};

class NiFrustumPlanes {
public:
    void SetActivePlanes(unsigned int flags) { activePlanes = flags; }
    enum { AllPlanes = 0x3f };

private:
    NiPlane planes[6];
    unsigned int activePlanes;
    unsigned int basePlaneStates;
};

class BSOcclusionPlane {
public:
    void GetVertices(NiPoint3* vertices);
    void GetFrustumPlanes(const NiPoint3& eye, NiFrustumPlanes& planes);
};

class BSPortal : public BSOcclusionPlane {};
class NiCamera;
namespace BSCoreUtils { struct BSCPUFeatures; }

class NiFrustumPlanesArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    NiFrustumPlanes& operator[](unsigned int index)
    {
        return static_cast<NiFrustumPlanes*>(data)[index];
    }
};

struct BSCompoundFrustum_FunctionOp {
    enum { Portal = 7 };
    int code;
    unsigned int argument1;
    unsigned int argument2;
};

class BSCompoundFrustum_FunctionOpArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    BSCompoundFrustum_FunctionOp& operator[](unsigned int index)
    {
        return static_cast<BSCompoundFrustum_FunctionOp*>(data)[index];
    }
};

class BSCompoundFrustum {
public:
    void AddPortal(BSPortal* portal, bool reverse);

private:
    NiFrustumPlanesArray planeSets;
    BSCompoundFrustum_FunctionOpArray operations;
    NiFrustumPlanes cameraPlanes;
    NiPoint3 cameraPosition;
    const NiCamera* camera;
    const BSCoreUtils::BSCPUFeatures* cpuFeatures;
    int planeSetCount;
    int operationCount;
};

// src: PC_PDB_2019 0x141cf1450
void BSCompoundFrustum::AddPortal(BSPortal* portal, bool)
{
    if (operationCount + 2 >= static_cast<int>(operations.size))
        operations.SetSize(operations.size + 10);
    if (planeSetCount + 1 >= static_cast<int>(planeSets.size))
        planeSets.SetSize(planeSets.size + 4);

    NiPoint3 vertices[4];
    portal->GetVertices(vertices);
    const NiPlane plane(vertices[0], vertices[1], vertices[2]);

    operations[operationCount].code = BSCompoundFrustum_FunctionOp::Portal;
    ++operationCount;
    operations[operationCount].code = planeSetCount;
    ++operationCount;

    portal->GetFrustumPlanes(cameraPosition, planeSets[planeSetCount]);
    if (std::fabs(plane.Distance(cameraPosition)) > 5.0f)
        planeSets[planeSetCount].SetActivePlanes(NiFrustumPlanes::AllPlanes);
    else
        planeSets[planeSetCount].SetActivePlanes(0);
    ++planeSetCount;
}
}   // namespace ns_BSCompoundFrustum_AddPortal

// @f4 0x141cf1780
namespace ns_BSCompoundFrustum_AddOcclusionPlane {
// src: F03 GeometryCommands::FUN_00aa8910; FO4 layouts and call bindings independently reconstructed.
struct GeometryPoint{float x,y,z;GeometryPoint(){}};
// Unknown plane name: address of its three-point constructor retained as the type placeholder.
struct Ctor_NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3{GeometryPoint normal;float distance;Ctor_NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3(){NiPlane_ctor_void();}Ctor_NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3(const GeometryPoint*,const GeometryPoint*,const GeometryPoint*);void NiPlane_ctor_void();int ClassifyPoint(const GeometryPoint* point){float value=normal.x*point->x+normal.y*point->y+normal.z*point->z-distance;if(value<0.0f)return 2;else if(value>0.0f)return 1;else return 0;}};
struct __declspec(align(16)) Record{Ctor_NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3 planes[6];unsigned flags,otherFlags;Record():flags(0x3f),otherFlags(0x3f){}__forceinline void ClearPlane(int bit){flags&=~(1<<bit);}};
struct Elem0C{int a,b,c;};
struct CommandPolygon{unsigned long long field0;unsigned long long field8;unsigned long long field10;unsigned long long field18;unsigned long long field20;unsigned long long field28;unsigned long long field30;unsigned long long field38;unsigned long long field40;unsigned long long field48;int type;unsigned field54;unsigned long long field58;unsigned long long field60;unsigned long long field68;unsigned long long field70;unsigned long long field78;unsigned long long field80;unsigned long long field88;unsigned long long field90;unsigned long long field98;unsigned long long fielda0;unsigned long long fielda8;unsigned long long fieldb0;unsigned long long fieldb8;unsigned long long fieldc0;unsigned long long fieldc8;unsigned long long fieldd0;unsigned long long fieldd8;unsigned long long fielde0;unsigned long long fielde8;unsigned long long fieldf0;unsigned long long fieldf8;unsigned long long field100;unsigned long long field108;CommandPolygon* neighbors[4];int BSOcclusionPlane_GetJoinedPlaneType();void BSOcclusionPlane_GetFrustumPlanes_NiPoint3_NiFrustumPlanes(const GeometryPoint&,Record*);void BSOcclusionPlane_GetVertices(GeometryPoint*);__forceinline CommandPolygon* NeighborAt(int i)const{return neighbors[i];}__forceinline int GetType()const{return type;}__forceinline int SideIndex()const{return neighbors[1]?1:3;}__forceinline int EndIndex()const{return neighbors[0]?0:2;}};
struct CommandRecords{Record* data;void* field8;int capacity,field14;void BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(int);__forceinline int GetCapacity()const{return capacity;}__forceinline Record& operator[](unsigned i){return data[i];}};
struct CommandArray{Elem0C* data;void* field8;int capacity,field14;void BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(int);__forceinline int GetCapacity()const{return capacity;}__forceinline Elem0C& operator[](unsigned i){return data[i];}};
struct GeometryCommands{CommandRecords records;CommandArray commands;unsigned long long field30;unsigned long long field38;unsigned long long field40;unsigned long long field48;unsigned long long field50;unsigned long long field58;unsigned long long field60;unsigned long long field68;unsigned long long field70;unsigned long long field78;unsigned long long field80;unsigned long long field88;unsigned long long field90;unsigned long long field98;GeometryPoint origin;unsigned fieldac;void* fieldb0;void* fieldb8;int recordCount,commandCount;void BSCompoundFrustum_AddOcclusionPlane(CommandPolygon*);};
void GeometryCommands::BSCompoundFrustum_AddOcclusionPlane(CommandPolygon* polygon)
{
    int type = polygon->BSOcclusionPlane_GetJoinedPlaneType();
    CommandPolygon* neighborTriangleA =
        type == 1 ? polygon->NeighborAt(polygon->SideIndex()) : polygon->NeighborAt(polygon->EndIndex());
    bool kA1_1 = false;
    int side = 0;
    if (neighborTriangleA)
    {
        GeometryPoint verticesCheck2[4];
        Record record2_2;
        polygon->BSOcclusionPlane_GetFrustumPlanes_NiPoint3_NiFrustumPlanes(origin, &record2_2);
        polygon->BSOcclusionPlane_GetVertices(verticesCheck2);
        Ctor_NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3 plane4(&verticesCheck2[0], &verticesCheck2[1], &verticesCheck2[2]);
        side = plane4.ClassifyPoint(&origin);
        neighborTriangleA->BSOcclusionPlane_GetFrustumPlanes_NiPoint3_NiFrustumPlanes(origin, &record2_2);
        neighborTriangleA->BSOcclusionPlane_GetVertices(verticesCheck2);
        plane4 = Ctor_NiPlane_ctor_NiPoint3_NiPoint3_NiPoint3(&verticesCheck2[0], &verticesCheck2[1], &verticesCheck2[2]);
        kA1_1 = side == plane4.ClassifyPoint(&origin);
    }
    if ((neighborTriangleA && neighborTriangleA->GetType() != 1) || !kA1_1)
    {
        if (commandCount + 2 >= commands.GetCapacity())
        {
            commands.BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(commands.GetCapacity() + 10);
        }
        if (recordCount + 1 >= records.GetCapacity())
            records.BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(records.GetCapacity() + 4);
        commands[commandCount].a = 8;
        ++commandCount;
        commands[commandCount].a = recordCount;
        ++commandCount;
        polygon->BSOcclusionPlane_GetFrustumPlanes_NiPoint3_NiFrustumPlanes(origin, &records[recordCount]);
        ++recordCount;
        return;
    }
    switch (type)
    {
    case 0: {
        if (commandCount + 2 >= commands.GetCapacity())
        {
            commands.BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(commands.GetCapacity() + 10);
        }
        if (recordCount + 1 >= records.GetCapacity())
            records.BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(records.GetCapacity() + 4);
        commands[commandCount].a = 8;
        ++commandCount;
        commands[commandCount].a = recordCount;
        ++commandCount;
        polygon->BSOcclusionPlane_GetFrustumPlanes_NiPoint3_NiFrustumPlanes(origin, &records[recordCount]);
        ++recordCount;
        return;
        break;
    }
    case 1: {
        if (commandCount + 12 >= commands.GetCapacity())
        {
            commands.BSTArray_BSCompoundFrustum_FunctionOp_BSTArrayHeapAllocator_SetSize(commands.GetCapacity() + 12);
        }
        if (recordCount + 4 >= records.GetCapacity())
            records.BSTArray_NiFrustumPlanes_BSTArrayHeapAllocator_SetSize(records.GetCapacity() + 4);
        commands[commandCount++].a = 4;
        commands[commandCount++].a = 8;
        commands[commandCount++].a = recordCount;
        commands[commandCount++].a = 8;
        commands[commandCount++].a = recordCount + 1;
        commands[commandCount++].a = 5;
        commands[commandCount++].a = 8;
        commands[commandCount++].a = recordCount + 2;
        commands[commandCount++].a = 8;
        commands[commandCount++].a = recordCount + 3;
        commands[commandCount++].a = 6;
        commands[commandCount++].a = 6;
        polygon->BSOcclusionPlane_GetFrustumPlanes_NiPoint3_NiFrustumPlanes(origin, &records[recordCount]);
        polygon->BSOcclusionPlane_GetFrustumPlanes_NiPoint3_NiFrustumPlanes(origin, &records[recordCount + 2]);
        int index1 = polygon->neighbors[1] ? 1 : 3;
        int kA114_2 = 0;
        side = 1;
        if (index1 == 1)
            kA114_2 = side == 1 ? 2 : 3;
        else
            kA114_2 = side == 1 ? 3 : 5;
        records[recordCount + 2].ClearPlane(kA114_2);
        CommandPolygon* adjacent3 = polygon->neighbors[index1];
        adjacent3->BSOcclusionPlane_GetFrustumPlanes_NiPoint3_NiFrustumPlanes(origin, &records[recordCount + 1]);
        adjacent3->BSOcclusionPlane_GetFrustumPlanes_NiPoint3_NiFrustumPlanes(origin, &records[recordCount + 3]);
        if (index1 == 1)
            kA114_2 = kA114_2 == 2 ? 3 : 2;
        else
            kA114_2 = kA114_2 == 4 ? 5 : 4;
        records[recordCount + 3].ClearPlane(kA114_2);
        recordCount += 4;
        break;
    }
    }
}
}   // namespace ns_BSCompoundFrustum_AddOcclusionPlane

// @f4 0x141cf34e0
namespace ns_BSCompoundFrustum_TestNotContained {
struct BoundingSphere {
    float x, y, z, radius;
};
struct Plane {
    float x, y, z, constant;

    int side(const BoundingSphere &sphere) const {
        const float distance = x * sphere.x + y * sphere.y + z * sphere.z - constant;
        if (distance <= -sphere.radius)
            return -1;
        if (distance >= sphere.radius)
            return 1;
        return 0;
    }
};

struct FrustumPlanes {
    __declspec(align(16)) Plane planes[6];
    unsigned activeMask;
};
struct VectorFeatures {
    unsigned char precedingFeatures[6];
    bool sse3;
    unsigned char ssse3;
    bool sse41;
};
struct CullContext {
    unsigned char cullState[0xb8];
    const VectorFeatures *features;
};

template <bool useTestZero>
static bool clipsPlane(const Plane &plane, __m128 center, __m128 radius) {
    __m128 product = _mm_mul_ps(_mm_load_ps(&plane.x), center);
    product = _mm_hadd_ps(product, product);
    product = _mm_hadd_ps(product, product);
    __m128i outside = _mm_castps_si128(_mm_cmplt_ps(product, radius));
    if (useTestZero)
        return !_mm_testz_si128(outside, outside);
    return _mm_movemask_epi8(_mm_cmpeq_epi8(outside, _mm_setzero_si128())) != 0xffff;
}

// src: reasoned from the active frustum planes and sphere radius
bool SphereRequiresFrustumClipping(const CullContext &context, const BoundingSphere &sphere,
                                   const FrustumPlanes &frustum) {
    bool clipped = false;
    if (frustum.activeMask) {
        if (context.features->sse41) {
            __m128 center = _mm_set_ps(-1.0f, sphere.z, sphere.y, sphere.x);
            __m128 radius = _mm_set1_ps(sphere.radius);
            if (((frustum.activeMask & 1u) &&
                 clipsPlane<true>(frustum.planes[0], center, radius)) ||
                ((frustum.activeMask & 2u) &&
                 clipsPlane<true>(frustum.planes[1], center, radius)) ||
                ((frustum.activeMask & 4u) &&
                 clipsPlane<true>(frustum.planes[2], center, radius)) ||
                ((frustum.activeMask & 8u) &&
                 clipsPlane<true>(frustum.planes[3], center, radius)) ||
                ((frustum.activeMask & 16u) &&
                 clipsPlane<true>(frustum.planes[4], center, radius)) ||
                ((frustum.activeMask & 32u) && clipsPlane<true>(frustum.planes[5], center, radius)))
                return true;
        } else if (context.features->sse3) {
            __m128 center = _mm_set_ps(-1.0f, sphere.z, sphere.y, sphere.x);
            __m128 radius = _mm_set1_ps(sphere.radius);
            if (((frustum.activeMask & 1u) &&
                 clipsPlane<false>(frustum.planes[0], center, radius)) ||
                ((frustum.activeMask & 2u) &&
                 clipsPlane<false>(frustum.planes[1], center, radius)) ||
                ((frustum.activeMask & 4u) &&
                 clipsPlane<false>(frustum.planes[2], center, radius)) ||
                ((frustum.activeMask & 8u) &&
                 clipsPlane<false>(frustum.planes[3], center, radius)) ||
                ((frustum.activeMask & 16u) &&
                 clipsPlane<false>(frustum.planes[4], center, radius)) ||
                ((frustum.activeMask & 32u) &&
                 clipsPlane<false>(frustum.planes[5], center, radius)))
                return true;
        } else {
            int i;
            for (i = 0; i < 6; ++i)
                if ((frustum.activeMask & (1u << i)) && frustum.planes[i].side(sphere) != 1)
                    break;
            clipped = i != 6;
        }
    }
    return clipped;
}
}   // namespace ns_BSCompoundFrustum_TestNotContained
