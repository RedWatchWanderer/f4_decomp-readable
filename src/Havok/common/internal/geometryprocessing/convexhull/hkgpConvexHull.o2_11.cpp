// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141818cc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHull_isVertexUsed {
// src: PC_PDB_2019 0x141818cc0 (hkgpConvexHull::isVertexUsed, hkgpconvexhull.cpp:1904-1911 per the PDB line map);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:260
// 0.5 splat constant bound as g_vectorfConstants_18_m128_f32_0 (shared game constant); int conversion is hkIntVector::setConvertF32toS32 (2014 SDK hkSseIntVector.inl:1289-1299)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

extern const hkVector4f g_vectorfConstants_18_m128_f32_0;
struct hkgpConvexHullImpl
{
    struct Vertex
    {
        Vertex* m_next;
        Vertex* m_prev;
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
    char m_pad0[0x30];
    Vertex* m_first;
    char m_pad1[0x110 - 0x38];
    hkVector4f m_origin;
    hkVector4f m_scale;
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkBool isVertexUsed(const hkVector4f& point) const;
    hkgpConvexHullImpl* m_data;
};

hkBool hkgpConvexHull::isVertexUsed(const hkVector4f& point) const
{
    hkgpConvexHullImpl::Vertex x;
    const hkgpConvexHullImpl* h = m_data;
    hkVector4f t;
    t.setSub(point, h->m_origin);
    t.mul(h->m_scale);
    hkVector4f hi; hi.setAll(8191.0f);
    hkVector4f lo; lo.setAll(-8192.0f);
    t.setSelect(t.less(hi), t, hi);
    t.setMax(lo, t);
    hkVector4f zero; zero.setZero();
    hkVector4fComparison neg = t.less(zero);
    hkVector4f up = t;
    t.sub(g_vectorfConstants_18_m128_f32_0);
    up.add(g_vectorfConstants_18_m128_f32_0);
    t.setSelect(neg, t, up);
    hkIntVector iv;
    iv.setConvertF32toS32(t);
    iv.store<3>((hkUint32*)x.m_x);
    for (const hkgpConvexHullImpl::Vertex* v = h->m_first; v; v = v->m_next)
    {
        if (x.m_x[0] == v->m_x[0] && x.m_x[1] == v->m_x[1])
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_hkgpConvexHull_isVertexUsed
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141819cc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHull_getNearestVertex {
// Layout copy of the PDB types (PC_PDB_2019 via hklayout, hkgpconvexhullinternals.h) reduced to the members used.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkgpListItem
{
    hkgpListItem* m_next;   // 0x0
    hkgpListItem* m_prev;   // 0x8
};
struct hkgpList
{
    void* m_allocator;       // 0x0
    hkgpListItem* m_used;    // 0x8
    int m_numUsed;           // 0x10
    int m_uid;               // 0x14
};
class hkgpMeshBase : public hkReferencedObject
{
public:
    hkgpList m_vertices;   // 0x10
    hkgpList m_triangles;  // 0x28
};
struct hkgpBuildConfig
{
    hkBool m_allowLowerDimensions;
    hkBool m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices;
    hkBool m_buildIndices;
    hkBool m_buildMassProperties;
    hkBool m_sortInputs;
    hkBool m_internalInputs;
    hkBool m_checkForDegeneratedMassProperties;
    hkBool m_ensurePlaneEnclosing;
};
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};
class hkgpConvexHull;
class hkgpConvexHullImpl
{
public:
    struct hkgpConvexHullImpl_Vertex : public hkgpListItem
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    struct PositionAsSource
    {
        static inline void get(const hkgpConvexHullImpl*, const hkgpConvexHullImpl_Vertex* v, hkVector4f& out)
        {
            out = v->m_source;
        }
    };
    struct PositionAsTransform
    {
        static inline void get(const hkgpConvexHullImpl* hull, const hkgpConvexHullImpl_Vertex* v, hkVector4f& out)
        {
            hkIntVector iv;
            iv.loadNotAligned<3>(reinterpret_cast<const hkUint32*>(v->m_x));
            hkVector4f tmp;
            iv.convertS32ToF32(tmp);
            tmp.zeroComponent<3>();
            tmp.mul(hull->m_scaleInv);
            tmp.add(hull->m_origin);
            out = tmp;
        }
    };
    template <typename POSITION>
    __forceinline void getNearestVertex(const hkVector4f& point, hkVector4f& vertexOut, hkSimdFloat32& best) const
    {
        best = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
        vertexOut = point;
        for (const hkgpListItem* it = m_mesh.m_vertices.m_used; it; it = it->m_next)
        {
            const hkgpConvexHullImpl_Vertex* v = static_cast<const hkgpConvexHullImpl_Vertex*>(it);
            hkVector4f p;
            POSITION::get(this, v, p);
            const hkSimdFloat32 dist = point.distanceToSquared(p);
            if (dist < best)
            {
                best = dist;
                POSITION::get(this, v, vertexOut);
            }
        }
    }
    hkgpBuildConfig m_config;   // 0x0
    hkgpConvexHull* m_hull;     // 0x10
    hkgpMeshBase m_mesh;        // 0x18
    hkArray<hkgpConvexHullImpl_Vertex,hkContainerHeapAllocator> m_pendings;   // 0x58
    hkArray<hkVector4f,hkContainerHeapAllocator> m_planes;   // 0x68
    hkArray<hkFourTransposedPointsf,hkContainerHeapAllocator> m_supportCache;   // 0x78
    hkVector4f m_centroids[2];   // 0x90
    hkAabb m_boundingBoxes[2];   // 0xb0
    hkVector4f m_projectionAxis;   // 0xf0
    hkVector4f m_projectionPlane;  // 0x100
    hkVector4f m_origin;     // 0x110
    hkVector4f m_scale;      // 0x120
    hkVector4f m_scaleInv;   // 0x130
    hkTransformf m_localTransform;   // 0x140
    hkVector4f m_inertia;    // 0x180
    hkMatrix3f m_inertiaMatrix;   // 0x190
    hkSimdFloat32 m_volume;  // 0x1c0
    hkSimdFloat32 m_surface; // 0x1d0
    int m_dimensions;        // 0x1e0
    int m_pid;               // 0x1e4
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;   // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee
};
typedef char hkl_size0[sizeof(hkgpConvexHullImpl) == 496 ? 1 : -1];
typedef char hkl_o1[offsetof(hkgpConvexHullImpl, m_origin) == 0x110 ? 1 : -1];
typedef char hkl_o2[offsetof(hkgpConvexHullImpl, m_scaleInv) == 0x130 ? 1 : -1];
typedef char hkl_o3[offsetof(hkgpConvexHullImpl, m_mesh) + 0x10 + 8 == 0x30 ? 1 : -1];

class hkgpConvexHull : public hkReferencedObject
{
public:
    enum Inputs
    {
        SOURCE_VERTICES,
        INTERNAL_VERTICES
    };
    void getNearestVertex(Inputs inputs, const hkVector4f& point, hkVector4f& vertexOut) const;
    hkgpConvexHullImpl* m_data;   // 0x10
};

// src: PC_PDB_2019 0x141819cc0 (hkgpConvexHull::getNearestVertex, hkgpconvexhull.cpp:2210-2215 per the PDB line map);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:371
void hkgpConvexHull::getNearestVertex(Inputs inputs, const hkVector4f& point, hkVector4f& vertexOut) const
{
    hkSimdFloat32 best;
    if (inputs == SOURCE_VERTICES)
    {
        m_data->getNearestVertex<hkgpConvexHullImpl::PositionAsSource>(point, vertexOut, best);
    }
    else
    {
        m_data->getNearestVertex<hkgpConvexHullImpl::PositionAsTransform>(point, vertexOut, best);
    }
}
}   // namespace ns_hkgpConvexHull_getNearestVertex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141819df0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHull_getFarthestVertex {
// Layout copy of the PDB types (PC_PDB_2019 via hklayout, hkgpconvexhullinternals.h) reduced to the members used.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkgpListItem
{
    hkgpListItem* m_next;   // 0x0
    hkgpListItem* m_prev;   // 0x8
};
struct hkgpList
{
    void* m_allocator;       // 0x0
    hkgpListItem* m_used;    // 0x8
    int m_numUsed;           // 0x10
    int m_uid;               // 0x14
};
class hkgpMeshBase : public hkReferencedObject
{
public:
    hkgpList m_vertices;   // 0x10
    hkgpList m_triangles;  // 0x28
};
struct hkgpBuildConfig
{
    hkBool m_allowLowerDimensions;
    hkBool m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices;
    hkBool m_buildIndices;
    hkBool m_buildMassProperties;
    hkBool m_sortInputs;
    hkBool m_internalInputs;
    hkBool m_checkForDegeneratedMassProperties;
    hkBool m_ensurePlaneEnclosing;
};
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};
class hkgpConvexHull;
class hkgpConvexHullImpl
{
public:
    struct hkgpConvexHullImpl_Vertex : public hkgpListItem
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    struct PositionAsSource
    {
        static inline void get(const hkgpConvexHullImpl*, const hkgpConvexHullImpl_Vertex* v, hkVector4f& out)
        {
            out = v->m_source;
        }
    };
    struct PositionAsTransform
    {
        static inline void get(const hkgpConvexHullImpl* hull, const hkgpConvexHullImpl_Vertex* v, hkVector4f& out)
        {
            hkIntVector iv;
            iv.loadNotAligned<3>(reinterpret_cast<const hkUint32*>(v->m_x));
            hkVector4f tmp;
            iv.convertS32ToF32(tmp);
            tmp.zeroComponent<3>();
            tmp.mul(hull->m_scaleInv);
            tmp.add(hull->m_origin);
            out = tmp;
        }
    };
    template <typename POSITION>
    __forceinline void getFarthestVertex(const hkVector4f& point, hkVector4f& vertexOut) const
    {
        vertexOut = point;
        hkSimdFloat32 best;
        best.setZero();
        for (const hkgpListItem* it = m_mesh.m_vertices.m_used; it; it = it->m_next)
        {
            const hkgpConvexHullImpl_Vertex* v = static_cast<const hkgpConvexHullImpl_Vertex*>(it);
            hkVector4f p;
            POSITION::get(this, v, p);
            const hkSimdFloat32 dist = point.distanceToSquared(p);
            if (dist > best)
            {
                best = dist;
                POSITION::get(this, v, vertexOut);
            }
        }
    }
    hkgpBuildConfig m_config;   // 0x0
    hkgpConvexHull* m_hull;     // 0x10
    hkgpMeshBase m_mesh;        // 0x18
    hkArray<hkgpConvexHullImpl_Vertex,hkContainerHeapAllocator> m_pendings;   // 0x58
    hkArray<hkVector4f,hkContainerHeapAllocator> m_planes;   // 0x68
    hkArray<hkFourTransposedPointsf,hkContainerHeapAllocator> m_supportCache;   // 0x78
    hkVector4f m_centroids[2];   // 0x90
    hkAabb m_boundingBoxes[2];   // 0xb0
    hkVector4f m_projectionAxis;   // 0xf0
    hkVector4f m_projectionPlane;  // 0x100
    hkVector4f m_origin;     // 0x110
    hkVector4f m_scale;      // 0x120
    hkVector4f m_scaleInv;   // 0x130
    hkTransformf m_localTransform;   // 0x140
    hkVector4f m_inertia;    // 0x180
    hkMatrix3f m_inertiaMatrix;   // 0x190
    hkSimdFloat32 m_volume;  // 0x1c0
    hkSimdFloat32 m_surface; // 0x1d0
    int m_dimensions;        // 0x1e0
    int m_pid;               // 0x1e4
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;   // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee
};
typedef char hkl_size0[sizeof(hkgpConvexHullImpl) == 496 ? 1 : -1];
typedef char hkl_o1[offsetof(hkgpConvexHullImpl, m_origin) == 0x110 ? 1 : -1];
typedef char hkl_o2[offsetof(hkgpConvexHullImpl, m_scaleInv) == 0x130 ? 1 : -1];
typedef char hkl_o3[offsetof(hkgpConvexHullImpl, m_mesh) + 0x10 + 8 == 0x30 ? 1 : -1];

class hkgpConvexHull : public hkReferencedObject
{
public:
    enum Inputs
    {
        SOURCE_VERTICES,
        INTERNAL_VERTICES
    };
    void getFarthestVertex(Inputs inputs, const hkVector4f& point, hkVector4f& vertexOut) const;
    hkgpConvexHullImpl* m_data;   // 0x10
};

// src: PC_PDB_2019 0x141819df0 (hkgpConvexHull::getFarthestVertex, hkgpconvexhull.cpp:2210-2215 per the PDB line map);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:371
void hkgpConvexHull::getFarthestVertex(Inputs inputs, const hkVector4f& point, hkVector4f& vertexOut) const
{
    if (inputs == SOURCE_VERTICES)
    {
        m_data->getFarthestVertex<hkgpConvexHullImpl::PositionAsSource>(point, vertexOut);
    }
    else
    {
        m_data->getFarthestVertex<hkgpConvexHullImpl::PositionAsTransform>(point, vertexOut);
    }
}
}   // namespace ns_hkgpConvexHull_getFarthestVertex
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141820270
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_generateIndexedFaces_unsigned_char_unsigned_short {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141820270, hkgpConvexHullImpl::generateIndexedFaces<unsigned char,unsigned short>, hkgpConvexHullInternals.h:2065-2143);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:423.
// Edge shape after Havok 2014.1 SDK Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:66-104 (null() local static at :79, next() at :86, link() at :104).
// hkAlgorithm::quickSort: SDK Common/Base/Algorithm/Sort/hkSort.h:180, hkSort.inl:142.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

namespace hkAlgorithm
{
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template<typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess)   // SDK hkSort.h:180 HK_FORCE_INLINE
    {
        if (iSize > 1)
        {
            int low = 0;
            int high = iSize - 1;
            quickSortRecursive(pArr, low, high, cmpLess);
        }
    }
}

struct hkgpConvexHullImpl
{
    struct Item
    {
        Item* m_next;
        Item* m_prev;
    };
    struct Vertex : public Item
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    struct Plane
    {
        int m_c[3];
        __int64 m_d;
        int m_index;           // 0x18
    };
    struct Triangle : public Item
    {
        struct SortByPlaneId
        {
            bool operator()(const Triangle* a, const Triangle* b) const { return a->m_plane.m_index < b->m_plane.m_index; }
        };
        Vertex* vertex(int i) const { return m_vertices[i]; }     // hkgpAbstractMesh.h:101
        Vertex*& vertex(int i) { return m_vertices[i]; }          // hkgpAbstractMesh.h:102
        hkUlong link(int i) const { return m_links[i]; }          // hkgpAbstractMesh.h:103
        Vertex* m_vertices[3];            // 0x10
        hkUlong m_links[3];               // 0x28
        Plane m_plane;                    // 0x40
        int m_pid;                        // 0x60
        int m_index;                      // 0x64
    };
    // hkgpTopology.h:66-215 (null/next/link/nextCcw/start/operators)
    struct Edge
    {
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline const Edge& null();   // hkgpTopology.h:79, defined below
        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(hkUlong id) { m_index = (hkUint32)(id & 3); id = hkClearBits(id, 3); m_triangle = *(Triangle**)&id; }
        __forceinline Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
        __forceinline Edge nextCcw() const { return link().next(); }
        __forceinline Vertex*& start() const { return m_triangle->vertex(m_index); }
        __forceinline bool isValid() const { return m_triangle != 0; }
        Triangle* m_triangle;
        hkUint32 m_index;
    };
    struct List
    {
        void* m_allocator;   // 0x0
        Item* m_used;        // 0x8
        int m_numUsed;       // 0x10
        unsigned m_uid;      // 0x14
    };

    char m_pad0[0x28];       // 0x0
    List m_vertices;         // 0x28
    List m_triangles;        // 0x40
    char m_pad1[0x68 - 0x58];
    hkArray<hkVector4f> m_planes;   // 0x68
    char m_pad2[0x1e0 - 0x78];
    int m_dimensions;        // 0x1e0
    int m_pid;               // 0x1e4
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;           // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee

    template<class T0, class T1> int generateIndexedFaces(hkArray<T0>& vpf, hkArray<T1>& vi, bool useSourceIndex, bool maximizeArea) throw();
};

extern unsigned int hkgpTopology_Edge_local_static_guard;
extern hkgpConvexHullImpl::Edge hkgpTopology_Edge_e;

// hkgpTopology.h:79 null(): a function-local static, spelled out against the game's data.
__forceinline const hkgpConvexHullImpl::Edge& hkgpConvexHullImpl::Edge::null()
{
    if (!(hkgpTopology_Edge_local_static_guard & 1))
    {
        hkgpTopology_Edge_local_static_guard |= 1;
        hkgpTopology_Edge_e.m_triangle = 0;
        hkgpTopology_Edge_e.m_index = 0;
    }
    return hkgpTopology_Edge_e;
}

template<class T0, class T1>
int hkgpConvexHullImpl::generateIndexedFaces(hkArray<T0>& vpf, hkArray<T1>& vi, bool useSourceIndex, bool maximizeArea) throw()
{
    int numFaces = 0;
    if (!m_hasIndexing)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "No index available (" << m_uid << ") hkgpConvexHull::buildIndices need to be called before this operation.";
        if (hkError::messageError(0x79f9d886, assertBuf, "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHullInternals.h", 358))
        {
            __debugbreak();
        }
    }

    vpf.clear();
    vpf.reserve(m_planes.getSize());
    vi.clear();
    vi.reserve(m_vertices.m_numUsed * 3);

    if (m_dimensions == 3)
    {
        hkArray<Triangle*> triangles;
        triangles.reserve(m_triangles.m_numUsed);
        for (Triangle* t = static_cast<Triangle*>(m_triangles.m_used); t; t = static_cast<Triangle*>(t->m_next))
        {
            triangles.pushBackUnchecked(t);
        }
        hkAlgorithm::quickSort(triangles.begin(), triangles.getSize(), Triangle::SortByPlaneId());

        const int numTriangles = triangles.getSize();
        for (int i = 0; i < numTriangles; ++i)
        {
            Triangle* t = triangles[i];
            if (t->m_plane.m_index == numFaces)
            {
                Edge e = Edge::null();
                for (int k = 0; k < 3; ++k)
                {
                    if (Edge(t, k).link().m_triangle->m_plane.m_index != numFaces)
                    {
                        e = Edge(t, k);
                        break;
                    }
                }
                if (e.isValid())
                {
                    int count = 0;
                    const Vertex* start = e.start();
                    do
                    {
                        ++count;
                        if (useSourceIndex)
                        {
                            vi.pushBack(e.start()->m_source.getInt24W());
                        }
                        else
                        {
                            vi.pushBack(e.start()->m_index);
                        }
                        e = e.next();
                        while (e.link().m_triangle->m_plane.m_index == numFaces)
                        {
                            e = e.nextCcw();
                        }
                    } while (e.start() != start);
                    vpf.pushBack((T0)count);
                    ++numFaces;
                }
            }
        }
    }
    else if (m_dimensions == 2)
    {
        numFaces = 1;
        const T0 numVerts = (T0)m_vertices.m_numUsed;
        vpf.pushBack(numVerts);
        if (useSourceIndex)
        {
            for (const Vertex* v = static_cast<const Vertex*>(m_vertices.m_used); v; v = static_cast<const Vertex*>(v->m_next))
            {
                vi.pushBack((T1)v->m_source.getInt24W());
            }
        }
        else
        {
            for (int i = 0; i < m_vertices.m_numUsed; ++i)
            {
                vi.pushBack((T1)i);
            }
        }
    }

    if (maximizeArea && numFaces)
    {
        hkArray<Vertex*> vtx;
        T1* indices = vi.begin();
        vtx.reserve(m_vertices.m_numUsed);
        for (Vertex* v = static_cast<Vertex*>(m_vertices.m_used); v; v = static_cast<Vertex*>(v->m_next))
        {
            vtx.pushBack(v);
        }
        for (int f = 0; f < vpf.getSize(); ++f)
        {
            const int n = vpf[f];
            if (n >= 3)
            {
                __int64 maxArea = -1;
                int best = -1;
                for (int i = 0; i < n; ++i)
                {
                    const Vertex* p2 = vtx[indices[(i + 2) % n]];
                    const Vertex* p1 = vtx[indices[(i + 1) % n]];
                    const Vertex* p0 = vtx[indices[i]];
                    const int d1x = p1->m_x[0] - p0->m_x[0];
                    const int d1y = p1->m_x[1] - p0->m_x[1];
                    const int d1z = p1->m_x[2] - p0->m_x[2];
                    const int d2x = p2->m_x[0] - p0->m_x[0];
                    const int d2y = p2->m_x[1] - p0->m_x[1];
                    const int d2z = p2->m_x[2] - p0->m_x[2];
                    const int cx = d1y * d2z - d1z * d2y;
                    const int cy = d1z * d2x - d1x * d2z;
                    const int cz = d1x * d2y - d1y * d2x;
                    const __int64 area = (__int64)cx * cx + (__int64)cy * cy + (__int64)cz * cz;
                    if (area > maxArea)
                    {
                        maxArea = area;
                        best = i;
                    }
                }
                if (best > 0)
                {
                    hkInplaceArray<T1, 32> span;
                    T1* dst = indices;
                    span.setSize(best);
                    for (int j = 0; j < best; ++j) span[j] = indices[j];
                    for (int j = best; j < n; ++j) *dst++ = indices[j];
                    for (int j = 0; j < best; ++j) *dst++ = span[j];
                }
            }
            indices += n;
        }
    }
    return numFaces;
}

template int hkgpConvexHullImpl::generateIndexedFaces<unsigned char, unsigned short>(hkArray<unsigned char>& vpf, hkArray<unsigned short>& vi, bool useSourceIndex, bool maximizeArea) throw();
}   // namespace ns_hkgpConvexHullImpl_generateIndexedFaces_unsigned_char_unsigned_short
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141820b20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_generateIndexedFaces_int_int {
// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x141820b20, hkgpConvexHullImpl::generateIndexedFaces<int,int>, hkgpConvexHullInternals.h:2065-2143);
// declaration: Havok 2014.1 SDK Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHull.h:423.
// Edge shape after Havok 2014.1 SDK Common/Internal/GeometryProcessing/Topology/hkgpTopology.h:66-104 (null() local static at :79, next() at :86, link() at :104).
// hkAlgorithm::quickSort: SDK Common/Base/Algorithm/Sort/hkSort.h:180, hkSort.inl:142.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

namespace hkAlgorithm
{
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

    template<typename T, typename L>
    __forceinline void quickSort(T* pArr, int iSize, L cmpLess)   // SDK hkSort.h:180 HK_FORCE_INLINE
    {
        if (iSize > 1)
        {
            int low = 0;
            int high = iSize - 1;
            quickSortRecursive(pArr, low, high, cmpLess);
        }
    }
}

struct hkgpConvexHullImpl
{
    struct Item
    {
        Item* m_next;
        Item* m_prev;
    };
    struct Vertex : public Item
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    struct Plane
    {
        int m_c[3];
        __int64 m_d;
        int m_index;           // 0x18
    };
    struct Triangle : public Item
    {
        struct SortByPlaneId
        {
            bool operator()(const Triangle* a, const Triangle* b) const { return a->m_plane.m_index < b->m_plane.m_index; }
        };
        Vertex* vertex(int i) const { return m_vertices[i]; }     // hkgpAbstractMesh.h:101
        Vertex*& vertex(int i) { return m_vertices[i]; }          // hkgpAbstractMesh.h:102
        hkUlong link(int i) const { return m_links[i]; }          // hkgpAbstractMesh.h:103
        Vertex* m_vertices[3];            // 0x10
        hkUlong m_links[3];               // 0x28
        Plane m_plane;                    // 0x40
        int m_pid;                        // 0x60
        int m_index;                      // 0x64
    };
    // hkgpTopology.h:66-215 (null/next/link/nextCcw/start/operators)
    struct Edge
    {
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline const Edge& null();   // hkgpTopology.h:79, defined below
        __forceinline Edge() {}
        __forceinline Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(hkUlong id) { m_index = (hkUint32)(id & 3); id = hkClearBits(id, 3); m_triangle = *(Triangle**)&id; }
        __forceinline Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
        __forceinline Edge link() const { return Edge(m_triangle->link(m_index)); }
        __forceinline Edge nextCcw() const { return link().next(); }
        __forceinline Vertex*& start() const { return m_triangle->vertex(m_index); }
        __forceinline bool isValid() const { return m_triangle != 0; }
        Triangle* m_triangle;
        hkUint32 m_index;
    };
    struct List
    {
        void* m_allocator;   // 0x0
        Item* m_used;        // 0x8
        int m_numUsed;       // 0x10
        unsigned m_uid;      // 0x14
    };

    char m_pad0[0x28];       // 0x0
    List m_vertices;         // 0x28
    List m_triangles;        // 0x40
    char m_pad1[0x68 - 0x58];
    hkArray<hkVector4f> m_planes;   // 0x68
    char m_pad2[0x1e0 - 0x78];
    int m_dimensions;        // 0x1e0
    int m_pid;               // 0x1e4
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;           // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee

    template<class T0, class T1> int generateIndexedFaces(hkArray<T0>& vpf, hkArray<T1>& vi, bool useSourceIndex, bool maximizeArea) throw();
};

extern unsigned int hkgpTopology_Edge_local_static_guard;
extern hkgpConvexHullImpl::Edge hkgpTopology_Edge_e;

// hkgpTopology.h:79 null(): a function-local static, spelled out against the game's data.
__forceinline const hkgpConvexHullImpl::Edge& hkgpConvexHullImpl::Edge::null()
{
    if (!(hkgpTopology_Edge_local_static_guard & 1))
    {
        hkgpTopology_Edge_local_static_guard |= 1;
        hkgpTopology_Edge_e.m_triangle = 0;
        hkgpTopology_Edge_e.m_index = 0;
    }
    return hkgpTopology_Edge_e;
}

template<class T0, class T1>
int hkgpConvexHullImpl::generateIndexedFaces(hkArray<T0>& vpf, hkArray<T1>& vi, bool useSourceIndex, bool maximizeArea) throw()
{
    int numFaces = 0;
    if (!m_hasIndexing)
    {
        char assertBuf[512];
        hkErrStream ostr(assertBuf, sizeof(assertBuf));
        ostr << "No index available (" << m_uid << ") hkgpConvexHull::buildIndices need to be called before this operation.";
        if (hkError::messageError(0x79f9d886, assertBuf, "Y:\\NightlyJobs\\06-23-Mon-05\\Source\\Common/Internal/GeometryProcessing/ConvexHull/hkgpConvexHullInternals.h", 358))
        {
            __debugbreak();
        }
    }

    vpf.clear();
    vpf.reserve(m_planes.getSize());
    vi.clear();
    vi.reserve(m_vertices.m_numUsed * 3);

    if (m_dimensions == 3)
    {
        hkArray<Triangle*> triangles;
        triangles.reserve(m_triangles.m_numUsed);
        for (Triangle* t = static_cast<Triangle*>(m_triangles.m_used); t; t = static_cast<Triangle*>(t->m_next))
        {
            triangles.pushBackUnchecked(t);
        }
        hkAlgorithm::quickSort(triangles.begin(), triangles.getSize(), Triangle::SortByPlaneId());

        const int numTriangles = triangles.getSize();
        for (int i = 0; i < numTriangles; ++i)
        {
            Triangle* t = triangles[i];
            if (t->m_plane.m_index == numFaces)
            {
                Edge e = Edge::null();
                for (int k = 0; k < 3; ++k)
                {
                    if (Edge(t, k).link().m_triangle->m_plane.m_index != numFaces)
                    {
                        e = Edge(t, k);
                        break;
                    }
                }
                if (e.isValid())
                {
                    int count = 0;
                    const Vertex* start = e.start();
                    do
                    {
                        ++count;
                        if (useSourceIndex)
                        {
                            vi.pushBack(e.start()->m_source.getInt24W());
                        }
                        else
                        {
                            vi.pushBack(e.start()->m_index);
                        }
                        e = e.next();
                        while (e.link().m_triangle->m_plane.m_index == numFaces)
                        {
                            e = e.nextCcw();
                        }
                    } while (e.start() != start);
                    vpf.pushBack((T0)count);
                    ++numFaces;
                }
            }
        }
    }
    else if (m_dimensions == 2)
    {
        numFaces = 1;
        const T0 numVerts = (T0)m_vertices.m_numUsed;
        vpf.pushBack(numVerts);
        if (useSourceIndex)
        {
            for (const Vertex* v = static_cast<const Vertex*>(m_vertices.m_used); v; v = static_cast<const Vertex*>(v->m_next))
            {
                vi.pushBack((T1)v->m_source.getInt24W());
            }
        }
        else
        {
            for (int i = 0; i < m_vertices.m_numUsed; ++i)
            {
                vi.pushBack((T1)i);
            }
        }
    }

    if (maximizeArea && numFaces)
    {
        hkArray<Vertex*> vtx;
        T1* indices = vi.begin();
        vtx.reserve(m_vertices.m_numUsed);
        for (Vertex* v = static_cast<Vertex*>(m_vertices.m_used); v; v = static_cast<Vertex*>(v->m_next))
        {
            vtx.pushBack(v);
        }
        for (int f = 0; f < vpf.getSize(); ++f)
        {
            const int n = vpf[f];
            if (n >= 3)
            {
                __int64 maxArea = -1;
                int best = -1;
                for (int i = 0; i < n; ++i)
                {
                    const Vertex* p2 = vtx[indices[(i + 2) % n]];
                    const Vertex* p1 = vtx[indices[(i + 1) % n]];
                    const Vertex* p0 = vtx[indices[i]];
                    const int d1x = p1->m_x[0] - p0->m_x[0];
                    const int d1y = p1->m_x[1] - p0->m_x[1];
                    const int d1z = p1->m_x[2] - p0->m_x[2];
                    const int d2x = p2->m_x[0] - p0->m_x[0];
                    const int d2y = p2->m_x[1] - p0->m_x[1];
                    const int d2z = p2->m_x[2] - p0->m_x[2];
                    const int cx = d1y * d2z - d1z * d2y;
                    const int cy = d1z * d2x - d1x * d2z;
                    const int cz = d1x * d2y - d1y * d2x;
                    const __int64 area = (__int64)cx * cx + (__int64)cy * cy + (__int64)cz * cz;
                    if (area > maxArea)
                    {
                        maxArea = area;
                        best = i;
                    }
                }
                if (best > 0)
                {
                    hkInplaceArray<T1, 32> span;
                    T1* dst = indices;
                    span.setSize(best);
                    for (int j = 0; j < best; ++j) span[j] = indices[j];
                    for (int j = best; j < n; ++j) *dst++ = indices[j];
                    for (int j = 0; j < best; ++j) *dst++ = span[j];
                }
            }
            indices += n;
        }
    }
    return numFaces;
}

template int hkgpConvexHullImpl::generateIndexedFaces<int, int>(hkArray<int>& vpf, hkArray<int>& vi, bool useSourceIndex, bool maximizeArea) throw();
}   // namespace ns_hkgpConvexHullImpl_generateIndexedFaces_int_int
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182d590
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpConvexHullImpl_reset {
// Layout copy of the PDB types (PC_PDB_2019 via Geiger-1 hklayout, hkgpconvexhullinternals.h) reduced to the members used.
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

struct hkgpListItem
{
    hkgpListItem* m_next;   // 0x0
    hkgpListItem* m_prev;   // 0x8
};
struct hkgpList
{
    void* m_allocator;       // 0x0
    hkgpListItem* m_used;    // 0x8
    int m_numUsed;           // 0x10
    int m_uid;               // 0x14
};
class hkgpMeshBase : public hkReferencedObject
{
public:
    virtual void reset();   // hkgpAbstractMesh::reset, first virtual after hkReferencedObject (vtable +0x20)
    hkgpList m_vertices;   // 0x10
    hkgpList m_triangles;  // 0x28
};
struct hkgpBuildConfig
{
    hkBool m_allowLowerDimensions;
    hkBool m_alwaysComputeProjectionPlane;
    float m_minCosAngle;
    hkBool m_setSourceIndices;
    hkBool m_buildIndices;
    hkBool m_buildMassProperties;
    hkBool m_sortInputs;
    hkBool m_internalInputs;
    hkBool m_checkForDegeneratedMassProperties;
    hkBool m_ensurePlaneEnclosing;
};
class hkFourTransposedPointsf
{
public:
    hkVector4f m_vertices[3];
};
class hkgpConvexHull;
class hkgpConvexHullImpl
{
public:
    struct hkgpConvexHullImpl_Vertex : public hkgpListItem
    {
        hkVector4f m_source;   // 0x10
        int m_x[3];            // 0x20
        float m_scratch;       // 0x2c
        int m_refs;            // 0x30
        int m_index;           // 0x34
    };
    hkgpBuildConfig m_config;   // 0x0
    hkgpConvexHull* m_hull;     // 0x10
    hkgpMeshBase m_mesh;        // 0x18
    hkArray<hkgpConvexHullImpl_Vertex,hkContainerHeapAllocator> m_pendings;   // 0x58
    hkArray<hkVector4f,hkContainerHeapAllocator> m_planes;   // 0x68
    hkArray<hkFourTransposedPointsf,hkContainerHeapAllocator> m_supportCache;   // 0x78
    hkVector4f m_centroids[2];   // 0x90
    hkAabb m_boundingBoxes[2];   // 0xb0
    hkVector4f m_projectionAxis;   // 0xf0
    hkVector4f m_projectionPlane;  // 0x100
    hkVector4f m_origin;     // 0x110
    hkVector4f m_scale;      // 0x120
    hkVector4f m_scaleInv;   // 0x130
    hkTransformf m_localTransform;   // 0x140
    hkVector4f m_inertia;    // 0x180
    hkMatrix3f m_inertiaMatrix;   // 0x190
    hkSimdFloat32 m_volume;  // 0x1c0
    hkSimdFloat32 m_surface; // 0x1d0
    int m_dimensions;        // 0x1e0
    int m_pid;               // 0x1e4
    unsigned int m_uid;      // 0x1e8
    bool m_hasMassProperties;   // 0x1ec
    bool m_degeneratedMassProperties;   // 0x1ed
    bool m_hasIndexing;      // 0x1ee

    void reset(bool keepPlane);
    template<class T0> void getFarthestVertex(hkVector4f const & point, hkVector4f & vertexOut) const;
    template<class T0> void getNearestVertex(hkVector4f const & point, hkVector4f & vertexOut) const;
};
typedef char hkl_size0[sizeof(hkgpConvexHullImpl) == 496 ? 1 : -1];
typedef char hkl_o1[offsetof(hkgpConvexHullImpl, m_origin) == 0x110 ? 1 : -1];
typedef char hkl_o2[offsetof(hkgpConvexHullImpl, m_scaleInv) == 0x130 ? 1 : -1];
typedef char hkl_o3[offsetof(hkgpConvexHullImpl, m_mesh) + 0x10 + 8 == 0x30 ? 1 : -1];

// src: rebuilt from the listing and PDB layouts (PC_PDB_2019 0x14182d590, hkgpConvexHullImpl::reset(bool))
void hkgpConvexHullImpl::reset(bool keepPlane)
{
    this->m_mesh.reset();
    this->m_planes.clear();
    this->m_pendings.clear();
    this->m_supportCache.clear();
    this->m_centroids[0].setZero();
    this->m_centroids[0].setW(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
    this->m_centroids[1].setZero();
    this->m_centroids[1].setW(hkSimdFloat32::getConstant<HK_QUADREAL_MAX>());
    hkAabb& b0 = m_boundingBoxes[0];
    hkAabb& b1 = m_boundingBoxes[1];
    b0.m_min.setConstant<HK_QUADREAL_MAX>();
    b0.m_max.setNeg<4>(b0.m_min);
    hkVector4f t; t.setConstant<HK_QUADREAL_MAX>();
    b1.m_min = t;
    b1.m_max.setNeg<4>(t);
    this->m_hasMassProperties = false;
    this->m_degeneratedMassProperties = false;
    this->m_hasIndexing = false;
    this->m_pid = 0;
    this->m_localTransform.setIdentity();
    this->m_inertia.setZero();
    this->m_inertiaMatrix.setIdentity();
    this->m_projectionAxis.setZero();
    this->m_volume.setZero();
    this->m_surface.setZero();
    this->m_dimensions = -1;
    this->m_scale.setZero();
    this->m_scaleInv.setZero();
    this->m_origin.setZero();
    if (!keepPlane)
    {
        this->m_projectionPlane.setZero();
    }
}
}   // namespace ns_hkgpConvexHullImpl_reset
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14182d8f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_EdgeCollapseData_setFromErrorMetrics {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkgpConvexHull
{
public:
    hkBool isPointInside(const hkVector4f& point, hkBool usePlanes, hkReal tolerance) const;
};

namespace {
struct EdgeCollapseData
{
    hkVector4f m_position;
    hkVector4f m_error;

    // Q14: error evaluation written at the end of each path
    void setErrorFromMetric(const hkMxVector<4>& m)
    {
        // Q14: copy of the metric scaled in place
        hkMxVector<4> t = m;
        hkMxSingle<4> pos; pos.setVector(m_position);
        t.mul(pos);
        hkVector4f adds;
        t.horizontalAdd<4>(adds);
        hkVector4f error; error.setAll(adds.dot<4>(m_position));
        m_error.setMax(hkVector4f::getZero(), error);
    }

    void setFromErrorMetrics(hkgpConvexHull* hull, unsigned int edge, const hkVector4f* verts, hkMxVector<4>* qems, const hkSimdFloat32& tol, const hkSimdFloat32& eps);
};
}

// src: PC_PDB_2019 0x14182d8f0
void EdgeCollapseData::setFromErrorMetrics(hkgpConvexHull* hull, unsigned int edge, const hkVector4f* verts, hkMxVector<4>* qems, const hkSimdFloat32& tol, const hkSimdFloat32& eps)
{
    // Q14: high index decoded and its vertex read first
    const unsigned int i1 = edge >> 16;
    const unsigned int i0 = edge & 0xffff;
    const hkVector4f v1 = verts[i1];
    const hkVector4f v0 = verts[i0];

    hkMxVector<4> m;
    m.setAdd(qems[i1], qems[i0]);

    hkVector4f lastRow;
    lastRow.setXYZ_W(hkVector4f::getZero(), hkSimdFloat32::getConstant<HK_QUADREAL_1>());

    // Q14: copy of the summed metric with its last row replaced, transposed into the matrix
    hkMxVector<4> rows = m;
    rows.setVector<3>(lastRow);
    hkMatrix4f mat;
    rows.storeTransposed4(mat);

    hkMatrix4f mInv;
    hkResult inversionResult = mInv.setInverse(mat, eps);

    if (inversionResult == HK_SUCCESS)
    {
        hkMatrix4f a; a.setMul(mat, mInv);
        hkMatrix4f b; b.setMul(mInv, mat);
        hkMatrix4f identity; identity.setIdentity();
        a.sub(identity);
        b.sub(identity);

        // Q14: both residual matrices loaded before taking absolute values
        hkMxVector<4> errors; errors.load<4>(&a(0, 0));
        hkMxVector<4> errorsInv; errorsInv.load<4>(&b(0, 0));
        errors.setAbs(errors);
        errorsInv.setAbs(errorsInv);
        errors.setMax(errors, errorsInv);

        hkVector4f maxs;
        errors.horizontalMax<4>(maxs);
        if (maxs.horizontalMax<4>().isLess(eps))
        {
            m_position.setXYZ_W(mInv.getColumn<3>(), hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            if (hull->isPointInside(m_position, true, tol.getReal()))
            {
                setErrorFromMetric(m);
                return;
            }
        }
    }

    m_position.setAdd(v0, v1);
    m_position.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
    setErrorFromMetric(m);
}
}   // namespace ns_EdgeCollapseData_setFromErrorMetrics
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
