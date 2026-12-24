// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <cstdint>
#include <new>

// @f4 0x14157cd30
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShape_castRayImpl {
// hknpCompressedMeshShape::castRayImpl: cast the query ray through the mesh, using the SIMD tree when it has nodes
// and the compressed mesh tree otherwise (the visibility variants when the collector only wants to know whether
// anything is hit).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

// Scale that turns the tree domain's extent into quantization units of the compressed vertices.
extern "C" const hkQuadReal hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer;

class hknpCollisionQueryCollector;
class hknpShapeKeyMask;
class hknpShapeTagCodec;

struct hknpCollisionQueryContext
{
    void* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpQueryFilterData;

struct hknpShapeQueryInfo
{
    hkUint8 m_pad0[0x28];
    const hknpShapeKeyMask* m_shapeKeyMask;
};

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: the ray at +0x20 and the ray flags at +0x50.
struct hknpRayCastQuery
{
    hkUint8 m_pad0[0x20];
    hkcdRay m_ray;
    hkUint32 m_flags;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
};

struct hknpCompressedMeshShapeTree
{
    hkUint8 m_pad0[0x10];
    hkAabb m_domain;
    hkUint8 m_pad30[0x4];
    int m_bitsPerKey;
};

// Private stand-in for the SIMD tree: nodes of four SoA child AABBs (lx, hx, ly, hy, lz, hz, data).
struct hkcdSimdTree
{
    struct Node
    {
        hkVector4 m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;
        hkUint32 m_data[4];
    };


    template <typename QUERY>
    void rayCast(const hkcdRay& ray, QUERY& query, bool visibility, hkUint32 flags) const;

    hkUint64 m_pad0;
    Node* m_nodes;
};

// Private stand-in for the shape data: the compressed mesh tree at +0x10, the SIMD tree at +0xb0.
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x10];
    hknpCompressedMeshShapeTree m_meshTree;
    hkUint8 m_pad50[0x60];
    hkcdSimdTree m_simdTree;
};

class hknpCompressedMeshShape
{
public:
    virtual void castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const;

    hkUint8 m_pad8[0x58];
    hknpCompressedMeshShapeData* m_data;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the compressed-mesh decoder state.
    struct DecoderStandIn
    {
        __forceinline void clear()
        {
            m_offset.setZero();
            m_scale.setZero();
            m_v20.setZero();
            m_v30.setZero();
            m_tree = 0;
            m_section = 0;
            m_primitives = 0;
            m_sharedVertices = 0;
            m_packedVertices = 0;
            m_dataRuns = 0;
            m_sectionData = 0;
            m_numPrimitives = 0;
            m_sectionIndex = -1;
            m_primitiveIndex = -1;
        }

        __forceinline void initStandIn(const hknpCompressedMeshShapeTree* tree, const hknpShapeKeyMask* shapeKeyMask)
        {
            m_section = 0;
            m_primitives = 0;
            m_sharedVertices = 0;
            m_packedVertices = 0;
            m_dataRuns = 0;
            m_sectionData = 0;
            m_numPrimitives = 0;
            m_tree = tree;
            m_sectionIndex = -1;
            m_primitiveIndex = -1;
            m_scale.setSub(tree->m_domain.m_max, tree->m_domain.m_min);
            m_offset = tree->m_domain.m_min;
            m_scale.mul((const hkVector4&)hkcdStaticMeshTreeBase_VertexCODEC_invBitScalesBuffer);
            m_keyShift = 32 - tree->m_bitsPerKey;
            m_shapeKeyMask = shapeKeyMask;
        }

        hkVector4 m_offset;
        hkVector4 m_scale;
        hkVector4 m_v20;
        hkVector4 m_v30;
        const hknpCompressedMeshShapeTree* m_tree;
        const void* m_section;
        const void* m_primitives;
        const void* m_sharedVertices;
        const void* m_packedVertices;
        const void* m_dataRuns;
        const void* m_sectionData;
        int m_numPrimitives;
        int m_sectionIndex;
        int m_primitiveIndex;
        hkUint8 m_pad84[0xc];
        int m_keyShift;
        const hknpShapeKeyMask* m_shapeKeyMask;
    };

    template <int FLAGS>
    struct RayCastQuery
    {
        __forceinline RayCastQuery(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
            const hknpCompressedMeshShape* shape, const hknpCompressedMeshShapeTree* tree,
            const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
            hknpCollisionQueryCollector* collector)
        {
            m_decoder.clear();
            m_decoder.initStandIn(tree, targetShapeInfo.m_shapeKeyMask);
            m_queryContext = queryContext;
            m_query = &query;
            m_shape = shape;
            m_shapeTagCodec = queryContext->m_shapeTagCodec;
            m_targetShapeInfo = &targetShapeInfo;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_collector = collector;
            m_flags = m_query->m_flags;
        }

        DecoderStandIn m_decoder;
        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        const hknpCompressedMeshShape* m_shape;
        const hknpShapeTagCodec* m_shapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
        hkUint32 m_flags;
    };
}

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename QUERY>
    static void rayCastExternal(const TREE& tree, const hkcdRay& ray, QUERY& query);

    template <typename TREE, typename QUERY>
    static hkUint32 visible(const TREE& tree, const hkcdRay& ray, QUERY& query);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14157cd30
void hknpCompressedMeshShape::castRayImpl(hknpCollisionQueryContext* queryContext, const hknpRayCastQuery& query,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    hknpCollisionQueryCollector* collector) const
{
    const hknpCompressedMeshShapeData* data = m_data;
    hknpCompressedMeshShapeInternals::RayCastQuery<0> cmsQuery(queryContext, query, this, &data->m_meshTree, targetShapeFilterData, targetShapeInfo, collector);
    const hkcdRay& ray = query.m_ray;
    hknpCompressedMeshShapeInternals::RayCastQuery<1>& cmsVisibilityQuery = reinterpret_cast<hknpCompressedMeshShapeInternals::RayCastQuery<1>&>(cmsQuery);
    if (data->m_simdTree.m_nodes[1].m_lx.lessEqual(data->m_simdTree.m_nodes[1].m_hx).anyIsSet())
    {
        if (collector->m_hints & 1)
        {
            data->m_simdTree.rayCast(ray, cmsVisibilityQuery, true, 1);
        }
        else
        {
            data->m_simdTree.rayCast(ray, cmsQuery, false, 1);
        }
    }
    else
    {
        if (collector->m_hints & 1)
        {
            hkcdDynamicQueries64::visible(data->m_meshTree, ray, cmsVisibilityQuery);
        }
        else
        {
            hkcdDynamicQueries64::rayCastExternal(data->m_meshTree, ray, cmsQuery);
        }
    }
}
}   // namespace ns_hknpCompressedMeshShape_castRayImpl
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14157cea0
namespace ns_hknpCompressedMeshShape_buildSurfaceGeometry {
extern void* CustomGeometryConverter_vftable[];

struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    void clear();

    hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
    hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

struct hkGeometryUtils {
    static void weldVertices(hkGeometry& geometry, float threshold);
};

class hknpShapeKeyMask;

class hknpShape {
public:
    enum ConvexRadiusDisplayMode {
        CONVEX_RADIUS_DISPLAY_NONE = 0
    };

    struct BuildSurfaceGeometryConfig {
        ConvexRadiusDisplayMode m_radiusMode;
        hkBool m_storeShapeKeyInTriangleMaterial;
        hknpShapeKeyMask* m_shapeKeyMask;
        int m_levelOfDetail;
    };
};

template <typename T1, typename T2, int A, int B>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun {};

template <typename Config, typename DataRun>
struct hkcdStaticMeshTree {
    struct CustomGeometryConverter {
        void* m_vtable;
        int m_radiusMode;
        float m_convexRadius;

        CustomGeometryConverter(int radiusMode, float convexRadius)
            : m_vtable(CustomGeometryConverter_vftable)
            , m_radiusMode(radiusMode)
            , m_convexRadius(convexRadius)
        {}
    };

    enum TriangleMaterial {
        MATERIAL_NONE = 0,
        MATERIAL_SHAPE_KEY = 1
    };

    void convertToGeometry(
        int sectionIndex,
        hkGeometry& geometryOut,
        const CustomGeometryConverter& converter,
        bool useSectionTransform,
        bool append,
        TriangleMaterial material) const;

    void convertToGeometry(
        hkGeometry& geometryOut,
        const CustomGeometryConverter& converter,
        bool useSectionTransform,
        bool append,
        TriangleMaterial material) const
    {
        geometryOut.clear();
        geometryOut.m_triangles.reserve(geometryOut.m_triangles.getSize() + m_numPrimitives);
        geometryOut.m_vertices.reserve(geometryOut.m_vertices.getSize() + m_numPrimitives * 3);
        for (int i = 0; i < m_numSections; ++i) {
            convertToGeometry(i, geometryOut, converter, useSectionTransform, append, material);
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    int m_numPrimitives;
    uint32_t unk34;
    uint64_t unk38;
    uint64_t unk40;
    int m_numSections;
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> hknpCompressedMeshShapeTree;

struct hknpCompressedMeshShapeData {
    uint64_t unk00;
    uint64_t unk08;
    hknpCompressedMeshShapeTree m_meshTree;

    const hknpCompressedMeshShapeTree& getMesh() const { return m_meshTree; }
};

class hknpCompressedMeshShape {
public:
    virtual hkResult buildSurfaceGeometry(
        const hknpShape::BuildSurfaceGeometryConfig& config,
        hkGeometry* geometryOut) const;

    uint64_t unk08;
    uint32_t unk10;
    float m_convexRadius;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    hknpCompressedMeshShapeData* m_data;
};

// src: PC_PDB_2019 0x14157cea0
hkResult hknpCompressedMeshShape::buildSurfaceGeometry(
    const hknpShape::BuildSurfaceGeometryConfig& config,
    hkGeometry* geometryOut) const
{
    hknpCompressedMeshShapeTree::CustomGeometryConverter converter(config.m_radiusMode, m_convexRadius);
    hknpCompressedMeshShapeTree::TriangleMaterial triangleMaterial =
        hknpCompressedMeshShapeTree::MATERIAL_NONE;
    if (config.m_storeShapeKeyInTriangleMaterial) {
        triangleMaterial = hknpCompressedMeshShapeTree::MATERIAL_SHAPE_KEY;
    }
    const hknpCompressedMeshShapeTree& mesh = m_data->getMesh();
    geometryOut->clear();
    geometryOut->m_triangles.reserve(geometryOut->m_triangles.getSize() + mesh.m_numPrimitives);
    geometryOut->m_vertices.reserve(geometryOut->m_vertices.getSize() + mesh.m_numPrimitives * 3);
    for (int i = 0; i < mesh.m_numSections; ++i) {
        mesh.convertToGeometry(i, *geometryOut, converter, true, false, triangleMaterial);
    }
    hkGeometryUtils::weldVertices(*geometryOut, 0.0f);
    return HK_SUCCESS;
}
}   // namespace ns_hknpCompressedMeshShape_buildSurfaceGeometry

// @f4 0x14157ff80
namespace ns_hknpCompressedMeshShape_getAabb {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};


void* hknpCompressedMeshShape_getAabb(Object* apArg1)
{
    return &apArg1->m60->m20;
}
}   // namespace ns_hknpCompressedMeshShape_getAabb

// @f4 0x14157ff90
namespace ns_hknpCompressedMeshShape_computeRuntimeInfo {
// The static mesh tree: only its primitive list is used here.
struct hkcdStaticMeshTreeBase {
    // Four vertex indices; repeated indices tell triangles and custom primitives from quads.
    struct Primitive {
        enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };

        Type getType() const
        {
            const int i3 = m_indices[3];
            const int i2 = m_indices[2];
            const int i1 = m_indices[1];
            if (i3 == i2) {
                return i2 == i1 ? CUSTOM : TRIANGLE;
            }
            if (m_indices[0] == 0xde && i1 == 0xad && i2 == 0xde && i3 == i1) {
                return INVALID;
            }
            return QUAD;
        }

        hkUint8 m_indices[4];
    };

    char unk00[0x50];
    hkArray<Primitive> m_primitives;
};

// The shared data of a compressed mesh shape (a counted object holding the mesh tree).
struct hknpCompressedMeshShapeData {
    char unk00[0x10];
    hkcdStaticMeshTreeBase m_meshTree;
};

// The composite shape base; its own members are not used here.
class hknpCompositeShape {
protected:
    char unk00[0x60];
};

class hknpCompressedMeshShape : public hknpCompositeShape {
public:
    const hkcdStaticMeshTreeBase* getMesh() const { return &m_data->m_meshTree; }

protected:
    void computeRuntimeInfo();

    hknpCompressedMeshShapeData* m_data;
    char m_quadIsFlat[24];
    char m_triangleIsInterior[24];
    int m_numTriangles;
    int m_numConvexShapes;
};

// src: PC_PDB_2019 0x14157ff90
void hknpCompressedMeshShape::computeRuntimeInfo()
{
    m_numTriangles = 0;
    m_numConvexShapes = 0;
    const hkcdStaticMeshTreeBase* mesh = getMesh();
    for (int primitiveIndex = 0; primitiveIndex < mesh->m_primitives.getSize(); primitiveIndex++) {
        switch (mesh->m_primitives[primitiveIndex].getType()) {
        case hkcdStaticMeshTreeBase::Primitive::TRIANGLE:
            m_numTriangles++;
            break;
        case hkcdStaticMeshTreeBase::Primitive::QUAD:
            m_numTriangles += 2;
            break;
        case hkcdStaticMeshTreeBase::Primitive::CUSTOM:
            m_numConvexShapes++;
            break;
        }
    }
}
}   // namespace ns_hknpCompressedMeshShape_computeRuntimeInfo

// @f4 0x141580060
namespace ns_hkcdPointSegmentDistanceSquared_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x141580060
hkSimdFloat32 hkcdPointSegmentDistanceSquared(hkVector4fParameter point, hkVector4fParameter lineStart,
    hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f projectionOnLine;
    projectionOnLine.setSub(lineStart, lineEnd);
    hkVector4f delta;
    delta.setSub(lineStart, point);

    hkSimdFloat32 fraction = delta.dot<3>(projectionOnLine) / projectionOnLine.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(delta, projectionOnLine, fraction);

    hkSimdFloat32 distSq = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f closest;
        closest.setAdd(point, projection);
        projectionOut->setXYZ_W(closest, fraction);
    }
    return distSq;
}
}   // namespace ns_hkcdPointSegmentDistanceSquared_hknpCompressedMeshShape

// @f4 0x141592a70
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_2 {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx& ctx);
};

// src: PC_PDB_2019 0x141592a70
int Query::Call(const NodeCtx& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_2

// @f4 0x141592b60
namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_3 {
struct NodeCtx {
    hkAabb child0;
    hkVector4f pad20;
    hkVector4f pad30;
    hkAabb child1;
};

struct Query {
    uint64_t u00;
    uint64_t u08;
    hkAabb queryAabb;
    hkAabb smallestNonHitAabb;

    int Call(const NodeCtx& ctx);
};

// src: PC_PDB_2019 0x141592b60
int Query::Call(const NodeCtx& ctx) {
    hkBool32 h0 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child0, smallestNonHitAabb);
    hkBool32 h1 = queryAabb.overlapsUpdateSmallestNonExtraHitAabb(ctx.child1, smallestNonHitAabb);
    return (h0 ? 1 : 0) | (h1 ? 2 : 0);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_call_hknpCompressedMeshShape_3

// @f4 0x14159a430
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdStaticMeshTree_Decoder_decompressCustomPrimitiveVertices_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x14159a430
// hkcdStaticMeshTree<CommonConfig<hkUint32,hkUint64,11,21>,hknpCompressedMeshShapeTreeDataRun>::Decoder::
//   decompressCustomPrimitiveVertices<VertexCODEC<hkUint16,5,5>,hkUint16>: decode 5:5:6 packed vertices
//   (four per qword, stored high to low) two at a time, then the odd one.
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdStaticMeshTreeBase
{
    // Private stand-in: per-section dequantization, offset then scale.
    struct CodecParameters
    {
        hkVector4f m_offset;
        hkVector4f m_scale;
    };

    template <typename T>
    static __forceinline const T& getPackedData(const T* data, int index)
    {
        const int numPerQword = sizeof(hkUint64) / sizeof(T);
        const hkUint32 u = hkUint32(index);
        index = int((u & ~hkUint32(numPerQword - 1)) + (numPerQword - 1) - (u & (numPerQword - 1)));
        return data[index];
    }

    template <typename T, int BX, int BY>
    struct VertexCODEC
    {
    };
};

template <>
struct hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>
{
    static __forceinline void decode(const hkUint16& packed, hkVector4fParameter scale, hkVector4fParameter offset,
        hkVector4f& vertexOut)
    {
        const hkUint32 value = packed;
        hkIntVector xyz;
        xyz.set(value & 0x1f, (value >> 5) & 0x1f, value >> 10, 0);
        hkVector4f v;
        xyz.convertS32ToF32(v);
        v.mul(scale);
        v.add(offset);
        vertexOut = v;
    }
};

template <typename INDEX, typename KEY, int NUM_BITS_SECTION, int NUM_BITS_PRIMITIVE>
struct hkcdStaticMeshTreeCommonConfig
{
};

struct hknpCompressedMeshShapeTreeDataRun;

template <typename CONFIG, typename DATARUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    struct Decoder
    {
        template <typename CODEC, typename T>
        void decompressCustomPrimitiveVertices(const CodecParameters& params, int numVertices, const T* data,
            hkVector4f* __restrict vertices) const;
    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<hkUint32, hkUint64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> hkcdStaticMeshTreeCms;

template <>
template <>
void hkcdStaticMeshTreeCms::Decoder::decompressCustomPrimitiveVertices<hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5>, hkUint16>(
    const CodecParameters& parms, int numVertices, const hkUint16* inputs, hkVector4f* __restrict verticesOut) const
{
    typedef hkcdStaticMeshTreeBase::VertexCODEC<hkUint16, 5, 5> CODEC;
    int i = 0;
    for (; i < numVertices - 1; i += 2)
    {
        CODEC::decode(getPackedData(inputs, i), parms.m_scale, parms.m_offset, verticesOut[i]);
        CODEC::decode(getPackedData(inputs, i + 1), parms.m_scale, parms.m_offset, verticesOut[i + 1]);
    }
    for (; i < numVertices; i++)
    {
        CODEC::decode(getPackedData(inputs, i), parms.m_scale, parms.m_offset, verticesOut[i]);
    }
}
}   // namespace ns_hkcdStaticMeshTree_Decoder_decompressCustomPrimitiveVertices_hknpCompressedMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14159a9e0
namespace ns_hkArrayUtil_destruct_hkcdStaticMeshTreeBase_Section {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void Free(void* block, uint32_t size);
};

struct ItemList {
    void* data;
    uint32_t size;
    uint32_t capacity;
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
};

extern char hkContainerHeapAllocator_s_alloc;

static inline Allocator* GlobalAllocator()
{
    return reinterpret_cast<Allocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

void hkArrayUtil_destruct_hkcdStaticMeshTreeBase_Section(ItemList* lists, uint32_t count)
{
    for (int index = (int)count - 1; index >= 0; --index) {
        ItemList& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator()->Free(list.data, (capacity & 0x3fffffff) * 4);
        list.data = 0;
        list.capacity = 0x80000000;
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkcdStaticMeshTreeBase_Section

// @f4 0x14159aac0
namespace ns_hkArrayUtil_destruct_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x14159aac0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

struct BuildEdge
{
	char m_pad[12];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14159aac0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<hkArray<BuildEdge, hkContainerHeapAllocator> >(
	hkArray<BuildEdge, hkContainerHeapAllocator>* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hknpCompressedMeshShape

// @f4 0x14159ab40
namespace ns_hkArrayUtil_destruct_hkPointerMap_int_int_hkContainerHeapAllocator {
extern char hkContainerHeapAllocator_s_alloc;

void hkMapBase_clearAndDeallocate_hkMap(void* entry, const char* arg);
void hkMapBase_dtor_hkMap(void* entry);

struct Object {
    uint64_t unk00;
    uint64_t unk08;
};

void hkArrayUtil_destruct_hkPointerMap_int_int_hkContainerHeapAllocator(Object* entries, int count)
{
    for (int index = count - 1; index >= 0; --index)
    {
        Object* entry = &entries[index];
        hkMapBase_clearAndDeallocate_hkMap(entry, &hkContainerHeapAllocator_s_alloc);
        hkMapBase_dtor_hkMap(entry);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkPointerMap_int_int_hkContainerHeapAllocator

// @f4 0x14159abe0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_BaseWrapper_enterSubTree_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x14159abe0
// hkcdTreeQueries<Dynamic,64,0>::BaseWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<hkUint32>>>::enterSubTree
//   <hknpCompressedMeshShapeTree, Section, Tree<DynamicStorage5>::NodeContext>: forwards to the query; key-mask section test,
//   then the section cache refresh (J011 store-order recipe).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5
    {
    public:
        __forceinline int getData() const { return (m_hiData << 8) | m_loData; }
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint8 m_loData;
    };

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    template <typename COLLECTOR>
    struct AabbOverlaps
    {
        __forceinline hkBool32 enterSubTree(const hknpCompressedMeshShapeTree& unusedTree, const hkcdStaticMeshTreeBase::Section*& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_aabbMin;
        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        template <typename TREE, typename SUBTREE, typename CONTEXT>
        hkBool32 enterSubTree(const TREE& tree, const SUBTREE*& subTree, const CONTEXT& context) const;

        QUERY* m_query;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > QueryT;

template <>
template <>
template <>
hkBool32 hkcdDynamicQueries64::BaseWrapper<QueryT>::enterSubTree<hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section,
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(const hknpCompressedMeshShapeTree& parentTree,
    const hkcdStaticMeshTreeBase::Section*& subTree, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context) const
{
    return m_query->enterSubTree(parentTree, subTree, context);
}
}   // namespace ns_hkcdTreeQueries_BaseWrapper_enterSubTree_hknpCompressedMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14159ad70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_BaseWrapper_enterSubTree_hknpCompressedMeshShape_2 {
// src: PC_PDB_2019 0x14159ad70
// hkcdTreeQueries<Dynamic,64,0>::BaseWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>>::enterSubTree
//   <hknpCompressedMeshShapeTree, Section, Tree<DynamicStorage5>::NodeContext>: forwards to the query; key-mask section test,
//   then the section cache refresh (J011 store-order recipe).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5
    {
    public:
        __forceinline int getData() const { return (m_hiData << 8) | m_loData; }
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint8 m_loData;
    };

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    template <typename COLLECTOR>
    struct AabbOverlaps
    {
        __forceinline hkBool32 enterSubTree(const hknpCompressedMeshShapeTree& unusedTree, const hkcdStaticMeshTreeBase::Section*& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_aabbMin;
        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        template <typename TREE, typename SUBTREE, typename CONTEXT>
        hkBool32 enterSubTree(const TREE& tree, const SUBTREE*& subTree, const CONTEXT& context) const;

        QUERY* m_query;
    };
};

class hknpCollisionQueryCollector;
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> QueryT;

template <>
template <>
template <>
hkBool32 hkcdDynamicQueries64::BaseWrapper<QueryT>::enterSubTree<hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section,
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(const hknpCompressedMeshShapeTree& parentTree,
    const hkcdStaticMeshTreeBase::Section*& subTree, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context) const
{
    return m_query->enterSubTree(parentTree, subTree, context);
}
}   // namespace ns_hkcdTreeQueries_BaseWrapper_enterSubTree_hknpCompressedMeshShape_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14159af00
namespace ns_hkcdTreeQueries_BaseWrapper_enterSubTree_hknpCompressedMeshShape_3 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {};
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct RayCastQueryBase : BaseUnaryQuery {};
struct ShapeCastQueryBase : BaseUnaryQuery {};

template <int MODE>
struct RayCastQuery : RayCastQueryBase {};

template <int MODE>
struct ShapeCastQuery : ShapeCastQueryBase {};
struct GetClosestPointsToConvexQueryUnscaled : BaseUnaryQuery {};
} // namespace hknpCompressedMeshShapeInternals

struct hkcdRay {
    __m128 m_origin;
    __m128 m_direction;
    __m128 m_invDirection;
};

namespace hkcdTreeQueriesStacks {
struct Dynamic;
}

template <class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct BaseWrapper {
        template <class TREE, class SUBTREE, class CONTEXT>
        unsigned int enterSubTree(const TREE& parentTree, const SUBTREE*& subTree, const CONTEXT& context)
        {
            QUERY& query = *this->m_query;
            if (query.m_mask) {
                const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                const int bit = context.m_index;
                if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                    return 0;
            }
            const hknpCompressedMeshShapeTree* tree = query.m_tree;
            const int32_t index = static_cast<int32_t>(subTree - tree->m_sections.m_data);
            if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                query.m_section = tree->m_sections.m_data + index;
                query.m_lastIndex = index;
                query.m_sectionIndex = index;
                const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                query.m_packedVertices = tree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                query.m_dataRunBase = tree->m_dataRunBase.m_data + (sec->m_page << 16);
                query.m_sharedIndices = tree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                query.m_dataRuns = tree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                query.m_numShared = sec->m_sharedVertices & 0xff;
                query.m_primitives = tree->m_primitives.m_data + (sec->m_primitives >> 8);
                query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                {
                  __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                            _mm_load_ss(&sec->m_codecParms[5]));
                  query.m_codecHigh = hi;
                }
                _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                const uint16_t* indices = query.m_sharedIndices;
                query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
            }
            return 1;
        }

        QUERY* m_query;
    };
};

// src: PC_PDB_2019 0x14159af00
template unsigned int hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::BaseWrapper<
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled>::enterSubTree<hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section,
    hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(
    const hknpCompressedMeshShapeTree& parentTree, const hkcdStaticMeshTreeBase::Section*& subTree,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace ns_hkcdTreeQueries_BaseWrapper_enterSubTree_hknpCompressedMeshShape_3

// @f4 0x14159eef0
namespace ns_hkcdStaticTree_Tree_processLeaf_hknpCompressedMeshShape_3 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask : public hkReferencedObject
{
public:
    virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
};

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryType = 0;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacityAndFlags;
    int m_numBits;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_numPrimitiveKeyBits;
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    hkUint8 m_pad38[0x30];
    hkBitField m_quadIsFlat;
};

namespace hkcdStaticTree
{
class Codec3Axis4
{
public:
    __forceinline int getData() const { return m_data >> 1; }

    hkUint8 m_xyz[3];
    hkUint8 m_data;
};

class DynamicStorage4
{
public:
    typedef Codec3Axis4 Node;

    Node* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

class DynamicStorage5
{
public:
    void* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const typename STORAGE::Node* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hkcdSimdTree
{
struct LeafCollector
{
    hkUint8 m_pad0[0x10];
};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        enum Type
        {
            INVALID,
            TRIANGLE,
            QUAD,
            CUSTOM
        };

        __forceinline Type getType() const
        {
            const int d = m_indices[3];
            const int c = m_indices[2];
            const int b = m_indices[1];
            const int a = m_indices[0];
            if (d == c)
            {
                if (c == b)
                {
                    return CUSTOM;
                }
                return TRIANGLE;
            }
            if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
            {
                return INVALID;
            }
            return QUAD;
        }

        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
};

namespace hknpCompressedMeshShapeInternals
{
struct BaseUnaryQuery
{
    __forceinline hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(int primitiveIndex) const
    {
        return m_primitives[primitiveIndex].getType();
    }

    __forceinline hkUint32 getPrimitiveKey(int primitiveIndex) const
    {
        return (m_sectionIndex << 8) | (primitiveIndex << 1);
    }

    __forceinline const hkcdStaticMeshTreeBase::DataRun* getPrimitiveData(int primitiveIndex) const
    {
        const hkcdStaticMeshTreeBase::DataRun* runs = m_dataRuns;
        const hkcdStaticMeshTreeBase::DataRun* result = 0;
        int lo = 0;
        int hi = int(m_section->m_dataRuns & 0xff) - 1;
        int numRuns = hi - lo + 1;
        while (numRuns > 4)
        {
            const int mid = (lo + hi) >> 1;
            const int delta = primitiveIndex - runs[mid].m_index;
            if (delta >= 0)
            {
                if (delta < runs[mid].m_count)
                {
                    return &runs[mid];
                }
                lo = mid + 1;
            }
            else
            {
                hi = mid;
            }
            numRuns = hi - lo + 1;
        }
        const hkcdStaticMeshTreeBase::DataRun* run = &runs[lo];
        for (int i = 0; i < numRuns; i++, run++)
        {
            const int delta = primitiveIndex - run->m_index;
            if (delta >= 0 && delta < run->m_count)
            {
                result = run;
                break;
            }
        }
        return result;
    }

    hkVector4f m_sharedOffset;
    hkVector4f m_sharedScale;
    hkVector4f m_packedOffset;
    hkVector4f m_packedScale;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const hkcdStaticMeshTreeBase::Primitive* m_primitives;
    const hkUint32* m_packedVertices;
    const hkUint64* m_sharedVertices;
    const hkUint16* m_sharedVerticesIndex;
    const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
    int m_numPackedVertices;
    hkUint32 m_sectionIndex;
    int m_lastSectionIndex;
    hkUint8 m_pad74[0xc];
    int m_keyShift;
    hkUint8 m_pad84[0xc];
};

template <typename COLLECTOR>
struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int primitiveIndex);

    __forceinline bool filterPrimitiveKey(hkUint32 primitiveKey) const
    {
        const hknpShapeKeyMask* shapeKeyMask = m_targetShapeInfo->m_shapeKeyMask;
        return !shapeKeyMask || shapeKeyMask->isShapeKeyEnabled(primitiveKey << m_keyShift);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpCompressedMeshShape* m_targetShape;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hkPadSpu<COLLECTOR*> m_collector;
};
}

template <typename COLLECTOR>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::AabbOverlaps<COLLECTOR>::processLeaf(int primitiveIndex)
{
    const hkcdStaticMeshTreeBase::Primitive::Type pType = getPrimitiveType(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::INVALID)
    {
        return 1;
    }

    int numKeys = 1;
    hkUint32 primitiveKey = getPrimitiveKey(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::QUAD)
    {
        if (!m_targetShape->m_quadIsFlat.getSize() || !m_targetShape->m_quadIsFlat.get(int(primitiveKey >> 1)))
        {
            numKeys = 2;
        }
    }

    for (int i = 0; i < numKeys; i++, primitiveKey++)
    {
        if (!filterPrimitiveKey(primitiveKey))
        {
            continue;
        }

        const hkUint32 targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(primitiveKey, m_tree->m_bitsPerKey);

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = getPrimitiveData(primitiveIndex)->m_value;
            hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
            m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_targetShape, targetShapeKey, 0, &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_targetShape;
                shapeFilterInputB.m_shapeKey = targetShapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    continue;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_query->m_filterData,
                targetChildShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_collector);
        }
    }
    return 1;
}


namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x14159eef0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::processLeaf<
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void hkcdStaticTree_Tree_processLeaf_hknpCompressedMeshShape(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>* tree,
    hkcdTreeQueriesDynamic64::AabbOverlapsNearMissAabbWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf)
{
    tree->processLeaf(q, leaf);
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_hknpCompressedMeshShape_3

// @f4 0x14159f7e0
namespace ns_hkcdStaticTree_Tree_processLeaf_hknpCompressedMeshShape_5 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask : public hkReferencedObject
{
public:
    virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
};

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryType = 0;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacityAndFlags;
    int m_numBits;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_numPrimitiveKeyBits;
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    hkUint8 m_pad38[0x30];
    hkBitField m_quadIsFlat;
};

namespace hkcdStaticTree
{
class Codec3Axis4
{
public:
    __forceinline int getData() const { return m_data >> 1; }

    hkUint8 m_xyz[3];
    hkUint8 m_data;
};

class DynamicStorage4
{
public:
    typedef Codec3Axis4 Node;

    Node* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

class DynamicStorage5
{
public:
    void* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const typename STORAGE::Node* m_node;
    };

    template <typename QUERY>
    __forceinline void processLeaf(QUERY& q, const NodeContext& leaf) const
    {
        q.processLeaf(leaf);
    }

    hkAabb m_domain;
};
}

namespace hkcdSimdTree
{
struct LeafCollector
{
    hkUint8 m_pad0[0x10];
};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        enum Type
        {
            INVALID,
            TRIANGLE,
            QUAD,
            CUSTOM
        };

        __forceinline Type getType() const
        {
            const int d = m_indices[3];
            const int c = m_indices[2];
            const int b = m_indices[1];
            const int a = m_indices[0];
            if (d == c)
            {
                if (c == b)
                {
                    return CUSTOM;
                }
                return TRIANGLE;
            }
            if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
            {
                return INVALID;
            }
            return QUAD;
        }

        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
};

namespace hknpCompressedMeshShapeInternals
{
struct BaseUnaryQuery
{
    __forceinline hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(int primitiveIndex) const
    {
        return m_primitives[primitiveIndex].getType();
    }

    __forceinline hkUint32 getPrimitiveKey(int primitiveIndex) const
    {
        return (m_sectionIndex << 8) | (primitiveIndex << 1);
    }

    __forceinline const hkcdStaticMeshTreeBase::DataRun* getPrimitiveData(int primitiveIndex) const
    {
        const hkcdStaticMeshTreeBase::DataRun* runs = m_dataRuns;
        const hkcdStaticMeshTreeBase::DataRun* result = 0;
        int lo = 0;
        int hi = int(m_section->m_dataRuns & 0xff) - 1;
        int numRuns = hi - lo + 1;
        while (numRuns > 4)
        {
            const int mid = (lo + hi) >> 1;
            const int delta = primitiveIndex - runs[mid].m_index;
            if (delta >= 0)
            {
                if (delta < runs[mid].m_count)
                {
                    return &runs[mid];
                }
                lo = mid + 1;
            }
            else
            {
                hi = mid;
            }
            numRuns = hi - lo + 1;
        }
        const hkcdStaticMeshTreeBase::DataRun* run = &runs[lo];
        for (int i = 0; i < numRuns; i++, run++)
        {
            const int delta = primitiveIndex - run->m_index;
            if (delta >= 0 && delta < run->m_count)
            {
                result = run;
                break;
            }
        }
        return result;
    }

    hkVector4f m_sharedOffset;
    hkVector4f m_sharedScale;
    hkVector4f m_packedOffset;
    hkVector4f m_packedScale;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const hkcdStaticMeshTreeBase::Primitive* m_primitives;
    const hkUint32* m_packedVertices;
    const hkUint64* m_sharedVertices;
    const hkUint16* m_sharedVerticesIndex;
    const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
    int m_numPackedVertices;
    hkUint32 m_sectionIndex;
    int m_lastSectionIndex;
    hkUint8 m_pad74[0xc];
    int m_keyShift;
    hkUint8 m_pad84[0xc];
};

template <typename COLLECTOR>
struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    __forceinline hkUint32 processLeaf(int primitiveIndex);

    __forceinline bool filterPrimitiveKey(hkUint32 primitiveKey) const
    {
        const hknpShapeKeyMask* shapeKeyMask = m_targetShapeInfo->m_shapeKeyMask;
        return !shapeKeyMask || shapeKeyMask->isShapeKeyEnabled(primitiveKey << m_keyShift);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpCompressedMeshShape* m_targetShape;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hkPadSpu<COLLECTOR*> m_collector;
};
}

template <typename COLLECTOR>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::AabbOverlaps<COLLECTOR>::processLeaf(int primitiveIndex)
{
    const hkcdStaticMeshTreeBase::Primitive::Type pType = getPrimitiveType(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::INVALID)
    {
        return 1;
    }

    int numKeys = 1;
    hkUint32 primitiveKey = getPrimitiveKey(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::QUAD)
    {
        if (!m_targetShape->m_quadIsFlat.getSize() || !m_targetShape->m_quadIsFlat.get(int(primitiveKey >> 1)))
        {
            numKeys = 2;
        }
    }

    for (int i = 0; i < numKeys; i++, primitiveKey++)
    {
        if (!filterPrimitiveKey(primitiveKey))
        {
            continue;
        }

        const hkUint32 targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(primitiveKey, m_tree->m_bitsPerKey);

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = getPrimitiveData(primitiveIndex)->m_value;
            hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
            m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_targetShape, targetShapeKey, 0, &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_targetShape;
                shapeFilterInputB.m_shapeKey = targetShapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    continue;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_query->m_filterData,
                targetChildShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_collector);
        }
    }
    return 1;
}


namespace hkcdTreeQueriesStacks
{
template <int N, typename SLOT>
struct Dynamic;
}

template <template <int, typename> class STACK, int MAX_STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE>
        __forceinline void processLeaf(const NODE& leaf) const
        {
            this->m_query->processLeaf(leaf);
        }

        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdTreeQueriesDynamic64;

// src: PC_PDB_2019 0x14159f7e0
// hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::processLeaf<
//     hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsNoEarlyExitWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > >
void hkcdStaticTree_Tree_processLeaf_hknpCompressedMeshShape_2(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>* tree,
    hkcdTreeQueriesDynamic64::AabbOverlapsNoEarlyExitWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >& q,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf)
{
    tree->processLeaf(q, leaf);
}
}   // namespace ns_hkcdStaticTree_Tree_processLeaf_hknpCompressedMeshShape_5

// @f4 0x1415b65f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_9 {
// src: PC_PDB_2019 0x1415b65f0
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, AabbCastWrapperExternal<ShapeCastQueryUnscaled>>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;

    class Codec3Axis5
    {
    public:
        __forceinline int getData() const { return (m_hiData << 8) | m_loData; }

        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint8 m_loData;
    };

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    struct ShapeCastQueryUnscaled
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct AabbCastWrapperExternal
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context)
        {
            if (query.enterSubTree(subTree, context))
            {
                QUERIES::unary(subTree, stack, query);
            }
        }

        template <typename TREE, typename STACK_T, typename QUERY>
        static void processLeaf(const TREE& tree, STACK_T& stack, QUERY& query, const typename TREE::NodeContext& leaf);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& leaf)
{
    processSubTree(tree, tree.m_sections[leaf.m_node->getData()], stack, query, leaf);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_9
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b67b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_10 {
// src: PC_PDB_2019 0x1415b67b0
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, AabbOverlapsNearMissAabbWrapper<AabbOverlaps<hkArray<hkUint32>>>>
// processSubTree(tree.m_sections[leaf data]) inlined; same section-cache recipe as 0x1415bb870 (J011).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5
    {
    public:
        __forceinline int getData() const { return (m_hiData << 8) | m_loData; }
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint8 m_loData;
    };

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    template <typename COLLECTOR>
    struct AabbOverlaps
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_aabbMin;
        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context)
        {
            if (query.enterSubTree(subTree, context))
            {
                QUERIES::unary(subTree, stack, query);
            }
        }

        template <typename TREE, typename STACK_T, typename QUERY>
        static void processLeaf(const TREE& tree, STACK_T& stack, QUERY& query, const typename TREE::NodeContext& leaf);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
template <typename T, typename A> class hkArray;
struct hkContainerHeapAllocator;
typedef hkcdDynamicQueries64::AabbOverlapsNearMissAabbWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > > QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    processSubTree(tree, tree.m_sections[context.m_node->getData()], stack, query, context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b6980
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_11 {
// src: PC_PDB_2019 0x1415b6980
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, AabbOverlapsNearMissAabbWrapper<AabbOverlaps<hknpCollisionQueryCollector>>>
// processSubTree(tree.m_sections[leaf data]) inlined; same section-cache recipe as 0x1415bb870 (J011).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5
    {
    public:
        __forceinline int getData() const { return (m_hiData << 8) | m_loData; }
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint8 m_loData;
    };

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    template <typename COLLECTOR>
    struct AabbOverlaps
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_aabbMin;
        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct AabbOverlapsNearMissAabbWrapper
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context)
        {
            if (query.enterSubTree(subTree, context))
            {
                QUERIES::unary(subTree, stack, query);
            }
        }

        template <typename TREE, typename STACK_T, typename QUERY>
        static void processLeaf(const TREE& tree, STACK_T& stack, QUERY& query, const typename TREE::NodeContext& leaf);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
class hknpCollisionQueryCollector;
typedef hkcdDynamicQueries64::AabbOverlapsNearMissAabbWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    processSubTree(tree, tree.m_sections[context.m_node->getData()], stack, query, context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_11
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b6b50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_12 {
// src: PC_PDB_2019 0x1415b6b50
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, AabbOverlapsNoEarlyExitWrapper<AabbOverlaps<hkArray<hkUint32>>>>
// processSubTree(tree.m_sections[leaf data]) inlined; same section-cache recipe as 0x1415bb870 (J011).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5
    {
    public:
        __forceinline int getData() const { return (m_hiData << 8) | m_loData; }
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint8 m_loData;
    };

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    template <typename COLLECTOR>
    struct AabbOverlaps
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_aabbMin;
        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context)
        {
            if (query.enterSubTree(subTree, context))
            {
                QUERIES::unary(subTree, stack, query);
            }
        }

        template <typename TREE, typename STACK_T, typename QUERY>
        static void processLeaf(const TREE& tree, STACK_T& stack, QUERY& query, const typename TREE::NodeContext& leaf);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
class hknpCollisionQueryCollector;
typedef hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<hkUint32, hkContainerHeapAllocator> > > QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    processSubTree(tree, tree.m_sections[context.m_node->getData()], stack, query, context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_12
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b6d20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_13 {
// src: PC_PDB_2019 0x1415b6d20
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, AabbOverlapsNoEarlyExitWrapper<AabbOverlaps<hknpCollisionQueryCollector>>>
// processSubTree(tree.m_sections[leaf data]) inlined; same section-cache recipe as 0x1415bb870 (J011).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5
    {
    public:
        __forceinline int getData() const { return (m_hiData << 8) | m_loData; }
        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint8 m_loData;
    };

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    template <typename COLLECTOR>
    struct AabbOverlaps
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_aabbMin;
        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct AabbOverlapsNoEarlyExitWrapper
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context)
        {
            if (query.enterSubTree(subTree, context))
            {
                QUERIES::unary(subTree, stack, query);
            }
        }

        template <typename TREE, typename STACK_T, typename QUERY>
        static void processLeaf(const TREE& tree, STACK_T& stack, QUERY& query, const typename TREE::NodeContext& leaf);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
class hknpCollisionQueryCollector;
typedef hkcdDynamicQueries64::AabbOverlapsNoEarlyExitWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> > QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    processSubTree(tree, tree.m_sections[context.m_node->getData()], stack, query, context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_13
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b6ef0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_14 {
// src: PC_PDB_2019 0x1415b6ef0
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, ClosestFromAabbWrapper<GetClosestPointsToConvexQueryUnscaled>>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;

    class Codec3Axis5
    {
    public:
        __forceinline int getData() const { return (m_hiData << 8) | m_loData; }

        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint8 m_loData;
    };

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    struct GetClosestPointsToConvexQueryUnscaled
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct ClosestFromAabbWrapper
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context)
        {
            if (query.enterSubTree(subTree, context))
            {
                QUERIES::unary(subTree, stack, query);
            }
        }

        template <typename TREE, typename STACK_T, typename QUERY>
        static void processLeaf(const TREE& tree, STACK_T& stack, QUERY& query, const typename TREE::NodeContext& leaf);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hkcdDynamicQueries64::ClosestFromAabbWrapper<hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& leaf)
{
    processSubTree(tree, tree.m_sections[leaf.m_node->getData()], stack, query, leaf);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_14
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b70b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_15 {
// src: PC_PDB_2019 0x1415b70b0
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, RayCastWrapperExternal<RayCastQuery<0>>>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;

    class Codec3Axis5
    {
    public:
        __forceinline int getData() const { return (m_hiData << 8) | m_loData; }

        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint8 m_loData;
    };

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    template <int N>
    struct RayCastQuery
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct RayCastWrapperExternal
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context)
        {
            if (query.enterSubTree(subTree, context))
            {
                QUERIES::unary(subTree, stack, query);
            }
        }

        template <typename TREE, typename STACK_T, typename QUERY>
        static void processLeaf(const TREE& tree, STACK_T& stack, QUERY& query, const typename TREE::NodeContext& leaf);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0>> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& leaf)
{
    processSubTree(tree, tree.m_sections[leaf.m_node->getData()], stack, query, leaf);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_15
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b7270
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_16 {
// src: PC_PDB_2019 0x1415b7270
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processLeaf
//   <hknpCompressedMeshShapeTree, Dynamic<64,Slot>, VisibilityWrapper<RayCastQuery<1>>>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;

    class Codec3Axis5
    {
    public:
        __forceinline int getData() const { return (m_hiData << 8) | m_loData; }

        hkUint8 m_xyz[3];
        hkUint8 m_hiData;
        hkUint8 m_loData;
    };

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    template <int N>
    struct RayCastQuery
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct VisibilityWrapper
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static __forceinline void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context)
        {
            if (query.enterSubTree(subTree, context))
            {
                QUERIES::unary(subTree, stack, query);
            }
        }

        template <typename TREE, typename STACK_T, typename QUERY>
        static void processLeaf(const TREE& tree, STACK_T& stack, QUERY& query, const typename TREE::NodeContext& leaf);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hkcdDynamicQueries64::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1>> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processLeaf<hknpCompressedMeshShapeTree,
    hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& leaf)
{
    processSubTree(tree, tree.m_sections[leaf.m_node->getData()], stack, query, leaf);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_16
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415b7430
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_17 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

// A tree node: three packed axis bytes and the node data (here a section index).
struct Codec3Axis5 {
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned char m_loData;

    int getData() const { return (m_hiData << 8) | m_loData; }
};

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const Codec3Axis5* m_node;
    };
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct GetClosestPointsToConvexQueryScaled : BaseUnaryQuery {};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks {
template <int N, class SLOT>
struct Dynamic {
    SLOT* m_data;
    int m_size;
    int m_capacityAndFlags;
    void* m_localMemory;
    int m_initialCapacity;
};
}

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void hkcdTreeQueries_unary_hknpCompressedMeshShape_5(const hkcdStaticMeshTreeBase::Section& section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    // Hands a leaf of the outer tree (a mesh section) to the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class STACK, class QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query,
                                const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
        {
                const hkcdStaticMeshTreeBase::Section* section = tree.m_sections.m_data + context.m_node->getData();
                if (query.m_mask) {
                    const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                    const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                    const int bit = context.m_index;
                    if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                        return;
                }
                const hknpCompressedMeshShapeTree* queryTree = query.m_tree;
                const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
                if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                    query.m_section = queryTree->m_sections.m_data + index;
                    query.m_lastIndex = index;
                    query.m_sectionIndex = index;
                    const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                    query.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                    query.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
                    query.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                    query.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                    query.m_numShared = sec->m_sharedVertices & 0xff;
                    query.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
                    query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                    {
                      __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                                _mm_load_ss(&sec->m_codecParms[5]));
                      query.m_codecHigh = hi;
                    }
                    _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                    const uint16_t* indices = query.m_sharedIndices;
                    query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
                }
            hkcdTreeQueries_unary_hknpCompressedMeshShape_5(*section, stack, query);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;

// src: PC_PDB_2019 0x1415b7430
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processLeaf<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled>(
    const hknpCompressedMeshShapeTree& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_17

// @f4 0x1415b75e0
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_18 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

// A tree node: three packed axis bytes and the node data (here a section index).
struct Codec3Axis5 {
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned char m_loData;

    int getData() const { return (m_hiData << 8) | m_loData; }
};

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const Codec3Axis5* m_node;
    };
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct GetClosestPointsToHeightFieldQueryScaled0 : BaseUnaryQuery {};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks {
template <int N, class SLOT>
struct Dynamic {
    SLOT* m_data;
    int m_size;
    int m_capacityAndFlags;
    void* m_localMemory;
    int m_initialCapacity;
};
}

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void hkcdTreeQueries_unary_hknpCompressedMeshShape_6(const hkcdStaticMeshTreeBase::Section& section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled0& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    // Hands a leaf of the outer tree (a mesh section) to the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class STACK, class QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query,
                                const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
        {
                const hkcdStaticMeshTreeBase::Section* section = tree.m_sections.m_data + context.m_node->getData();
                if (query.m_mask) {
                    const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                    const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                    const int bit = context.m_index;
                    if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                        return;
                }
                const hknpCompressedMeshShapeTree* queryTree = query.m_tree;
                const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
                if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                    query.m_section = queryTree->m_sections.m_data + index;
                    query.m_lastIndex = index;
                    query.m_sectionIndex = index;
                    const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                    query.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                    query.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
                    query.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                    query.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                    query.m_numShared = sec->m_sharedVertices & 0xff;
                    query.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
                    query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                    {
                      __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                                _mm_load_ss(&sec->m_codecParms[5]));
                      query.m_codecHigh = hi;
                    }
                    _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                    const uint16_t* indices = query.m_sharedIndices;
                    query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
                }
            hkcdTreeQueries_unary_hknpCompressedMeshShape_6(*section, stack, query);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;

// src: PC_PDB_2019 0x1415b75e0
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processLeaf<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled0>(
    const hknpCompressedMeshShapeTree& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled0& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_18

// @f4 0x1415b7790
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_19 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

// A tree node: three packed axis bytes and the node data (here a section index).
struct Codec3Axis5 {
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned char m_loData;

    int getData() const { return (m_hiData << 8) | m_loData; }
};

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const Codec3Axis5* m_node;
    };
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct GetClosestPointsToHeightFieldQueryScaled1 : BaseUnaryQuery {};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks {
template <int N, class SLOT>
struct Dynamic {
    SLOT* m_data;
    int m_size;
    int m_capacityAndFlags;
    void* m_localMemory;
    int m_initialCapacity;
};
}

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void hkcdTreeQueries_unary_hknpCompressedMeshShape_7(const hkcdStaticMeshTreeBase::Section& section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    // Hands a leaf of the outer tree (a mesh section) to the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class STACK, class QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query,
                                const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
        {
                const hkcdStaticMeshTreeBase::Section* section = tree.m_sections.m_data + context.m_node->getData();
                if (query.m_mask) {
                    const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                    const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                    const int bit = context.m_index;
                    if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                        return;
                }
                const hknpCompressedMeshShapeTree* queryTree = query.m_tree;
                const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
                if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                    query.m_section = queryTree->m_sections.m_data + index;
                    query.m_lastIndex = index;
                    query.m_sectionIndex = index;
                    const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                    query.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                    query.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
                    query.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                    query.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                    query.m_numShared = sec->m_sharedVertices & 0xff;
                    query.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
                    query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                    {
                      __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                                _mm_load_ss(&sec->m_codecParms[5]));
                      query.m_codecHigh = hi;
                    }
                    _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                    const uint16_t* indices = query.m_sharedIndices;
                    query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
                }
            hkcdTreeQueries_unary_hknpCompressedMeshShape_7(*section, stack, query);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;

// src: PC_PDB_2019 0x1415b7790
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processLeaf<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1>(
    const hknpCompressedMeshShapeTree& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_19

// @f4 0x1415b7940
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_20 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

// A tree node: three packed axis bytes and the node data (here a section index).
struct Codec3Axis5 {
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned char m_loData;

    int getData() const { return (m_hiData << 8) | m_loData; }
};

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const Codec3Axis5* m_node;
    };
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct GetClosestPointsToHeightFieldQueryScaled2 : BaseUnaryQuery {};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks {
template <int N, class SLOT>
struct Dynamic {
    SLOT* m_data;
    int m_size;
    int m_capacityAndFlags;
    void* m_localMemory;
    int m_initialCapacity;
};
}

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void hkcdTreeQueries_unary_hknpCompressedMeshShape_8(const hkcdStaticMeshTreeBase::Section& section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled2& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    // Hands a leaf of the outer tree (a mesh section) to the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class STACK, class QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query,
                                const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
        {
                const hkcdStaticMeshTreeBase::Section* section = tree.m_sections.m_data + context.m_node->getData();
                if (query.m_mask) {
                    const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                    const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                    const int bit = context.m_index;
                    if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                        return;
                }
                const hknpCompressedMeshShapeTree* queryTree = query.m_tree;
                const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
                if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                    query.m_section = queryTree->m_sections.m_data + index;
                    query.m_lastIndex = index;
                    query.m_sectionIndex = index;
                    const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                    query.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                    query.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
                    query.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                    query.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                    query.m_numShared = sec->m_sharedVertices & 0xff;
                    query.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
                    query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                    {
                      __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                                _mm_load_ss(&sec->m_codecParms[5]));
                      query.m_codecHigh = hi;
                    }
                    _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                    const uint16_t* indices = query.m_sharedIndices;
                    query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
                }
            hkcdTreeQueries_unary_hknpCompressedMeshShape_8(*section, stack, query);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;

// src: PC_PDB_2019 0x1415b7940
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processLeaf<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled2>(
    const hknpCompressedMeshShapeTree& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled2& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_20

// @f4 0x1415b7af0
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_21 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

// A tree node: three packed axis bytes and the node data (here a section index).
struct Codec3Axis5 {
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned char m_loData;

    int getData() const { return (m_hiData << 8) | m_loData; }
};

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const Codec3Axis5* m_node;
    };
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct GetClosestPointsToHeightFieldQueryUnscaled : BaseUnaryQuery {};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks {
template <int N, class SLOT>
struct Dynamic {
    SLOT* m_data;
    int m_size;
    int m_capacityAndFlags;
    void* m_localMemory;
    int m_initialCapacity;
};
}

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void hkcdTreeQueries_unary_hknpCompressedMeshShape_9(const hkcdStaticMeshTreeBase::Section& section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryUnscaled& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    // Hands a leaf of the outer tree (a mesh section) to the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class STACK, class QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query,
                                const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
        {
                const hkcdStaticMeshTreeBase::Section* section = tree.m_sections.m_data + context.m_node->getData();
                if (query.m_mask) {
                    const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                    const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                    const int bit = context.m_index;
                    if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                        return;
                }
                const hknpCompressedMeshShapeTree* queryTree = query.m_tree;
                const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
                if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                    query.m_section = queryTree->m_sections.m_data + index;
                    query.m_lastIndex = index;
                    query.m_sectionIndex = index;
                    const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                    query.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                    query.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
                    query.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                    query.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                    query.m_numShared = sec->m_sharedVertices & 0xff;
                    query.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
                    query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                    {
                      __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                                _mm_load_ss(&sec->m_codecParms[5]));
                      query.m_codecHigh = hi;
                    }
                    _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                    const uint16_t* indices = query.m_sharedIndices;
                    query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
                }
            hkcdTreeQueries_unary_hknpCompressedMeshShape_9(*section, stack, query);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;

// src: PC_PDB_2019 0x1415b7af0
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processLeaf<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryUnscaled>(
    const hknpCompressedMeshShapeTree& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryUnscaled& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_21

// @f4 0x1415b7ca0
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_22 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

// A tree node: three packed axis bytes and the node data (here a section index).
struct Codec3Axis5 {
    unsigned char m_xyz[3];
    unsigned char m_hiData;
    unsigned char m_loData;

    int getData() const { return (m_hiData << 8) | m_loData; }
};

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const Codec3Axis5* m_node;
    };
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct ShapeCastQueryScaled : BaseUnaryQuery {};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdTreeQueriesStacks {
template <int N, class SLOT>
struct Dynamic {
    SLOT* m_data;
    int m_size;
    int m_capacityAndFlags;
    void* m_localMemory;
    int m_initialCapacity;
};
}

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void hkcdTreeQueries_unary_hknpCompressedMeshShape_10(const hkcdStaticMeshTreeBase::Section& section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::ShapeCastQueryScaled& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    // Hands a leaf of the outer tree (a mesh section) to the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class STACK, class QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query,
                                const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
        {
                const hkcdStaticMeshTreeBase::Section* section = tree.m_sections.m_data + context.m_node->getData();
                if (query.m_mask) {
                    const hknpCompressedMeshShapeInternals::KeyMask* mask = query.m_mask;
                    const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
                    const int bit = context.m_index;
                    if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
                        return;
                }
                const hknpCompressedMeshShapeTree* queryTree = query.m_tree;
                const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
                if (index != query.m_sectionIndex || query.m_lastIndex != index) {
                    query.m_section = queryTree->m_sections.m_data + index;
                    query.m_lastIndex = index;
                    query.m_sectionIndex = index;
                    const hkcdStaticMeshTreeBase::Section* sec = query.m_section;
                    query.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
                    query.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
                    query.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
                    query.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
                    query.m_numShared = sec->m_sharedVertices & 0xff;
                    query.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
                    query.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
                    {
                      __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                                _mm_load_ss(&sec->m_codecParms[5]));
                      query.m_codecHigh = hi;
                    }
                    _mm_store_si128((__m128i*)&query.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(query.m_codecHigh), 4), 4));
                    const uint16_t* indices = query.m_sharedIndices;
                    query.m_sharedIndices = indices - (unsigned char)query.m_section->m_sharedVertices;
                }
            hkcdTreeQueries_unary_hknpCompressedMeshShape_10(*section, stack, query);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;

// src: PC_PDB_2019 0x1415b7ca0
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processLeaf<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::ShapeCastQueryScaled>(
    const hknpCompressedMeshShapeTree& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stack,
    hknpCompressedMeshShapeInternals::ShapeCastQueryScaled& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hknpCompressedMeshShape_22

// @f4 0x1415b9ae0
namespace ns_hkcdTreeQueries_BinaryTrampoline_processLeaves_hknpCompressedMeshShape {
namespace hkcdStaticTree {
struct Codec3Axis4;
struct Codec3Axis5 {
    unsigned char bounds[3], m_hiData, m_loData;
    hkUlong getData() const { return (m_hiData << 8) | hkUlong(m_loData); }
};
template <class Codec> struct DynamicStorage {
    hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
    hkAabb m_domain;
    struct NodeContext {
        char m_bounds[0x30];
        const Codec3Axis5* m_node;
    };
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    struct CodecParameters {
        hkVector4f offset, scale;
        void load(const float* p) {
            offset.load<4, HK_IO_NATIVE_ALIGNED>(p);
            scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
            scale.zeroComponent<3>();
        }
    };
    struct Primitive {
        unsigned char m_indices[4];
    };
    struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
        float m_codecParms[6];
        unsigned m_firstPackedVertex;
        struct SharedVertices {
            unsigned m_data;
        } m_sharedVertices;
        struct Primitives {
            unsigned m_data;
        } m_primitives;
        struct DataRuns {
            unsigned m_data;
        } m_dataRuns;
        unsigned char m_numPackedVertices, m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page, m_flags, m_layerData, m_unusedData;
    };
    int m_numPrimitiveKeys, m_bitsPerKey;
    unsigned m_maxKeyValue;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<unsigned short> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTreeBase {
    hkArray<unsigned> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<unsigned> m_primitiveDataRuns;
};

namespace hknpCompressedMeshShapeInternals {
struct Decoder {
    hkcdStaticMeshTreeBase::CodecParameters m_sharedParms, m_packedParms;
    const hknpCompressedMeshShapeTree* m_mesh;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const hkcdStaticMeshTreeBase::Primitive* m_primitives;
    const unsigned* m_packedVertices;
    const hkUint64* m_sharedVertices;
    const unsigned short* m_sharedVerticesIndex;
    const unsigned* m_primitiveDataRuns;
    int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
    __forceinline void setSection(const hkcdStaticMeshTreeBase::Section& section) {
        const hkcdStaticMeshTreeBase::Section* sections = m_mesh->m_sections.begin();
        const int index = static_cast<int>(&section - sections);
        if (index == m_sectionIndex && m_nodeSectionIndex == index)
            return;
        m_section = m_mesh->m_sections.begin() + index;
        m_sectionIndex = m_nodeSectionIndex = index;
        m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
        m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
        m_sharedVerticesIndex =
            m_mesh->m_sharedVerticesIndex.begin() + (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
        m_primitiveDataRuns =
            m_mesh->m_primitiveDataRuns.begin() + (hkUlong(m_section->m_dataRuns.m_data) >> 8);
        m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
        m_primitives = m_mesh->m_primitives.begin() + (hkUlong(m_section->m_primitives.m_data) >> 8);
        const float* parms = m_section->m_codecParms;
        m_packedParms.load(parms);
        m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices.m_data & 255);
    }
};
struct GetClosestPointsToMeshQueryScaled {
    Decoder m_decoders[2];
};
} // namespace hknpCompressedMeshShapeInternals
namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic;
}

template <template <int, class> class StackType, int Capacity, int Flags> struct hkcdTreeQueries {
    template <class TreeA, class TreeB> struct SlotPair;
    template <class Queries, int IsLeafA, int IsLeafB> struct BinaryTrampoline {
        template <class TreeA, class TreeB, class Stack, class Query>
        static void processLeaves(bool self, const TreeA& treeA, const TreeB& treeB, Stack& stack, Query& query,
            const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextA,
            const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextB);
    };
    template <class TreeA, class TreeB, class Stack, class Query>
    static void binary(bool self, const TreeA&, const TreeB&, Stack&, Query&,
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext*,
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext*);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshTreeQueries;
typedef hkcdTreeQueriesStacks::Dynamic<
    64, MeshTreeQueries::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>>
    MeshPairStack;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled ScaledMeshQuery;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext MeshNodeContext;
extern void hkcdTreeQueries_binary_hknpCompressedMeshShape_2(bool self, const hkcdStaticMeshTreeBase::Section& a,
                          const hkcdStaticMeshTreeBase::Section& b, MeshPairStack& stack,
                          ScaledMeshQuery& query, const void* startA, const void* startB);

// src: PC_PDB_2019 0x1415b9ae0
template <>
template <>
template <>
void MeshTreeQueries::BinaryTrampoline<MeshTreeQueries, 1, 1>::processLeaves<
    hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree, MeshPairStack, ScaledMeshQuery>(
    bool self, const hknpCompressedMeshShapeTree& treeA, const hknpCompressedMeshShapeTree& treeB,
    MeshPairStack& stack, ScaledMeshQuery& query, const MeshNodeContext& contextA,
    const MeshNodeContext& contextB) {
    const hkcdStaticTree::Codec3Axis5* nodeB = contextB.m_node;
    const hkcdStaticTree::Codec3Axis5* nodeA = contextA.m_node;
    const hkcdStaticMeshTreeBase::Section& a = treeA.m_sections.begin()[nodeA->getData()];
    const hkcdStaticMeshTreeBase::Section& b = treeB.m_sections.begin()[nodeB->getData()];
    query.m_decoders[0].setSection(a);
    query.m_decoders[1].setSection(b);
    MeshTreeQueries::binary(self, a, b, stack, query, 0, 0);
}
}   // namespace ns_hkcdTreeQueries_BinaryTrampoline_processLeaves_hknpCompressedMeshShape

// @f4 0x1415b9dd0
namespace ns_hkcdTreeQueries_BinaryTrampoline_processLeaves_hknpCompressedMeshShape_2 {
namespace hkcdStaticTree {
struct Codec3Axis4;
struct Codec3Axis5 {
    unsigned char bounds[3], m_hiData, m_loData;
    hkUlong getData() const { return (m_hiData << 8) | hkUlong(m_loData); }
};
template <class Codec> struct DynamicStorage {
    hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
    hkAabb m_domain;
    struct NodeContext {
        char m_bounds[0x30];
        const Codec3Axis5* m_node;
    };
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    struct CodecParameters {
        hkVector4f offset, scale;
        void load(const float* p) {
            offset.load<4, HK_IO_NATIVE_ALIGNED>(p);
            scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
            scale.zeroComponent<3>();
        }
    };
    struct Primitive {
        unsigned char m_indices[4];
    };
    struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
        float m_codecParms[6];
        unsigned m_firstPackedVertex;
        struct SharedVertices {
            unsigned m_data;
        } m_sharedVertices;
        struct Primitives {
            unsigned m_data;
        } m_primitives;
        struct DataRuns {
            unsigned m_data;
        } m_dataRuns;
        unsigned char m_numPackedVertices, m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page, m_flags, m_layerData, m_unusedData;
    };
    int m_numPrimitiveKeys, m_bitsPerKey;
    unsigned m_maxKeyValue;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<unsigned short> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTreeBase {
    hkArray<unsigned> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<unsigned> m_primitiveDataRuns;
};

namespace hknpCompressedMeshShapeInternals {
struct Decoder {
    hkcdStaticMeshTreeBase::CodecParameters m_sharedParms, m_packedParms;
    const hknpCompressedMeshShapeTree* m_mesh;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const hkcdStaticMeshTreeBase::Primitive* m_primitives;
    const unsigned* m_packedVertices;
    const hkUint64* m_sharedVertices;
    const unsigned short* m_sharedVerticesIndex;
    const unsigned* m_primitiveDataRuns;
    int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
    __forceinline void setSection(const hkcdStaticMeshTreeBase::Section& section) {
        const hkcdStaticMeshTreeBase::Section* sections = m_mesh->m_sections.begin();
        const int index = static_cast<int>(&section - sections);
        if (index == m_sectionIndex && m_nodeSectionIndex == index)
            return;
        m_section = m_mesh->m_sections.begin() + index;
        m_sectionIndex = m_nodeSectionIndex = index;
        m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
        m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
        m_sharedVerticesIndex =
            m_mesh->m_sharedVerticesIndex.begin() + (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
        m_primitiveDataRuns =
            m_mesh->m_primitiveDataRuns.begin() + (hkUlong(m_section->m_dataRuns.m_data) >> 8);
        m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
        m_primitives = m_mesh->m_primitives.begin() + (hkUlong(m_section->m_primitives.m_data) >> 8);
        const float* parms = m_section->m_codecParms;
        m_packedParms.load(parms);
        m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices.m_data & 255);
    }
};
struct GetClosestPointsToMeshQueryUnscaled {
    Decoder m_decoders[2];
};
} // namespace hknpCompressedMeshShapeInternals
namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic;
}

template <template <int, class> class StackType, int Capacity, int Flags> struct hkcdTreeQueries {
    template <class TreeA, class TreeB> struct SlotPair;
    template <class Queries, int IsLeafA, int IsLeafB> struct BinaryTrampoline {
        template <class TreeA, class TreeB, class Stack, class Query>
        static void processLeaves(bool self, const TreeA& treeA, const TreeB& treeB, Stack& stack, Query& query,
            const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextA,
            const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextB);
    };
    template <class TreeA, class TreeB, class Stack, class Query>
    static void binary(bool self, const TreeA&, const TreeB&, Stack&, Query&,
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext*,
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext*);
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshTreeQueries;
typedef hkcdTreeQueriesStacks::Dynamic<
    64, MeshTreeQueries::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>>
    MeshPairStack;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled UnscaledMeshQuery;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext MeshNodeContext;
extern void hkcdTreeQueries_binary_hknpCompressedMeshShape_2(bool self, const hkcdStaticMeshTreeBase::Section& a,
                          const hkcdStaticMeshTreeBase::Section& b, MeshPairStack& stack,
                          UnscaledMeshQuery& query, const void* startA, const void* startB);

// src: PC_PDB_2019 0x1415b9dd0
template <>
template <>
template <>
void MeshTreeQueries::BinaryTrampoline<MeshTreeQueries, 1, 1>::processLeaves<
    hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree, MeshPairStack, UnscaledMeshQuery>(
    bool self, const hknpCompressedMeshShapeTree& treeA, const hknpCompressedMeshShapeTree& treeB,
    MeshPairStack& stack, UnscaledMeshQuery& query, const MeshNodeContext& contextA,
    const MeshNodeContext& contextB) {
    const hkcdStaticTree::Codec3Axis5* nodeB = contextB.m_node;
    const hkcdStaticTree::Codec3Axis5* nodeA = contextA.m_node;
    const hkcdStaticMeshTreeBase::Section& a = treeA.m_sections.begin()[nodeA->getData()];
    const hkcdStaticMeshTreeBase::Section& b = treeB.m_sections.begin()[nodeB->getData()];
    query.m_decoders[0].setSection(a);
    query.m_decoders[1].setSection(b);
    MeshTreeQueries::binary(self, a, b, stack, query, 0, 0);
}
}   // namespace ns_hkcdTreeQueries_BinaryTrampoline_processLeaves_hknpCompressedMeshShape_2

// @f4 0x1415bb060
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x1415bb060
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, AabbCastWrapperExternal<ShapeCastQueryUnscaled>>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    struct ShapeCastQueryUnscaled
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct AabbCastWrapperExternal
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompressedMeshShapeInternals::ShapeCastQueryUnscaled> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bb1f0
namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_2 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const void* m_node;
    };
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct AabbOverlapsBase {
    float m_pad0[12];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

template <class RESULTS>
struct AabbOverlaps : AabbOverlapsBase {};
} // namespace hknpCompressedMeshShapeInternals

template <class T, class ALLOCATOR>
class hkArray;
struct hkContainerHeapAllocator;

namespace hkcdTreeQueriesStacks {
template <int N, class SLOT>
struct Dynamic {
    SLOT* m_data;
    int m_size;
    int m_capacityAndFlags;
    void* m_localMemory;
    int m_initialCapacity;
};
}

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNearMissAabbWrapper {
        QUERY* m_query;
    };

    // Enters a section of the outer tree: checks the query's shape key mask, points the query at the
    // section's data and runs the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class SUBTREE, class STACK, class QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
                                   const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > hknpAabbQuery_t;
typedef hkcdDynamicTreeQueries::AabbOverlapsNearMissAabbWrapper<hknpAabbQuery_t> hknpAabbWrapper_t;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hknpTreeStack_t;

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void hkcdTreeQueries_unary_hknpCompressedMeshShape(const hkcdStaticMeshTreeBase::Section& section, hknpTreeStack_t& stack, hknpAabbWrapper_t& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
template <class OWNER, int MODE>
template <class TREE, class SUBTREE, class STACK, class QUERY>
void hkcdTreeQueries<STACKS, STACK_SIZE, FLAGS>::UnaryTrampoline<OWNER, MODE>::processSubTree(
    const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
{
    const SUBTREE* section = &subTree;
    hknpAabbQuery_t& aabbQuery = *query.m_query;
    if (aabbQuery.m_mask) {
        const hknpCompressedMeshShapeInternals::KeyMask* mask = aabbQuery.m_mask;
        const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
        const int bit = context.m_index;
        if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
            return;
    }
    const hknpCompressedMeshShapeTree* queryTree = aabbQuery.m_tree;
    const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
    if (index != aabbQuery.m_sectionIndex || aabbQuery.m_lastIndex != index) {
        aabbQuery.m_section = queryTree->m_sections.m_data + index;
        aabbQuery.m_lastIndex = index;
        aabbQuery.m_sectionIndex = index;
        const hkcdStaticMeshTreeBase::Section* sec = aabbQuery.m_section;
        aabbQuery.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
        aabbQuery.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
        aabbQuery.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
        aabbQuery.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
        aabbQuery.m_numShared = sec->m_sharedVertices & 0xff;
        aabbQuery.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
        aabbQuery.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
        {
          __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                    _mm_load_ss(&sec->m_codecParms[5]));
          aabbQuery.m_codecHigh = hi;
        }
        _mm_store_si128((__m128i*)&aabbQuery.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(aabbQuery.m_codecHigh), 4), 4));
        const uint16_t* indices = aabbQuery.m_sharedIndices;
        aabbQuery.m_sharedIndices = indices - (unsigned char)aabbQuery.m_section->m_sharedVertices;
    }
    hkcdTreeQueries_unary_hknpCompressedMeshShape(subTree, stack, query);
}

// src: PC_PDB_2019 0x1415bb1f0
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processSubTree<
    hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, hknpTreeStack_t, hknpAabbWrapper_t>(
    const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section& subTree, hknpTreeStack_t& stack,
    hknpAabbWrapper_t& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_2

// @f4 0x1415bb390
namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_3 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const void* m_node;
    };
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct AabbOverlapsBase {
    float m_pad0[12];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

template <class RESULTS>
struct AabbOverlaps : AabbOverlapsBase {};
} // namespace hknpCompressedMeshShapeInternals

template <class T, class ALLOCATOR>
class hkArray;
struct hkContainerHeapAllocator;

namespace hkcdTreeQueriesStacks {
template <int N, class SLOT>
struct Dynamic {
    SLOT* m_data;
    int m_size;
    int m_capacityAndFlags;
    void* m_localMemory;
    int m_initialCapacity;
};
}

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNearMissAabbWrapper {
        QUERY* m_query;
    };

    // Enters a section of the outer tree: checks the query's shape key mask, points the query at the
    // section's data and runs the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class SUBTREE, class STACK, class QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
                                   const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;
class hknpCollisionQueryCollector;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector > hknpAabbQuery_t;
typedef hkcdDynamicTreeQueries::AabbOverlapsNearMissAabbWrapper<hknpAabbQuery_t> hknpAabbWrapper_t;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hknpTreeStack_t;

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void hkcdTreeQueries_unary_hknpCompressedMeshShape_2(const hkcdStaticMeshTreeBase::Section& section, hknpTreeStack_t& stack, hknpAabbWrapper_t& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
template <class OWNER, int MODE>
template <class TREE, class SUBTREE, class STACK, class QUERY>
void hkcdTreeQueries<STACKS, STACK_SIZE, FLAGS>::UnaryTrampoline<OWNER, MODE>::processSubTree(
    const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
{
    const SUBTREE* section = &subTree;
    hknpAabbQuery_t& aabbQuery = *query.m_query;
    if (aabbQuery.m_mask) {
        const hknpCompressedMeshShapeInternals::KeyMask* mask = aabbQuery.m_mask;
        const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
        const int bit = context.m_index;
        if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
            return;
    }
    const hknpCompressedMeshShapeTree* queryTree = aabbQuery.m_tree;
    const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
    if (index != aabbQuery.m_sectionIndex || aabbQuery.m_lastIndex != index) {
        aabbQuery.m_section = queryTree->m_sections.m_data + index;
        aabbQuery.m_lastIndex = index;
        aabbQuery.m_sectionIndex = index;
        const hkcdStaticMeshTreeBase::Section* sec = aabbQuery.m_section;
        aabbQuery.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
        aabbQuery.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
        aabbQuery.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
        aabbQuery.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
        aabbQuery.m_numShared = sec->m_sharedVertices & 0xff;
        aabbQuery.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
        aabbQuery.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
        {
          __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                    _mm_load_ss(&sec->m_codecParms[5]));
          aabbQuery.m_codecHigh = hi;
        }
        _mm_store_si128((__m128i*)&aabbQuery.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(aabbQuery.m_codecHigh), 4), 4));
        const uint16_t* indices = aabbQuery.m_sharedIndices;
        aabbQuery.m_sharedIndices = indices - (unsigned char)aabbQuery.m_section->m_sharedVertices;
    }
    hkcdTreeQueries_unary_hknpCompressedMeshShape_2(subTree, stack, query);
}

// src: PC_PDB_2019 0x1415bb390
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processSubTree<
    hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, hknpTreeStack_t, hknpAabbWrapper_t>(
    const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section& subTree, hknpTreeStack_t& stack,
    hknpAabbWrapper_t& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_3

// @f4 0x1415bb530
namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_4 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const void* m_node;
    };
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct AabbOverlapsBase {
    float m_pad0[12];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

template <class RESULTS>
struct AabbOverlaps : AabbOverlapsBase {};
} // namespace hknpCompressedMeshShapeInternals

template <class T, class ALLOCATOR>
class hkArray;
struct hkContainerHeapAllocator;

namespace hkcdTreeQueriesStacks {
template <int N, class SLOT>
struct Dynamic {
    SLOT* m_data;
    int m_size;
    int m_capacityAndFlags;
    void* m_localMemory;
    int m_initialCapacity;
};
}

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNoEarlyExitWrapper {
        QUERY* m_query;
    };

    // Enters a section of the outer tree: checks the query's shape key mask, points the query at the
    // section's data and runs the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class SUBTREE, class STACK, class QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
                                   const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator>  > hknpAabbQuery_t;
typedef hkcdDynamicTreeQueries::AabbOverlapsNoEarlyExitWrapper<hknpAabbQuery_t> hknpAabbWrapper_t;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hknpTreeStack_t;

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void hkcdTreeQueries_unary_hknpCompressedMeshShape_3(const hkcdStaticMeshTreeBase::Section& section, hknpTreeStack_t& stack, hknpAabbWrapper_t& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
template <class OWNER, int MODE>
template <class TREE, class SUBTREE, class STACK, class QUERY>
void hkcdTreeQueries<STACKS, STACK_SIZE, FLAGS>::UnaryTrampoline<OWNER, MODE>::processSubTree(
    const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
{
    const SUBTREE* section = &subTree;
    hknpAabbQuery_t& aabbQuery = *query.m_query;
    if (aabbQuery.m_mask) {
        const hknpCompressedMeshShapeInternals::KeyMask* mask = aabbQuery.m_mask;
        const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
        const int bit = context.m_index;
        if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
            return;
    }
    const hknpCompressedMeshShapeTree* queryTree = aabbQuery.m_tree;
    const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
    if (index != aabbQuery.m_sectionIndex || aabbQuery.m_lastIndex != index) {
        aabbQuery.m_section = queryTree->m_sections.m_data + index;
        aabbQuery.m_lastIndex = index;
        aabbQuery.m_sectionIndex = index;
        const hkcdStaticMeshTreeBase::Section* sec = aabbQuery.m_section;
        aabbQuery.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
        aabbQuery.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
        aabbQuery.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
        aabbQuery.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
        aabbQuery.m_numShared = sec->m_sharedVertices & 0xff;
        aabbQuery.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
        aabbQuery.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
        {
          __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                    _mm_load_ss(&sec->m_codecParms[5]));
          aabbQuery.m_codecHigh = hi;
        }
        _mm_store_si128((__m128i*)&aabbQuery.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(aabbQuery.m_codecHigh), 4), 4));
        const uint16_t* indices = aabbQuery.m_sharedIndices;
        aabbQuery.m_sharedIndices = indices - (unsigned char)aabbQuery.m_section->m_sharedVertices;
    }
    hkcdTreeQueries_unary_hknpCompressedMeshShape_3(subTree, stack, query);
}

// src: PC_PDB_2019 0x1415bb530
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processSubTree<
    hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, hknpTreeStack_t, hknpAabbWrapper_t>(
    const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section& subTree, hknpTreeStack_t& stack,
    hknpAabbWrapper_t& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_4

// @f4 0x1415bb6d0
namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_5 {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        __declspec(align(16)) float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {
        const void* m_node;
    };
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct AabbOverlapsBase {
    float m_pad0[12];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

template <class RESULTS>
struct AabbOverlaps : AabbOverlapsBase {};
} // namespace hknpCompressedMeshShapeInternals

template <class T, class ALLOCATOR>
class hkArray;
struct hkContainerHeapAllocator;

namespace hkcdTreeQueriesStacks {
template <int N, class SLOT>
struct Dynamic {
    SLOT* m_data;
    int m_size;
    int m_capacityAndFlags;
    void* m_localMemory;
    int m_initialCapacity;
};
}

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct AabbOverlapsNoEarlyExitWrapper {
        QUERY* m_query;
    };

    // Enters a section of the outer tree: checks the query's shape key mask, points the query at the
    // section's data and runs the section-level traversal.
    template <class OWNER, int MODE>
    struct UnaryTrampoline {
        template <class TREE, class SUBTREE, class STACK, class QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
                                   const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicTreeQueries;
class hknpCollisionQueryCollector;
typedef hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector > hknpAabbQuery_t;
typedef hkcdDynamicTreeQueries::AabbOverlapsNoEarlyExitWrapper<hknpAabbQuery_t> hknpAabbWrapper_t;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hknpTreeStack_t;

// hkcdTreeQueries<...>::unary for this query: the traversal of one section's own tree.
void hkcdTreeQueries_unary_hknpCompressedMeshShape_4(const hkcdStaticMeshTreeBase::Section& section, hknpTreeStack_t& stack, hknpAabbWrapper_t& query);

template <template <int, class> class STACKS, int STACK_SIZE, int FLAGS>
template <class OWNER, int MODE>
template <class TREE, class SUBTREE, class STACK, class QUERY>
void hkcdTreeQueries<STACKS, STACK_SIZE, FLAGS>::UnaryTrampoline<OWNER, MODE>::processSubTree(
    const TREE& tree, const SUBTREE& subTree, STACK& stack, QUERY& query,
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context)
{
    const SUBTREE* section = &subTree;
    hknpAabbQuery_t& aabbQuery = *query.m_query;
    if (aabbQuery.m_mask) {
        const hknpCompressedMeshShapeInternals::KeyMask* mask = aabbQuery.m_mask;
        const long long wordBase = mask->m_owner->m_storage->m_wordBase << 3;
        const int bit = context.m_index;
        if (!((mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
            return;
    }
    const hknpCompressedMeshShapeTree* queryTree = aabbQuery.m_tree;
    const int32_t index = static_cast<int32_t>(section - queryTree->m_sections.m_data);
    if (index != aabbQuery.m_sectionIndex || aabbQuery.m_lastIndex != index) {
        aabbQuery.m_section = queryTree->m_sections.m_data + index;
        aabbQuery.m_lastIndex = index;
        aabbQuery.m_sectionIndex = index;
        const hkcdStaticMeshTreeBase::Section* sec = aabbQuery.m_section;
        aabbQuery.m_packedVertices = queryTree->m_packedVertices.m_data + sec->m_firstPackedVertex;
        aabbQuery.m_dataRunBase = queryTree->m_dataRunBase.m_data + (sec->m_page << 16);
        aabbQuery.m_sharedIndices = queryTree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
        aabbQuery.m_dataRuns = queryTree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
        aabbQuery.m_numShared = sec->m_sharedVertices & 0xff;
        aabbQuery.m_primitives = queryTree->m_primitives.m_data + (sec->m_primitives >> 8);
        aabbQuery.m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
        {
          __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                    _mm_load_ss(&sec->m_codecParms[5]));
          aabbQuery.m_codecHigh = hi;
        }
        _mm_store_si128((__m128i*)&aabbQuery.m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(aabbQuery.m_codecHigh), 4), 4));
        const uint16_t* indices = aabbQuery.m_sharedIndices;
        aabbQuery.m_sharedIndices = indices - (unsigned char)aabbQuery.m_section->m_sharedVertices;
    }
    hkcdTreeQueries_unary_hknpCompressedMeshShape_4(subTree, stack, query);
}

// src: PC_PDB_2019 0x1415bb6d0
template void hkcdDynamicTreeQueries::UnaryTrampoline<hkcdDynamicTreeQueries, 1>::processSubTree<
    hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, hknpTreeStack_t, hknpAabbWrapper_t>(
    const hknpCompressedMeshShapeTree& tree, const hkcdStaticMeshTreeBase::Section& subTree, hknpTreeStack_t& stack,
    hknpAabbWrapper_t& query, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& context);
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_5

// @f4 0x1415bb870
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_6 {
// src: PC_PDB_2019 0x1415bb870
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, ClosestFromAabbWrapper<GetClosestPointsToConvexQueryUnscaled>>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    struct GetClosestPointsToConvexQueryUnscaled
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct ClosestFromAabbWrapper
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hkcdDynamicQueries64::ClosestFromAabbWrapper<hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_6
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bba00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_7 {
// src: PC_PDB_2019 0x1415bba00
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, RayCastWrapperExternal<RayCastQuery<0>>>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    template <int N>
    struct RayCastQuery
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct RayCastWrapperExternal
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hkcdDynamicQueries64::RayCastWrapperExternal<hknpCompressedMeshShapeInternals::RayCastQuery<0>> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_7
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bbb90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_8 {
// src: PC_PDB_2019 0x1415bbb90
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, VisibilityWrapper<RayCastQuery<1>>>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    template <int N>
    struct RayCastQuery
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERY>
    struct VisibilityWrapper
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            return m_query->enterSubTree(subTree, leaf);
        }

        QUERY* m_query;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hkcdDynamicQueries64::VisibilityWrapper<hknpCompressedMeshShapeInternals::RayCastQuery<1>> QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_8
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bbd20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_9 {
// src: PC_PDB_2019 0x1415bbd20
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, GetClosestPointsToConvexQueryScaled>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    struct GetClosestPointsToConvexQueryScaled
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_9
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bbeb0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_10 {
// src: PC_PDB_2019 0x1415bbeb0
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, GetClosestPointsToHeightFieldQueryScaled0>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    struct GetClosestPointsToHeightFieldQueryScaled0
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled0 QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bc040
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_11 {
// src: PC_PDB_2019 0x1415bc040
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, GetClosestPointsToHeightFieldQueryScaled1>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    struct GetClosestPointsToHeightFieldQueryScaled1
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1 QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_11
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bc1d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_12 {
// src: PC_PDB_2019 0x1415bc1d0
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, GetClosestPointsToHeightFieldQueryScaled2>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    struct GetClosestPointsToHeightFieldQueryScaled2
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled2 QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_12
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bc360
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_13 {
// src: PC_PDB_2019 0x1415bc360
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, GetClosestPointsToHeightFieldQueryUnscaled>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    struct GetClosestPointsToHeightFieldQueryUnscaled
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryUnscaled QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_13
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bc4f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_14 {
// src: PC_PDB_2019 0x1415bc4f0
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<hkcdTreeQueries<Dynamic,64,0>,1>::processSubTree
//   <hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, Dynamic<64,Slot>, ShapeCastQueryScaled>
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: the mesh data (+0x58 is the section count the key mask offsets its section bits by).
struct hknpCompressedMeshShapeData
{
    hkUint8 m_pad0[0x58];
    int m_numSections;
};

// Private stand-in: only m_data (+0x60) is read here.
class hknpCompressedMeshShape
{
public:
    hkUint8 m_pad0[0x60];
    const hknpCompressedMeshShapeData* m_data;
};

// Private stand-in for the compressed mesh key mask: shape, then the bit words.
struct hknpCompressedMeshShapeKeyMask
{
    virtual ~hknpCompressedMeshShapeKeyMask();

    __forceinline bool isSectionEnabled(int sectionIndex) const
    {
        const hkUint32* words = m_words + (m_shape->m_data->m_numSections << 3);
        return (words[sectionIndex / 32] >> (sectionIndex % 32)) & 1;
    }

    const hknpCompressedMeshShape* m_shape;
    hkUint32* m_words;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache.
    struct ShapeCastQueryScaled
    {
        __forceinline bool enterSubTree(const hkcdStaticMeshTreeBase::Section& subTree, const hknpCompressedMeshShapeTree::NodeContext& leaf)
        {
            if (m_shapeKeyMask && !m_shapeKeyMask->isSectionEnabled(leaf.m_index))
            {
                return false;
            }
            const hknpCompressedMeshShapeTree* tree = m_tree;
            const int sectionIndex = int(&subTree - tree->m_sections.begin());
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                // m_section first, then the indices, then read it back: MSVC hoists the two int stores above it
                // and the section pointer is born in rcx and copied to rdx, as in the game.
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
            return true;
        }

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0x14];
        const hknpCompressedMeshShapeKeyMask* m_shapeKeyMask;
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename TREE, typename STACK_T, typename QUERY>
    static void unary(const TREE& tree, STACK_T& stack, QUERY& query);

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename SUBTREE, typename STACK_T, typename QUERY>
        static void processSubTree(const TREE& tree, const SUBTREE& subTree, STACK_T& stack, QUERY& query,
            const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot> hkcdDynamicStack64;
typedef hknpCompressedMeshShapeInternals::ShapeCastQueryScaled QueryT;

template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 1>::processSubTree<hknpCompressedMeshShapeTree,
    hkcdStaticMeshTreeBase::Section, hkcdDynamicStack64, QueryT>(const hknpCompressedMeshShapeTree& tree,
    const hkcdStaticMeshTreeBase::Section& subTree, hkcdDynamicStack64& stack, QueryT& query,
    const hknpCompressedMeshShapeTree::NodeContext& context)
{
    if (query.enterSubTree(subTree, context))
    {
        hkcdDynamicQueries64::unary(subTree, stack, query);
    }
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processSubTree_hknpCompressedMeshShape_14
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415bc680
namespace ns_hkcdTreeQueries_BinaryTrampoline_processSubTrees_hknpCompressedMeshShape {
namespace hkcdStaticTree {
struct Codec3Axis4;
struct Codec3Axis5 {
    unsigned char bounds[3], m_hiData, m_loData;
    hkUlong getData() const { return (m_hiData << 8) | hkUlong(m_loData); }
};
template <class Codec> struct DynamicStorage {
    hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
    hkAabb m_domain;
    struct NodeContext {
        char m_bounds[0x30];
        const Codec3Axis5* m_node;
    };
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    struct CodecParameters {
        hkVector4f offset, scale;
        void load(const float* p) {
            offset.load<4, HK_IO_NATIVE_ALIGNED>(p);
            scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
            scale.zeroComponent<3>();
        }
    };
    struct Primitive {
        unsigned char m_indices[4];
    };
    struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
        float m_codecParms[6];
        unsigned m_firstPackedVertex;
        struct SharedVertices {
            unsigned m_data;
        } m_sharedVertices;
        struct Primitives {
            unsigned m_data;
        } m_primitives;
        struct DataRuns {
            unsigned m_data;
        } m_dataRuns;
        unsigned char m_numPackedVertices, m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page, m_flags, m_layerData, m_unusedData;
    };
    int m_numPrimitiveKeys, m_bitsPerKey;
    unsigned m_maxKeyValue;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<unsigned short> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTreeBase {
    hkArray<unsigned> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<unsigned> m_primitiveDataRuns;
};

namespace hknpCompressedMeshShapeInternals {
struct Decoder {
    hkcdStaticMeshTreeBase::CodecParameters m_sharedParms, m_packedParms;
    const hknpCompressedMeshShapeTree* m_mesh;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const hkcdStaticMeshTreeBase::Primitive* m_primitives;
    const unsigned* m_packedVertices;
    const hkUint64* m_sharedVertices;
    const unsigned short* m_sharedVerticesIndex;
    const unsigned* m_primitiveDataRuns;
    int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
    __forceinline void setSection(const hkcdStaticMeshTreeBase::Section& section) {
        const hkcdStaticMeshTreeBase::Section* sections = m_mesh->m_sections.begin();
        const int index = static_cast<int>(&section - sections);
        if (index == m_sectionIndex && m_nodeSectionIndex == index)
            return;
        m_section = m_mesh->m_sections.begin() + index;
        m_sectionIndex = m_nodeSectionIndex = index;
        m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
        m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
        m_sharedVerticesIndex =
            m_mesh->m_sharedVerticesIndex.begin() + (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
        m_primitiveDataRuns =
            m_mesh->m_primitiveDataRuns.begin() + (hkUlong(m_section->m_dataRuns.m_data) >> 8);
        m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
        m_primitives = m_mesh->m_primitives.begin() + (hkUlong(m_section->m_primitives.m_data) >> 8);
        const float* parms = m_section->m_codecParms;
        m_packedParms.load(parms);
        m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices.m_data & 255);
    }
};
struct GetClosestPointsToMeshQueryScaled {
    Decoder m_decoders[2];
};
} // namespace hknpCompressedMeshShapeInternals
namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic;
}

template <template <int, class> class StackType, int Capacity, int Flags> struct hkcdTreeQueries {
    template <class TreeA, class TreeB> struct SlotPair;
    template <class Queries, int IsLeafA, int IsLeafB> struct BinaryTrampoline {
        template <class TreeA, class TreeB, class SubTreeA, class SubTreeB, class Stack, class Query>
        static void
        processSubTrees(bool self, const TreeA& treeA, const TreeB& treeB, const SubTreeA& a, const SubTreeB& b, Stack& stack, Query& query,
                      const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextA,
                      const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextB);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshTreeQueries;
typedef hkcdTreeQueriesStacks::Dynamic<
    64, MeshTreeQueries::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>>
    MeshPairStack;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryScaled ScaledMeshQuery;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext MeshNodeContext;
extern void hkcdTreeQueries_binary_hknpCompressedMeshShape(bool self, const hkcdStaticMeshTreeBase::Section& a,
                          const hkcdStaticMeshTreeBase::Section& b, MeshPairStack& stack,
                          ScaledMeshQuery& query, const void* startA, const void* startB);

// src: PC_PDB_2019 0x1415bc680
template <>
template <>
template <>
void MeshTreeQueries::BinaryTrampoline<MeshTreeQueries, 1, 1>::processSubTrees<
    hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section, hkcdStaticMeshTreeBase::Section, MeshPairStack, ScaledMeshQuery>(
    bool self, const hknpCompressedMeshShapeTree& treeA, const hknpCompressedMeshShapeTree& treeB,
    const hkcdStaticMeshTreeBase::Section& a, const hkcdStaticMeshTreeBase::Section& b,
    MeshPairStack& stack, ScaledMeshQuery& query, const MeshNodeContext& contextA,
    const MeshNodeContext& contextB) {
    query.m_decoders[0].setSection(a);
    query.m_decoders[1].setSection(b);
    hkcdTreeQueries_binary_hknpCompressedMeshShape(self, a, b, stack, query, 0, 0);
}
}   // namespace ns_hkcdTreeQueries_BinaryTrampoline_processSubTrees_hknpCompressedMeshShape

// @f4 0x1415bc910
namespace ns_hkcdTreeQueries_BinaryTrampoline_processSubTrees_hknpCompressedMeshShape_2 {
namespace hkcdStaticTree {
struct Codec3Axis4;
struct Codec3Axis5 {
    unsigned char bounds[3], m_hiData, m_loData;
    hkUlong getData() const { return (m_hiData << 8) | hkUlong(m_loData); }
};
template <class Codec> struct DynamicStorage {
    hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> struct Tree : Storage {
    hkAabb m_domain;
    struct NodeContext {
        char m_bounds[0x30];
        const Codec3Axis5* m_node;
    };
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
    struct CodecParameters {
        hkVector4f offset, scale;
        void load(const float* p) {
            offset.load<4, HK_IO_NATIVE_ALIGNED>(p);
            scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
            scale.zeroComponent<3>();
        }
    };
    struct Primitive {
        unsigned char m_indices[4];
    };
    struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
        float m_codecParms[6];
        unsigned m_firstPackedVertex;
        struct SharedVertices {
            unsigned m_data;
        } m_sharedVertices;
        struct Primitives {
            unsigned m_data;
        } m_primitives;
        struct DataRuns {
            unsigned m_data;
        } m_dataRuns;
        unsigned char m_numPackedVertices, m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page, m_flags, m_layerData, m_unusedData;
    };
    int m_numPrimitiveKeys, m_bitsPerKey;
    unsigned m_maxKeyValue;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<unsigned short> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTreeBase {
    hkArray<unsigned> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<unsigned> m_primitiveDataRuns;
};

namespace hknpCompressedMeshShapeInternals {
struct Decoder {
    hkcdStaticMeshTreeBase::CodecParameters m_sharedParms, m_packedParms;
    const hknpCompressedMeshShapeTree* m_mesh;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const hkcdStaticMeshTreeBase::Primitive* m_primitives;
    const unsigned* m_packedVertices;
    const hkUint64* m_sharedVertices;
    const unsigned short* m_sharedVerticesIndex;
    const unsigned* m_primitiveDataRuns;
    int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
    __forceinline void setSection(const hkcdStaticMeshTreeBase::Section& section) {
        const hkcdStaticMeshTreeBase::Section* sections = m_mesh->m_sections.begin();
        const int index = static_cast<int>(&section - sections);
        if (index == m_sectionIndex && m_nodeSectionIndex == index)
            return;
        m_section = m_mesh->m_sections.begin() + index;
        m_sectionIndex = m_nodeSectionIndex = index;
        m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
        m_sharedVertices = m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
        m_sharedVerticesIndex =
            m_mesh->m_sharedVerticesIndex.begin() + (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
        m_primitiveDataRuns =
            m_mesh->m_primitiveDataRuns.begin() + (hkUlong(m_section->m_dataRuns.m_data) >> 8);
        m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
        m_primitives = m_mesh->m_primitives.begin() + (hkUlong(m_section->m_primitives.m_data) >> 8);
        const float* parms = m_section->m_codecParms;
        m_packedParms.load(parms);
        m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices.m_data & 255);
    }
};
struct GetClosestPointsToMeshQueryUnscaled {
    Decoder m_decoders[2];
};
} // namespace hknpCompressedMeshShapeInternals
namespace hkcdTreeQueriesStacks {
template <int Capacity, class Slot> struct Dynamic;
}

template <template <int, class> class StackType, int Capacity, int Flags> struct hkcdTreeQueries {
    template <class TreeA, class TreeB> struct SlotPair;
    template <class Queries, int IsLeafA, int IsLeafB> struct BinaryTrampoline {
        template <class TreeA, class TreeB, class SubTreeA, class SubTreeB, class Stack, class Query>
        static void processSubTrees(bool self, const TreeA& treeA, const TreeB& treeB,
            const SubTreeA& subTreeA, const SubTreeB& subTreeB, Stack& stack, Query& query,
            const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextA,
            const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& contextB);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> MeshTreeQueries;
typedef hkcdTreeQueriesStacks::Dynamic<
    64, MeshTreeQueries::SlotPair<hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree>>
    MeshPairStack;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToMeshQueryUnscaled UnscaledMeshQuery;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext MeshNodeContext;
extern void hkcdTreeQueries_binary_hknpCompressedMeshShape_2(bool self, const hkcdStaticMeshTreeBase::Section& a,
                          const hkcdStaticMeshTreeBase::Section& b, MeshPairStack& stack,
                          UnscaledMeshQuery& query, const void* startA, const void* startB);

// src: PC_PDB_2019 0x1415bc910
template <>
template <>
template <>
void MeshTreeQueries::BinaryTrampoline<MeshTreeQueries, 1, 1>::processSubTrees<
    hknpCompressedMeshShapeTree, hknpCompressedMeshShapeTree, hkcdStaticMeshTreeBase::Section,
    hkcdStaticMeshTreeBase::Section, MeshPairStack, UnscaledMeshQuery>(
    bool self, const hknpCompressedMeshShapeTree& treeA, const hknpCompressedMeshShapeTree& treeB,
    const hkcdStaticMeshTreeBase::Section& subTreeA, const hkcdStaticMeshTreeBase::Section& subTreeB,
    MeshPairStack& stack, UnscaledMeshQuery& query, const MeshNodeContext& contextA,
    const MeshNodeContext& contextB) {
    query.m_decoders[0].setSection(subTreeA);
    query.m_decoders[1].setSection(subTreeB);
    hkcdTreeQueries_binary_hknpCompressedMeshShape_2(self, subTreeA, subTreeB, stack, query, 0, 0);
}
}   // namespace ns_hkcdTreeQueries_BinaryTrampoline_processSubTrees_hknpCompressedMeshShape_2

// @f4 0x1415bcba0
namespace ns_hkAlgorithm_quickSort_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x1415bcba0

// The comparison helper the mesh-tree sorting uses is a nested class of the tree template; it
// is only passed through here, so the type stays opaque.
struct DataSorter
{
    void* m_pTree;
};

// The recursive pass, which the shared headers do not declare.
void hkAlgorithm_quickSortRecursive_hknpCompressedMeshShape(int* pArr, int iLo, int iHi, DataSorter cmpLess);

// Sorts the array through the recursive pass when there is more than one element.
void hkAlgorithm_quickSort_hknpCompressedMeshShape(int* pArr, int iSize, DataSorter cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_hknpCompressedMeshShape(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_hknpCompressedMeshShape

// @f4 0x1415bcbe0
namespace ns_hkAlgorithm_quickSort_hknpCompressedMeshShape_2 {
// src: REASONED 0x1415bcbe0

template <typename T>
class less
{
};

struct HalfEdge;

void hkAlgorithm_quickSortRecursive_hknpCompressedMeshShape_2(void* array, int low, int high, less<HalfEdge> lessOp);

void quickSortHalfEdges(void* array, int size, less<HalfEdge> lessOp)
{
    if (size > 1)
        hkAlgorithm_quickSortRecursive_hknpCompressedMeshShape_2(array, 0, size - 1, lessOp);
}
}   // namespace ns_hkAlgorithm_quickSort_hknpCompressedMeshShape_2

// @f4 0x1415bcc20
namespace ns_hkAlgorithm_quickSort_hknpCompressedMeshShape_3 {
// src: PC_PDB_2019 0x1415bcc20

struct InternalEdgeSortingStruct;

namespace hkAlgorithm
{
template <typename T>
struct less
{
};
}

// The recursion step's instantiation is reached by its address.
void hkAlgorithm_quickSortRecursive_hknpCompressedMeshShape_3(InternalEdgeSortingStruct* pArr, int lo, int hi, hkAlgorithm::less<InternalEdgeSortingStruct> cmpLess);

void hkAlgorithm_quickSort_hknpCompressedMeshShape_2(InternalEdgeSortingStruct* pArr, int iSize, hkAlgorithm::less<InternalEdgeSortingStruct> cmpLess)
{
    if (iSize > 1)
    {
        hkAlgorithm_quickSortRecursive_hknpCompressedMeshShape_3(pArr, 0, iSize - 1, cmpLess);
    }
}
}   // namespace ns_hkAlgorithm_quickSort_hknpCompressedMeshShape_3

// @f4 0x1415bcc60
namespace ns_hkAlgorithm_quickSort_hknpCompressedMeshShape_4 {
// src: PC_PDB_2019 0x1415bcc60
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// One quad of the compressed mesh tree the sort orders.
struct Quad;

// The comparison functor the sort carries along.
struct Less
{
    unsigned char m_pad; // 0x00
};

// The engine's recursive sorter, called by its original address.
extern void hkAlgorithm_quickSortRecursive_hknpCompressedMeshShape_4(Quad* pArr, int lo, int hi, Less cmpLess);

// Sorts the array through the recursive sorter.
void hkAlgorithm_quickSort_hknpCompressedMeshShape_3(Quad* pArr, int iSize, Less cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_hknpCompressedMeshShape_4(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_hknpCompressedMeshShape_4

// @f4 0x1415bcd60
namespace ns_hkAlgorithm_quickSortRecursive_hknpCompressedMeshShape_2 {
// src: PDB 1.10.155

struct HalfEdge {
    int32_t a;
    int32_t b;
    uint32_t c;
};
struct LessHE {
    __forceinline bool operator()(const HalfEdge& a, const HalfEdge& b) const {
        return (a.a < b.a) || (a.a <= b.a && a.b < b.b);
    }
};

void quickSortRecursive(
    HalfEdge* pArr,
    int d,
    int h,
    LessHE cmpLess)
{
    int i, j;
    __declspec(align(16)) HalfEdge str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                HalfEdge& a = pArr[i];
                HalfEdge& b = pArr[j];
                __declspec(align(16)) HalfEdge t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hknpCompressedMeshShape_2

// @f4 0x1415ccb50
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_11 {
#define g_vectorfConstants g_vectorfConstants_2

extern const hkQuadFloat32 g_vectorfConstants_2[HK_QUADREAL_END];
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

class hknpHeightFieldShape
{
public:
    hkBool32 calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
};

template <typename T>
class hkLocalArray : public hkArrayBase<T>
{
public:
    __forceinline T& expandOne()
    {
        return hkArrayBase<T>::_expandOne(hkContainerHeapAllocator().get(this));
    }

    __forceinline void popBack()
    {
        hkArrayBase<T>::popBack();
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks
{
template <int STACKSIZE, typename T>
struct Dynamic
{
    hkLocalArray<T> m_stack;

    __forceinline int getSize() const
    {
        return m_stack.getSize();
    }

    __forceinline T& push()
    {
        return m_stack.expandOne();
    }

    __forceinline const T& pop()
    {
        const T& top = m_stack.back();
        m_stack.popBack();
        return top;
    }
};
}

namespace hkcdStaticTree
{
struct Codec3Axis4
{
    hkUint8 m_xyz[3];
    hkUint8 m_data;

    __forceinline hkBool32 isInternal() const
    {
        return m_data & 1;
    }

    __forceinline hkUint32 getLeftIndex(hkUint32 parentIndex) const
    {
        return parentIndex + 1;
    }

    __forceinline hkUint32 getRightIndex(hkUint32 parentIndex) const
    {
        return parentIndex + (m_data & 0xfe);
    }

    static __forceinline void unpack(const hkAabb& parent, const Codec3Axis4& left, const Codec3Axis4& right, hkAabb& leftOut, hkAabb& rightOut)
    {
        hkIntVector raw0;
        raw0.load<1>(reinterpret_cast<const hkUint32*>(&left));
        raw0.setSplit8To32(raw0);

        hkVector4f scale;
        scale.setSub(parent.m_max, parent.m_min);
        scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

        hkIntVector raw1;
        raw1.load<1>(reinterpret_cast<const hkUint32*>(&right));
        raw1.setSplit8To32(raw1);

        hkIntVector hi0, lo0, hi1, lo1;
        hi0.setShiftRight32<4>(raw0);
        lo0.setAnd(raw0, hkcdStaticTree_Codec3Axis_v_mask);
        hi1.setShiftRight32<4>(raw1);
        lo1.setAnd(raw1, hkcdStaticTree_Codec3Axis_v_mask);

        hkVector4f fMin0, fMax0, fMin1, fMax1;
        hi0.convertS32ToF32(fMin0);
        lo0.convertS32ToF32(fMax0);
        fMin0.mul(fMin0);
        fMax0.mul(fMax0);
        hi1.convertS32ToF32(fMin1);
        lo1.convertS32ToF32(fMax1);
        fMin1.mul(fMin1);
        fMax1.mul(fMax1);

        leftOut.m_min.setAddMul(parent.m_min, fMin0, scale);
        leftOut.m_max.setSubMul(parent.m_max, fMax0, scale);
        rightOut.m_min.setAddMul(parent.m_min, fMin1, scale);
        rightOut.m_max.setSubMul(parent.m_max, fMax1, scale);
    }
};

struct Codec3Axis5
{
    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint8 m_loData;
};

class DynamicStorage4
{
public:
    typedef Codec3Axis4 Codec;
    hkArray<Codec3Axis4> m_nodes;
};

class DynamicStorage5
{
public:
    typedef Codec3Axis5 Codec;
    hkArray<Codec3Axis5> m_nodes;
};

template <typename STORAGE>
struct Tree : public STORAGE
{
    typedef typename STORAGE::Codec Codec;

    struct Slot
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        hkAabb m_domain;
        hkPadSpu<int> m_nodeIndex;
    };

    struct NodeContext : public Slot
    {
        const Codec* m_node;
    };

    hkAabb m_domain;

    __forceinline hkBool32 isEmpty() const
    {
        return this->m_nodes.getSize() == 0;
    }

    __forceinline void initRootContext(NodeContext& context) const
    {
        context.m_domain = m_domain;
        context.m_nodeIndex = 0;
        context.m_node = this->m_nodes.begin();
    }

    __forceinline hkBool32 isInternal(const NodeContext& context) const
    {
        return context.m_node->isInternal();
    }

    __forceinline void fetchChildren(const NodeContext& context, NodeContext children[2]) const
    {
        const int leftIndex = static_cast<int>(context.m_node->getLeftIndex(static_cast<hkUint32>(context.m_nodeIndex)));
        const int rightIndex = static_cast<int>(context.m_node->getRightIndex(static_cast<hkUint32>(context.m_nodeIndex)));
        children[0].m_nodeIndex = leftIndex;
        children[1].m_nodeIndex = rightIndex;
        const Codec* leftNode = &this->m_nodes[leftIndex];
        const Codec* rightNode = &this->m_nodes[rightIndex];
        children[0].m_node = leftNode;
        children[1].m_node = rightNode;

        Codec::unpack(context.m_domain, *leftNode, *rightNode, children[0].m_domain, children[1].m_domain);
    }

    template <typename OTHER_SLOT>
    __forceinline void setSlotFromContext(const NodeContext& context, OTHER_SLOT& slot) const
    {
        slot.m_domain = context.m_domain;
        slot.m_nodeIndex = context.m_nodeIndex;
    }

    template <typename OTHER_SLOT>
    __forceinline void setContextFromSlot(const OTHER_SLOT& slot, NodeContext& context) const
    {
        context.m_nodeIndex = slot.m_nodeIndex;
        context.m_node = &this->m_nodes[slot.m_nodeIndex];
        context.m_domain = slot.m_domain;
    }
};
}

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        unsigned int m_sharedVertices;
        unsigned int m_primitives;
        unsigned int m_dataRuns;
        unsigned char m_numPackedVertices;
        unsigned char m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page;
        unsigned char m_flags;
        unsigned char m_layerData;
        unsigned char m_unusedData;
    };
};

namespace hknpCompressedMeshShapeInternals
{
struct HeightFieldCollectorState
{
    hkUint8 m_pad00[0x10];
    hkSimdFloat32 m_earlyOutDistance;
};

struct GetClosestPointsToHeightFieldQueryBase
{
    hkUint8 m_pad00[0xb0];
    const hknpHeightFieldShape* m_heightFieldShape;
    hkUint8 m_padB8[0x28];
    const HeightFieldCollectorState* m_collector;
    hkUint8 m_padE8[0xbc];
    int m_first;
    hkUint8 m_pad1A8[0x08];

    template <typename NODE_CONTEXT>
    hkUint32 processLeaf(const NODE_CONTEXT& context);
};

struct GetClosestPointsToHeightFieldQueryScaled1 : public GetClosestPointsToHeightFieldQueryBase
{
    hkTransformf m_targetToQueryWithScale;

    __forceinline hkBool32 processNode(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context)
    {
        hkSimdFloat32 maxDistanceSquared;
        maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutDistance);
        maxDistanceSquared.mul(maxDistanceSquared);

        hkSimdFloat32 distanceSquared;
        hkAabb transformedAabb;
        hkAabbUtil::calcAabb(m_targetToQueryWithScale, context.m_domain, transformedAabb);

        return m_heightFieldShape->calcClosestDistanceSquaredLowerEstimate(transformedAabb, maxDistanceSquared, &distanceSquared);
    }

    __forceinline hkUint32 processNode(
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& left,
        const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& right)
    {
        hkSimdFloat32 maxDistanceSquared;
        maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutDistance);
        maxDistanceSquared.mul(maxDistanceSquared);

        hkSimdFloat32 distance0;
        hkSimdFloat32 distance1;
        hkAabb aabb0;
        hkAabb aabb1;
        hkAabbUtil::calcAabb(m_targetToQueryWithScale, left.m_domain, aabb0);
        hkAabbUtil::calcAabb(m_targetToQueryWithScale, right.m_domain, aabb1);

        const bool hit0 = m_heightFieldShape->calcClosestDistanceSquaredLowerEstimate(aabb0, maxDistanceSquared, &distance0) != 0;
        const bool hit1 = m_heightFieldShape->calcClosestDistanceSquaredLowerEstimate(aabb1, maxDistanceSquared, &distance1) != 0;

        const hkUint32 mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
        if (mask == 3)
        {
            m_first = distance1.isLess(distance0) ? 1 : 0;
        }
        return mask;
    }

    __forceinline int getFirst() const
    {
        return m_first;
    }
};
}

template <template <int, typename> class STACK, int STACKSIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <int F>
    struct ProcessRootHelper
    {
        template <typename QUERY, typename NODE_CONTEXT>
        static __forceinline hkBool32 call(QUERY& query, const NODE_CONTEXT& context)
        {
            return query.processNode(context);
        }
    };

    template <typename TREE, typename STACK_INSTANCE, typename QUERY>
    static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
    {
        if (tree.isEmpty())
        {
            return;
        }

        typename TREE::NodeContext context;
        tree.initRootContext(context);
        const int stackBase = stackInstance.getSize();

        if (!ProcessRootHelper<FLAGS>::call(query, context))
        {
            return;
        }

        typename TREE::NodeContext children[2];
        for (;;)
        {
            if (tree.isInternal(context))
            {
                tree.fetchChildren(context, children);

                switch (query.processNode(children[0], children[1]))
                {
                case 0:
                    if (stackInstance.getSize() <= stackBase)
                    {
                        return;
                    }
                    tree.setContextFromSlot(stackInstance.pop(), context);
                    continue;
                case 1:
                    context = children[0];
                    continue;
                case 2:
                    context = children[1];
                    continue;
                case 3:
                    {
                        const int first = query.getFirst();
                        tree.setSlotFromContext(children[1 - first], stackInstance.push());
                        context = children[first];
                        continue;
                    }
                }
            }
            else
            {
                query.processLeaf(context);
            }

            if (stackInstance.getSize() <= stackBase)
            {
                break;
            }
            tree.setContextFromSlot(stackInstance.pop(), context);
        }
    }
};

// src: PC_PDB_2019 0x1415ccb50
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdStaticMeshTreeBase::Section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1>(
    const hkcdStaticMeshTreeBase::Section& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stackInstance,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1& query);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_11
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1415ccf50
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_12 {
// Closest points from a mesh tree section to a height field: a depth first walk of the section's node tree
// (Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Compressed/hknpCompressedMeshShape.cpp)
#define g_vectorfConstants g_vectorfConstants_2

extern const hkQuadFloat32 g_vectorfConstants_2[HK_QUADREAL_END];
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;

// Computes the world space box of a box under a transform
namespace hkAabbUtil
{
void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

// A height field.  src: PC_PDB_2019 (declaration of the call made here)
class hknpHeightFieldShape
{
public:
    // Squared distance of the closest point of the field to a box, not more than maxDistanceSquared
    hkBool32 calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf& heightfieldToWorld, const hkTransformf& worldToHeightfield, const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
};

// An array that starts in memory owned by the array itself and moves to the heap when it grows past it
template <typename T>
class hkLocalArray : public hkArrayBase<T>
{
public:
    __forceinline T& expandOne()
    {
        return hkArrayBase<T>::_expandOne(hkContainerHeapAllocator().get(this));
    }

    __forceinline void popBack()
    {
        hkArrayBase<T>::popBack();
    }

    T* m_localMemory;
    int m_initialCapacity;
};

namespace hkcdTreeQueriesStacks
{
// The traversal stack: an array of slots that grows and shrinks at its end
template <int STACKSIZE, typename T>
struct Dynamic
{
    hkLocalArray<T> m_stack;

    __forceinline int getSize() const
    {
        return m_stack.getSize();
    }

    __forceinline T& push()
    {
        return m_stack.expandOne();
    }

    __forceinline const T& pop()
    {
        const T& top = m_stack.back();
        m_stack.popBack();
        return top;
    }
};
}

namespace hkcdStaticTree
{
// A node of a tree with 4 bit coordinates: three split coordinates and the offset of the right child
struct Codec3Axis4
{
    hkUint8 m_xyz[3];
    hkUint8 m_data;

    __forceinline hkBool32 isInternal() const
    {
        return m_data & 1;
    }

    __forceinline hkUint32 getLeftIndex(hkUint32 parentIndex) const
    {
        return parentIndex + 1;
    }

    __forceinline hkUint32 getRightIndex(hkUint32 parentIndex) const
    {
        return parentIndex + (m_data & 0xfe);
    }

    // The boxes of both children of a parent box
    static __forceinline void unpack(const hkAabb& parent, const Codec3Axis4& left, const Codec3Axis4& right, hkAabb& leftOut, hkAabb& rightOut)
    {
        hkIntVector raw0;
        raw0.load<1>(reinterpret_cast<const hkUint32*>(&left));
        raw0.setSplit8To32(raw0);

        hkVector4f scale;
        scale.setSub(parent.m_max, parent.m_min);
        scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

        hkIntVector raw1;
        raw1.load<1>(reinterpret_cast<const hkUint32*>(&right));
        raw1.setSplit8To32(raw1);

        hkIntVector hi0, lo0, hi1, lo1;
        hi0.setShiftRight32<4>(raw0);
        lo0.setAnd(raw0, hkcdStaticTree_Codec3Axis_v_mask);
        hi1.setShiftRight32<4>(raw1);
        lo1.setAnd(raw1, hkcdStaticTree_Codec3Axis_v_mask);

        hkVector4f fMin0, fMax0, fMin1, fMax1;
        hi0.convertS32ToF32(fMin0);
        lo0.convertS32ToF32(fMax0);
        fMin0.mul(fMin0);
        fMax0.mul(fMax0);
        hi1.convertS32ToF32(fMin1);
        lo1.convertS32ToF32(fMax1);
        fMin1.mul(fMin1);
        fMax1.mul(fMax1);

        leftOut.m_min.setAddMul(parent.m_min, fMin0, scale);
        leftOut.m_max.setSubMul(parent.m_max, fMax0, scale);
        rightOut.m_min.setAddMul(parent.m_min, fMin1, scale);
        rightOut.m_max.setSubMul(parent.m_max, fMax1, scale);
    }
};

// The node of a tree with 5 bit coordinates (not decoded here)
struct Codec3Axis5
{
    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint8 m_loData;
};

// The nodes of a tree with 4 bit coordinates
class DynamicStorage4
{
public:
    typedef Codec3Axis4 Codec;
    hkArray<Codec3Axis4> m_nodes;
};

// The nodes of a tree with 5 bit coordinates
class DynamicStorage5
{
public:
    typedef Codec3Axis5 Codec;
    hkArray<Codec3Axis5> m_nodes;
};

// A box tree: a root box and the nodes that split it
template <typename STORAGE>
struct Tree : public STORAGE
{
    typedef typename STORAGE::Codec Codec;

    struct Slot
    {
        // Tells the array helpers that a slot is plain data, as the Havok headers do for their plain data types
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        hkAabb m_domain;
        hkPadSpu<int> m_nodeIndex;
    };

    // A slot together with the node it was made from
    struct NodeContext : public Slot
    {
        const Codec* m_node;
    };

    hkAabb m_domain;

    __forceinline hkBool32 isEmpty() const
    {
        return this->m_nodes.getSize() == 0;
    }

    __forceinline void initRootContext(NodeContext& context) const
    {
        context.m_domain = m_domain;
        context.m_nodeIndex = 0;
        context.m_node = this->m_nodes.begin();
    }

    __forceinline hkBool32 isInternal(const NodeContext& context) const
    {
        return context.m_node->isInternal();
    }

    // Makes the contexts of both children of an inner node
    __forceinline void fetchChildren(const NodeContext& context, NodeContext children[2]) const
    {
        const int leftIndex = static_cast<int>(context.m_node->getLeftIndex(static_cast<hkUint32>(context.m_nodeIndex)));
        const int rightIndex = static_cast<int>(context.m_node->getRightIndex(static_cast<hkUint32>(context.m_nodeIndex)));
        children[0].m_nodeIndex = leftIndex;
        children[1].m_nodeIndex = rightIndex;
        const Codec* leftNode = &this->m_nodes[leftIndex];
        const Codec* rightNode = &this->m_nodes[rightIndex];
        children[0].m_node = leftNode;
        children[1].m_node = rightNode;

        Codec::unpack(context.m_domain, *leftNode, *rightNode, children[0].m_domain, children[1].m_domain);
    }

    template <typename OTHER_SLOT>
    __forceinline void setSlotFromContext(const NodeContext& context, OTHER_SLOT& slot) const
    {
        slot.m_domain = context.m_domain;
        slot.m_nodeIndex = context.m_nodeIndex;
    }

    template <typename OTHER_SLOT>
    __forceinline void setContextFromSlot(const OTHER_SLOT& slot, NodeContext& context) const
    {
        context.m_nodeIndex = slot.m_nodeIndex;
        context.m_node = &this->m_nodes[slot.m_nodeIndex];
        context.m_domain = slot.m_domain;
    }
};
}

struct hkcdStaticMeshTreeBase
{
    // One part of a mesh: its box tree and where its data starts
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        unsigned int m_sharedVertices;
        unsigned int m_primitives;
        unsigned int m_dataRuns;
        unsigned char m_numPackedVertices;
        unsigned char m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page;
        unsigned char m_flags;
        unsigned char m_layerData;
        unsigned char m_unusedData;
    };
};

namespace hknpCompressedMeshShapeInternals
{
// What the height field collector has found so far
struct HeightFieldCollectorState
{
    void* unk0;   // 0x0
    void* unk8;   // 0x8
    hkSimdFloat32 m_earlyOutDistance;   // 0x10
};

// The part of the height field query every scaling variant shares
struct GetClosestPointsToHeightFieldQueryBase
{
    void* unk0;   // 0x0
    void* unk8;   // 0x8
    void* unk10;   // 0x10
    void* unk18;   // 0x18
    void* unk20;   // 0x20
    void* unk28;   // 0x28
    void* unk30;   // 0x30
    void* unk38;   // 0x38
    void* unk40;   // 0x40
    void* unk48;   // 0x48
    void* unk50;   // 0x50
    void* unk58;   // 0x58
    void* unk60;   // 0x60
    void* unk68;   // 0x68
    void* unk70;   // 0x70
    void* unk78;   // 0x78
    void* unk80;   // 0x80
    void* unk88;   // 0x88
    void* unk90;   // 0x90
    void* unk98;   // 0x98
    void* unkA0;   // 0xa0
    void* unkA8;   // 0xa8
    const hknpHeightFieldShape* m_heightFieldShape;   // 0xb0
    void* unkB8;   // 0xb8
    void* unkC0;   // 0xc0
    void* unkC8;   // 0xc8
    void* unkD0;   // 0xd0
    void* unkD8;   // 0xd8
    const HeightFieldCollectorState* m_collector;   // 0xe0
    unsigned int unkE8;   // 0xe8
    unsigned int unkEC;   // 0xec
    unsigned int unkF0;   // 0xf0
    unsigned int unkF4;   // 0xf4
    unsigned int unkF8;   // 0xf8
    unsigned int unkFC;   // 0xfc
    unsigned int unk100;   // 0x100
    unsigned int unk104;   // 0x104
    unsigned int unk108;   // 0x108
    unsigned int unk10C;   // 0x10c
    unsigned int unk110;   // 0x110
    unsigned int unk114;   // 0x114
    unsigned int unk118;   // 0x118
    unsigned int unk11C;   // 0x11c
    unsigned int unk120;   // 0x120
    unsigned int unk124;   // 0x124
    unsigned int unk128;   // 0x128
    unsigned int unk12C;   // 0x12c
    unsigned int unk130;   // 0x130
    unsigned int unk134;   // 0x134
    unsigned int unk138;   // 0x138
    unsigned int unk13C;   // 0x13c
    unsigned int unk140;   // 0x140
    unsigned int unk144;   // 0x144
    unsigned int unk148;   // 0x148
    unsigned int unk14C;   // 0x14c
    unsigned int unk150;   // 0x150
    unsigned int unk154;   // 0x154
    unsigned int unk158;   // 0x158
    unsigned int unk15C;   // 0x15c
    unsigned int unk160;   // 0x160
    unsigned int unk164;   // 0x164
    unsigned int unk168;   // 0x168
    unsigned int unk16C;   // 0x16c
    unsigned int unk170;   // 0x170
    unsigned int unk174;   // 0x174
    unsigned int unk178;   // 0x178
    unsigned int unk17C;   // 0x17c
    unsigned int unk180;   // 0x180
    unsigned int unk184;   // 0x184
    unsigned int unk188;   // 0x188
    unsigned int unk18C;   // 0x18c
    unsigned int unk190;   // 0x190
    unsigned int unk194;   // 0x194
    unsigned int unk198;   // 0x198
    unsigned int unk19C;   // 0x19c
    unsigned int unk1A0;   // 0x1a0
    int m_first;   // 0x1a4
    void* unk1A8;   // 0x1a8

    template <typename NODE_CONTEXT>
    hkUint32 processLeaf(const NODE_CONTEXT& context);
};

// The query of a mesh in the field's space; the mesh is scaled by the transforms
struct GetClosestPointsToHeightFieldQueryScaled2 : public GetClosestPointsToHeightFieldQueryBase
{
    hkTransformf m_heightfieldToWorld;   // 0x1b0
    hkTransformf m_worldToHeightfield;   // 0x1f0
    hkTransformf m_targetToWorldWithScale;   // 0x230

    // Transforms the box of each node into the field's space and asks the field for the squared
    // distance of each one; the bits of the result tell which nodes are close enough
    template <typename NODE_CONTEXT>
    __forceinline hkUint32 processNodes(int numNodes, const NODE_CONTEXT* nodes, hkSimdFloat32* distancesSquared) const
    {
        hkSimdFloat32 maxDistanceSquared;
        maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutDistance);
        maxDistanceSquared.mul(maxDistanceSquared);

        hkUint32 hits = 0;
        for (int i = 0; i < numNodes; ++i)
        {
            hkAabb transformedAabb;
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, nodes[i].m_domain, transformedAabb);
            hits |= m_heightFieldShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, transformedAabb, maxDistanceSquared, &distancesSquared[i]);
        }
        return hits;
    }

    // Asks for one node
    template <typename TREE, typename NODE_CONTEXT>
    __forceinline hkUint32 processNode(const NODE_CONTEXT& context) const
    {
        hkSimdFloat32 distanceSquared;
        return processNodes(1, &context, &distanceSquared);
    }

    // Asks for both children of a node and remembers which of the two is the closer one
    template <typename TREE, typename NODE_CONTEXT>
    __forceinline int processChildren(const NODE_CONTEXT* children)
    {
        hkSimdFloat32 maxDistanceSquared;
        maxDistanceSquared.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutDistance);
        maxDistanceSquared.mul(maxDistanceSquared);

        hkSimdFloat32 distance0;
        hkSimdFloat32 distance1;
        hkAabb aabb0;
        hkAabb aabb1;
        hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_domain, aabb0);
        hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_domain, aabb1);

        const bool hit0 = m_heightFieldShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb0, maxDistanceSquared, &distance0) != 0;
        const bool hit1 = m_heightFieldShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb1, maxDistanceSquared, &distance1) != 0;

        const int mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
        if (mask == 3)
        {
            m_first = distance1.isLess(distance0) ? 1 : 0;
        }
        return mask;
    }

    // The child to descend into first
    __forceinline int getFirst() const
    {
        return m_first;
    }
};
}

// Traversals of box trees
template <template <int, typename> class STACK, int STACKSIZE, int FLAGS>
struct hkcdTreeQueries
{
    // Asks the query for both children of a node
    template <typename QUERY, typename TREE>
    struct IfProcessChildren
    {
        template <typename NODE_CONTEXT>
        static __forceinline int call(QUERY& query, const NODE_CONTEXT* children)
        {
            return query.template processChildren<TREE>(children);
        }
    };

    // Visits every node of the tree whose box is close enough, closer children first
    template <typename TREE, typename STACK_INSTANCE, typename QUERY>
    static void unary(const TREE& tree, STACK_INSTANCE& stackInstance, QUERY& query)
    {
        if (tree.isEmpty())
        {
            return;
        }

        typename TREE::NodeContext context;
        tree.initRootContext(context);
        const int stackBase = stackInstance.getSize();

        if (!query.template processNode<TREE>(context))
        {
            return;
        }

        typename TREE::NodeContext children[2];
        for (;;)
        {
            if (tree.isInternal(context))
            {
                tree.fetchChildren(context, children);

                switch (IfProcessChildren<QUERY, TREE>::call(query, children))
                {
                case 0:
                    goto popNode;
                case 1:
                    context = children[0];
                    continue;
                case 2:
                    context = children[1];
                    continue;
                case 3:
                    {
                        const int first = query.getFirst();
                        tree.setSlotFromContext(children[1 - first], stackInstance.push());
                        context = children[first];
                        continue;
                    }
                }
            }
            else
            {
                query.processLeaf(context);
            }

        popNode:
            if (stackInstance.getSize() <= stackBase)
            {
                break;
            }
            tree.setContextFromSlot(stackInstance.pop(), context);
        }
    }
};

// src: PC_PDB_2019 0x1415ccf50
template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdStaticMeshTreeBase::Section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled2>(
    const hkcdStaticMeshTreeBase::Section& tree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>& stackInstance,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled2& query);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_12
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1415d5050
namespace ns_hkcdTreeQueriesStacks_Dynamic_ctor_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x1415d5050

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct LifoAlloc {
    uint8_t pad00[0x10];
    int32_t m_elemCap;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(LifoAlloc* alloc, int32_t size);

struct Elem {
    uint8_t data[0x60];
};

struct hkLocalArray {
    Elem* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem* m_localMemory;
    int32_t m_initialCapacity;
};

hkLocalArray* hkcdTreeQueriesStacks_Dynamic_ctor_hknpCompressedMeshShape(hkLocalArray* self, int32_t capacity) {
    int32_t cap = (capacity > 0x40) ? capacity : 0x40;
    self->m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
    self->m_data = nullptr;
    self->m_size = 0;
    self->m_initialCapacity = cap;
    Elem* mem = nullptr;
    if (cap != 0) {
        auto* alloc = static_cast<LifoAlloc*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t bytes = (cap * 0x60 + 0x7f) & ~0x7f;
        uint8_t* cur = alloc->m_cur;
        uint8_t* nxt = cur + static_cast<int64_t>(bytes);
        if (bytes <= alloc->m_elemCap && nxt <= alloc->m_end) {
            alloc->m_cur = nxt;
            mem = reinterpret_cast<Elem*>(cur);
        } else {
            mem = static_cast<Elem*>(hkLifoAllocator_allocateFromNewSlab(alloc, bytes));
        }
    }
    self->m_data = mem;
    self->m_localMemory = mem;
    self->m_capacityAndFlags = cap | static_cast<int32_t>(0x80000000u);
    return self;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_ctor_hknpCompressedMeshShape

// @f4 0x1415d50e0
namespace ns_hkcdTreeQueriesStacks_Dynamic_ctor_hknpCompressedMeshShape_2 {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    friend struct hkcdTreeQueriesStacks;
};


template <class T>
struct hkLocalArray
{
    T* m_data;                      // 0x00
    int m_size;                     // 0x08
    int m_capacityAndFlags;         // 0x0c
    T* m_localMemory;               // 0x10
    int m_initialCapacity;          // 0x18
};

namespace hkcdStaticTree
{
    class DynamicStorage5;

    template <class S>
    struct Tree
    {
        struct Slot { char data[0x30]; };
    };
}

struct hkcdTreeQueriesStacks
{
    template <int N, class Slot>
    struct Dynamic
    {
        Dynamic(int reserve);

        hkLocalArray<Slot> m_stack;
    };
};

// src: PC_PDB_2019 0x1415d50e0
template <>
hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>::Dynamic(int reserve)
{
    int capacity = reserve > 64 ? reserve : 64;
    m_stack.m_capacityAndFlags = 0x80000000;
    m_stack.m_initialCapacity = capacity;
    m_stack.m_data = 0;
    m_stack.m_size = 0;
    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (capacity * 48 + 127) & ~127;
        char* p = allocator->cur;
        char* next = p + bytes;
        if (bytes > allocator->slabSize || next > allocator->end)
            memory = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->cur = next;
            memory = p;
        }
    }
    m_stack.m_data = (hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot*)memory;
    m_stack.m_localMemory = (hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot*)memory;
    m_stack.m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace ns_hkcdTreeQueriesStacks_Dynamic_ctor_hknpCompressedMeshShape_2

// @f4 0x1415d5570
namespace ns_hkArray_ctor_int_hknpCompressedMeshShape {
// A fixed-capacity Havok array: elements are stored inline and m_size follows them.
template <typename T, int N>
struct hkFixedInplaceArray
{
    T m_data[N];
    int m_size;

    hkFixedInplaceArray() : m_size(0) {}
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun {};

template <typename Config, typename DataRun>
struct hkcdStaticMeshTree
{
    struct RootToSectionData  // src: PDB 1.10.155
    {
        hkAabb m_aabb;
        hkFixedInplaceArray<unsigned __int64, 128> m_data;
        hkFixedInplaceArray<unsigned __int64, 128> m_leaves;

        RootToSectionData() : m_data(), m_leaves() {}
    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>,
                           hknpCompressedMeshShapeTreeDataRun>::RootToSectionData RootToSectionData;

typedef hkArray<RootToSectionData, hkContainerHeapAllocator> RootToSectionArray;

struct RootArrayImpl : RootToSectionArray
{
    RootArrayImpl* hkArray_ctor_hknpCompressedMeshShape(int n);
};

RootArrayImpl* RootArrayImpl::hkArray_ctor_hknpCompressedMeshShape(int n)
{
    m_data = 0;
    m_size = 0;
    m_capacityAndFlags = hkArrayBase<RootToSectionData>::DONT_DEALLOCATE_FLAG;

    hkMemoryAllocator& a = hkContainerHeapAllocator().get(this);
    const int size = n;
    RootToSectionData* p = n ? a._bufAlloc<RootToSectionData>(n) : 0;
    int cap = n ? n : hkArrayBase<RootToSectionData>::DONT_DEALLOCATE_FLAG;
    hkArrayBase<RootToSectionData>::_setDataUnchecked(p, size, cap);
    hkArrayUtil::construct(p, size, hkTrait::IsPodType<RootToSectionData>::type());
    return this;
}
}   // namespace ns_hkArray_ctor_int_hknpCompressedMeshShape

// @f4 0x1415d5bc0
namespace ns_hkLocalArray_ctor_hknpCompressedMeshShape {
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* lifo, int32_t alignedBytes);

struct hkLifoAllocator {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkLocalArray {
    uint64_t* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    uint64_t* m_localMemory;
    int32_t m_initialCapacity;

    hkLocalArray(int32_t capacity);
};

// Constructs a Havok LIFO-backed local array with the requested initial capacity.
// src: PC_PDB_2019 0x1415d5bc0
hkLocalArray::hkLocalArray(int32_t capacity)
    : m_data(nullptr)
    , m_size(0)
    , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
    , m_initialCapacity(capacity)
{
    uint64_t* mem = nullptr;
    if (capacity != 0) {
        hkLifoAllocator* lifo = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(uint64_t))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<uint64_t*>(cur);
        } else {
            mem = static_cast<uint64_t*>(hkLifoAllocator_allocateFromNewSlab(lifo, alignedBytes));
        }
    }
    m_data = mem;
    m_localMemory = mem;
    m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkLocalArray_ctor_hknpCompressedMeshShape

// @f4 0x1415d5c50
namespace ns_hkLocalArray_ctor_hknpCompressedMeshShape_2 {
extern unsigned hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

class hkLifoAllocator
{
public:
    char pad00[0x10];
    int slabSize;           // 0x10
    char* cur;              // 0x18
    char* end;              // 0x20

protected:
    void* allocateFromNewSlab(int size);

    friend struct hkLocalArraySlotPair;
};

struct SlotPair { char data[0x60]; };

struct hkLocalArraySlotPair
{
    hkLocalArraySlotPair(int capacity);

    SlotPair* m_data;           // 0x00
    int m_size;                             // 0x08
    int m_capacityAndFlags;                 // 0x0c
    SlotPair* m_localMemory;    // 0x10
    int m_initialCapacity;                  // 0x18
};

// src: PC_PDB_2019 0x1415d5c50
hkLocalArraySlotPair::hkLocalArraySlotPair(int capacity)
{
    m_capacityAndFlags = 0x80000000;
    m_initialCapacity = capacity;
    m_data = 0;
    m_size = 0;
    void* memory = 0;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = (capacity * (int)sizeof(SlotPair) + 127) & ~127;
        char* p = allocator->cur;
        char* next = p + bytes;
        if (bytes > allocator->slabSize || next > allocator->end)
            memory = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->cur = next;
            memory = p;
        }
    }
    m_data = (SlotPair*)memory;
    m_localMemory = (SlotPair*)memory;
    m_capacityAndFlags = capacity | 0x80000000;
}
}   // namespace ns_hkLocalArray_ctor_hknpCompressedMeshShape_2

// @f4 0x1415d5cd0
namespace ns_hkLocalArray_ctor_hknpCompressedMeshShape_3 {
extern "C" unsigned int hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned int);

struct LocalArray;

struct hkLifoAllocator
{
    uint8_t pad0[0x10];
    int m_slabSize;
    uint8_t pad14[4];
    char* m_top;
    char* m_end;

    friend LocalArray* hkLocalArray_ctor_hknpCompressedMeshShape(LocalArray* self, int capacity);
protected:
    void* allocateFromNewSlab(int size);
};

struct LocalArray
{
    void* m_data;
    int m_size;
    int m_capacity;
    void* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x1415d5cd0
LocalArray* hkLocalArray_ctor_hknpCompressedMeshShape(LocalArray* self, int capacity)
{
    self->m_capacity = (int)0x80000000;
    self->m_initialCapacity = capacity;
    self->m_data = nullptr;
    self->m_size = 0;

    void* result = nullptr;
    if (capacity != 0)
    {
        hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        int bytes = ((capacity * 3) << 4) + 0x7f;
        bytes &= ~0x7f;
        char* top = allocator->m_top;
        char* newTop = top + bytes;
        if (bytes > allocator->m_slabSize || newTop > allocator->m_end)
            result = allocator->allocateFromNewSlab(bytes);
        else
        {
            allocator->m_top = newTop;
            result = top;
        }
    }
    self->m_data = result;
    self->m_localMemory = result;
    self->m_capacity = capacity | (int)0x80000000;
    return self;
}
}   // namespace ns_hkLocalArray_ctor_hknpCompressedMeshShape_3

// @f4 0x1415df270
namespace ns_hkcdSimdTree_clear {
struct hkcdSimdTree : public hkBaseObject
{
    struct Node
    {
        void clear()
        {
            m_lx = hkVector4f::getConstant<HK_QUADREAL_MAX>();
            m_ly = hkVector4f::getConstant<HK_QUADREAL_MAX>();
            m_lz = hkVector4f::getConstant<HK_QUADREAL_MAX>();
            m_hx = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
            m_hy = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
            m_hz = hkVector4f::getConstant<HK_QUADREAL_MINUS_MAX>();
            m_data[0] = m_data[1] = m_data[2] = m_data[3] = 0;
        }

        hkVector4f m_lx;
        hkVector4f m_hx;
        hkVector4f m_ly;
        hkVector4f m_hy;
        hkVector4f m_lz;
        hkVector4f m_hz;
        hkUint32 m_data[4];
    };

    void clear();

    hkArray<Node, hkContainerHeapAllocator> m_nodes;
};

// src: PC_PDB_2019 0x1415df270
void hkcdSimdTree::clear()
{
    m_nodes.setSize(2);
    m_nodes[0].clear();
    m_nodes[1].clear();
}
}   // namespace ns_hkcdSimdTree_clear

// @f4 0x1415df370
namespace ns_hkArray_short_hkContainerTempAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1415df370
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;
extern hkContainerTempAllocator hkContainerTempAllocator_s_alloc;


template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1415df370
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1415df370
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerTempAllocator& alloc = hkContainerTempAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<short, hkContainerTempAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_short_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1415df3d0
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape {
class Object_1415d79b0;

// The heap every array's block comes from: an object with a virtual free entry.
class Object_1415df3d0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object_1415d79b0 hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate_hknpCompressedMeshShape(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object_1415df3d0* allocator = reinterpret_cast<Object_1415df3d0*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape

// @f4 0x1415df430
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df430)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_2

// @f4 0x1415df490
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_3 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415df490)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[12];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_3

// @f4 0x1415df4f0
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_4 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415df4f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_4

// @f4 0x1415df550
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_5 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df550)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_5

// @f4 0x1415df5b0
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_6 {
// addr: 0x1415d7160
// src: reasoned name; array clear-and-deallocate, element size 5

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_clearAndDeallocate_hknpCompressedMeshShape_2(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 5;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_6

// @f4 0x1415df610
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_7 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415df610)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_7

// @f4 0x1415df670
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_8 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df670)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_8

// @f4 0x1415df6d0
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_9 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get(const void*) {
        return hkContainerHeapAllocator_s_alloc;
    }
};

struct hkcdStaticMeshTreeBase {
    struct Links {
        uint8_t pad[0x0C];
    };
};

template <typename T>
class hkArrayBase {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void _clearAndDeallocate(hkMemoryAllocator& alloc) {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            int cap = m_capacityAndFlags & CAPACITY_MASK;
            alloc.bufFree(m_data, cap * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1415df6d0
template <typename T, typename Allocator>
void hkArray<T, Allocator>::clearAndDeallocate() {
    this->_clearAndDeallocate(Allocator::get(this));
}

template void hkArray<hkcdStaticMeshTreeBase::Links, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_9

// @f4 0x1415df730
namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_clearAndDeallocate {
// addr: 0x1400603a0
// src: reasoned name

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};


void hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_clearAndDeallocate(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1415df790
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_10 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415df790)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_10

// @f4 0x1415df7f0
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_11 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df7f0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_11

// @f4 0x1415df850
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_12 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415df850)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_12

// @f4 0x1415df8b0
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_13 {
// src: PC_PDB_2019 0x1415df8b0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

struct Elem
{
	char m_pad[2096];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1415df8b0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_13

// @f4 0x1415df920
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_14 {
// src: PC_PDB_2019 0x1415df920
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

template <typename T, typename A>
class hkArrayIn
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayIn()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct Inner
{
	char m_pad[4];
};

struct Elem
{
	hkArrayIn<Inner, hkContainerHeapAllocator> m_items;
	char m_pad[80];

	~Elem() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x1415df920
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_14

// @f4 0x1415df9e0
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_15 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415df9e0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_15

// @f4 0x1415dfa40
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_16 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415dfa40)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_16

// @f4 0x1415dfaa0
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_17 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1415dfaa0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_17

// @f4 0x1415dfb00
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_18 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415dfb00)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_18

// @f4 0x1415dfb60
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_19 {
// src: PC_PDB_2019 0x140060630 (twin 0x1415dfb60)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_19

// @f4 0x1415dfbc0
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_20 {
// src: PC_PDB_2019 0x1415d7ad0 (twin 0x1415dfbc0)

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct InnerArr {
    void* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~InnerArr() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 12);
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

struct hkArray {
    InnerArr* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray();
};

hkArray::~hkArray() {
    InnerArr* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~InnerArr();
    }
    m_size = 0;
    if ((m_capacityAndFlags & 0x80000000) == 0) {
        reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
            m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(InnerArr)));
    }
    m_data = nullptr;
    m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_20

// @f4 0x1415dfc80
namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_21 {
// src: PC_PDB_2019 0x1415dfc80
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerHeapAllocator : public hkMemoryAllocator
{
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename K>
struct hkMapOperations
{
};

template <typename K, typename V, typename OPS>
class hkMapBase
{
public:
	void clearAndDeallocate(hkMemoryAllocator& alloc) throw();
	~hkMapBase();

	char m_pad[16];
};

template <typename K, typename V, typename OPS>
class hkPointerMap : public hkMapBase<K, V, OPS>
{
public:
	~hkPointerMap()
	{
		this->clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
	}
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1415dfc80
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOut<hkPointerMap<unsigned __int64, unsigned __int64, hkMapOperations<unsigned __int64> >, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_clearAndDeallocate_hknpCompressedMeshShape_21

// @f4 0x1415dfd50
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_collectLeaves {
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::collectLeaves: append the indices of all leaves under
// a node, found by a stackless left-to-right walk.
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdDynamicTree
{
public:
    // Private stand-in for the 64-byte pointer-indexed node: AABB, parent, two children (a leaf has no first
    // child and keeps its data in the second).
    struct NodePtr
    {
        hkAabb m_aabb;
        hkUint64 m_parent;

        hkUint64 m_children[2];
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef NodePtr Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes[i]; }

        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return (hkUint32)this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        __forceinline Index getParent(Index i) const { return this->getNode(i).m_parent; }

        // Number of ancestors of a node.
        __forceinline int getDepth(Index i) const
        {
            int depth = 0;
            for (Index p = i; getParent(p); p = getParent(p))
            {
                ++depth;
            }
            return depth;
        }

        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (!node)
            {
                return 0;
            }
            if (isInternal(node))
            {
                return getChild(node, 0);
            }
            Index prev = node;
            Index parent = this->getNode(node).m_parent;
            while (parent != root && getChild(parent, 1) == prev)
            {
                prev = parent;
                parent = this->getNode(parent).m_parent;
            }
            Index next = parent ? getChild(parent, 1) : prev;
            if (parent == root && next == prev)
            {
                return 0;
            }
            return next;
        }

        template <typename COLLECTOR>
        __forceinline void collectLeavesWithCollector(Index node, COLLECTOR& collector) const
        {
            if (node)
            {
                if (isInternal(node))
                {
                    const Index parent = node;
                    node = getChild(parent, 0);
                    while (node)
                    {
                        if (!isInternal(node))
                        {
                            collector.append(*this, node);
                        }
                        const Index next = nextLeftNode(parent, node);
                        node = next;
                    }
                }
                else
                {
                    collector.append(*this, node);
                }
            }
        }

        // Private stand-in for the leaf collector of collectLeaves: appends each leaf index.
        struct LeavesCollector
        {
            __forceinline LeavesCollector(hkArray<Index>& leaves) : m_leaves(leaves) {}
            __forceinline void append(const Tree& tree, Index leaf) { m_leaves.pushBack(leaf); }

            hkArray<Index>& m_leaves;
        };

        void collectLeaves(Index node, hkArray<Index>& indices) const;
    };
};

// src: PC_PDB_2019 0x1415dfd50
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::collectLeaves(Index node, hkArray<Index>& indices) const
{
    LeavesCollector collector(indices);
    collectLeavesWithCollector(node, collector);
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_collectLeaves
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415dfec0
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_collectNodes {
struct TreeNode_5dfec0 {
    char pad[0x20];
    hkUint64 m_parent;
    hkUint64 m_left;
    hkUint64 m_right;
    char pad2[0x40 - 0x38];
};

struct Tree {
    TreeNode_5dfec0* m_nodes;

    hkUint64 nextNode(hkUint64 root, hkUint64 cur) const {
        if (!cur) return 0;
        if ((int)m_nodes[cur].m_left != 0) {
            return m_nodes[cur].m_left;
        }
        hkUint64 p = m_nodes[cur].m_parent;
        hkUint64 c = cur;
        while (p != root && m_nodes[p].m_right == c) {
            c = p;
            p = m_nodes[p].m_parent;
        }
        hkUint64 next = p ? m_nodes[p].m_right : c;
        if (p == root && next == c) {
            return 0;
        }
        return next;
    }

    void hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_collectNodes(hkUint64 root, hkArray<hkUint64>& out) const;
};

void Tree::hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_collectNodes(hkUint64 root, hkArray<hkUint64>& out) const {
    if (!root) {
        return;
    }
    out.pushBack(root);
    if ((int)m_nodes[root].m_left != 0) {
        hkUint64 cur = m_nodes[root].m_left;
        while (cur) {
            out.pushBack(cur);
            cur = nextNode(root, cur);
        }
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_collectNodes

// @f4 0x1415e3890
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryScaled_distanceSquared {
namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabb, hkAabb& result);
}

extern const __m128 g_vectorfConstants_18_m128_f32_0;

struct ScaledMeshTransformData
{
    hkTransformf m_transform;
    __m128 m_scale;
};

namespace hknpCompressedMeshShapeInternals
{

struct GetClosestPointsToMeshQueryBase
{
    uint8_t m_unk00[0x148];
    const ScaledMeshTransformData* m_transformData;
    uint8_t m_unk150[0x70];
};

struct GetClosestPointsToMeshQueryScaled : GetClosestPointsToMeshQueryBase
{
    hkTransformf m_bToA;
    uint8_t m_unk200[0x10];

    hkSimdFloat32 distanceSquared(const hkAabb& aabbA, const hkAabb& aabbB) const;
};

// src: PC_PDB_2019 0x1415e3890
hkSimdFloat32 GetClosestPointsToMeshQueryScaled::distanceSquared(const hkAabb& aabbA, const hkAabb& aabbB) const
{
    const ScaledMeshTransformData* transformData = m_transformData;
    hkAabb scaledAabbA;
    scaledAabbA.m_max.m_quad = _mm_mul_ps(aabbA.m_max.m_quad, transformData->m_scale);
    scaledAabbA.m_min.m_quad = _mm_mul_ps(aabbA.m_min.m_quad, transformData->m_scale);

    hkAabb aabbBinA;
    hkAabbUtil::calcAabb(m_bToA, aabbB, aabbBinA);

    __m128 centerB = _mm_mul_ps(_mm_add_ps(aabbBinA.m_max.m_quad, aabbBinA.m_min.m_quad), g_vectorfConstants_18_m128_f32_0);
    __m128 halfExtents = _mm_mul_ps(_mm_sub_ps(aabbBinA.m_max.m_quad, aabbBinA.m_min.m_quad), g_vectorfConstants_18_m128_f32_0);

    hkAabb aabbSum;
    aabbSum.m_min.m_quad = _mm_sub_ps(scaledAabbA.m_min.m_quad, halfExtents);
    aabbSum.m_max.m_quad = _mm_add_ps(halfExtents, scaledAabbA.m_max.m_quad);

    __m128 projection = _mm_min_ps(aabbSum.m_max.m_quad, _mm_max_ps(aabbSum.m_min.m_quad, centerB));
    __m128 diff = _mm_sub_ps(centerB, projection);
    __m128 diffSq = _mm_mul_ps(diff, diff);

    hkSimdFloat32 result;
    result.m_real = _mm_add_ps(
        _mm_add_ps(
            _mm_shuffle_ps(diffSq, diffSq, 0x55),
            _mm_shuffle_ps(diffSq, diffSq, 0x00)),
        _mm_shuffle_ps(diffSq, diffSq, 0xaa));
    return result;
}

}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryScaled_distanceSquared

// @f4 0x1415e3930
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryUnscaled_distanceSquared {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkAabbUtil {
    void calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

struct Obj {
    char pad[0x1c0];
    hkTransformf m_transform;

    hkSimdFloat32 hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryUnscaled_distanceSquared(const hkAabb& queryAabb, const hkAabb& localAabb);
};

hkSimdFloat32 Obj::hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryUnscaled_distanceSquared(const hkAabb& queryAabb, const hkAabb& localAabb) {
    hkAabb worldAabb;
    hkAabbUtil::calcAabb(m_transform, localAabb, worldAabb);
    hkVector4f center;
    center.setAdd(worldAabb.m_max, worldAabb.m_min);
    center.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f halfExtents;
    halfExtents.setSub(worldAabb.m_max, worldAabb.m_min);
    halfExtents.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f minV, maxV;
    minV.setSub(queryAabb.m_min, halfExtents);
    maxV.setAdd(queryAabb.m_max, halfExtents);
    hkVector4f clamped;
    clamped.setMax(minV, center);
    clamped.setMin(maxV, clamped);
    hkVector4f diff;
    diff.setSub(center, clamped);
    return diff.lengthSquared<3>();
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToMeshQueryUnscaled_distanceSquared
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415e3a40
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hkcdStaticMeshTreeBase_VertexCODEC_unsigned_short_5_5_encode {
// src: reasoned from the zero, one, and two vectors used by the codec.
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#undef hkSse_floatTwo
#undef g_vectorfConstants

// src: PC_PDB_2019 0x1415e3a40
class hkcdStaticMeshTreeBase
{
public:
    template <typename Storage, int XBits, int YBits>
    struct VertexCODEC
    {
        static void encode(const hkAabb& aabb, const hkVector4f& vertex, Storage& output);
    };
};

// src: PC_PDB_2019 0x1415e3a40
template <>
void hkcdStaticMeshTreeBase::VertexCODEC<unsigned short, 5, 5>::encode(
    const hkAabb& aabb, const hkVector4f& vertex, unsigned short& output)
{
    hkVector4f delta;
    delta.setSub(aabb.m_max, aabb.m_min);
    delta.setMax(delta, hkVector4f::getConstant<HK_QUADREAL_0>());

    hkVector4f invDelta;
    invDelta.setReciprocal<HK_ACC_MID, HK_DIV_SET_ZERO>(delta);

    hkVector4f offset;
    offset.setSub(vertex, aabb.m_min);

    hkVector4f fractions;
    fractions.setMul(offset, invDelta);
    fractions.setClampedZeroOne(fractions);

    const unsigned short x = static_cast<unsigned short>(fractions.getComponent<0>().getReal() * 31.0f + 0.5f);
    const unsigned short y = static_cast<unsigned short>(fractions.getComponent<1>().getReal() * 31.0f + 0.5f);
    const unsigned short z = static_cast<unsigned short>(fractions.getComponent<2>().getReal() * 63.0f + 0.5f);
    output = static_cast<unsigned short>(((z << 5 | y) << 5) | x);
}
}   // namespace ns_hkcdStaticMeshTreeBase_VertexCODEC_unsigned_short_5_5_encode
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x1415e3e10
namespace ns_hknpCompressedMeshShapeInternals_BaseUnaryQuery_enterSubTree {
// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;
    Section& operator=(const Section& rhs_) { m_firstPackedVertex = rhs_.m_firstPackedVertex; m_sharedVertices = rhs_.m_sharedVertices; m_primitives = rhs_.m_primitives; m_dataRuns = rhs_.m_dataRuns; m_numPackedVertices = rhs_.m_numPackedVertices; m_numSharedIndices = rhs_.m_numSharedIndices; m_leafIndex = rhs_.m_leafIndex; m_page = rhs_.m_page; m_flags = rhs_.m_flags; m_layerData = rhs_.m_layerData; m_unusedData = rhs_.m_unusedData; memcpy(m_domain, rhs_.m_domain, sizeof(m_domain)); memcpy(m_codecParms, rhs_.m_codecParms, sizeof(m_codecParms)); return *this; }
};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
struct Slot {
    float m_header[8];
    int m_index;
    Slot& operator=(const Slot& rhs_) { m_index = rhs_.m_index; memcpy(m_header, rhs_.m_header, sizeof(m_header)); return *this; }
    Slot(const Slot& rhs_) { m_index = rhs_.m_index; memcpy(m_header, rhs_.m_header, sizeof(m_header)); }
    Slot() {}
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;

    unsigned int enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to,
                              const hkcdStaticTree::Slot& ctx);
};
} // namespace hknpCompressedMeshShapeInternals

// src: PC_PDB_2019 0x1415e3e10
uint32_t hknpCompressedMeshShapeInternals::BaseUnaryQuery::enterSubTree(
    const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Slot& ctx)
{
    unsigned int ret_p2;
    if (m_mask) {
        int bit = (&ctx.m_index)[0];

        auto t1 = m_mask->m_owner->m_storage->m_wordBase;
        long long wordBase = (t1) << 3;

        if (!((m_mask->m_bits[wordBase + (bit / 32)] >> (bit % 32)) & 1)) {
            { ret_p2 = 0; {
              goto tail_p2;
            } }
        }
    }
    const hknpCompressedMeshShapeTree* tree = m_tree;
    {
      int32_t index = (int32_t)(to - ((const hkcdStaticMeshTreeBase::Section*)((&tree->m_sections.m_data)[0])));
      if (index != m_sectionIndex || m_lastIndex != index) {
          m_section = ((const hkcdStaticMeshTreeBase::Section*)(tree->m_sections.m_data)) + index;
          m_lastIndex = index;
          m_sectionIndex = index;
          __declspec(align(16)) const hkcdStaticMeshTreeBase::Section* sec = m_section;
          m_packedVertices = (&tree->m_packedVertices.m_data)[0] + sec->m_firstPackedVertex;
          m_dataRunBase = ((&tree->m_dataRunBase.m_data)[0]) + (sec->m_page << 16);
          m_sharedIndices = ((tree->m_sharedIndices.m_data)) + ((&sec->m_sharedVertices)[0] >> 8);
          m_dataRuns = (&tree->m_dataRuns.m_data)[0] + ((&sec->m_dataRuns)[0] >> 8);
          m_numShared = (&sec->m_sharedVertices)[0] & 0xff;
          m_primitives = (&tree->m_primitives.m_data)[0] + (sec->m_primitives >> 8);
          m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
          {
            __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                      _mm_load_ss(&sec->m_codecParms[5]));
            m_codecHigh = hi;
          }
          _mm_store_si128((__m128i*)&m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_codecHigh), 4), 4));
          const uint16_t* indices = m_sharedIndices;
          m_sharedIndices = indices - (unsigned char)m_section->m_sharedVertices;
      }
    }
    ret_p2 = 1;

    tail_p2:
    return ret_p2;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_BaseUnaryQuery_enterSubTree

// @f4 0x1415e3f90
namespace ns_hknpCompressedMeshShapeInternals_RayCastQueryBase_enterSubTree {
struct hkcdRay;

// Private layouts: the shared headers do not define these Havok types yet.
template <typename T>
struct hkcdStaticMeshArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    ~hkcdStaticMeshArray() {}
};

struct hkcdStaticMeshBitStorage {
    float m_header[22];
    int m_wordBase;
};

struct hkcdStaticMeshBitOwner {
    float m_header[24];
    hkcdStaticMeshBitStorage* m_storage;
};

namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
    void* m_vtable;
    hkcdStaticMeshBitOwner* m_owner;
    unsigned int* m_bits;
};
} // namespace hknpCompressedMeshShapeInternals

namespace hkcdStaticMeshTreeBase {
struct Section {
    float m_domain[12];
    float m_codecParms[6];
    uint32_t m_firstPackedVertex;
    unsigned int m_sharedVertices;
    unsigned int m_primitives;
    unsigned int m_dataRuns;
    unsigned char m_numPackedVertices;
    unsigned char m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page;
    unsigned char m_flags;
    unsigned char m_layerData;
    unsigned char m_unusedData;

};
} // namespace hkcdStaticMeshTreeBase

struct hknpCompressedMeshShapeTree {
    float m_header[16];
    hkcdStaticMeshArray<hkcdStaticMeshTreeBase::Section> m_sections;
    hkcdStaticMeshArray<unsigned int> m_primitives;
    hkcdStaticMeshArray<unsigned short> m_sharedIndices;
    hkcdStaticMeshArray<unsigned int> m_packedVertices;
    hkcdStaticMeshArray<unsigned long long> m_dataRunBase;
    hkcdStaticMeshArray<unsigned int> m_dataRuns;
};

namespace hkcdStaticTree {
class DynamicStorage5;

template <class Storage>
struct Tree {
    struct Slot {
        float m_bounds[8];
        int m_index;
    };

    struct NodeContext : Slot {};
};
} // namespace hkcdStaticTree

namespace hknpCompressedMeshShapeInternals {
struct BaseUnaryQuery {
    float m_pad0[8];
    __m128 m_codecLow;
    __m128 m_codecHigh;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const unsigned int* volatile m_primitives;
    const unsigned int* m_packedVertices;
    const unsigned long long* m_dataRunBase;
    const unsigned short* m_sharedIndices;
    const unsigned int* m_dataRuns;
    int m_numShared;
    int m_sectionIndex;
    int m_lastIndex;
    char m_pad1[0xc];
    int m_bitsShift;
    const KeyMask* m_mask;
};

struct RayCastQueryBase : BaseUnaryQuery {
    unsigned int enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to,
                              const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx, hkcdRay& ray);
};
} // namespace hknpCompressedMeshShapeInternals

// src: PC_PDB_2019 0x1415e3f90
uint32_t hknpCompressedMeshShapeInternals::RayCastQueryBase::enterSubTree(
    const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx, hkcdRay& ray)
{
    if (m_mask) {
        int bit = ctx.m_index;

        const long long wordBase = m_mask->m_owner->m_storage->m_wordBase << 3;

        if (!((m_mask->m_bits[wordBase + bit / 32] >> (bit % 32)) & 1))
            return 0;
    }
    const hknpCompressedMeshShapeTree* tree = m_tree;
    const int32_t index = static_cast<int32_t>(to - tree->m_sections.m_data);
    if (index != m_sectionIndex || m_lastIndex != index) {
        m_section = tree->m_sections.m_data + index;
        m_lastIndex = index;
        m_sectionIndex = index;
        const hkcdStaticMeshTreeBase::Section* sec = m_section;
        m_packedVertices = tree->m_packedVertices.m_data + sec->m_firstPackedVertex;
        m_dataRunBase = tree->m_dataRunBase.m_data + (sec->m_page << 16);
        m_sharedIndices = tree->m_sharedIndices.m_data + (sec->m_sharedVertices >> 8);
        m_dataRuns = tree->m_dataRuns.m_data + (sec->m_dataRuns >> 8);
        m_numShared = sec->m_sharedVertices & 0xff;
        m_primitives = tree->m_primitives.m_data + (sec->m_primitives >> 8);
        m_codecLow = _mm_loadu_ps(&sec->m_codecParms[0]);
        {
          __m128 hi = _mm_movelh_ps(_mm_castpd_ps(_mm_load_sd((const double*)&sec->m_codecParms[3])),
                                    _mm_load_ss(&sec->m_codecParms[5]));
          m_codecHigh = hi;
        }
        _mm_store_si128((__m128i*)&m_codecHigh, _mm_srli_si128(_mm_slli_si128(_mm_castps_si128(m_codecHigh), 4), 4));
        const uint16_t* indices = m_sharedIndices;
        m_sharedIndices = indices - (unsigned char)m_section->m_sharedVertices;
    }
    return 1;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_RayCastQueryBase_enterSubTree

// @f4 0x1415e5f90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getHeight {
// hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getHeight: height of the subtree under root (the
// deepest leaf's depth relative to root), found by a stackless left-to-right leaf walk with a depth collector.
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdDynamicTree
{
public:
    // Private stand-in for the 64-byte pointer-indexed node: AABB, parent, two children (a leaf has no first
    // child and keeps its data in the second).
    struct NodePtr
    {
        hkAabb m_aabb;
        hkUint64 m_parent;

        hkUint64 m_children[2];
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef NodePtr Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes[i]; }

        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return (hkUint32)this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        __forceinline Index getParent(Index i) const { return this->getNode(i).m_parent; }

        // Number of ancestors of a node.
        __forceinline int getDepth(Index i) const
        {
            int depth = 0;
            for (Index p = i; getParent(p); p = getParent(p))
            {
                ++depth;
            }
            return depth;
        }

        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (isInternal(node))
            {
                return getChild(node, 0);
            }
            Index prev = node;
            Index parent = this->getNode(node).m_parent;
            while (parent != root && getChild(parent, 1) == prev)
            {
                prev = parent;
                parent = this->getNode(parent).m_parent;
            }
            Index next = parent ? getChild(parent, 1) : prev;
            if (parent == root && next == prev)
            {
                return 0;
            }
            return next;
        }

        template <typename COLLECTOR>
        __forceinline void collectLeavesWithCollector(Index node, COLLECTOR& collector) const
        {
            if (node)
            {
                if (isInternal(node))
                {
                    const Index parent = node;
                    node = getChild(parent, 0);
                    while (node)
                    {
                        if (!isInternal(node))
                        {
                            collector.append(*this, node);
                        }
                        const Index next = nextLeftNode(parent, node);
                        node = next;
                    }
                }
                else
                {
                    collector.append(*this, node);
                }
            }
        }

        // Private stand-in for the leaf collector of getHeight: tracks the deepest leaf below a base depth.
        struct HeightCollector
        {
            __forceinline void append(const Tree& tree, Index leaf)
            {
                const int height = tree.getDepth(leaf) - m_baseDepth;
                m_height = hkMath::max2(m_height, height);
            }

            int m_baseDepth;
            int m_height;
        };

        int getHeight(Index root) const;
    };
};

// src: PC_PDB_2019 0x1415e5f90
template <>
int hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::getHeight(Index node) const
{
    HeightCollector collector;
    collector.m_height = 0;
    if (node)
    {
        collector.m_baseDepth = getDepth(node);
        collectLeavesWithCollector(node, collector);
    }
    return collector.m_height;
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_getHeight
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415e60e0
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getIndex {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);

int hkcdStaticMeshTree_BuildGeometryProvider_getIndex(int64_t argument1,uint64_t argument2,int argument3)
{
  int64_t value1;
  int buffer18 [4];

  ((Callback3V)(*(uint64_t *)(*(int64_t *)**(uint64_t **)(argument1 + 8) + 0x20)))((uint64_t)((int64_t *)**(uint64_t **)(argument1 + 8)), (uint64_t)(argument2), (uint64_t)(buffer18));
  value1 = *(int64_t *)(argument1 + 0x10);
  buffer18[0] = *(int *)(value1 + (int64_t)buffer18[0] * 4);
  buffer18[1] = *(uint32_t *)(value1 + (int64_t)buffer18[1] * 4);
  buffer18[2] = *(uint32_t *)(value1 + (int64_t)buffer18[2] * 4);
  return buffer18[argument3];
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getIndex

// @f4 0x1415e6150
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getIndices {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct ProviderInterface
{
    virtual void unknown000(int, int*);
    virtual void unknown008(int, int*);
    virtual void unknown010(int, int*);
    virtual void unknown018(int, int*);
    virtual void unknown020(int, int*);
};

struct GeometryProvider
{
    ProviderInterface* provider;
    uint8_t unknown008[8];
};

struct VMap
{
    int* data;
    uint8_t unknown008[8];
};

struct BuildGeometryProvider
{
    uint8_t unknown000[8];
    GeometryProvider* provider;
    VMap vMap;
    uint8_t unknown020[0x18];
};

void hkcdStaticMeshTree_BuildGeometryProvider_getIndices(const BuildGeometryProvider* object, int ti, int* indices)
{
    object->provider->provider->unknown020(ti, indices);
    indices[0] = object->vMap.data[indices[0]];
    indices[1] = object->vMap.data[indices[1]];
    indices[2] = object->vMap.data[indices[2]];
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getIndices

// @f4 0x1415e62f0
namespace ns_hknpCompressedMeshShapeInternals_getMesh_hknpCompressedMeshShape {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};


void* hknpCompressedMeshShapeInternals_getMesh_hknpCompressedMeshShape(Object* apArg1)
{
    return &apArg1->m60->m10;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_getMesh_hknpCompressedMeshShape

// @f4 0x1415e6300
namespace ns_hknpCompressedMeshShapeInternals_getMesh_hknpCompressedMeshShape_2 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};


void* hknpCompressedMeshShapeInternals_getMesh_hknpCompressedMeshShape_2(Object* apArg1)
{
    return &apArg1->m60->m10;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_getMesh_hknpCompressedMeshShape_2

// @f4 0x1415e6310
namespace ns_hkcdStaticMeshTree_getNextKey {
// src: PC_PDB_2019 0x1415e6310

extern "C" int hkcdStaticMeshTreeBase_Primitive_g_typeToNumTriangles[4];

struct Section {
    uint8_t f0[0x50];
    uint32_t f50;
    uint8_t f54[0xc];
};

struct Quad {
    uint8_t b[4];
};

struct Mesh {
    uint8_t f0[0x40];
    Section* sections;
    int32_t numSections;
    uint32_t f4c;
    Quad* data;
};

uint32_t __cdecl f4_1415e6310(const Mesh* self, uint32_t key) {
    int secIdx = static_cast<int>(key >> 8);
    int quadIdx = static_cast<int>((key >> 1) & 0x7f);
    int triIdx = static_cast<int>(key & 1);

    uint32_t info = self->sections[secIdx].f50;
    const Quad& q = self->data[static_cast<int>(info >> 8) + quadIdx];
    int b1 = q.b[1];
    int b3 = q.b[3];
    int b2 = q.b[2];

    int type;
    if (b3 == b2) {
        type = (b2 == b1) ? 3 : 1;
    } else if (q.b[0] == 0xde && b1 == 0xad && b2 == 0xde && b3 == b1) {
        type = 0;
    } else {
        type = 2;
    }

    int count = hkcdStaticMeshTreeBase_Primitive_g_typeToNumTriangles[type];
    if (triIdx++ >= count - 1) {
        ++quadIdx;
        triIdx = 0;
        if (quadIdx >= static_cast<int>(info & 0xff)) {
            ++secIdx;
            quadIdx = 0;
            if (secIdx >= self->numSections) {
                return 0xffffffffu;
            }
        }
    }
    return (secIdx >= 0) ? static_cast<uint32_t>((secIdx << 8) | (quadIdx << 1) | triIdx) : 0xffffffffu;
}
}   // namespace ns_hkcdStaticMeshTree_getNextKey

// @f4 0x1415e6460
namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb {
namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		static void unpack(const hkAabb& parent, const Codec3Axis& codec, hkAabb& aabbOut);

		int getRightOffset() const { return m_data & 0xfe; }

		unsigned char m_xyz[3];
		unsigned char m_data;
	};

	class DynamicStorage4
	{
	public:
		Codec3Axis* m_nodes;
	};

	template <typename STORAGE> class Tree : public STORAGE
	{
	public:
		void getNodeAabb(int node, hkAabb& aabb) const;

		hkAabb m_domain;
	};

	// Walk the tree from the root to the requested node, narrowing the box at each step.
	// src: PC_PDB_2019 0x1415e6460
	template <typename STORAGE> void Tree<STORAGE>::getNodeAabb(int node, hkAabb& aabb) const
	{
		hkAabb currentAabb = m_domain;
		int currentNode = 0;
		if (node != 0)
		{
			do
			{
				hkAabb childAabb;
				int childrenIndex[2];
				childrenIndex[0] = currentNode + 1;
				childrenIndex[1] = currentNode + this->m_nodes[currentNode].getRightOffset();
				int nextNode = childrenIndex[node >= childrenIndex[1] ? 1 : 0];
				Codec3Axis::unpack(currentAabb, this->m_nodes[nextNode], childAabb);
				currentNode = nextNode;
				currentAabb = childAabb;
			} while (currentNode != node);
			aabb = currentAabb;
		}
		else
		{
			aabb = currentAabb;
		}
	}

	template class Tree<DynamicStorage4>;
}
}   // namespace ns_hkcdStaticTree_Tree_hkcdStaticTree_DynamicStorage4_getNodeAabb

// @f4 0x1415e6630
namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getNumVertices {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
};


void hkcdStaticMeshTree_BuildGeometryProvider_getNumVertices(Object* apArg1)
{
    apArg1->m8->m0->vf1();
}
}   // namespace ns_hkcdStaticMeshTree_BuildGeometryProvider_getNumVertices

// @f4 0x1415e6640
namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_getNumVertices {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
};


void hknpCompressedMeshShapeInternals_GeometryProvider_getNumVertices(Object* apArg1)
{
    apArg1->m0->vf1();
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GeometryProvider_getNumVertices

// @f4 0x1415e6650
namespace ns_hkcdStaticMeshTree_Decoder_getPrimitive {
struct Table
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
    uint32_t* entries;
};

uint32_t* hkcdStaticMeshTree_Decoder_getPrimitive(Table* table, int index)
{
    return table->entries + index;
}
}   // namespace ns_hkcdStaticMeshTree_Decoder_getPrimitive

// @f4 0x1415e6700
namespace ns_hkcdStaticMeshTree_Decoder_getPrimitiveData {
struct Object
{
    uint16_t id;
    uint8_t low;
    uint8_t span;
};

struct Meta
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
    uint32_t unk50;
    uint8_t count;
};

struct Context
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
    Meta* meta;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Object* entries;
};

uint16_t* hkcdStaticMeshTree_Decoder_getPrimitiveData(Context* context, uint16_t* out, int value)
{
    int lower = 0;
    Meta* meta = context->meta;
    Object* found = 0;
    uint8_t count = meta->count;
    int upper = (int)count - 1;
    Object* entries = context->entries;
    int remaining = upper - lower + 1;

    if (remaining > 4)
    {
        do
        {
            int mid = (upper + lower) >> 1;
            Object* entry = &entries[mid];
            int diff = value - entries[mid].low;
            if (diff >= 0)
            {
                if (diff < entry->span)
                {
                    found = &entries[mid];
                    goto tail;
                }
                lower = mid + 1;
            }
            else
            {
                upper = mid;
            }
            remaining = upper - lower + 1;
        } while (remaining > 4);
    }

    {
        Object* entry = &entries[lower];
        for (int index = 0; index < remaining; ++index)
        {
            int diff = value - entry->low;
            if (0 <= diff && diff < entry->span)
            {
                found = entry;
                break;
            }
            ++entry;
        }
    }

tail:
    *out = found->id;
    return out;
}
}   // namespace ns_hkcdStaticMeshTree_Decoder_getPrimitiveData

// @f4 0x1415e6990
namespace ns_hkcdStaticMeshTree_Decoder_getPrimitiveVerticesIds {
struct Quad {
    uint8_t bytes[4];
};

struct Extra {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t base;
};

struct Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    Extra* extra;
    uint64_t unk48;
    const Quad* records;
    uint64_t unk58;
    uint64_t unk60;
    const uint16_t* table;
    uint64_t unk70;
    int32_t threshold;
    uint32_t slide;
};

void hkcdStaticMeshTree_Decoder_getPrimitiveVerticesIds(Object* obj, int index, uint32_t* out)
{
    const Quad* record = &obj->records[index];
    uint32_t slide = (uint32_t)obj->slide << 16;
    uint32_t base = (uint32_t)obj->extra->base << 16;

    for (int i = 0; i < 4; ++i) {
        uint32_t c = record->bytes[i];
        if ((int32_t)c >= obj->threshold)
            out[i] = (uint32_t)obj->table[c] + base;
        else
            out[i] = c + slide;
    }
}
}   // namespace ns_hkcdStaticMeshTree_Decoder_getPrimitiveVerticesIds

// @f4 0x1415e9390
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_optimizeCapacity {
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* array, uint32_t growBy, uint32_t frontCount, uint32_t newCapacity);

struct GrowableArray {
    void* data;
    uint32_t size;
    uint32_t capacityBits;
};

void hkArray_unsigned_char_hkContainerHeapAllocator_optimizeCapacity(GrowableArray* array, uint32_t count, uint32_t atFront)
{
    uint32_t newCapacity;
    if (atFront != 0) {
        newCapacity = count + array->size;
    } else {
        uint32_t needed = count - 1 + array->size;
        needed |= needed >> 16;
        needed |= needed >> 8;
        needed |= needed >> 4;
        needed |= needed >> 2;
        needed |= needed >> 1;
        newCapacity = needed + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(array->capacityBits & 0x3fffffff)) {
        hkArrayUtil_reduce(reinterpret_cast<void**>(&hkContainerHeapAllocator_s_alloc), array, 1, 0, newCapacity);
    }
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_optimizeCapacity

// @f4 0x1415e9400
namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_optimizeCapacity {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkArrayUtil
{
    static void _reduce(hkMemoryAllocator& alloc, void* array, int sizeElem, char* backup, int newCapacity);
};

template <class T, class A>
class hkArray
{
public:
    void optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

static inline int hkNextPowerOf2(unsigned int v)
{
    v |= v >> 16;
    v |= v >> 8;
    v |= v >> 4;
    v |= v >> 2;
    v |= v >> 1;
    return v + 1;
}

// src: PC_PDB_2019 0x1415e9400
template <>
void hkArray<unsigned short, hkContainerHeapAllocator>::optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact)
{
    int newCapacity;
    if (shrinkExact)
        newCapacity = m_size + numFreeElemsLeft;
    else
        newCapacity = hkNextPowerOf2(m_size + numFreeElemsLeft - 1);
    if (newCapacity < (m_capacityAndFlags & 0x3FFFFFFF))
        hkArrayUtil::_reduce(hkContainerHeapAllocator::get(), this, sizeof(unsigned short), 0, newCapacity);
}
}   // namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_optimizeCapacity

// @f4 0x1415e9470
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_optimizeCapacity {
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct GrowableArray
{
    void* data;
    uint32_t size;
    uint32_t capacityBits;
};

void hkArray_unsigned_int_hkContainerHeapAllocator_optimizeCapacity(GrowableArray* array, uint32_t extra, uint32_t exact)
{
    uint32_t required;
    if (exact != 0)
    {
        required = extra + array->size;
    }
    else
    {
        uint32_t v = extra - 1 + array->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, array, 4, 0, required);
    }
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_optimizeCapacity

// @f4 0x1415e94e0
namespace ns_hkArray_optimizeCapacity_hknpCompressedMeshShape {
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct GrowableArray
{
    void* data;
    uint32_t size;
    uint32_t capacityBits;
};

void hkArray_optimizeCapacity_hknpCompressedMeshShape(GrowableArray* array, uint32_t extra, uint32_t exact)
{
    uint32_t required;
    if (exact != 0)
    {
        required = extra + array->size;
    }
    else
    {
        uint32_t v = extra - 1 + array->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, array, 4, 0, required);
    }
}
}   // namespace ns_hkArray_optimizeCapacity_hknpCompressedMeshShape

// @f4 0x1415e9550
namespace ns_hkArray_optimizeCapacity_hknpCompressedMeshShape_2 {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reduce(hkMemoryAllocator& allocator, void* array, int elementSize, char* destructor, int newCapacity);
};

namespace hkcdStaticTree
{
    struct Codec3Axis5
    {
        unsigned char m_data[5];
    };
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact);
};

// src: PC_PDB_2019 0x1415e9550
template <>
void hkArray<hkcdStaticTree::Codec3Axis5, hkContainerHeapAllocator>::optimizeCapacity(int numFreeElemsLeft, unsigned int shrinkExact)
{
    int newCapacity;
    if (shrinkExact)
    {
        newCapacity = m_size + numFreeElemsLeft;
    }
    else
    {
        unsigned int n = m_size + numFreeElemsLeft - 1;
        n |= n >> 16;
        n |= n >> 8;
        n |= n >> 4;
        n |= n >> 2;
        n |= n >> 1;
        newCapacity = n + 1;
    }
    if (newCapacity < (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reduce(hkContainerHeapAllocator_s_alloc, this, sizeof(hkcdStaticTree::Codec3Axis5), 0, newCapacity);
    }
}
}   // namespace ns_hkArray_optimizeCapacity_hknpCompressedMeshShape_2

// @f4 0x1415e95c0
namespace ns_hkArray_optimizeCapacity_hknpCompressedMeshShape_3 {
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct GrowableArray
{
    void* data;
    uint32_t size;
    uint32_t capacityBits;
};

void hkArray_optimizeCapacity_hknpCompressedMeshShape_2(GrowableArray* array, uint32_t extra, uint32_t exact)
{
    uint32_t required;
    if (exact != 0)
    {
        required = extra + array->size;
    }
    else
    {
        uint32_t v = extra - 1 + array->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, array, 4, 0, required);
    }
}
}   // namespace ns_hkArray_optimizeCapacity_hknpCompressedMeshShape_3

// @f4 0x1415e9630
namespace ns_hkArray_optimizeCapacity_hknpCompressedMeshShape_4 {
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* owner, uint32_t itemSize, uint32_t unused, uint32_t newCapacity);

struct HashTable
{
    void* entries;
    uint32_t count;
    uint32_t capacityBits;
};

void hkArray_optimizeCapacity_hknpCompressedMeshShape_3(HashTable* table, uint32_t additional, uint32_t isExact)
{
    uint32_t newCapacity;
    if (isExact)
    {
        newCapacity = additional + table->count;
    }
    else
    {
        uint32_t v = additional - 1 + table->count;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        newCapacity = v + 1;
    }

    if ((int32_t)newCapacity < (int32_t)(table->capacityBits & 0x3fffffff))
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, table, 8, 0, newCapacity);
    }
}
}   // namespace ns_hkArray_optimizeCapacity_hknpCompressedMeshShape_4

// @f4 0x1415e96a0
namespace ns_hkArray_optimizeCapacity_hknpCompressedMeshShape_5 {
extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reduce(void* lock, void* array, uint32_t itemSize, uint32_t unused, uint32_t minCount);

struct GrowableArray
{
    void* data;
    uint32_t size;
    uint32_t capacityBits;
};

void hkArray_optimizeCapacity_hknpCompressedMeshShape_4(GrowableArray* array, uint32_t extra, uint32_t exact)
{
    uint32_t required;
    if (exact != 0)
    {
        required = extra + array->size;
    }
    else
    {
        uint32_t v = extra - 1 + array->size;
        v |= v >> 16;
        v |= v >> 8;
        v |= v >> 4;
        v |= v >> 2;
        v |= v >> 1;
        required = v + 1;
    }

    uint32_t capacity = array->capacityBits & 0x3fffffff;
    if ((int32_t)required < (int32_t)capacity)
    {
        hkArrayUtil_reduce(&hkContainerHeapAllocator_s_alloc, array, 4, 0, required);
    }
}
}   // namespace ns_hkArray_optimizeCapacity_hknpCompressedMeshShape_5

// @f4 0x1415e9710
namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_optimizeCapacity {
// src: PC_PDB_2019 0x1415e9710

class MemoryAllocator {
public:
    char m_pad[8];
};

extern MemoryAllocator hkContainerHeapAllocator_s_alloc;
extern void hkArrayUtil_reduce(MemoryAllocator& allocator, void* array, int elementSize, char* context,
    int newCapacity);

class UInt64Array {
public:
    unsigned long long* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_unsigned_int64_hkContainerHeapAllocator_optimizeCapacity(UInt64Array* self, int numFreeElemsLeft, unsigned int shrinkExact) {
    int newCapacity;
    if (shrinkExact) {
        newCapacity = numFreeElemsLeft + self->m_size;
    } else {
        unsigned int value = static_cast<unsigned int>(numFreeElemsLeft - 1 + self->m_size);
        value |= value >> 16;
        value |= value >> 8;
        value |= value >> 4;
        value |= value >> 2;
        value |= value >> 1;
        newCapacity = static_cast<int>(value + 1);
    }
    if (newCapacity < (self->m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil_reduce(hkContainerHeapAllocator_s_alloc, self, static_cast<int>(sizeof(unsigned long long)), 0,
            newCapacity);
    }
}
}   // namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_optimizeCapacity

// @f4 0x1415e98b0
namespace ns_hknpCompressedMeshShapeInternals_BaseUnaryQuery_prepareSimdTreeLeaf {
namespace hkcdStaticTree {
struct Codec3Axis4 {
  unsigned char m_bounds[3], m_data;
};
struct Codec3Axis5;
template <class Codec> struct DynamicStorage {
  hkArray<Codec> m_nodes;
};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
template <class Storage> class Tree : public Storage {
public:
  hkAabb m_domain;
  void getNodeAabb(int node, hkAabb &aabb) const;
  int findLeafByValue(int value) const {
    for (int i = 0; i < this->m_nodes.getSize(); ++i) {
      unsigned char data = this->m_nodes[i].m_data;
      if (!(data & 1) && value == int(data >> 1))
        return i;
    }
    return -1;
  }
};
} // namespace hkcdStaticTree

struct hkcdStaticMeshTreeBase
    : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
  struct CodecParameters {
    hkVector4f offset, scale;
    void load(const float *p) {
      offset.load<4, HK_IO_NATIVE_ALIGNED>(p);
      scale.load<3, HK_IO_NATIVE_ALIGNED>(p + 3);
      scale.zeroComponent<3>();
    }
  };
  struct Primitive {
    enum Type { INVALID, TRIANGLE, QUAD, CUSTOM };
    unsigned char m_indices[4];
    Type getType() const {
      const int d = m_indices[3], c = m_indices[2], b = m_indices[1];
      if (d == c) {
        if (c == b)
          return CUSTOM;
        return TRIANGLE;
      }
      if (m_indices[0] == 0xde && b == 0xad && c == 0xde && d == b)
        return INVALID;
      return QUAD;
    }
  };
  struct Section : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4> {
    float m_codecParms[6];
    unsigned m_firstPackedVertex;
    struct SharedVertices {
      unsigned m_data;
    } m_sharedVertices;
    struct Primitives {
      unsigned m_data;
    } m_primitives;
    struct DataRuns {
      unsigned m_data;
    } m_dataRuns;
    unsigned char m_numPackedVertices, m_numSharedIndices;
    unsigned short m_leafIndex;
    unsigned char m_page, m_flags, m_layerData, m_unusedData;
  };
  int m_numPrimitiveKeys, m_bitsPerKey;
  unsigned m_maxKeyValue;
  hkArray<Section> m_sections;
  hkArray<Primitive> m_primitives;
  hkArray<unsigned short> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : hkcdStaticMeshTreeBase {
  hkArray<unsigned> m_packedVertices;
  hkArray<hkUint64> m_sharedVertices;
  hkArray<unsigned> m_primitiveDataRuns;
};

namespace hknpCompressedMeshShapeInternals {
struct Decoder {
  hkcdStaticMeshTreeBase::CodecParameters m_sharedParms, m_packedParms;
  const hknpCompressedMeshShapeTree *m_mesh;
  const hkcdStaticMeshTreeBase::Section *m_section;
  const hkcdStaticMeshTreeBase::Primitive *m_primitives;
  const unsigned *m_packedVertices;
  const hkUint64 *m_sharedVertices;
  const unsigned short *m_sharedVerticesIndex;
  const unsigned *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  __forceinline void getPrimitiveAabb(int primitiveIndex, hkAabb &aabb) const {
    if (m_primitives[primitiveIndex].getType() ==
        hkcdStaticMeshTreeBase::Primitive::CUSTOM)
      m_section->getNodeAabb(m_primitives[primitiveIndex].m_indices[1], aabb);
    else
      m_section->getNodeAabb(m_section->findLeafByValue(primitiveIndex), aabb);
  }
  __forceinline void setSection(unsigned index) {
    if (index == m_sectionIndex && m_nodeSectionIndex == index)
      return;
    m_section = m_mesh->m_sections.begin() + index;
    m_sectionIndex = m_nodeSectionIndex = index;
    m_packedVertices =
        m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
    m_sharedVertices =
        m_mesh->m_sharedVertices.begin() + (m_section->m_page << 16);
    m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() +
                            (hkUlong(m_section->m_sharedVertices.m_data) >> 8);
    m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() +
                          (hkUlong(m_section->m_dataRuns.m_data) >> 8);
    m_firstSharedIndex = m_section->m_sharedVertices.m_data & 255;
    m_primitives = m_mesh->m_primitives.begin() +
                   (hkUlong(m_section->m_primitives.m_data) >> 8);
    const float *parms = m_section->m_codecParms;
    m_packedParms.load(parms);
    m_sharedVerticesIndex =
        m_sharedVerticesIndex - int(m_section->m_sharedVertices.m_data & 255);
  }
};
struct BaseUnaryQuery {
  Decoder m_decoder;
  int prepareSimdTreeLeaf(unsigned key, hkAabb *aabb);
};

// src: PC_PDB_2019 0x1415e98b0
int BaseUnaryQuery::prepareSimdTreeLeaf(unsigned key, hkAabb *aabb) {
  const int primitiveIndex = (key >> 1) & 127;
  m_decoder.setSection(key >> 8);
  if (aabb) {
    const hkcdStaticMeshTreeBase::Primitive &primitive =
        m_decoder.m_primitives[primitiveIndex];
    if (primitive.getType() == hkcdStaticMeshTreeBase::Primitive::CUSTOM) {
      m_decoder.getPrimitiveAabb(primitiveIndex, *aabb);
    } else {
      aabb->setEmpty();
    }
  }
  return primitiveIndex;
}
} // namespace hknpCompressedMeshShapeInternals
}   // namespace ns_hknpCompressedMeshShapeInternals_BaseUnaryQuery_prepareSimdTreeLeaf

// @f4 0x1415ea750
namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_processLeaf_hknpCompressedMeshShape_4 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask : public hkReferencedObject
{
public:
    virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
};

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryType = 0;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacityAndFlags;
    int m_numBits;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_numPrimitiveKeyBits;
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    hkUint8 m_pad38[0x30];
    hkBitField m_quadIsFlat;
};

namespace hkcdStaticTree
{
class DynamicStorage4
{
public:
    void* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

class DynamicStorage5
{
public:
    void* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    hkAabb m_domain;
};
}

namespace hkcdSimdTree
{
struct LeafCollector
{
    hkUint8 m_pad0[0x10];
};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        enum Type
        {
            INVALID,
            TRIANGLE,
            QUAD,
            CUSTOM
        };

        __forceinline Type getType() const
        {
            const int d = m_indices[3];
            const int c = m_indices[2];
            const int b = m_indices[1];
            const int a = m_indices[0];
            if (d == c)
            {
                if (c == b)
                {
                    return CUSTOM;
                }
                return TRIANGLE;
            }
            if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
            {
                return INVALID;
            }
            return QUAD;
        }

        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
};

namespace hknpCompressedMeshShapeInternals
{
struct BaseUnaryQuery
{
    __forceinline hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(int primitiveIndex) const
    {
        return m_primitives[primitiveIndex].getType();
    }

    __forceinline hkUint32 getPrimitiveKey(int primitiveIndex) const
    {
        return (m_sectionIndex << 8) | (primitiveIndex << 1);
    }

    __forceinline const hkcdStaticMeshTreeBase::DataRun* getPrimitiveData(int primitiveIndex) const
    {
        const hkcdStaticMeshTreeBase::DataRun* runs = m_dataRuns;
        const hkcdStaticMeshTreeBase::DataRun* result = 0;
        int lo = 0;
        int hi = int(m_section->m_dataRuns & 0xff) - 1;
        int numRuns = hi - lo + 1;
        while (numRuns > 4)
        {
            const int mid = (lo + hi) >> 1;
            const int delta = primitiveIndex - runs[mid].m_index;
            if (delta >= 0)
            {
                if (delta < runs[mid].m_count)
                {
                    return &runs[mid];
                }
                lo = mid + 1;
            }
            else
            {
                hi = mid;
            }
            numRuns = hi - lo + 1;
        }
        const hkcdStaticMeshTreeBase::DataRun* run = &runs[lo];
        for (int i = 0; i < numRuns; i++, run++)
        {
            const int delta = primitiveIndex - run->m_index;
            if (delta >= 0 && delta < run->m_count)
            {
                result = run;
                break;
            }
        }
        return result;
    }

    hkVector4f m_sharedOffset;
    hkVector4f m_sharedScale;
    hkVector4f m_packedOffset;
    hkVector4f m_packedScale;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const hkcdStaticMeshTreeBase::Primitive* m_primitives;
    const hkUint32* m_packedVertices;
    const hkUint64* m_sharedVertices;
    const hkUint16* m_sharedVerticesIndex;
    const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
    int m_numPackedVertices;
    hkUint32 m_sectionIndex;
    int m_lastSectionIndex;
    hkUint8 m_pad74[0xc];
    int m_keyShift;
    hkUint8 m_pad84[0xc];
};

template <typename COLLECTOR>
struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
{
    hkUint32 processLeaf(int primitiveIndex);

    __forceinline bool filterPrimitiveKey(hkUint32 primitiveKey) const
    {
        const hknpShapeKeyMask* shapeKeyMask = m_targetShapeInfo->m_shapeKeyMask;
        return !shapeKeyMask || shapeKeyMask->isShapeKeyEnabled(primitiveKey << m_keyShift);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpCompressedMeshShape* m_targetShape;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hkPadSpu<COLLECTOR*> m_collector;
};
}

// src: PC_PDB_2019 0x1415ea750
template <>
hkUint32 hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processLeaf(int primitiveIndex)
{
    const hkcdStaticMeshTreeBase::Primitive::Type pType = getPrimitiveType(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::INVALID)
    {
        return 1;
    }

    int numKeys = 1;
    hkUint32 primitiveKey = getPrimitiveKey(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::QUAD)
    {
        if (!m_targetShape->m_quadIsFlat.getSize() || !m_targetShape->m_quadIsFlat.get(int(primitiveKey >> 1)))
        {
            numKeys = 2;
        }
    }

    for (int i = 0; i < numKeys; i++, primitiveKey++)
    {
        if (!filterPrimitiveKey(primitiveKey))
        {
            continue;
        }

        const hkUint32 targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(primitiveKey, m_tree->m_bitsPerKey);

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = getPrimitiveData(primitiveIndex)->m_value;
            hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
            m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_targetShape, targetShapeKey, 0, &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_targetShape;
                shapeFilterInputB.m_shapeKey = targetShapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    continue;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_query->m_filterData,
                targetChildShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_collector);
        }
    }
    return 1;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_processLeaf_hknpCompressedMeshShape_4

// @f4 0x1415fa1a0
namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_processLeafNmp_hknpCompressedMeshShape_2 {
// hknpShapeKeyPath: masks of the bits already used, by path length
extern "C" const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

class hknpBody;

class hknpShape : public hkReferencedObject
{
public:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_mutationSignals;
};

class hknpShapeKeyMask : public hkReferencedObject
{
public:
    virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
};

struct hknpShapeKeyPath
{
    __forceinline hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    __forceinline void appendSubKey(hkUint32 subKey, int numSubKeyBits)
    {
        m_key = makeKey(subKey, numSubKeyBits);
        m_size += numSubKeyBits;
    }

    __forceinline hkUint32 makeKey(hkUint32 subKey, int numSubKeyBits) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + numSubKeyBits))) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[m_size] & m_key);
    }

    __forceinline hkUint32 getKey() const { return m_key; }

    hkUint32 m_key;
    int m_size;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    __forceinline hknpQueryFilterData() : m_collisionFilterInfo(0), m_userData(0) { m_materialId.m_value = 0xffff; }

    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};


struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum
    {
        RAY_CAST,
        GET_CLOSEST_POINTS,
        SHAPE_CAST,
        UNDEFINED3,
        UNDEFINED4,
        QUERY_AABB
    };
};

struct hknpBodyIdDiscriminant;
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

class hknpBody
{
public:
    hkUint8 m_pad0[0x60];
    hknpBodyId m_id;
};

__forceinline hknpBodyId getBodyIdOrInvalid(const hknpBody* body)
{
    return body ? body->m_id : hknpBodyId::invalid();
}

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };

    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
        const FilterInput& shapeInputA, const FilterInput& shapeInputB) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpBody* bodyA,
        const hknpBody* bodyB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual void decode(hkUint16 shapeTag, hknpCollisionQueryType::Enum queryType, const hknpBody* body,
        const hknpShape* rootShape, const hknpShape* parentShape, hkUint32 shapeKey, const hknpShape* shape,
        hknpQueryFilterData* filterDataInOut) const = 0;
    virtual void decode(hkUint16 shapeTag, const void* context, hkUint32* collisionFilterInfo, hknpMaterialId* materialId,
        hkUint64* userData) const = 0;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpAabbQuery : hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_queryBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = hknpBodyId::invalid();
        m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hitBodyInfo.m_shapeMaterialId.m_value = 0xffff;
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_queryType = 0;
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    int m_hitResult;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void vf01();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
};

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline int get(int index) const { return (m_words[index >> 5] >> (index & 0x1f)) & 1; }

    hkUint32* m_words;
    int m_wordsSize;
    int m_wordsCapacityAndFlags;
    int m_numBits;
};

class hknpCompositeShape : public hknpShape
{
public:
    hkUint32 m_shapeTagCodecInfo;
    hkUint32 m_numPrimitiveKeyBits;
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    hkUint8 m_pad38[0x30];
    hkBitField m_quadIsFlat;
};

namespace hkcdStaticTree
{
class Codec3Axis4
{
public:
    __forceinline int getData() const { return m_data >> 1; }

    hkUint8 m_xyz[3];
    hkUint8 m_data;
};

class DynamicStorage4
{
public:
    typedef Codec3Axis4 Node;

    Node* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

class DynamicStorage5
{
public:
    void* m_nodes;
    int m_nodesSize;
    int m_nodesCapacityAndFlags;
};

template <typename STORAGE>
class Tree : public STORAGE
{
public:
    struct Slot
    {
        hkAabb m_aabb;
        int m_index;
    };

    struct NodeContext : public Slot
    {
        const typename STORAGE::Node* m_node;
    };

    hkAabb m_domain;
};
}

namespace hkcdSimdTree
{
struct LeafCollector
{
    hkUint8 m_pad0[0x10];
};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        enum Type
        {
            INVALID,
            TRIANGLE,
            QUAD,
            CUSTOM
        };

        __forceinline Type getType() const
        {
            const int d = m_indices[3];
            const int c = m_indices[2];
            const int b = m_indices[1];
            const int a = m_indices[0];
            if (d == c)
            {
                if (c == b)
                {
                    return CUSTOM;
                }
                return TRIANGLE;
            }
            if (a == 0xde && b == 0xad && c == 0xde && d == 0xad)
            {
                return INVALID;
            }
            return QUAD;
        }

        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
};

namespace hknpCompressedMeshShapeInternals
{
struct BaseUnaryQuery
{
    __forceinline hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(int primitiveIndex) const
    {
        return m_primitives[primitiveIndex].getType();
    }

    __forceinline hkUint32 getPrimitiveKey(int primitiveIndex) const
    {
        return (m_sectionIndex << 8) | (primitiveIndex << 1);
    }

    __forceinline const hkcdStaticMeshTreeBase::DataRun* getPrimitiveData(int primitiveIndex) const
    {
        const hkcdStaticMeshTreeBase::DataRun* runs = m_dataRuns;
        const hkcdStaticMeshTreeBase::DataRun* result = 0;
        int lo = 0;
        int hi = int(m_section->m_dataRuns & 0xff) - 1;
        int numRuns = hi - lo + 1;
        while (numRuns > 4)
        {
            const int mid = (lo + hi) >> 1;
            const int delta = primitiveIndex - runs[mid].m_index;
            if (delta >= 0)
            {
                if (delta < runs[mid].m_count)
                {
                    return &runs[mid];
                }
                lo = mid + 1;
            }
            else
            {
                hi = mid;
            }
            numRuns = hi - lo + 1;
        }
        const hkcdStaticMeshTreeBase::DataRun* run = &runs[lo];
        for (int i = 0; i < numRuns; i++, run++)
        {
            const int delta = primitiveIndex - run->m_index;
            if (delta >= 0 && delta < run->m_count)
            {
                result = run;
                break;
            }
        }
        return result;
    }

    hkVector4f m_sharedOffset;
    hkVector4f m_sharedScale;
    hkVector4f m_packedOffset;
    hkVector4f m_packedScale;
    const hknpCompressedMeshShapeTree* m_tree;
    const hkcdStaticMeshTreeBase::Section* m_section;
    const hkcdStaticMeshTreeBase::Primitive* m_primitives;
    const hkUint32* m_packedVertices;
    const hkUint64* m_sharedVertices;
    const hkUint16* m_sharedVerticesIndex;
    const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
    int m_numPackedVertices;
    hkUint32 m_sectionIndex;
    int m_lastSectionIndex;
    hkUint8 m_pad74[0xc];
    int m_keyShift;
    hkUint8 m_pad84[0xc];
};

template <typename COLLECTOR>
struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
{
    __forceinline hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf)
    {
        return processLeaf(leaf.m_node->getData());
    }

    hkUint32 processLeafNmp(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, hkAabb* nmpAabb);

    __forceinline hkUint32 processLeaf(int primitiveIndex);

    __forceinline bool filterPrimitiveKey(hkUint32 primitiveKey) const
    {
        const hknpShapeKeyMask* shapeKeyMask = m_targetShapeInfo->m_shapeKeyMask;
        return !shapeKeyMask || shapeKeyMask->isShapeKeyEnabled(primitiveKey << m_keyShift);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        const hknpQueryFilterData& queryFilterData, const hknpQueryFilterData& targetFilterData, COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_queryBodyInfo.m_shapeMaterialId = queryFilterData.m_materialId;
        hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = queryFilterData.m_collisionFilterInfo;
        hit.m_queryBodyInfo.m_shapeUserData = queryFilterData.m_userData;
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
        hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
        hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
        collector->addHit(hit);
    }

    static __forceinline void addHit(const hknpBody* queryBody, const hknpBody* targetBody, hkUint32 shapeKey,
        COLLECTOR* collector)
    {
        hknpCollisionResult hit;
        hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
        hit.m_queryBodyInfo.m_bodyId = getBodyIdOrInvalid(queryBody);
        hit.m_hitBodyInfo.m_bodyId = getBodyIdOrInvalid(targetBody);
        hit.m_hitBodyInfo.m_shapeKey = shapeKey;
        collector->addHit(hit);
    }

    hknpCollisionQueryContext* m_queryContext;
    const hknpAabbQuery* m_query;
    const hknpShapeQueryInfo* m_queryShapeInfo;
    const hknpCompressedMeshShape* m_targetShape;
    const hknpShapeQueryInfo* m_targetShapeInfo;
    const hknpShapeTagCodec* m_shapeTagCodec;
    const hknpQueryFilterData* m_targetShapeFilterData;
    hkPadSpu<COLLECTOR*> m_collector;
};
}

template <typename COLLECTOR>
__forceinline hkUint32 hknpCompressedMeshShapeInternals::AabbOverlaps<COLLECTOR>::processLeaf(int primitiveIndex)
{
    const hkcdStaticMeshTreeBase::Primitive::Type pType = getPrimitiveType(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::INVALID)
    {
        return 1;
    }

    int numKeys = 1;
    hkUint32 primitiveKey = getPrimitiveKey(primitiveIndex);
    if (pType == hkcdStaticMeshTreeBase::Primitive::QUAD)
    {
        if (!m_targetShape->m_quadIsFlat.getSize() || !m_targetShape->m_quadIsFlat.get(int(primitiveKey >> 1)))
        {
            numKeys = 2;
        }
    }

    for (int i = 0; i < numKeys; i++, primitiveKey++)
    {
        if (!filterPrimitiveKey(primitiveKey))
        {
            continue;
        }

        const hkUint32 targetShapeKey = m_targetShapeInfo->m_shapeKeyPath.makeKey(primitiveKey, m_tree->m_bitsPerKey);

        if (m_queryContext->m_shapeTagCodec)
        {
            const hkUint16 targetShapeTag = getPrimitiveData(primitiveIndex)->m_value;
            hknpQueryFilterData targetChildShapeFilterData = *m_targetShapeFilterData;
            m_shapeTagCodec->decode(targetShapeTag, hknpCollisionQueryType::QUERY_AABB, m_targetShapeInfo->m_body,
                m_targetShapeInfo->m_rootShape, m_targetShape, targetShapeKey, 0, &targetChildShapeFilterData);

            if (m_query->m_filter)
            {
                hknpCollisionFilter::FilterInput shapeFilterInputA;
                shapeFilterInputA.m_filterData = m_query->m_filterData;
                shapeFilterInputA.m_body = m_queryShapeInfo->m_body;
                shapeFilterInputA.m_rootShape = m_queryShapeInfo->m_rootShape;
                shapeFilterInputA.m_parentShape = m_queryShapeInfo->m_parentShape;
                shapeFilterInputA.m_shapeKey = m_queryShapeInfo->m_shapeKeyPath.getKey();
                shapeFilterInputA.m_shape = 0;

                hknpCollisionFilter::FilterInput shapeFilterInputB;
                shapeFilterInputB.m_filterData = targetChildShapeFilterData;
                shapeFilterInputB.m_body = m_targetShapeInfo->m_body;
                shapeFilterInputB.m_rootShape = m_targetShapeInfo->m_rootShape;
                shapeFilterInputB.m_parentShape = m_targetShape;
                shapeFilterInputB.m_shapeKey = targetShapeKey;
                shapeFilterInputB.m_shape = 0;

                if (!m_query->m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true,
                        shapeFilterInputA, shapeFilterInputB))
                {
                    continue;
                }
            }

            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_query->m_filterData,
                targetChildShapeFilterData, m_collector);
        }
        else
        {
            addHit(m_queryShapeInfo->m_body, m_targetShapeInfo->m_body, targetShapeKey, m_collector);
        }
    }
    return 1;
}

// src: PC_PDB_2019 0x1415fa1a0
template <>
hkUint32 hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector>::processLeafNmp(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& leaf, hkAabb* nmpAabb)
{
    return processLeaf(leaf);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_AabbOverlaps_processLeafNmp_hknpCompressedMeshShape_2

// @f4 0x1415ff550
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToConvexQueryUnscaled_processSimdTreeLeaf {
// src: PC_PDB_2019 0x1415ff550
// hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled::processSimdTreeLeaf: switch the section
// cache to the leaf's section when needed, process the primitive, and return the squared early-out distance.
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
        hkArray<Codec3Axis4> m_nodes;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
        hkArray<Codec3Axis5> m_nodes;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes): node AABB, then the leaf value.
        struct Slot
        {
            hkAabb m_aabb;
            int m_index;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };

        hkAabb m_domain;
    };
};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        hkUint8 m_indices[4];
    };

    struct DataRun
    {
        hkUint16 m_value;
        hkUint8 m_index;
        hkUint8 m_count;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        hkReal m_codecParms[6];
        hkUint32 m_firstPackedVertex;
        hkUint32 m_sharedVertices;
        hkUint32 m_primitives;
        hkUint32 m_dataRuns;
        hkUint8 m_numPackedVertices;
        hkUint8 m_numSharedIndices;
        hkUint16 m_leafIndex;
        hkUint8 m_page;
        hkUint8 m_flags;
        hkUint8 m_layerData;
        hkUint8 m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    hkUint32 m_maxKeyValue;
    hkUint32 m_pad3c;
    hkArray<Section> m_sections;
    hkArray<Primitive> m_primitives;
    hkArray<hkUint16> m_sharedVerticesIndex;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTreeBase
{
    hkArray<hkUint32> m_packedVertices;
    hkArray<hkUint64> m_sharedVertices;
    hkArray<DataRun> m_primitiveDataRuns;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in for the unary query's section cache (layout as in the matched processSubTree queries).
    struct GetClosestPointsToConvexQueryBase
    {
        __forceinline void setSection(int sectionIndex)
        {
            if (sectionIndex != m_sectionIndex || m_lastSectionIndex != sectionIndex)
            {
                const hknpCompressedMeshShapeTree* tree = m_tree;
                m_section = &tree->m_sections[sectionIndex];
                m_lastSectionIndex = sectionIndex;
                m_sectionIndex = sectionIndex;
                const hkcdStaticMeshTreeBase::Section* section = m_section;
                m_packedVertices = tree->m_packedVertices.begin() + section->m_firstPackedVertex;
                m_sharedVertices = tree->m_sharedVertices.begin() + (section->m_page << 16);
                m_sharedVerticesIndex = tree->m_sharedVerticesIndex.begin() + (section->m_sharedVertices >> 8);
                m_dataRuns = tree->m_primitiveDataRuns.begin() + (section->m_dataRuns >> 8);
                m_numPackedVertices = section->m_sharedVertices & 0xff;
                m_primitives = tree->m_primitives.begin() + (section->m_primitives >> 8);
                m_packedOffset.load<4, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[0]);
                m_packedScale.load<3, HK_IO_NATIVE_ALIGNED>(&section->m_codecParms[3]);
                m_packedScale.zeroComponent<3>();
                m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices & 0xff);
            }
        }

        hkUint32 processLeaf(int primitiveIndex);

        hkVector4 m_sharedOffset;
        hkVector4 m_sharedScale;
        hkVector4 m_packedOffset;
        hkVector4 m_packedScale;
        const hknpCompressedMeshShapeTree* m_tree;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const hkUint32* m_packedVertices;
        const hkUint64* m_sharedVertices;
        const hkUint16* m_sharedVerticesIndex;
        const hkcdStaticMeshTreeBase::DataRun* m_dataRuns;
        int m_numPackedVertices;
        int m_sectionIndex;
        int m_lastSectionIndex;
        hkUint8 m_pad84[0xa4];
        hknpCollisionQueryCollector* m_collector;
    };

    struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
    {
        hkUint32 processSimdTreeLeaf(hkUint32 leafKey, const hkAabb& leafAabb, hkSimdReal& closestDistanceSquaredOut);
    };
}

hkUint32 hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryUnscaled::processSimdTreeLeaf(
    hkUint32 leafKey, const hkAabb& leafAabb, hkSimdReal& closestDistanceSquaredOut)
{
    const int sectionIndex = leafKey >> 8;
    const int primitiveIndex = (leafKey >> 1) & 0x7f;
    setSection(sectionIndex);
    const hkUint32 result = processLeaf(primitiveIndex);
    hkSimdReal distance;
    distance.setMax(hkSimdReal::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutHitFraction);
    closestDistanceSquaredOut = distance * distance;
    return result;
}
}   // namespace ns_hknpCompressedMeshShapeInternals_GetClosestPointsToConvexQueryUnscaled_processSimdTreeLeaf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141602000
namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_setSize_int_u_char {
struct hkByteArray
{
    char* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(int* result, void* info, hkByteArray* array, int newCapacity, int elemSize);

void hkArray_unsigned_char_hkContainerHeapAllocator_setSize(hkByteArray* array, int newSize, const char* fill)
{
    int capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        int result;
        int doubled = capacity * 2;
        int newCap = newSize < doubled ? doubled : newSize;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, array, newCap, 1);
    }
    int count = newSize - array->size;
    char* p = array->data + array->size;
    for (int i = 0; i < count; ++i)
        p[i] = *fill;
    array->size = newSize;
}
}   // namespace ns_hkArray_unsigned_char_hkContainerHeapAllocator_setSize_int_u_char

// @f4 0x141602090
namespace ns_hkArray_int_hkContainerHeapAllocator_setSize_int {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_int_hkContainerHeapAllocator_setSize(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 4);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_setSize_int

// @f4 0x1416020f0
namespace ns_hkArray_setSize_hknpCompressedMeshShape {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_setSize_hknpCompressedMeshShape(hkArray8* self, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_setSize_hknpCompressedMeshShape

// @f4 0x141602190
namespace ns_hkArray_setSize_hknpCompressedMeshShape_2 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { uint64_t* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_setSize_hknpCompressedMeshShape_2(hkArray8* self, int numElem, const uint64_t& fill) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    int oldSize = self->m_size;
    int count = numElem - oldSize;
    uint64_t* dst = &self->m_data[oldSize];
    for (int i = 0; i < count; ++i) {
        dst[i] = fill;
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_setSize_hknpCompressedMeshShape_2

// @f4 0x141602230
namespace ns_hkArray_hkcdStaticTree_Codec3Axis4_hkContainerHeapAllocator_setSize {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_hkcdStaticTree_Codec3Axis4_hkContainerHeapAllocator_setSize(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 4);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_hkcdStaticTree_Codec3Axis4_hkContainerHeapAllocator_setSize

// @f4 0x141602290
namespace ns_hkArray_hkcdStaticTree_Codec3Axis5_hkContainerHeapAllocator_setSize {
struct hkArray
{
    char* data;                 // 0x00
    int size;                   // 0x08
    int capacityAndFlags;       // 0x0c
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(int* result, void* info, hkArray* array, int newCapacity, int elemSize);

void hkArray_hkcdStaticTree_Codec3Axis5_hkContainerHeapAllocator_setSize(hkArray* array, int newSize)
{
    int capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < newSize)
    {
        int result;
        int doubled = capacity * 2;
        int newCap = newSize < doubled ? doubled : newSize;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, array, newCap, 5);
    }
    array->size = newSize;
}
}   // namespace ns_hkArray_hkcdStaticTree_Codec3Axis5_hkContainerHeapAllocator_setSize

// @f4 0x1416022f0
namespace ns_hkArray_hkcdStaticMeshTreeBase_Links_hkContainerHeapAllocator_setSize {
// hkArray<hkcdStaticMeshTreeBase::Links, hkContainerHeapAllocator>::setSize (0x1416022f0): the header's force-inlined
// setSize (hkArrayBase::_setSize: reserve, then default-construct the new links) kept out of line for this array.

enum
{
    HK_INVALID_INDEX = -1
};

// Three links of a static mesh tree node; a new node is unlinked (all -1).
struct hkcdStaticMeshTreeBase
{
    struct Links
    {
        hkInt32 m_parent;
        hkInt32 m_left;

        // Q14: the constructor stores the right link one byte at a time, so the field is also declared as four bytes.
        union
        {
            hkInt32 m_right;
            struct
            {
                hkUint8 m_rightByte0;
                hkUint8 m_rightByte1;
                hkUint8 m_rightByte2;
                hkUint8 m_rightByte3;
            };
        };

        Links() : m_parent(HK_INVALID_INDEX), m_left(HK_INVALID_INDEX), m_rightByte0(0xff), m_rightByte1(0xff),
                  m_rightByte2(0xff), m_rightByte3(0xff) {}
    };
};

// The links array; its out-of-line copy of the header's force-inlined setSize is 0x1416022f0.
struct hkcdLinksArray : hkArray<hkcdStaticMeshTreeBase::Links, hkContainerHeapAllocator>
{
    void hkArray_hkcdStaticMeshTreeBase_Links_hkContainerHeapAllocator_setSize(int size);
};

// hkArray<hkcdStaticMeshTreeBase::Links, hkContainerHeapAllocator>::setSize, kept out of line for this array.
void hkcdLinksArray::hkArray_hkcdStaticMeshTreeBase_Links_hkContainerHeapAllocator_setSize(int size)
{
    hkArrayBase<hkcdStaticMeshTreeBase::Links>::_reserve(AllocatorType().get(this), size);

    // Q14: the new links are constructed by an unsigned index; the signed count only guards the loop.
    int count = size - m_size;
    hkcdStaticMeshTreeBase::Links* t = m_data + m_size;
    if (count > 0)
    {
        for (unsigned int i = 0; i < (unsigned int)count; ++i)
        {
            new (t + i) hkcdStaticMeshTreeBase::Links();
        }
    }
    m_size = size;
}
}   // namespace ns_hkArray_hkcdStaticMeshTreeBase_Links_hkContainerHeapAllocator_setSize

// @f4 0x141602380
namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_setSize {
struct ArrayAllocator;
struct ConstraintRecord;
struct ConstraintArray;

extern ArrayAllocator hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(int32_t* result, ArrayAllocator* allocator,
                  ConstraintArray* array, int32_t capacity, int32_t elementSize);

struct ConstraintArray
{
    ConstraintRecord* entries;
    int32_t size;
    int32_t capacityAndFlags;

    void hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_setSize(int32_t count);
};

void ConstraintArray::hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_setSize(int32_t count)
{
    const int32_t capacity = capacityAndFlags & 0x3fffffff;
    if (capacity < count)
    {
        const int32_t grownCapacity = capacity * 2;
        int32_t result;
        hkArrayUtil_reserve(&result, &hkContainerHeapAllocator_s_alloc, this,
                      count < grownCapacity ? grownCapacity : count, 0x70);
    }
    size = count;
}
}   // namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_setSize

// @f4 0x1416023e0
namespace ns_hkArray_setSize_hknpCompressedMeshShape_3 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_setSize_hknpCompressedMeshShape_3(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 4);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_setSize_hknpCompressedMeshShape_3

// @f4 0x141602440
namespace ns_hkArray_setSize_hknpCompressedMeshShape_4 {
struct SizedArray {
    void* data;
    int32_t size;
    uint32_t capacityAndFlags;
};

struct GrowResult {
    uint32_t status;
};

extern const uint8_t hkContainerHeapAllocator_s_alloc[];
void hkArrayUtil_reserve(GrowResult* result, const void* heap, SizedArray* array, int32_t capacity, uint32_t elementSize);

// Sets the array's size, first growing the 12-byte-element buffer (at least doubling it) when needed.
void hkArray_setSize_hknpCompressedMeshShape_4(SizedArray* array, int32_t size) {
    int32_t capacity = static_cast<int32_t>(array->capacityAndFlags & 0x3fffffff);
    if (capacity < size) {
        int32_t doubled = capacity * 2;
        GrowResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, array, size < doubled ? doubled : size, 12);
    }
    array->size = size;
}
}   // namespace ns_hkArray_setSize_hknpCompressedMeshShape_4

// @f4 0x1416024a0
namespace ns_hkArray_hkcdStaticMeshTreeBase_Section_hkContainerHeapAllocator_setSize {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    // Resizes to n elements, destroying removed ones and default-constructing new ones.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1416024a0
    void setSize(int n)
    {
        this->_setSize(Allocator::get(this), n);
    }

    hkArray()
    {
        this->m_data = 0;
        this->m_size = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }

    ~hkArray()
    {
        this->_clearAndDeallocate(Allocator::get(this));
    }
};


class hkVector4f
{
public:
    void setNeg4(const hkVector4f& v)
    {
        __m128i mask = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 0x1);
        mask = _mm_shuffle_epi32(mask, 0x0);
        m_quad = _mm_xor_ps(_mm_castsi128_ps(mask), v.m_quad);
    }

    __m128 m_quad;
};

// The (HK_REAL_MAX x4) hkVector4f constant in the game's data.
extern const hkVector4f g_vectorfConstants_33_m128_f32_0;

class hkAabb
{
public:
    void setEmpty()
    {
        m_min.m_quad = g_vectorfConstants_33_m128_f32_0.m_quad;
        m_max.setNeg4(m_min);
    }

    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdStaticTree
{
    // A 4-byte compressed tree node.
    struct Codec3Axis4
    {
        unsigned char m_xyz[3];
        unsigned char m_data;
    };
}

class hkcdStaticMeshTreeBase
{
public:
    struct Section
    {
        Section()
        {
            m_domain.setEmpty();
        }

        hkArray<hkcdStaticTree::Codec3Axis4, hkContainerHeapAllocator> m_nodes;
        hkAabb                                                         m_domain;
        uint64_t                                                       unk30;
        uint64_t                                                       unk38;
        uint64_t                                                       unk40;
        uint64_t                                                       unk48;
        uint64_t                                                       unk50;
        uint64_t                                                       unk58;
    };
};

template void hkArray<hkcdStaticMeshTreeBase::Section, hkContainerHeapAllocator>::setSize(int n);
}   // namespace ns_hkArray_hkcdStaticMeshTreeBase_Section_hkContainerHeapAllocator_setSize

// @f4 0x1416025e0
namespace ns_hkArray_setSize_hknpCompressedMeshShape_5 {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_setSize_hknpCompressedMeshShape_5(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_setSize_hknpCompressedMeshShape_5

// @f4 0x141602640
namespace ns_hkArray_setSize_hknpCompressedMeshShape_6 {
struct Allocator;extern Allocator hkContainerHeapAllocator_s_alloc;
struct Element {void* data;int count,capacity;Element():data(0),count(0),capacity(-1){}void hkMapBase_clearAndDeallocate_hkMap(Allocator*);void hkMapBase_dtor_hkMap();~Element(){hkMapBase_clearAndDeallocate_hkMap(&hkContainerHeapAllocator_s_alloc);hkMapBase_dtor_hkMap();}};
struct Array_hkArray_setSize_hknpCompressedMeshShape_6;void hkArrayUtil_reserve(int*,Allocator*,Array_hkArray_setSize_hknpCompressedMeshShape_6*,int,int);
struct Array_hkArray_setSize_hknpCompressedMeshShape_6 {Element* data;int count,capacity;void hkArray_setSize_hknpCompressedMeshShape_6(int);};
void Array_hkArray_setSize_hknpCompressedMeshShape_6::hkArray_setSize_hknpCompressedMeshShape_6(int n){int cap=capacity&0x3fffffff;if(cap<n){int twice=cap*2;int next=n<twice?twice:n;int status;hkArrayUtil_reserve(&status,&hkContainerHeapAllocator_s_alloc,this,next,16);}int removed=count-n;Element* end=data+n;while(--removed>=0)end[removed].~Element();int added=n-count;Element* first=data+count;for(int i=0;i<added;++i)new(first+i)Element;count=n;}
}   // namespace ns_hkArray_setSize_hknpCompressedMeshShape_6

// @f4 0x141602720
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_setSize_int {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_hkVector4f_hkContainerHeapAllocator_setSize(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_setSize_int

// @f4 0x141602780
namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_setSize_int {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];
extern "C" void hkArrayUtil_reserve(int32_t* res, const void** alloc, void* arr, int numElem, int elemSize);
struct hkArray16 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
void hkArray_unsigned_int64_hkContainerHeapAllocator_setSize(hkArray16* self, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int32_t res;
        int cap2 = cap + cap;
        hkArrayUtil_reserve(&res, hkContainerHeapAllocator_s_alloc, self, (numElem < cap2) ? cap2 : numElem, 8);
    }
    self->m_size = numElem;
}
}   // namespace ns_hkArray_unsigned_int64_hkContainerHeapAllocator_setSize_int
