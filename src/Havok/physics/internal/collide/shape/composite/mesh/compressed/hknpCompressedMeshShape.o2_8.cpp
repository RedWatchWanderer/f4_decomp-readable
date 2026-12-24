// Functions of Havok/physics/internal/collide/shape/composite/mesh/compressed/hknpCompressedMeshShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <stdlib.h>

// @f4 0x14157b2c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShape_getShapeKeys {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" const unsigned int hknpShapeKeyPath_usedBitsMaskTable[];   // src: reasoned parent key prefix masks

// src: reasoned compressed tree storage layout
namespace hkcdStaticTree
{
    struct Codec3Axis
    {
        unsigned char m_x;
        unsigned char m_y;
        unsigned char m_z;
    };

    struct Codec3Axis4 : public Codec3Axis
    {
        unsigned char m_data;
    };

    struct Codec3Axis5 : public Codec3Axis
    {
        unsigned char m_hiData;
        unsigned char m_loData;
    };

    template <typename CodecType>
    class DynamicStorage
    {
    public:
        typedef CodecType Node;
        hkArray<CodecType, hkContainerHeapAllocator> m_nodes;
    };

    typedef DynamicStorage<Codec3Axis4> DynamicStorage4;
    typedef DynamicStorage<Codec3Axis5> DynamicStorage5;

    template <typename StorageType>
    class Tree : public StorageType
    {
    public:
        hkAabb m_domain;
    };
}

// src: PC_PDB_2019 mesh tree symbols and reasoned primitive layout
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
    struct Primitive
    {
        enum Type
        {
            INVALID = 0,
            TRIANGLE = 1,
            QUAD = 2,
            CUSTOM = 3,
            NUM_TYPES = 4
        };

        Type getType() const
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

        unsigned char m_indices[4];
    };

    struct ExpandedPrimitiveKey
    {
        ExpandedPrimitiveKey(unsigned int primitiveKey)
        {
            m_section = primitiveKey >> 8;
            m_primitive = (primitiveKey >> 1) & 0x7f;
            m_triangle = primitiveKey & 1;
        }

        int m_section;
        int m_primitive;
        int m_triangle;
    };

    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
        struct SharedVertices
        {
            unsigned int m_data;
        };

        struct Primitives
        {
            unsigned __int64 getFirst() const { return static_cast<unsigned __int64>(m_data) >> 8; }
            const Primitive* begin(const Primitive* base) const { return base + getFirst(); }
            unsigned int m_data;
        };

        struct DataRuns
        {
            unsigned int m_data;
        };

        float m_codecParms[6];
        unsigned int m_firstPackedVertex;
        SharedVertices m_sharedVertices;
        Primitives m_primitives;
        DataRuns m_dataRuns;
        unsigned char m_numPackedVertices;
        unsigned char m_numSharedIndices;
        unsigned short m_leafIndex;
        unsigned char m_page;
        unsigned char m_flags;
        unsigned char m_layerData;
        unsigned char m_unusedData;
    };

    int m_numPrimitiveKeys;
    int m_bitsPerKey;
    unsigned int m_maxKeyValue;
    hkArray<Section, hkContainerHeapAllocator> m_sections;
    hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
    hkArray<unsigned short, hkContainerHeapAllocator> m_sharedVerticesIndex;
};

// src: PC_PDB_2019 mesh tree specialization
struct hknpCompressedMeshShapeTreeDataRun;

template <typename KeyType, typename PlayerType, int NumBits0, int NumBits1>
struct hkcdStaticMeshTreeCommonConfig
{
};

template <typename ConfigType, typename DataRunType>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
    unsigned int getFirstKey() const
    {
        return m_sections.getSize() ? 0 : 0xffffffff;
    }

    // src: PC_PDB_2019 0x1415e6310
    unsigned int getNextKey(unsigned int primitiveKey) const;

    hkcdStaticMeshTreeBase::Primitive::Type getPrimitiveType(unsigned int primitiveKey) const
    {
        hkcdStaticMeshTreeBase::ExpandedPrimitiveKey expKey(primitiveKey);
        const hkcdStaticMeshTreeBase::Primitive* primitives = 0;
        const Section* section = expKey.m_section != -1 ? &m_sections[expKey.m_section] : 0;
        if (expKey.m_section != -1)
        {
            primitives = m_primitives.begin() + section->m_primitives.getFirst();
        }
        return primitives[expKey.m_primitive].getType();
    }


};


typedef hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21> MeshConfig;
typedef hkcdStaticMeshTree<MeshConfig, hknpCompressedMeshShapeTreeDataRun> MeshTree;

struct hknpCompressedMeshShapeTree : public MeshTree
{
};

// src: PC_PDB_2019 shape key path type and reasoned prefix encoding
struct hknpShapeKeyPath
{
    unsigned int makeKey(unsigned int subKey, int numSubKeyBits) const
    {
        const int size = m_size;
        const unsigned int numBits = size + numSubKeyBits;
        const unsigned __int64 shift = 32ull - numBits;
        return (((subKey + 1) << shift) - 1) | (hknpShapeKeyPath_usedBitsMaskTable[size] & m_key);
    }

    unsigned int m_key;
    int m_size;
};

// src: RTTI and PC_PDB_2019 mask implementations
struct hknpShapeKeyMask : public hkBaseObject
{
public:
    virtual void setShapeKeyEnabled(unsigned int key, bool enabled) = 0;
    virtual bool commitChanges() = 0;
    virtual bool isShapeKeyEnabled(unsigned int key) const = 0;
    virtual int calcSize() const = 0;
};

template <typename ElementType>
struct hknpSparseCompactMap
{
    // src: reasoned compact-map layout for the edge welding data
    const unsigned int* m_primaryKeyTable;
    const unsigned short* m_secondaryKeyTable;
    const ElementType* m_values;
    int m_primaryKeyCount;
    int m_secondaryKeyCount;
    int m_valueCount;
};

// src: PC_PDB_2019 shape hierarchy and GetShapeKeysConfig layout
class hknpShape : public hkReferencedObject
{
public:
    struct GetShapeKeysConfig
    {
        hknpShapeKeyPath m_parentShapeKeyPath;
        const hknpShapeKeyMask* m_mask;
        int m_levelOfDetail;
    };

    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    void* m_properties;
    unsigned int m_shapeInfo;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned int m_shapeTagCodecInfo;

};

class hknpCompressedMeshShapeData : public hkReferencedObject
{
public:
    hknpCompressedMeshShapeTree m_meshTree;
};

class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
    virtual int getShapeKeys(unsigned int* shapeKeysOut, int capacity, unsigned int previousKey, const hknpShape::GetShapeKeysConfig& config) const;

    unsigned int getPrimitiveKey(unsigned int shapeKey) const
    {
        return shapeKey >> (unsigned char)(32 - m_numShapeKeyBits);
    }

    hknpCompressedMeshShapeData* m_data;
};

// src: PC_PDB_2019 0x14157b2c0
int hknpCompressedMeshShape::getShapeKeys(unsigned int* shapeKeysOut, int capacity, unsigned int previousKey, const hknpShape::GetShapeKeysConfig& config) const
{
    const hknpCompressedMeshShapeData* data = m_data;
    int numKeysInBuffer = 0;
    unsigned int primitiveKey = previousKey == 0xffffffff
        ? data->m_meshTree.getFirstKey()
        : data->m_meshTree.getNextKey(getPrimitiveKey(previousKey));

    for (;;)
    {
        while (primitiveKey != 0xffffffff)
        {
            if (data->m_meshTree.getPrimitiveType(primitiveKey) != hkcdStaticMeshTreeBase::Primitive::INVALID)
            {
                break;
            }
            primitiveKey = data->m_meshTree.getNextKey(primitiveKey);
        }
        if (primitiveKey == 0xffffffff)
        {
            return numKeysInBuffer;
        }

        if (!config.m_mask ||
            config.m_mask->isShapeKeyEnabled(((primitiveKey + 1) << static_cast<unsigned char>(32 - m_numShapeKeyBits)) - 1))
        {
            *shapeKeysOut = config.m_parentShapeKeyPath.makeKey(primitiveKey, m_numShapeKeyBits);
            ++numKeysInBuffer;
            if (numKeysInBuffer == capacity)
            {
                return capacity;
            }
            ++shapeKeysOut;

            data = m_data;
            primitiveKey = m_data->m_meshTree.getNextKey(primitiveKey);
        }
        else
        {
            data = m_data;
            primitiveKey = data->m_meshTree.getNextKey(primitiveKey);
        }
    }
}


static_assert(offsetof(hknpCompressedMeshShape, m_data) == 0x60, "mesh data");
static_assert(offsetof(hknpShape, m_numShapeKeyBits) == 0x12, "key bits");
static_assert(offsetof(hknpCompressedMeshShapeData, m_meshTree) == 0x10, "tree");
static_assert(offsetof(MeshTree, m_sections) == 0x40, "sections");
static_assert(offsetof(MeshTree, m_primitives) == 0x50, "primitives");
static_assert(offsetof(hkcdStaticMeshTreeBase::Section, m_primitives) == 0x50, "section primitives");
static_assert(sizeof(hkcdStaticMeshTreeBase::Primitive) == 4, "primitive stride");
static_assert(offsetof(hknpShape::GetShapeKeysConfig, m_mask) == 8, "mask");
static_assert(offsetof(hknpShapeKeyPath, m_size) == 4, "key size");
static_assert(sizeof(hkcdStaticMeshTreeBase::Section) == 0x60, "section stride");
static_assert(offsetof(hknpShapeKeyPath, m_key) == 0, "path prefix");
static_assert(offsetof(hknpShape::GetShapeKeysConfig, m_parentShapeKeyPath) == 0, "parent path");
static_assert(sizeof(hknpShapeKeyPath) == 8, "path size");
}   // namespace ns_hknpCompressedMeshShape_getShapeKeys
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415824c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCastShapeFuncs_castShapeConvex_hknpCompressedMeshShape {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyIdDiscriminant {};
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;

struct hknpMaterialIdDiscriminant {};
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;             // 0x00
    hkUint16 m_pad02;                        // 0x02
    hkUint32 m_collisionFilterInfo;          // 0x04
    hkUint64 m_userData;                     // 0x08
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};

struct hknpShapeKeyPath {
    hkUint32 m_key;  // 0x00
    hkInt32 m_size;  // 0x04
};

class hknpBody {
public:
    hkTransformf m_transform;                 // 0x00
    hkUint32 m_flags;                         // 0x40
    hkUint32 m_collisionFilterInfo;           // 0x44
    const class hknpShape* m_shape;           // 0x48
    hkUint8 m_aabb[16];                       // 0x50
    hknpBodyId m_id;                          // 0x60
    __forceinline hknpBodyId getId() const { return m_id; }
    hkUint8 m_pad64[0x2c];                    // 0x64
};

class hkcdVertex : public hkVector4f {
};

struct hkRelArrayHeader {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape {
public:
    hkUint8 m_pad00[0x14];                    // 0x00
    hkFloat32 m_convexRadius;                 // 0x14
    hkUint8 m_pad18[0x18];                    // 0x18
    union {
        struct {
            hkUint16 m_numVertices;                   // 0x30
            hkUint16 m_verticesOffset;                // 0x32
        };
        hkRelArrayHeader m_vertices;
    };

    __forceinline const hkcdVertex* getVertices() const {
        return m_vertices.begin();
    }
};

struct hknpShapeCastQuery : public hknpCollisionQuery {
    const hknpConvexShape* m_shape;           // 0x20
    hkUint8 m_pad28[0x18];                    // 0x28
    hkVector4f m_ray;                         // 0x40
    hkUint8 m_pad50[0x10];                    // 0x50
    hkFloat32 m_maxExtraPenetration;          // 0x60
    hkFloat32 m_startFraction;                // 0x64
    hkFloat32 m_accuracy;                     // 0x68
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const class hknpShape* m_rootShape;       // 0x08
    const class hknpShape* m_parentShape;     // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const void* m_scalingInternals;           // 0x28
    hkFloat32 m_scaledRadius;                 // 0x30
    hkBool32 m_isScaled;                      // 0x34
    hkUint64 m_pad38;                         // 0x38
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;                  // 0x00
        hknpMaterialId m_shapeMaterialId;     // 0x04
        hkUint16 m_pad06;                     // 0x06
        hkUint32 m_shapeKey;                  // 0x08
        hkUint32 m_shapeCollisionFilterInfo;  // 0x0c
        hkUint64 m_shapeUserData;             // 0x10

        __forceinline BodyInfo()
            : m_bodyId(0x7fffffff)
            , m_shapeKey(0xffffffffU)
        {
            m_shapeMaterialId = hknpMaterialId(0xffff);
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }
    };

    hkVector4f m_position;                    // 0x00
    hkVector4f m_normal;                      // 0x10
    hkFloat32 m_fraction;                     // 0x20
    hkUint32 m_pad24;                         // 0x24
    BodyInfo m_queryBodyInfo;                 // 0x28
    BodyInfo m_hitBodyInfo;                   // 0x40
    hkUint64 m_queryType;                     // 0x58

    __forceinline hknpCollisionResult()
    {
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.402820018375656e38f;
    }
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;                                  // 0x10
    virtual void addHit(const hknpCollisionResult& hit) = 0;   // 0x18
    virtual bool hasHit() const = 0;                           // 0x20
    virtual int getNumHits() const = 0;                        // 0x28
    virtual const hknpCollisionResult* getHits() const = 0;    // 0x30

    hkInt32 m_numHits;                        // 0x08
    hkSimdFloat32 m_earlyOutThreshold;        // 0x10
};

namespace hkcdGsk {
    enum GetClosestPointStatus {
        GET_CLOSEST_POINT_STATUS_OK = 0
    };

    struct GetClosestPointInput {
        hkTransformf m_aTb;                   // 0x00
        hkUint32 m_enableGjk;                 // 0x40
        hkUint32 m_pad44[3];                  // 0x44
        hkSimdFloat32 m_maxDistance;          // 0x50
        hkFloat32 m_tolerance;                // 0x60
        hkUint32 m_pad64[3];                  // 0x64
    };

    struct Cache {
        hkUint8 m_data[4];                    // 0x00
        hkUint8 m_gskFlags;                   // 0x04
    };

    struct GetClosestPointOutput {
        hkSimdFloat32 m_distance;             // 0x00
        hkVector4f m_normalInA;               // 0x10
        hkVector4f m_closestPointOnA;         // 0x20
    };

    GetClosestPointStatus __cdecl getClosestPoint(
        const hkcdVertex* vertsA,
        int numVertsA,
        const hkcdVertex* vertsB,
        int numVertsB,
        const GetClosestPointInput& input,
        Cache* __restrict cache,
        GetClosestPointOutput& output);
}

class hknpCollisionQueryContext;

extern "C" {
    extern const __m128 hkMath_hkSse_floatThree;
    extern const __m128 hkMath_hkSse_floatHalf;
}
static __forceinline __m128 quadRsqrt23(const __m128& r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    const __m128 he = _mm_mul_ps(_mm_load_ps(reinterpret_cast<const float*>(&hkMath_hkSse_floatHalf)), e);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(_mm_load_ps(reinterpret_cast<const float*>(&hkMath_hkSse_floatThree)), ree));
}

static __forceinline hkSimdFloat32 rsqrt23SetZero(const hkSimdFloat32& r)
{
    const __m128 equalsZero = _mm_cmple_ps(r.m_real, _mm_setzero_ps());
    hkSimdFloat32 rNonZero = r;
    const __m128 e = quadRsqrt23(rNonZero.m_real);
    hkSimdFloat32 out; out.m_real = _mm_andnot_ps(equalsZero, e);
    return out;
}

static __forceinline void setDiv12ZeroP_B(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    hkSimdFloat32 bNonZero = b;
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_real, z.m_real);
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP_B(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    hkVector4f bNonZero = b;
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(bNonZero.m_quad, z.m_real);
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkSimdFloat32& self, hkSimdFloat32Parameter a, hkSimdFloat32Parameter b, hkSimdFloat32Parameter z) {
    const hkSingleFloat32 equalsZero = _mm_cmpeq_ps(b.m_real, z.m_real);
    hkSimdFloat32 bNonZero = b;
    hkSingleFloat32 e;
    hkSimdReal_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_real = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void setDiv12ZeroP(hkVector4f& self, hkVector4fParameter a, hkVector4fParameter b, hkSimdFloat32Parameter z) {
    const hkQuadFloat32 equalsZero = _mm_cmpeq_ps(b.m_quad, z.m_real);
    hkVector4f bNonZero = b;
    hkQuadFloat32 e;
    hkVector4_AdvancedInterface::unrollf_setDiv<HK_ACC_12_BIT, HK_DIV_IGNORE>::apply(e, a, bNonZero);
    self.m_quad = _mm_andnot_ps(equalsZero, e);
}
static __forceinline void closestPointOnTriangleRef(
    const hkVector4f& p,
    const hkcdVertex* targetVerts,
    hkVector4f& closestPoint,
    hkSimdFloat32Parameter zeroParam)
{
    hkVector4f zeroVec;
    zeroVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_0>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MINUS_MAX>());
    hkVector4f oneVec;
    oneVec.setXYZ_W(
        hkVector4f::getConstant<HK_QUADREAL_1>(),
        hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());

    const hkVector4f v0 = targetVerts[0];
    const hkVector4f v1 = targetVerts[1];
    const hkVector4f v2 = targetVerts[2];

    hkVector4f e01; e01.setSub(v1, v0);
    hkVector4f e12; e12.setSub(v2, v1);
    hkVector4f e20; e20.setSub(v0, v2);
    hkVector4f p0; p0.setSub(p, v0);
    hkVector4f p2; p2.setSub(p, v2);
    hkVector4f p1; p1.setSub(p, v1);

    hkVector4f n; n.setCross(e01, e12);
    hkVector4f c0; c0.setCross(e01, p0);
    hkVector4f c1; c1.setCross(e12, p1);
    hkVector4f c2; c2.setCross(e20, p2);

    hkVector4f dots;
    hkVector4fUtil::dot3_3vs3(c0, n, c1, n, c2, n, dots);

    if (dots.greater(zeroVec).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        const hkSimdFloat32 nLenSq = n.lengthSquared<3>();
        const hkSimdFloat32 nDotP0 = n.dot<3>(p0);
        hkSimdFloat32 d;
        setDiv12ZeroP_B(d, nDotP0, nLenSq, zeroParam);
        closestPoint.setSubMul(p, n, d);
    } else {
        hkVector4f edgeLenSq;
        hkVector4fUtil::dot3_3vs3(e01, e01, e12, e12, e20, e20, edgeLenSq);
        hkVector4f edgeDots;
        hkVector4fUtil::dot3_3vs3(p0, e01, p1, e12, p2, e20, edgeDots);

        hkVector4f t;
        setDiv12ZeroP_B(t, edgeDots, edgeLenSq, zeroParam);
        hkVector4fComparison cmp = t.less(oneVec);
        t.setSelect(cmp, t, oneVec);
        t.setMax(zeroVec, t);

        hkVector4f d0; d0.setSubMul(p0, e01, t.getComponent<0>());
        hkVector4f d1; d1.setSubMul(p1, e12, t.getComponent<1>());
        hkVector4f d2; d2.setSubMul(p2, e20, t.getComponent<2>());

        const hkSimdFloat32 len0 = d0.lengthSquared<3>();
        const hkSimdFloat32 len1 = d1.lengthSquared<3>();
        hkVector4fComparison cmp01 = len0.less(len1);
        hkVector4f bestD;
        bestD.setSelect(cmp01, d0, d1);
        const hkSimdFloat32 lenBest = bestD.lengthSquared<3>();
        const hkSimdFloat32 len2 = d2.lengthSquared<3>();
        hkVector4fComparison cmp2 = lenBest.less(len2);
        bestD.setSelect(cmp2, bestD, d2);
        closestPoint.setSub(p, bestD);
    }
}

static __forceinline bool sphereVsTriangleStep(
    const hkTransformf& curBToA,
    const hkcdVertex* queryVerts,
    const hkcdVertex* targetVerts,
    const hkSimdFloat32& zero,
    const hkSimdFloat32& combinedRadius,
    const hkSimdFloat32& radB,
    hkSimdFloat32& bestFrac,
    hkVector4f& hitPos,
    hkVector4f& hitNormal)
{
    hkVector4f p;
    const hkVector4f qv0 = queryVerts[0];
    p.setMul(curBToA.getColumn<0>(), qv0.getComponent<0>());
    p.addMul(curBToA.getColumn<1>(), qv0.getComponent<1>());
    p.addMul(curBToA.getColumn<2>(), qv0.getComponent<2>());
    p.add(curBToA.getTranslation());
    hkVector4f closestPoint;
    closestPointOnTriangleRef(p, targetVerts, closestPoint, zero);
    hkVector4f normalInA;
    normalInA.setSub(p, closestPoint);
    const hkSimdFloat32 len2 = normalInA.lengthSquared<3>();
    const hkSimdFloat32 lenInv = rsqrt23SetZero(len2);
    normalInA.mul(lenInv);
    const hkSimdFloat32 rawDist = len2 * lenInv;
    hkSimdFloat32 dist;
    dist.setSub(rawDist, combinedRadius);
    if (dist >= bestFrac) {
        return false;
    }
    hitPos.setAddMul(closestPoint, normalInA, radB);
    hitNormal = normalInA;
    bestFrac = dist;
    return true;
}

static __forceinline void loadBothRadiiSwapOrder(
    hkFloat32 t, hkFloat32 q,
    hkSimdFloat32& combined, hkSimdFloat32& radB)
{
    __m128 tb = _mm_load_ss(&t);
    __m128 qa = _mm_load_ss(&q);
    qa = _mm_shuffle_ps(qa, qa, 0);
    tb = _mm_shuffle_ps(tb, tb, 0);
    radB.m_real = tb;
    combined.m_real = _mm_add_ps(qa, tb);
}

static __forceinline hkSimdFloat32 byvalFromFloat(hkFloat32 val)
{
    return hkSimdFloat32::fromFloat(val);
}

static __forceinline hkSimdFloat32 simdFromFloatVal(hkFloat32 val)
{
    hkSimdFloat32 r;
    r.m_real = _mm_set1_ps(val);
    return r;
}

static __forceinline const hkcdVertex* scaleVerticesPtr(
    const hkcdVertex* srcVerts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    hkcdVertex* dst = hkAllocateStack<hkcdVertex>(numVerts);
    const hkcdVertex* src = srcVerts;
    hkInt64 n = numVerts;
    if (numVerts > 0) {
        hkInt64 diff = reinterpret_cast<const char*>(dst) - reinterpret_cast<const char*>(src);
        do {
            hkVector4f v;
            v.setMul(*src, info.m_scale);
            v.add(info.m_offset);
            reinterpret_cast<hkcdVertex*>(const_cast<char*>(reinterpret_cast<const char*>(src) + diff))->setXYZ_W(v, *src);
            ++src;
            --n;
        } while (n != 0);
    }
    return dst;
}

static __forceinline void freeScaledVertices(
    const hkcdVertex* verts,
    int numVerts,
    const hknpShapeQueryInfo& info)
{
    if (info.m_isScaled) {
        hkDeallocateStack<hkcdVertex>(const_cast<hkcdVertex*>(verts), numVerts);
    }
}

static __forceinline void fillCollisionResult(
    hknpCollisionResult& hit,
    const hkVector4f& posLocal,
    const hkVector4f& normalLocal,
    hkSimdFloat32Parameter fraction,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkUint64 queryType)
{
    (void)targetShape;
    hit.m_queryType = queryType;
    hit.m_position._setTransformedPos(*targetShapeInfo.m_shapeToWorld, posLocal);
    hit.m_normal._setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), normalLocal);
    hit.m_fraction = fraction.getReal();
    {
        const hknpBodyId& qBodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_queryBodyInfo.m_bodyId = qBodyId;
    }
    hit.m_queryBodyInfo.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    {
        const hknpBodyId& tBodyId = targetShapeInfo.m_body ? targetShapeInfo.m_body->getId() : hknpBodyId(0x7fffffff);
        hit.m_hitBodyInfo.m_bodyId = tBodyId;
    }
    hit.m_hitBodyInfo.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetFilterData.m_userData;
}

// src: PC_PDB_2019 0x1415824c0
void hknpCastShapeFuncs_castShapeConvex_hknpCompressedMeshShape(
    hknpCollisionQueryContext* /*queryContext*/,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpConvexShape* targetShape,
    const hknpQueryFilterData& targetFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& bToA,
    bool /*queryAndTargetSwapped*/,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    bool hitFound = false;
    const hknpConvexShape* queryShape = query.m_shape;
    hkTransformf curBToA = bToA;
    hkSimdFloat32 bestFrac = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
    const hkcdVertex* queryVerts = queryShape->getVertices();
    int numTargetVerts = targetShape->m_numVertices;
    hkSimdFloat32 frac; frac.setZero();
    hkSimdFloat32 maxPen = byvalFromFloat(query.m_maxExtraPenetration);
    hkFloat32 targetRadius = targetShape->m_convexRadius;
    int numQueryVerts = queryShape->m_numVertices;
    hkVector4f hitNormal; hitNormal.setZero();
    hkSimdFloat32 zero; zero.setZero();
    hkFloat32 queryRadius = queryShape->m_convexRadius;
    hkVector4f hitPos; hitPos.setZero();
    const hkcdVertex* targetVerts = targetShape->getVertices();
    hkSimdFloat32 startThresh = byvalFromFloat(query.m_startFraction);
    if (queryShapeInfo.m_isScaled) {
        queryVerts = scaleVerticesPtr(queryVerts, numQueryVerts, queryShapeInfo);
        queryRadius = queryShapeInfo.m_scaledRadius;
    }
    if (targetShapeInfo.m_isScaled) {
        targetVerts = scaleVerticesPtr(targetVerts, numTargetVerts, targetShapeInfo);
        targetRadius = targetShapeInfo.m_scaledRadius;
    }

    int iter = 0;
    hkSimdFloat32 radB, combinedRadius;
    loadBothRadiiSwapOrder(targetRadius, queryRadius, combinedRadius, radB);

    do {
        if (numQueryVerts == 1 && numTargetVerts == 3) {
            if (!sphereVsTriangleStep(curBToA, queryVerts, targetVerts, zero, combinedRadius, radB, bestFrac, hitPos, hitNormal)) {
                break;
            }
        } else {
            hkcdGsk::GetClosestPointInput input;
            input.m_maxDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            input.m_aTb = curBToA;
            input.m_enableGjk = 1;
            input.m_tolerance = 1.4f;

            hkcdGsk::Cache cache;
            *reinterpret_cast<hkUint32*>(cache.m_data) = 0;
            cache.m_gskFlags = 0x41;

            hkcdGsk::GetClosestPointOutput output;
            hkcdGsk::GetClosestPointStatus st = hkcdGsk::getClosestPoint(
                targetVerts, numTargetVerts,
                queryVerts, numQueryVerts,
                input, &cache, output);
            hkSimdFloat32 dist;
            dist.setSub(output.m_distance, combinedRadius);
            if (st > 4 || dist >= bestFrac) {
                break;
            }
            hitPos.setSubMul(output.m_closestPointOnA, output.m_normalInA, radB);
            hitNormal.setNeg<4>(output.m_normalInA);
            bestFrac = dist;
        }

        hkSimdFloat32 accuracy = byvalFromFloat(query.m_accuracy);
        hkSimdFloat32 distWithAcc;
        distWithAcc.setAdd(bestFrac, accuracy);

        if (iter == 0 && startCollector != 0 && bestFrac <= startThresh) {
            hknpCollisionResult hit;
            fillCollisionResult(
                hit, hitPos, hitNormal, bestFrac,
                query, queryShapeInfo, targetShape, targetFilterData, targetShapeInfo, 4);
            startCollector->addHit(hit);
        }

        if (distWithAcc <= maxPen) {
            hitFound = true;
            break;
        }
        curBToA.getTranslation() = query.m_ray;
        hkSimdFloat32 proj = curBToA.getTranslation().dot<3>(hitNormal);
        if (proj >= zero) {
            break;
        }
        hkSimdFloat32 step;
        step.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(distWithAcc, proj);
        hkSimdFloat32 nextFrac;
        nextFrac.setSub(frac, step);
        if (nextFrac > collector->m_earlyOutThreshold) {
            break;
        }
        curBToA.getTranslation().mul(nextFrac);
        curBToA.getTranslation().add(bToA.getTranslation());
        frac = nextFrac;
        ++iter;
    } while (iter < 0x100);

    freeScaledVertices(targetVerts, numTargetVerts, targetShapeInfo);
    freeScaledVertices(queryVerts, numQueryVerts, queryShapeInfo);

    if (hitFound) {
        hknpCollisionResult hit;
        fillCollisionResult(
            hit, hitPos, hitNormal, frac,
            query, queryShapeInfo, targetShape, targetFilterData, targetShapeInfo, 2);
        collector->addHit(hit);
    }
}
}   // namespace ns_hknpCastShapeFuncs_castShapeConvex_hknpCompressedMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141585ae0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_FLOAT_MAX")
#pragma push_macro("HK_REAL_MAX")
namespace ns_hkcdStaticMeshTree_SubTree_VertexCounter_append {
// src: PC_PDB_2019 0x141585ae0 (hkcdStaticMeshTree::SubTree::VertexCounter::append, hknpCompressedMeshShape.obj)
//      Lineage: work/141585ae0/g14_manual/final.cpp + verified same-unit body work/1415e5280/final.cpp
//      (hknpCompressedMeshShapeInternals::GeometryProvider::getCustomPrimitiveInfos, 0x1415e5280).
// src: PC_PDB_2019 0x1415e5280 (hknpCompressedMeshShapeInternals::GeometryProvider::getCustomPrimitiveInfos,
//      compressed/hknpcompressedmeshshapeinternals.inl:67-192; layouts from the PDB facts in hklayout.h)
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1 SDK, Common/Base/Math/Functions/hkMathFuncs.h:21 and Common/Base/Math/Header/hkMathHeaderAliases2.h:117
#define HK_FLOAT_MAX 3.40282e+38f
#define HK_REAL_MAX HK_FLOAT_MAX

// src: PC_PDB_2019 (hknpShapeType::Enum, first enumerators)
struct hknpShapeType
{
	enum Enum { CONVEX = 0, CONVEX_POLYTOPE = 1, SPHERE = 2, CAPSULE = 3 };
};

// src: Havok 2014.1 SDK, Common/Base/Container/RelArray/hkRelArray.h and hkRelArray.inl:26-29,41-44,53-56
template <typename T>
class hkRelArray
{
	public:
		__forceinline hkUint16 getSize() const { return m_size; }
		__forceinline const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
		__forceinline const T& operator[](int index) const { const T* ptr = reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); return ptr[index]; }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// src: Havok 2014.1 SDK, Geometry/Internal/Types/hkcdVertex.h:14,27
class hkcdVertex : public hkVector4f
{
	public:
		__forceinline int getId() const { return getInt16W(); }
};

class hknpConvexShape;

// src: PC_PDB_2019 hknpShape (size 0x30)
class hknpShape : public hkReferencedObject
{
	public:
		enum FlagsEnum { IS_CONVEX_SHAPE = 1 };
		enum ScaleMode { SCALE_SURFACE = 0, SCALE_VERTICES = 1 };

		virtual ~hknpShape();
		virtual hknpShapeType::Enum getType() const;

		// shape/hknpshape.inl:146
		__forceinline const hknpConvexShape* asConvexShape() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;	// 0x10
		hkUint8 m_numShapeKeyBits;				// 0x12
		hkUint8 m_dispatchType;					// 0x13
		hkReal m_convexRadius;					// 0x14
		hkUint64 m_userData;					// 0x18
		void* m_properties;						// 0x20
		hkUint8 m_pad28[8];
};

// src: PC_PDB_2019 hknpConvexShape (size 0x40)
class hknpConvexShape : public hknpShape
{
	public:
		__forceinline const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }

		hkRelArray<hkcdVertex> m_vertices;	// 0x30
		hkUint8 m_pad34[0xc];
};

// shape/hknpshape.inl:146
__forceinline const hknpConvexShape* hknpShape::asConvexShape() const
{
	return m_flags.get(IS_CONVEX_SHAPE) ? static_cast<const hknpConvexShape*>(this) : 0;
}

// src: PC_PDB_2019 hknpConvexPolytopeShape (size 0x50)
class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:
		hkUint32 m_planes;		// 0x40 hkRelArray<hkVector4f>
		hkUint32 m_faces;		// 0x44
		hkUint32 m_indices;		// 0x48
		hkUint32 m_pad4c;
};

// src: PC_PDB_2019 hknpCapsuleShape (size 0x70)
class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:
		hkVector4f m_a;	// 0x50
		hkVector4f m_b;	// 0x60
};

// src: PC_PDB_2019 hknpDecoratorShape (size 0x40)
class hknpDecoratorShape : public hknpShape
{
	public:
		const hknpShape* m_coreShape;	// 0x30
		int m_coreShapeSize;			// 0x38
};

// src: PC_PDB_2019 hknpScaledConvexShapeBase (size 0x60)
class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
	public:
		hknpScaledConvexShapeBase(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode);

		// scaled/hknpscaledconvexshape.inl:86
		__forceinline void scaleVertex(const hkVector4f& vertex, hkVector4f& scaledVertexOut) const
		{
			scaledVertexOut.setAddMul(m_translation, vertex, m_scale);
		}

		hkVector4f m_scale;			// 0x40
		hkVector4f m_translation;	// 0x50
};

// src: PC_PDB_2019 hknpShapeInstance (size 0x80)
struct hknpShapeInstance
{
	enum Flags { HAS_TRANSLATION = 0x2, HAS_ROTATION = 0x4, HAS_SCALE = 0x8, FLIP_ORIENTATION = 0x10, SCALE_SURFACE = 0x20, IS_ENABLED = 0x40 };

	__forceinline const hkTransformf& getTransform() const { return m_transform; }
	__forceinline const hkVector4f& getScale() const { return m_scale; }
	__forceinline const hknpShape* getShape() const { return m_shape.val(); }
	__forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
	__forceinline hknpShape::ScaleMode getScaleMode() const
	{
		return (getFlags() & SCALE_SURFACE) ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
	}

	hkTransformf m_transform;			// 0x00
	hkVector4f m_scale;					// 0x40
	hkRefPtr<const hknpShape> m_shape;	// 0x50
	hkUint16 m_shapeTag;				// 0x58
	hkUint16 m_destructionTag;			// 0x5a
	hkUint8 m_padding[30];				// 0x5c
};

// src: PC_PDB_2019 hknpCompressedMeshShapeCinfo (size 0x38; virtual order from hknpDefaultCompressedMeshShapeCinfo's vftable)
class hknpCompressedMeshShapeCinfo
{
	public:
		virtual ~hknpCompressedMeshShapeCinfo();
		virtual int getNumVertices() const = 0;
		virtual int getNumTriangles() const = 0;
		virtual void getVertex(int vertexIndex, hkVector4f& vertexOut) const = 0;
		virtual void getIndices(int triangleIndex, int* indices) const = 0;
		virtual hkUint16 getTriangleShapeTag(int triangleIndex) const = 0;
		virtual int getNumConvexShapes() const = 0;
		virtual const hknpShapeInstance& getConvexShape(int index) const = 0;
		virtual hkUint16 getConvexShapeTag(int index) const = 0;

		hkReal m_convexRadius;								// 0x08
		hkBool m_mergeCoplanarTriangles;					// 0x0c
		hkReal m_mergeCoplanarTrianglesTolerance;			// 0x10
		hkBool m_flagInteriorTriangles;						// 0x14
		hkReal m_triangleDegeneracyTolerance;				// 0x18
		hkReal m_maxConvexShapeError;						// 0x1c
		hkBool m_preserveVertexOrder;						// 0x20
		hkBool m_optimizeForSpeed;							// 0x21
		hkArray<hkUint32>* m_triangleIndexToShapeKeyMap;	// 0x28
		hkArray<hkUint8>* m_triangleIndexToVertexOrderMap;	// 0x30
};

// src: PC_PDB_2019 hknpConvexShapeUtil
class hknpConvexShapeUtil
{
	public:
		static int __cdecl getNumberOfUniqueVertices(const hknpConvexShape* shape);
};

// src: Havok 2014.1 SDK, Common/Base/Container/Array/hkFixedInplaceArray.h:57,69
template <typename T, int N>
class hkFixedInplaceArray
{
	public:
		hkFixedInplaceArray() : m_size(0) {}
		__forceinline int getSize() const { return m_size; }
		__forceinline bool isFull() const { return m_size == N; }
		__forceinline T& expandOne() { return m_data[m_size++]; }
		__forceinline const T& operator[](int i) const { return m_data[i]; }
		__forceinline T& operator[](int i) { return m_data[i]; }
		__forceinline void pushBack(const T& e) { expandOne() = e; }
		inline int indexOf(const T& v) const { for (int i = 0; i < m_size; ++i) { if (m_data[i] == v) return i; } return -1; }

		T m_data[N];
		int m_size;
};

// src: PC_PDB_2019 hkcdStaticMeshTreeBase::BuildCustomInfos (size 0x40)
struct hkcdStaticMeshTreeBase
{
	enum CompressionMode { CM_GLOBAL = 0, CM_LOCAL_4 = 1, CM_LOCAL_2 = 2, CM_AUTO = 3 };

	struct BuildCustomInfos
	{
		BuildCustomInfos() : m_numVertices(0), m_customType(0), m_layerData(0), m_maxError(HK_REAL_MAX), m_compression(CM_LOCAL_4) { m_aabb.setEmpty(); }
		hkAabb m_aabb;							// 0x00
		int m_numVertices;						// 0x20
		int m_customType;						// 0x24
		hkUint8 m_layerData;					// 0x28
		hkFixedInplaceArray<hkUint16, 3> m_tags;	// 0x2c
		hkReal m_maxError;						// 0x38
		CompressionMode m_compression;			// 0x3c
	};
};

// src: PC_PDB_2019 hknpCompressedMeshShapeInternals (compressed/hknpcompressedmeshshapeinternals.h:124,154; .inl:216)
struct hknpCompressedMeshShapeInternals
{
	union F32I32
	{
		float m_f32;
		int m_i32;
	};

	static __forceinline hkInt16 encode16(const hkReal& x)
	{
		F32I32 roundingFactor; roundingFactor.m_i32 = 0x3f808000;
		F32I32 value; value.m_f32 = roundingFactor.m_f32 * x;
		return hkInt16(value.m_i32 >> 16);
	}

	struct GeometryProvider
	{
		struct PrimitiveCache
		{
			// compressed/hknpcompressedmeshshapeinternals.h:155
			__forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(PrimitiveCache)); }
			__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(PrimitiveCache)); }

			// compressed/hknpcompressedmeshshapeinternals.h:157
			PrimitiveCache() { m_aabb.setEmpty(); }

			hkAabb m_aabb;					// 0x00
			hkArray<hkVector4f> m_vertices;	// 0x20
		};

		void getCustomPrimitiveInfos(int primitiveIndex, hkcdStaticMeshTreeBase::BuildCustomInfos& buildInfo) const;

		const hknpCompressedMeshShapeCinfo& m_cInfo;	// 0x00
		mutable hkArray<PrimitiveCache*> m_primitiveCaches;		// 0x08
	};
};

// @f4-second-body 0x1415e5280
void hknpCompressedMeshShapeInternals::GeometryProvider::getCustomPrimitiveInfos(int primitiveIndex, hkcdStaticMeshTreeBase::BuildCustomInfos& buildInfo) const
{
	const hknpShapeInstance& instance = m_cInfo.getConvexShape(primitiveIndex);
	const hknpConvexShape* convexShape = instance.getShape()->asConvexShape();
	hkVector4f scale = instance.getScale();

	if (m_cInfo.m_maxConvexShapeError < HK_REAL_MAX)
	{
		buildInfo.m_compression = hkcdStaticMeshTreeBase::CM_AUTO;
		buildInfo.m_maxError = m_cInfo.m_maxConvexShapeError;
	}
	else
	{
		buildInfo.m_compression = hkcdStaticMeshTreeBase::CM_LOCAL_4;
	}

	PrimitiveCache* primitiveCache = m_primitiveCaches[primitiveIndex];
	hkReal convexRadius = convexShape->m_convexRadius;
	const bool isSphere = hknpConvexShapeUtil::getNumberOfUniqueVertices(convexShape) == 1;
	const bool isCapsule = convexShape->getType() == hknpShapeType::CAPSULE;

	if (isSphere)
	{
		convexRadius *= scale(0);

		if (!primitiveCache)
		{
			primitiveCache = new PrimitiveCache;
			m_primitiveCaches[primitiveIndex] = primitiveCache;

			hkVector4f center;
			center.setMul(convexShape->getVertices()[0], scale.getComponent<0>());
			center.setTransformedPos(instance.getTransform(), center);
			primitiveCache->m_vertices.pushBack(center);
			primitiveCache->m_aabb.setFromCenterRadius(center, hkSimdFloat32::fromFloat(convexRadius));
		}

		buildInfo.m_customType = 0;
	}
	else if (isCapsule)
	{
		convexRadius *= scale(0);

		if (!primitiveCache)
		{
			primitiveCache = new PrimitiveCache;
			m_primitiveCaches[primitiveIndex] = primitiveCache;

			const hknpCapsuleShape* capsule = static_cast<const hknpCapsuleShape*>(convexShape);
			primitiveCache->m_vertices.setSize(2);
			hkVector4f scaledVertexA; scaledVertexA.setMul(capsule->m_a, scale);
			primitiveCache->m_vertices[0].setTransformedPos(instance.getTransform(), scaledVertexA);
			hkVector4f scaledVertexB; scaledVertexB.setMul(capsule->m_b, scale);
			primitiveCache->m_vertices[1].setTransformedPos(instance.getTransform(), scaledVertexB);
			primitiveCache->m_aabb.setFromLine(primitiveCache->m_vertices[0], primitiveCache->m_vertices[1]);
			primitiveCache->m_aabb.expandBy(hkSimdFloat32::fromFloat(convexRadius));
		}

		buildInfo.m_customType = 1;
	}
	else
	{
		hknpScaledConvexShapeBase scaledShape(convexShape, scale, instance.getScaleMode());
		convexRadius = scaledShape.m_convexRadius;

		if (!primitiveCache)
		{
			primitiveCache = new PrimitiveCache;
			m_primitiveCaches[primitiveIndex] = primitiveCache;

			const hkcdVertex* vertices = convexShape->getVertices().begin();
			const int numVerticesPadded = convexShape->getVertices().getSize();

			primitiveCache->m_vertices.setSize(numVerticesPadded);

			int numVertices = 0;
			int lastIndex = -1;
			for (int i = 0; i < numVerticesPadded; i++, numVertices++)
			{
				if (lastIndex == vertices[i].getId())
				{
					break;
				}
				lastIndex = vertices[i].getId();

				hkVector4f scaledVertex;
				scaledShape.scaleVertex(vertices[i], scaledVertex);
				primitiveCache->m_vertices[numVertices].setTransformedPos(instance.getTransform(), scaledVertex);
				primitiveCache->m_aabb.includePoint(primitiveCache->m_vertices[numVertices]);
			}

			primitiveCache->m_vertices.setSize(numVertices);
			primitiveCache->m_aabb.expandBy(hkSimdFloat32::fromFloat(convexRadius));
		}

		buildInfo.m_customType = 2;
	}

	if (convexRadius != m_cInfo.m_convexRadius || isSphere || isCapsule)
	{
		buildInfo.m_tags.pushBack(encode16(convexRadius));
	}

	buildInfo.m_aabb = primitiveCache->m_aabb;
	buildInfo.m_numVertices = primitiveCache->m_vertices.getSize();
}


template<class T0, class T1> struct hkcdStaticMeshTree;
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;
struct hknpCompressedMeshShapeTreeDataRun;

namespace hkcdDynamicTree {

template<class T0> struct Tree;
template<class T0> struct CodecRaw;
template<class T0> struct DefaultDynamicStorage;
template<int V0, class T1, class T2> struct DynamicStorage;

template<> struct CodecRaw<unsigned __int64>
{
    unsigned __int64 getChild(int i) const { return m_children[i]; }
    void setChild(int i, unsigned __int64 child) { m_children[i] = child; }
    unsigned __int64 getParent() const { return m_parent; }
    void setParent(unsigned __int64 parent) { m_parent = parent; }
    unsigned int isInternal() const { return (unsigned int)getChild(0); }

    hkAabb m_aabb;
    unsigned __int64 m_parent;
    unsigned __int64 m_children[2];
};

struct CodecRawUlong : public CodecRaw<unsigned __int64>
{
};

struct AnisotropicMetric
{
};

template<> struct DynamicStorage<0, AnisotropicMetric, CodecRawUlong> : public AnisotropicMetric
{
    hkResult reserveNodes(int numAdditionalNodes);
    hkArray<CodecRawUlong, hkContainerHeapAllocator> m_nodes;
    unsigned __int64 m_firstFree;
};

template<> struct DefaultDynamicStorage<CodecRawUlong> : public DynamicStorage<0, AnisotropicMetric, CodecRawUlong>
{
};

struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
{
};

template<> struct Tree<DynamicStoragePtr> : public DynamicStoragePtr
{
    CodecRawUlong* getNode(unsigned __int64 i) { return m_nodes.begin() + i; }
    const CodecRawUlong* getNode(unsigned __int64 i) const { return m_nodes.begin() + i; }

    unsigned int m_numLeaves;
    unsigned int m_path;
    unsigned __int64 m_root;
};

}

template<> struct hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>
{
};

template<> struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
    template<class PROVIDER> struct BuildGeometryProvider
    {
        virtual ~BuildGeometryProvider();
        virtual int getNumVertices() const;
        virtual void getVertex(int vertexIndex, hkVector4f& vertexOut) const;
        __forceinline int getIndex(int triangleIndex, int vertexIndex) const
        {
            int indices[3];
            m_provider.m_cInfo.getIndices(triangleIndex, indices);
            for (int j = 0; j < 3; j++)
            {
                indices[j] = m_vMap[indices[j]];
            }
            return indices[vertexIndex];
        }
        const PROVIDER& m_provider;
        hkArray<int, hkContainerHeapAllocator> m_vMap;
    };

    struct EdgeBase
    {
        __forceinline int t() const { return m_t; }
        __forceinline int s() const { return m_s; }
        __forceinline int s(int offset) const { return (s() + offset) % 3; }
        unsigned int m_t : 30;
        unsigned int m_s : 2;
    };

    struct Quad
    {
        __forceinline int index(const BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider>& provider, int i) const
        {
            int t = i >> 1;
            int offset = (i & 1) + 1;
            return provider.getIndex(m_edges[t].t(), m_edges[t].s(offset));
        }
        EdgeBase m_edges[2];
        float m_value;
    };

    struct SubTree
    {
        template<class BUILDER> struct VertexCounter
        {
            VertexCounter(const BUILDER& provider, const hkArray<Quad, hkContainerHeapAllocator>& quads)
                : m_provider(provider), m_quads(quads)
            {
            }
            template<class TREE, class NODE> void append(const TREE* tree, NODE node)
            {
                if (m_vertices.isFull()) return;
                int di = (int)tree->getNode(node)->m_children[1];
                int indices[4] = { 0, 0, 0, 0 };
                int numQuads = m_quads.getSize();
                int cnt = 0;
                if (di >= numQuads)
                {
                    if (di >= numQuads + m_provider.m_provider.m_cInfo.getNumTriangles())
                    {
                        hkcdStaticMeshTreeBase::BuildCustomInfos bci;
                        // Q14: split primitiveIndex sub-expressions to match listing's sub/lea evaluation order around getNumTriangles.
                        const int curQuads = m_quads.getSize();
                        const int numTris = m_provider.m_provider.m_cInfo.getNumTriangles();
                        m_provider.m_provider.getCustomPrimitiveInfos(di - curQuads - numTris, bci);
                        int count = bci.m_tags.getSize() + 2;
                        for (int i = 0; i < count; i++)
                        {
                            if (m_vertices.isFull()) break;
                            m_vertices.pushBack(-1);
                        }
                    }
                    else
                    {
                        const BUILDER& provider = m_provider;
                        provider.m_provider.m_cInfo.getIndices(di - m_quads.getSize(), indices);
                        for (int j = 0; j < 3; j++)
                        {
                            indices[j] = provider.m_vMap[indices[j]];
                        }
                        cnt = 3;
                    }
                }
                else
                {
                    const Quad& quad = m_quads[di];
                    indices[0] = quad.index(m_provider, 0);
                    indices[1] = quad.index(m_provider, 1);
                    indices[2] = quad.index(m_provider, 2);
                    indices[3] = quad.index(m_provider, 3);
                    cnt = 4;
                }
                for (int i = 0; i < cnt; i++)
                {
                    if (m_vertices.indexOf(indices[i]) == -1)
                    {
                        m_vertices.pushBack(indices[i]);
                        if (m_vertices.isFull()) break;
                    }
                }
            }
            const BUILDER& m_provider;
            const hkArray<Quad, hkContainerHeapAllocator>& m_quads;
            hkFixedInplaceArray<int, 256> m_vertices;
        };
    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::SubTree::VertexCounter<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> > VertexCounterType;
template void VertexCounterType::append<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>, unsigned long long>(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>*, unsigned long long);
}   // namespace ns_hkcdStaticMeshTree_SubTree_VertexCounter_append
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_FLOAT_MAX")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x1415947f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_7 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1415947f0
namespace hkAabbUtil {
    void calcAabb(const hkTransformf&, const hkAabb&, hkAabb&);
}

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdStaticTree {
    class DynamicStorage4;
    class Codec3Axis4;
    template<class Storage> class Tree {
    public:
        struct Slot {
            hkAabb m_aabb;
            hkPadSpu<int> m_index;
        };
        struct NodeContext : Slot {
            const Codec3Axis4* m_node;
        };
    };
}

class hkcdStaticMeshTreeBase {
public:
    struct Section;
    struct Primitive;
    struct CodecParameters {
        hkVector4f m_origin, m_scale;
    };
};

struct hknpCompressedMeshShapeTreeDataRun;
template<class Key, class Vertex, int SectionBits, int PrimitiveBits> struct hkcdStaticMeshTreeCommonConfig;
template<class Config, class Run> class hkcdStaticMeshTree {
public:
    struct Decoder {
        hkcdStaticMeshTreeBase::CodecParameters m_sharedParms, m_packedParms;
        const hkcdStaticMeshTree* m_mesh;
        const hkcdStaticMeshTreeBase::Section* m_section;
        const hkcdStaticMeshTreeBase::Primitive* m_primitives;
        const unsigned* m_packedVertices;
        const unsigned __int64* m_sharedVertices;
        const unsigned short* m_sharedVerticesIndex;
        const Run* m_primitiveDataRuns;
        int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
    };
    struct BaseUnaryQuery {
        Decoder m_decoder;
    };
};

class hknpCollisionQueryContext;
class hknpShapeCastQuery;
class hknpShapeQueryInfo;
class hknpQueryFilterData;
class hknpShapeTagCodec;
class hknpCompositeShape;
namespace hknpCompressedMeshShapeInternals {
    struct KeyMask;
    struct BaseUnaryQuery : hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery {
        int m_bitsShift;
        const KeyMask* m_mask;
    };
    struct ShapeCastQueryBase : BaseUnaryQuery {
        hkTransformf m_queryToMesh;
        hknpCollisionQueryContext* m_queryContext;
        const hknpShapeCastQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpCompositeShape* m_targetShape;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;
        hknpCollisionQueryCollector* m_startCollector;
    };
    struct ShapeCastQueryScaled : ShapeCastQueryBase {
        hkcdRay m_ray;
        hkVector4f m_halfExtent;
        hkTransformf m_targetToWorldWithScale;
        int m_selectResult;
    };
}

namespace hkcdTreeQueriesStacks { struct Dynamic; }
template<class Stack, int Capacity, int Flags> class hkcdTreeQueries {
public:
    template<class Query, class Section> struct IfProcessChildren {
        struct Member {
            template<class Node> static int call(Query& q, const Node* children);
        };
    };
};

typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext NodeContext;
typedef hknpCompressedMeshShapeInternals::ShapeCastQueryScaled ScaledQuery;
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::IfProcessChildren<ScaledQuery, hkcdStaticMeshTreeBase::Section>::Member QueryMember;

static_assert(offsetof(ScaledQuery, m_collector) == 0x120, "collector offset");
static_assert(sizeof(NodeContext) == 0x40, "child stride");

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:59 (HK_FORCE_INLINE),
// with hkcdRayDirectionAabbIntersect from the same file, line 14 (HK_FORCE_INLINE), folded in
static inline hkBool32 hkcdIntersectRayAabb(const hkcdRay& ray, const hkAabb& box, hkSimdFloat32& fraction) {
    hkAabb relAabb;
    relAabb.m_min.setSub(box.m_min, ray.m_origin);
    relAabb.m_max.setSub(box.m_max, ray.m_origin);
    hkVector4f dNearTemp, dFarTemp;
    dNearTemp.setMul(relAabb.m_min, ray.m_invDirection);
    dFarTemp.setMul(relAabb.m_max, ray.m_invDirection);
    hkVector4f dNear, dFar;
    dNear.setMin(dNearTemp, dFarTemp);
    dFar.setMax(dNearTemp, dFarTemp);
    hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
    hkSimdFloat32 farMin = dFar.horizontalMin<3>();
    nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farMin.setMin(farMin, fraction);
    fraction = nearMax;
    return nearMax.isLessEqual(farMin);
}

// src: PC_PDB_2019 0x1415947f0
template<> template<> template<> int QueryMember::call<NodeContext>(ScaledQuery& q, const NodeContext* children)
{
    hkAabb targetAabb0Ws, targetAabb1Ws;
    hkAabbUtil::calcAabb(q.m_targetToWorldWithScale, children[0].m_aabb, targetAabb0Ws);
    hkAabbUtil::calcAabb(q.m_targetToWorldWithScale, children[1].m_aabb, targetAabb1Ws);
    hkAabb expanded0, expanded1;
    expanded0.m_min.setSub(targetAabb0Ws.m_min, q.m_halfExtent);
    expanded0.m_max.setAdd(targetAabb0Ws.m_max, q.m_halfExtent);
    expanded1.m_min.setSub(targetAabb1Ws.m_min, q.m_halfExtent);
    expanded1.m_max.setAdd(targetAabb1Ws.m_max, q.m_halfExtent);

    hkSimdFloat32 frac0 = q.m_collector->m_earlyOutThreshold;
    hkSimdFloat32 frac1 = frac0;
    const int ret = (hkcdIntersectRayAabb(q.m_ray, expanded0, frac0) ? 1 : 0)
                  | (hkcdIntersectRayAabb(q.m_ray, expanded1, frac1) ? 2 : 0);
    if (ret == 3)
    {
        const bool secondFirst = frac1 < frac0;
        q.m_selectResult = secondFirst;
    }
    return ret;
}

}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_7
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141596a10
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_14 {
// Builds on an earlier contributor's 397 B draft and on this account's 13-row checkpoint of the sibling 0x1415947f0
// (bool hits give the game's setbe). What closed it: ONE exit fraction variable reused for both children (so the
// child-1 mask is decided before the variable is overwritten, while the collector pointer is still live), and the
// second early-out fraction read into a local first (the two reads stay separate memory operands).
// src: PC_PDB_2019 0x141596a10
// hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processChildren, reached through
// hkcdTreeQueries<Dynamic,64,0>::IfProcessChildren<ShapeCastQueryScaled, ...>::Member::call (forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;

    __forceinline const hkSimdReal& getEarlyOutHitFraction() const { return m_earlyOutHitFraction; }
};

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x120) is read here.
    struct ShapeCastQueryBase
    {
        hkUint8 m_pad0[0x120];
        hknpCollisionQueryCollector* m_collector;
    };

    // Private stand-in: the scaled shape cast query (448 bytes); only the members read here are laid out.
    struct ShapeCastQueryScaled : public ShapeCastQueryBase
    {
        template <typename TREE, typename NODE_CONTEXT>
        __forceinline int processChildren(const NODE_CONTEXT* children)
        {
            hkAabb local[2];
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, local[0]);
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, local[1]);
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(local[0].m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(local[0].m_max, m_halfExtent);
            aabbs[1].m_min.setSub(local[1].m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(local[1].m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, aabbs[0], entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, aabbs[1], entry1, tMax1);
            hkSimdReal exitFraction;
            exitFraction.setMin(tMax1.horizontalMin<3>(), m_collector->m_earlyOutHitFraction);
            const bool hit1 = entry1.isLessEqual(exitFraction) != 0;
            int mask = hit1 ? 2 : 0;
            const hkSimdReal early0 = m_collector->m_earlyOutHitFraction;
            exitFraction.setMin(tMax0.horizontalMin<3>(), early0);
            const bool hit0 = entry0.isLessEqual(exitFraction) != 0;
            mask |= (int)hit0;
            if (mask == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return mask;
        }

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
        hkTransformf m_targetToWorldWithScale;
        int m_selectResult;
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
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

template <>
template <>
template <>
int hkcdDynamicQueries64::IfProcessChildren<hknpCompressedMeshShapeInternals::ShapeCastQueryScaled, hknpCompressedMeshShapeTree>::Member::call<hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(
    hknpCompressedMeshShapeInternals::ShapeCastQueryScaled& q, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext* c)
{
    return q.processChildren<hknpCompressedMeshShapeTree>(c);
}
}   // namespace ns_hkcdTreeQueries_IfProcessChildren_Member_call_hknpCompressedMeshShape_14
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141598560
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_FLOAT_MAX")
#pragma push_macro("HK_REAL_MAX")
namespace ns_hkcdDynamicTree_Tree_collectLeavesWithCollector_hknpCompressedMeshShape {
// src: PC_PDB_2019 0x141598560 (hkcdDynamicTree::Tree<DynamicStoragePtr>::collectLeavesWithCollector<VertexCounter<...>>, hknpCompressedMeshShape.obj)
// src: PC_PDB_2019 0x141585ae0 (hkcdStaticMeshTree::SubTree::VertexCounter::append, hknpCompressedMeshShape.obj)
// src: PC_PDB_2019 0x1415e5280 (hknpCompressedMeshShapeInternals::GeometryProvider::getCustomPrimitiveInfos,
//      compressed/hknpcompressedmeshshapeinternals.inl:67-192; layouts from the PDB facts in hklayout.h)
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1 SDK, Common/Base/Math/Functions/hkMathFuncs.h:21 and Common/Base/Math/Header/hkMathHeaderAliases2.h:117
#define HK_FLOAT_MAX 3.40282e+38f
#define HK_REAL_MAX HK_FLOAT_MAX

// src: PC_PDB_2019 (hknpShapeType::Enum, first enumerators)
struct hknpShapeType
{
	enum Enum { CONVEX = 0, CONVEX_POLYTOPE = 1, SPHERE = 2, CAPSULE = 3 };
};

// src: Havok 2014.1 SDK, Common/Base/Container/RelArray/hkRelArray.h and hkRelArray.inl:26-29,41-44,53-56
template <typename T>
class hkRelArray
{
	public:
		__forceinline hkUint16 getSize() const { return m_size; }
		__forceinline const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
		__forceinline const T& operator[](int index) const { const T* ptr = reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); return ptr[index]; }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// src: Havok 2014.1 SDK, Geometry/Internal/Types/hkcdVertex.h:14,27
class hkcdVertex : public hkVector4f
{
	public:
		__forceinline int getId() const { return getInt16W(); }
};

class hknpConvexShape;

// src: PC_PDB_2019 hknpShape (size 0x30)
class hknpShape : public hkReferencedObject
{
	public:
		enum FlagsEnum { IS_CONVEX_SHAPE = 1 };
		enum ScaleMode { SCALE_SURFACE = 0, SCALE_VERTICES = 1 };

		virtual ~hknpShape();
		virtual hknpShapeType::Enum getType() const;

		// shape/hknpshape.inl:146
		__forceinline const hknpConvexShape* asConvexShape() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;	// 0x10
		hkUint8 m_numShapeKeyBits;				// 0x12
		hkUint8 m_dispatchType;					// 0x13
		hkReal m_convexRadius;					// 0x14
		hkUint64 m_userData;					// 0x18
		void* m_properties;						// 0x20
		hkUint8 m_pad28[8];
};

// src: PC_PDB_2019 hknpConvexShape (size 0x40)
class hknpConvexShape : public hknpShape
{
	public:
		__forceinline const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }

		hkRelArray<hkcdVertex> m_vertices;	// 0x30
		hkUint8 m_pad34[0xc];
};

// shape/hknpshape.inl:146
__forceinline const hknpConvexShape* hknpShape::asConvexShape() const
{
	return m_flags.get(IS_CONVEX_SHAPE) ? static_cast<const hknpConvexShape*>(this) : 0;
}

// src: PC_PDB_2019 hknpConvexPolytopeShape (size 0x50)
class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:
		hkUint32 m_planes;		// 0x40 hkRelArray<hkVector4f>
		hkUint32 m_faces;		// 0x44
		hkUint32 m_indices;		// 0x48
		hkUint32 m_pad4c;
};

// src: PC_PDB_2019 hknpCapsuleShape (size 0x70)
class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:
		hkVector4f m_a;	// 0x50
		hkVector4f m_b;	// 0x60
};

// src: PC_PDB_2019 hknpDecoratorShape (size 0x40)
class hknpDecoratorShape : public hknpShape
{
	public:
		const hknpShape* m_coreShape;	// 0x30
		int m_coreShapeSize;			// 0x38
};

// src: PC_PDB_2019 hknpScaledConvexShapeBase (size 0x60)
class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
	public:
		hknpScaledConvexShapeBase(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode);

		// scaled/hknpscaledconvexshape.inl:86
		__forceinline void scaleVertex(const hkVector4f& vertex, hkVector4f& scaledVertexOut) const
		{
			scaledVertexOut.setAddMul(m_translation, vertex, m_scale);
		}

		hkVector4f m_scale;			// 0x40
		hkVector4f m_translation;	// 0x50
};

// src: PC_PDB_2019 hknpShapeInstance (size 0x80)
struct hknpShapeInstance
{
	enum Flags { HAS_TRANSLATION = 0x2, HAS_ROTATION = 0x4, HAS_SCALE = 0x8, FLIP_ORIENTATION = 0x10, SCALE_SURFACE = 0x20, IS_ENABLED = 0x40 };

	__forceinline const hkTransformf& getTransform() const { return m_transform; }
	__forceinline const hkVector4f& getScale() const { return m_scale; }
	__forceinline const hknpShape* getShape() const { return m_shape.val(); }
	__forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
	__forceinline hknpShape::ScaleMode getScaleMode() const
	{
		return (getFlags() & SCALE_SURFACE) ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
	}

	hkTransformf m_transform;			// 0x00
	hkVector4f m_scale;					// 0x40
	hkRefPtr<const hknpShape> m_shape;	// 0x50
	hkUint16 m_shapeTag;				// 0x58
	hkUint16 m_destructionTag;			// 0x5a
	hkUint8 m_padding[30];				// 0x5c
};

// src: PC_PDB_2019 hknpCompressedMeshShapeCinfo (size 0x38; virtual order from hknpDefaultCompressedMeshShapeCinfo's vftable)
class hknpCompressedMeshShapeCinfo
{
	public:
		virtual ~hknpCompressedMeshShapeCinfo();
		virtual int getNumVertices() const = 0;
		virtual int getNumTriangles() const = 0;
		virtual void getVertex(int vertexIndex, hkVector4f& vertexOut) const = 0;
		virtual void getIndices(int triangleIndex, int* indices) const = 0;
		virtual hkUint16 getTriangleShapeTag(int triangleIndex) const = 0;
		virtual int getNumConvexShapes() const = 0;
		virtual const hknpShapeInstance& getConvexShape(int index) const = 0;
		virtual hkUint16 getConvexShapeTag(int index) const = 0;

		hkReal m_convexRadius;								// 0x08
		hkBool m_mergeCoplanarTriangles;					// 0x0c
		hkReal m_mergeCoplanarTrianglesTolerance;			// 0x10
		hkBool m_flagInteriorTriangles;						// 0x14
		hkReal m_triangleDegeneracyTolerance;				// 0x18
		hkReal m_maxConvexShapeError;						// 0x1c
		hkBool m_preserveVertexOrder;						// 0x20
		hkBool m_optimizeForSpeed;							// 0x21
		hkArray<hkUint32>* m_triangleIndexToShapeKeyMap;	// 0x28
		hkArray<hkUint8>* m_triangleIndexToVertexOrderMap;	// 0x30
};

// src: PC_PDB_2019 hknpConvexShapeUtil
class hknpConvexShapeUtil
{
	public:
		static int __cdecl getNumberOfUniqueVertices(const hknpConvexShape* shape);
};

// src: Havok 2014.1 SDK, Common/Base/Container/Array/hkFixedInplaceArray.h:57,69
template <typename T, int N>
class hkFixedInplaceArray
{
	public:
		hkFixedInplaceArray() : m_size(0) {}
		__forceinline int getSize() const { return m_size; }
		__forceinline bool isFull() const { return m_size == N; }
		__forceinline T& expandOne() { return m_data[m_size++]; }
		__forceinline const T& operator[](int i) const { return m_data[i]; }
		__forceinline T& operator[](int i) { return m_data[i]; }
		__forceinline void pushBack(const T& e) { expandOne() = e; }
		inline int indexOf(const T& v) const { for (int i = 0; i < m_size; ++i) { if (m_data[i] == v) return i; } return -1; }

		T m_data[N];
		int m_size;
};

// src: PC_PDB_2019 hkcdStaticMeshTreeBase::BuildCustomInfos (size 0x40)
struct hkcdStaticMeshTreeBase
{
	enum CompressionMode { CM_GLOBAL = 0, CM_LOCAL_4 = 1, CM_LOCAL_2 = 2, CM_AUTO = 3 };

	struct BuildCustomInfos
	{
		BuildCustomInfos() : m_numVertices(0), m_customType(0), m_layerData(0), m_maxError(HK_REAL_MAX), m_compression(CM_LOCAL_4) { m_aabb.setEmpty(); }
		hkAabb m_aabb;							// 0x00
		int m_numVertices;						// 0x20
		int m_customType;						// 0x24
		hkUint8 m_layerData;					// 0x28
		hkFixedInplaceArray<hkUint16, 3> m_tags;	// 0x2c
		hkReal m_maxError;						// 0x38
		CompressionMode m_compression;			// 0x3c
	};
};

// src: PC_PDB_2019 hknpCompressedMeshShapeInternals (compressed/hknpcompressedmeshshapeinternals.h:124,154; .inl:216)
struct hknpCompressedMeshShapeInternals
{
	union F32I32
	{
		float m_f32;
		int m_i32;
	};

	static __forceinline hkInt16 encode16(const hkReal& x)
	{
		F32I32 roundingFactor; roundingFactor.m_i32 = 0x3f808000;
		F32I32 value; value.m_f32 = roundingFactor.m_f32 * x;
		return hkInt16(value.m_i32 >> 16);
	}

	struct GeometryProvider
	{
		struct PrimitiveCache
		{
			// compressed/hknpcompressedmeshshapeinternals.h:155
			__forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(PrimitiveCache)); }
			__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(PrimitiveCache)); }

			// compressed/hknpcompressedmeshshapeinternals.h:157
			PrimitiveCache() { m_aabb.setEmpty(); }

			hkAabb m_aabb;					// 0x00
			hkArray<hkVector4f> m_vertices;	// 0x20
		};

		// compressed/hknpcompressedmeshshapeinternals.inl:40-41, 50-51 (PC_PDB_2019: both inlined here)
		int getNumTriangles() const { return m_cInfo.getNumTriangles(); }
		void getIndices(int ti, int* indices) const { m_cInfo.getIndices(ti, indices); }

		void getCustomPrimitiveInfos(int primitiveIndex, hkcdStaticMeshTreeBase::BuildCustomInfos& buildInfo) const;

		const hknpCompressedMeshShapeCinfo& m_cInfo;	// 0x00
		mutable hkArray<PrimitiveCache*> m_primitiveCaches;		// 0x08
	};
};

// @f4-second-body 0x1415e5280
void hknpCompressedMeshShapeInternals::GeometryProvider::getCustomPrimitiveInfos(int primitiveIndex, hkcdStaticMeshTreeBase::BuildCustomInfos& buildInfo) const
{
	const hknpShapeInstance& instance = m_cInfo.getConvexShape(primitiveIndex);
	const hknpConvexShape* convexShape = instance.getShape()->asConvexShape();
	hkVector4f scale = instance.getScale();

	if (m_cInfo.m_maxConvexShapeError < HK_REAL_MAX)
	{
		buildInfo.m_compression = hkcdStaticMeshTreeBase::CM_AUTO;
		buildInfo.m_maxError = m_cInfo.m_maxConvexShapeError;
	}
	else
	{
		buildInfo.m_compression = hkcdStaticMeshTreeBase::CM_LOCAL_4;
	}

	PrimitiveCache* primitiveCache = m_primitiveCaches[primitiveIndex];
	hkReal convexRadius = convexShape->m_convexRadius;
	const bool isSphere = hknpConvexShapeUtil::getNumberOfUniqueVertices(convexShape) == 1;
	const bool isCapsule = convexShape->getType() == hknpShapeType::CAPSULE;

	if (isSphere)
	{
		convexRadius *= scale(0);

		if (!primitiveCache)
		{
			primitiveCache = new PrimitiveCache;
			m_primitiveCaches[primitiveIndex] = primitiveCache;

			hkVector4f center;
			center.setMul(convexShape->getVertices()[0], scale.getComponent<0>());
			center.setTransformedPos(instance.getTransform(), center);
			primitiveCache->m_vertices.pushBack(center);
			primitiveCache->m_aabb.setFromCenterRadius(center, hkSimdFloat32::fromFloat(convexRadius));
		}

		buildInfo.m_customType = 0;
	}
	else if (isCapsule)
	{
		convexRadius *= scale(0);

		if (!primitiveCache)
		{
			primitiveCache = new PrimitiveCache;
			m_primitiveCaches[primitiveIndex] = primitiveCache;

			const hknpCapsuleShape* capsule = static_cast<const hknpCapsuleShape*>(convexShape);
			primitiveCache->m_vertices.setSize(2);
			hkVector4f scaledVertexA; scaledVertexA.setMul(capsule->m_a, scale);
			primitiveCache->m_vertices[0].setTransformedPos(instance.getTransform(), scaledVertexA);
			hkVector4f scaledVertexB; scaledVertexB.setMul(capsule->m_b, scale);
			primitiveCache->m_vertices[1].setTransformedPos(instance.getTransform(), scaledVertexB);
			primitiveCache->m_aabb.setFromLine(primitiveCache->m_vertices[0], primitiveCache->m_vertices[1]);
			primitiveCache->m_aabb.expandBy(hkSimdFloat32::fromFloat(convexRadius));
		}

		buildInfo.m_customType = 1;
	}
	else
	{
		hknpScaledConvexShapeBase scaledShape(convexShape, scale, instance.getScaleMode());
		convexRadius = scaledShape.m_convexRadius;

		if (!primitiveCache)
		{
			primitiveCache = new PrimitiveCache;
			m_primitiveCaches[primitiveIndex] = primitiveCache;

			const hkcdVertex* vertices = convexShape->getVertices().begin();
			const int numVerticesPadded = convexShape->getVertices().getSize();

			primitiveCache->m_vertices.setSize(numVerticesPadded);

			int numVertices = 0;
			int lastIndex = -1;
			for (int i = 0; i < numVerticesPadded; i++, numVertices++)
			{
				if (lastIndex == vertices[i].getId())
				{
					break;
				}
				lastIndex = vertices[i].getId();

				hkVector4f scaledVertex;
				scaledShape.scaleVertex(vertices[i], scaledVertex);
				primitiveCache->m_vertices[numVertices].setTransformedPos(instance.getTransform(), scaledVertex);
				primitiveCache->m_aabb.includePoint(primitiveCache->m_vertices[numVertices]);
			}

			primitiveCache->m_vertices.setSize(numVertices);
			primitiveCache->m_aabb.expandBy(hkSimdFloat32::fromFloat(convexRadius));
		}

		buildInfo.m_customType = 2;
	}

	if (convexRadius != m_cInfo.m_convexRadius || isSphere || isCapsule)
	{
		buildInfo.m_tags.pushBack(encode16(convexRadius));
	}

	buildInfo.m_aabb = primitiveCache->m_aabb;
	buildInfo.m_numVertices = primitiveCache->m_vertices.getSize();
}


template<class T0, class T1> struct hkcdStaticMeshTree;
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;
struct hknpCompressedMeshShapeTreeDataRun;

namespace hkcdDynamicTree {

template<class T0> struct Tree;
template<class T0> struct CodecRaw;
template<class T0> struct DefaultDynamicStorage;
template<int V0, class T1, class T2> struct DynamicStorage;

template<> struct CodecRaw<unsigned __int64>
{
    unsigned __int64 getChild(int i) const { return m_children[i]; }
    void setChild(int i, unsigned __int64 child) { m_children[i] = child; }
    unsigned __int64 getParent() const { return m_parent; }
    void setParent(unsigned __int64 parent) { m_parent = parent; }
    unsigned int isInternal() const { return (unsigned int)getChild(0); }

    hkAabb m_aabb;
    unsigned __int64 m_parent;
    unsigned __int64 m_children[2];
};

struct CodecRawUlong : public CodecRaw<unsigned __int64>
{
};

struct AnisotropicMetric
{
};

template<> struct DynamicStorage<0, AnisotropicMetric, CodecRawUlong> : public AnisotropicMetric
{
    hkResult reserveNodes(int numAdditionalNodes);
    hkArray<CodecRawUlong, hkContainerHeapAllocator> m_nodes;
    unsigned __int64 m_firstFree;
};

template<> struct DefaultDynamicStorage<CodecRawUlong> : public DynamicStorage<0, AnisotropicMetric, CodecRawUlong>
{
};

struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
{
};

template<class STORAGE> struct Tree : public STORAGE
{
    // dynamictree/hkcddynamictree.inl:1580
    CodecRawUlong* getNode(unsigned __int64 i) { return this->m_nodes.begin() + i; }
    const CodecRawUlong* getNode(unsigned __int64 i) const { return this->m_nodes.begin() + i; }

    // dynamictree/hkcddynamictree.inl:1631
    int internalIndex(unsigned __int64 parent, unsigned __int64 child) const { return getNode(parent)->getChild(1) == child; }

    // dynamictree/hkcddynamictree.inl:1609 (layout as in our verified 0x1415dd840)
    __forceinline unsigned __int64 nextRightNode(unsigned __int64 node, unsigned __int64 root) const
    {
        if (!node) return 0;
        unsigned __int64 parent = getNode(node)->getParent();
        unsigned __int64 rightNode = node;
        while (parent != root && internalIndex(parent, rightNode))
        {
            rightNode = parent;
            parent = getNode(parent)->getParent();
        }
        unsigned __int64 next = parent ? getNode(parent)->getChild(1) : rightNode;
        if (parent == root && next == rightNode) return 0;
        return next;
    }

    // dynamictree/hkcddynamictree.inl:1588
    __forceinline unsigned __int64 nextLeftNode(unsigned __int64 node, unsigned __int64 root) const
    {
        if (node)
        {
            if (getNode(node)->isInternal()) return getNode(node)->getChild(0);
            return nextRightNode(node, root);
        }
        return 0;
    }

    // src: PC_PDB_2019 0x141598560 (params node, collector; local parent; inlined isInternal, getNode, nextLeftNode, getChild, append)
    template <typename COLLECTOR>
    void collectLeavesWithCollector(unsigned __int64 node, COLLECTOR& collector) const
    {
        if (node)
        {
            const unsigned __int64 parent = node;
            if (getNode(node)->isInternal())
            {
                for (node = getNode(node)->getChild(0); node; node = nextLeftNode(node, parent))
                {
                    if (!getNode(node)->isInternal()) collector.append(this, node);
                }
            }
            else
            {
                collector.append(this, node);
            }
        }
    }

    unsigned int m_numLeaves;
    unsigned int m_path;
    unsigned __int64 m_root;
};

}

template<> struct hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>
{
};

template<> struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
    template<class PROVIDER> struct BuildGeometryProvider
    {
        virtual ~BuildGeometryProvider();
        virtual int getNumVertices() const;
        virtual void getVertex(int vertexIndex, hkVector4f& vertexOut) const;
        // staticmeshtree/hkcdstaticmeshtreebuildtypes.inl:51, 53, 60, 66 (PC_PDB_2019: all inlined here)
        int getNumTriangles() const { return m_provider.getNumTriangles(); }
        void getIndices(int ti, int* indices) const
        {
            m_provider.getIndices(ti, indices);
            indices[0] = m_vMap[indices[0]];
            indices[1] = m_vMap[indices[1]];
            indices[2] = m_vMap[indices[2]];
        }
        void getCustomPrimitiveInfos(int cpi, hkcdStaticMeshTreeBase::BuildCustomInfos& infos) const { m_provider.getCustomPrimitiveInfos(cpi, infos); }
        __forceinline int getIndex(int ti, int vi) const { int i[3]; getIndices(ti, i); return i[vi]; }
        const PROVIDER& m_provider;
        hkArray<int, hkContainerHeapAllocator> m_vMap;
    };

    struct EdgeBase
    {
        __forceinline int t() const { return m_t; }
        __forceinline int s() const { return m_s; }
        __forceinline int s(int offset) const { return (s() + offset) % 3; }
        unsigned int m_t : 30;
        unsigned int m_s : 2;
    };

    struct Quad
    {
        template<class PROVIDER> __forceinline int index(const PROVIDER& provider, int i) const
        {
            switch (i)
            {
            case 0: return provider.getIndex(m_edges[0].t(), m_edges[0].s(1));
            case 1: return provider.getIndex(m_edges[0].t(), m_edges[0].s(2));
            case 2: return provider.getIndex(m_edges[1].t(), m_edges[1].s(1));
            case 3: return provider.getIndex(m_edges[1].t(), m_edges[1].s(2));
            default: return -1;
            }
        }
        EdgeBase m_edges[2];
        float m_value;
    };

    struct SubTree
    {
        template<class BUILDER> struct VertexCounter
        {
            VertexCounter(const BUILDER& provider, const hkArray<Quad, hkContainerHeapAllocator>& quads)
                : m_provider(provider), m_quads(quads)
            {
            }
            // src: PC_PDB_2019 0x141585ae0 (params tree, leaf; locals di, indices, n, bci, cnt, i; staticmeshtree/hkcdstaticmeshtreebuilder.inl:1493-1526)
            template<class TREE, class NODE> __forceinline void append(const TREE* tree, NODE leaf)
            {
                if (m_vertices.isFull()) return;
                const int di = (int)tree->getNode(leaf)->getChild(1);
                int indices[4] = { 0, 0, 0, 0 };
                int n = 0;
                if (di >= m_quads.getSize())
                {
                    if (di >= m_quads.getSize() + m_provider.getNumTriangles())
                    {
                        hkcdStaticMeshTreeBase::BuildCustomInfos bci;
                        m_provider.getCustomPrimitiveInfos(di - m_quads.getSize() - m_provider.getNumTriangles(), bci);
                        const int cnt = bci.m_tags.getSize() + 2;
                        for (int i = 0; i < cnt; i++)
                        {
                            if (m_vertices.isFull()) break;
                            m_vertices.pushBack(-1);
                        }
                    }
                    else
                    {
                        m_provider.getIndices(di - m_quads.getSize(), indices);
                        n = 3;
                    }
                }
                else
                {
                    const Quad& quad = m_quads[di];
                    indices[0] = quad.index(m_provider, 0);
                    indices[1] = quad.index(m_provider, 1);
                    indices[2] = quad.index(m_provider, 2);
                    indices[3] = quad.index(m_provider, 3);
                    n = 4;
                }
                for (int i = 0; i < n; i++)
                {
                    if (m_vertices.indexOf(indices[i]) == -1)
                    {
                        m_vertices.pushBack(indices[i]);
                        if (m_vertices.isFull()) break;
                    }
                }
            }
            const BUILDER& m_provider;
            const hkArray<Quad, hkContainerHeapAllocator>& m_quads;
            hkFixedInplaceArray<int, 256> m_vertices;
        };
    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::SubTree::VertexCounter<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> > VertexCounterType;
// @f4-second-body 0x141585ae0
template void VertexCounterType::append<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>, unsigned long long>(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>*, unsigned long long);

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> BuildGeometryProviderType;
// @f4-second-body 0x1415e60e0
template int BuildGeometryProviderType::getIndex(int, int) const;
// @f4-second-body 0x1415e6150
template void BuildGeometryProviderType::getIndices(int, int*) const;
// @f4-second-body 0x1415e5270
template void BuildGeometryProviderType::getCustomPrimitiveInfos(int, hkcdStaticMeshTreeBase::BuildCustomInfos&) const;

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Quad QuadType;
// src: PC_PDB_2019 0x14159bd60
// @f4-second-body 0x14159bd60
template int QuadType::index<BuildGeometryProviderType>(const BuildGeometryProviderType&, int) const;
// src: PC_PDB_2019 0x141573b70
// @f4-second-body 0x141573b70
template unsigned __int64 hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::nextLeftNode(unsigned __int64, unsigned __int64) const;
// src: PC_PDB_2019 0x141573be0
// @f4-second-body 0x141573be0
template unsigned __int64 hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::nextRightNode(unsigned __int64, unsigned __int64) const;

template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::collectLeavesWithCollector<VertexCounterType>(unsigned __int64, VertexCounterType&) const;
}   // namespace ns_hkcdDynamicTree_Tree_collectLeavesWithCollector_hknpCompressedMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_FLOAT_MAX")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x141599bc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_FLOAT_MAX")
#pragma push_macro("HK_REAL_MAX")
namespace ns_hkcdStaticMeshTree_SubTree_countVertices {
// src: PC_PDB_2019 0x141599bc0 SubTree::countVertices
// src: PC_PDB_2019 0x141598560 (hkcdDynamicTree::Tree<DynamicStoragePtr>::collectLeavesWithCollector<VertexCounter<...>>, hknpCompressedMeshShape.obj)
// src: PC_PDB_2019 0x141585ae0 (hkcdStaticMeshTree::SubTree::VertexCounter::append, hknpCompressedMeshShape.obj)
// src: PC_PDB_2019 0x1415e5280 (hknpCompressedMeshShapeInternals::GeometryProvider::getCustomPrimitiveInfos,
//      compressed/hknpcompressedmeshshapeinternals.inl:67-192; layouts from the PDB facts in hklayout.h)
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1 SDK, Common/Base/Math/Functions/hkMathFuncs.h:21 and Common/Base/Math/Header/hkMathHeaderAliases2.h:117
#define HK_FLOAT_MAX 3.40282e+38f
#define HK_REAL_MAX HK_FLOAT_MAX

// src: PC_PDB_2019 (hknpShapeType::Enum, first enumerators)
struct hknpShapeType
{
	enum Enum { CONVEX = 0, CONVEX_POLYTOPE = 1, SPHERE = 2, CAPSULE = 3 };
};

// src: Havok 2014.1 SDK, Common/Base/Container/RelArray/hkRelArray.h and hkRelArray.inl:26-29,41-44,53-56
template <typename T>
class hkRelArray
{
	public:
		__forceinline hkUint16 getSize() const { return m_size; }
		__forceinline const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
		__forceinline const T& operator[](int index) const { const T* ptr = reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); return ptr[index]; }

		hkUint16 m_size;
		hkUint16 m_offset;
};

// src: Havok 2014.1 SDK, Geometry/Internal/Types/hkcdVertex.h:14,27
class hkcdVertex : public hkVector4f
{
	public:
		__forceinline int getId() const { return getInt16W(); }
};

class hknpConvexShape;

// src: PC_PDB_2019 hknpShape (size 0x30)
class hknpShape : public hkReferencedObject
{
	public:
		enum FlagsEnum { IS_CONVEX_SHAPE = 1 };
		enum ScaleMode { SCALE_SURFACE = 0, SCALE_VERTICES = 1 };

		virtual ~hknpShape();
		virtual hknpShapeType::Enum getType() const;

		// shape/hknpshape.inl:146
		__forceinline const hknpConvexShape* asConvexShape() const;

		hkFlags<FlagsEnum, hkUint16> m_flags;	// 0x10
		hkUint8 m_numShapeKeyBits;				// 0x12
		hkUint8 m_dispatchType;					// 0x13
		hkReal m_convexRadius;					// 0x14
		hkUint64 m_userData;					// 0x18
		void* m_properties;						// 0x20
		hkUint8 m_pad28[8];
};

// src: PC_PDB_2019 hknpConvexShape (size 0x40)
class hknpConvexShape : public hknpShape
{
	public:
		__forceinline const hkRelArray<hkcdVertex>& getVertices() const { return m_vertices; }

		hkRelArray<hkcdVertex> m_vertices;	// 0x30
		hkUint8 m_pad34[0xc];
};

// shape/hknpshape.inl:146
__forceinline const hknpConvexShape* hknpShape::asConvexShape() const
{
	return m_flags.get(IS_CONVEX_SHAPE) ? static_cast<const hknpConvexShape*>(this) : 0;
}

// src: PC_PDB_2019 hknpConvexPolytopeShape (size 0x50)
class hknpConvexPolytopeShape : public hknpConvexShape
{
	public:
		hkUint32 m_planes;		// 0x40 hkRelArray<hkVector4f>
		hkUint32 m_faces;		// 0x44
		hkUint32 m_indices;		// 0x48
		hkUint32 m_pad4c;
};

// src: PC_PDB_2019 hknpCapsuleShape (size 0x70)
class hknpCapsuleShape : public hknpConvexPolytopeShape
{
	public:
		hkVector4f m_a;	// 0x50
		hkVector4f m_b;	// 0x60
};

// src: PC_PDB_2019 hknpDecoratorShape (size 0x40)
class hknpDecoratorShape : public hknpShape
{
	public:
		const hknpShape* m_coreShape;	// 0x30
		int m_coreShapeSize;			// 0x38
};

// src: PC_PDB_2019 hknpScaledConvexShapeBase (size 0x60)
class hknpScaledConvexShapeBase : public hknpDecoratorShape
{
	public:
		hknpScaledConvexShapeBase(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode);

		// scaled/hknpscaledconvexshape.inl:86
		__forceinline void scaleVertex(const hkVector4f& vertex, hkVector4f& scaledVertexOut) const
		{
			scaledVertexOut.setAddMul(m_translation, vertex, m_scale);
		}

		hkVector4f m_scale;			// 0x40
		hkVector4f m_translation;	// 0x50
};

// src: PC_PDB_2019 hknpShapeInstance (size 0x80)
struct hknpShapeInstance
{
	enum Flags { HAS_TRANSLATION = 0x2, HAS_ROTATION = 0x4, HAS_SCALE = 0x8, FLIP_ORIENTATION = 0x10, SCALE_SURFACE = 0x20, IS_ENABLED = 0x40 };

	__forceinline const hkTransformf& getTransform() const { return m_transform; }
	__forceinline const hkVector4f& getScale() const { return m_scale; }
	__forceinline const hknpShape* getShape() const { return m_shape.val(); }
	__forceinline int getFlags() const { return m_transform.getColumn<0>().getInt24W(); }
	__forceinline hknpShape::ScaleMode getScaleMode() const
	{
		return (getFlags() & SCALE_SURFACE) ? hknpShape::SCALE_SURFACE : hknpShape::SCALE_VERTICES;
	}

	hkTransformf m_transform;			// 0x00
	hkVector4f m_scale;					// 0x40
	hkRefPtr<const hknpShape> m_shape;	// 0x50
	hkUint16 m_shapeTag;				// 0x58
	hkUint16 m_destructionTag;			// 0x5a
	hkUint8 m_padding[30];				// 0x5c
};

// src: PC_PDB_2019 hknpCompressedMeshShapeCinfo (size 0x38; virtual order from hknpDefaultCompressedMeshShapeCinfo's vftable)
class hknpCompressedMeshShapeCinfo
{
	public:
		virtual ~hknpCompressedMeshShapeCinfo();
		virtual int getNumVertices() const = 0;
		virtual int getNumTriangles() const = 0;
		virtual void getVertex(int vertexIndex, hkVector4f& vertexOut) const = 0;
		virtual void getIndices(int triangleIndex, int* indices) const = 0;
		virtual hkUint16 getTriangleShapeTag(int triangleIndex) const = 0;
		virtual int getNumConvexShapes() const = 0;
		virtual const hknpShapeInstance& getConvexShape(int index) const = 0;
		virtual hkUint16 getConvexShapeTag(int index) const = 0;

		hkReal m_convexRadius;								// 0x08
		hkBool m_mergeCoplanarTriangles;					// 0x0c
		hkReal m_mergeCoplanarTrianglesTolerance;			// 0x10
		hkBool m_flagInteriorTriangles;						// 0x14
		hkReal m_triangleDegeneracyTolerance;				// 0x18
		hkReal m_maxConvexShapeError;						// 0x1c
		hkBool m_preserveVertexOrder;						// 0x20
		hkBool m_optimizeForSpeed;							// 0x21
		hkArray<hkUint32>* m_triangleIndexToShapeKeyMap;	// 0x28
		hkArray<hkUint8>* m_triangleIndexToVertexOrderMap;	// 0x30
};

// src: PC_PDB_2019 hknpConvexShapeUtil
class hknpConvexShapeUtil
{
	public:
		static int __cdecl getNumberOfUniqueVertices(const hknpConvexShape* shape);
};

// src: Havok 2014.1 SDK, Common/Base/Container/Array/hkFixedInplaceArray.h:57,69
template <typename T, int N>
class hkFixedInplaceArray
{
	public:
		hkFixedInplaceArray() : m_size(0) {}
		__forceinline int getSize() const { return m_size; }
		__forceinline bool isFull() const { return m_size == N; }
		__forceinline T& expandOne() { return m_data[m_size++]; }
		__forceinline const T& operator[](int i) const { return m_data[i]; }
		__forceinline T& operator[](int i) { return m_data[i]; }
		__forceinline void pushBack(const T& e) { expandOne() = e; }
		inline int indexOf(const T& v) const { for (int i = 0; i < m_size; ++i) { if (m_data[i] == v) return i; } return -1; }

		T m_data[N];
		int m_size;
};

// src: PC_PDB_2019 hkcdStaticMeshTreeBase::BuildCustomInfos (size 0x40)
struct hkcdStaticMeshTreeBase
{
	enum CompressionMode { CM_GLOBAL = 0, CM_LOCAL_4 = 1, CM_LOCAL_2 = 2, CM_AUTO = 3 };

	struct BuildCustomInfos
	{
		BuildCustomInfos() : m_numVertices(0), m_customType(0), m_layerData(0), m_maxError(HK_REAL_MAX), m_compression(CM_LOCAL_4) { m_aabb.setEmpty(); }
		hkAabb m_aabb;							// 0x00
		int m_numVertices;						// 0x20
		int m_customType;						// 0x24
		hkUint8 m_layerData;					// 0x28
		hkFixedInplaceArray<hkUint16, 3> m_tags;	// 0x2c
		hkReal m_maxError;						// 0x38
		CompressionMode m_compression;			// 0x3c
	};
};

// src: PC_PDB_2019 hknpCompressedMeshShapeInternals (compressed/hknpcompressedmeshshapeinternals.h:124,154; .inl:216)
struct hknpCompressedMeshShapeInternals
{
	union F32I32
	{
		float m_f32;
		int m_i32;
	};

	static __forceinline hkInt16 encode16(const hkReal& x)
	{
		F32I32 roundingFactor; roundingFactor.m_i32 = 0x3f808000;
		F32I32 value; value.m_f32 = roundingFactor.m_f32 * x;
		return hkInt16(value.m_i32 >> 16);
	}

	struct GeometryProvider
	{
		struct PrimitiveCache
		{
			// compressed/hknpcompressedmeshshapeinternals.h:155
			__forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(PrimitiveCache)); }
			__forceinline void __cdecl operator delete(void* p, hk_size_t nbytes) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(PrimitiveCache)); }

			// compressed/hknpcompressedmeshshapeinternals.h:157
			PrimitiveCache() { m_aabb.setEmpty(); }

			hkAabb m_aabb;					// 0x00
			hkArray<hkVector4f> m_vertices;	// 0x20
		};

		// compressed/hknpcompressedmeshshapeinternals.inl:40-41, 50-51 (PC_PDB_2019: both inlined here)
		int getNumTriangles() const { return m_cInfo.getNumTriangles(); }
		void getIndices(int ti, int* indices) const { m_cInfo.getIndices(ti, indices); }

		void getCustomPrimitiveInfos(int primitiveIndex, hkcdStaticMeshTreeBase::BuildCustomInfos& buildInfo) const;

		const hknpCompressedMeshShapeCinfo& m_cInfo;	// 0x00
		mutable hkArray<PrimitiveCache*> m_primitiveCaches;		// 0x08
	};
};

// @f4-second-body 0x1415e5280
void hknpCompressedMeshShapeInternals::GeometryProvider::getCustomPrimitiveInfos(int primitiveIndex, hkcdStaticMeshTreeBase::BuildCustomInfos& buildInfo) const
{
	const hknpShapeInstance& instance = m_cInfo.getConvexShape(primitiveIndex);
	const hknpConvexShape* convexShape = instance.getShape()->asConvexShape();
	hkVector4f scale = instance.getScale();

	if (m_cInfo.m_maxConvexShapeError < HK_REAL_MAX)
	{
		buildInfo.m_compression = hkcdStaticMeshTreeBase::CM_AUTO;
		buildInfo.m_maxError = m_cInfo.m_maxConvexShapeError;
	}
	else
	{
		buildInfo.m_compression = hkcdStaticMeshTreeBase::CM_LOCAL_4;
	}

	PrimitiveCache* primitiveCache = m_primitiveCaches[primitiveIndex];
	hkReal convexRadius = convexShape->m_convexRadius;
	const bool isSphere = hknpConvexShapeUtil::getNumberOfUniqueVertices(convexShape) == 1;
	const bool isCapsule = convexShape->getType() == hknpShapeType::CAPSULE;

	if (isSphere)
	{
		convexRadius *= scale(0);

		if (!primitiveCache)
		{
			primitiveCache = new PrimitiveCache;
			m_primitiveCaches[primitiveIndex] = primitiveCache;

			hkVector4f center;
			center.setMul(convexShape->getVertices()[0], scale.getComponent<0>());
			center.setTransformedPos(instance.getTransform(), center);
			primitiveCache->m_vertices.pushBack(center);
			primitiveCache->m_aabb.setFromCenterRadius(center, hkSimdFloat32::fromFloat(convexRadius));
		}

		buildInfo.m_customType = 0;
	}
	else if (isCapsule)
	{
		convexRadius *= scale(0);

		if (!primitiveCache)
		{
			primitiveCache = new PrimitiveCache;
			m_primitiveCaches[primitiveIndex] = primitiveCache;

			const hknpCapsuleShape* capsule = static_cast<const hknpCapsuleShape*>(convexShape);
			primitiveCache->m_vertices.setSize(2);
			hkVector4f scaledVertexA; scaledVertexA.setMul(capsule->m_a, scale);
			primitiveCache->m_vertices[0].setTransformedPos(instance.getTransform(), scaledVertexA);
			hkVector4f scaledVertexB; scaledVertexB.setMul(capsule->m_b, scale);
			primitiveCache->m_vertices[1].setTransformedPos(instance.getTransform(), scaledVertexB);
			primitiveCache->m_aabb.setFromLine(primitiveCache->m_vertices[0], primitiveCache->m_vertices[1]);
			primitiveCache->m_aabb.expandBy(hkSimdFloat32::fromFloat(convexRadius));
		}

		buildInfo.m_customType = 1;
	}
	else
	{
		hknpScaledConvexShapeBase scaledShape(convexShape, scale, instance.getScaleMode());
		convexRadius = scaledShape.m_convexRadius;

		if (!primitiveCache)
		{
			primitiveCache = new PrimitiveCache;
			m_primitiveCaches[primitiveIndex] = primitiveCache;

			const hkcdVertex* vertices = convexShape->getVertices().begin();
			const int numVerticesPadded = convexShape->getVertices().getSize();

			primitiveCache->m_vertices.setSize(numVerticesPadded);

			int numVertices = 0;
			int lastIndex = -1;
			for (int i = 0; i < numVerticesPadded; i++, numVertices++)
			{
				if (lastIndex == vertices[i].getId())
				{
					break;
				}
				lastIndex = vertices[i].getId();

				hkVector4f scaledVertex;
				scaledShape.scaleVertex(vertices[i], scaledVertex);
				primitiveCache->m_vertices[numVertices].setTransformedPos(instance.getTransform(), scaledVertex);
				primitiveCache->m_aabb.includePoint(primitiveCache->m_vertices[numVertices]);
			}

			primitiveCache->m_vertices.setSize(numVertices);
			primitiveCache->m_aabb.expandBy(hkSimdFloat32::fromFloat(convexRadius));
		}

		buildInfo.m_customType = 2;
	}

	if (convexRadius != m_cInfo.m_convexRadius || isSphere || isCapsule)
	{
		buildInfo.m_tags.pushBack(encode16(convexRadius));
	}

	buildInfo.m_aabb = primitiveCache->m_aabb;
	buildInfo.m_numVertices = primitiveCache->m_vertices.getSize();
}


template<class T0, class T1> struct hkcdStaticMeshTree;
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;
struct hknpCompressedMeshShapeTreeDataRun;

namespace hkcdDynamicTree {

template<class T0> struct Tree;
template<class T0> struct CodecRaw;
template<class T0> struct DefaultDynamicStorage;
template<int V0, class T1, class T2> struct DynamicStorage;

template<> struct CodecRaw<unsigned __int64>
{
    unsigned __int64 getChild(int i) const { return m_children[i]; }
    void setChild(int i, unsigned __int64 child) { m_children[i] = child; }
    unsigned __int64 getParent() const { return m_parent; }
    void setParent(unsigned __int64 parent) { m_parent = parent; }
    unsigned int isInternal() const { return (unsigned int)getChild(0); }

    hkAabb m_aabb;
    unsigned __int64 m_parent;
    unsigned __int64 m_children[2];
};

struct CodecRawUlong : public CodecRaw<unsigned __int64>
{
};

struct AnisotropicMetric
{
};

template<> struct DynamicStorage<0, AnisotropicMetric, CodecRawUlong> : public AnisotropicMetric
{
    hkResult reserveNodes(int numAdditionalNodes);
    hkArray<CodecRawUlong, hkContainerHeapAllocator> m_nodes;
    unsigned __int64 m_firstFree;
};

template<> struct DefaultDynamicStorage<CodecRawUlong> : public DynamicStorage<0, AnisotropicMetric, CodecRawUlong>
{
};

struct DynamicStoragePtr : public DefaultDynamicStorage<CodecRawUlong>
{
};

template<class STORAGE> struct Tree : public STORAGE
{
    // dynamictree/hkcddynamictree.inl:1580
    CodecRawUlong* getNode(unsigned __int64 i) { return this->m_nodes.begin() + i; }
    const CodecRawUlong* getNode(unsigned __int64 i) const { return this->m_nodes.begin() + i; }

    // dynamictree/hkcddynamictree.inl:1631
    int internalIndex(unsigned __int64 parent, unsigned __int64 child) const { return getNode(parent)->getChild(1) == child; }

    // dynamictree/hkcddynamictree.inl:1609 (layout as in our verified 0x1415dd840)
    __forceinline unsigned __int64 nextRightNode(unsigned __int64 node, unsigned __int64 root) const
    {
        if (!node) return 0;
        unsigned __int64 parent = getNode(node)->getParent();
        unsigned __int64 rightNode = node;
        while (parent != root && internalIndex(parent, rightNode))
        {
            rightNode = parent;
            parent = getNode(parent)->getParent();
        }
        unsigned __int64 next = parent ? getNode(parent)->getChild(1) : rightNode;
        if (parent == root && next == rightNode) return 0;
        return next;
    }

    // dynamictree/hkcddynamictree.inl:1588
    __forceinline unsigned __int64 nextLeftNode(unsigned __int64 node, unsigned __int64 root) const
    {
        if (node)
        {
            if (getNode(node)->isInternal()) return getNode(node)->getChild(0);
            return nextRightNode(node, root);
        }
        return 0;
    }

    // src: PC_PDB_2019 0x141598560 (params node, collector; local parent; inlined isInternal, getNode, nextLeftNode, getChild, append)
    template <typename COLLECTOR>
    __forceinline void collectLeavesWithCollector(unsigned __int64 node, COLLECTOR& collector) const
    {
        if (node)
        {
            const unsigned __int64 parent = node;
            if (getNode(node)->isInternal())
            {
                for (node = getNode(node)->getChild(0); node; node = nextLeftNode(node, parent))
                {
                    if (!getNode(node)->isInternal()) collector.append(this, node);
                }
            }
            else
            {
                collector.append(this, node);
            }
        }
    }

    unsigned int m_numLeaves;
    unsigned int m_path;
    unsigned __int64 m_root;
};

}

template<> struct hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>
{
};

template<> struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
    template<class PROVIDER> struct BuildGeometryProvider
    {
        virtual ~BuildGeometryProvider();
        virtual int getNumVertices() const;
        virtual void getVertex(int vertexIndex, hkVector4f& vertexOut) const;
        // staticmeshtree/hkcdstaticmeshtreebuildtypes.inl:51, 53, 60, 66 (PC_PDB_2019: all inlined here)
        int getNumTriangles() const { return m_provider.getNumTriangles(); }
        void getIndices(int ti, int* indices) const
        {
            m_provider.getIndices(ti, indices);
            indices[0] = m_vMap[indices[0]];
            indices[1] = m_vMap[indices[1]];
            indices[2] = m_vMap[indices[2]];
        }
        void getCustomPrimitiveInfos(int cpi, hkcdStaticMeshTreeBase::BuildCustomInfos& infos) const { m_provider.getCustomPrimitiveInfos(cpi, infos); }
        __forceinline int getIndex(int ti, int vi) const { int i[3]; getIndices(ti, i); return i[vi]; }
        const PROVIDER& m_provider;
        hkArray<int, hkContainerHeapAllocator> m_vMap;
    };

    struct EdgeBase
    {
        __forceinline int t() const { return m_t; }
        __forceinline int s() const { return m_s; }
        __forceinline int s(int offset) const { return (s() + offset) % 3; }
        unsigned int m_t : 30;
        unsigned int m_s : 2;
    };

    struct Quad
    {
        template<class PROVIDER> __forceinline int index(const PROVIDER& provider, int i) const
        {
            switch (i)
            {
            case 0: return provider.getIndex(m_edges[0].t(), m_edges[0].s(1));
            case 1: return provider.getIndex(m_edges[0].t(), m_edges[0].s(2));
            case 2: return provider.getIndex(m_edges[1].t(), m_edges[1].s(1));
            case 3: return provider.getIndex(m_edges[1].t(), m_edges[1].s(2));
            default: return -1;
            }
        }
        EdgeBase m_edges[2];
        float m_value;
    };

    // src: PC_PDB_2019 (DynamicTree is a struct nested in hkcdStaticMeshTree: AEBUDynamicTree@1@ in the decorated name)
    struct DynamicTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>
    {
    };

    struct SubTree
    {
        template<class BUILDER> struct VertexCounter
        {
            VertexCounter(const BUILDER& provider, const hkArray<Quad, hkContainerHeapAllocator>& quads)
                : m_provider(provider), m_quads(quads)
            {
            }
            // src: PC_PDB_2019 0x141585ae0 (params tree, leaf; locals di, indices, n, bci, cnt, i; staticmeshtree/hkcdstaticmeshtreebuilder.inl:1493-1526)
            template<class TREE, class NODE> __forceinline void append(const TREE* tree, NODE leaf)
            {
                if (m_vertices.isFull()) return;
                const int di = (int)tree->getNode(leaf)->getChild(1);
                int indices[4] = { 0, 0, 0, 0 };
                int n = 0;
                if (di >= m_quads.getSize())
                {
                    if (di >= m_quads.getSize() + m_provider.getNumTriangles())
                    {
                        hkcdStaticMeshTreeBase::BuildCustomInfos bci;
                        m_provider.getCustomPrimitiveInfos(di - m_quads.getSize() - m_provider.getNumTriangles(), bci);
                        const int cnt = bci.m_tags.getSize() + 2;
                        for (int i = 0; i < cnt; i++)
                        {
                            if (m_vertices.isFull()) break;
                            m_vertices.pushBack(-1);
                        }
                    }
                    else
                    {
                        m_provider.getIndices(di - m_quads.getSize(), indices);
                        n = 3;
                    }
                }
                else
                {
                    const Quad& quad = m_quads[di];
                    indices[0] = quad.index(m_provider, 0);
                    indices[1] = quad.index(m_provider, 1);
                    indices[2] = quad.index(m_provider, 2);
                    indices[3] = quad.index(m_provider, 3);
                    n = 4;
                }
                for (int i = 0; i < n; i++)
                {
                    if (m_vertices.indexOf(indices[i]) == -1)
                    {
                        m_vertices.pushBack(indices[i]);
                        if (m_vertices.isFull()) break;
                    }
                }
            }
            const BUILDER& m_provider;
            const hkArray<Quad, hkContainerHeapAllocator>& m_quads;
            hkFixedInplaceArray<int, 256> m_vertices;
        };

        // src: PC_PDB_2019 0x141599bc0 (params tree, provider, quads; local vc)
        template<class BUILDER> int countVertices(const DynamicTree& tree, const BUILDER& provider, const hkArray<Quad, hkContainerHeapAllocator>& quads) const
        {
            if (m_numVertices < 0)
            {
                VertexCounter<BUILDER> vc(provider, quads);
                tree.collectLeavesWithCollector(m_node, vc);
                m_numVertices = vc.m_vertices.getSize();
            }
            return m_numVertices;
        }

        // src: PC_PDB_2019 SubTree (size 0x18)
        unsigned __int64 m_node;	// 0x00
        int m_layer;				// 0x08
        int m_numLeaves;			// 0x0c
        mutable int m_numVertices;	// 0x10

    };
};

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::SubTree::VertexCounter<hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> > VertexCounterType;
// @f4-second-body 0x141585ae0
template void VertexCounterType::append<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>, unsigned long long>(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>*, unsigned long long);

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BuildGeometryProvider<hknpCompressedMeshShapeInternals::GeometryProvider> BuildGeometryProviderType;
// @f4-second-body 0x1415e60e0
template int BuildGeometryProviderType::getIndex(int, int) const;
// @f4-second-body 0x1415e6150
template void BuildGeometryProviderType::getIndices(int, int*) const;
// @f4-second-body 0x1415e5270
template void BuildGeometryProviderType::getCustomPrimitiveInfos(int, hkcdStaticMeshTreeBase::BuildCustomInfos&) const;

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::Quad QuadType;
// src: PC_PDB_2019 0x14159bd60
// @f4-second-body 0x14159bd60
template int QuadType::index<BuildGeometryProviderType>(const BuildGeometryProviderType&, int) const;
// src: PC_PDB_2019 0x141573b70
// @f4-second-body 0x141573b70
template unsigned __int64 hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::nextLeftNode(unsigned __int64, unsigned __int64) const;
// src: PC_PDB_2019 0x141573be0
// @f4-second-body 0x141573be0
template unsigned __int64 hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::nextRightNode(unsigned __int64, unsigned __int64) const;

// @f4-second-body 0x141598560
template void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::collectLeavesWithCollector<VertexCounterType>(unsigned __int64, VertexCounterType&) const;

typedef hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun> StaticMeshTreeType;
template int StaticMeshTreeType::SubTree::countVertices<BuildGeometryProviderType>(const StaticMeshTreeType::DynamicTree&, const BuildGeometryProviderType&, const hkArray<StaticMeshTreeType::Quad, hkContainerHeapAllocator>&) const;
}   // namespace ns_hkcdStaticMeshTree_SubTree_countVertices
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_FLOAT_MAX")
#pragma pop_macro("HK_REAL_MAX")

// @f4 0x14159cd80
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryScaled_processChildren_hknpCompressedMeshShape {
// Builds on an earlier contributor's 397 B draft of the sibling 0x1415947f0 (2026-12-04).
// src: PC_PDB_2019 0x14159cd80
// hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processChildren<Section, NodeContext> (out of line).
// Same body as this account's matched sibling 0x141596a10 (reused exit fraction variable, second early-out read
// into a local).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;

    __forceinline const hkSimdReal& getEarlyOutHitFraction() const { return m_earlyOutHitFraction; }
};

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x120) is read here.
    struct ShapeCastQueryBase
    {
        hkUint8 m_pad0[0x120];
        hknpCollisionQueryCollector* m_collector;
    };

    // Private stand-in: the scaled shape cast query (448 bytes); only the members read here are laid out.
    struct ShapeCastQueryScaled : public ShapeCastQueryBase
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children)
        {
            hkAabb local[2];
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, local[0]);
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, local[1]);
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(local[0].m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(local[0].m_max, m_halfExtent);
            aabbs[1].m_min.setSub(local[1].m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(local[1].m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, aabbs[0], entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, aabbs[1], entry1, tMax1);
            hkSimdReal exitFraction;
            exitFraction.setMin(tMax1.horizontalMin<3>(), m_collector->m_earlyOutHitFraction);
            const bool hit1 = entry1.isLessEqual(exitFraction) != 0;
            int mask = hit1 ? 2 : 0;
            const hkSimdReal early0 = m_collector->m_earlyOutHitFraction;
            exitFraction.setMin(tMax0.horizontalMin<3>(), early0);
            const bool hit0 = entry0.isLessEqual(exitFraction) != 0;
            mask |= (int)hit0;
            if (mask == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return mask;
        }

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
        hkTransformf m_targetToWorldWithScale;
        int m_selectResult;
    };
}

template int hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processChildren<hkcdStaticMeshTreeBase::Section, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext>(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext* children);
}   // namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryScaled_processChildren_hknpCompressedMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14159d630
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryScaled_processChildren_hknpCompressedMeshShape_2 {
// Builds on an earlier contributor's 397 B draft of the sibling 0x1415947f0 (2026-12-04).
// src: PC_PDB_2019 0x14159d630
// hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processChildren<hknpCompressedMeshShapeTree, NodeContext> (out of line).
// Same body as this account's matched sibling 0x141596a10 (reused exit fraction variable, second early-out read
// into a local).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;

    __forceinline const hkSimdReal& getEarlyOutHitFraction() const { return m_earlyOutHitFraction; }
};

namespace hkAabbUtil
{
    void calcAabb(const hkTransformf& transform, const hkAabb& aabbIn, hkAabb& aabbOut);
}

// Private stand-in: the ray-vs-AABB slab test (entry fraction clamped at 0; the exit slabs are returned so the
// caller can clamp them at the early-out fraction).
__forceinline void hkcdRayAabbEntryStandIn(const hkcdRay& ray, const hkAabb& aabb, hkSimdReal& entryOut, hkVector4& tMaxOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    tMaxOut.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis5;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage5
    {
    public:
        typedef Codec3Axis5 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpCompressedMeshShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
};

namespace hknpCompressedMeshShapeInternals
{
    // Private stand-in: only the collector pointer (+0x120) is read here.
    struct ShapeCastQueryBase
    {
        hkUint8 m_pad0[0x120];
        hknpCollisionQueryCollector* m_collector;
    };

    // Private stand-in: the scaled shape cast query (448 bytes); only the members read here are laid out.
    struct ShapeCastQueryScaled : public ShapeCastQueryBase
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children)
        {
            hkAabb local[2];
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, local[0]);
            hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, local[1]);
            hkAabb aabbs[2];
            aabbs[0].m_min.setSub(local[0].m_min, m_halfExtent);
            aabbs[0].m_max.setAdd(local[0].m_max, m_halfExtent);
            aabbs[1].m_min.setSub(local[1].m_min, m_halfExtent);
            aabbs[1].m_max.setAdd(local[1].m_max, m_halfExtent);

            hkSimdReal entry0, entry1;
            hkVector4 tMax0, tMax1;
            hkcdRayAabbEntryStandIn(m_ray, aabbs[0], entry0, tMax0);
            hkcdRayAabbEntryStandIn(m_ray, aabbs[1], entry1, tMax1);
            hkSimdReal exitFraction;
            exitFraction.setMin(tMax1.horizontalMin<3>(), m_collector->m_earlyOutHitFraction);
            const bool hit1 = entry1.isLessEqual(exitFraction) != 0;
            int mask = hit1 ? 2 : 0;
            const hkSimdReal early0 = m_collector->m_earlyOutHitFraction;
            exitFraction.setMin(tMax0.horizontalMin<3>(), early0);
            const bool hit0 = entry0.isLessEqual(exitFraction) != 0;
            mask |= (int)hit0;
            if (mask == 3)
            {
                m_selectResult = (bool)entry1.isLess(entry0);
            }
            return mask;
        }

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
        hkTransformf m_targetToWorldWithScale;
        int m_selectResult;
    };
}

template int hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processChildren<hknpCompressedMeshShapeTree, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(
    const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext* children);
}   // namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryScaled_processChildren_hknpCompressedMeshShape_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415ba650
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryScaled_processNode_hknpCompressedMeshShape {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ??$processNode@USection@hkcdStaticMeshTreeBase@@UNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@@ShapeCastQueryScaled@hknpCompressedMeshShapeInternals@@QEBAIAEBUNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP
// source: Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Compressed/hknpCompressedMeshShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
template<class T0> class hknpSparseCompactMap;
template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;
namespace hkcdStaticTree {
	template<class T0> struct DynamicStorage;
}
namespace hkcdStaticTree {
	template<class T0> class Tree;
}
template<class T0, class T1> struct hkcdStaticMeshTree;
template<class T0> struct hkBitFieldStorage;
template<class T0> class hkBitFieldBase;
template<class T0> class hkRelArray;
struct hkAabb16;
class hkBitField;
class hkRefCountedProperties;
struct hkcdFourAabb;
struct hkcdRay;
struct hkcdSimdTree;
struct hkcdStaticMeshTreeBase;
namespace hkcdStaticTree {
	struct Codec3Axis;
}
namespace hkcdStaticTree {
	struct Codec3Axis4;
}
namespace hkcdStaticTree {
	struct Codec3Axis5;
}
namespace hkcdStaticTree {
	class DynamicStorage4;
}
namespace hkcdStaticTree {
	class DynamicStorage5;
}
class hkcdVertex;
class hknpBody;
struct hknpBodyId;
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyQualityId;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpClosestPointsQuery;
struct hknpCollisionDispatchType;
class hknpCollisionFilter;
struct hknpCollisionFlags;
struct hknpCollisionQuery;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryContext;
class hknpCollisionQueryDispatcherBase;
class hknpCompositeShape;
class hknpCompressedMeshShape;
struct hknpCompressedMeshShapeData;
struct hknpCompressedMeshShapeInternals;
struct hknpCompressedMeshShapeTree;
struct hknpCompressedMeshShapeTreeDataRun;
struct hknpCompressedMeshShapeTreeDataRunData;
class hknpConvexPolytopeShape;
class hknpConvexShape;
struct hknpMaterialId;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMotionId;
struct hknpMotionIdBaseDiscriminant;
struct hknpQueryFilterData;
class hknpShape;
struct hknpShapeCastQuery;
struct hknpShapeKeyMask;
struct hknpShapeKeyPath;
struct hknpShapeQueryInfo;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;
};
namespace hkcdStaticTree {
	struct Codec3Axis
	{
		unsigned char m_xyz[3];
	};
}
namespace hkcdStaticTree {
	struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis
	{
		unsigned char m_hiData;
		unsigned char m_loData;
	};
}
namespace hkcdStaticTree {
	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis5>
	{
		hkArray<hkcdStaticTree::Codec3Axis5,hkContainerHeapAllocator> m_nodes;
	};
}
namespace hkcdStaticTree {
	class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>
	{
	public:
	};
}
namespace hkcdStaticTree {
	template<> class Tree<hkcdStaticTree::DynamicStorage5> : public hkcdStaticTree::DynamicStorage5
	{
	public:
		hkAabb m_domain;
	};
}
struct hknpCompressedMeshShapeTreeDataRunData
{
	unsigned short m_data;
};
struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters;
	struct Primitive;
	struct Section;
	template<class T0> struct PrimitiveDataRunBase
	{
		T0 m_value;
		unsigned char m_index;
		unsigned char m_count;
	};
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;
	};
	int m_numPrimitiveKeys;
	int m_bitsPerKey;
	unsigned int m_maxKeyValue;
	hkArray<hkcdStaticMeshTreeBase::Section,hkContainerHeapAllocator> m_sections;
	hkArray<hkcdStaticMeshTreeBase::Primitive,hkContainerHeapAllocator> m_primitives;
	hkArray<unsigned short,hkContainerHeapAllocator> m_sharedVerticesIndex;
};
template<> struct hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>
{
};
struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>
{
};
template<> struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun> : public hkcdStaticMeshTreeBase
{
	struct BaseUnaryQuery;
	struct Decoder;
	struct Decoder
	{
		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;
		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;
		const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>* m_mesh;
		const hkcdStaticMeshTreeBase::Section* m_section;
		const hkcdStaticMeshTreeBase::Primitive* m_primitives;
		const unsigned int* m_packedVertices;
		const unsigned __int64* __restrict m_sharedVertices;
		const unsigned short* m_sharedVerticesIndex;
		int m_firstSharedIndex;
		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;
		int m_sectionIndex;
		int m_nodeSectionIndex;
	};
	struct BaseUnaryQuery
	{
		hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21u>,hknpCompressedMeshShapeTreeDataRun>::Decoder m_decoder;
	};
	hkArray<unsigned int,hkContainerHeapAllocator> m_packedVertices;
	hkArray<unsigned __int64,hkContainerHeapAllocator> m_sharedVertices;
	hkArray<hknpCompressedMeshShapeTreeDataRun,hkContainerHeapAllocator> m_primitiveDataRuns;
};
namespace hkcdStaticTree {
	struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis
	{
		unsigned char m_data;
	};
}
namespace hkcdStaticTree {
	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis4>
	{
		hkArray<hkcdStaticTree::Codec3Axis4,hkContainerHeapAllocator> m_nodes;
	};
}
namespace hkcdStaticTree {
	class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>
	{
	public:
	};
}
namespace hkcdStaticTree {
	template<> class Tree<hkcdStaticTree::DynamicStorage4> : public hkcdStaticTree::DynamicStorage4
	{
	public:
		struct NodeContext;
		struct Slot;
		struct Slot
		{
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot
		{
			const hkcdStaticTree::Codec3Axis4* m_node;
		};
		hkAabb m_domain;
	};
}
template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >
{
	hkArray<unsigned int,hkContainerHeapAllocator> m_words;
	int m_numBits;
};
template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;
};
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >
{
public:
};
struct hknpCollisionDispatchType
{
	enum Enum {};
};
class hknpShape : public hkReferencedObject
{
public:
	enum FlagsEnum {};
	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;
	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;
	unsigned char m_numShapeKeyBits;
	float m_convexRadius;
	unsigned __int64 m_userData;
	hkRefCountedProperties* m_properties;
	unsigned char pad_0028[0x8];
};
template<> class hknpSparseCompactMap<unsigned short>
{
public:
	unsigned int m_secondaryKeyMask;
	uint32_t m_sencondaryKeyBits;
	hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;
	hkArray<unsigned short,hkContainerHeapAllocator> m_valueAndSecondaryKeys;
};
class hknpCompositeShape : public hknpShape
{
public:
	hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
	unsigned int m_shapeTagCodecInfo;
};
class hknpCompressedMeshShape : public hknpCompositeShape
{
public:
	hkBitField m_quadIsFlat;
	hknpCompressedMeshShapeData* m_data;
	hkBitField m_triangleIsInterior;
	int m_numTriangles;
	int m_numConvexShapes;
};
struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape
{
	struct BaseUnaryQuery;
	struct KeyMask;
	struct ShapeCastQueryBase;
	struct ShapeCastQueryScaled;
	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const hknpCompressedMeshShapeInternals::KeyMask* m_mask;
	};
	struct ShapeCastQueryBase : public hknpCompressedMeshShapeInternals::BaseUnaryQuery
	{
		hkTransformf m_queryToMesh;
		hknpCollisionQueryContext* m_queryContext;
		const hknpShapeCastQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpQueryFilterData* __restrict m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpCompositeShape* m_targetShape;
		char m_queryAndTargetSwapped;
		hknpCollisionQueryCollector* m_collector;
		hknpCollisionQueryCollector* __restrict m_startCollector;
	};
	struct ShapeCastQueryScaled : public hknpCompressedMeshShapeInternals::ShapeCastQueryBase
	{
		unsigned int processNode(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& node) const;
		hkcdRay m_ray;
		hkVector4f m_halfExtent;
		hkTransformf m_targetToWorldWithScale;
		int m_selectResult;
	};
};
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};
namespace hkAabbUtil {
	void calcAabb(hkTransformf const & BvToWorld, hkAabb const & aabb, hkAabb & aabbOut);
}
unsigned int hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processNode(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& node) const
{
	hkSimdFloat32 fraction;
	fraction = m_collector->m_earlyOutThreshold;
	hkAabb targetAabbWs;
	hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, targetAabbWs);
	int hit;
	hit = 0;
	int zero = 0;
	hkAabb extAabb;
	extAabb.m_min.setSub(targetAabbWs.m_min, m_halfExtent);
	extAabb.m_max.setAdd(targetAabbWs.m_max, m_halfExtent);
	hkVector4f d0;
	d0.setSub(extAabb.m_min, m_ray.m_origin);
	hkVector4f d1 = extAabb.m_max;
	d1.setSub(d1, m_ray.m_origin);
	hkVector4f t0 = d0;
	t0.setMul(t0, m_ray.m_invDirection);
	hkVector4f t1 = d1;
	t1.setMul(t1, m_ray.m_invDirection);
	hkVector4f tmin;
	tmin.setMin(t0, t1);
	hkVector4f tmax;
	tmax.setMax(t0, t1);
	hkSimdFloat32 entry = tmin.horizontalMax<3>();
	entry.setMax(entry, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	hkSimdFloat32 exit = tmax.horizontalMin<3>();
	hkSimdFloat32 limit = fraction;
	exit.setMin(exit, limit);
	if (entry.isLessEqual(exit))
	{
		hit = 1;
	}
	return entry.isLessEqual(exit);
}
}   // namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryScaled_processNode_hknpCompressedMeshShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415baca0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryScaled_processNode_hknpCompressedMeshShape_2 {
// permuter: matched under flags: /O2 /GS- /MD /GR /fp:fast

// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout

// target: ??$processNode@USection@hkcdStaticMeshTreeBase@@UNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@@ShapeCastQueryScaled@hknpCompressedMeshShapeInternals@@QEBAIAEBUNodeContext@?$Tree@VDynamicStorage4@hkcdStaticTree@@@hkcdStaticTree@@@Z

// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Physics/hknpPhysics.h -Gd -TP

// source: Havok/Physics/Physics/Collide/Shape/Composite/Mesh/Compressed/hknpCompressedMeshShape.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)

#ifndef HK_DISABLE_MATH_CONSTRUCTORS

#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built

#endif


template<class T0> class hknpSparseCompactMap;

template<class T0, class T1, int V2, int V3> struct hkcdStaticMeshTreeCommonConfig;

namespace hkcdStaticTree {

	template<class T0> struct DynamicStorage;

}

namespace hkcdStaticTree {

	template<class T0> class Tree;

}

template<class T0, class T1> struct hkcdStaticMeshTree;

template<class T0> struct hkBitFieldStorage;

template<class T0> class hkBitFieldBase;

template<class T0> class hkRelArray;

struct hkAabb16;

class hkBitField;

class hkRefCountedProperties;

struct hkcdFourAabb;

struct hkcdRay;

struct hkcdSimdTree;

struct hkcdStaticMeshTreeBase;

namespace hkcdStaticTree {

	struct Codec3Axis;

}

namespace hkcdStaticTree {

	struct Codec3Axis4;

}

namespace hkcdStaticTree {

	struct Codec3Axis5;

}

namespace hkcdStaticTree {

	class DynamicStorage4;

}

namespace hkcdStaticTree {

	class DynamicStorage5;

}

class hkcdVertex;

class hknpBody;

struct hknpBodyId;

struct hknpBodyIdBaseDiscriminant;

struct hknpBodyQualityId;

struct hknpBodyQualityIdBaseDiscriminant;

struct hknpClosestPointsQuery;

struct hknpCollisionDispatchType;

class hknpCollisionFilter;

struct hknpCollisionFlags;

struct hknpCollisionQuery;

class hknpCollisionQueryCollector;

struct hknpCollisionQueryContext;

class hknpCollisionQueryDispatcherBase;

class hknpCompositeShape;

class hknpCompressedMeshShape;

struct hknpCompressedMeshShapeData;

struct hknpCompressedMeshShapeInternals;

struct hknpCompressedMeshShapeTree;

struct hknpCompressedMeshShapeTreeDataRun;

struct hknpCompressedMeshShapeTreeDataRunData;

class hknpConvexPolytopeShape;

class hknpConvexShape;

struct hknpMaterialId;

struct hknpMaterialIdBaseDiscriminant;

struct hknpMotionId;

struct hknpMotionIdBaseDiscriminant;

struct hknpQueryFilterData;

class hknpShape;

struct hknpShapeCastQuery;

struct hknpShapeKeyMask;

struct hknpShapeKeyPath;

struct hknpShapeQueryInfo;

class hknpShapeTagCodec;

class hknpTriangleShape;

struct hkcdRay

{

	hkVector4f m_origin;

	hkVector4f m_direction;

	hkVector4f m_invDirection;

};

namespace hkcdStaticTree {

	struct Codec3Axis

	{

		unsigned char m_xyz[3];

	};

}

namespace hkcdStaticTree {

	struct Codec3Axis5 : public hkcdStaticTree::Codec3Axis

	{

		unsigned char m_hiData;

		unsigned char m_loData;

	};

}

namespace hkcdStaticTree {

	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis5>

	{

		hkArray<hkcdStaticTree::Codec3Axis5,hkContainerHeapAllocator> m_nodes;

	};

}

namespace hkcdStaticTree {

	class DynamicStorage5 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis5>

	{

	public:

	};

}

namespace hkcdStaticTree {

	template<> class Tree<hkcdStaticTree::DynamicStorage5> : public hkcdStaticTree::DynamicStorage5
	{
	public:
		struct Slot { hkAabb m_aabb; hkPadSpu<int> m_index; };
		struct NodeContext : Slot { const hkcdStaticTree::Codec3Axis5* m_node; };
		hkAabb m_domain;
	};

}

struct hknpCompressedMeshShapeTreeDataRunData

{

	unsigned short m_data;

};

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>

{

	struct CodecParameters;

	struct Primitive;

	struct Section;

	template<class T0> struct PrimitiveDataRunBase

	{

		T0 m_value;

		unsigned char m_index;

		unsigned char m_count;

	};

	struct CodecParameters

	{

		hkVector4f m_origin;

		hkVector4f m_scale;

	};

	int m_numPrimitiveKeys;

	int m_bitsPerKey;

	unsigned int m_maxKeyValue;

	hkArray<hkcdStaticMeshTreeBase::Section,hkContainerHeapAllocator> m_sections;

	hkArray<hkcdStaticMeshTreeBase::Primitive,hkContainerHeapAllocator> m_primitives;

	hkArray<unsigned short,hkContainerHeapAllocator> m_sharedVerticesIndex;

};

template<> struct hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>

{

};

struct hknpCompressedMeshShapeTreeDataRun : public hkcdStaticMeshTreeBase::PrimitiveDataRunBase<hknpCompressedMeshShapeTreeDataRunData>

{

};

template<> struct hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun> : public hkcdStaticMeshTreeBase

{

	struct BaseUnaryQuery;

	struct Decoder;

	struct Decoder

	{

		hkcdStaticMeshTreeBase::CodecParameters m_sharedParms;

		hkcdStaticMeshTreeBase::CodecParameters m_packedParms;

		const hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>* m_mesh;

		const hkcdStaticMeshTreeBase::Section* m_section;

		const hkcdStaticMeshTreeBase::Primitive* m_primitives;

		const unsigned int* m_packedVertices;

		const unsigned __int64* __restrict m_sharedVertices;

		const unsigned short* m_sharedVerticesIndex;

		int m_firstSharedIndex;

		const hknpCompressedMeshShapeTreeDataRun* m_primitiveDataRuns;

		int m_sectionIndex;

		int m_nodeSectionIndex;

	};

	struct BaseUnaryQuery

	{

		hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21u>,hknpCompressedMeshShapeTreeDataRun>::Decoder m_decoder;

	};

	hkArray<unsigned int,hkContainerHeapAllocator> m_packedVertices;

	hkArray<unsigned __int64,hkContainerHeapAllocator> m_sharedVertices;

	hkArray<hknpCompressedMeshShapeTreeDataRun,hkContainerHeapAllocator> m_primitiveDataRuns;

};

namespace hkcdStaticTree {

	struct Codec3Axis4 : public hkcdStaticTree::Codec3Axis

	{

		unsigned char m_data;

	};

}

namespace hkcdStaticTree {

	template<> struct DynamicStorage<hkcdStaticTree::Codec3Axis4>

	{

		hkArray<hkcdStaticTree::Codec3Axis4,hkContainerHeapAllocator> m_nodes;

	};

}

namespace hkcdStaticTree {

	class DynamicStorage4 : public hkcdStaticTree::DynamicStorage<hkcdStaticTree::Codec3Axis4>

	{

	public:

	};

}

namespace hkcdStaticTree {

	template<> class Tree<hkcdStaticTree::DynamicStorage4> : public hkcdStaticTree::DynamicStorage4

	{

	public:

		struct NodeContext;

		struct Slot;

		struct Slot

		{

			hkAabb m_aabb;

			hkPadSpu<int> m_index;

		};

		struct NodeContext : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::Slot

		{

			const hkcdStaticTree::Codec3Axis4* m_node;

		};

		hkAabb m_domain;

	};

}

template<> struct hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> >

{

	hkArray<unsigned int,hkContainerHeapAllocator> m_words;

	int m_numBits;

};

template<> class hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >

{

public:

	hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > m_storage;

};

class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int,hkContainerHeapAllocator> > >

{

public:

};

struct hknpCollisionDispatchType

{

	enum Enum {};

};

class hknpShape : public hkReferencedObject

{

public:

	enum FlagsEnum {};

	hkFlags<hknpShape::FlagsEnum,unsigned short> m_flags;

	hkEnum<hknpCollisionDispatchType::Enum,unsigned char> m_dispatchType;

	unsigned char m_numShapeKeyBits;

	float m_convexRadius;

	unsigned __int64 m_userData;

	hkRefCountedProperties* m_properties;

	unsigned char pad_0028[0x8];

};

template<> class hknpSparseCompactMap<unsigned short>

{

public:

	unsigned int m_secondaryKeyMask;

	uint32_t m_sencondaryKeyBits;

	hkArray<unsigned short,hkContainerHeapAllocator> m_primaryKeyToIndex;

	hkArray<unsigned short,hkContainerHeapAllocator> m_valueAndSecondaryKeys;

};

class hknpCompositeShape : public hknpShape

{

public:

	hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;

	unsigned int m_shapeTagCodecInfo;

};

class hknpCompressedMeshShape : public hknpCompositeShape

{

public:

	hkBitField m_quadIsFlat;

	hknpCompressedMeshShapeData* m_data;

	hkBitField m_triangleIsInterior;

	int m_numTriangles;

	int m_numConvexShapes;

};

struct hknpCompressedMeshShapeInternals : public hknpCompressedMeshShape

{

	struct BaseUnaryQuery;

	struct KeyMask;

	struct ShapeCastQueryBase;

	struct ShapeCastQueryScaled;

	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int,unsigned __int64,11,21>,hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery

	{

		int m_bitsShift;

		const hknpCompressedMeshShapeInternals::KeyMask* m_mask;

	};

	struct ShapeCastQueryBase : public hknpCompressedMeshShapeInternals::BaseUnaryQuery

	{

		hkTransformf m_queryToMesh;

		hknpCollisionQueryContext* m_queryContext;

		const hknpShapeCastQuery* m_query;

		const hknpShapeQueryInfo* m_queryShapeInfo;

		const hknpQueryFilterData* __restrict m_targetShapeFilterData;

		const hknpShapeTagCodec* m_targetShapeTagCodec;

		const hknpShapeQueryInfo* m_targetShapeInfo;

		const hknpCompositeShape* m_targetShape;

		char m_queryAndTargetSwapped;

		hknpCollisionQueryCollector* m_collector;

		hknpCollisionQueryCollector* __restrict m_startCollector;

	};

	struct ShapeCastQueryScaled : public hknpCompressedMeshShapeInternals::ShapeCastQueryBase

	{

		template<class T0, class T1> unsigned int processNode(const T1& node) const;

		hkcdRay m_ray;

		hkVector4f m_halfExtent;

		hkTransformf m_targetToWorldWithScale;

		int m_selectResult;

	};

};

class hknpCollisionQueryCollector : public hkBaseObject

{

public:

	int m_hints;

	hkSimdFloat32 m_earlyOutThreshold;

};

namespace hkAabbUtil {

	void calcAabb(hkTransformf const & BvToWorld, hkAabb const & aabb, hkAabb & aabbOut);

}

template<> unsigned int hknpCompressedMeshShapeInternals::ShapeCastQueryScaled::processNode<hknpCompressedMeshShapeTree, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext>(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& node) const

{

	hkSimdFloat32 fraction;

	fraction = m_collector->m_earlyOutThreshold;

	hkAabb targetAabbWs;

	hkAabbUtil::calcAabb(m_targetToWorldWithScale, node.m_aabb, targetAabbWs);

	int hit;

	hit = 0;

	int zero = 0;

	hkAabb extAabb;

	extAabb.m_min.setSub(targetAabbWs.m_min, m_halfExtent);

	extAabb.m_max.setAdd(targetAabbWs.m_max, m_halfExtent);

	hkVector4f d0;

	d0.setSub(extAabb.m_min, m_ray.m_origin);

	hkVector4f d1 = extAabb.m_max;

	d1.setSub(d1, m_ray.m_origin);

	hkVector4f t0 = d0;

	t0.setMul(t0, m_ray.m_invDirection);

	hkVector4f t1 = d1;

	t1.setMul(t1, m_ray.m_invDirection);

	hkVector4f tmin;

	tmin.setMin(t0, t1);

	hkVector4f tmax;

	tmax.setMax(t0, t1);

	hkSimdFloat32 entry = tmin.horizontalMax<3>();

	entry.setMax(entry, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

	hkSimdFloat32 exit = tmax.horizontalMin<3>();

	hkSimdFloat32 limit = fraction;

	exit.setMin(exit, limit);

	if (entry.isLessEqual(exit))

	{

		hit = 1;

	}

	return entry.isLessEqual(exit);

}
}   // namespace ns_hknpCompressedMeshShapeInternals_ShapeCastQueryScaled_processNode_hknpCompressedMeshShape_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415cc6f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_10 {
// src: PC_PDB_2019 0x1415cc6f0
extern "C" { extern __declspec(align(16)) const unsigned int hkcdStaticTree_Codec3Axis_v_mask[4]; }
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*reinterpret_cast<Handle*>(&m_nodes[(int)idx]) = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *reinterpret_cast<const Handle*>(&m_nodes[(int)node]);
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& leftNode, const Codec3Axis& rightNode, hkAabb& leftOut, hkAabb& rightOut)
		{
			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(hkcdStaticTree_Codec3Axis_v_mask);

			hkIntVector v0; v0.loadNotAligned<1>((const hkUint32*)leftNode.m_xyz);
			v0.setSplit8To32(v0);
			hkIntVector hi0; hi0.setShiftRight32<4>(v0);
			hkIntVector lo0; lo0.setAnd(v0, mask);

			hkIntVector v1; v1.loadNotAligned<1>((const hkUint32*)rightNode.m_xyz);
			v1.setSplit8To32(v1);
			hkIntVector hi1; hi1.setShiftRight32<4>(v1);
			hkIntVector lo1; lo1.setAnd(v1, mask);

			hkVector4f fLo0, fHi0, fLo1, fHi1;
			hi0.convertS32ToF32(fHi0);
			lo0.convertS32ToF32(fLo0);
			hi1.convertS32ToF32(fHi1);
			lo1.convertS32ToF32(fLo1);

			fLo0.mul(fLo0); fHi0.mul(fHi0); fLo1.mul(fLo1); fHi1.mul(fHi1);
			leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
			leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
			rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
			rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
		template <typename TREE, typename SUBTREE, typename CTX>
		__forceinline hkUint32 enterSubTree(const TREE& t, const SUBTREE*& s, const CTX& ctx) { return m_query.enterSubTree(t, s, ctx); }
	};

	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			const hkVector4fComparison a = x.m_max.greaterEqual(y.m_min);
			const hkVector4fComparison b = y.m_max.greaterEqual(x.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <typename TREE>
struct HkcdUnaryLeafDispatch
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const TREE& tree, STACK& stackInstance, QUERY& query, const typename TREE::NodeContext& context)
	{
		tree.processLeaf(context, query);
	}
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					switch (query.processChildren(children))
					{
					case 1: context = children[0]; continue;
					case 2: context = children[1]; continue;
					case 3: { const int first = query.select(); tree.setSlotFromContext(children[1 - first], stackInstance.push()); context = children[first]; continue; }
					case 0: goto pop_node;
					default: break;
					}
				}
				else
				{
					HkcdUnaryLeafDispatch<TREE>::processLeaf(tree, stackInstance, query, context);
				}
pop_node:
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

namespace hkAabbUtil
{
	void __cdecl calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

namespace hkcdStaticTree
{
	template <int N_BITS>
	struct Filtering
	{
		static __forceinline int get(const hkUint32* bits, int index)
		{
			return (bits[index / 32] >> (index % 32)) & 1;
		}
	};

	struct Codec3Axis4 : Codec3Axis
	{
		hkUint8 m_data;
		__forceinline hkUint32 isInternal() const { return m_data & 1; }
		__forceinline int getDelta() const { return m_data & 0xFE; }
		__forceinline int getData() const { return m_data >> 1; }
	};

	struct Codec3Axis5 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
		__forceinline hkUint32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 8); }
		__forceinline int getData() const { return ((int)m_hiData << 8) | m_loData; }
	};

	template <typename CODEC>
	struct DynamicStorage45 : public DynamicStorage<CODEC>
	{
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	template <>
	class Tree<DynamicStorage4> : public DynamicStorage4
	{
	public:
		typedef Codec3Axis4 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			const int childIdx1 = context.m_index + context.m_node->getDelta();
			children[0].m_index = childIdx0;
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	template <>
	class Tree<DynamicStorage5> : public DynamicStorage5
	{
	public:
		typedef Codec3Axis5 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			children[0].m_index = childIdx0;
			const int childIdx1 = context.m_index + 2 * context.m_node->getDelta();
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;

		__forceinline void load(const float* const parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}
	};

	struct Primitive
	{
		hkUint8 m_indices[4];
	};

	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirstShared() const { return m_data >> 8; }
			__forceinline hkUint32 getFirstLocal() const { return m_data & 0xFF; }
		};
		struct Primitives
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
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
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;

	__forceinline const Section* getLeafTree(const NodeContext& context) const
	{
		return &m_sections[context.m_node->getData()];
	}
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint32 m_data;
};

template <typename CONFIG, typename DATA_RUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATA_RUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline void setSection(int sectionIdx, bool)
		{
			m_section = &m_mesh->m_sections[sectionIdx];
			m_nodeSectionIndex = sectionIdx;
			m_sectionIndex = sectionIdx;
			m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
			m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
			m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
			m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
			m_packedParms.load(m_section->m_codecParms);
			m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
		}
		__forceinline void setSection(const Section*& section)
		{
			const int sectionIdx = (int)(section - m_mesh->m_sections.begin());
			if (sectionIdx != m_sectionIndex || m_nodeSectionIndex != sectionIdx)
			{
				setSection(sectionIdx, false);
			}
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATA_RUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCompressedMeshShapeData : public hkReferencedObject
{
	hknpCompressedMeshShapeTree m_meshTree;
	hkUint8 m_simdTree[24];
};

class hknpCompressedMeshShape
{
public:
	hkUint8 m_pad0[0x60];
	hknpCompressedMeshShapeData* m_data;
};

namespace hkcdSimdTree
{
	struct LeafCollector
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves) = 0;
		virtual ~LeafCollector() {}
	};
}

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext;
struct hknpAabbQuery { hkUint8 m_pad[0x40]; };
struct hknpClosestPointsQuery { hkUint8 m_pad[0x38]; };
struct hknpShapeQueryInfo
{
	hkPadSpu<const void*> m_body;
	hkPadSpu<const void*> m_rootShape;
	hkPadSpu<const void*> m_parentShape;
	hkUint64 m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
};
struct hknpConvexShape;
struct hknpCompositeShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

class hknpHeightFieldShape
{
public:
	hkUint32 calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
	hkUint32 calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf& heightfieldToWorld, const hkTransformf& worldToHeightfield, const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
};

namespace hknpCompressedMeshShapeInternals
{
	struct KeyMask
	{
		void* m_vtable;
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;

		__forceinline hkUint32 get(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx) const
		{
			const int baseOffset = m_shape->m_data->m_meshTree.m_sections.getSize() << 3;
			const hkUint32* bits = m_filter.begin() + baseOffset;
			return hkcdStaticTree::Filtering<1>::get(bits, ctx.m_index);
		}
	};

	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const KeyMask* m_mask;

		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx)
		{
			(void)from;
			if (!m_mask || m_mask->get(ctx))
			{
				m_decoder.setSection(to);
				return 1;
			}
			return 0;
		}
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkPadSpu<COLLECTOR*> m_collector;

		virtual void addLeaves(const hkUint32* leaves, int numLeaves) {}
		virtual ~AabbOverlaps() {}
		hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context);
	};

	struct GetClosestPointsToConvexQueryBase : public BaseUnaryQuery
	{
		template <typename NODE_CONTEXT> hkUint32 processLeaf(const NODE_CONTEXT& context);
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpConvexShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompositeShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkTransformf m_queryToTarget;
		bool m_queryAndTargetSwapped;
		bool m_isQueryShapePoint;
		hknpCollisionQueryCollector* m_collector;
	};

	struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
	{
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquared);
	};

	struct GetClosestPointsToHeightFieldQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpHeightFieldShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		hknpCollisionQueryCollector* m_collector;
		hknpClosestPointsQuery m_flippedQuery;
		hkTransformf m_queryToTarget;
		hkTransformf m_targetToQuery;
		bool m_queryAndTargetSwapped;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& context);
	};

	struct GetClosestPointsToHeightFieldQueryUnscaled : public GetClosestPointsToHeightFieldQueryBase
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToQuery, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimate(transformedAabb, maxDistSq, &est);
		}

		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToQuery, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToQuery, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}

		__forceinline int select() const { return m_selectResult; }
	};
}

template <>
struct HkcdUnaryLeafDispatch<hknpCompressedMeshShapeTree>
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const hknpCompressedMeshShapeTree& tree, STACK& stackInstance, QUERY& query, const hknpCompressedMeshShapeTree::NodeContext& context)
	{
		const hkcdStaticMeshTreeBase::Section* leafTree = tree.getLeafTree(context);
		if (query.enterSubTree(tree, leafTree, context))
		{
			hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary(*leafTree, stackInstance, query);
		}
	}
};

namespace hknpCompressedMeshShapeInternals
{

	struct GetClosestPointsToHeightFieldQueryScaled0 : public GetClosestPointsToHeightFieldQueryBase
	{
		hkTransformf m_heightfieldToWorld;
		hkTransformf m_worldToHeightfield;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(*m_targetShapeInfo->m_shapeToWorld, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, transformedAabb, maxDistSq, &est);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(*m_targetShapeInfo->m_shapeToWorld, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(*m_targetShapeInfo->m_shapeToWorld, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3) { m_selectResult = (d1 < d0) ? 1 : 0; }
			return mask;
		}
		__forceinline int select() const { return m_selectResult; }
	};

	struct GetClosestPointsToHeightFieldQueryScaled2 : public GetClosestPointsToHeightFieldQueryBase
	{
		hkTransformf m_heightfieldToWorld;
		hkTransformf m_worldToHeightfield;
		hkTransformf m_targetToWorldWithScale;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, transformedAabb, maxDistSq, &est);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3) { m_selectResult = (d1 < d0) ? 1 : 0; }
			return mask;
		}
		__forceinline int select() const { return m_selectResult; }
	};

}


template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdStaticMeshTreeBase::Section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled0
>(
    const hkcdStaticMeshTreeBase::Section&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>&,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled0&
);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_10
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415cd3c0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_13 {
// src: PC_PDB_2019 0x1415cd3c0
// src: PDB 1.10.155
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*reinterpret_cast<Handle*>(&m_nodes[(int)idx]) = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *reinterpret_cast<const Handle*>(&m_nodes[(int)node]);
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& c0, const Codec3Axis& c1, hkAabb& aabb0, hkAabb& aabb1)
		{
			static __declspec(align(16)) const hkFloat32 s_inv226[4] = { 1.0f / 226.0f, 1.0f / 226.0f, 1.0f / 226.0f, 1.0f / 226.0f };
			static __declspec(align(16)) const hkUint32 s_mask[4] = { 15, 15, 15, 0 };

			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(*reinterpret_cast<const hkVector4f*>(s_inv226));

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(s_mask);

			hkIntVector raw0; raw0.load<1>((const hkUint32*)c0.m_xyz);
			hkIntVector unpacked0; unpacked0.setSplit8To32(raw0);
			hkIntVector raw1; raw1.load<1>((const hkUint32*)c1.m_xyz);
			hkIntVector unpacked1; unpacked1.setSplit8To32(raw1);

			hkIntVector hi0; hi0.setShiftRight32(unpacked0, 4);
			hkIntVector lo0; lo0.setAnd(unpacked0, mask);
			hkIntVector hi1; hi1.setShiftRight32(unpacked1, 4);
			hkIntVector lo1; lo1.setAnd(unpacked1, mask);

			hkVector4f fMin0, fMax0, fMin1, fMax1;
			hi0.convertS32ToF32(fMin0);
			lo0.convertS32ToF32(fMax0);
			hi1.convertS32ToF32(fMin1);
			lo1.convertS32ToF32(fMax1);

			fMin0.mul(fMin0); fMin0.mul(scale); fMin0.add(parent.m_min); aabb0.m_min = fMin0;
			fMax0.mul(fMax0); fMax0.mul(scale); aabb0.m_max.setSub(parent.m_max, fMax0);
			fMin1.mul(fMin1); fMin1.mul(scale); fMin1.add(parent.m_min); aabb1.m_min = fMin1;
			fMax1.mul(fMax1); fMax1.mul(scale); aabb1.m_max.setSub(parent.m_max, fMax1);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			const hkVector4fComparison a = x.m_max.greaterEqual(y.m_min);
			const hkVector4fComparison b = y.m_max.greaterEqual(x.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <typename TREE>
struct HkcdUnaryLeafDispatch
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const TREE& tree, STACK& stackInstance, QUERY& query, const typename TREE::NodeContext& context)
	{
		tree.processLeaf(context, query);
	}
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					switch (query.processChildren(children))
					{
					case 1: context = children[0]; continue;
					case 2: context = children[1]; continue;
					case 3: { const int first = query.select(); tree.setSlotFromContext(children[1 - first], stackInstance.push()); context = children[first]; continue; }
					case 0: if (stackInstance.m_stack.getSize() <= stackBottom) return; tree.setContextFromSlot(stackInstance.pop(), context); continue;
					default: break;
					}
				}
				else
				{
					tree.processLeaf(context, query);
				}
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

namespace hkAabbUtil
{
	void __cdecl calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

namespace hkcdStaticTree
{
	template <int N_BITS>
	struct Filtering
	{
		static __forceinline int get(const hkUint32* bits, int index)
		{
			return (bits[index / 32] >> (index % 32)) & 1;
		}
	};

	struct Codec3Axis4 : Codec3Axis
	{
		hkUint8 m_data;
		__forceinline hkUint32 isInternal() const { return m_data & 1; }
		__forceinline int getDelta() const { return m_data & 0xFE; }
		__forceinline int getData() const { return m_data >> 1; }
	};

	struct Codec3Axis5 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
		__forceinline hkUint32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 8); }
		__forceinline int getData() const { return ((int)m_hiData << 8) | m_loData; }
	};

	template <typename CODEC>
	struct DynamicStorage45 : public DynamicStorage<CODEC>
	{
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	template <>
	class Tree<DynamicStorage4> : public DynamicStorage4
	{
	public:
		typedef Codec3Axis4 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			const int childIdx1 = context.m_index + context.m_node->getDelta();
			children[0].m_index = childIdx0;
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	template <>
	class Tree<DynamicStorage5> : public DynamicStorage5
	{
	public:
		typedef Codec3Axis5 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			const int childIdx1 = context.m_index + 2 * context.m_node->getDelta();
			children[0].m_index = childIdx0;
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;

		__forceinline void load(const float* const parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}
	};

	struct Primitive
	{
		hkUint8 m_indices[4];
	};

	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirstShared() const { return m_data >> 8; }
			__forceinline hkUint32 getFirstLocal() const { return m_data & 0xFF; }
		};
		struct Primitives
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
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
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;

	__forceinline const Section* getLeafTree(const NodeContext& context) const
	{
		return &m_sections[context.m_node->getData()];
	}
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint32 m_data;
};

template <typename CONFIG, typename DATA_RUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATA_RUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline void setSection(int sectionIdx, bool)
		{
			m_nodeSectionIndex = sectionIdx;
			m_sectionIndex = sectionIdx;
			const Section* sec = &m_mesh->m_sections[sectionIdx];
			m_section = sec;
			m_packedVertices = m_mesh->m_packedVertices.begin() + sec->m_firstPackedVertex;
			m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((hkUint32)sec->m_page << 16);
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + sec->m_sharedVertices.getFirstShared();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + sec->m_dataRuns.getFirst();
			m_firstSharedIndex = sec->m_sharedVertices.getFirstLocal();
			m_primitives = m_mesh->m_primitives.begin() + sec->m_primitives.getFirst();
			m_packedParms.load(sec->m_codecParms);
			m_sharedVerticesIndex -= m_section->m_sharedVertices.getFirstLocal();
		}

		__forceinline void setSection(const Section*& section)
		{
			const int sectionIdx = (int)(section - m_mesh->m_sections.begin());
			if (sectionIdx != m_sectionIndex || m_nodeSectionIndex != sectionIdx)
			{
				setSection(sectionIdx, false);
			}
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATA_RUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCompressedMeshShapeData : public hkReferencedObject
{
	hknpCompressedMeshShapeTree m_meshTree;
	hkUint8 m_simdTree[24];
};

class hknpCompressedMeshShape
{
public:
	hkUint8 m_pad0[0x60];
	hknpCompressedMeshShapeData* m_data;
};

namespace hkcdSimdTree
{
	struct LeafCollector
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves) = 0;
		virtual ~LeafCollector() {}
	};
}

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext;
struct hknpAabbQuery { hkUint8 m_pad[0x40]; };
struct hknpClosestPointsQuery { hkUint8 m_pad[0x38]; };
struct hknpShapeQueryInfo;
struct hknpConvexShape;
struct hknpCompositeShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

class hknpHeightFieldShape
{
public:
	hkUint32 calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
};

namespace hknpCompressedMeshShapeInternals
{
	struct KeyMask
	{
		void* m_vtable;
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;

		__forceinline hkUint32 get(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx) const
		{
			const int baseOffset = m_shape->m_data->m_meshTree.m_sections.getSize() << 3;
			const hkUint32* bits = m_filter.begin() + baseOffset;
			return hkcdStaticTree::Filtering<1>::get(bits, ctx.m_index);
		}
	};

	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const KeyMask* m_mask;

		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx)
		{
			(void)from;
			if (!m_mask || m_mask->get(ctx))
			{
				m_decoder.setSection(to);
				return 1;
			}
			return 0;
		}
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkPadSpu<COLLECTOR*> m_collector;

		virtual void addLeaves(const hkUint32* leaves, int numLeaves) {}
		virtual ~AabbOverlaps() {}
		hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context);
	};

	struct GetClosestPointsToConvexQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpConvexShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompositeShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkTransformf m_queryToTarget;
		bool m_queryAndTargetSwapped;
		bool m_isQueryShapePoint;
		hknpCollisionQueryCollector* m_collector;
	};

	struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
	{
		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& context, const hkAabb& queryAabb, hkSimdFloat32& maxDistanceSquared);
	};

	struct GetClosestPointsToHeightFieldQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpHeightFieldShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		hknpCollisionQueryCollector* m_collector;
		hknpClosestPointsQuery m_flippedQuery;
		hkTransformf m_queryToTarget;
		hkTransformf m_targetToQuery;
		bool m_queryAndTargetSwapped;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& context);
	};

	struct GetClosestPointsToHeightFieldQueryUnscaled : public GetClosestPointsToHeightFieldQueryBase
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToQuery, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimate(transformedAabb, maxDistSq, &est);
		}

		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToQuery, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToQuery, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}

		__forceinline int select() const { return m_selectResult; }
	};
}

template <>
struct HkcdUnaryLeafDispatch<hknpCompressedMeshShapeTree>
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const hknpCompressedMeshShapeTree& tree, STACK& stackInstance, QUERY& query, const hknpCompressedMeshShapeTree::NodeContext& context)
	{
		const hkcdStaticMeshTreeBase::Section* leafTree = tree.getLeafTree(context);
		if (query.m_query.enterSubTree(tree, leafTree, context))
		{
			hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary(*leafTree, stackInstance, query);
		}
	}
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdStaticMeshTreeBase::Section,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryUnscaled
>(
    const hkcdStaticMeshTreeBase::Section&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>&,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryUnscaled&
);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_13
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415cfe00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_22 {
// src: PC_PDB_2019 0x1415cfe00
extern "C" { extern __declspec(align(16)) const unsigned int hkcdStaticTree_Codec3Axis_v_mask[4]; }
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*reinterpret_cast<Handle*>(&m_nodes[(int)idx]) = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *reinterpret_cast<const Handle*>(&m_nodes[(int)node]);
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& leftNode, const Codec3Axis& rightNode, hkAabb& leftOut, hkAabb& rightOut)
		{
			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(hkcdStaticTree_Codec3Axis_v_mask);

			hkIntVector v0; v0.loadNotAligned<1>((const hkUint32*)leftNode.m_xyz);
			v0.setSplit8To32(v0);
			hkIntVector hi0; hi0.setShiftRight32<4>(v0);
			hkIntVector lo0; lo0.setAnd(v0, mask);

			hkIntVector v1; v1.loadNotAligned<1>((const hkUint32*)rightNode.m_xyz);
			v1.setSplit8To32(v1);
			hkIntVector hi1; hi1.setShiftRight32<4>(v1);
			hkIntVector lo1; lo1.setAnd(v1, mask);

			hkVector4f fLo0, fHi0, fLo1, fHi1;
			hi0.convertS32ToF32(fHi0);
			lo0.convertS32ToF32(fLo0);
			hi1.convertS32ToF32(fHi1);
			lo1.convertS32ToF32(fLo1);

			fLo0.mul(fLo0); fHi0.mul(fHi0); fLo1.mul(fLo1); fHi1.mul(fHi1);
			leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
			leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
			rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
			rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
		template <typename TREE, typename SUBTREE, typename CTX>
		__forceinline hkUint32 enterSubTree(const TREE& t, const SUBTREE*& s, const CTX& ctx) { return m_query.enterSubTree(t, s, ctx); }
	};

	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			const hkVector4fComparison a = x.m_max.greaterEqual(y.m_min);
			const hkVector4fComparison b = y.m_max.greaterEqual(x.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <typename TREE>
struct HkcdUnaryLeafDispatch
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const TREE& tree, STACK& stackInstance, QUERY& query, const typename TREE::NodeContext& context)
	{
		tree.processLeaf(context, query);
	}
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		context.m_aabb = tree.m_domain;
		context.m_node = tree.getNode(0);
		context.m_index = 0;
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					const hkUint32 mask = query.processChildren(children);
					if (mask)
					{
						switch (mask)
						{
						case 1: context = children[0]; continue;
						case 2: context = children[1]; continue;
						case 3: { const int first = query.select(); tree.setSlotFromContext(children[1 - first], stackInstance.push()); context = children[first]; continue; }
						default: break;
						}
					}
				}
				else
				{
					HkcdUnaryLeafDispatch<TREE>::processLeaf(tree, stackInstance, query, context);
				}
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

namespace hkAabbUtil
{
	void __cdecl calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

namespace hkcdStaticTree
{
	template <int N_BITS>
	struct Filtering
	{
		static __forceinline int get(const hkUint32* bits, int index)
		{
			return (bits[index / 32] >> (index % 32)) & 1;
		}
	};

	struct Codec3Axis4 : Codec3Axis
	{
		hkUint8 m_data;
		__forceinline hkUint32 isInternal() const { return m_data & 1; }
		__forceinline int getDelta() const { return m_data & 0xFE; }
		__forceinline int getData() const { return m_data >> 1; }
	};

	struct Codec3Axis5 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
		__forceinline hkUint32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 8); }
		__forceinline int getData() const { return ((int)m_hiData << 8) | m_loData; }
	};

	template <typename CODEC>
	struct DynamicStorage45 : public DynamicStorage<CODEC>
	{
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	template <>
	class Tree<DynamicStorage4> : public DynamicStorage4
	{
	public:
		typedef Codec3Axis4 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			const int childIdx1 = context.m_index + context.m_node->getDelta();
			children[0].m_index = childIdx0;
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	template <>
	class Tree<DynamicStorage5> : public DynamicStorage5
	{
	public:
		typedef Codec3Axis5 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			children[0].m_index = childIdx0;
			const int childIdx1 = context.m_index + 2 * context.m_node->getDelta();
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;

		__forceinline void load(const float* const parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}
	};

	struct Primitive
	{
		hkUint8 m_indices[4];
	};

	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirstShared() const { return m_data >> 8; }
			__forceinline hkUint32 getFirstLocal() const { return m_data & 0xFF; }
		};
		struct Primitives
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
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
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;

	__forceinline const Section* getLeafTree(const NodeContext& context) const
	{
		return &m_sections[context.m_node->getData()];
	}
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint32 m_data;
};

template <typename CONFIG, typename DATA_RUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATA_RUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline void setSection(int sectionIdx, bool)
		{
			m_section = &m_mesh->m_sections[sectionIdx];
			m_nodeSectionIndex = sectionIdx;
			m_sectionIndex = sectionIdx;
			m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
			m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
			m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
			m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
			m_packedParms.load(m_section->m_codecParms);
			m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
		}
		__forceinline void setSection(const Section*& section)
		{
			const int sectionIdx = (int)(section - m_mesh->m_sections.begin());
			if (sectionIdx != m_sectionIndex || m_nodeSectionIndex != sectionIdx)
			{
				setSection(sectionIdx, false);
			}
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATA_RUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCompressedMeshShapeData : public hkReferencedObject
{
	hknpCompressedMeshShapeTree m_meshTree;
	hkUint8 m_simdTree[24];
};

class hknpCompressedMeshShape
{
public:
	hkUint8 m_pad0[0x60];
	hknpCompressedMeshShapeData* m_data;
};

namespace hkcdSimdTree
{
	struct LeafCollector
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves) = 0;
		virtual ~LeafCollector() {}
	};
}

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext;
struct hknpAabbQuery { hkUint8 m_pad[0x40]; };
struct hknpClosestPointsQuery { hkUint8 m_pad[0x38]; };
struct hknpShapeQueryInfo;
struct hknpConvexShape;
struct hknpCompositeShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

class hknpHeightFieldShape
{
public:
	hkUint32 calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
};

namespace hknpCompressedMeshShapeInternals
{
	struct KeyMask
	{
		void* m_vtable;
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;

		__forceinline hkUint32 get(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx) const
		{
			const int baseOffset = m_shape->m_data->m_meshTree.m_sections.getSize() << 3;
			const hkUint32* bits = m_filter.begin() + baseOffset;
			return hkcdStaticTree::Filtering<1>::get(bits, ctx.m_index);
		}
	};

	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const KeyMask* m_mask;

		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx)
		{
			(void)from;
			if (!m_mask || m_mask->get(ctx))
			{
				m_decoder.setSection(to);
				return 1;
			}
			return 0;
		}
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkPadSpu<COLLECTOR*> m_collector;

		virtual void addLeaves(const hkUint32* leaves, int numLeaves) {}
		virtual ~AabbOverlaps() {}
		hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context);
	};

	struct GetClosestPointsToConvexQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpConvexShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompositeShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkTransformf m_queryToTarget;
		bool m_queryAndTargetSwapped;
		bool m_isQueryShapePoint;
		hknpCollisionQueryCollector* m_collector;
	};

	struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
	{
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquared);
	};

	struct GetClosestPointsToHeightFieldQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpHeightFieldShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		hknpCollisionQueryCollector* m_collector;
		hknpClosestPointsQuery m_flippedQuery;
		hkTransformf m_queryToTarget;
		hkTransformf m_targetToQuery;
		bool m_queryAndTargetSwapped;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& context);
	};

	struct GetClosestPointsToHeightFieldQueryUnscaled : public GetClosestPointsToHeightFieldQueryBase
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToQuery, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimate(transformedAabb, maxDistSq, &est);
		}

		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToQuery, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToQuery, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}

		__forceinline int select() const { return m_selectResult; }
	};
}

template <>
struct HkcdUnaryLeafDispatch<hknpCompressedMeshShapeTree>
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const hknpCompressedMeshShapeTree& tree, STACK& stackInstance, QUERY& query, const hknpCompressedMeshShapeTree::NodeContext& context)
	{
		const hkcdStaticMeshTreeBase::Section* leafTree = tree.getLeafTree(context);
		if (query.enterSubTree(tree, leafTree, context))
		{
			hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary(*leafTree, stackInstance, query);
		}
	}
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNearMissAabbWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > >
>(
    const hknpCompressedMeshShapeTree&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNearMissAabbWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hkArray<unsigned int, hkContainerHeapAllocator> > >&
);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_22
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d0310
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_23 {
// src: PC_PDB_2019 0x1415d0310
extern "C" { extern __declspec(align(16)) const unsigned int hkcdStaticTree_Codec3Axis_v_mask[4]; }
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*reinterpret_cast<Handle*>(&m_nodes[(int)idx]) = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *reinterpret_cast<const Handle*>(&m_nodes[(int)node]);
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& leftNode, const Codec3Axis& rightNode, hkAabb& leftOut, hkAabb& rightOut)
		{
			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(hkcdStaticTree_Codec3Axis_v_mask);

			hkIntVector v0; v0.loadNotAligned<1>((const hkUint32*)leftNode.m_xyz);
			v0.setSplit8To32(v0);
			hkIntVector hi0; hi0.setShiftRight32<4>(v0);
			hkIntVector lo0; lo0.setAnd(v0, mask);

			hkIntVector v1; v1.loadNotAligned<1>((const hkUint32*)rightNode.m_xyz);
			v1.setSplit8To32(v1);
			hkIntVector hi1; hi1.setShiftRight32<4>(v1);
			hkIntVector lo1; lo1.setAnd(v1, mask);

			hkVector4f fLo0, fHi0, fLo1, fHi1;
			hi0.convertS32ToF32(fHi0);
			lo0.convertS32ToF32(fLo0);
			hi1.convertS32ToF32(fHi1);
			lo1.convertS32ToF32(fLo1);

			fLo0.mul(fLo0); fHi0.mul(fHi0); fLo1.mul(fLo1); fHi1.mul(fHi1);
			leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
			leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
			rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
			rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
		template <typename TREE, typename SUBTREE, typename CTX>
		__forceinline hkUint32 enterSubTree(const TREE& t, const SUBTREE*& s, const CTX& ctx) { return m_query.enterSubTree(t, s, ctx); }
	};

	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			const hkVector4fComparison a = x.m_max.greaterEqual(y.m_min);
			const hkVector4fComparison b = y.m_max.greaterEqual(x.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <typename TREE>
struct HkcdUnaryLeafDispatch
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const TREE& tree, STACK& stackInstance, QUERY& query, const typename TREE::NodeContext& context)
	{
		tree.processLeaf(context, query);
	}
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		context.m_aabb = tree.m_domain;
		context.m_node = tree.getNode(0);
		context.m_index = 0;
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					const hkUint32 mask = query.processChildren(children);
					if (mask)
					{
						switch (mask)
						{
						case 1: context = children[0]; continue;
						case 2: context = children[1]; continue;
						case 3: { const int first = query.select(); tree.setSlotFromContext(children[1 - first], stackInstance.push()); context = children[first]; continue; }
						default: break;
						}
					}
				}
				else
				{
					HkcdUnaryLeafDispatch<TREE>::processLeaf(tree, stackInstance, query, context);
				}
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

namespace hkAabbUtil
{
	void __cdecl calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

namespace hkcdStaticTree
{
	template <int N_BITS>
	struct Filtering
	{
		static __forceinline int get(const hkUint32* bits, int index)
		{
			return (bits[index / 32] >> (index % 32)) & 1;
		}
	};

	struct Codec3Axis4 : Codec3Axis
	{
		hkUint8 m_data;
		__forceinline hkUint32 isInternal() const { return m_data & 1; }
		__forceinline int getDelta() const { return m_data & 0xFE; }
		__forceinline int getData() const { return m_data >> 1; }
	};

	struct Codec3Axis5 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
		__forceinline hkUint32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 8); }
		__forceinline int getData() const { return ((int)m_hiData << 8) | m_loData; }
	};

	template <typename CODEC>
	struct DynamicStorage45 : public DynamicStorage<CODEC>
	{
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	template <>
	class Tree<DynamicStorage4> : public DynamicStorage4
	{
	public:
		typedef Codec3Axis4 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			const int childIdx1 = context.m_index + context.m_node->getDelta();
			children[0].m_index = childIdx0;
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	template <>
	class Tree<DynamicStorage5> : public DynamicStorage5
	{
	public:
		typedef Codec3Axis5 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			children[0].m_index = childIdx0;
			const int childIdx1 = context.m_index + 2 * context.m_node->getDelta();
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;

		__forceinline void load(const float* const parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}
	};

	struct Primitive
	{
		hkUint8 m_indices[4];
	};

	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirstShared() const { return m_data >> 8; }
			__forceinline hkUint32 getFirstLocal() const { return m_data & 0xFF; }
		};
		struct Primitives
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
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
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;

	__forceinline const Section* getLeafTree(const NodeContext& context) const
	{
		return &m_sections[context.m_node->getData()];
	}
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint32 m_data;
};

template <typename CONFIG, typename DATA_RUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATA_RUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline void setSection(int sectionIdx, bool)
		{
			m_section = &m_mesh->m_sections[sectionIdx];
			m_nodeSectionIndex = sectionIdx;
			m_sectionIndex = sectionIdx;
			m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
			m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
			m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
			m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
			m_packedParms.load(m_section->m_codecParms);
			m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
		}
		__forceinline void setSection(const Section*& section)
		{
			const int sectionIdx = (int)(section - m_mesh->m_sections.begin());
			if (sectionIdx != m_sectionIndex || m_nodeSectionIndex != sectionIdx)
			{
				setSection(sectionIdx, false);
			}
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATA_RUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCompressedMeshShapeData : public hkReferencedObject
{
	hknpCompressedMeshShapeTree m_meshTree;
	hkUint8 m_simdTree[24];
};

class hknpCompressedMeshShape
{
public:
	hkUint8 m_pad0[0x60];
	hknpCompressedMeshShapeData* m_data;
};

namespace hkcdSimdTree
{
	struct LeafCollector
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves) = 0;
		virtual ~LeafCollector() {}
	};
}

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext;
struct hknpAabbQuery { hkUint8 m_pad[0x40]; };
struct hknpClosestPointsQuery { hkUint8 m_pad[0x38]; };
struct hknpShapeQueryInfo;
struct hknpConvexShape;
struct hknpCompositeShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

class hknpHeightFieldShape
{
public:
	hkUint32 calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
};

namespace hknpCompressedMeshShapeInternals
{
	struct KeyMask
	{
		void* m_vtable;
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;

		__forceinline hkUint32 get(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx) const
		{
			const int baseOffset = m_shape->m_data->m_meshTree.m_sections.getSize() << 3;
			const hkUint32* bits = m_filter.begin() + baseOffset;
			return hkcdStaticTree::Filtering<1>::get(bits, ctx.m_index);
		}
	};

	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const KeyMask* m_mask;

		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx)
		{
			(void)from;
			if (!m_mask || m_mask->get(ctx))
			{
				m_decoder.setSection(to);
				return 1;
			}
			return 0;
		}
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkPadSpu<COLLECTOR*> m_collector;

		virtual void addLeaves(const hkUint32* leaves, int numLeaves) {}
		virtual ~AabbOverlaps() {}
		hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context);
	};

	struct GetClosestPointsToConvexQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpConvexShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompositeShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkTransformf m_queryToTarget;
		bool m_queryAndTargetSwapped;
		bool m_isQueryShapePoint;
		hknpCollisionQueryCollector* m_collector;
	};

	struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
	{
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquared);
	};

	struct GetClosestPointsToHeightFieldQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpHeightFieldShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		hknpCollisionQueryCollector* m_collector;
		hknpClosestPointsQuery m_flippedQuery;
		hkTransformf m_queryToTarget;
		hkTransformf m_targetToQuery;
		bool m_queryAndTargetSwapped;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& context);
	};

	struct GetClosestPointsToHeightFieldQueryUnscaled : public GetClosestPointsToHeightFieldQueryBase
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToQuery, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimate(transformedAabb, maxDistSq, &est);
		}

		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToQuery, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToQuery, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}

		__forceinline int select() const { return m_selectResult; }
	};
}

template <>
struct HkcdUnaryLeafDispatch<hknpCompressedMeshShapeTree>
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const hknpCompressedMeshShapeTree& tree, STACK& stackInstance, QUERY& query, const hknpCompressedMeshShapeTree::NodeContext& context)
	{
		const hkcdStaticMeshTreeBase::Section* leafTree = tree.getLeafTree(context);
		if (query.enterSubTree(tree, leafTree, context))
		{
			hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary(*leafTree, stackInstance, query);
		}
	}
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNearMissAabbWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >
>(
    const hknpCompressedMeshShapeTree&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsNearMissAabbWrapper<hknpCompressedMeshShapeInternals::AabbOverlaps<hknpCollisionQueryCollector> >&
);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_23
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d2020
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_29 {
// src: PC_PDB_2019 0x1415d2020
extern "C" { extern __declspec(align(16)) const unsigned int hkcdStaticTree_Codec3Axis_v_mask[4]; }
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*reinterpret_cast<Handle*>(&m_nodes[(int)idx]) = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *reinterpret_cast<const Handle*>(&m_nodes[(int)node]);
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& leftNode, const Codec3Axis& rightNode, hkAabb& leftOut, hkAabb& rightOut)
		{
			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(hkcdStaticTree_Codec3Axis_v_mask);

			hkIntVector v0; v0.loadNotAligned<1>((const hkUint32*)leftNode.m_xyz);
			v0.setSplit8To32(v0);
			hkIntVector hi0; hi0.setShiftRight32<4>(v0);
			hkIntVector lo0; lo0.setAnd(v0, mask);

			hkIntVector v1; v1.loadNotAligned<1>((const hkUint32*)rightNode.m_xyz);
			v1.setSplit8To32(v1);
			hkIntVector hi1; hi1.setShiftRight32<4>(v1);
			hkIntVector lo1; lo1.setAnd(v1, mask);

			hkVector4f fLo0, fHi0, fLo1, fHi1;
			hi0.convertS32ToF32(fHi0);
			lo0.convertS32ToF32(fLo0);
			hi1.convertS32ToF32(fHi1);
			lo1.convertS32ToF32(fLo1);

			fLo0.mul(fLo0); fHi0.mul(fHi0); fLo1.mul(fLo1); fHi1.mul(fHi1);
			leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
			leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
			rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
			rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
		template <typename TREE, typename SUBTREE, typename CTX>
		__forceinline hkUint32 enterSubTree(const TREE& t, const SUBTREE*& s, const CTX& ctx) { return m_query.enterSubTree(t, s, ctx); }
	};

	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			const hkVector4fComparison a = x.m_max.greaterEqual(y.m_min);
			const hkVector4fComparison b = y.m_max.greaterEqual(x.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <typename TREE>
struct HkcdUnaryLeafDispatch
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const TREE& tree, STACK& stackInstance, QUERY& query, const typename TREE::NodeContext& context)
	{
		tree.processLeaf(context, query);
	}
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					switch (query.processChildren(children))
					{
					case 1: context = children[0]; continue;
					case 2: context = children[1]; continue;
					case 3: { const int first = query.select(); tree.setSlotFromContext(children[1 - first], stackInstance.push()); context = children[first]; continue; }
					case 0: goto pop_node;
					default: break;
					}
				}
				else
				{
					HkcdUnaryLeafDispatch<TREE>::processLeaf(tree, stackInstance, query, context);
				}
pop_node:
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

namespace hkAabbUtil
{
	void __cdecl calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

namespace hkcdStaticTree
{
	template <int N_BITS>
	struct Filtering
	{
		static __forceinline int get(const hkUint32* bits, int index)
		{
			return (bits[index / 32] >> (index % 32)) & 1;
		}
	};

	struct Codec3Axis4 : Codec3Axis
	{
		hkUint8 m_data;
		__forceinline hkUint32 isInternal() const { return m_data & 1; }
		__forceinline int getDelta() const { return m_data & 0xFE; }
		__forceinline int getData() const { return m_data >> 1; }
	};

	struct Codec3Axis5 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
		__forceinline hkUint32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 8); }
		__forceinline int getData() const { return ((int)m_hiData << 8) | m_loData; }
	};

	template <typename CODEC>
	struct DynamicStorage45 : public DynamicStorage<CODEC>
	{
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	template <>
	class Tree<DynamicStorage4> : public DynamicStorage4
	{
	public:
		typedef Codec3Axis4 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			const int childIdx1 = context.m_index + context.m_node->getDelta();
			children[0].m_index = childIdx0;
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	template <>
	class Tree<DynamicStorage5> : public DynamicStorage5
	{
	public:
		typedef Codec3Axis5 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			children[0].m_index = childIdx0;
			const int childIdx1 = context.m_index + 2 * context.m_node->getDelta();
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;

		__forceinline void load(const float* const parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}
	};

	struct Primitive
	{
		hkUint8 m_indices[4];
	};

	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirstShared() const { return m_data >> 8; }
			__forceinline hkUint32 getFirstLocal() const { return m_data & 0xFF; }
		};
		struct Primitives
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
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
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;

	__forceinline const Section* getLeafTree(const NodeContext& context) const
	{
		return &m_sections[context.m_node->getData()];
	}
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint32 m_data;
};

template <typename CONFIG, typename DATA_RUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATA_RUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline void setSection(int sectionIdx, bool)
		{
			m_section = &m_mesh->m_sections[sectionIdx];
			m_nodeSectionIndex = sectionIdx;
			m_sectionIndex = sectionIdx;
			m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
			m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
			m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
			m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
			m_packedParms.load(m_section->m_codecParms);
			m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
		}
		__forceinline void setSection(const Section*& section)
		{
			const int sectionIdx = (int)(section - m_mesh->m_sections.begin());
			if (sectionIdx != m_sectionIndex || m_nodeSectionIndex != sectionIdx)
			{
				setSection(sectionIdx, false);
			}
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATA_RUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCompressedMeshShapeData : public hkReferencedObject
{
	hknpCompressedMeshShapeTree m_meshTree;
	hkUint8 m_simdTree[24];
};

class hknpCompressedMeshShape
{
public:
	hkUint8 m_pad0[0x60];
	hknpCompressedMeshShapeData* m_data;
};

namespace hkcdSimdTree
{
	struct LeafCollector
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves) = 0;
		virtual ~LeafCollector() {}
	};
}

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext;
struct hknpAabbQuery { hkUint8 m_pad[0x40]; };
struct hknpClosestPointsQuery { hkUint8 m_pad[0x38]; };
struct hknpShapeQueryInfo
{
	hkPadSpu<const void*> m_body;
	hkPadSpu<const void*> m_rootShape;
	hkPadSpu<const void*> m_parentShape;
	hkUint64 m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
};
struct hknpConvexShape;
struct hknpCompositeShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

class hknpHeightFieldShape
{
public:
	hkUint32 calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
	hkUint32 calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf& heightfieldToWorld, const hkTransformf& worldToHeightfield, const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
};

namespace hknpCompressedMeshShapeInternals
{
	struct KeyMask
	{
		void* m_vtable;
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;

		__forceinline hkUint32 get(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx) const
		{
			const int baseOffset = m_shape->m_data->m_meshTree.m_sections.getSize() << 3;
			const hkUint32* bits = m_filter.begin() + baseOffset;
			return hkcdStaticTree::Filtering<1>::get(bits, ctx.m_index);
		}
	};

	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const KeyMask* m_mask;

		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx)
		{
			(void)from;
			if (!m_mask || m_mask->get(ctx))
			{
				m_decoder.setSection(to);
				return 1;
			}
			return 0;
		}
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkPadSpu<COLLECTOR*> m_collector;

		virtual void addLeaves(const hkUint32* leaves, int numLeaves) {}
		virtual ~AabbOverlaps() {}
		hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context);
	};

	struct GetClosestPointsToConvexQueryBase : public BaseUnaryQuery
	{
		template <typename NODE_CONTEXT> hkUint32 processLeaf(const NODE_CONTEXT& context);
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpConvexShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompositeShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkTransformf m_queryToTarget;
		bool m_queryAndTargetSwapped;
		bool m_isQueryShapePoint;
		hknpCollisionQueryCollector* m_collector;
	};

	struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
	{
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquared);
	};

	struct GetClosestPointsToHeightFieldQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpHeightFieldShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		hknpCollisionQueryCollector* m_collector;
		hknpClosestPointsQuery m_flippedQuery;
		hkTransformf m_queryToTarget;
		hkTransformf m_targetToQuery;
		bool m_queryAndTargetSwapped;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& context);
	};

	struct GetClosestPointsToHeightFieldQueryUnscaled : public GetClosestPointsToHeightFieldQueryBase
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToQuery, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimate(transformedAabb, maxDistSq, &est);
		}

		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToQuery, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToQuery, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}

		__forceinline int select() const { return m_selectResult; }
	};
}

template <>
struct HkcdUnaryLeafDispatch<hknpCompressedMeshShapeTree>
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const hknpCompressedMeshShapeTree& tree, STACK& stackInstance, QUERY& query, const hknpCompressedMeshShapeTree::NodeContext& context)
	{
		const hkcdStaticMeshTreeBase::Section* leafTree = tree.getLeafTree(context);
		if (query.enterSubTree(tree, leafTree, context))
		{
			hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary(*leafTree, stackInstance, query);
		}
	}
};

namespace hknpCompressedMeshShapeInternals
{

	struct GetClosestPointsToConvexQueryScaled : public GetClosestPointsToConvexQueryBase
	{
		hkTransformf m_targetToWorldWithScale;
		hkAabb m_queryAabb;
		int m_selectResult;
		static __forceinline hkSimdFloat32 aabbAabbDistanceSquared(const hkAabb& aabbA, const hkAabb& aabbB)
		{
			hkVector4f centerA; aabbA.getCenter(centerA);
			hkVector4f halfExtentsA; aabbA.getHalfExtents(halfExtentsA);
			hkAabb enlargedB;
			enlargedB.m_min.setSub(aabbB.m_min, halfExtentsA);
			enlargedB.m_max.setAdd(aabbB.m_max, halfExtentsA);
			hkVector4f cp;
			cp.setMax(enlargedB.m_min, centerA);
			cp.setMin(enlargedB.m_max, cp);
			hkVector4f d; d.setSub(centerA, cp);
			return d.lengthSquared<3>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, context.m_aabb, transformedAabb);
			return aabbAabbDistanceSquared(m_queryAabb, transformedAabb) <= maxDistSq;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled
>(
    const hknpCompressedMeshShapeTree&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>&,
    hknpCompressedMeshShapeInternals::GetClosestPointsToConvexQueryScaled&
);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_29
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d2600
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_30 {
// src: PC_PDB_2019 0x1415d2600
extern "C" { extern __declspec(align(16)) const unsigned int hkcdStaticTree_Codec3Axis_v_mask[4]; }
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*reinterpret_cast<Handle*>(&m_nodes[(int)idx]) = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *reinterpret_cast<const Handle*>(&m_nodes[(int)node]);
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& leftNode, const Codec3Axis& rightNode, hkAabb& leftOut, hkAabb& rightOut)
		{
			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(hkcdStaticTree_Codec3Axis_v_mask);

			hkIntVector v0; v0.loadNotAligned<1>((const hkUint32*)leftNode.m_xyz);
			v0.setSplit8To32(v0);
			hkIntVector hi0; hi0.setShiftRight32<4>(v0);
			hkIntVector lo0; lo0.setAnd(v0, mask);

			hkIntVector v1; v1.loadNotAligned<1>((const hkUint32*)rightNode.m_xyz);
			v1.setSplit8To32(v1);
			hkIntVector hi1; hi1.setShiftRight32<4>(v1);
			hkIntVector lo1; lo1.setAnd(v1, mask);

			hkVector4f fLo0, fHi0, fLo1, fHi1;
			hi0.convertS32ToF32(fHi0);
			lo0.convertS32ToF32(fLo0);
			hi1.convertS32ToF32(fHi1);
			lo1.convertS32ToF32(fLo1);

			fLo0.mul(fLo0); fHi0.mul(fHi0); fLo1.mul(fLo1); fHi1.mul(fHi1);
			leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
			leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
			rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
			rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
		template <typename TREE, typename SUBTREE, typename CTX>
		__forceinline hkUint32 enterSubTree(const TREE& t, const SUBTREE*& s, const CTX& ctx) { return m_query.enterSubTree(t, s, ctx); }
	};

	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			const hkVector4fComparison a = x.m_max.greaterEqual(y.m_min);
			const hkVector4fComparison b = y.m_max.greaterEqual(x.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <typename TREE>
struct HkcdUnaryLeafDispatch
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const TREE& tree, STACK& stackInstance, QUERY& query, const typename TREE::NodeContext& context)
	{
		tree.processLeaf(context, query);
	}
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					switch (query.processChildren(children))
					{
					case 1: context = children[0]; continue;
					case 2: context = children[1]; continue;
					case 3: { const int first = query.select(); tree.setSlotFromContext(children[1 - first], stackInstance.push()); context = children[first]; continue; }
					case 0: goto pop_node;
					default: break;
					}
				}
				else
				{
					HkcdUnaryLeafDispatch<TREE>::processLeaf(tree, stackInstance, query, context);
				}
pop_node:
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

namespace hkAabbUtil
{
	void __cdecl calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

namespace hkcdStaticTree
{
	template <int N_BITS>
	struct Filtering
	{
		static __forceinline int get(const hkUint32* bits, int index)
		{
			return (bits[index / 32] >> (index % 32)) & 1;
		}
	};

	struct Codec3Axis4 : Codec3Axis
	{
		hkUint8 m_data;
		__forceinline hkUint32 isInternal() const { return m_data & 1; }
		__forceinline int getDelta() const { return m_data & 0xFE; }
		__forceinline int getData() const { return m_data >> 1; }
	};

	struct Codec3Axis5 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
		__forceinline hkUint32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 8); }
		__forceinline int getData() const { return ((int)m_hiData << 8) | m_loData; }
	};

	template <typename CODEC>
	struct DynamicStorage45 : public DynamicStorage<CODEC>
	{
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	template <>
	class Tree<DynamicStorage4> : public DynamicStorage4
	{
	public:
		typedef Codec3Axis4 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			const int childIdx1 = context.m_index + context.m_node->getDelta();
			children[0].m_index = childIdx0;
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	template <>
	class Tree<DynamicStorage5> : public DynamicStorage5
	{
	public:
		typedef Codec3Axis5 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			children[0].m_index = childIdx0;
			const int childIdx1 = context.m_index + 2 * context.m_node->getDelta();
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;

		__forceinline void load(const float* const parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}
	};

	struct Primitive
	{
		hkUint8 m_indices[4];
	};

	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirstShared() const { return m_data >> 8; }
			__forceinline hkUint32 getFirstLocal() const { return m_data & 0xFF; }
		};
		struct Primitives
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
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
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;

	__forceinline const Section* getLeafTree(const NodeContext& context) const
	{
		return &m_sections[context.m_node->getData()];
	}
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint32 m_data;
};

template <typename CONFIG, typename DATA_RUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATA_RUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline void setSection(int sectionIdx, bool)
		{
			m_section = &m_mesh->m_sections[sectionIdx];
			m_nodeSectionIndex = sectionIdx;
			m_sectionIndex = sectionIdx;
			m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
			m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
			m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
			m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
			m_packedParms.load(m_section->m_codecParms);
			m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
		}
		__forceinline void setSection(const Section*& section)
		{
			const int sectionIdx = (int)(section - m_mesh->m_sections.begin());
			if (sectionIdx != m_sectionIndex || m_nodeSectionIndex != sectionIdx)
			{
				setSection(sectionIdx, false);
			}
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATA_RUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCompressedMeshShapeData : public hkReferencedObject
{
	hknpCompressedMeshShapeTree m_meshTree;
	hkUint8 m_simdTree[24];
};

class hknpCompressedMeshShape
{
public:
	hkUint8 m_pad0[0x60];
	hknpCompressedMeshShapeData* m_data;
};

namespace hkcdSimdTree
{
	struct LeafCollector
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves) = 0;
		virtual ~LeafCollector() {}
	};
}

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext;
struct hknpAabbQuery { hkUint8 m_pad[0x40]; };
struct hknpClosestPointsQuery { hkUint8 m_pad[0x38]; };
struct hknpShapeQueryInfo
{
	hkPadSpu<const void*> m_body;
	hkPadSpu<const void*> m_rootShape;
	hkPadSpu<const void*> m_parentShape;
	hkUint64 m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
};
struct hknpConvexShape;
struct hknpCompositeShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

class hknpHeightFieldShape
{
public:
	hkUint32 calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
	hkUint32 calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf& heightfieldToWorld, const hkTransformf& worldToHeightfield, const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
};

namespace hknpCompressedMeshShapeInternals
{
	struct KeyMask
	{
		void* m_vtable;
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;

		__forceinline hkUint32 get(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx) const
		{
			const int baseOffset = m_shape->m_data->m_meshTree.m_sections.getSize() << 3;
			const hkUint32* bits = m_filter.begin() + baseOffset;
			return hkcdStaticTree::Filtering<1>::get(bits, ctx.m_index);
		}
	};

	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const KeyMask* m_mask;

		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx)
		{
			(void)from;
			if (!m_mask || m_mask->get(ctx))
			{
				m_decoder.setSection(to);
				return 1;
			}
			return 0;
		}
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkPadSpu<COLLECTOR*> m_collector;

		virtual void addLeaves(const hkUint32* leaves, int numLeaves) {}
		virtual ~AabbOverlaps() {}
		hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context);
	};

	struct GetClosestPointsToConvexQueryBase : public BaseUnaryQuery
	{
		template <typename NODE_CONTEXT> hkUint32 processLeaf(const NODE_CONTEXT& context);
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpConvexShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompositeShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkTransformf m_queryToTarget;
		bool m_queryAndTargetSwapped;
		bool m_isQueryShapePoint;
		hknpCollisionQueryCollector* m_collector;
	};

	struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
	{
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquared);
	};

	struct GetClosestPointsToHeightFieldQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpHeightFieldShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		hknpCollisionQueryCollector* m_collector;
		hknpClosestPointsQuery m_flippedQuery;
		hkTransformf m_queryToTarget;
		hkTransformf m_targetToQuery;
		bool m_queryAndTargetSwapped;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& context);
	};

	struct GetClosestPointsToHeightFieldQueryUnscaled : public GetClosestPointsToHeightFieldQueryBase
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToQuery, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimate(transformedAabb, maxDistSq, &est);
		}

		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToQuery, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToQuery, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}

		__forceinline int select() const { return m_selectResult; }
	};
}

template <>
struct HkcdUnaryLeafDispatch<hknpCompressedMeshShapeTree>
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const hknpCompressedMeshShapeTree& tree, STACK& stackInstance, QUERY& query, const hknpCompressedMeshShapeTree::NodeContext& context)
	{
		const hkcdStaticMeshTreeBase::Section* leafTree = tree.getLeafTree(context);
		if (query.enterSubTree(tree, leafTree, context))
		{
			hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary(*leafTree, stackInstance, query);
		}
	}
};

namespace hknpCompressedMeshShapeInternals
{

	struct GetClosestPointsToHeightFieldQueryScaled0 : public GetClosestPointsToHeightFieldQueryBase
	{
		hkTransformf m_heightfieldToWorld;
		hkTransformf m_worldToHeightfield;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(*m_targetShapeInfo->m_shapeToWorld, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, transformedAabb, maxDistSq, &est);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(*m_targetShapeInfo->m_shapeToWorld, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(*m_targetShapeInfo->m_shapeToWorld, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3) { m_selectResult = (d1 < d0) ? 1 : 0; }
			return mask;
		}
		__forceinline int select() const { return m_selectResult; }
	};

	struct GetClosestPointsToHeightFieldQueryScaled2 : public GetClosestPointsToHeightFieldQueryBase
	{
		hkTransformf m_heightfieldToWorld;
		hkTransformf m_worldToHeightfield;
		hkTransformf m_targetToWorldWithScale;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, transformedAabb, maxDistSq, &est);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3) { m_selectResult = (d1 < d0) ? 1 : 0; }
			return mask;
		}
		__forceinline int select() const { return m_selectResult; }
	};

}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled0
>(
    const hknpCompressedMeshShapeTree&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>&,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled0&
);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_30
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d2bf0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_31 {
// src: PC_PDB_2019 0x1415d2bf0
extern "C" { extern __declspec(align(16)) const unsigned int hkcdStaticTree_Codec3Axis_v_mask[4]; }
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*reinterpret_cast<Handle*>(&m_nodes[(int)idx]) = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *reinterpret_cast<const Handle*>(&m_nodes[(int)node]);
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& leftNode, const Codec3Axis& rightNode, hkAabb& leftOut, hkAabb& rightOut)
		{
			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(hkcdStaticTree_Codec3Axis_v_mask);

			hkIntVector v0; v0.loadNotAligned<1>((const hkUint32*)leftNode.m_xyz);
			v0.setSplit8To32(v0);
			hkIntVector hi0; hi0.setShiftRight32<4>(v0);
			hkIntVector lo0; lo0.setAnd(v0, mask);

			hkIntVector v1; v1.loadNotAligned<1>((const hkUint32*)rightNode.m_xyz);
			v1.setSplit8To32(v1);
			hkIntVector hi1; hi1.setShiftRight32<4>(v1);
			hkIntVector lo1; lo1.setAnd(v1, mask);

			hkVector4f fLo0, fHi0, fLo1, fHi1;
			hi0.convertS32ToF32(fHi0);
			lo0.convertS32ToF32(fLo0);
			hi1.convertS32ToF32(fHi1);
			lo1.convertS32ToF32(fLo1);

			fLo0.mul(fLo0); fHi0.mul(fHi0); fLo1.mul(fLo1); fHi1.mul(fHi1);
			leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
			leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
			rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
			rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
		template <typename TREE, typename SUBTREE, typename CTX>
		__forceinline hkUint32 enterSubTree(const TREE& t, const SUBTREE*& s, const CTX& ctx) { return m_query.enterSubTree(t, s, ctx); }
	};

	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			const hkVector4fComparison a = x.m_max.greaterEqual(y.m_min);
			const hkVector4fComparison b = y.m_max.greaterEqual(x.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <typename TREE>
struct HkcdUnaryLeafDispatch
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const TREE& tree, STACK& stackInstance, QUERY& query, const typename TREE::NodeContext& context)
	{
		tree.processLeaf(context, query);
	}
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					switch (query.processChildren(children))
					{
					case 1: context = children[0]; continue;
					case 2: context = children[1]; continue;
					case 3: { const int first = query.select(); tree.setSlotFromContext(children[1 - first], stackInstance.push()); context = children[first]; continue; }
					case 0: goto pop_node;
					default: break;
					}
				}
				else
				{
					HkcdUnaryLeafDispatch<TREE>::processLeaf(tree, stackInstance, query, context);
				}
pop_node:
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

namespace hkAabbUtil
{
	void __cdecl calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

namespace hkcdStaticTree
{
	template <int N_BITS>
	struct Filtering
	{
		static __forceinline int get(const hkUint32* bits, int index)
		{
			return (bits[index / 32] >> (index % 32)) & 1;
		}
	};

	struct Codec3Axis4 : Codec3Axis
	{
		hkUint8 m_data;
		__forceinline hkUint32 isInternal() const { return m_data & 1; }
		__forceinline int getDelta() const { return m_data & 0xFE; }
		__forceinline int getData() const { return m_data >> 1; }
	};

	struct Codec3Axis5 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
		__forceinline hkUint32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 8); }
		__forceinline int getData() const { return ((int)m_hiData << 8) | m_loData; }
	};

	template <typename CODEC>
	struct DynamicStorage45 : public DynamicStorage<CODEC>
	{
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	template <>
	class Tree<DynamicStorage4> : public DynamicStorage4
	{
	public:
		typedef Codec3Axis4 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			const int childIdx1 = context.m_index + context.m_node->getDelta();
			children[0].m_index = childIdx0;
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	template <>
	class Tree<DynamicStorage5> : public DynamicStorage5
	{
	public:
		typedef Codec3Axis5 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			children[0].m_index = childIdx0;
			const int childIdx1 = context.m_index + 2 * context.m_node->getDelta();
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;

		__forceinline void load(const float* const parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}
	};

	struct Primitive
	{
		hkUint8 m_indices[4];
	};

	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirstShared() const { return m_data >> 8; }
			__forceinline hkUint32 getFirstLocal() const { return m_data & 0xFF; }
		};
		struct Primitives
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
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
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;

	__forceinline const Section* getLeafTree(const NodeContext& context) const
	{
		return &m_sections[context.m_node->getData()];
	}
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint32 m_data;
};

template <typename CONFIG, typename DATA_RUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATA_RUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline void setSection(int sectionIdx, bool)
		{
			m_section = &m_mesh->m_sections[sectionIdx];
			m_nodeSectionIndex = sectionIdx;
			m_sectionIndex = sectionIdx;
			m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
			m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
			m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
			m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
			m_packedParms.load(m_section->m_codecParms);
			m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
		}
		__forceinline void setSection(const Section*& section)
		{
			const int sectionIdx = (int)(section - m_mesh->m_sections.begin());
			if (sectionIdx != m_sectionIndex || m_nodeSectionIndex != sectionIdx)
			{
				setSection(sectionIdx, false);
			}
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATA_RUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCompressedMeshShapeData : public hkReferencedObject
{
	hknpCompressedMeshShapeTree m_meshTree;
	hkUint8 m_simdTree[24];
};

class hknpCompressedMeshShape
{
public:
	hkUint8 m_pad0[0x60];
	hknpCompressedMeshShapeData* m_data;
};

namespace hkcdSimdTree
{
	struct LeafCollector
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves) = 0;
		virtual ~LeafCollector() {}
	};
}

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext;
struct hknpAabbQuery { hkUint8 m_pad[0x40]; };
struct hknpClosestPointsQuery { hkUint8 m_pad[0x38]; };
struct hknpShapeQueryInfo
{
	hkPadSpu<const void*> m_body;
	hkPadSpu<const void*> m_rootShape;
	hkPadSpu<const void*> m_parentShape;
	hkUint64 m_shapeKeyPath;
	hkPadSpu<const hkTransformf*> m_shapeToWorld;
};
struct hknpConvexShape;
struct hknpCompositeShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

class hknpHeightFieldShape
{
public:
	hkUint32 calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
	hkUint32 calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf& heightfieldToWorld, const hkTransformf& worldToHeightfield, const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
};

namespace hknpCompressedMeshShapeInternals
{
	struct KeyMask
	{
		void* m_vtable;
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;

		__forceinline hkUint32 get(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx) const
		{
			const int baseOffset = m_shape->m_data->m_meshTree.m_sections.getSize() << 3;
			const hkUint32* bits = m_filter.begin() + baseOffset;
			return hkcdStaticTree::Filtering<1>::get(bits, ctx.m_index);
		}
	};

	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const KeyMask* m_mask;

		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx)
		{
			(void)from;
			if (!m_mask || m_mask->get(ctx))
			{
				m_decoder.setSection(to);
				return 1;
			}
			return 0;
		}
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkPadSpu<COLLECTOR*> m_collector;

		virtual void addLeaves(const hkUint32* leaves, int numLeaves) {}
		virtual ~AabbOverlaps() {}
		hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context);
	};

	struct GetClosestPointsToConvexQueryBase : public BaseUnaryQuery
	{
		template <typename NODE_CONTEXT> hkUint32 processLeaf(const NODE_CONTEXT& context);
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpConvexShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompositeShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkTransformf m_queryToTarget;
		bool m_queryAndTargetSwapped;
		bool m_isQueryShapePoint;
		hknpCollisionQueryCollector* m_collector;
	};

	struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
	{
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquared);
	};

	struct GetClosestPointsToHeightFieldQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpHeightFieldShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		hknpCollisionQueryCollector* m_collector;
		hknpClosestPointsQuery m_flippedQuery;
		hkTransformf m_queryToTarget;
		hkTransformf m_targetToQuery;
		bool m_queryAndTargetSwapped;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& context);
	};

	struct GetClosestPointsToHeightFieldQueryUnscaled : public GetClosestPointsToHeightFieldQueryBase
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToQuery, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimate(transformedAabb, maxDistSq, &est);
		}

		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToQuery, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToQuery, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}

		__forceinline int select() const { return m_selectResult; }
	};
}

template <>
struct HkcdUnaryLeafDispatch<hknpCompressedMeshShapeTree>
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const hknpCompressedMeshShapeTree& tree, STACK& stackInstance, QUERY& query, const hknpCompressedMeshShapeTree::NodeContext& context)
	{
		const hkcdStaticMeshTreeBase::Section* leafTree = tree.getLeafTree(context);
		if (query.enterSubTree(tree, leafTree, context))
		{
			hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary(*leafTree, stackInstance, query);
		}
	}
};

namespace hknpCompressedMeshShapeInternals
{

	struct GetClosestPointsToHeightFieldQueryScaled0 : public GetClosestPointsToHeightFieldQueryBase
	{
		hkTransformf m_heightfieldToWorld;
		hkTransformf m_worldToHeightfield;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(*m_targetShapeInfo->m_shapeToWorld, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, transformedAabb, maxDistSq, &est);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(*m_targetShapeInfo->m_shapeToWorld, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(*m_targetShapeInfo->m_shapeToWorld, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3) { m_selectResult = (d1 < d0) ? 1 : 0; }
			return mask;
		}
		__forceinline int select() const { return m_selectResult; }
	};

	struct GetClosestPointsToHeightFieldQueryScaled2 : public GetClosestPointsToHeightFieldQueryBase
	{
		hkTransformf m_heightfieldToWorld;
		hkTransformf m_worldToHeightfield;
		hkTransformf m_targetToWorldWithScale;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, transformedAabb, maxDistSq, &est);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToWorldWithScale, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(m_heightfieldToWorld, m_worldToHeightfield, aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3) { m_selectResult = (d1 < d0) ? 1 : 0; }
			return mask;
		}
		__forceinline int select() const { return m_selectResult; }
	};

}


namespace hknpCompressedMeshShapeInternals
{
	struct GetClosestPointsToHeightFieldQueryScaled1 : public GetClosestPointsToHeightFieldQueryBase
	{
		hkTransformf m_targetToQueryWithScale;

		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToQueryWithScale, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimate(transformedAabb, maxDistSq, &est);
		}

		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToQueryWithScale, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToQueryWithScale, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}

		__forceinline int select() const { return m_selectResult; }
	};
}


template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1
>(
    const hknpCompressedMeshShapeTree&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>&,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled1&
);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_31
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415d3180
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_32 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2
extern const hkIntVector hkcdStaticTree_Codec3Axis_v_mask;
namespace hkcdStaticTree {
struct Codec3Axis {
  unsigned char m_xyz[3];
};
struct Codec3Axis5 : Codec3Axis {
  unsigned char m_hiData, m_loData;
  hkUlong getData() const { return (m_hiData << 8) | hkUlong(m_loData); }
  int branchOffset() const { return (((m_hiData & 127) << 8) | m_loData) * 2; }
};
struct Codec3Axis4;
template <class Codec> struct DynamicStorage {
  hkArray<Codec> m_nodes;
};
class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};
template <class Storage> struct Tree : Storage {
  hkAabb m_domain;
  struct Slot {
    friend hkBool::CompileTimeTrueType operator==(const Slot &, const hkTrait::TypeIsPod &);
    hkAabb m_aabb;
    hkPadSpu<int> m_index;
  };
  struct NodeContext : Slot {
    const Codec3Axis5 *m_node;
  };
  void fetchChildren(const NodeContext &context, NodeContext (&children)[2]) const {
    children[0].m_index = context.m_index + 1;
    children[1].m_index = context.m_index + context.m_node->branchOffset();
    hkVector4f scale;
    scale.setSub(context.m_aabb.m_max, context.m_aabb.m_min);
    scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());
    children[0].m_node = this->m_nodes.begin() + children[0].m_index;
    children[1].m_node = this->m_nodes.begin() + children[1].m_index;
    const hkAabb &parent = context.m_aabb;
    const hkIntVector &mask = hkcdStaticTree_Codec3Axis_v_mask;
    hkVector4f hi0, lo0, hi1, lo1;
    hkIntVector packed0;
    packed0.loadNotAligned<1>(reinterpret_cast<const hkUint32 *>(children[0].m_node->m_xyz));
    packed0.setSplit8To32(packed0);
    hkIntVector packed1;
    packed1.loadNotAligned<1>(reinterpret_cast<const hkUint32 *>(children[1].m_node->m_xyz));
    packed1.setSplit8To32(packed1);
    hkIntVector highBits0;
    highBits0.setShiftRight32<4>(packed0);
    hkIntVector lowBits0;
    lowBits0.setAnd(packed0, mask);
    hkIntVector highBits1;
    highBits1.setShiftRight32<4>(packed1);
    hkIntVector lowBits1;
    lowBits1.setAnd(packed1, mask);
    highBits0.convertS32ToF32(hi0);
    lowBits0.convertS32ToF32(lo0);
    highBits1.convertS32ToF32(hi1);
    lowBits1.convertS32ToF32(lo1);
    hi0.mul(hi0);
    lo0.mul(lo0);
    hi1.mul(hi1);
    lo1.mul(lo1);
    children[0].m_aabb.m_min.setAddMul(parent.m_min, hi0, scale);
    children[0].m_aabb.m_max.setSubMul(parent.m_max, lo0, scale);
    children[1].m_aabb.m_min.setAddMul(parent.m_min, hi1, scale);
    children[1].m_aabb.m_max.setSubMul(parent.m_max, lo1, scale);
  }
  template <class OtherSlot>
  void setContextFromSlot(NodeContext &context, const OtherSlot &slot) const {
    context.m_index = slot.m_index;
    context.m_node = this->m_nodes.begin() + slot.m_index;
    context.m_aabb = slot.m_aabb;
  }
  template <class OtherSlot>
  static void setSlotFromContext(OtherSlot &slot, const NodeContext &context) {
    slot.m_aabb = context.m_aabb;
    slot.m_index = context.m_index;
  }
};
} // namespace hkcdStaticTree
struct hkcdStaticMeshTreeBase : hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5> {
  struct CodecParameters {
    hkVector4f offset, scale;
    void load(const float *p) {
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
  const hknpCompressedMeshShapeTree *m_mesh;
  const hkcdStaticMeshTreeBase::Section *m_section;
  const hkcdStaticMeshTreeBase::Primitive *m_primitives;
  const unsigned *m_packedVertices;
  const hkUint64 *m_sharedVertices;
  const unsigned short *m_sharedVerticesIndex;
  const unsigned *m_primitiveDataRuns;
  int m_firstSharedIndex, m_sectionIndex, m_nodeSectionIndex;
  __forceinline void setSection(const hkcdStaticMeshTreeBase::Section &section) {
    const hkcdStaticMeshTreeBase::Section *sections = m_mesh->m_sections.begin();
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
    const float *parms = m_section->m_codecParms;
    m_packedParms.load(parms);
    m_sharedVerticesIndex = m_sharedVerticesIndex - int(m_section->m_sharedVertices.m_data & 255);
  }
};
} // namespace hknpCompressedMeshShapeInternals
struct hknpCompressedMeshShapeData {
  char referenceHeader[16];
  hknpCompressedMeshShapeTree m_meshTree;
};
class hknpCompressedMeshShape {
public:
  char m_compositeShape[96];
  hknpCompressedMeshShapeData *m_data;
};
namespace hknpCompressedMeshShapeInternals {
struct KeyMask {
  const void *m_vtable;
  const hknpCompressedMeshShape *m_shape;
  hkArray<unsigned> m_filter;
  bool enabled(int node) const {
    int base = m_shape->m_data->m_meshTree.m_sections.getSize() << 3;
    return ((m_filter.begin()[hkLong(base) + node / 32] >> (node % 32)) & 1) != 0;
  }
};
struct BaseUnaryQuery {
  Decoder m_decoder;
  int m_bitsShift;
  const KeyMask *m_mask;
};
} // namespace hknpCompressedMeshShapeInternals
namespace hkAabbUtil {
void calcAabb(const hkTransformf &, const hkAabb &, hkAabb &);
}
class hknpHeightFieldShape {
public:
  unsigned calcClosestDistanceSquaredLowerEstimateWithScale(const hkTransformf &,
                                                            const hkTransformf &, const hkAabb &,
                                                            const hkSimdFloat32 &,
                                                            hkSimdFloat32 *__restrict) const;
};
struct hknpCollisionQueryCollector {
  void *vtable;
  int flags;
  hkSimdFloat32 m_earlyOutThreshold;
};
namespace hknpCompressedMeshShapeInternals {
struct GetClosestPointsToHeightFieldQueryBase : BaseUnaryQuery {
  void *m_queryContext;
  const void *m_query;
  const hknpHeightFieldShape *m_queryShape;
  const void *m_queryShapeInfo, *m_targetShape, *m_targetShapeFilterData, *m_targetShapeTagCodec,
      *m_targetShapeInfo;
  hknpCollisionQueryCollector *m_collector;
  char m_flippedQuery[56];
  hkTransformf m_queryToTarget, m_targetToQuery;
  bool m_queryAndTargetSwapped;
  int m_selectResult;

  hkSimdFloat32 limit() const {
    hkSimdFloat32 threshold;
    threshold.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
    return threshold * threshold;
  }
};
struct GetClosestPointsToHeightFieldQueryScaled2 : GetClosestPointsToHeightFieldQueryBase {
  hkTransformf m_heightfieldToWorld, m_worldToHeightfield, m_targetToWorldWithScale;
};
} // namespace hknpCompressedMeshShapeInternals
template <class T> class hkLocalArray : public hkArray<T> {
  T *m_localMemory;
  int m_initialCapacity;
};
namespace hkcdTreeQueriesStacks {
template <int C, class Slot> struct Dynamic {
  hkLocalArray<Slot> m_stack;
};
} // namespace hkcdTreeQueriesStacks
template <template <int, class> class StackType, int Capacity, int Flags> struct hkcdTreeQueries {
  template <class Tree, class Stack, class Query> static void unary(const Tree &, Stack &, Query &);
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> Queries;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot StackSlot;
typedef hkcdTreeQueriesStacks::Dynamic<64, StackSlot> MeshStack;
typedef hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryScaled2 Closest;
typedef hkcdStaticMeshTreeBase::Section Section;
typedef hknpCompressedMeshShapeTree Mesh;
// src: PC_PDB_2019 0x1415d3180
template <>
template <>
void Queries::unary<Mesh, MeshStack, Closest>(const Mesh &tree, MeshStack &stackInstance,
                                              Closest &query) {
  if (!tree.m_nodes.getSize())
    return;
  const int stackBase = stackInstance.m_stack.getSize();
  Mesh::NodeContext context;
  context.m_index = 0;
  context.m_node = tree.m_nodes.begin();
  context.m_aabb = tree.m_domain;

  const hkTransformf &targetToWorldWithScale = query.m_targetToWorldWithScale;
  const hkTransformf &worldToHeightfield = query.m_worldToHeightfield;
  const hkTransformf &heightfieldToWorld = query.m_heightfieldToWorld;
  {
    hkSimdFloat32 limit = query.limit(), distance;
    hkAabb bounds;
    hkAabbUtil::calcAabb(targetToWorldWithScale, context.m_aabb, bounds);
    if (!query.m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(
            heightfieldToWorld, worldToHeightfield, bounds, limit, &distance))
      return;
  }
  for (;;) {
    if (context.m_node->m_hiData & 128) {
      Mesh::NodeContext children[2];
      tree.fetchChildren(context, children);
      hkAabb boxes[2];
      hkSimdFloat32 d0, d1, threshold = query.limit();
      hkAabbUtil::calcAabb(targetToWorldWithScale, children[0].m_aabb, boxes[0]);
      hkAabbUtil::calcAabb(targetToWorldWithScale, children[1].m_aabb, boxes[1]);
      bool hit0 = query.m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(
                      heightfieldToWorld, worldToHeightfield, boxes[0], threshold, &d0) != 0;
      bool hit1 = query.m_queryShape->calcClosestDistanceSquaredLowerEstimateWithScale(
                      heightfieldToWorld, worldToHeightfield, boxes[1], threshold, &d1) != 0;
      int mask = (hit0 ? 1 : 0) | (hit1 ? 2 : 0);
      if (mask == 3)
        query.m_selectResult = d1.isLess(d0) != 0;
      switch (mask) {
      case 0:
        // The zero mask branches directly to the shared stack pop.
        goto nextSlot;
      case 1:
        context = children[0];
        continue;
      case 2:
        context = children[1];
        continue;
      case 3: {
        int first = query.m_selectResult;
        StackSlot &slot = stackInstance.m_stack.expandOne();
        tree.setSlotFromContext(slot, children[1 - first]);
        context = children[first];
        continue;
      }
      }
    } else {
      const Section &section = tree.m_sections.begin()[context.m_node->getData()];
      if (!query.m_mask || query.m_mask->enabled(context.m_index)) {
        query.m_decoder.setSection(section);
        Queries::unary(section, stackInstance, query);
      }
    }
  nextSlot:
    if (stackInstance.m_stack.getSize() <= stackBase)
      break;
    const StackSlot &slot = stackInstance.m_stack.back();
    stackInstance.m_stack.popBack();
    tree.setContextFromSlot(context, slot);
  }
}
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_32
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1415d3730
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_33 {
// src: PC_PDB_2019 0x1415d3730
extern "C" { extern __declspec(align(16)) const unsigned int hkcdStaticTree_Codec3Axis_v_mask[4]; }
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*reinterpret_cast<Handle*>(&m_nodes[(int)idx]) = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *reinterpret_cast<const Handle*>(&m_nodes[(int)node]);
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& leftNode, const Codec3Axis& rightNode, hkAabb& leftOut, hkAabb& rightOut)
		{
			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(hkcdStaticTree_Codec3Axis_v_mask);

			hkIntVector v0; v0.loadNotAligned<1>((const hkUint32*)leftNode.m_xyz);
			v0.setSplit8To32(v0);
			hkIntVector hi0; hi0.setShiftRight32<4>(v0);
			hkIntVector lo0; lo0.setAnd(v0, mask);

			hkIntVector v1; v1.loadNotAligned<1>((const hkUint32*)rightNode.m_xyz);
			v1.setSplit8To32(v1);
			hkIntVector hi1; hi1.setShiftRight32<4>(v1);
			hkIntVector lo1; lo1.setAnd(v1, mask);

			hkVector4f fLo0, fHi0, fLo1, fHi1;
			hi0.convertS32ToF32(fHi0);
			lo0.convertS32ToF32(fLo0);
			hi1.convertS32ToF32(fHi1);
			lo1.convertS32ToF32(fLo1);

			fLo0.mul(fLo0); fHi0.mul(fHi0); fLo1.mul(fLo1); fHi1.mul(fHi1);
			leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
			leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
			rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
			rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
		template <typename TREE, typename SUBTREE, typename CTX>
		__forceinline hkUint32 enterSubTree(const TREE& t, const SUBTREE*& s, const CTX& ctx) { return m_query.enterSubTree(t, s, ctx); }
	};

	template <typename QUERY>
	struct AabbOverlapsNearMissAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkAabb m_nearMissAabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context)
		{
			return m_aabb.overlapsUpdateSmallestNonExtraHitAabb(context.m_aabb, m_nearMissAabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			const hkVector4fComparison a = x.m_max.greaterEqual(y.m_min);
			const hkVector4fComparison b = y.m_max.greaterEqual(x.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <typename TREE>
struct HkcdUnaryLeafDispatch
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const TREE& tree, STACK& stackInstance, QUERY& query, const typename TREE::NodeContext& context)
	{
		tree.processLeaf(context, query);
	}
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					switch (query.processChildren(children))
					{
					case 1: context = children[0]; continue;
					case 2: context = children[1]; continue;
					case 3: { const int first = query.select(); tree.setSlotFromContext(children[1 - first], stackInstance.push()); context = children[first]; continue; }
					case 0: if (stackInstance.m_stack.getSize() <= stackBottom) return; tree.setContextFromSlot(stackInstance.pop(), context); continue;
					default: break;
					}
				}
				else
				{
					HkcdUnaryLeafDispatch<TREE>::processLeaf(tree, stackInstance, query, context);
				}
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

namespace hkAabbUtil
{
	void __cdecl calcAabb(const hkTransformf& BvToWorld, const hkAabb& aabb, hkAabb& aabbOut);
}

namespace hkcdStaticTree
{
	template <int N_BITS>
	struct Filtering
	{
		static __forceinline int get(const hkUint32* bits, int index)
		{
			return (bits[index / 32] >> (index % 32)) & 1;
		}
	};

	struct Codec3Axis4 : Codec3Axis
	{
		hkUint8 m_data;
		__forceinline hkUint32 isInternal() const { return m_data & 1; }
		__forceinline int getDelta() const { return m_data & 0xFE; }
		__forceinline int getData() const { return m_data >> 1; }
	};

	struct Codec3Axis5 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint8 m_loData;
		__forceinline hkUint32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 8); }
		__forceinline int getData() const { return ((int)m_hiData << 8) | m_loData; }
	};

	template <typename CODEC>
	struct DynamicStorage45 : public DynamicStorage<CODEC>
	{
	};

	class DynamicStorage4 : public DynamicStorage<Codec3Axis4> {};
	class DynamicStorage5 : public DynamicStorage<Codec3Axis5> {};

	template <>
	class Tree<DynamicStorage4> : public DynamicStorage4
	{
	public:
		typedef Codec3Axis4 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			const int childIdx1 = context.m_index + context.m_node->getDelta();
			children[0].m_index = childIdx0;
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	template <>
	class Tree<DynamicStorage5> : public DynamicStorage5
	{
	public:
		typedef Codec3Axis5 Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;

		__forceinline bool isEmpty() const { return this->m_nodes.getSize() == 0; }
		__forceinline hkUint32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }

		__forceinline void initializeRootContext(NodeContext& context) const
		{
			context.m_index = 0;
			context.m_aabb = this->m_domain;
			context.m_node = this->getNode(0);
		}
		template <typename SLOT>
		__forceinline void setContextFromSlot(const SLOT& slot, NodeContext& context) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index);
			context.m_aabb = slot.m_aabb;
		}
		template <typename SLOT>
		__forceinline void setSlotFromContext(const NodeContext& context, SLOT& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& context, NodeContext* children) const
		{
			const int childIdx0 = context.m_index + 1;
			children[0].m_index = childIdx0;
			const int childIdx1 = context.m_index + 2 * context.m_node->getDelta();
			children[1].m_index = childIdx1;
			children[0].m_node = this->getNode(childIdx0);
			children[1].m_node = this->getNode(childIdx1);
			Codec3Axis::unpack(context.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};
}

struct hkcdStaticMeshTreeBase : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>
{
	struct CodecParameters
	{
		hkVector4f m_origin;
		hkVector4f m_scale;

		__forceinline void load(const float* const parms)
		{
			m_origin.load<4, HK_IO_NATIVE_ALIGNED>(parms);
			m_scale.load<3, HK_IO_NATIVE_ALIGNED>(parms + 3);
			m_scale.zeroComponent<3>();
		}
	};

	struct Primitive
	{
		hkUint8 m_indices[4];
	};

	struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
	{
		struct SharedVertices
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirstShared() const { return m_data >> 8; }
			__forceinline hkUint32 getFirstLocal() const { return m_data & 0xFF; }
		};
		struct Primitives
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};
		struct DataRuns
		{
			hkUint32 m_data;
			__forceinline hkUint32 getFirst() const { return m_data >> 8; }
			__forceinline hkUint32 getCount() const { return m_data & 0xFF; }
		};

		float m_codecParms[6];
		hkUint32 m_firstPackedVertex;
		SharedVertices m_sharedVertices;
		Primitives m_primitives;
		DataRuns m_dataRuns;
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
	hkArray<Section, hkContainerHeapAllocator> m_sections;
	hkArray<Primitive, hkContainerHeapAllocator> m_primitives;
	hkArray<hkUint16, hkContainerHeapAllocator> m_sharedVerticesIndex;

	__forceinline const Section* getLeafTree(const NodeContext& context) const
	{
		return &m_sections[context.m_node->getData()];
	}
};

template <typename A, typename B, int C, int D>
struct hkcdStaticMeshTreeCommonConfig {};

struct hknpCompressedMeshShapeTreeDataRun
{
	hkUint32 m_data;
};

template <typename CONFIG, typename DATA_RUN>
struct hkcdStaticMeshTree : public hkcdStaticMeshTreeBase
{
	struct Decoder
	{
		CodecParameters m_sharedParms;
		CodecParameters m_packedParms;
		const hkcdStaticMeshTree* m_mesh;
		const Section* m_section;
		const Primitive* m_primitives;
		const hkUint32* m_packedVertices;
		const hkUint64* m_sharedVertices;
		const hkUint16* m_sharedVerticesIndex;
		const DATA_RUN* m_primitiveDataRuns;
		int m_firstSharedIndex;
		int m_sectionIndex;
		int m_nodeSectionIndex;

		__forceinline void setSection(int sectionIdx, bool)
		{
			m_section = &m_mesh->m_sections[sectionIdx];
			m_nodeSectionIndex = sectionIdx;
			m_sectionIndex = sectionIdx;
			m_packedVertices = m_mesh->m_packedVertices.begin() + m_section->m_firstPackedVertex;
			m_sharedVertices = m_mesh->m_sharedVertices.begin() + ((int)m_section->m_page << 16);
			m_sharedVerticesIndex = m_mesh->m_sharedVerticesIndex.begin() + m_section->m_sharedVertices.getFirstShared();
			m_primitiveDataRuns = m_mesh->m_primitiveDataRuns.begin() + m_section->m_dataRuns.getFirst();
			m_firstSharedIndex = m_section->m_sharedVertices.getFirstLocal();
			m_primitives = m_mesh->m_primitives.begin() + m_section->m_primitives.getFirst();
			m_packedParms.load(m_section->m_codecParms);
			m_sharedVerticesIndex = m_sharedVerticesIndex - m_section->m_sharedVertices.getFirstLocal();
		}
		__forceinline void setSection(const Section*& section)
		{
			const int sectionIdx = (int)(section - m_mesh->m_sections.begin());
			if (sectionIdx != m_sectionIndex || m_nodeSectionIndex != sectionIdx)
			{
				setSection(sectionIdx, false);
			}
		}
	};

	struct BaseUnaryQuery
	{
		Decoder m_decoder;
	};

	hkArray<hkUint32, hkContainerHeapAllocator> m_packedVertices;
	hkArray<hkUint64, hkContainerHeapAllocator> m_sharedVertices;
	hkArray<DATA_RUN, hkContainerHeapAllocator> m_primitiveDataRuns;
};

struct hknpCompressedMeshShapeTree : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>
{
};

struct hknpCompressedMeshShapeData : public hkReferencedObject
{
	hknpCompressedMeshShapeTree m_meshTree;
	hkUint8 m_simdTree[24];
};

class hknpCompressedMeshShape
{
public:
	hkUint8 m_pad0[0x60];
	hknpCompressedMeshShapeData* m_data;
};

namespace hkcdSimdTree
{
	struct LeafCollector
	{
		virtual void addLeaves(const hkUint32* leaves, int numLeaves) = 0;
		virtual ~LeafCollector() {}
	};
}

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
	int m_hints;
	hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext;
struct hknpAabbQuery { hkUint8 m_pad[0x40]; };
struct hknpClosestPointsQuery { hkUint8 m_pad[0x38]; };
struct hknpShapeQueryInfo;
struct hknpConvexShape;
struct hknpCompositeShape;
struct hknpShapeTagCodec;
struct hknpQueryFilterData;

class hknpHeightFieldShape
{
public:
	hkUint32 calcClosestDistanceSquaredLowerEstimate(const hkAabb& aabb, const hkSimdFloat32& maxDistanceSquared, hkSimdFloat32* __restrict distanceSquaredOut) const;
};

namespace hknpCompressedMeshShapeInternals
{
	struct KeyMask
	{
		void* m_vtable;
		const hknpCompressedMeshShape* m_shape;
		hkArray<hkUint32, hkContainerHeapAllocator> m_filter;

		__forceinline hkUint32 get(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx) const
		{
			const int baseOffset = m_shape->m_data->m_meshTree.m_sections.getSize() << 3;
			const hkUint32* bits = m_filter.begin() + baseOffset;
			return hkcdStaticTree::Filtering<1>::get(bits, ctx.m_index);
		}
	};

	struct BaseUnaryQuery : public hkcdStaticMeshTree<hkcdStaticMeshTreeCommonConfig<unsigned int, unsigned __int64, 11, 21>, hknpCompressedMeshShapeTreeDataRun>::BaseUnaryQuery
	{
		int m_bitsShift;
		const KeyMask* m_mask;

		__forceinline hkUint32 enterSubTree(const hknpCompressedMeshShapeTree& from, const hkcdStaticMeshTreeBase::Section*& to, const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::NodeContext& ctx)
		{
			(void)from;
			if (!m_mask || m_mask->get(ctx))
			{
				m_decoder.setSection(to);
				return 1;
			}
			return 0;
		}
	};

	template <typename COLLECTOR>
	struct AabbOverlaps : public hkcdSimdTree::LeafCollector, public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpAabbQuery* m_query;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_shapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkPadSpu<COLLECTOR*> m_collector;

		virtual void addLeaves(const hkUint32* leaves, int numLeaves) {}
		virtual ~AabbOverlaps() {}
		hkUint32 processLeaf(const hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>::NodeContext& context);
	};

	struct GetClosestPointsToConvexQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpConvexShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompositeShape* m_targetShape;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpQueryFilterData* m_targetShapeFilterData;
		hkTransformf m_queryToTarget;
		bool m_queryAndTargetSwapped;
		bool m_isQueryShapePoint;
		hknpCollisionQueryCollector* m_collector;
	};

	struct GetClosestPointsToConvexQueryUnscaled : public GetClosestPointsToConvexQueryBase
	{
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquared);
	};

	struct GetClosestPointsToHeightFieldQueryBase : public BaseUnaryQuery
	{
		hknpCollisionQueryContext* m_queryContext;
		const hknpClosestPointsQuery* m_query;
		const hknpHeightFieldShape* m_queryShape;
		const hknpShapeQueryInfo* m_queryShapeInfo;
		const hknpCompressedMeshShape* m_targetShape;
		const hknpQueryFilterData* m_targetShapeFilterData;
		const hknpShapeTagCodec* m_targetShapeTagCodec;
		const hknpShapeQueryInfo* m_targetShapeInfo;
		hknpCollisionQueryCollector* m_collector;
		hknpClosestPointsQuery m_flippedQuery;
		hkTransformf m_queryToTarget;
		hkTransformf m_targetToQuery;
		bool m_queryAndTargetSwapped;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		hkUint32 processLeaf(const NODE_CONTEXT& context);
	};

	struct GetClosestPointsToHeightFieldQueryUnscaled : public GetClosestPointsToHeightFieldQueryBase
	{
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb transformedAabb;
			hkAabbUtil::calcAabb(m_targetToQuery, context.m_aabb, transformedAabb);
			hkSimdFloat32 est;
			return m_queryShape->calcClosestDistanceSquaredLowerEstimate(transformedAabb, maxDistSq, &est);
		}

		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 maxDistSq;
			maxDistSq.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), m_collector->m_earlyOutThreshold);
			maxDistSq = maxDistSq * maxDistSq;
			hkAabb aabb0, aabb1;
			hkAabbUtil::calcAabb(m_targetToQuery, children[0].m_aabb, aabb0);
			hkAabbUtil::calcAabb(m_targetToQuery, children[1].m_aabb, aabb1);
			hkSimdFloat32 d0, d1;
			const bool b0 = (m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb0, maxDistSq, &d0) != 0);
			const hkUint32 b1 = m_queryShape->calcClosestDistanceSquaredLowerEstimate(aabb1, maxDistSq, &d1) ? 2 : 0;
			const hkUint32 mask = (b0 ? 1 : 0) | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}

		__forceinline int select() const { return m_selectResult; }
	};
}

template <>
struct HkcdUnaryLeafDispatch<hknpCompressedMeshShapeTree>
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const hknpCompressedMeshShapeTree& tree, STACK& stackInstance, QUERY& query, const hknpCompressedMeshShapeTree::NodeContext& context)
	{
		const hkcdStaticMeshTreeBase::Section* leafTree = tree.getLeafTree(context);
		if (query.enterSubTree(tree, leafTree, context))
		{
			hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary(*leafTree, stackInstance, query);
		}
	}
};


template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hknpCompressedMeshShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryUnscaled
>(
    const hknpCompressedMeshShapeTree&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage5>::Slot>&,
    hknpCompressedMeshShapeInternals::GetClosestPointsToHeightFieldQueryUnscaled&
);
}   // namespace ns_hkcdTreeQueries_unary_hknpCompressedMeshShape_33
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415ddc70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_balance {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];

    unsigned isInternal() const { return static_cast<unsigned>(m_children[0]); }
    Index getChild(int side) const { return m_children[side]; }
};

struct CodecRawUlong : CodecRaw<hkUlong> {};
struct DynamicStoragePtr {
    hkArray<CodecRawUlong> m_nodes;
    hkUlong m_firstFree;
};

template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    hkUlong m_root;

    const CodecRawUlong* getNode(hkUlong node) const { return this->m_nodes.begin() + node; }

    __forceinline int getLevel(hkUlong node) const {
        int level = 0;
        while (getNode(node)->m_parent) {
            node = getNode(node)->m_parent;
            ++level;
        }
        return level;
    }

    __forceinline hkUlong nextRightNode(hkUlong node, hkUlong root) const {
        hkUlong parent;
        while ((parent = getNode(node)->m_parent) != root && getNode(parent)->getChild(1) == node) {
            node = parent;
        }
        hkUlong next = parent ? getNode(parent)->getChild(1) : node;
        node = parent == root && next == node ? 0 : next;
        return node;
    }

    __forceinline hkUlong nextLeftNode(hkUlong node, hkUlong root) const {
        if (getNode(node)->isInternal())
            return getNode(node)->getChild(0);
        return nextRightNode(node, root);
    }

    __forceinline int getHeight(hkUlong node) const {
        int maxHeight = 0;
        if (node) {
            const hkUlong parent = node;
            int level = getLevel(parent);
            if (getNode(node)->isInternal()) {
                node = getNode(node)->getChild(0);
                while (node) {
                    if (!getNode(node)->isInternal())
                        maxHeight = hkMath::max2(maxHeight, getLevel(node) - level);
                    node = nextLeftNode(node, parent);
                }
            } else {
                maxHeight = hkMath::max2(maxHeight, getLevel(node) - level);
            }
        }
        return maxHeight;
    }

    hkUlong rotateLeft(hkUlong node);
    hkUlong rotateRight(hkUlong node);
    void balance(int maxDelta, hkUlong node);
};

template <>
// src: PC_PDB_2019 0x1415ddc70
void Tree<DynamicStoragePtr>::balance(int maxDelta, hkUlong node)
{
    if (!node) {
        node = m_root;
        if (!node)
            return;
    }
    const CodecRawUlong* p = getNode(node);
    if (!p->isInternal())
        return;

    balance(maxDelta, p->getChild(0));
    balance(maxDelta, p->getChild(1));

    int prevHdAbs = 0;
    while (node) {
        p = getNode(node);
        int hd = getHeight(p->getChild(0)) - getHeight(p->getChild(1));
        if (abs(hd) <= prevHdAbs || abs(hd) <= maxDelta)
            break;
        prevHdAbs = abs(hd);
        node = hd < 0 ? rotateLeft(node) : rotateRight(node);
    }
}
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_balance
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1415e0760
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_computeCost {
// src: PC_PDB_2019 0x1415e0760
// ref: Ghidra decompile of the Havok 2014 prebuilt hkcdInternal (debug), hkcdDynamicTree::Tree
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
    typedef unsigned __int64 NodeId;

    template<class T> struct CodecRaw
    {
        hkAabb m_aabb;
        T m_parent;
        T m_children[2];

        inline unsigned int isInternal() const { return (unsigned int)m_children[0]; }
        inline T getChild(int i) const { return m_children[i]; }
    };

    struct CodecRawUlong : CodecRaw<NodeId> {};

    struct DynamicStoragePtr
    {
        hkArray<CodecRawUlong> m_nodes;
        NodeId m_firstFree;
    };

    template<class Storage> struct Tree : Storage
    {
        unsigned int m_numLeaves;
        unsigned int m_path;
        NodeId m_root;

        inline const CodecRawUlong* getNode(NodeId n) const
        {
            return m_nodes.begin() + n;
        }

        inline NodeId nextRightNode(NodeId n, NodeId stop) const
        {
            if (n)
            {
                NodeId parent = getNode(n)->m_parent;
                while (parent != stop && getNode(parent)->getChild(1) == n)
                {
                    n = parent;
                    parent = getNode(n)->m_parent;
                }
                NodeId rightNode = parent ? getNode(parent)->getChild(1) : n;
                if (parent != stop || rightNode != n)
                    return rightNode;
            }
            return 0;
        }

        inline NodeId nextLeftNode(NodeId n, NodeId stop = 0) const
        {
            if (!n)
                return 0;
            if (getNode(n)->isInternal())
                return getNode(n)->getChild(0);
            return nextRightNode(n, stop);
        }

        __forceinline int countLeaves(NodeId n) const
        {
            int count = 0;
            if (n)
            {
                const NodeId parent = n;
                if (getNode(n)->isInternal())
                {
                    for (n = getNode(n)->getChild(0); n; n = nextLeftNode(n, parent))
                        count += !getNode(n)->isInternal();
                }
                else
                    count = 1;
            }
            return count;
        }

        inline hkSimdFloat32 surfaceArea(NodeId n) const
        {
            const hkAabb& box = getNode(n)->m_aabb;
            hkVector4f l, u;
            l.setSub(box.m_max, box.m_min);
            u.setPermutation<hkVectorPermutation::YZXW>(l);
            return l.dot<3>(u);
        }

        hkSimdFloat32 computeCost() const;
    };

    // src: PC_PDB_2019 0x1415e0760 hkcdDynamicTree.inl
    template<> hkSimdFloat32 Tree<DynamicStoragePtr>::computeCost() const
    {
        hkSimdFloat32 cost;
        cost.setZero();
        hkSimdFloat32 minSA;
        minSA.setFromFloat(1.0e-7f);
        for (NodeId n = m_root; n; n = nextLeftNode(n))
        {
            const CodecRawUlong* node = getNode(n);
            if (node->isInternal())
            {
                const hkSimdFloat32 saN = surfaceArea(n);
                if (saN > minSA)
                {
                    const hkSimdFloat32 saL = surfaceArea(node->getChild(0));
                    const hkSimdFloat32 saR = surfaceArea(node->getChild(1));
                    hkSimdFloat32 cL, cR;
                    cL.setFromFloat(float(countLeaves(node->getChild(0))));
                    cR.setFromFloat(float(countLeaves(node->getChild(1))));
                    cost = cost + (saL / saN) * cL + (saR / saN) * cR;
                }
            }
        }
        return cost;
    }
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_computeCost
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416014f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_rotateLeft {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
    // Tree node of the pointer-sized storage: bounds, parent index and two child indices (0 = none).
    // Field names are plain guesses; only the offsets are known.
    struct CodecRawUlong
    {
        hkAabb aabb;
        hkUlong parent;
        hkUlong children[2];
        hkUlong uiUnknown38;   // meaning unknown

        // Name is a guess: only the low 32 bits of the first child are tested.
        hkBool32 isInternal() const { return (hkBool32)children[0]; }
    };

    struct DynamicStoragePtr
    {
        typedef CodecRawUlong Node;

        Node* nodes;
        hkUint64 uiUnknown08;   // meaning unknown
        hkUint64 uiUnknown10;   // meaning unknown
    };

    template <class STORAGE>
    struct Tree : public STORAGE
    {
        typedef typename STORAGE::Node Node;

        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned __int64 m_root;

        Node* getNode(hkUlong index) { return this->nodes + index; }
        hkUlong internalIndex(const Node* node) const { return (hkUlong)(node - this->nodes); }
        hkUlong getIndex(const Node* node) const { return internalIndex(node); }
        hkUlong getParent(const Node* node) const { return node->parent; }
        void setParent(Node* node, hkUlong index) { node->parent = index; }
        void setChild(Node* node, int i, hkUlong index) { node->children[i] = index; }
        void updateAabbFromChildren(hkUlong index)
        {
            Node* node = getNode(index);
            const Node* child0 = getNode(node->children[0]);
            const Node* child1 = getNode(node->children[1]);
            hkAabb aabb0 = child0->aabb;
            hkAabb aabb1 = child1->aabb;
            node->aabb.setUnion(aabb0, aabb1);
        }

        unsigned __int64 rotateLeft(unsigned __int64 node);
    };

    // Rotates the right child l of node up into node's place; returns l's index, or 0 when node or l is a leaf.
    // src: PC_PDB_2019 0x1416014f0
    template <class STORAGE>
    unsigned __int64 Tree<STORAGE>::rotateLeft(unsigned __int64 node)
    {
        Node* n = getNode(node);
        if (!n->isInternal())
            return 0;
        Node* l = getNode(n->children[1]);
        if (!l->isInternal())
            return 0;

        hkUlong parent = getParent(n);
        Node* lr = getNode(l->children[0]);
        setParent(lr, getIndex(n));
        setChild(n, 1, getIndex(lr));
        setParent(n, getIndex(l));
        setChild(l, 0, getIndex(n));
        setParent(l, parent);
        updateAabbFromChildren(getIndex(n));
        updateAabbFromChildren(getIndex(l));

        if (parent)
            setChild(getNode(parent), getNode(parent)->children[1] == node ? 1 : 0, getIndex(l));
        else
            m_root = getIndex(l);
        return getIndex(l);
    }

    template unsigned __int64 Tree<DynamicStoragePtr>::rotateLeft(unsigned __int64 node);
}
}   // namespace ns_hkcdDynamicTree_Tree_hkcdDynamicTree_DynamicStoragePtr_rotateLeft
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
