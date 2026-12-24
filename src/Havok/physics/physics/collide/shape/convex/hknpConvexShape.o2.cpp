// Functions of Havok/physics/physics/collide/shape/convex/hknpConvexShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141650e10
namespace ns_hknpConvexShape_queryAabbImpl_hknpConvexShape {
struct hknpCollisionQuery { unsigned char pad[0x20]; };
struct hknpAabbQuery : hknpCollisionQuery { hkAabb m_aabb; };
struct hknpShapeQueryInfo { unsigned char pad[0x18]; unsigned int m_key; };
struct hknpQueryFilterData {
    hkUint16 m_materialId;
    unsigned char pad02[2];
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};
struct hknpCollisionQueryContext { void* m_dispatcher; };

struct FilterInput {
    hkUint16 m_materialId;
    unsigned char pad02[2];
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
    hkUint64 m_body;
    hkUint64 m_rootShape;
    hkUint64 m_parentShape;
    hkUint32 m_shapeKeyPath;
    unsigned char pad2c[4];
    const void* m_shape;
};

struct Dispatcher {
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual void d4() {}
    virtual bool queryAabb(unsigned int type, bool aabbOnly,
        const FilterInput& queryInput, const FilterInput& targetInput) { return false; }
};
struct ShapeBase {
    virtual void s0() {}
    virtual void s1() {}
    virtual void s2() {}
    virtual void s3() {}
    virtual void s4() {}
    virtual void s5() {}
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const {}
    virtual void s7() {}
    virtual void s8() {}
};

struct hknpScaledConvexShapeBase : ShapeBase {
    virtual void hknpConvexShape_queryAabbImpl(hknpCollisionQueryContext* queryContext,
        const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hkArray<hkUint32, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;
};

extern hkTransformf g_vectorfConstants_29_m128_f32_0;
extern "C" void hknpQueryAabbNmpUtil_checkOverlapWithNmp(const hkAabb&, const hkAabb&, hkAabb*);

// src: PC_PDB_2019 0x1416e24e0
void hknpScaledConvexShapeBase::hknpConvexShape_queryAabbImpl(hknpCollisionQueryContext* queryContext,
    const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    hkArray<hkUint32, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const
{
    FilterInput targetSide;
    FilterInput querySide;
    hkAabb targetAabb;
    calcAabb(g_vectorfConstants_29_m128_f32_0, targetAabb);

    if (!targetAabb.overlaps(query.m_aabb))
    {
        if (nmpInOut) hknpQueryAabbNmpUtil_checkOverlapWithNmp(query.m_aabb, targetAabb, nmpInOut);
        return;
    }

    Dispatcher* dispatcher = *(Dispatcher**)&query;
    if (!dispatcher) goto appendHit;

    querySide.m_materialId = *(const hkUint16*)((const char*)&query + 8);
    querySide.m_collisionFilterInfo = *(const hkUint32*)((const char*)&query + 0xc);
    querySide.m_userData = *(const hkUint64*)((const char*)&query + 0x10);
    querySide.m_body = *(const hkUint64*)&queryShapeInfo;
    querySide.m_rootShape = *(const hkUint64*)((const char*)&queryShapeInfo + 8);
    querySide.m_parentShape = *(const hkUint64*)((const char*)&queryShapeInfo + 0x10);
    querySide.m_shapeKeyPath = *(const hkUint32*)((const char*)&queryShapeInfo + 0x18);
    querySide.m_shape = 0;

    targetSide.m_materialId = targetShapeFilterData.m_materialId;
    targetSide.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    targetSide.m_userData = targetShapeFilterData.m_userData;
    targetSide.m_body = *(const hkUint64*)&targetShapeInfo;
    targetSide.m_rootShape = *(const hkUint64*)((const char*)&targetShapeInfo + 8);
    targetSide.m_parentShape = *(const hkUint64*)((const char*)&targetShapeInfo + 0x10);
    targetSide.m_shapeKeyPath = *(const hkUint32*)((const char*)&targetShapeInfo + 0x18);
    targetSide.m_shape = this;

    if (!dispatcher->queryAabb(5, true, querySide, targetSide))
        return;

appendHit:
    hkUint32 key = targetShapeInfo.m_key;
    hits->pushBack(key);
}
}   // namespace ns_hknpConvexShape_queryAabbImpl_hknpConvexShape

// @f4 0x141650fd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hknpConvexShape_queryAabbImpl_hknpConvexShape_2 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Physics (hknp) types used by hknpConvexShape::queryAabbImpl. Only the members this function touches are named;
// the rest are per-offset placeholders.

struct hknpBodyId
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(hkUint32 v) : m_serialAndIndex(v) {}
    static __forceinline hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
    hkUint32 m_serialAndIndex;
};

class hknpBody
{
public:
    hkTransformf m_transform;   // 00
    hkVector4f m_unknown40;     // 40
    hkVector4f m_unknown50;     // 50
    hknpBodyId m_id;            // 60
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;             // 00
    hkPadSpu<hkUint32> m_collisionFilterInfo; // 04
    hkPadSpu<hkUint64> m_userData;           // 08
};

class hknpShape;
class hknpShapeKeyMask;

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;                    // 00
    hkPadSpu<const hknpShape*> m_rootShape;              // 08
    hkPadSpu<const hknpShape*> m_parentShape;            // 10
    hknpShapeKeyPath m_shapeKeyPath;                     // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;        // 20
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;    // 28
    hkPadSpu<float> m_shapeConvexRadius;                 // 30
    hkPadSpu<hkUint32> m_shapeIsScaled;                  // 34
    hkPadSpu<hkUint32> m_shapeScaleMode;                 // 38
    hkVector4f m_shapeScale;                             // 40
    hkVector4f m_shapeScaleOffset;                       // 50
};

struct hknpCollisionQueryType
{
    enum Enum { QUERY_AABB = 5 };
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;            // 00
        hkPadSpu<const hknpBody*> m_body;            // 10
        hkPadSpu<const hknpShape*> m_rootShape;      // 18
        hkPadSpu<const hknpShape*> m_parentShape;    // 20
        hkPadSpu<hkUint32> m_shapeKey;               // 28
        hkPadSpu<const hknpShape*> m_shape;          // 30
    };
    virtual ~hknpCollisionFilter();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;       // 00
    hknpQueryFilterData m_filterData;    // 08
    hkUint64 m_unknown18;                // 18
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;                       // 20
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;                         // 00
        hknpMaterialId m_shapeMaterialId;            // 04
        hkUint32 m_shapeKey;                         // 08
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo; // 0C
        hkPadSpu<hkUint64> m_shapeUserData;          // 10
    };
    hkVector4f m_position;               // 00
    hkVector4f m_normal;                 // 10
    hkPadSpu<float> m_fraction;          // 20
    BodyInfo m_queryBodyInfo;            // 28
    BodyInfo m_hitBodyInfo;              // 40
    hkUint64 m_queryType;                // 58
};


class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void unknown08();
    virtual void unknown10();
    virtual void addHit(const hknpCollisionResult& hit);
};

struct hknpCollisionQueryContext;

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    void* m_unknown08;
    void* m_unknown10;
    void* m_unknown18;
    void* m_unknown20;
    void* m_unknown28;
};

struct hknpQueryAabbNmpUtil
{
    static hkUint32 checkOverlapWithNmp(const hkAabb& queryAabb, const hkAabb& targetAabb, hkAabb* nmpInOut);
};

class hknpConvexShape : public hknpShape
{
public:
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector,
                               hkAabb* nmpInOut) const;
    void* m_vertices;
    void* m_unknown38;
};


static __forceinline void addAabbHit(const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                                      const hknpQueryFilterData& targetShapeFilterData,
                                      const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector)
{
    const hkUint32 targetShapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    const hknpBody* targetBody = targetShapeInfo.m_body;
    hknpCollisionResult hit;
    hit.m_position.setZero();
    hit.m_normal.setZero();
    hit.m_fraction = 3.40282e+38f;
    hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
    hit.m_queryBodyInfo.m_bodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->m_id : hknpBodyId::invalid();
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId::invalid();
    hit.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

    collector->addHit(hit);
}

// src: PC_PDB_2019 0x141650fd0
void hknpConvexShape::queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                                    const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                                    const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector,
                                    hkAabb* nmpInOut) const
{
    hkAabb targetAabb;
    calcAabb(hkTransformf::getIdentity(), targetAabb);

    if (!targetAabb.overlaps(query.m_aabb))
    {
        if (nmpInOut)
        {
            hknpQueryAabbNmpUtil::checkOverlapWithNmp(query.m_aabb, targetAabb, nmpInOut);
        }
        return;
    }

    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeFilterInputA;
        shapeFilterInputA.m_filterData.m_materialId = query.m_filterData.m_materialId;
        shapeFilterInputA.m_filterData.m_collisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        shapeFilterInputA.m_filterData.m_userData = query.m_filterData.m_userData;
        shapeFilterInputA.m_body = queryShapeInfo.m_body;
        shapeFilterInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeFilterInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeFilterInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputA.m_shape = 0;

        hknpCollisionFilter::FilterInput shapeFilterInputB;
        shapeFilterInputB.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
        shapeFilterInputB.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        shapeFilterInputB.m_filterData.m_userData = targetShapeFilterData.m_userData;
        shapeFilterInputB.m_body = targetShapeInfo.m_body;
        shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeFilterInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeFilterInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputB.m_shape = this;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, shapeFilterInputA, shapeFilterInputB))
        {
            return;
        }
    }

    addAabbHit(query, queryShapeInfo, targetShapeFilterData, targetShapeInfo, collector);
}
}   // namespace ns_hknpConvexShape_queryAabbImpl_hknpConvexShape_2
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416511d0
namespace ns_hknpConvexShape_buildMassProperties {
struct hkResult { hkResult() {} int m_enum; };
class hkVector4f { public: float v[4]; };
struct hkDiagonalizedMassProperties;

template <class T>
struct hkRelArray
{
	const T* begin() const { return reinterpret_cast<const T*>(reinterpret_cast<const char*>(this) + m_offset); }
	uint16_t m_size;    // 00
	uint16_t m_offset;  // 02
};

class hknpShape
{
public:
	struct MassConfig;
	virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const;

	uint8_t unk08[0xC];
	float m_convexRadius;  // 14
	uint8_t unk18[0x18];
};

class hknpConvexShape;

struct hknpConvexShapeUtil { static int getNumberOfUniqueVertices(const hknpConvexShape* shape); };
struct hknpShapeUtil
{
	static hkResult buildHullMassProperties(const hknpShape::MassConfig& massConfig, const hkVector4f* vertices, int numVertices, float radius, hkDiagonalizedMassProperties& out);
};

class hknpConvexShape : public hknpShape
{
public:
	virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const;
	hkRelArray<hkVector4f> m_vertices;  // 30
};

// src: PC_PDB_2019 0x1416511d0
void hknpConvexShape::buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massPropertiesOut) const
{
	const int numVertices = hknpConvexShapeUtil::getNumberOfUniqueVertices(this);
	const hkResult result = hknpShapeUtil::buildHullMassProperties(massConfig, m_vertices.begin(), numVertices, m_convexRadius, massPropertiesOut);
	if (result.m_enum == 1)
		hknpShape::buildMassProperties(massConfig, massPropertiesOut);
}
}   // namespace ns_hknpConvexShape_buildMassProperties

// @f4 0x141651250
namespace ns_hknpConvexShape_buildSurfaceGeometry {
struct BuildConfig {
    unsigned int flags;
};

struct Geometry {
    unsigned int version;
};

struct SurfaceShape {
    unsigned int unused;
};

extern int hknpShapeUtil_createConvexHullGeometry(const BuildConfig* config, const SurfaceShape* shape,
                         unsigned int version, unsigned int extra, int sentinel);

// src: PC_PDB_2019 0x141651250
BuildConfig* hknpConvexShape_buildSurfaceGeometry(SurfaceShape* self, const BuildConfig* config,
                           const Geometry* geometryOut, unsigned int extra)
{
    hknpShapeUtil_createConvexHullGeometry(config, self, geometryOut->version, extra, 0xffff);
    return (BuildConfig*)config;
}
}   // namespace ns_hknpConvexShape_buildSurfaceGeometry

// @f4 0x141651280
namespace ns_hkcdPointSegmentDistanceSquared_hknpConvexShape {
// src: PC_PDB_2019 0x141651280
hkSimdFloat32 hkcdPointSegmentDistanceSquared_hknpConvexShape(hkVector4fParameter point, hkVector4fParameter lineStart,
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
}   // namespace ns_hkcdPointSegmentDistanceSquared_hknpConvexShape

// @f4 0x141651370
namespace ns_prevFaceIdStillGood {
// Only the two virtual entries this function calls are named.
// src: reasoned (Havok hknpShape face queries; slots 0x68 and 0x70)
class hknpConvexShape
{
public:
	virtual void unknown00();
	virtual void unknown08();
	virtual void unknown10();
	virtual void unknown18();
	virtual void unknown20();
	virtual void unknown28();
	virtual void unknown30();
	virtual void unknown38();
	virtual void unknown40();
	virtual void unknown48();
	virtual void unknown50();
	virtual void unknown58();
	virtual void unknown60();
	virtual void getFaceInfo(int faceId, hkVector4f& planeOut, int& minAngleOut) const;
	virtual void getFaceVertices(int faceId, hkVector4f& planeOut, hkVector4f* vertexBuffer) const;
};

namespace
{
	// True when the stored face id still describes the face the direction and the
	// support point were found for. The point is projected into the plane basis of
	// the face and has to land inside one of its two triangles.
	// src: PC_PDB_2019 0x141651370
	bool prevFaceIdStillGood(const hknpConvexShape* shape, const hkVector4f& direction, const hkVector4f& gskPoint_local, int origFaceIdB)
	{
		if (origFaceIdB == -1)
			return false;

		hkVector4f negDirection;
		negDirection.setNeg4(direction);

		int dummy;
		hkVector4f prevPlane;
		hkVector4f plane2;
		hkVector4f verticesB_inB[4];
		hkVector4f verticesB_inA_0[4];
		// The basis is built in place over the face-relative vertices.
		hkMatrix3f& M = reinterpret_cast<hkMatrix3f&>(verticesB_inA_0);

		shape->getFaceInfo(origFaceIdB, prevPlane, dummy);

		if (prevPlane.dot3(negDirection) > 0.99f)
		{
			shape->getFaceVertices(origFaceIdB, plane2, verticesB_inB);

			hkVector4f point = gskPoint_local;

			for (int i = 0; i < 4; ++i)
				verticesB_inA_0[i].setSub(verticesB_inB[i], verticesB_inB[0]);

			hkVector4f pointOffset;
			pointOffset.setSub(point, verticesB_inB[0]);

			hkVector4f normal;
			normal.setCross(verticesB_inA_0[1], verticesB_inA_0[3]);
			M.setCols(verticesB_inA_0[1], verticesB_inA_0[3], normal);
			M.invert(1e-6f);

			hkVector4f bary;
			bary.setMul3(M, pointOffset);

			if (bary.getComponent<0>() >= -0.001f && bary.getComponent<1>() >= -0.001f &&
				!(bary.getComponent<0>().getReal() + bary.getComponent<1>().getReal() > 1.001f))
				return true;

			for (int i = 0; i < 4; ++i)
				verticesB_inA_0[i].setSub(verticesB_inB[i], verticesB_inB[2]);

			pointOffset.setSub(point, verticesB_inB[2]);

			normal.setCross(verticesB_inA_0[1], verticesB_inA_0[3]);
			M.setCols(verticesB_inA_0[1], verticesB_inA_0[3], normal);
			M.invert(1e-6f);

			bary.setMul3(M, pointOffset);

			if (bary.getComponent<0>() >= -0.001f && bary.getComponent<1>() >= -0.001f &&
				!(bary.getComponent<0>().getReal() + bary.getComponent<1>().getReal() > 1.001f))
				return true;
		}
		return false;
	}
}
}   // namespace ns_prevFaceIdStillGood

// @f4 0x141652040
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkVector4f_normalizeIfNotZero_3 {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree

// src: PC_PDB_2019 0x141652040
hkBool32 normalizeIfNotZero(hkVector4f& v)
{
    return v.normalizeIfNotZero<3>();
}
}   // namespace ns_hkVector4f_normalizeIfNotZero_3
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141652180
namespace ns_hknpShapeMassProperties_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hknpShapeMassProperties_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hknpShapeMassProperties_operator_new
