// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141822730
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpConvexHullImpl_splitByPlane_hkgpConvexHullImpl_PositionAsSource {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

extern const char string_1515[];
extern const char string_1508[];

class hkgpConvexHullImpl;
class hkgpConvexHull : public hkReferencedObject {
public:
    enum Side { ON_PLANE, POSITIVE, NEGATIVE, CROSSING, INVALID };
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs;
        hkBool m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    };
    struct IUserObject;
    hkgpConvexHullImpl* m_data;
    void* m_userData;
    IUserObject* m_userObject;
    hkgpConvexHull();
    virtual ~hkgpConvexHull();
};

class hkgpConvexHullImpl {
public:
    struct PositionAsSource {};
    struct Vertex {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct Triangle {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUint64 m_links[3];
    };
    template<class T> struct List {
        void* m_allocator;
        T* m_used;
        int m_numUsed;
        unsigned m_uid;
    };
    struct Mesh : hkReferencedObject {
        List<Vertex> m_vertices;
        List<Triangle> m_triangles;
    };

    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull* m_hull;
    Mesh m_mesh;
    char padBeforeProjectionPlane[168];
    hkVector4f m_projectionPlane;
    char padBeforeDimensions[208];
    int m_dimensions;

    int build(const hkVector4f* points, int numPoints, bool forcePlanar, const hkgpConvexHullImpl* domain);
    template<class Source>
    hkgpConvexHull::Side splitByPlane(const hkVector4f& plane, hkgpConvexHull** pos,
                                     hkgpConvexHull** neg, float thickness) const;
};

// src: PC_PDB_2019 0x141822730
template<>
hkgpConvexHull::Side hkgpConvexHullImpl::splitByPlane<hkgpConvexHullImpl::PositionAsSource>(
    const hkVector4f& plane, hkgpConvexHull** pos, hkgpConvexHull** neg, float thickness) const
{
    if (pos) *pos = 0;
    if (neg) *neg = 0;

    switch (m_dimensions) {
    case 2: {
        int numNeg = 0, numPos = 0;
        for (Vertex* v = m_mesh.m_vertices.m_used; v; v = v->m_next) {
            const hkSimdFloat32 distance = plane.dot4xyz1(v->m_source);
            distance.store<1>(&v->m_scratch);
            hkSimdFloat32 magnitude;
            magnitude.setAbs(distance);
            if (magnitude.isLessEqual(hkSimdFloat32::fromFloat(thickness)))
                v->m_scratch = 0;
            else if (v->m_scratch < 0)
                ++numNeg;
            else
                ++numPos;
        }
        if (!numNeg) {
            if (!numPos) return hkgpConvexHull::ON_PLANE;
            return hkgpConvexHull::POSITIVE;
        }
        if (!numPos)
            return hkgpConvexHull::NEGATIVE;

        hkArray<hkVector4f> sides[2];
        // Start with the closing edge of the polygon.
        Vertex* prev = m_mesh.m_vertices.m_used;
        if (prev) {
            while (prev->m_next)
                prev = prev->m_next;
            for (Vertex* v = m_mesh.m_vertices.m_used; v; prev = v, v = v->m_next) {
                const hkVector4f point = v->m_source;
                if (prev->m_scratch * v->m_scratch < 0) {
                    hkSimdFloat32 alpha;
                    alpha.setFromFloat(prev->m_scratch / (prev->m_scratch - v->m_scratch));
                    hkVector4f split;
                    split.setInterpolate(prev->m_source, point, alpha);
                    sides[0].pushBack(split);
                    sides[1].pushBack(split);
                }
                if (v->m_scratch <= 0) sides[0].pushBack(point);
                if (v->m_scratch >= 0) sides[1].pushBack(point);
            }
        }
        if (neg) {
            *neg = new hkgpConvexHull;
            (*neg)->m_data->m_config = m_config;
            (*neg)->m_data->m_projectionPlane = m_projectionPlane;
            if ((*neg)->m_data->build(sides[0].begin(), sides[0].getSize(), true, this) != m_dimensions) {
                delete *neg;
                *neg = 0;
            }
        }
        if (pos) {
            *pos = new hkgpConvexHull;
            (*pos)->m_data->m_config = m_config;
            (*pos)->m_data->m_projectionPlane = m_projectionPlane;
            if ((*pos)->m_data->build(sides[1].begin(), sides[1].getSize(), true, this) != m_dimensions) {
                delete *pos;
                *pos = 0;
            }
        }
        return hkgpConvexHull::CROSSING;
    }
    case 3: {
        hkSimdFloat32 tolerance = hkSimdFloat32::fromFloat(thickness);
        hkSimdFloat32 low;
        low.setZero();
        hkSimdFloat32 high = hkSimdFloat32::convert(_mm_setzero_ps());
        int numNeg = 0, numPos = 0;
        for (Vertex* v = m_mesh.m_vertices.m_used; v; v = v->m_next) {
            const hkSimdFloat32 distance = plane.dot4xyz1(v->m_source);
            if (!v->m_prev) {
                low = distance;
                high = distance;
            } else {
                low.setMin(distance, low);
                high.setMax(distance, high);
            }
            hkSimdFloat32 magnitude;
            magnitude.setAbs(distance);
            if (magnitude.isLess(tolerance)) {
                v->m_scratch = 0;
            } else {
                v->m_scratch = distance.getReal();
                if (distance.isGreaterZero())
                    ++numPos;
                else
                    ++numNeg;
            }
        }
        if (numPos && numNeg) {
            hkArray<hkVector4f> posv, negv;
            hkSimdFloat32 loAbs, hiAbs, nearest;
            loAbs.setAbs(low);
            hiAbs.setAbs(high);
            nearest.setMin(loAbs, hiAbs);
            if (nearest.isLessEqual(tolerance) | (high - low).isLessEqual(tolerance)) {
                const hkSimdFloat32 mid = (low + high) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
                return mid.isLessZero() ? hkgpConvexHull::NEGATIVE : hkgpConvexHull::POSITIVE;
            }
            posv.reserve(numPos + m_mesh.m_vertices.m_numUsed / 4);
            negv.reserve(numNeg + m_mesh.m_vertices.m_numUsed / 4);
            for (Vertex* v = m_mesh.m_vertices.m_used; v; v = v->m_next) {
                if (v->m_scratch == 0) {
                    posv.pushBack(v->m_source);
                    negv.pushBack(v->m_source);
                } else if (v->m_scratch > 0) {
                    posv.pushBack(v->m_source);
                } else {
                    negv.pushBack(v->m_source);
                }
            }
            // Traverse each crossing edge from its positive endpoint.
            for (Triangle* t = m_mesh.m_triangles.m_used; t; t = t->m_next) {
                for (int i = 0; i < 3; ++i) {
                    Vertex* a = t->m_vertices[i];
                    if (a->m_scratch > 0) {
                        // Two bits per corner select the next vertex in cyclic order.
                        Vertex* b = t->m_vertices[(9LL >> (i << 1)) & 3];
                        if (b->m_scratch * a->m_scratch < 0) {
                            const hkVector4f start = a->m_source;
                            const hkVector4f end = b->m_source;
                            hkSimdFloat32 alpha;
                            alpha.setFromFloat(a->m_scratch / (a->m_scratch - b->m_scratch));
                            hkVector4f split;
                            split.setInterpolate(start, end, alpha);
                            posv.pushBack(split);
                            negv.pushBack(split);
                        }
                    }
                }
            }
            if (pos) {
                *pos = new hkgpConvexHull;
                (*pos)->m_data->m_config = m_config;
            }
            if (neg) {
                *neg = new hkgpConvexHull;
                (*neg)->m_data->m_config = m_config;
            }
            const bool posOK = pos &&
                (*pos)->m_data->build(posv.begin(), posv.getSize(), false, this) == m_dimensions;
            const bool negOK = neg &&
                (*neg)->m_data->build(negv.begin(), negv.getSize(), false, this) == m_dimensions;
            if (!posOK && pos) {
                delete *pos;
                *pos = 0;
            }
            if (!negOK && neg) {
                delete *neg;
                *neg = 0;
            }
            return hkgpConvexHull::CROSSING;
        }
        if (numNeg > numPos)
            return hkgpConvexHull::NEGATIVE;
        if (numPos) return hkgpConvexHull::POSITIVE;
        return hkgpConvexHull::ON_PLANE;
    }
    default: {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << string_1515;
        if (hkError::messageError(0x3a86e3ef, assertBuf, string_1508, 2426))
            __debugbreak();
        return hkgpConvexHull::INVALID;
    }
    }
}
}   // namespace ns_hkgpConvexHullImpl_splitByPlane_hkgpConvexHullImpl_PositionAsSource
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x14182e2e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_simplify {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern const char string_1506[], string_1507[], string_1508[];
class hkFourTransposedPointsf;

class hkgpConvexHull {
public:
    struct SimplifyConfig {
        int m_maxVertices;
        hkBool m_ensureContainment;
        float m_minArea, m_minEdgeLength;
        hkBool m_removeUnreferencedVertices, m_forceRebuild;
    };
    struct BuildConfig {
        hkBool m_allowLowerDimensions, m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices, m_buildIndices, m_buildMassProperties, m_sortInputs;
        hkBool m_internalInputs, m_checkForDegeneratedMassProperties, m_ensurePlaneEnclosing;
    };
};

class hkgpConvexHullImpl {
public:
    struct PositionAsTransform;
    struct Vertex {
        Vertex *m_next, *m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs, m_index;
    };
    struct Triangle {
        Triangle *m_next, *m_prev;
        Vertex *m_vertices[3];
        unsigned __int64 m_links[3];
    };
    template<class T> struct MeshList {
        void *m_allocator;
        T *m_first;
        int m_count;
    };
    struct Mesh : hkReferencedObject {
        MeshList<Vertex> m_vertices;
        MeshList<Triangle> m_triangles;
    };
    hkgpConvexHull::BuildConfig m_config;
    hkgpConvexHull *m_hull;
    Mesh m_mesh;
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

    bool decimateVertices(int numVerticesToKeep, bool containment, bool useCgo);
    int build(const hkVector4f *points, int numPoints, bool forcePlanar, const hkgpConvexHullImpl *domain);
    template<class Transform> void buildIndices();
    template<class Transform> hkResult buildMassProperties();
    template<class Count, class Index> int generateIndexedFaces(hkArray<Count>& vpf, hkArray<Index>& vi,
                                                                bool useSourceIndex, bool maximizeArea);
    hkResult simplify(const hkgpConvexHull::SimplifyConfig& config);

    __forceinline void getPositions(hkArray<hkVector4f>& points) const {
        hkVector4f *out = points.expandBy(m_mesh.m_vertices.m_count);
        for (Vertex *v = m_mesh.m_vertices.m_first; v; v = v->m_next)
            *out++ = v->m_source;
    }
};

// src: PC_PDB_2019 0x14182e2e0
hkResult hkgpConvexHullImpl::simplify(const hkgpConvexHull::SimplifyConfig& config) {
    const bool hadMassProperties = m_hasMassProperties;
    const bool hadIndexing = m_hasIndexing;
    bool rebuild = config.m_forceRebuild;
    switch (m_dimensions) {
    case 0:
    case 1:
    case 2:
        break;
    case 3: {
        if (config.m_maxVertices >= 4) {
            int count = m_mesh.m_vertices.m_count;
            decimateVertices(config.m_maxVertices, config.m_ensureContainment, false);
            rebuild = m_mesh.m_vertices.m_count != count;
        }

        if (config.m_minArea > 0) {
            const hkSimdFloat32 area = hkSimdFloat32::fromFloat(config.m_minArea);
            const hkSimdFloat32 threshold = area + area;
            Triangle *face;
            do {
                hkSimdFloat32 smallest = threshold;
                face = 0;
                for (Triangle *t = m_mesh.m_triangles.m_first; t; t = t->m_next) {
                    hkVector4f ab, ac, normal;
                    ab.setSub(t->m_vertices[1]->m_source, t->m_vertices[0]->m_source);
                    ac.setSub(t->m_vertices[2]->m_source, t->m_vertices[0]->m_source);
                    normal.setCross(ab, ac);
                    hkSimdFloat32 magnitude = normal.length<3>();
                    if (magnitude.isLess(smallest)) {
                        smallest = magnitude;
                        face = t;
                    }
                }
                if (face) {
                    Vertex **verts = face->m_vertices;
                    int longest = 0;
                    hkSimdFloat32 length = verts[0]->m_source.distanceToSquared(verts[1]->m_source);
                    for (int i = 1; i < 3; ++i) {
                        hkSimdFloat32 d = verts[i]->m_source.distanceToSquared(verts[(i + 1) % 3]->m_source);
                        if (d.isGreater(length)) {
                            length = d;
                            longest = i;
                        }
                    }
                    if (longest == 0)
                        verts[2]->m_index = -1;
                    else if (longest == 1)
                        verts[0]->m_index = -1;
                    else
                        verts[1]->m_index = -1;
                    hkArray<hkVector4f> points;
                    points.reserve(m_mesh.m_vertices.m_count);
                    for (Vertex *v = m_mesh.m_vertices.m_first; v; v = v->m_next)
                        if (v->m_index != -1)
                            points.pushBack(v->m_source);
                    if (build(points.begin(), points.getSize(), false, 0) == 3)
                        buildIndices<PositionAsTransform>();
                    rebuild = true;
                }
            } while (face && m_dimensions == 3);
        }

        if (config.m_removeUnreferencedVertices && m_dimensions == 3) {
            if (!m_hasIndexing) {
                char buffer[512];
                hkErrStream stream(buffer, sizeof(buffer));
                stream << string_1506 << m_uid << string_1507;
                if (hkError::messageError(0x79f9d886, buffer, string_1508, 358))
                    __debugbreak();
            }
            hkArray<int> verticesPerFace, vertexIndices, usedIndices;
            do {
                verticesPerFace.clear();
                vertexIndices.clear();
                usedIndices.clear();
                generateIndexedFaces(verticesPerFace, vertexIndices, false, false);
                for (int i = 0; i < vertexIndices.getSize(); ++i)
                    if (usedIndices.indexOf(vertexIndices[i]) == -1)
                        usedIndices.pushBack(vertexIndices[i]);
                if (usedIndices.getSize() >= m_mesh.m_vertices.m_count)
                    break;
                rebuild = true;
                hkArray<hkVector4f> old_points, new_points;
                getPositions(old_points);
                new_points.setSize(usedIndices.getSize());
                for (int i = 0; i < usedIndices.getSize(); ++i)
                    new_points[i] = old_points[usedIndices[i]];
                if (build(new_points.begin(), new_points.getSize(), false, 0) == 3)
                    buildIndices<PositionAsTransform>();
            } while (m_dimensions == 3);
        }
        if (rebuild && m_dimensions == 3) {
            hkArray<hkVector4f> points;
            getPositions(points);
            build(points.begin(), points.getSize(), false, 0);
            if (hadIndexing)
                buildIndices<PositionAsTransform>();
            if (hadMassProperties) {
                // Q14: A named result shares the slot vacated by the indexing flag.
                const hkResult massResult = buildMassProperties<PositionAsTransform>();
            }
        }
        break;
    }
    default:
        return HK_FAILURE;
    }
    return HK_SUCCESS;
}
}   // namespace ns_hkgpConvexHullImpl_simplify
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
