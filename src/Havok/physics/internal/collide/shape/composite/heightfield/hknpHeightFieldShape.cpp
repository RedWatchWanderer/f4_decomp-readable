// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x1414e40d0
namespace ns_hknpHeightFieldShape_getCoarseMinMax {
// src: PC_PDB_2019 (hknpMinMaxQuadTree; getMinMax kept copy 0x1414fb320, body as its verified source)
// getMinMax is __forceinline as Havok's HK_FORCE_INLINE (src: reasoned: an inline Havok member with HK_RESTRICT
// outputs; the game inlines it here although it is too large for the /Ob1 heuristic)
class hknpMinMaxQuadTree
{
public:
    struct MinMaxLevel
    {
        hkUint32* m_minMaxTerrainCells;
        hkUint64 m_uiUnknown08;   // meaning unknown
        hkUint16 m_xRes;
        hkUint16 m_zRes;
    };

    __forceinline void getMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const
    {
        const MinMaxLevel& coarseLevel = m_coarseTreeData[level];
        if (x < coarseLevel.m_xRes && z < coarseLevel.m_zRes)
        {
            const int index = (x * coarseLevel.m_zRes + z) * 4;
            hkIntVector minMax;
            minMax.loadNotAligned<4>(&coarseLevel.m_minMaxTerrainCells[index]);

            const hkSimdFloat32 multiplier = hkSimdFloat32::fromFloat(m_multiplier);
            hkIntVector minIntVector;
            hkIntVector maxIntVector;
            hkVector4f minF;
            hkVector4f maxF;

            minIntVector.setConvertLowerU16ToU32(minMax);
            minIntVector.convertU32ToF32(minF);
            minOut->setAddMul(m_offset, minF, multiplier);
            maxIntVector.setConvertUpperU16ToU32(minMax);
            maxIntVector.convertU32ToF32(maxF);
            maxOut->setAddMul(m_offset, maxF, multiplier);
        }
    }

    hkArray<MinMaxLevel, hkContainerHeapAllocator> m_coarseTreeData;
    hkVector4f m_offset;
    float m_multiplier;
    float m_invMultiplier;
};

// src: PC_PDB_2019 (hknpCompositeShape, 0x60 bytes; only the size matters here)
class hknpCompositeShape
{
public:
    virtual ~hknpCompositeShape();

    unsigned char m_shapeData[0x58];
};

// src: PC_PDB_2019 (hknpHeightFieldShape, 240 bytes)
class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void getCoarseMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const;

    hkVector4f m_aabbMin;               // 0x60 hkAabb m_aabb
    hkVector4f m_aabbMax;               // 0x70
    hkVector4f m_floatToIntScale;       // 0x80
    hkVector4f m_intToFloatScale;       // 0x90
    int m_intSizeX;                     // 0xa0
    int m_intSizeZ;                     // 0xa4
    int m_numBitsX;                     // 0xa8
    int m_numBitsZ;                     // 0xac
    hknpMinMaxQuadTree m_minMaxTree;    // 0xb0
    int m_minMaxTreeCoarseness;         // 0xe0
    hkBool m_includeShapeKeyInSdfContacts;   // 0xe4
};

// src: PC_PDB_2019 0x1414e40d0
void hknpHeightFieldShape::getCoarseMinMax(int level, int x, int z, hkVector4f* __restrict minOut, hkVector4f* __restrict maxOut) const
{
    m_minMaxTree.getMinMax(level - m_minMaxTreeCoarseness, x, z, minOut, maxOut);
}
}   // namespace ns_hknpHeightFieldShape_getCoarseMinMax

// @f4 0x1414e41d0
namespace ns_hknpHeightFieldShape_calcAabb {
// src: PC_PDB_2019 0x1414e41d0

extern __m128 g_vectorfConstants_2_m128_f32_0;    // zero in every lane

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkAabb
{
public:
    hkVector4f m_min;   // 0x00
    hkVector4f m_max;   // 0x10
};

class hkTransformf
{
public:
    hkVector4f m_rotation0;     // 0x00
    hkVector4f m_rotation1;     // 0x10
    hkVector4f m_rotation2;     // 0x20
    hkVector4f m_translation;   // 0x30
};

namespace hkAabbUtil
{
    void calcAabb( hkTransformf const& transform, hkAabb const& aabb,
                   hkSimdFloat32 const& margin, hkAabb& aabbOut );
}

class hknpHeightFieldShape
{
public:
    virtual void calcAabb( hkTransformf const& transform, hkAabb& aabbOut ) const;

    unsigned char m_shapeData[ 0x58 ];  // 0x08
    hkAabb m_aabb;                      // 0x60
};

void hknpHeightFieldShape::calcAabb( hkTransformf const& transform, hkAabb& aabbOut ) const
{
    hkSimdFloat32 margin;
    margin.m_real = g_vectorfConstants_2_m128_f32_0;
    hkAabbUtil::calcAabb( transform, m_aabb, margin, aabbOut );
}
}   // namespace ns_hknpHeightFieldShape_calcAabb

// @f4 0x1414e4210
namespace ns_hknpHeightFieldShape_getShapeKeys {
extern const hkUint32 hknpShapeKeyPath_usedBitsMaskTable[];

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numBits;
};

struct hknpShapeKeyMask : hkBaseObject
{
    virtual void setShapeKeyEnabled(hkUint32 key, bool enabled) = 0;
    virtual bool commitChanges() = 0;
    virtual bool isShapeKeyEnabled(hkUint32 key) const = 0;
    virtual int calcSize() const = 0;
};

struct hknpShapeType
{
    enum Enum : int;
};
struct hknpCdBody;
class hknpShapeSignals;
class hkcdVertex;
namespace hkcdGsk
{
struct Cache;
}
template <typename T>
class hkBlockStream
{
public:
    class Writer;
};

class hknpShape : public hkReferencedObject
{
public:
    struct GetShapeKeysConfig
    {
        hknpShapeKeyPath m_parentShapeKeyPath;
        const hknpShapeKeyMask* m_mask;
        int m_levelOfDetail;
    };
    struct SdfQuery;
    struct SdfContactPoint;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void getSupportingVertex(hkVector4fParameter direction, hkcdVertex* vertex) const;
    virtual void convertVertexIdsToVertices(const hkUint8* ids, int count, hkcdVertex* vertices) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int index, hkVector4f& plane, int& minHalfAngle) const;
    virtual int getFaceVertices(int index, hkVector4f& plane, hkcdVertex vertices[]) const;
    virtual int getSupportingFace(hkVector4fParameter surfacePoint, hkVector4fParameter direction,
                                  const hkcdGsk::Cache* cache, bool useB, hkUint32 previousFace,
                                  hkVector4f& plane, int& minHalfAngle) const;
    virtual hkReal calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery& query, SdfContactPoint* contacts) const;
    virtual int getSignedDistanceContacts(const hknpCdBody& body, hkReal maxDistance, int vertexIdOffset,
                                          hkBlockStream<SdfContactPoint>::Writer& contacts) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                             const GetShapeKeysConfig& config) const;

    hkUint8 getNumShapeKeyBits() const { return m_numShapeKeyBits; }

private:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_shapeState[0x1d];
};

class hknpCompositeShape : public hknpShape
{
private:
    hkUint8 m_compositeShapeState[0x30];
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    int getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                     const GetShapeKeysConfig& config) const override;

private:
    hkAabb m_aabb;
    hkVector4f m_inverseScale;
    hkVector4f m_scale;
    int m_maxX;
    int m_maxZ;
    int m_numBitsX;
    int m_numBitsZ;
};

// src: PC_PDB_2019 0x1414e4210
int hknpHeightFieldShape::getShapeKeys(hkUint32* shapeKeysOut, int capacity, hkUint32 previousKey,
                                       const GetShapeKeysConfig& config) const
{
    int count = 0;
    int x;
    int z;
    int triangle;
    if (previousKey == ~hkUint32(0))
    {
        x = 0;
        z = 0;
        triangle = 0;
    }
    else
    {
        const int numBitsX = m_numBitsX;
        previousKey >>= static_cast<hkUint8>(32 - getNumShapeKeyBits());
        triangle = previousKey & 1;
        x = (previousKey >> 1) & ((1u << numBitsX) - 1);
        z = previousKey >> (numBitsX + 1);
        if (++triangle > 1)
        {
            triangle = 0;
            ++x;
            if (x > m_maxX)
            {
                ++z;
                x = 0;
                if (z > m_maxZ)
                    return 0;
            }
        }
    }

    do
    {
        const hkUint32 subKey = (hkUint32(z) << (m_numBitsX + 1)) + triangle + x * 2;
        if (!config.m_mask ||
            config.m_mask->isShapeKeyEnabled(((subKey + 1) << static_cast<hkUint8>(32 - getNumShapeKeyBits())) - 1))
        {
            const hknpShapeKeyPath& parent = config.m_parentShapeKeyPath;
            const int parentBits = parent.m_numBits;
            const int numBits = getNumShapeKeyBits() + parentBits;
            const hkUint32 childKey = ((subKey + 1) << (32ull - static_cast<hkUint64>(numBits))) - 1;
            ++count;
            *shapeKeysOut = childKey | (hknpShapeKeyPath_usedBitsMaskTable[parentBits] & parent.m_key);
            if (count == capacity)
                return capacity;
            ++shapeKeysOut;
        }
        if (++triangle > 1)
        {
            triangle = 0;
            ++x;
            if (x > m_maxX)
            {
                ++z;
                x = 0;
                if (z > m_maxZ)
                    break;
            }
        }
    } while (true);
    return count;
}
}   // namespace ns_hknpHeightFieldShape_getShapeKeys

// @f4 0x1414fa250
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_QuadTreeWalker_0_1_calcNextMinMax {
// src: PC_PDB_2019 0x1414fa250
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_hkcdSimdTree

class hknpHeightFieldShape {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void getMinMax4(int level, int x, int y, hkVector4f* minYOut, hkVector4f* maxYOut);

    uint8_t pad08[0xd8];
    int m_minLevel;
};

namespace {

template <int A, int B>
class QuadTreeWalker {
public:
    struct StackEntry {
        hkVector4f m_min;
        hkVector4f m_max;
        int m_level;
        int m_x;
        int m_y;
        int m_pad;
    };

    const StackEntry& top() const {
        return m_stack[m_stackSize - 1];
    }

    void calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut);

    StackEntry m_stack[48];
    int m_stackSize;
    int m_pad904;
    hknpHeightFieldShape* m_shape;
};

template <>
void QuadTreeWalker<0, 1>::calcNextMinMax(int rotOffset, hkVector4f* __restrict minYOut, hkVector4f* __restrict maxYOut) {
    hkVector4f minY;
    minY.setBroadcast<1>(top().m_min);
    hkVector4f maxY;
    maxY.setBroadcast<1>(top().m_max);
    *minYOut = minY;
    *maxYOut = maxY;
    int nextlevel = m_stack[m_stackSize - 1].m_level - 1;
    if (nextlevel >= m_shape->m_minLevel) {
        m_shape->getMinMax4(nextlevel, m_stack[m_stackSize - 1].m_x, m_stack[m_stackSize - 1].m_y, minYOut, maxYOut);
        hkVector4f permMin;
        hkVector4f permMax;
        switch (rotOffset) {
            case 1:
                permMin.setPermutation<hkVectorPermutation::YZWX>(*minYOut);
                permMax.setPermutation<hkVectorPermutation::YZWX>(*maxYOut);
                break;
            case 2:
                permMin.setPermutation<hkVectorPermutation::ZWXY>(*minYOut);
                permMax.setPermutation<hkVectorPermutation::ZWXY>(*maxYOut);
                break;
            case 3:
                permMin.setPermutation<hkVectorPermutation::WXYZ>(*minYOut);
                permMax.setPermutation<hkVectorPermutation::WXYZ>(*maxYOut);
                break;
            default:
                return;
        }
        *minYOut = permMin;
        *maxYOut = permMax;
    }
}

} // namespace
}   // namespace ns_QuadTreeWalker_0_1_calcNextMinMax
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414fa4b0
namespace ns_hknpHeightFieldShapeUtils_QuadCollector_collect4Heights {
class hknpHeightFieldShape
{
public:
    virtual void unk00();
    virtual void unk08_1414fa4b0();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unkA0();
    virtual void unkA8();
    virtual void unkB0();
    virtual void unkB8();
    virtual void unkC0();
    virtual void unkC8();
    virtual void unkD0();
    virtual void unkD8();
    virtual void unkE0();
    virtual void unkE8();
    virtual void get4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut) const;
};

namespace hknpHeightFieldShapeUtils {

template <int T>
struct HeightCacheT;

template <>
struct HeightCacheT<3>
{
    struct CacheEntry
    {
        int32_t x;
        int32_t z;
    };

    CacheEntry keys[8][8];
    hkVector4f heights[8][8];
    unsigned short shapeTags[8][8];
    unsigned char triangleFlips[8][8];

    bool get(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut)
    {
        int32_t xIndex = x & 7;
        int32_t zIndex = z & 7;

        if (keys[xIndex][zIndex].x != x || keys[xIndex][zIndex].z != z)
        {
            return false;
        }

        *heightOut = heights[xIndex][zIndex];
        *shapeTagOut = shapeTags[xIndex][zIndex];
        *triangleFlipOut = triangleFlips[xIndex][zIndex] != 0;
        return true;
    }

    void put(int x, int z, const hkVector4f& height, unsigned short tag, unsigned int flip)
    {
        int32_t xIndex = x & 7;
        int32_t zIndex = z & 7;

        keys[xIndex][zIndex].x = x;
        keys[xIndex][zIndex].z = z;
        heights[xIndex][zIndex] = height;
        shapeTags[xIndex][zIndex] = tag;
        triangleFlips[xIndex][zIndex] = flip != 0;
    }
};

template <class Shape, class Cache>
struct QuadCollector;

template <>
struct QuadCollector<hknpHeightFieldShape, HeightCacheT<3> >
{
    const hknpHeightFieldShape* m_obj;
    uint64_t unk08;
    HeightCacheT<3> m_cache;

    void collect4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut);
};

}

// src: PC_PDB_2019 0x1414fa4b0
void hknpHeightFieldShapeUtils::QuadCollector<hknpHeightFieldShape, hknpHeightFieldShapeUtils::HeightCacheT<3> >::collect4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut)
{
    if (!m_cache.get(x, z, heightOut, shapeTagOut, triangleFlipOut))
    {
        m_obj->get4Heights(x, z, heightOut, shapeTagOut, triangleFlipOut);
        m_cache.put(x, z, *heightOut, *shapeTagOut, *triangleFlipOut);
    }
}
}   // namespace ns_hknpHeightFieldShapeUtils_QuadCollector_collect4Heights

// @f4 0x1414fa890
namespace ns_QuadTreeWalker_0_1_evalTop {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

template <class T>
struct hknpSparseCompactMap
{
    hkUint32 m_secondaryKeyMask;
    hkUint32 m_sencondaryKeyBits;
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag,
                               hkUint32* triangleFlip) const = 0;
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
};

namespace hknpHeightFieldShapeUtils
{
struct NoCacheT;

// Member names inferred; offsets confirmed by the game's out-of-line gatherHeightsAndInfo.
template <class Shape, class Cache>
struct TriangleEvaluator
{
    const Shape* m_shape;
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkUint32 m_triangleFlip;

    void gatherHeightsAndInfo(int x, int z)
    {
        m_shape->getQuadInfoAt(x, z, &m_heights, &m_shapeTag, &m_triangleFlip);
    }
};
}

namespace
{
// Walker member names and enumerators are inferred from traversal.
enum ENodeEval { Skip, Descend, Leaf };

struct Node
{
    hkAabb m_aabb;
    int m_level;
    int m_x;
    int m_z;
};

template <int, int>
struct QuadTreeWalker
{
    Node m_stack[48]; // Fixed-capacity traversal stack.
    int m_stackSize;
    const hknpHeightFieldShape* m_shape;
    hkVector4f m_heights;
    hkUint16 m_shapeTag;
    hkUint32 m_triangleFlip;
    hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape,
        hknpHeightFieldShapeUtils::NoCacheT> m_evaluator;

    ENodeEval evalTop();
};

// src: PC_PDB_2019 0x1414fa890
template <>
ENodeEval QuadTreeWalker<0, 1>::evalTop()
{
    const Node& top = (m_stack + m_stackSize)[-1];
    if (top.m_level == 0)
    {
        if (top.m_x < m_shape->m_intSizeX && top.m_z < m_shape->m_intSizeZ)
        {
            m_evaluator.gatherHeightsAndInfo(top.m_x, top.m_z);
            m_heights = m_evaluator.m_heights;
            m_shapeTag = m_evaluator.m_shapeTag;
            m_triangleFlip = m_evaluator.m_triangleFlip;
            return Leaf;
        }
        return Skip;
    }
    return Descend;
}
}
}   // namespace ns_QuadTreeWalker_0_1_evalTop

// @f4 0x1414faa30
namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_expandOne {
class hkGeometry
{
public:
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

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
    Element& expandOne();
};

// src: PC_PDB_2019 0x1414faa30
template <>
hkGeometry::Triangle& hkArray<hkGeometry::Triangle, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkGeometry::Triangle));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkGeometry_Triangle_hkContainerHeapAllocator_expandOne

// @f4 0x1414faa80
namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_expandOne {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkVector4f
{
public:
    __m128 m_quad;
};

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
    Element& expandOne();
};

// src: PC_PDB_2019 0x1414faa80
template <>
hkVector4f& hkArray<hkVector4f, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkVector4f));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkVector4f_hkContainerHeapAllocator_expandOne

// @f4 0x1414faad0
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpHeightFieldShapeUtils_TriangleEvaluator_gatherHeightsAndInfo_hknpHeightFieldShape {
// Havok's HK_FORCE_INLINE is __forceinline on MSVC (hkBaseDefs.h 1.10.155-era Havok).
#define HK_FORCE_INLINE __forceinline

class hknpHeightFieldShape
{
public:
    virtual void dtr_hkBaseObject() = 0;                     // 0x00
    virtual void firstVirtualTableFunction() = 0;            // 0x08
    virtual void getClassType() = 0;                         // 0x10
    virtual void deleteThisReferencedObject() = 0;           // 0x18
    virtual void getType() = 0;                              // 0x20
    virtual void calcSize() = 0;                             // 0x28
    virtual void calcAabb() = 0;                             // 0x30
    virtual void getMutationSignals() = 0;                   // 0x38
    virtual void getNumberOfSupportVertices() = 0;           // 0x40
    virtual void getSupportVertices() = 0;                   // 0x48
    virtual void getSupportingVertex() = 0;                  // 0x50
    virtual void convertVertexIdsToVertices() = 0;           // 0x58
    virtual void getNumberOfFaces() = 0;                     // 0x60
    virtual void getFaceInfo() = 0;                          // 0x68
    virtual void getFaceVertices() = 0;                      // 0x70
    virtual void getSupportingFace() = 0;                    // 0x78
    virtual void calcMinAngleBetweenFaces() = 0;             // 0x80
    virtual void getSignedDistances() = 0;                   // 0x88
    virtual void getSignedDistanceContacts() = 0;            // 0x90
    virtual void createShapeKeyMask() = 0;                   // 0x98
    virtual void getShapeKeys() = 0;                         // 0xA0
    virtual void getLeafShapes() = 0;                        // 0xA8
    virtual void castRayImpl() = 0;                          // 0xB0
    virtual void queryPointImpl() = 0;                       // 0xB8
    virtual void queryAabbImpl() = 0;                        // 0xC0
    virtual void queryAabbImpl_2() = 0;                      // 0xC8
    virtual void selectLevelOfDetail() = 0;                  // 0xD0
    virtual void buildMassProperties() = 0;                  // 0xD8
    virtual void buildSurfaceGeometry() = 0;                 // 0xE0
    virtual void checkConsistency() = 0;                     // 0xE8
    // src: PDB 1.10.155
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut,
                               unsigned int* triangleFlipOut) = 0;  // 0xF0
};

namespace hknpHeightFieldShapeUtils
{

// src: PDB 1.10.155
template <int N>
struct HeightCacheT
{
    struct CacheElement
    {
        int m_x;
        int m_z;
    };

    CacheElement m_elements[8][8];
    hkVector4f m_heights[8][8];
    unsigned short m_shapeTags[8][8];
    hkBool m_triangleFlips[8][8];

    bool get(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut)
    {
        int ix = x & 7;
        int iz = z & 7;
        if (m_elements[ix][iz].m_x != x || m_elements[ix][iz].m_z != z)
            return false;
        heightOut->m_quad = m_heights[ix][iz].m_quad;
        *shapeTagOut = m_shapeTags[ix][iz];
        *triangleFlipOut = (bool)m_triangleFlips[ix][iz] ? 1u : 0u;
        return true;
    }

    void set(int x, int z, const hkVector4f* heights, unsigned short shapeTag, unsigned int triangleFlip)
    {
        int ix = x & 7;
        int iz = z & 7;
        m_elements[ix][iz].m_x = x;
        m_elements[ix][iz].m_z = z;
        m_heights[ix][iz].m_quad = heights->m_quad;
        m_shapeTags[ix][iz] = shapeTag;
        m_triangleFlips[ix][iz] = hkBool(triangleFlip != 0);
    }
};

// src: PDB 1.10.155
template <class SHAPE, class CACHE>
struct QuadCollector
{
    SHAPE* m_obj;
    CACHE m_cache;

    // src: PC_PDB_2019 0x1414fac00
    HK_FORCE_INLINE void collect4Heights(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut,
                                         unsigned int* triangleFlipOut)
    {
        if (!m_cache.get(x, z, heightOut, shapeTagOut, triangleFlipOut))
        {
            m_obj->getQuadInfoAt(x, z, heightOut, shapeTagOut, triangleFlipOut);
            m_cache.set(x, z, heightOut, *shapeTagOut, *triangleFlipOut);
        }
    }
};

// src: PDB 1.10.155
template <class SHAPE, class CACHE>
struct __declspec(align(16)) TriangleEvaluator : QuadCollector<SHAPE, CACHE>
{
    hkVector4f m_heights;
    unsigned short m_shapeTag;
    unsigned int m_triangleFlip;

    void gatherHeightsAndInfo(int x, int z);
};

// src: PC_PDB_2019 0x1414faad0
void TriangleEvaluator<hknpHeightFieldShape, HeightCacheT<3> >::gatherHeightsAndInfo(int x, int z)
{
    this->collect4Heights(x, z, &this->m_heights, &this->m_shapeTag, &this->m_triangleFlip);
}

}  // namespace hknpHeightFieldShapeUtils
}   // namespace ns_hknpHeightFieldShapeUtils_TriangleEvaluator_gatherHeightsAndInfo_hknpHeightFieldShape
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x1414fac00
namespace ns_hknpHeightFieldShapeUtils_TriangleEvaluator_gatherHeightsAndInfo_hknpHeightFieldShape_2 {
typedef void (*Callback6V)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void hknpHeightFieldShapeUtils_TriangleEvaluator_gatherHeightsAndInfo(uint64_t *argument1,uint64_t argument2,uint64_t argument3)
{
  ((Callback6V)(*(uint64_t *)(*(int64_t *)*argument1 + 0xf0)))((uint64_t)((int64_t *)*argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument1 + 2), (uint64_t)(argument1 + 4), (uint64_t)((int64_t)argument1 + 0x24));
  return;
}
}   // namespace ns_hknpHeightFieldShapeUtils_TriangleEvaluator_gatherHeightsAndInfo_hknpHeightFieldShape_2

// @f4 0x1414fac40
namespace ns_hknpHeightFieldShapeUtils_HeightCacheT_3_get {
struct __declspec(align(16)) Vec4
{
    __m128 m_quad;
};

struct __declspec(align(16)) HeightCache
{
    struct Key
    {
        int m_iKey0;
        int m_iKey1;
    };

    Key m_keys[8][8];               // 0x000
    Vec4 m_values[8][8];            // 0x200
    unsigned short m_words[8][8];   // 0x600
    unsigned char m_flags[8][8];    // 0x680
};

// src: PC_PDB_2019 0x1414fac40
bool hknpHeightFieldShapeUtils_HeightCacheT_3_get(HeightCache* apCache, int aiKey0, int aiKey1, Vec4& arValue,
                   unsigned short& arusWord, int& aiFlag)
{
    int iRow = aiKey0 & 7;
    int iCol = aiKey1 & 7;

    if (apCache->m_keys[iRow][iCol].m_iKey0 != aiKey0 || apCache->m_keys[iRow][iCol].m_iKey1 != aiKey1)
        return false;

    arValue.m_quad = _mm_load_ps((const float*)&apCache->m_values[iRow][iCol]);
    arusWord = apCache->m_words[iRow][iCol];
    aiFlag = apCache->m_flags[iRow][iCol] != 0;
    return true;
}
}   // namespace ns_hknpHeightFieldShapeUtils_HeightCacheT_3_get

// @f4 0x1414fdb00
namespace ns_hkcdIntersectRayBundleAabb {
struct hkcdRay  // src: PC_PDB_2019 0x1414fdb00
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

extern const hkVector4f g_vectorfConstants_2_m128_f32_0;

// src: PC_PDB_2019 0x1414fdb00
int hkcdIntersectRayBundleAabb(const hkcdRay& ray, const hkAabb& aabb0, const hkAabb& aabb1,
    const hkAabb& aabb2, const hkAabb& aabb3, const hkSimdFloat32& earlyOutHitFraction)
{
    hkVector4f dFarTemp0, dFarTemp1, dFarTemp2, dFarTemp3, dNearTemp0, dNearTemp1, dNearTemp2, dNearTemp3;
    hkVector4f dFar0, dFar1, dFar2, dFar3, dNear0, dNear1, dNear2, dNear3;

    dNearTemp0.setSub(aabb0.m_min, ray.m_origin);
    dNearTemp0.mul(ray.m_invDirection);
    dFarTemp0.setSub(aabb0.m_max, ray.m_origin);
    dFarTemp0.mul(ray.m_invDirection);

    dNearTemp1.setSub(aabb1.m_min, ray.m_origin);
    dNearTemp1.mul(ray.m_invDirection);
    dFarTemp1.setSub(aabb1.m_max, ray.m_origin);
    dFarTemp1.mul(ray.m_invDirection);

    dNearTemp2.setSub(aabb2.m_min, ray.m_origin);
    dNearTemp2.mul(ray.m_invDirection);
    dFarTemp2.setSub(aabb2.m_max, ray.m_origin);
    dFarTemp2.mul(ray.m_invDirection);

    dNearTemp3.setSub(aabb3.m_min, ray.m_origin);
    dNearTemp3.mul(ray.m_invDirection);
    dFarTemp3.setSub(aabb3.m_max, ray.m_origin);
    dFarTemp3.mul(ray.m_invDirection);


    dNear0.setMin(dNearTemp0, dFarTemp0);
    dFar0.setMax(dNearTemp0, dFarTemp0);
    dNear1.setMin(dNearTemp1, dFarTemp1);
    dFar1.setMax(dNearTemp1, dFarTemp1);
    dNear2.setMin(dNearTemp2, dFarTemp2);
    dFar2.setMax(dNearTemp2, dFarTemp2);
    dNear3.setMin(dNearTemp3, dFarTemp3);
    dFar3.setMax(dNearTemp3, dFarTemp3);

    hkVector4f hitFraction;
    hitFraction.setAll(earlyOutHitFraction);

    hkVector4Util::transpose(dNear0, dNear1, dNear2, dNear3);

    hkVector4Util::transpose(dFar0, dFar1, dFar2, dFar3);

    dNear0.setMax(dNear0, dNear1);
    dNear2.setMax(dNear2, g_vectorfConstants_2_m128_f32_0);
    dNear0.setMax(dNear0, dNear2);

    dFar0.setMin(dFar0, dFar1);
    dFar2.setMin(dFar2, hitFraction);
    dFar0.setMin(dFar0, dFar2);

    return dNear0.lessEqual(dFar0).getMask();
}
}   // namespace ns_hkcdIntersectRayBundleAabb

// @f4 0x1414fdcf0
namespace ns_hkString_memSet16 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/String/hkString.h and hkString.inl,
// Common/Base/Math/Types/Sse/hkSseMathTypes.h

typedef __m128 hkQuadFloat32;

namespace hkString
{
    // src: PC_PDB_2019 0x1414fdcf0
    void memSet16(void* dst, const void* value, int numQuads);
}

// src: PC_PDB_2019 0x1414fdcf0 (function name)
void hkString::memSet16(void* dst, const void* value, int numQuads)
{
    const hkQuadFloat32* valueQuad = reinterpret_cast<const hkQuadFloat32*>(value);
    hkQuadFloat32* dstQuad = reinterpret_cast<hkQuadFloat32*>(dst);
    {
        hkQuadFloat32 v = *(valueQuad);
        for (int i = numQuads - 1; i >= 0; i--)
        {
            *(dstQuad++) = v;
        }
    }
}
}   // namespace ns_hkString_memSet16

// @f4 0x1414fdda0
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1414fdda0
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<unsigned int, hkContainerHeapAllocator>::pushBack(unsigned int const& e);
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_pushBack

// @f4 0x1414fddf0
namespace ns_hknpHeightFieldShapeUtils_HeightCacheT_3_put {
// Record one sample of a height field into the shape's lookup cache. The cache is indexed by the
// low three bits of each grid coordinate, so samples that fall outside the cached window share a
// slot with the window entry they map onto. The element stores the raw grid coordinates it was
// written under, which lets a lookup tell a genuine hit from a wrap-around collision. The height
// is taken from the wider row of the height array, offset by four columns from the element row.
// The shape tag and the triangle-flip flag travel with the sample so a lookup can rebuild the
// triangle orientation without consulting the shape.
// src: PC_PDB_2019 0x1414fddf0

class hkVector4f {
public:
    __m128 m_quad;

    hkVector4f& operator=(const hkVector4f& arOther) {
        m_quad = arOther.m_quad;
        return *this;
    }
};

class hkBool {
public:
    char m_bool;
};

class hknpHeightFieldShapeUtils {
public:
    struct CacheElement {
        int m_x;
        int m_z;
    };

    template<int tShapeTag>
    struct HeightCacheT {
        CacheElement m_elements[8][8];
        hkVector4f m_heights[8][8];
        unsigned short m_shapeTags[8][8];
        hkBool m_triangleFlips[8][8];
    };
};

extern "C" void hknpHeightFieldShapeUtils_HeightCacheT_3_put(hknpHeightFieldShapeUtils::HeightCacheT<2>* pCache, int x, int z, const hkVector4f& arHeight, unsigned short shapeTag, unsigned int triangleFlip) {
    const int iX = x & 7;
    const int iZ = z & 7;

    pCache->m_elements[iX][iZ].m_x = x;
    pCache->m_elements[iX][iZ].m_z = z;
    pCache->m_heights[iX][iZ] = arHeight;
    pCache->m_shapeTags[iX][iZ] = shapeTag;
    pCache->m_triangleFlips[iX][iZ].m_bool = (triangleFlip != 0);
}
}   // namespace ns_hknpHeightFieldShapeUtils_HeightCacheT_3_put

// @f4 0x1414fdf90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpMinMaxQuadTree_setMinMax {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// Layout header for hknpMinMaxQuadTree::setMinMax (0x1414fdf90, 419 bytes). Inline this text into the source; keep the shared include.
//
// decorated:  ?setMinMax@hknpMinMaxQuadTree@@QEAAXHHAEBVhkSimdFloat32@@0@Z
// signature:  public: void __cdecl hknpMinMaxQuadTree::setMinMax(int,int,class hkSimdFloat32 const &,class hkSimdFloat32 const &)
// params:     int x, int z, hkSimdFloat32 const & min, hkSimdFloat32 const & max
// locals:     coarseLevel, invMultiplier, floatMin, index, floatMax  (names only: the PDB facts carry no local types)
// inlined:    storeSaturateUint16, operator+, operator*, operator-, getComponent, fromFloat, operator[]
// lines:      35 statement groups from the dev PDB line table (1.10.155 rva 0x14fdf80, relocations only)
//   +0x00..+0x09 hknpminmaxquadtree.inl:76  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x0a..+0x11 hknpminmaxquadtree.inl:85  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x12..+0x16 hknpminmaxquadtree.inl:82  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x17..+0x1e hknpminmaxquadtree.inl:78  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x1f..+0x27 hknpminmaxquadtree.inl:80  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x28..+0x2b hknpminmaxquadtree.inl:85  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x2c..+0x2f hknpminmaxquadtree.inl:82  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x30..+0x31 hknpminmaxquadtree.inl:77  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x32..+0x35 hknpminmaxquadtree.inl:92  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x36..+0x38 hknpminmaxquadtree.inl:85  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x39..+0x3a hknpminmaxquadtree.inl:77  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x3b..+0x44 hknpminmaxquadtree.inl:85  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x45..+0x4b hknpminmaxquadtree.inl:80  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x4c..+0x57 hknpminmaxquadtree.inl:92  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x58..+0x5a hknpminmaxquadtree.inl:86  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x5b..+0x5c hknpminmaxquadtree.inl:80  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x5d..+0x61 hknpminmaxquadtree.inl:89  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x62..+0x68 hknpminmaxquadtree.inl:86  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x69..+0x6b hknpminmaxquadtree.inl:80  1 ins  INLINED from hknpminmaxquadtree.inl
//   +0x6c..+0x74 hknpminmaxquadtree.inl:86  2 ins  INLINED from hknpminmaxquadtree.inl
//   +0x75..+0x84 hknpminmaxquadtree.inl:89  4 ins  INLINED from hknpminmaxquadtree.inl
//   +0x85..+0x96 hknpminmaxquadtree.inl:90  4 ins  INLINED from hknpminmaxquadtree.inl
//   +0x97..+0xb2 hknpminmaxquadtree.inl:92  8 ins  INLINED from hknpminmaxquadtree.inl
//   +0xb3..+0xc9 hknpminmaxquadtree.inl:106  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0xca..+0xe6 hknpminmaxquadtree.inl:107  7 ins  INLINED from hknpminmaxquadtree.inl
//   +0xe7..+0xf1 hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0xf2..+0x10b hknpminmaxquadtree.inl:102  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x10c..+0x121 hknpminmaxquadtree.inl:103  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x122..+0x12c hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x12d..+0x144 hknpminmaxquadtree.inl:98  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x145..+0x15a hknpminmaxquadtree.inl:99  6 ins  INLINED from hknpminmaxquadtree.inl
//   +0x15b..+0x165 hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   +0x166..+0x17b hknpminmaxquadtree.inl:94  5 ins  INLINED from hknpminmaxquadtree.inl
//   +0x17c..+0x197 hknpminmaxquadtree.inl:95  7 ins  INLINED from hknpminmaxquadtree.inl
//   +0x198..+0x1a2 hknpminmaxquadtree.inl:110  3 ins  INLINED from hknpminmaxquadtree.inl
//   statement order: 76 85 82 78 80 85 82 77 92 85 77 85 80 92 86 80 89 86 80 86 89 90 92 106 107 110 102 103 110 98 99 110 94 95 110
// NOTE:       hkArray growth: the prelude's pushBack/reserve name hkContainerHeapAllocator::s_alloc (game: hkContainerHeapAllocator_s_alloc). On 2026-11-28
//             the checker showed that lea as an unnamed [rip] row with s_alloc, with extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc
//             and with a byte-array cast alike (one row each time); pushBack and an explicit _reserveMore + pushBackUnchecked gave the same code.
//             Index with a[(int)i] (operator[]), not a.begin()[i]: on 141755c00 begin() moved the address math (5 rows -> 15).
// object:     hknpHeightFieldShape.obj  (module hknpHeightFieldShape.obj, compiler 17.0.61219.0, build_diff relocations only, tier high)
// source:     Havok/Physics/Internal/Collide/Shape/Composite/HeightField/hknpHeightFieldShape.cpp
// flags:      -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// NOTE:       this unit is /fp:fast WITHOUT /EHsc (no C++ exception handling): check with those flags
// defines:    _WINDOWS WIN32 _WIN32 NDEBUG _LIB _ALLOW_ITERATOR_DEBUG_LEVEL_MISMATCH HK_PHYSICS_BUILD HK_DISABLE_MATH_CONSTRUCTORS HK_DISABLE_OLD_VECTOR4_INTERFACE HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION _UNICODE UNICODE
// class hdr:  havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h:21
// types:      2 defined here, 0 forward-declared, 0 enums
// Every field below is at its PDB offset; the checks at the end generate no code.

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hknpMinMaxQuadTree;
// havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h:21  (size 0x30)
struct hknpMinMaxQuadTree
{
    struct MinMaxLevel;
    // havok/source/physics/physics/collide/shape/composite/heightfield/hknpminmaxquadtree.h:26  (size 0x18)
    struct MinMaxLevel
    {
        hkArray<unsigned int,hkContainerHeapAllocator> m_minMaxData;   // 0x0
        unsigned short m_xRes;   // 0x10
        unsigned short m_zRes;   // 0x12
    };
    void setMinMax(int x, int z, hkSimdFloat32 const & min, hkSimdFloat32 const & max);   // the target
    hkArray<hknpMinMaxQuadTree::MinMaxLevel,hkContainerHeapAllocator> m_coarseTreeData;   // 0x0
    hkVector4f m_offset;   // 0x10
    float m_multiplier;   // 0x20
    float m_invMultiplier;   // 0x24
};

// Layout checks (PDB size and field offsets): a wrong layout fails to compile; no code is generated.
typedef hknpMinMaxQuadTree hkl_t0;
typedef char hkl_size0[sizeof(hkl_t0) == 48 ? 1 : -1];
typedef char hkl_off0_m_coarseTreeData[offsetof(hkl_t0, m_coarseTreeData) == 0 ? 1 : -1];
typedef char hkl_off0_m_offset[offsetof(hkl_t0, m_offset) == 16 ? 1 : -1];
typedef char hkl_off0_m_multiplier[offsetof(hkl_t0, m_multiplier) == 32 ? 1 : -1];
typedef char hkl_off0_m_invMultiplier[offsetof(hkl_t0, m_invMultiplier) == 36 ? 1 : -1];
typedef hknpMinMaxQuadTree::MinMaxLevel hkl_t1;
typedef char hkl_size1[sizeof(hkl_t1) == 24 ? 1 : -1];
typedef char hkl_off1_m_minMaxData[offsetof(hkl_t1, m_minMaxData) == 0 ? 1 : -1];
typedef char hkl_off1_m_xRes[offsetof(hkl_t1, m_xRes) == 16 ? 1 : -1];
typedef char hkl_off1_m_zRes[offsetof(hkl_t1, m_zRes) == 18 ? 1 : -1];
void hknpMinMaxQuadTree::setMinMax(int x, int z, hkSimdFloat32 const & min, hkSimdFloat32 const & max)
{
	hknpMinMaxQuadTree::MinMaxLevel& coarseLevel = m_coarseTreeData[0];
	const int index = (coarseLevel.m_zRes * (x / 2) + (z / 2)) * 4;
	hkSimdFloat32 invMultiplier = hkSimdFloat32::fromFloat(m_invMultiplier);
	hkSimdFloat32 offset = m_offset.getComponent<0>();
	hkSimdFloat32 floatMin = (min - offset) * invMultiplier - hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkSimdFloat32 floatMax = (max - offset) * invMultiplier + hkSimdFloat32::getConstant<HK_QUADREAL_1>();
	hkUint16 vmin;
	hkUint16 vmax;
	floatMin.storeSaturateUint16(&vmin);
	floatMax.storeSaturateUint16(&vmax);
	switch ((x & 1) + (z & 1) * 2)
	{
	case 0:
		coarseLevel.m_minMaxData[index + 0] = (coarseLevel.m_minMaxData[index + 0] & 0xffff0000u) | vmin;
		coarseLevel.m_minMaxData[index + 2] = (coarseLevel.m_minMaxData[index + 2] & 0xffff0000u) | vmax;
		break;
	case 1:
		coarseLevel.m_minMaxData[index + 0] = ((unsigned int)vmin << 16) | (coarseLevel.m_minMaxData[index + 0] & 0xffffu);
		coarseLevel.m_minMaxData[index + 2] = ((unsigned int)vmax << 16) | (coarseLevel.m_minMaxData[index + 2] & 0xffffu);
		break;
	case 2:
		coarseLevel.m_minMaxData[index + 1] = ((unsigned int)vmin << 16) | (coarseLevel.m_minMaxData[index + 1] & 0xffffu);
		coarseLevel.m_minMaxData[index + 3] = ((unsigned int)vmax << 16) | (coarseLevel.m_minMaxData[index + 3] & 0xffffu);
		break;
	case 3:
		coarseLevel.m_minMaxData[index + 1] = (coarseLevel.m_minMaxData[index + 1] & 0xffff0000u) | vmin;
		coarseLevel.m_minMaxData[index + 3] = (coarseLevel.m_minMaxData[index + 3] & 0xffff0000u) | vmax;
		break;
	}
}
}   // namespace ns_hknpMinMaxQuadTree_setMinMax
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
