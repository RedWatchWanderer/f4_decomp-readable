// Functions of Havok/cloth/cloth/collide/shape/convexgeometry/hclConvexGeometryShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141f83080
namespace ns_intersectPlanes_hclConvexGeometryShape {
// src: PC_PDB_2019 0x141f83080
void _intersectPlanes(hkVector4fParameter plane0, hkVector4fParameter plane1, hkVector4fParameter plane2, hkVector4f& intersectPoint)
{
    hkVector4f b;
    b.set(-plane0.getComponent<3>(), -plane1.getComponent<3>(), -plane2.getComponent<3>());
    hkMatrix3f A;
    A.setRows(plane0, plane1, plane2);
    hkResult result = A.invert(1.192092896e-07F);
    if (result == HK_SUCCESS)
    {
        intersectPoint._setRotatedDir(A, b);
    }
}
}   // namespace ns_intersectPlanes_hclConvexGeometryShape

// @f4 0x141f83180
namespace ns_createConvexGeometry {
// src: PC_PDB_2019 0x141f83180
// _createConvexGeometry (Havok/Cloth/Cloth/Collide/Shape/ConvexGeometry/hclConvexGeometryShape.cpp): builds the convex
// hull of the vertices, simplifies it when it has more than 256 triangles, and writes it out as a geometry.

// src: Havok SDK (hkBool)
class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = b ? 1 : 0; }

    char m_bool;
};

// src: Havok SDK (hkResult)
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

// src: PC_PDB_2019 (hkStridedVertices)
struct hkStridedVertices
{
    const float* m_vertices;   // 00
    int m_numVertices;         // 08
    int m_striding;            // 0c
};

struct hkGeometry;

// src: PC_PDB_2019 (hkgpConvexHull, only what this function uses)
class hkgpConvexHull
{
public:
    enum Inputs
    {
        SOURCE_VERTICES = 0,
        INTERNAL_VERTICES = 1
    };

    // src: PC_PDB_2019 (hkgpConvexHull::BuildConfig, the two flags this function sets)
    struct BuildConfig
    {
        BuildConfig();

        hkBool m_allowLowerDimensions;   // 00
        char pad01[0xe - 0x1];
        hkBool m_ensurePlaneEnclosing;   // 0e
        char pad0f[0x10 - 0xf];
    };

    // src: PC_PDB_2019 (hkgpConvexHull::SimplifyConfig)
    struct SimplifyConfig
    {
        SimplifyConfig();

        int m_maxVertices;                     // 00
        hkBool m_ensureContainment;            // 04
        float m_minArea;                       // 08
        float m_minEdgeLength;                 // 0c
        hkBool m_removeUnreferencedVertices;   // 10
        hkBool m_forceRebuild;                 // 11
    };

    int build(const hkStridedVertices& points, const BuildConfig& config);
    void buildIndices(float weldTolerance, hkBool hashMassProperties);
    int getNumVertices() const;
    int getNumTriangles() const;
    hkResult simplify(const SimplifyConfig& config);   // simplifies the hull to the configuration
    void generateGeometry(Inputs inputs, hkGeometry& geometryOut, int material, bool triangulate) const;
};

void _createConvexGeometry(hkgpConvexHull& convexHull, const hkStridedVertices& stridedVertsIn, hkGeometry& convexGeometryOut,
    bool offlineProcess)
{
    hkgpConvexHull::BuildConfig buildConfig;
    buildConfig.m_allowLowerDimensions = true;
    buildConfig.m_ensurePlaneEnclosing = offlineProcess;
    convexHull.build(stridedVertsIn, buildConfig);
    convexHull.buildIndices(0.99999f, false);

    if (convexHull.getNumTriangles() > 256)
    {
        hkgpConvexHull::SimplifyConfig simplifyConfig;
        simplifyConfig.m_minArea = offlineProcess ? 1e-5f : 0.0f;
        simplifyConfig.m_removeUnreferencedVertices = offlineProcess;
        simplifyConfig.m_ensureContainment = offlineProcess;
        simplifyConfig.m_maxVertices = 128;
        simplifyConfig.m_forceRebuild = convexHull.getNumVertices() != stridedVertsIn.m_numVertices;
        convexHull.simplify(simplifyConfig);
    }

    convexHull.generateGeometry(hkgpConvexHull::INTERNAL_VERTICES, convexGeometryOut, -1, true);
}
}   // namespace ns_createConvexGeometry

// @f4 0x141f83280
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hclConvexGeometryShape_getClosestPoint_ConvexGridSizeN {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

class hclShape : public hkReferencedObject
{
    int m_type;
};
struct ConvexGridSizeN;
extern const hkVector4fComparison hkVector4fComparison_maskToComparison_4_hclConvexGeometryShape;
extern const hkVector4f magicQuad_hclConvexGeometryShape;
class hclConvexGeometryShape : public hclShape
{
    friend struct ConvexGridSizeN;
    hkArray<unsigned short> m_tetrahedraGrid;
    hkArray<unsigned char> m_gridCells;
    hkArray<hkMatrix4f> m_tetrahedraEquations;
    hkTransformf m_localFromWorld, m_worldFromLocal;
    hkAabb m_objAabb;
    hkVector4f m_geomCentroid, m_invCellSize;
    unsigned short m_gridRes;
    template <class GridSize>
    void _getClosestPoint(const hkVector4f& worldPos, const hkSimdFloat32& particleRadius,
                          unsigned short particleIndex, hkVector4f& pointOnSurface, hkVector4f& normal,
                          hkSimdFloat32& signedDistance) const;
};
struct ConvexGridSizeN
{
    const hclConvexGeometryShape* m_shape;
    unsigned short m_currentGridCell, m_numTetrahedra;
    inline ConvexGridSizeN(const hclConvexGeometryShape* shape, const hkVector4f& local) : m_shape(shape)
    {
        hkVector4f grid;
        grid.setSub(local, m_shape->m_objAabb.m_min);
        grid.mul(m_shape->m_invCellSize);
        hkVector4f clamped;
        hkVector4f zero;
        zero.setZero();
        const hkVector4fComparison negative =
            hkVector4fComparison::convert(_mm_cmplt_ps(grid.m_quad, zero.m_quad));
        clamped.setSelect(negative, zero, grid);
        clamped.add(magicQuad_hclConvexGeometryShape);
        hkIntVector bits;
        bits.m_quad = _mm_castps_si128(clamped.m_quad);
        hkIntVector yBits, zBits;
        yBits.setShiftLeft128<4>(bits);
        zBits.setShiftLeft128<8>(bits);
        unsigned x = hkUint16(bits.getU32<0>() >> 6);
        unsigned y = hkUint16(yBits.getU32<0>() >> 6);
        unsigned z = hkUint16(zBits.getU32<0>() >> 6);
        unsigned res = m_shape->m_gridRes;
        if (x >= res)
            x = res - 1;
        if (y >= res)
            y = res - 1;
        if (z >= res)
            z = res - 1;
        unsigned cell = (x * res + y) * res + z;
        m_currentGridCell = m_shape->m_tetrahedraGrid[static_cast<int>(cell)];
        m_numTetrahedra = m_shape->m_tetrahedraGrid[static_cast<int>(cell + 1)] - m_currentGridCell;
        hkMath::prefetch128(&m_shape->m_gridCells[m_currentGridCell]);
    }
    inline unsigned short getNumTetrahedra() const { return m_numTetrahedra; }
    inline void next(hkMatrix4f& result)
    {
        result = m_shape->m_tetrahedraEquations[m_shape->m_gridCells[m_currentGridCell]];
        ++m_currentGridCell;
        hkMath::forcePrefetch<256>(&m_shape->m_tetrahedraEquations[m_shape->m_gridCells[m_currentGridCell]]);
    }
};
// src: PC_PDB_2019 0x141f83280
template <class GridSize>
void hclConvexGeometryShape::_getClosestPoint(const hkVector4f& worldPos, const hkSimdFloat32& particleRadius,
                                              unsigned short particleIndex, hkVector4f& pointOnSurface,
                                              hkVector4f& normal, hkSimdFloat32& signedDistance) const
{
    hkVector4f local;
    local._setTransformedPos(m_localFromWorld, worldPos);
    signedDistance = hkSimdFloat32::getConstant<HK_QUADREAL_256>();
    hkVector4f radii;
    radii.setAll(particleRadius);
    hkAabb bounds;
    bounds.m_min.setSub(m_objAabb.m_min, radii);
    bounds.m_max.setAdd(m_objAabb.m_max, radii);
    if (!bounds.containsPoint(local))
        return;

    const hkVector4fComparison xMask = hkVector4fComparison_maskToComparison_4_hclConvexGeometryShape;
    hkVector4f zeros;
    zeros.setZero();
    hkVector4f radiusX;
    radiusX.setSelect(xMask, radii, zeros);
    local.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
    GridSize cells(this, local);
    for (unsigned short i = 0; i < cells.getNumTetrahedra(); ++i)
    {
        hkMatrix4f tetrahedronEquations;
        cells.next(tetrahedronEquations);
        hkVector4f distances;
        tetrahedronEquations.multiplyVector(local, distances);
        hkVector4fComparison inside = distances.lessEqual(radiusX);
        if (inside.allAreSet())
        {
            hkVector4f ray, face;
            ray.setSub(local, m_geomCentroid);
            ray.normalize<3>();
            tetrahedronEquations.getRow(0, face);
            hkSimdFloat32 d = distances.getComponent<0>();
            hkSimdFloat32 t = -distances.getComponent<0>() / face.dot<3>(ray);
            normal = face;
            signedDistance = d;
            pointOnSurface.setAddMul(local, ray, t);
            normal._setRotatedDir(m_worldFromLocal.getRotation(), normal);
            pointOnSurface._setTransformedPos(m_worldFromLocal, pointOnSurface);
            return;
        }
        if (!inside.anyIsSet<hkVector4ComparisonMask::MASK_X>())
            return;
    }
}
template void hclConvexGeometryShape::_getClosestPoint<ConvexGridSizeN>(const hkVector4f&,
                                                                        const hkSimdFloat32&, unsigned short,
                                                                        hkVector4f&, hkVector4f&,
                                                                        hkSimdFloat32&) const;
}   // namespace ns_hclConvexGeometryShape_getClosestPoint_ConvexGridSizeN
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x141f83650
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
namespace ns_hclConvexGeometryShape_getClosestPoint_ConvexGridSizeOne {
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatTwo hkMath_hkSse_floatTwo
#define g_vectorfConstants g_vectorfConstants_2

class hclShape : public hkReferencedObject {
  int m_type;
};
struct ConvexGridSizeOne;
extern const hkVector4fComparison hkVector4fComparison_maskToComparison_4_hclConvexGeometryShape;
class hclConvexGeometryShape : public hclShape {
  friend struct ConvexGridSizeOne;
  hkArray<unsigned short> m_tetrahedraGrid;
  hkArray<unsigned char> m_gridCells;
  hkArray<hkMatrix4f> m_tetrahedraEquations;
  hkTransformf m_localFromWorld, m_worldFromLocal;
  hkAabb m_objAabb;
  hkVector4f m_geomCentroid, m_invCellSize;
  unsigned short m_gridRes;
  template <class GridSize>
  void _getClosestPoint(const hkVector4f &worldPos,
                        const hkSimdFloat32 &particleRadius,
                        unsigned short particleIndex,
                        hkVector4f &pointOnSurface, hkVector4f &normal,
                        hkSimdFloat32 &signedDistance) const;
};
struct ConvexGridSizeOne {
  const hclConvexGeometryShape *m_shape;
  const hkMatrix4f *m_currentTetrahedra;
  hkUint16 m_numTetrahedra;
  ConvexGridSizeOne(const hclConvexGeometryShape *shape, const hkVector4f &)
      : m_shape(shape), m_currentTetrahedra(m_shape->m_tetrahedraEquations.begin()),
        m_numTetrahedra(hkUint16(m_shape->m_tetrahedraEquations.getSize())) {}
  int getNumTetrahedra() const { return m_numTetrahedra; }
  void next(hkMatrix4f &result) { result = *m_currentTetrahedra++; }
};
// src: PC_PDB_2019 0x141f83650
template <class GridSize>
void hclConvexGeometryShape::_getClosestPoint(
    const hkVector4f &worldPos, const hkSimdFloat32 &particleRadius,
    unsigned short particleIndex, hkVector4f &pointOnSurface,
    hkVector4f &normal, hkSimdFloat32 &signedDistance) const {
  hkVector4f local;
  local._setTransformedPos(m_localFromWorld, worldPos);
  signedDistance = hkSimdFloat32::getConstant<HK_QUADREAL_256>();
  hkVector4f radii;
  radii.setAll(particleRadius);
  hkAabb bounds = m_objAabb;
  bounds.expandBy(particleRadius);
  hkVector4fComparison hi = local.lessEqual(bounds.m_max);
  hkVector4fComparison lo = bounds.m_min.lessEqual(local);
  hi.setAnd(lo, hi);
  if (!hi.allAreSet<hkVector4ComparisonMask::MASK_XYZ>())
    return;

  const hkVector4fComparison xMask = hkVector4fComparison_maskToComparison_4_hclConvexGeometryShape;
  hkVector4f zeros;
  zeros.setZero();
  radii.setSelect(xMask, radii, zeros);
  local.setW(hkVector4f::getConstant<HK_QUADREAL_1>());
  GridSize cells(this, local);
  for (unsigned short i = 0; i < cells.getNumTetrahedra(); ++i) {
    hkMatrix4f tetrahedronEquations;
    cells.next(tetrahedronEquations);
    hkVector4f distances;
    tetrahedronEquations.multiplyVector(local, distances);
    hkVector4fComparison inside = distances.lessEqual(radii);
    if (inside.allAreSet()) {
      hkVector4f ray, face;
      ray.setSub(local, m_geomCentroid);
      ray.normalize<3>();
      tetrahedronEquations.getRow(0, face);
      hkSimdFloat32 d = distances.getComponent<0>();
      hkSimdFloat32 t = -d / face.dot<3>(ray);
      normal = face;
      signedDistance = d;
      pointOnSurface.setAddMul(local, ray, t);
      normal._setRotatedDir(m_worldFromLocal.getRotation(), normal);
      pointOnSurface._setTransformedPos(m_worldFromLocal, pointOnSurface);
      return;
    }
    if (!inside.anyIsSet<hkVector4ComparisonMask::MASK_X>())
      return;
  }
}
template void hclConvexGeometryShape::_getClosestPoint<ConvexGridSizeOne>(
    const hkVector4f &, const hkSimdFloat32 &, unsigned short, hkVector4f &,
    hkVector4f &, hkSimdFloat32 &) const;
}   // namespace ns_hclConvexGeometryShape_getClosestPoint_ConvexGridSizeOne
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
