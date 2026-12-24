// Functions of Havok/physics/physics/extensions/vehicle/wheelcollide/linearcast/hknpVehicleLinearCastWheelCollide in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f9cc80
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_createCylinderShape {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define g_vectorfConstants g_vectorfConstants_2
struct hkStridedVertices {
    const float *m_vertices;
    int m_numVertices, m_striding;
    hkStridedVertices(const hkArray<hkVector4f> &v) : m_vertices(reinterpret_cast<const float *>(v.begin())), m_numVertices(v.getSize()), m_striding(sizeof(hkVector4f)) {}
};
class hknpConvexShape {
public:
    struct BuildConfig {
        float m_simplificationTolerance;
        hkBool m_shrinkByRadius;
        float m_featurePreservationFactor;
        hkBool m_buildFaces, m_buildMassProperties;
        char m_massConfig[16];
        hkTransformf *m_extraTransform;
        unsigned m_sizeOfBaseClass, m_maxNumVertices;
        hkBool m_checkForDegenerateFaces, m_verbose;
        BuildConfig();
    };
    static hknpConvexShape *createFromVertices(const hkStridedVertices &, float, const BuildConfig &);
};
// src: PC_PDB_2019 0x141f9cc80
hknpConvexShape *createCylinderShape(float height, float radius, int numSegments, const hkVector4f &up) {
    hkArray<hkVector4f> vertices(numSegments * 2);
    hkVector4f top, bottom, axis, radial;
    top.setMul(hkSimdFloat32::fromFloat(height * 0.5f), up);
    bottom.setMul(hkSimdFloat32::fromFloat(height * -0.5f), up);
    axis.setSub(bottom, top);
    axis.normalize<3>();
    hkVector4UtilImpl<float>::calculatePerpendicularVector(axis, radial);
    radial.normalize<3>();
    radial.mul(hkSimdFloat32::fromFloat(radius));
    const hkSimdFloat32 step = hkSimdFloat32::getConstant<HK_QUADREAL_2>()
                              * hkSimdFloat32::getConstant<HK_QUADREAL_PI>()
                              * hkSimdFloat32::fromFloat(1.0f / numSegments);
    for (int i = 0; i < numSegments; ++i) {
        hkSimdFloat32 angle; angle.setFromFloat(double(i)); angle.mul(step);
        hkQuaternionf q;
        q.setAxisAngle_Approximate(axis, angle);
        hkVector4f offset;
        offset._setRotatedDir(q, radial);
        vertices[i].setAdd(top, offset);
        vertices[i + numSegments].setAdd(bottom, offset);
    }
    return hknpConvexShape::createFromVertices(vertices, 0.01f, hknpConvexShape::BuildConfig());
}
}   // namespace ns_createCylinderShape
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
