// Functions of Havok/physics/internal/collide/shape/composite/compound/static/hknpStaticCompoundShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <windows.h>

// @f4 0x1415425d0
namespace ns_hknpStaticCompoundShape_getInstanceAabb {
// src: PC_PDB_2019 0x1415425d0
// hknpStaticCompoundShape::getInstanceAabb: looks the instance's node up in the shape's
// bounding volume tree and copies that node's AABB out.

typedef unsigned int hkUint32;
typedef unsigned char hkUint8;

class hkVector4f
{
public:
    float m_quad[4];
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree
{

// The tree stores six bytes per node.
class DynamicStorage6
{
public:
    void* m_nodes;
    int m_numNodes;
    int m_capacityAndFlags;
};

template <class STORAGE>
class Tree : public STORAGE
{
public:
    void getNodeAabb(int nodeIndex, hkAabb& aabbOut) const;

private:
    hkAabb m_domain;
};

}

struct hknpShapeInstanceIdDiscriminant
{
};

template <typename T, int MAX_VALUE, typename DISC>
struct hkHandle
{
    T m_value;
};

// An instance of a compound shape. m_leafIndex holds the index of the instance's node in
// the bounding volume tree; the bits above the 24-bit index are not part of it.
struct hknpShapeInstance
{
    hkUint8 m_transformAndScale[0x3c];
    hkUint32 m_leafIndex;
    hkUint8 m_tail[0x40];
};

class hknpStaticCompoundShapeData
{
public:
    void* m_vtable;
    hkUint32 m_referenceCount;
    hkUint32 m_padding;
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> m_tree;
};

class hknpStaticCompoundShape
{
public:
    virtual void getInstanceAabb(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, hkAabb& aabbOut) const;

private:
    hkUint8 m_inherited0x08[0x58];
    hknpShapeInstance* m_instances;
    hkUint8 m_inherited0x68[0x58];
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

void hknpStaticCompoundShape::getInstanceAabb(hkHandle<short, 32767, hknpShapeInstanceIdDiscriminant> instanceId, hkAabb& aabbOut) const
{
    const hknpShapeInstance& instance = m_instances[instanceId.m_value];
    m_boundingVolumeData->m_tree.getNodeAabb(instance.m_leafIndex & 0xC0FFFFFFu, aabbOut);
}
}   // namespace ns_hknpStaticCompoundShape_getInstanceAabb

// @f4 0x141542610
namespace ns_hknpStaticCompoundShape_castRayImpl {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMonitorStream_m_instance;
extern const char string_92[];
extern const char string_1394[];
extern const unsigned char hkBaseObject_vftable[];
extern const unsigned char hknpCompoundShapeInternals_ScaleAndTransformCollector_vftable_2[];

extern const __m128 g_vectorfConstants_34_m128_f32_0;

extern "C" void hkcdTreeQueries_rayCastExternal_hknpStaticCompoundShape(const void* tree, const void* ray, void* visitor);
extern "C" void hkcdTreeQueries_rayCastExternal_hknpStaticCompoundShape_2(const void* tree, const void* ray, void* visitor);
extern "C" void hkcdTreeQueries_visible_hknpStaticCompoundShape(const void* tree, const void* ray, void* visitor);
extern "C" void hkcdTreeQueries_visible_hknpStaticCompoundShape_2(const void* tree, const void* ray, void* visitor);

struct hkMonitorStream
{
    unsigned char* m_begin;
    unsigned char* m_cursor;
    unsigned char* m_reserved;
    unsigned char* m_end;
};

struct hknpCollisionQueryContext
{
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    unsigned char m_rest[0x20];
};

struct hkcdRay
{
    unsigned char m_storage[0x30];
};

struct hknpRayCastQuery
{
    unsigned char m_rest[0x20];
    hkcdRay m_ray;
};

struct hknpQueryFilterData
{
    unsigned int m_materialId;
    unsigned int m_collisionFilterInfo;
    unsigned long long m_userData;
};

struct hknpShapeQueryInfo
{
    unsigned char m_rest[0x28];
    const void* m_shapeKeyMaskStorage;
};

struct hknpCollisionQueryCollector
{
    const void* m_vtable;
    int m_hints;
    float m_earlyOutThreshold;
};

struct hknpStaticCompoundShapeData
{
    unsigned char m_rest[0x10];
    unsigned char m_aabbTree[1];
};

struct ScaleAndTransformCollector
{
    const void* m_vtable;
    int m_hints;
    __m128 m_earlyOutThreshold;
};

struct RayCastVisitor
{
    const void* m_targetShape;
    const void* m_mask;
    const hknpCollisionQueryContext* m_queryContext;
    const hknpRayCastQuery* m_query;
    const void* m_shapeTagCodec;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpQueryFilterData* m_targetShapeFilterData;
    const hknpCollisionQueryCollector* m_collector;
    ScaleAndTransformCollector m_scaleAndTransformCollector;
    unsigned char m_tail[0x30];
};

struct hknpStaticCompoundShape
{
    unsigned char m_rest[0xc0];
    hknpStaticCompoundShapeData* m_boundingVolumeData;

    // src: PC_PDB_2019 0x141542610
    void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                     const hknpQueryFilterData& targetShapeFilterData,
                     const hknpShapeQueryInfo& targetShapeInfo,
                     hknpCollisionQueryCollector* collector) const;
};

// src: PC_PDB_2019 0x141542610
void hknpStaticCompoundShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
                                          const hknpQueryFilterData& targetShapeFilterData,
                                          const hknpShapeQueryInfo& targetShapeInfo,
                                          hknpCollisionQueryCollector* collector) const
{
    if (targetShapeInfo.m_shapeKeyMaskStorage != nullptr)
    {
        hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
        unsigned char* cursor = stream->m_cursor;
        if (cursor < stream->m_end)
        {
            *(const char**)cursor = string_1394;
            *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
            stream->m_cursor = cursor + 0x10;
        }

        RayCastVisitor visitor;
        visitor.m_scaleAndTransformCollector.m_vtable = (const void*)hknpCompoundShapeInternals_ScaleAndTransformCollector_vftable_2;
        visitor.m_mask = targetShapeInfo.m_shapeKeyMaskStorage;
        visitor.m_scaleAndTransformCollector.m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
        visitor.m_collector = collector;
        visitor.m_scaleAndTransformCollector.m_hints = 0;
        visitor.m_targetShape = this;
        visitor.m_shapeTagCodec = queryContext->m_shapeTagCodec;
        visitor.m_query = &query;
        visitor.m_queryContext = queryContext;
        visitor.m_targetShapeInfo = &targetShapeInfo;
        visitor.m_targetShapeFilterData = &targetShapeFilterData;

        if ((collector->m_hints & 1) != 0)
            hkcdTreeQueries_visible_hknpStaticCompoundShape(&m_boundingVolumeData->m_aabbTree, &query.m_ray, &visitor);
        else
            hkcdTreeQueries_rayCastExternal_hknpStaticCompoundShape(&m_boundingVolumeData->m_aabbTree, &query.m_ray, &visitor);

        visitor.m_scaleAndTransformCollector.m_vtable = (const void*)hkBaseObject_vftable;
        cursor = stream->m_cursor;
        if (cursor < stream->m_end)
        {
            *(const char**)cursor = string_92;
            *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
            stream->m_cursor = cursor + 0x10;
        }
    }
    else
    {
        hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
        unsigned char* cursor = stream->m_cursor;
        if (cursor < stream->m_end)
        {
            *(const char**)cursor = string_1394;
            *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
            stream->m_cursor = cursor + 0x10;
        }

        RayCastVisitor visitor;
        visitor.m_scaleAndTransformCollector.m_vtable = (const void*)hknpCompoundShapeInternals_ScaleAndTransformCollector_vftable_2;
        visitor.m_mask = targetShapeInfo.m_shapeKeyMaskStorage;
        visitor.m_scaleAndTransformCollector.m_earlyOutThreshold = g_vectorfConstants_34_m128_f32_0;
        visitor.m_collector = collector;
        visitor.m_scaleAndTransformCollector.m_hints = 0;
        visitor.m_targetShape = this;
        visitor.m_shapeTagCodec = queryContext->m_shapeTagCodec;
        visitor.m_query = &query;
        visitor.m_queryContext = queryContext;
        visitor.m_targetShapeInfo = &targetShapeInfo;
        visitor.m_targetShapeFilterData = &targetShapeFilterData;

        if ((collector->m_hints & 1) != 0)
            hkcdTreeQueries_visible_hknpStaticCompoundShape_2(&m_boundingVolumeData->m_aabbTree, &query.m_ray, &visitor);
        else
            hkcdTreeQueries_rayCastExternal_hknpStaticCompoundShape_2(&m_boundingVolumeData->m_aabbTree, &query.m_ray, &visitor);

        visitor.m_scaleAndTransformCollector.m_vtable = (const void*)hkBaseObject_vftable;
        cursor = stream->m_cursor;
        if (cursor < stream->m_end)
        {
            *(const char**)cursor = string_92;
            *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
            stream->m_cursor = cursor + 0x10;
        }
    }
}
}   // namespace ns_hknpStaticCompoundShape_castRayImpl

// @f4 0x141542de0
namespace ns_hknpStaticCompoundShape_createShapeKeyMask {
extern uint32_t hkMemoryRouter_s_memoryRouter;

void* hknpStaticCompoundShapeKeyMask_ctor(void* allocated, void* arg);

struct Object
{
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

struct TlsData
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
    Object* allocator;
};

void* hknpStaticCompoundShape_createShapeKeyMask(void* arg)
{
    TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result = tls->allocator->unk08(0x30);
    if (result)
        return hknpStaticCompoundShapeKeyMask_ctor(result, arg);
    return result;
}
}   // namespace ns_hknpStaticCompoundShape_createShapeKeyMask
