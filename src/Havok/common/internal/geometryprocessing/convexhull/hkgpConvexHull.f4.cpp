// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <float.h>
#include <emmintrin.h>

// @f4 0x141811d50
namespace ns_hkgpConvexHull_buildPlanar_hkStridedVertices_hkVector4f_hkgpConvexHull_BuildConfig {
struct hkStridedVertices {
    const float* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHull {
public:
    struct BuildConfig;
    int buildPlanar(const hkVector4f*, int, const hkVector4f&, const BuildConfig&);
    int buildPlanar(const hkStridedVertices&, const hkVector4f&, const BuildConfig&);
};

// src: PC_PDB_2019 0x141811d50
int hkgpConvexHull::buildPlanar(const hkStridedVertices& vertices, const hkVector4f& plane, const BuildConfig& config) {
    if (vertices.m_striding == sizeof(hkVector4f)) {
        return buildPlanar(reinterpret_cast<const hkVector4f*>(vertices.m_vertices), vertices.m_numVertices, plane, config);
    }

    const char* vertex = reinterpret_cast<const char*>(vertices.m_vertices);
    hkArray<hkVector4f> aligned;
    aligned.setSize(vertices.m_numVertices);
    for (int i = 0; i < vertices.m_numVertices; ++i) {
        aligned[i].load<3, HK_IO_NATIVE_ALIGNED>(reinterpret_cast<const float*>(vertex));
        aligned[i].zeroComponent<3>();
        vertex += vertices.m_striding;
    }
    return buildPlanar(aligned.getSize() ? aligned.begin() : 0, aligned.getSize(), plane, config);
}
}   // namespace ns_hkgpConvexHull_buildPlanar_hkStridedVertices_hkVector4f_hkgpConvexHull_BuildConfig

// @f4 0x141811ec0
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpConvexHull_buildFromPlanes_hkVector4f_int_hkgpConvexHull_BuildConfig {
#define g_vectorfConstants g_vectorfConstants_2


class hkgpConvexHullImpl;

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig;

    int buildFromPlanes(const hkVector4f* planes, int numPlanes, const BuildConfig& config);
    int build(const hkVector4f* vertices, int numVertices, const BuildConfig& config);

private:
    hkgpConvexHullImpl* m_impl;
};

// src: Havok symbol map
int hkgpConvexHull::buildFromPlanes(const hkVector4f* planes, int numPlanes, const BuildConfig& config)
{
    const hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(1.0e-5f);
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    hkArray<hkVector4f> vertices;
    vertices.reserve(3 * numPlanes);

    for (int i = 0; i < numPlanes; ++i)
    {
        const hkSimdFloat32 firstOffset = -planes[i].getComponent<3>();
        for (int j = i + 1; j < numPlanes; ++j)
        {
            const hkSimdFloat32 secondOffset = -planes[j].getComponent<3>();
            for (int k = j + 1; k < numPlanes; ++k)
            {
                const hkSimdFloat32 thirdOffset = -planes[k].getComponent<3>();
                hkVector4f offsets;
                offsets.set(firstOffset, secondOffset, thirdOffset, one);

                hkMatrix3f normals;
                normals.setCols(planes[i], planes[j], planes[k]);
                normals.transpose();
                if (normals.invert(FLT_EPSILON) != HK_SUCCESS)
                    continue;

                hkVector4f intersection;
                intersection.setMul3(normals, offsets);
                bool inside = true;
                // The defining planes need not be tested against their own intersection.
                int p = 0;
                for (; p < i && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                for (++p; p < j && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                for (++p; p < k && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                for (++p; p < numPlanes && inside; ++p)
                {
                    if (planes[p].dot4xyz1(intersection).isGreater(tolerance))
                        inside = false;
                }
                if (inside)
                    vertices.pushBack(intersection);
            }
        }
    }

    return vertices.getSize() > 3 ? build(vertices.begin(), vertices.getSize(), config) : -1;
}
}   // namespace ns_hkgpConvexHull_buildFromPlanes_hkVector4f_int_hkgpConvexHull_BuildConfig
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14181a170
namespace ns_hkgpConvexHull_getLocalInertia {
class hkOstream
{
public:
    virtual ~hkOstream();
    hkOstream& operator<<(const char* text);
    hkOstream& operator<<(unsigned int u);

    char reserved[0x18];
};

class hkErrStream : public hkOstream
{
public:
    hkErrStream(void* buf, int bufSize);
    virtual ~hkErrStream();
};

class hkError
{
public:
    static int messageError(int id, const char* description, const char* file, int line);
};

extern const char string_1510[];
extern const char string_1508[];

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkRotationf
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class hkgpConvexHullImpl
{
public:
    char pad000[0x140];
    hkTransformf m_inertiaSpace;        // 0x140
    hkVector4f m_inertiaDiagonal;       // 0x180
    char pad190[0x1e8 - 0x190];
    unsigned int m_numVertices;         // 0x1e8
    bool m_hasMassProperties;           // 0x1ec
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    int m_a;
    int m_b;
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    void getLocalInertia(hkTransformf& inertiaSpace, hkVector4f& inertiaDiagonal) const;

    hkgpConvexHullImpl* m_data;     // 0x10
};

// src: PC_PDB_2019 0x14181a170
void hkgpConvexHull::getLocalInertia(hkTransformf& inertiaSpace, hkVector4f& inertiaDiagonal) const
{
    hkgpConvexHullImpl* impl = m_data;
    if (!impl->m_hasMassProperties)
    {
        char assertBuf[0x200];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "No mass properties available (" << impl->m_numVertices << string_1510;
        if (hkError::messageError(0x79f9d887, assertBuf, string_1508, 0x16e))
            __debugbreak();
    }
    inertiaSpace = m_data->m_inertiaSpace;
    inertiaDiagonal.m_quad = m_data->m_inertiaDiagonal.m_quad;
}
}   // namespace ns_hkgpConvexHull_getLocalInertia

// @f4 0x14181a530
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpConvexHull_getMajorPlanes {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree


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
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      int m_index;
    } m_plane;
  };
  struct PositionAsTransform {};
  template <class Transform>
  void buildBevelPlanes(float maxCosAngle,
                        hkArray<hkVector4f> &bevelPlanes) const;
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
};
extern const char string_1510[];
extern const char string_1508[];
class hkgpConvexHull : public hkReferencedObject {
  hkgpConvexHullImpl *m_data;

public:
  void getLocalInertia(hkTransformf &, hkVector4f &) const;
  hkSimdFloat32 getWidth(const hkVector4f &) const;
  void getMajorPlanes(hkVector4f planes[]) const;
};
// src: PC_PDB_2019 0x14181a530
void hkgpConvexHull::getMajorPlanes(hkVector4f planes[]) const {
  const hkgpConvexHullImpl *impl = m_data;
  if (!impl->m_hasMassProperties) {
    char text[512];
    hkErrStream stream(text, sizeof(text));
    stream << "No mass properties available (" << impl->m_uid << string_1510;
    if (hkError::messageError(0x79f9d887, text, string_1508, 366))
      __debugbreak();
  }
  hkTransformf local;
  {
    hkVector4f inertia;
    getLocalInertia(local, inertia);
  }
  int indices[3] = {0, 1, 2};
  hkSimdFloat32 widths[3];
  widths[0] = getWidth(local.getColumn<0>());
  widths[1] = getWidth(local.getColumn<1>());
  widths[2] = getWidth(local.getColumn<2>());
  for (int i = 0; i < 2; ++i) {
    int j = i + 1;
    if (widths[i].isLess(widths[j])) {
      hkMath::swap(widths[i], widths[j]);
      hkMath::swap(indices[i], indices[j]);
      i = -1;
    }
  }
  for (int i = 0; i < 3; ++i) {
    planes[i] = local.getColumn(indices[i]);
    planes[i].normalizeIfNotZero<3>();
    planes[i].setPlaneConstant(local.getTranslation());
  }
}
}   // namespace ns_hkgpConvexHull_getMajorPlanes
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141827b00
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpConvexHullImpl_clipLine {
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
    HullVertex *m_vertices[3];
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
  bool clipLine(const hkVector4f &, const hkVector4f &, float &, float &,
                float) const;
};
extern const char string_1508[];
// src: PC_PDB_2019 0x141827b00
bool hkgpConvexHullImpl::clipLine(const hkVector4f &aIn, const hkVector4f &bIn,
                                  float &t0, float &t1, float epsilon) const {
  if (!m_hasIndexing) {
    char text[512];
    hkErrStream message(text, sizeof(text));
    message << "No index available (" << m_uid
            << ") hkgpConvexHull::buildIndices need to be called before this "
               "operation.";
    if (hkError::messageError(0x79f9d886, text, string_1508, 358))
      __debugbreak();
  }

  hkVector4f start = aIn;
  hkVector4f delta;
  delta.setSub(bIn, start);
  hkVector4f enter, leave, eps, negativeEps;
  enter.setZero();
  leave = hkVector4f::getConstant<HK_QUADREAL_1>();
  eps.setAll(hkSimdFloat32::fromFloat(epsilon));
  hkVector4f zero;
  zero.setZero();
  negativeEps.setSub(zero, eps);
  const int n = m_planes.getSize();
  for (int i = 0; i < n; i += 4) {
    hkVector4f x = m_planes[i], y = m_planes[(i + 1) % n],
               z = m_planes[(i + 2) % n], w = m_planes[(i + 3) % n];
    _MM_TRANSPOSE4_PS(x.m_quad, y.m_quad, z.m_quad, w.m_quad);
    hkVector4f num, den, t;
    num.setAddMul(w, x, start.getComponent<0>());
    num.addMul(y, start.getComponent<1>());
    num.addMul(z, start.getComponent<2>());
    num.setNeg<4>(num);
    den.setMul(x, delta.getComponent<0>());
    den.addMul(y, delta.getComponent<1>());
    den.addMul(z, delta.getComponent<2>());
    hkVector4fComparison in = den.less(negativeEps), out = eps.less(den);
    t.setDiv<HK_ACC_FULL, HK_DIV_SET_MAX>(num, den);

    in.setAnd(in, enter.less(t));
    out.setAnd(out, t.less(leave));
    enter.setSelect(in, t, enter);
    leave.setSelect(out, t, leave);
  }
  hkSimdFloat32 low = enter.horizontalMax<4>(), high = leave.horizontalMin<4>();
  t0 = low.getReal();
  t1 = high.getReal();
  return low.isLess(high) != 0;
}
}   // namespace ns_hkgpConvexHullImpl_clipLine
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14182a7b0
namespace ns_hkgpConvexHullImpl_getEdgeLengths {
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
    HullVertex *m_vertices[3];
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
  hkSimdFloat32 getEdgeLengths() const;
};
// src: PC_PDB_2019 0x14182a7b0
hkSimdFloat32 hkgpConvexHullImpl::getEdgeLengths() const {
  hkSimdFloat32 length;
  length.setZero();
  switch (m_dimensions) {
  case 1: {
    const HullVertex *v = m_mesh.vertices.first;
    hkVector4f delta;
    delta.setSub(v->m_source, v->m_next->m_source);
    length = delta.length<3>();
    break;
  }
  case 2: {
    hkArray<hkVector4f> vertices;
    hkVector4f *out = vertices.expandBy(m_mesh.vertices.count);
    for (const HullVertex *v = m_mesh.vertices.first; v; v = v->m_next)
      *out++ = v->m_source;
    for (int j = vertices.getSize() - 1, i = 0; i < vertices.getSize();
         j = i++) {
      const hkVector4f &current = vertices[i];
      hkVector4f delta;
      delta.setSub(vertices[j], current);
      length.add(delta.length<3>());
    }
    break;
  }
  case 3:
    for (const HullTriangle *tri = m_mesh.triangles.first; tri;
         tri = tri->m_next) {
      for (int i = 0; i < 3; ++i) {
        const hkUlong &link = tri->m_links[i];
        const HullVertex *start = tri->m_vertices[i];
        // The two-bit fields of 9 give the next vertex in cyclic order.
        const HullVertex *end = tri->m_vertices[(hkLong(9) >> ((i & 255) * 2)) & 3];

        bool reverse = false;
        for (int axis = 0; axis < 3; ++axis) {
          if (start->m_x[axis] < end->m_x[axis])
            break;
          if (start->m_x[axis] > end->m_x[axis]) {
            reverse = true;
            break;
          }
        }
        // Count a shared edge once and omit edges internal to a plane.
        if (reverse && (link & ~hkUlong(3)))
          continue;
        if (tri->m_plane.m_index != -1 &&
            tri->m_plane.m_index ==
                reinterpret_cast<const HullTriangle *>(link & ~hkUlong(3))
                    ->m_plane.m_index)
          continue;

        length.add(start->m_source.distanceTo(end->m_source));
      }
    }
  }
  return length;
}
}   // namespace ns_hkgpConvexHullImpl_getEdgeLengths

// @f4 0x14182ab70
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpConvexHullImpl_getOrientedBoundingBox {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree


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
    HullVertex *m_vertices[3];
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
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
  void getOrientedBoundingBox(hkVector4f &, hkTransformf &) const;
  hkSimdFloat32 getOrientedRectangle(const hkVector4f &, hkVector4f &,
                                     hkTransformf &) const;
  hkSimdFloat32 getSpan(const hkVector4f &axis, hkSimdFloat32 &minBound,
                        hkSimdFloat32 &maxBound) const;
};

extern const char string_1507[], string_1508[];
// src: PC_PDB_2019 0x14182ab70
void hkgpConvexHullImpl::getOrientedBoundingBox(
    hkVector4f &halfExtents, hkTransformf &worldTransform) const {
  if (m_dimensions < 3) {
    getOrientedRectangle(m_projectionPlane, halfExtents, worldTransform);
    return;
  }
  if (!m_hasIndexing) {
    char text[512];
    hkErrStream stream(text, sizeof(text));
    stream << "No index available (" << m_uid << string_1507;
    if (hkError::messageError(0x79f9d886, text, string_1508, 358))
      __debugbreak();
  }
  hkSimdFloat32 bestDepth = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  hkSimdFloat32 bestVolume = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
  for (int i = 0; i < m_planes.getSize(); ++i) {
    hkSimdFloat32 dBounds[2];
    const hkSimdFloat32 depth = getSpan(m_planes[i], dBounds[0], dBounds[1]);
    if (depth < bestDepth) {
      const hkSimdFloat32 newDepth = depth;
      hkVector4f extents;
      hkTransformf xform;
      hkSimdFloat32 area = getOrientedRectangle(m_planes[i], extents, xform);
      hkSimdFloat32 volume = area * (dBounds[1] - dBounds[0]);
      if (volume < bestVolume) {
        bestVolume = volume;
        bestDepth = newDepth;
        halfExtents = extents;
        halfExtents.setComponent<2>(newDepth);
        worldTransform = xform;
      }
    }
  }
  hkSimdFloat32 halfDepth = halfExtents.getComponent<2>() *
                            hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
  halfExtents.setComponent<2>(halfDepth);
  worldTransform.getTranslation().addMul(
      -halfDepth, worldTransform.getRotation().getColumn<2>());
}
}   // namespace ns_hkgpConvexHullImpl_getOrientedBoundingBox
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14182b5b0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpConvexHullImpl_getSpan {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatHalf hkMath_hkSse_floatHalf
#define hkSse_floatThree hkMath_hkSse_floatThree


class hkFourTransposedPointsf;
class hkGeometryProcessing {
public:
  static void buildTransposedArray(const hkArray<hkVector4f>&, hkArray<hkFourTransposedPointsf>&);
  static void getSupportingVertex(const hkArrayBase<hkFourTransposedPointsf>&, const hkVector4f&, hkVector4f&);
};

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
    HullVertex *m_vertices[3];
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
  hkTransformf m_localTransform;
  hkVector4f m_inertia;
  hkMatrix3f m_inertiaMatrix;
  hkSimdFloat32 m_volume, m_surface;
  int m_dimensions, m_pid;
  unsigned m_uid;
  bool m_hasMassProperties, m_degeneratedMassProperties, m_hasIndexing;
  hkSimdFloat32 getSpan(const hkVector4f& axis, hkSimdFloat32& minBound, hkSimdFloat32& maxBound) const;
};

// src: PC_PDB_2019 0x14182b5b0
hkSimdFloat32 hkgpConvexHullImpl::getSpan(const hkVector4f& axis, hkSimdFloat32& minBound, hkSimdFloat32& maxBound) const {
  hkVector4f negAxis, maxSv, minSv;
  negAxis.setNeg<4>(axis);
    if (!m_supportCache.getSize()) {
      hkArray<hkVector4f> vertices;
      hkVector4f *out = vertices.expandBy(m_mesh.vertices.count);
      for (const HullVertex *v = m_mesh.vertices.first; v; v = v->m_next)
        *out++ = v->m_source;
      hkGeometryProcessing::buildTransposedArray(vertices, m_supportCache);
    }
  hkGeometryProcessing::getSupportingVertex(m_supportCache, axis, maxSv);
    if (!m_supportCache.getSize()) {
      hkArray<hkVector4f> vertices;
      hkVector4f *out = vertices.expandBy(m_mesh.vertices.count);
      for (const HullVertex *v = m_mesh.vertices.first; v; v = v->m_next)
        *out++ = v->m_source;
      hkGeometryProcessing::buildTransposedArray(vertices, m_supportCache);
    }
  hkGeometryProcessing::getSupportingVertex(m_supportCache, negAxis, minSv);
  maxBound = axis.dot<3>(maxSv);
  minBound = axis.dot<3>(minSv);
  return maxBound - minBound;
}
}   // namespace ns_hkgpConvexHullImpl_getSpan
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14182b800
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_getSupportingVertex {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkFourTransposedPointsf;

struct hkGeometryProcessing {
    static void buildTransposedArray(const hkArray<hkVector4f, hkContainerHeapAllocator>& verts, hkArray<hkFourTransposedPointsf, hkContainerHeapAllocator>& out);
    static void getSupportingVertex(const hkArrayBase<hkFourTransposedPointsf>& arr, const hkVector4f& dir, hkVector4f& out);
};

struct VertexNode {
    VertexNode* m_next;
    char pad[8];
    hkVector4f m_pos;
};

struct Obj {
    char pad[0x30];
    VertexNode* m_head;
    int m_numVerts;
    char pad2[0x78 - 0x3c];
    hkArray<hkFourTransposedPointsf> m_transposed;

    void hkgpConvexHullImpl_getSupportingVertex(const hkVector4f& dir, hkVector4f& out);
};

void Obj::hkgpConvexHullImpl_getSupportingVertex(const hkVector4f& dir, hkVector4f& out) {
    if (m_transposed.isEmpty()) {
        hkArray<hkVector4f> verts;
        hkVector4f* dst = verts.expandBy(m_numVerts);
        for (VertexNode* n = m_head; n; n = n->m_next) {
            *dst++ = n->m_pos;
        }
        hkGeometryProcessing::buildTransposedArray(verts, m_transposed);
    }
    hkGeometryProcessing::getSupportingVertex(m_transposed, dir, out);
}
}   // namespace ns_hkgpConvexHullImpl_getSupportingVertex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182bb30
namespace ns_hkgpConvexHullImpl_isPointInside {
class hkFourTransposedPointsf;

class hkgpConvexHullImpl {
public:
  struct HullVertex {
    HullVertex *m_next;
    HullVertex *m_prev;
    hkVector4f m_source;
    int m_x[3];
    float m_scratch;
    int m_refs;
    int m_index;
  };
  struct Triangle {
    Triangle *m_next;
    Triangle *m_prev;
    HullVertex *m_vertices[3];
    hkUlong m_links[3];
    struct {
      int m_c[3];
      hkInt64 m_d;
      hkInt64 side(const HullVertex &x) const {
        return (hkInt64)m_c[0] * x.m_x[0] + (hkInt64)m_c[1] * x.m_x[1] +
               (hkInt64)m_c[2] * x.m_x[2] + m_d;
      }
      int m_index;
    } m_plane;
    int m_pid, m_index;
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
      Triangle *first;
      int count;
    } triangles;
  } m_mesh;
  hkArray<HullVertex> m_pendings;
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
  bool isPointInside(const hkVector4f &point, bool usePlanes,
                     float epsilon) const;
};

extern const hkVector4f xmm_45fff80045fff80045fff80045fff800;
extern const char string_1507[], string_1508[];

// src: PC_PDB_2019 0x14182bb30
bool hkgpConvexHullImpl::isPointInside(const hkVector4f &point, bool usePlanes,
                                       float epsilon) const {
  if (!usePlanes) {
    HullVertex x;
    hkVector4f local;
    local.setSub(point, m_origin);
    local.mul(m_scale);
    hkVector4f lower;
    lower.setAll(-8192.0f);
    const bool outside =
        ((local.less(lower).getMask() |
          _mm_movemask_ps(_mm_cmplt_ps(xmm_45fff80045fff80045fff80045fff800.m_quad, local.m_quad))) &
         hkVector4ComparisonMask::MASK_XYZ) != 0;
    hkVector4f clipped;
    clipped.setClamped(local, lower, xmm_45fff80045fff80045fff80045fff800);
    const hkVector4f &half = hkVector4f::getConstant<HK_QUADREAL_INV_2>();
    hkVector4f below, above, rounded;
    below.setSub(clipped, half);
    above.setAdd(clipped, half);
    rounded.setSelect(clipped.lessZero(), below, above);
    hkIntVector xi;
    xi.setConvertF32toS32(rounded);
    xi.store<3>(x.m_x);
    if (outside)
      return false;
    for (const Triangle *t = m_mesh.triangles.first; t; t = t->m_next) {
      if (t->m_plane.side(x) > 0)
        return false;
    }
  } else {
    if (!m_hasIndexing) {
      char message[512];
      hkErrStream out(message, sizeof(message));
      out << "No index available (" << m_uid << string_1507;
      if (hkError::messageError(0x79f9d886, message, string_1508, 358))
        __debugbreak();
    }
    hkSimdFloat32 tolerance;
    tolerance.setFromFloat(epsilon);
    for (int i = 0; i < m_planes.getSize(); ++i) {
      if ((m_planes[i].dot<3>(point) + m_planes[i].getComponent<3>())
              .isGreater(tolerance))
        return false;
    }
  }
  return true;
}
}   // namespace ns_hkgpConvexHullImpl_isPointInside
