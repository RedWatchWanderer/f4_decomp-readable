// Functions of Havok/physics/internal/collide/shape/composite/heightfield/hknpHeightFieldShape in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414e3b20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHeightFieldShape_ctor_hknpHeightFieldShapeCinfo {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpCompositeShape
{
public:
    hknpCompositeShape();
    virtual ~hknpCompositeShape();

protected:
    enum ShapeFlags { HEIGHT_FIELD_FLAGS = 0x208 };

    char m_referenceData[8];
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    char m_compositeData[0x4c];
};

class hknpHeightFieldShapeCinfo
{
public:
    hkUint8 m_dispatchType;
    hkVector4f m_scale;
    int m_xRes;
    int m_zRes;
    int m_minMaxTreeCoarseness;
    float m_minHeight;
    float m_maxHeight;
};

class hknpMinMaxQuadTree
{
    struct Level;
    hkArrayBase<Level> m_levels;
    char m_treeData[0x20];
};

class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    hknpHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo);

private:
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
    int m_numBitsZ;
    hknpMinMaxQuadTree m_minMaxTree;
    int m_minMaxTreeCoarseness;
    hkBool m_includeShapeKeyInSdfContacts;
};

// src: PC_PDB_2019 0x1414e3b20
hknpHeightFieldShape::hknpHeightFieldShape(const hknpHeightFieldShapeCinfo& cinfo)
{
    m_flags |= HEIGHT_FIELD_FLAGS;
    m_dispatchType = cinfo.m_dispatchType;
    m_intSizeX = cinfo.m_xRes - 1;
    m_intSizeZ = cinfo.m_zRes - 1;
    m_intToFloatScale = cinfo.m_scale;
    m_floatToIntScale.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(m_intToFloatScale);

    m_numBitsX = 32 - hkMath::countLeadingZeros(m_intSizeX);
    m_numBitsZ = 32 - hkMath::countLeadingZeros(m_intSizeZ);
    m_numShapeKeyBits = static_cast<hkUint8>(m_numBitsZ + 1 + m_numBitsX);

    m_aabb.m_min.set(0.0f, cinfo.m_minHeight, 0.0f, 0.0f);
    m_aabb.m_max.set(static_cast<float>(m_intSizeX), cinfo.m_maxHeight,
                    static_cast<float>(m_intSizeZ), 0.0f);
    m_aabb.m_min.mul(m_intToFloatScale);
    m_aabb.m_max.mul(m_intToFloatScale);
    m_minMaxTreeCoarseness = cinfo.m_minMaxTreeCoarseness;
    m_includeShapeKeyInSdfContacts = false;
}
}   // namespace ns_hknpHeightFieldShape_ctor_hknpHeightFieldShapeCinfo
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414e4390
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHeightFieldShape_getLeafShapes {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpShape;
class hknpShapeSignals;
class hknpShapeProperties;
class hknpTriangleShape;
struct hknpSolverInfo;
class hkcdVertex;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpCollisionQueryCollector;
struct hknpRayCastQuery;
struct hknpAabbQuery;
struct hknpShapeQueryInfo;
struct hknpQueryFilterData;
struct hkGeometry;
struct hkDiagonalizedMassProperties;
template <typename T> class hkBlockStream { public: class Writer; };
namespace hkcdGsk { struct Cache; }


struct hknpShapeType { enum Enum : int; };

class hknpShape : public hkReferencedObject
{
public:
    struct GetShapeKeysConfig;
    struct SdfQuery;
    struct SdfContactPoint;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(const hkVector4f&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(const hkUint8*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex*) const;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const hkcdGsk::Cache*,
                                  bool, hkUint32, hkVector4f&, int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(const SdfQuery&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(const hknpCdBody&, float, int, hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(hkUint32*, int, hkUint32, const GetShapeKeysConfig&) const;
    virtual int getLeafShapes(const hkUint32*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(hknpCollisionQueryContext*, const hknpRayCastQuery&, const hknpQueryFilterData&,
                             const hknpShapeQueryInfo&, hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(hknpCollisionQueryContext*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hkArray<hkUint32>*, hkAabb*) const;
    virtual void queryAabbImpl(hknpCollisionQueryContext*, const hknpAabbQuery&, const hknpShapeQueryInfo&,
                               const hknpQueryFilterData&, const hknpShapeQueryInfo&, hknpCollisionQueryCollector*, hkAabb*) const;
    virtual int selectLevelOfDetail(const hknpSolverInfo&, const hknpCdBody&, int) const;
    virtual void buildMassProperties(const MassConfig&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(const BuildSurfaceGeometryConfig&, hkGeometry*) const;
    virtual void checkConsistency() const;

protected:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hknpShapeProperties* m_properties;
};


template <typename T>
struct hknpSparseCompactMap
{
    hkArray<hkUint16> m_primaryKeyToIndex;
    hkArray<T> m_values;
    int m_numSecondaryKeyBits;
};

class hknpCompositeShape : public hknpShape
{
    hknpSparseCompactMap<hkUint16> m_edgeWeldingMap;
    hkUint32 m_shapeTagCodecInfo;
};


class hknpHeightFieldShape : public hknpCompositeShape
{
public:
    virtual int getLeafShapes(const hkUint32* keys, int numKeys, hknpShapeCollector* collector) const;
    virtual void getQuadInfoAt(int x, int z, hkVector4f* heights, hkUint16* shapeTag, hkUint32* diagonal) const;

private:
    hkAabb m_aabb;
    hkVector4f m_floatToIntScale;
    hkVector4f m_intToFloatScale;
    int m_intSizeX;
    int m_intSizeZ;
    int m_numBitsX;
};


struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_numBits;
};

struct hknpShapeTagPathEntry
{
    hkUint16 m_shapeTag;
    const hknpShape* m_parentShape;
    const hknpShape* m_shape;
    hkUint32 m_shapeKey;
};

template <typename T, int Capacity>
struct hkFixedInplaceArray
{
    T m_data[Capacity];
    int m_size;
};


struct hknpShapeCollector
{
    enum
    {
        HAS_SCALE = 8,
        HAS_TRIANGLES = 16,
        TRIANGLE_SHAPE_FLAGS = 0x9c3,
        MAX_TRIANGLES = 10,
        VERTICES_PER_TRIANGLE = 4
    };

    hkTransformf m_transformOut;
    hkVector4f m_scaleOut;
    hkUint32 m_flags;
    const hknpShape* m_shapeOut;
    hkUint16 m_shapeTagOut;
    hknpTriangleShape* m_triangleShapePrototype;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_parentShapeKeyPath;
    hkFixedInplaceArray<hknpShapeTagPathEntry, 8> m_shapeTagPath;
    hkVector4f m_vertices[MAX_TRIANGLES * VERTICES_PER_TRIANGLE];
    hkUint16 m_shapeTags[MAX_TRIANGLES];
    hkUint16 m_trianglesFlags[MAX_TRIANGLES];
    float m_convexRadius;
};

namespace hknpHeightFieldShapeUtils
{

    struct NoCacheT {};

    template <typename Shape, typename Cache>
    struct TriangleEvaluator
    {
        const Shape* m_shape;
        hkVector4f m_heights;
        hkUint16 m_shapeTag;
        hkUint32 m_diagonal;

        explicit TriangleEvaluator(const Shape* shape) : m_shape(shape) {}

        void gatherHeightsAndInfo(int x, int z)
        {
            m_shape->getQuadInfoAt(x, z, &m_heights, &m_shapeTag, &m_diagonal);
        }
    };
}


int hknpHeightFieldShape::getLeafShapes(const hkUint32* keys, int numKeys, hknpShapeCollector* collector) const
{
    collector->m_flags &= ~hknpShapeCollector::HAS_SCALE;
    collector->m_flags |= hknpShapeCollector::HAS_TRIANGLES;

    hkUint32 primitiveKey = *keys;
    const hkVector4f scale = collector->m_scaleOut;
    collector->m_scaleOut = hkVector4f::getConstant<HK_QUADREAL_1>();
    hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape, hknpHeightFieldShapeUtils::NoCacheT> evaluator(this);
    collector->m_parentShape = this;
    int numKeysProcessed = 0;
    const int maxKeys = hkMath::min2(numKeys, int(hknpShapeCollector::MAX_TRIANGLES));

    float* __restrict pConvex = &collector->m_convexRadius;
    *pConvex = 0.0f;
    primitiveKey >>= static_cast<hkUint8>(32 - m_numShapeKeyBits);
    for (;;)
    {
        const int x = (primitiveKey >> 1) & ((1u << m_numBitsX) - 1);
        int triangle = primitiveKey & 1;
        const int z = primitiveKey >> (m_numBitsX + 1);
        evaluator.gatherHeightsAndInfo(x, z);

        hkIntVector grid;
        grid.set(x, 0, z, 0);
        hkVector4f coord;
        grid.convertU32ToF32(coord);


        hkVector4f corn01, corn10, corn00, corn11;
        corn01.setAdd(coord, hkVector4f::getConstant<HK_QUADREAL_0010>());
        corn10.setAdd(coord, hkVector4f::getConstant<HK_QUADREAL_1000>());
        corn00 = coord;
        corn11.setAdd(coord, hkVector4f::getConstant<HK_QUADREAL_1010>());
        corn00.setComponent<1>(evaluator.m_heights.getComponent<0>());
        corn10.setComponent<1>(evaluator.m_heights.getComponent<1>());
        corn01.setComponent<1>(evaluator.m_heights.getComponent<2>());
        corn11.setComponent<1>(evaluator.m_heights.getComponent<3>());

        const hkVector4f intToFloatScale = m_intToFloatScale;

        do
        {
            hkVector4f v0, v2, v1;
            if (triangle == 0)
            {
                v0 = corn00;
                v2 = corn01;
                v1 = evaluator.m_diagonal ? corn11 : corn10;
            }
            else
            {
                v0 = corn11;
                v2 = corn10;
                v1 = evaluator.m_diagonal ? corn00 : corn01;
            }

            hkVector4f* __restrict vertices = &collector->m_vertices[hknpShapeCollector::VERTICES_PER_TRIANGLE * numKeysProcessed];
            v0.mul(intToFloatScale);
            v2.mul(intToFloatScale);
            v1.mul(intToFloatScale);
            v0.mul(scale);
            v2.mul(scale);
            v1.mul(scale);
            collector->m_trianglesFlags[numKeysProcessed] = hknpShapeCollector::TRIANGLE_SHAPE_FLAGS;
            collector->m_shapeTags[numKeysProcessed] = evaluator.m_shapeTag;
            vertices[0] = v0;
            vertices[1] = v2;
            vertices[2] = v1;

            ++numKeysProcessed;
            if (numKeysProcessed == maxKeys)
                return numKeysProcessed;

            const hkUint32 nextKeyShifted = keys[numKeysProcessed] >> static_cast<hkUint8>(32 - m_numShapeKeyBits);
            const bool nextKeySameQuad = ((nextKeyShifted ^ primitiveKey) & ~1u) == 0;
            primitiveKey = nextKeyShifted;
            if (!nextKeySameQuad)
                break;

            triangle = 1;
        } while (true);
    }
}
}   // namespace ns_hknpHeightFieldShape_getLeafShapes
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414e7880
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHeightFieldShapeUtils_descendQuadTreeWithRay {
// src: rebuilt from the listing, PDB line map and PDB layouts (hknpheightfieldshapeutils.inl is not in the SDK tree); aabb.getCenter follows Havok 2014 SDK Common/Base/Types/Geometry/Aabb/hkAabb.inl:125-129; the inlined bundle ray/AABB test follows Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:124-170
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkcdRay
{
	hkVector4f m_origin;   // 0x0
	hkVector4f m_direction;   // 0x10
	hkVector4f m_invDirection;   // 0x20
};

namespace hknpHeightFieldShapeUtils {
struct QuadTreeWalkerStackElement
{
	hkAabb m_aabb;   // 0x0
	int m_level;   // 0x20
	int m_x;   // 0x24
	int m_z;   // 0x28
	float m_minSquaredDist;   // 0x2c
};

void descendQuadTreeWithRay(QuadTreeWalkerStackElement* stack, int* stackSize, const hkAabb& aabb, const hkVector4f& minY, const hkVector4f& maxY, int x, int z, int nextlevel, const hkcdRay& ray, int rotOffset, const hkSimdFloat32& earlyOutHitFraction, const hkVector4fComparison& mask0, const hkVector4fComparison& mask1, const hkVector4fComparison& mask2, const hkVector4fComparison& mask3)
{
	(*stackSize)--;

	hkVector4f center;
	aabb.getCenter(center);

	hkAabb aabb0;
	aabb0.m_min.setSelect(mask0, center, aabb.m_min);
	aabb0.m_max.setSelect(mask0, aabb.m_max, center);
	aabb0.m_min.setComponent<1>(minY.getComponent<0>());
	aabb0.m_max.setComponent<1>(maxY.getComponent<0>());

	hkAabb aabb1;
	aabb1.m_min.setSelect(mask1, center, aabb.m_min);
	aabb1.m_max.setSelect(mask1, aabb.m_max, center);
	aabb1.m_min.setComponent<1>(minY.getComponent<1>());
	aabb1.m_max.setComponent<1>(maxY.getComponent<1>());

	hkAabb aabb2;
	aabb2.m_min.setSelect(mask2, center, aabb.m_min);
	aabb2.m_max.setSelect(mask2, aabb.m_max, center);
	aabb2.m_min.setComponent<1>(minY.getComponent<2>());
	aabb2.m_max.setComponent<1>(maxY.getComponent<2>());

	hkAabb aabb3;
	aabb3.m_min.setSelect(mask3, center, aabb.m_min);
	aabb3.m_max.setSelect(mask3, aabb.m_max, center);
	aabb3.m_min.setComponent<1>(minY.getComponent<3>());
	aabb3.m_max.setComponent<1>(maxY.getComponent<3>());

	int hits;
	{
		// hkcdIntersectRayBundleAabb(ray, aabb0, aabb1, aabb2, aabb3, earlyOutHitFraction)
		hkVector4f dNearTemp0, dNearTemp1, dNearTemp2, dNearTemp3;
		hkVector4f dFarTemp0, dFarTemp1, dFarTemp2, dFarTemp3;

		dNearTemp0.setSub(aabb0.m_min, ray.m_origin);
		dFarTemp0.setSub(aabb0.m_max, ray.m_origin);
		dNearTemp1.setSub(aabb1.m_min, ray.m_origin);
		dFarTemp1.setSub(aabb1.m_max, ray.m_origin);
		dNearTemp2.setSub(aabb2.m_min, ray.m_origin);
		dFarTemp2.setSub(aabb2.m_max, ray.m_origin);
		dNearTemp3.setSub(aabb3.m_min, ray.m_origin);
		dFarTemp3.setSub(aabb3.m_max, ray.m_origin);

		dNearTemp0.mul(ray.m_invDirection);
		dFarTemp0.mul(ray.m_invDirection);
		dNearTemp1.mul(ray.m_invDirection);
		dFarTemp1.mul(ray.m_invDirection);
		dNearTemp2.mul(ray.m_invDirection);
		dFarTemp2.mul(ray.m_invDirection);
		dNearTemp3.mul(ray.m_invDirection);
		dFarTemp3.mul(ray.m_invDirection);

		hkVector4f dNear0; dNear0.setMin(dNearTemp0, dFarTemp0);
		hkVector4f dFar0;  dFar0.setMax(dNearTemp0, dFarTemp0);
		hkVector4f dNear1; dNear1.setMin(dNearTemp1, dFarTemp1);
		hkVector4f dFar1;  dFar1.setMax(dNearTemp1, dFarTemp1);
		hkVector4f dNear2; dNear2.setMin(dNearTemp2, dFarTemp2);
		hkVector4f dFar2;  dFar2.setMax(dNearTemp2, dFarTemp2);
		hkVector4f dNear3; dNear3.setMin(dNearTemp3, dFarTemp3);
		hkVector4f dFar3;  dFar3.setMax(dNearTemp3, dFarTemp3);

		_MM_TRANSPOSE4_PS(dNear0.m_quad, dNear1.m_quad, dNear2.m_quad, dNear3.m_quad);
		_MM_TRANSPOSE4_PS(dFar0.m_quad, dFar1.m_quad, dFar2.m_quad, dFar3.m_quad);

		hkVector4f fraction; fraction.setAll(earlyOutHitFraction);

		dNear0.setMax(dNear0, dNear1);
		dNear2.setMax(dNear2, hkVector4f::getZero());

		dFar0.setMin(dFar0, dFar1);
		dFar2.setMin(dFar2, fraction);

		dNear0.setMax(dNear0, dNear2);
		dFar0.setMin(dFar0, dFar2);

		hkVector4fComparison nearLtFar = dNear0.lessEqual(dFar0);
		hits = nearLtFar.getMask();
	}

	if (hits & 4)
	{
		QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
		newElement.m_level = nextlevel;
		newElement.m_x = x * 2 + (((rotOffset - 1) >> 1) & 1);
		newElement.m_z = z * 2 + (((rotOffset - 2) >> 1) & 1);
		newElement.m_aabb = aabb2;
	}
	if (hits & 2)
	{
		QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
		newElement.m_level = nextlevel;
		newElement.m_x = x * 2 + (((rotOffset - 2) >> 1) & 1);
		newElement.m_z = z * 2 + (((rotOffset + 1) >> 1) & 1);
		newElement.m_aabb = aabb1;
	}
	else if (hits & 8)
	{
		QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
		newElement.m_level = nextlevel;
		newElement.m_x = x * 2 + ((rotOffset >> 1) & 1);
		newElement.m_z = z * 2 + (((rotOffset - 1) >> 1) & 1);
		newElement.m_aabb = aabb3;
	}
	if (hits & 1)
	{
		QuadTreeWalkerStackElement& newElement = stack[(*stackSize)++];
		newElement.m_level = nextlevel;
		newElement.m_x = x * 2 + (((rotOffset + 1) >> 1) & 1);
		newElement.m_z = z * 2 + ((rotOffset >> 1) & 1);
		newElement.m_aabb = aabb0;
	}
}
}
}   // namespace ns_hknpHeightFieldShapeUtils_descendQuadTreeWithRay
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414e8170
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHeightFieldShapeUtils_rayTriangleQuadCheckHelper {
// src: rebuilt from the listing, PDB line map and PDB layouts (hknpheightfieldshapeutils.inl is not in the SDK tree); the inlined ray/AABB test follows Havok 2014 SDK Geometry/Internal/Algorithms/Intersect/hkcdIntersectRayAabb.inl:14-32 and :59-75
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkcdRayCastResult
{
	enum Enum { NO_HIT = 0, BACK_FACE_HIT = 1 << 0, FRONT_FACE_HIT = 1 << 1, INSIDE_HIT = 1 << 2 };   // src: Havok 2014 SDK Geometry/Internal/Types/hkcdRay.h:111
	unsigned int m_value;   // 0x0
	hkcdRayCastResult(Enum e) { m_value = e; }
	explicit hkcdRayCastResult(int v) { m_value = (unsigned int)v; }   // src: hkcdRay.h:131-132
};
struct hkcdRay
{
	hkVector4f m_origin;   // 0x0
	hkVector4f m_direction;   // 0x10
	hkVector4f m_invDirection;   // 0x20
};
struct hkcdRayQueryFlags
{
	enum Enum {};
};

namespace hkcdRayCastTriangle {
	hkcdRayCastResult safeUsingDynamicTolerance(const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkFlags<hkcdRayQueryFlags::Enum, unsigned int> flags, hkSimdFloat32& fractionInOut, hkVector4f& nonUnitNormalOut);   // callee 0x1417b85c0
}

namespace hknpHeightFieldShapeUtils {
void rayTriangleQuadCheckHelper(const hkcdRay& ray, hkAabb& aabb, const hkVector4f& heights, const hkVector4fComparison& flipSelect, const hkVector4f& floatToIntScale, hkFlags<hkcdRayQueryFlags::Enum, unsigned int> flags, const hkSimdFloat32& earlyOutFraction, hkSimdFloat32* earlyOutHitFractionOut0, hkSimdFloat32* earlyOutHitFractionOut1, hkVector4f* normalOut0, hkcdRayCastResult* hit0, hkVector4f* normalOut1, hkcdRayCastResult* hit1)
{
	*hit0 = hkcdRayCastResult(hkcdRayCastResult::NO_HIT);
	*hit1 = hkcdRayCastResult(hkcdRayCastResult::NO_HIT);

	aabb.m_min.setComponent<1>(heights.horizontalMin<4>());
	aabb.m_max.setComponent<1>(heights.horizontalMax<4>());

	hkSimdFloat32 fraction = earlyOutFraction;
	{
		// hkcdIntersectRayAabb(ray, aabb, &fraction)
		hkAabb relAabb;
		relAabb.m_min.setSub(aabb.m_min, ray.m_origin);
		relAabb.m_max.setSub(aabb.m_max, ray.m_origin);
		hkVector4f dNearTemp; dNearTemp.setMul(relAabb.m_min, ray.m_invDirection);
		hkVector4f dFarTemp;  dFarTemp.setMul(relAabb.m_max, ray.m_invDirection);
		hkVector4f dNear; dNear.setMin(dNearTemp, dFarTemp);
		hkVector4f dFar;  dFar.setMax(dNearTemp, dFarTemp);
		hkSimdFloat32 nearMax = dNear.horizontalMax<3>();
		hkSimdFloat32 farMin = dFar.horizontalMin<3>();
		nearMax.setMax(nearMax, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
		farMin.setMin(farMin, fraction);
		if (!nearMax.isLessEqual(farMin))
		{
			return;
		}
	}

	hkVector4f c0 = aabb.m_min;
	c0.setComponent<1>(heights.getComponent<0>());
	hkVector4f c1 = aabb.m_min;
	c1.setComponent<1>(heights.getComponent<1>());
	c1.setComponent<0>(aabb.m_max.getComponent<0>());
	hkVector4f c2 = aabb.m_max;
	c2.setComponent<1>(heights.getComponent<3>());
	hkVector4f c3 = aabb.m_min;
	c3.setComponent<1>(heights.getComponent<2>());
	c3.setComponent<2>(aabb.m_max.getComponent<2>());

	hkVector4f cFlip;
	cFlip.setSelect(flipSelect, c2, c1);
	*earlyOutHitFractionOut0 = ray.m_direction.getComponent<3>();
	*earlyOutHitFractionOut1 = ray.m_direction.getComponent<3>();
	*hit0 = hkcdRayCastTriangle::safeUsingDynamicTolerance(ray, c0, c3, cFlip, flags, *earlyOutHitFractionOut0, *normalOut0);
	cFlip.setSelect(flipSelect, c0, c3);
	*hit1 = hkcdRayCastTriangle::safeUsingDynamicTolerance(ray, c2, c1, cFlip, flags, *earlyOutHitFractionOut1, *normalOut1);
}
}
}   // namespace ns_hknpHeightFieldShapeUtils_rayTriangleQuadCheckHelper
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414e83e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpHeightFieldShapeUtils_evalQuadTriangles {
// src: rebuilt from the listing and PDB facts (hknpheightfieldshapeutils.inl is not in the SDK tree); the quad-triangle branch logic follows Havok 2013 SDK Physics2012/Collide/Shape/HeightField/SampledHeightField/hkpSampledHeightFieldShape.inl:166-99
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

namespace hknpHeightFieldShapeUtils {
hkVector4f evalQuadTriangles(const hkVector4f& fracPos, const hkVector4f& samp, const hkVector4fComparison& flipMask)
{
	hkVector4f permSamp;
	permSamp.setPermutation<hkVectorPermutation::ZWXY>(samp);

	hkVector4f flippedSamples;
	flippedSamples.setSelect(flipMask, samp, permSamp);

	hkVector4f oneMinusFrac;
	oneMinusFrac.setSub(hkVector4f::getConstant<HK_QUADREAL_1>(), fracPos);

	const hkSimdFloat32 u = fracPos.getComponent<0>();

	hkVector4f flippedFrac;
	flippedFrac.setSelect(flipMask, fracPos, oneMinusFrac);

	hkVector4fComparison cmp;
	cmp = u.greater(flippedFrac.getComponent<2>());

	hkVector4f c1;
	c1.set(flippedSamples.getComponent<1>() - flippedSamples.getComponent<0>(),
		flippedSamples.getComponent<3>() - flippedSamples.getComponent<1>(),
		hkSimdFloat32::getConstant<HK_QUADREAL_0>(),
		hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	hkVector4f c2;
	c2.set(flippedSamples.getComponent<3>() - flippedSamples.getComponent<2>(),
		flippedSamples.getComponent<2>() - flippedSamples.getComponent<0>(),
		hkSimdFloat32::getConstant<HK_QUADREAL_0>(),
		hkSimdFloat32::getConstant<HK_QUADREAL_0>());

	hkVector4f Ds;
	Ds.setSelect(cmp, c1, c2);

	const hkSimdFloat32 v = flippedFrac.getComponent<2>();
	hkSimdFloat32 dhdx = Ds.getComponent<0>();
	hkSimdFloat32 dhdz = Ds.getComponent<1>();
	hkSimdFloat32 height = flippedSamples.getComponent<0>() + u * dhdx + v * dhdz;
	dhdz.setSelect(flipMask, dhdz, -dhdz);

	Ds.set(dhdx, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), dhdz, height);
	return Ds;
}
}
}   // namespace ns_hknpHeightFieldShapeUtils_evalQuadTriangles
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414eaaf0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpCastShapeFuncs_castShapeConvex_hknpHeightFieldShape {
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

// src: PC_PDB_2019 0x1414eaaf0
void hknpCastShapeFuncs_castShapeConvex_hknpHeightFieldShape(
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
}   // namespace ns_hknpCastShapeFuncs_castShapeConvex_hknpHeightFieldShape
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
