// Functions of Havok/physics/physics/collide/shape/hknpShapeUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417baa50
#pragma push_macro("g_vectorfConstants")
namespace ns_hknpShapeUtil_buildHullMassProperties {
#define g_vectorfConstants g_vectorfConstants_2
#undef g_vectorfConstants

class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        BuildConfig();

        hkBool m_allowLowerDimensions;

    private:
        hkBool m_sourceIndexOption;
        hkReal m_planeAngleTolerance;
        hkBool m_planeOption;
        hkBool m_buildIndices;

    public:
        hkBool m_buildMassProperties;

    private:
        hkBool m_otherOptions[4];
    };

    struct AbsoluteScaleConfig
    {
        AbsoluteScaleConfig();

    private:
        int m_method;
        hkReal m_tolerance;
        hkReal m_minimumScale;
    };

    hkgpConvexHull();
    virtual ~hkgpConvexHull();

    int build(const hkVector4f* vertices, int numVertices, const BuildConfig& config);
    hkReal absoluteScale(hkReal offset, const AbsoluteScaleConfig& config);
    hkBool hasValidMassProperties() const;
    void getLocalInertia(hkTransformf& transform, hkVector4f& diagonal) const;
    hkSimdFloat32 getVolume() const;

private:
    hkgpConvexHullImpl* m_impl;
    void* m_userData;
    hkBaseObject* m_userObject;
};

class hknpShape
{
public:
    struct MassConfig
    {
        int m_quality;
        hkReal m_inertiaFactor;
        hkReal m_massOrNegativeDensity;

        hkReal calcMassFromVolume(hkReal volume) const
        {
            return m_massOrNegativeDensity >= 0.0f ? m_massOrNegativeDensity : -(m_massOrNegativeDensity * volume);
        }
    };
};

struct hkDiagonalizedMassProperties
{
    hkReal m_volume;
    hkReal m_mass;
    unsigned char m_padding[8];
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

class hknpShapeUtil
{
public:
    static hkResult buildSphereMassProperties(const hknpShape::MassConfig&, const hkVector4f&, hkReal,
                                             hkDiagonalizedMassProperties&);
    static hkResult buildCapsuleMassProperties(const hknpShape::MassConfig&, const hkVector4f&, const hkVector4f&,
                                              hkReal, hkDiagonalizedMassProperties&);
    static hkResult buildTriangleMassProperties(const hknpShape::MassConfig&, const hkVector4f*, hkReal,
                                               hkDiagonalizedMassProperties&);
    static hkResult buildQuadMassProperties(const hknpShape::MassConfig&, const hkVector4f*, hkReal,
                                           hkDiagonalizedMassProperties&);
    static hkResult buildPolygonMassProperties(const hknpShape::MassConfig&, const hkVector4f*, int, hkReal,
                                              hkDiagonalizedMassProperties&);
    static hkResult buildHullMassProperties(const hknpShape::MassConfig&, const hkVector4f*, int, hkReal,
                                           hkDiagonalizedMassProperties&);
};

// src: shared symbol map, 0x1417baa50
hkResult hknpShapeUtil::buildHullMassProperties(const hknpShape::MassConfig& massConfig, const hkVector4f* vertices,
                                               int numVertices, hkReal convexRadius,
                                               hkDiagonalizedMassProperties& massPropertiesOut)
{
    switch (numVertices) {
    case 1:
        return buildSphereMassProperties(massConfig, vertices[0], convexRadius, massPropertiesOut);
    case 2:
        return buildCapsuleMassProperties(massConfig, vertices[0], vertices[1], convexRadius, massPropertiesOut);
    case 3:
        return buildTriangleMassProperties(massConfig, vertices, convexRadius, massPropertiesOut);
    }

    hkgpConvexHull hull;
    hkgpConvexHull::BuildConfig buildConfig;
    buildConfig.m_allowLowerDimensions = true;
    buildConfig.m_buildMassProperties = true;

    switch (hull.build(vertices, numVertices, buildConfig)) {
    case 0:
        return buildSphereMassProperties(massConfig, vertices[0], convexRadius, massPropertiesOut);

    case 1: {
        hkAabb bounds;
        bounds.setEmpty();
        for (int vertex = 0; vertex < numVertices; ++vertex) {
            bounds.includePoint(vertices[vertex]);
        }
        return buildCapsuleMassProperties(massConfig, bounds.m_max, bounds.m_min, convexRadius, massPropertiesOut);
    }

    case 2:
        if (numVertices == 4) {
            return buildQuadMassProperties(massConfig, vertices, convexRadius, massPropertiesOut);
        }
        return buildPolygonMassProperties(massConfig, vertices, numVertices, convexRadius, massPropertiesOut);

    case 3: {
        if (convexRadius > 0.0f) {
            hull.absoluteScale(convexRadius, hkgpConvexHull::AbsoluteScaleConfig());
        }
        if (hull.hasValidMassProperties()) {
            hkDiagonalizedMassProperties massProperties;
            hkTransformf inertiaTransform;
            hull.getLocalInertia(inertiaTransform, massProperties.m_inertiaTensor);
            massProperties.m_centerOfMass = inertiaTransform.getTranslation();
            massProperties.m_majorAxisSpace.set(inertiaTransform.getRotation());
            massProperties.m_volume = hull.getVolume().getReal();
            massProperties.m_mass = massConfig.calcMassFromVolume(massProperties.m_volume);
            hkSimdFloat32 inertiaScale;
            inertiaScale.setFromFloat(massProperties.m_mass * massConfig.m_inertiaFactor);
            massProperties.m_inertiaTensor.mul(inertiaScale);
            massPropertiesOut = massProperties;
            return HK_SUCCESS;
        }
        return HK_FAILURE;
    }

    default:
        return HK_FAILURE;
    }
}
}   // namespace ns_hknpShapeUtil_buildHullMassProperties
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1417bb1e0
namespace ns_hknpShapeUtil_createConvexHullGeometry_hknpShapeUtil {
struct hkGeometry;
struct hkStridedVertices
{
    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        BuildConfig();

        hkBool m_allowLowerDimensions;
        hkUint8 m_inputOptions[3];
        hkReal m_planeMergeCosine;
        hkUint8 m_outputOptions[7];
    };

    enum Inputs
    {
        SOURCE_VERTICES = 0
    };

    hkgpConvexHull();
    virtual ~hkgpConvexHull();

    int build(const hkStridedVertices& vertices, const BuildConfig& config);
    hkBool expandByPlanarMargin(hkReal margin);
    void generateGeometry(Inputs inputs, hkGeometry& geometry, int material, bool append) const;

private:
    hkgpConvexHullImpl* m_impl;
    void* m_auxiliaryData;
    void* m_userObject;
};

class hknpShape
{
public:
    enum ConvexRadiusDisplayMode
    {
        CONVEX_RADIUS_DISPLAY_NONE,
        CONVEX_RADIUS_DISPLAY_PLANAR,
        CONVEX_RADIUS_DISPLAY_ROUNDED
    };
};

class hknpShapeUtil
{
public:
    static hkResult createConvexHullGeometry(const hkVector4f* vertices, int numVertices, hkReal convexRadius,
                                              hknpShape::ConvexRadiusDisplayMode displayMode, hkGeometry* geometry,
                                              int material);
};

struct ShapeDisplayData
{
    hkUint8 m_triangleTemplate[0x100];
    hkArrayBase<hkVector4f> m_sphereDirections;
};

extern "C" const ShapeDisplayData* hkSingleton_hknpGlobals_s_instance;

// src: PC_PDB_2019 0x1417bb1e0
hkResult hknpShapeUtil::createConvexHullGeometry(const hkVector4f* vertices, int numVertices, hkReal convexRadius,
                                                hknpShape::ConvexRadiusDisplayMode displayMode, hkGeometry* geometry,
                                                int material)
{
    hkArray<hkVector4f, hkContainerTempAllocator> hullVertices;
    if (displayMode == hknpShape::CONVEX_RADIUS_DISPLAY_ROUNDED && convexRadius > 0.0f) {
        const hkArrayBase<hkVector4f>& directions = hkSingleton_hknpGlobals_s_instance->m_sphereDirections;
        const int numDirections = directions.getSize();
        hullVertices.reserve(numVertices * numDirections);

        hkVector4f radius;
        radius.setAll(hkSimdFloat32::fromFloat(convexRadius));
        for (int vertexIndex = 0; vertexIndex < numVertices; ++vertexIndex) {
            // The expanded vertices are stored separately from both input arrays.
            hkVector4f* __restrict expanded = hullVertices.expandBy(numDirections);
            const hkVector4f& vertex = vertices[vertexIndex];
            for (int directionIndex = 0; directionIndex < numDirections; ++directionIndex) {
                expanded[directionIndex].setAddMul(vertex, directions[directionIndex], radius);
            }
        }
    } else {
        hullVertices.setDataUserFree(const_cast<hkVector4f*>(vertices), numVertices, numVertices);
    }

    hkgpConvexHull hull;
    hkgpConvexHull::BuildConfig config;
    config.m_allowLowerDimensions = true;

    const hkStridedVertices input = {
        reinterpret_cast<const hkReal*>(hullVertices.begin()), hullVertices.getSize(), sizeof(hkVector4f)
    };
    if (hull.build(input, config) == -1) {
        return HK_FAILURE;
    }

    if (displayMode == hknpShape::CONVEX_RADIUS_DISPLAY_PLANAR && convexRadius > 0.0f) {
        hull.expandByPlanarMargin(convexRadius);
    }
    hull.generateGeometry(hkgpConvexHull::SOURCE_VERTICES, *geometry, material, true);
    return HK_SUCCESS;
}
}   // namespace ns_hknpShapeUtil_createConvexHullGeometry_hknpShapeUtil
