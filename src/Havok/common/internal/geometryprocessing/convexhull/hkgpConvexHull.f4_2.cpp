// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141812380
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHull_buildFromDiscs {
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS

static __forceinline bool chord(const hkVector4f &sphere, const hkVector4f &origin,
                                const hkVector4f &direction, hkSimdFloat32 &low, hkSimdFloat32 &high) {
    hkVector4f offset;
    offset.setSub(origin, sphere);
    const hkSimdFloat32 t = -offset.dot<3>(direction);
    hkVector4f radial;
    radial.setAddMul(offset, direction, t);
    const hkSimdFloat32 radius = sphere.getComponent<3>();
    hkSimdFloat32 disc;
    disc.setSub(radius * radius, radial.lengthSquared<3>());
    if (disc.isLess(hkSimdFloat32::convert(_mm_setzero_ps())))
        return false;
    const hkSimdFloat32 half = disc.sqrt();
    low = t - half;
    high = t + half;
    return true;
}

class hkSphere {
  public:
    hkVector4f m_pos;
};

// @f4-second-body 0x14181b900
static bool intersectDiscDisc(const hkSphere &sphereA, const hkVector4f &normalA, const hkSphere &sphereB,
                          const hkVector4f &normalB) {
    const hkSimdFloat32 zero = hkSimdFloat32::convert(_mm_setzero_ps());
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    const hkSimdFloat32 cosAngle = zero - normalA.dot<3>(normalB);
    const hkSimdFloat32 det = one - cosAngle * cosAngle;
    if (!det.isGreater(zero))
        return false;

    hkSimdFloat32 invDet;
    invDet.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(det);
    const hkSimdFloat32 planeA = sphereA.m_pos.dot<3>(normalA);
    const hkSimdFloat32 planeB = sphereB.m_pos.dot<3>(normalB);
    hkVector4f origin;
    origin.setMul(normalA, planeA + cosAngle * planeB);
    origin.addMul(normalB, planeB + cosAngle * planeA);

    hkVector4f direction;
    direction.setCross(normalA, normalB);
    direction.mul(invDet.sqrt());
    origin.mul(invDet);

    hkSimdFloat32 loA, hiA, loB, hiB;
    if (chord(sphereA.m_pos, origin, direction, loA, hiA) &&
        chord(sphereB.m_pos, origin, direction, loB, hiB))
        return !(loA > hiB || loB > hiA);
    return false;
}

class hkgpConvexHull : public hkReferencedObject {
  public:
    struct BuildConfig;
    int build(const hkVector4f *points, int numPoints, const BuildConfig &config);
    int buildFromDiscs(const hkVector4f *planes, hkSphere *boundingSpheres, int numPlanes,
                       const BuildConfig &config);
};

static __forceinline bool insideHull(const hkVector4f *planes, int numPlanes, int i, int j, int k,
                                     const hkVector4f &point, hkSimdFloat32 tolerance) {
    int p = 0;
    for (; p < i; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    for (++p; p < j; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    for (++p; p < k; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    for (++p; p < numPlanes; ++p)
        if (planes[p].dot4xyz1(point).isGreater(tolerance))
            return false;
    return true;
}

static __forceinline bool intersect(const hkVector4f &a, const hkVector4f &b, const hkVector4f &c,
                                    const hkVector4f &bc, const hkVector4f &ca, const hkVector4f &ab,
                                    hkVector4f &point) {
    const hkSimdFloat32 det = ab.dot<3>(c);
    hkSimdFloat32 magnitude;
    magnitude.setAbs(det);
    if (magnitude.isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>())) {
        const hkSimdFloat32 inv = -det.reciprocal();
        point.setMul(a.getComponent<3>(), bc);
        point.addMul(b.getComponent<3>(), ca);
        point.addMul(c.getComponent<3>(), ab);
        point.mul(inv);

        return true;
    }
    return false;
}

// src: PC_PDB_2019 0x141812380
int hkgpConvexHull::buildFromDiscs(const hkVector4f *planes, hkSphere *boundingSpheres, int numPlanes,
                                   const BuildConfig &config) {
    const int numPairs = numPlanes * (numPlanes - 1) / 2;
    hkArray<int, hkContainerTempAllocator> indices(numPairs);
    hkArray<hkVector4f, hkContainerTempAllocator> crossProducts;
    crossProducts.reserve(numPairs);
    int pair = 0;
    for (int i = 0; i < numPlanes; ++i) {
        for (int j = i + 1; j < numPlanes; ++pair, ++j) {
            if (intersectDiscDisc(boundingSpheres[i], planes[i], boundingSpheres[j], planes[j])) {
                indices[pair] = crossProducts.getSize();
                crossProducts.expandOne().setCross(planes[i], planes[j]);
            } else {
                indices[pair] = -1;
            }
        }
    }

    hkArray<hkVector4f, hkContainerTempAllocator> points;
    points.reserve(3 * crossProducts.getSize());
    const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(1e-5f);
    // Store one entry per unordered pair in the upper triangle.
    const int width = 2 * numPlanes - 3;
    for (int i = 0; i < numPlanes; ++i) {
        const int rowI = i * (width - i) / 2 - 1;
        for (int j = i + 1; j < numPlanes; ++j) {
            const int ij = indices[rowI + j];
            if (ij < 0)
                continue;
            const int rowJ = j * (width - j) / 2 - 1;
            for (int k = j + 1; k < numPlanes; ++k) {
                const int jk = indices[rowJ + k];
                const int ik = indices[rowI + k];
                if (jk < 0 || ik < 0)
                    continue;

                hkVector4f ki;
                ki.setNeg<3>(crossProducts[ik]);
                hkVector4f point;
                if (intersect(planes[i], planes[j], planes[k], crossProducts[jk], ki, crossProducts[ij],
                              point)) {
                    if (insideHull(planes, numPlanes, i, j, k, point, tolerance))
                        points.pushBack(point);
                }
            }
        }
    }
    return points.getSize() > 3 ? build(points.begin(), points.getSize(), config) : -1;
}
}   // namespace ns_hkgpConvexHull_buildFromDiscs
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14181dbd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_buildBevelPlanes {
#define HK_DISABLE_MATH_CONSTRUCTORS


class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
    struct Vertex {
        Vertex *m_next;
        Vertex *m_prev;
        hkVector4f m_source;
        int m_x[3];
    };
    struct Triangle {
        Triangle *m_next;
        Triangle *m_prev;
        Vertex *m_vertices[3];
        hkUlong m_links[3];
        struct {
            int m_c[3];
            hkInt64 m_d;
            int m_index;
        } m_plane;
        // Each pair of bits encodes the next vertex around the triangle.
        const Vertex *end(unsigned i) const { return m_vertices[(hkLong(9) >> (i << 1)) & 3]; }
        const Triangle *neighbor(int edge) const {
            return reinterpret_cast<const Triangle *>(m_links[edge] & ~hkUlong(3));
        }
    };
    struct PositionAsTransform {};
    template <class Transform> void buildBevelPlanes(float maxCosAngle, hkArray<hkVector4f> &bevelPlanes) const;
    struct {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs, m_internalInputs,
            m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    } m_config;
    void *m_hull;
    struct Mesh {
        void *vtable;
        int referenceInfo[2];
        struct VertexList {
            void *allocator;
            Vertex *first;
            int count;
        } vertices;
        struct TriangleList {
            void *allocator;
            Triangle *first;
            int count;
        } triangles;
    } m_mesh;
    hkArray<Vertex> m_pendings;
    hkArray<hkVector4f> m_planes;
    hkArray<hkFourTransposedPointsf> m_supportCache;
    hkVector4f m_centroids[2];
    hkAabb m_boundingBoxes[2];
    hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
    hkTransformf m_localTransform;
    hkVector4f m_inertia;
    hkMatrix3f m_inertiaMatrix;
    hkSimdFloat32 m_volume, m_surface;
    int m_dimensions, m_pid;
    unsigned m_uid;
    bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
    hkVector4f worldPosition(const Vertex &v) const {
        hkIntVector i;
        i.load<3>(reinterpret_cast<const unsigned *>(v.m_x));
        hkVector4f point;
        i.convertS32ToF32(point);
        point.zeroComponent<3>();
        hkVector4f pos;
        pos.setAddMul(m_origin, point, m_scaleInv);
        return pos;
    }
};

extern const char string_1508[];
// src: PC_PDB_2019 0x14181dbd0
template <>
void hkgpConvexHullImpl::buildBevelPlanes<hkgpConvexHullImpl::PositionAsTransform>(
    float maxCosAngle, hkArray<hkVector4f> &bevelPlanes) const {
    if (!m_hasIndexing) {
        char text[512];
        hkErrStream message(text, sizeof(text));
        message << "No index available (" << m_uid
                << ") hkgpConvexHull::buildIndices need to be called before this "
                   "operation.";
        if (hkError::messageError(0x79f9d886, text, string_1508, 358))
            __debugbreak();
    }
    if (m_dimensions != 3)
        return;
    hkSimdFloat32 limit;
    limit.setFromFloat(maxCosAngle);
    for (const Triangle *tri = m_mesh.triangles.first; tri; tri = tri->m_next) {
        for (int i = 0; i < 3; ++i) {
            const Vertex *start = tri->m_vertices[i], *end = tri->end(i);
            const Triangle *other = tri->neighbor(i);
            bool reverse = false;
            for (int axis = 0; axis < 3; ++axis) {
                const int x = start->m_x[axis];
                if (x < end->m_x[axis])
                    break;
                if (x > end->m_x[axis]) {
                    reverse = true;
                    break;
                }
            }
            // A closed three-dimensional hull has a neighbor across every edge.
            if (reverse && other)
                continue;
            const int index = tri->m_plane.m_index;

            if (index == other->m_plane.m_index)
                continue;
            const hkVector4f &a = m_planes[index];
            const hkVector4f &b = m_planes[tri->neighbor(i)->m_plane.m_index];
            if (a.dot<3>(b).isLess(limit)) {
                hkVector4f plane;
                plane.setAdd(a, b);
                if (plane.normalizeIfNotZero<3>()) {
                    plane.setW(plane.dot<3>(worldPosition(*start)));
                    if (m_config.m_ensurePlaneEnclosing) {
                        for (Vertex *v = m_mesh.vertices.first; v; v = v->m_next) {
                            hkSimdFloat32 d;
                            d.setMax(plane.getW(), plane.dot<3>(worldPosition(*v)));
                            plane.setW(d);
                        }
                    }
                    plane.setW(-plane.getW());
                    bevelPlanes.pushBack(plane);
                }
            }
        }
    }
}
}   // namespace ns_hkgpConvexHullImpl_buildBevelPlanes
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182c9e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpConvexHullImpl_rebuildDomainParameters {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2


class hkFourTransposedPointsf;
class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
  };
  struct HullTriangle {
    HullTriangle *m_next;
    HullTriangle *m_prev;
    HullVertex *m_points[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct {
    hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties,
        m_sortInputs, m_internalInputs, m_checkForDegeneratedMassProperties,
        m_ensurePlaneEnclosing;
  } m_config;
  void *m_hull;
  struct Mesh {
    void *vtable;
    int referenceInfo[2];
    struct VertexList {
      void *allocator;
      HullVertex *first;
      int count;
    } vertices;
    struct TriangleList {
      void *allocator;
      HullTriangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
  hkArray<hkVector4f> m_planes;
  mutable hkArray<hkFourTransposedPointsf> m_supportCache;
  hkVector4f m_centroids[2];
  hkAabb m_boundingBoxes[2];
  hkVector4f m_projectionAxis, m_projectionPlane, m_origin, m_scale, m_scaleInv;
  void rebuildDomainParameters(const hkVector4f *points, int numPoints);
};

extern const char string_1508[], string_1511[];
extern const hkVector4f xmm_37a7c5ac37a7c5ac37a7c5ac37a7c5ac;

// src: PC_PDB_2019 0x14182c9e0
void hkgpConvexHullImpl::rebuildDomainParameters(const hkVector4f *points, int numPoints) {
    if (!numPoints)
        return;
    hkVector4f minimum = points[0], maximum = minimum;
    for (int i = 1; i < numPoints; ++i) {
        minimum.setMin(minimum, points[i]);
        maximum.setMax(maximum, points[i]);
    }
    const hkVector4f &limit = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f negativeLimit;
    negativeLimit.setNeg<4>(limit);
    if ((minimum.less(negativeLimit).getMask() | maximum.greater(limit).getMask()) & 7) {
        char text[512];
        hkErrStream stream(text, sizeof(text));
        stream << string_1511;
        if (hkError::messageError(0x405a2174, text, string_1508, 572))
            __debugbreak();
    }
    hkVector4f halfExtent;
    halfExtent.setSub(maximum, minimum);
    halfExtent.setMax(halfExtent, xmm_37a7c5ac37a7c5ac37a7c5ac37a7c5ac);
    halfExtent.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f origin, scale;
    origin.setAdd(minimum, halfExtent);
    scale.setReciprocal3(halfExtent);
    m_origin = origin;
    m_scale = scale;
    m_origin.zeroComponent<3>();
    m_scale.zeroComponent<3>();
    m_scale.mul(hkSimdFloat32::fromFloat(8191.0f));
    m_scaleInv.setReciprocal3(m_scale);
}
}   // namespace ns_hkgpConvexHullImpl_rebuildDomainParameters
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14182cbc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_refitDomainFromSources {
// permuter: matched under flags: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x14182cbc0, hkgpConvexHullImpl::refitDomainFromSources;
// locals points, v, tv; unit hkgpConvexHull.obj). VertexIterator: Havok 2013.2
// Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h:156-168.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

class hkgpConvexHullImpl
{
public:
    struct Vertex
    {
        Vertex* m_next;        // 0x0
        Vertex* m_prev;        // 0x8
        hkVector4f m_source;   // 0x10
        uint32_t m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
        Vertex* next() const { return m_next; }
    };
    // src: Havok 2013.2 hkgpAbstractMesh.h:156-168
    struct VertexIterator
    {
        VertexIterator(Vertex* first) : m_vertex(first) {}
        VertexIterator& operator++() { if (m_vertex) m_vertex = m_vertex->next(); return *this; }
        Vertex* operator()() const { return m_vertex; }
        operator const VertexIterator*() const { return m_vertex ? this : 0; }
        Vertex* m_vertex;
    };

    char m_pad0[0x30];
    Vertex* m_firstVertex;   // 0x30 m_mesh.m_vertices.m_used
    int m_numVertices;       // 0x38 m_mesh.m_vertices.m_numUsed
    uint8_t m_pad1[0x110 - 0x3c];
    hkVector4f m_origin;     // 0x110
    hkVector4f m_scale;      // 0x120
    int8_t m_pad2[0x1f0 - 0x130];

    VertexIterator getVertexIterator() const { return VertexIterator(m_firstVertex); }
    Vertex transform(const hkVector4f& x) const;
    void rebuildDomainParameters(const hkVector4f* points, const int numPoints);
    void refitDomainFromSources();
};

inline hkgpConvexHullImpl::Vertex hkgpConvexHullImpl::transform(const hkVector4f& x) const
{
    Vertex v;
    hkVector4f minV; minV.setAll(-8192.0f);
    hkVector4f d;
    d.setSub(x, m_origin);
    hkVector4f maxV; maxV.setAll(8191.0f);
    d.mul(m_scale);
    hkVector4f p;
    p.setClamped(d, minV, maxV);
    hkVector4f lo; lo.setSub(p, hkVector4f::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f hi; hi.setAdd(p, hkVector4f::getConstant<HK_QUADREAL_INV_2>());
    hkVector4f r; r.setSelect(p.lessZero(), lo, hi);
    hkIntVector i;
    i.setConvertF32toS32(r);
    i.store<3>((hkUint32*)v.m_x);
    return v;
}

void hkgpConvexHullImpl::refitDomainFromSources()
{
    hkArray<hkVector4f> points;
    hkVector4f* p = points.expandBy(m_numVertices);
    for (Vertex* v = m_firstVertex; v; v = v->next())
    {
        *p++ = v->m_source;
    }
    rebuildDomainParameters(points.begin(), points.getSize());
    for (VertexIterator v = getVertexIterator(); v; ++v)
    {
        const Vertex tv = transform(v()->m_source);
        v()->m_x[0] = tv.m_x[0];
        v()->m_x[1u] = tv.m_x[1];
        v()->m_x[2u] = tv.m_x[2];
    }
}
}   // namespace ns_hkgpConvexHullImpl_refitDomainFromSources
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
