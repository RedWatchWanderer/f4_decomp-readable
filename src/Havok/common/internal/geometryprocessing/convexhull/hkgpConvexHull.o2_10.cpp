// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHull in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141812e00
namespace ns_hkgpConvexHull_simplify {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_simplify(void*, void*);

void* hkgpConvexHull_simplify(Object* apArg1, void* apArg2)
{
    hkgpConvexHullImpl_simplify(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace ns_hkgpConvexHull_simplify

// @f4 0x141812e30
namespace ns_hkgpConvexHull_ensureContainment {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
};

void hkgpConvexHullImpl_ensureContainment(void*, void*);

void* hkgpConvexHull_ensureContainment(Object* apArg1, void* apArg2)
{
    hkgpConvexHullImpl_ensureContainment(apArg1->m10, apArg2);
    return apArg2;
}
}   // namespace ns_hkgpConvexHull_ensureContainment

// @f4 0x141812e60
namespace ns_hkgpConvexHull_decimateVertices {
class hkgpConvexHullImpl
{
public:
    bool decimateVertices(int maxVertices, bool ensureContainment, bool optimizeGeometry);
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    hkBool decimateVertices(int maxVertices, hkBool ensureContainment, hkBool optimizeGeometry);

private:
    hkgpConvexHullImpl* m_impl;
};

// src: PC_PDB_2019 0x141812e60
hkBool hkgpConvexHull::decimateVertices(int maxVertices, hkBool ensureContainment, hkBool optimizeGeometry)
{
    return m_impl->decimateVertices(maxVertices, ensureContainment, optimizeGeometry);
}
}   // namespace ns_hkgpConvexHull_decimateVertices

// @f4 0x14181c0a0
namespace ns_insertUniqueFaceEdge_0 {
class hkgpConvexHull {
public:
    struct Triangle {
        char pad[0x28];
        hkUlong m_links[3];
    };
    int getPlaneIndex(const Triangle* t) const;
    const hkVector4f& getPlane(int i) const;
};

struct VertRef {
    hkUint16 m_idx;
    hkUint16 m_pad;
};

struct PairMetric {
    hkSimdFloat32 m_maxDist;
    hkSimdFloat32 m_minDist;

    __forceinline PairMetric() {
        m_maxDist.setZero();
        m_minDist = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

void insertUniqueFaceEdge_0(
    const hkgpConvexHull* hull,
    const hkgpConvexHull::Triangle* tri,
    const hkVector4f* verts,
    const VertRef* vertRefs,
    const int* planeOffsets,
    hkArray<hkUint32>& pairs,
    hkArray<PairMetric, hkContainerTempAllocator>& metrics)
{
    const hkgpConvexHull::Triangle* adj = (const hkgpConvexHull::Triangle*)(tri->m_links[0] & ~((hkUlong)3));
    if (hull->getPlaneIndex(tri) != hull->getPlaneIndex(adj)) {
        hkUint32 p0 = (hkUint32)hull->getPlaneIndex(tri);
        hkUint32 p1 = (hkUint32)hull->getPlaneIndex(adj);
        hkUint32 key = (p0 << 16) | (hkUint16)p1;
        if (pairs.indexOf(key) == -1) {
            pairs.pushBackUnchecked(key);
            PairMetric& m = metrics.expandOne();
            for (int i = planeOffsets[p0]; i < planeOffsets[p0 + 1]; ++i) {
                hkSimdFloat32 d = hull->getPlane(p1).dot4xyz1(verts[vertRefs[i].m_idx]);
                hkSimdFloat32 negD;
                negD.setZero();
                negD.sub(d);
                m.m_maxDist.setMax(m.m_maxDist, negD);
            }
        }
    }
}
}   // namespace ns_insertUniqueFaceEdge_0

// @f4 0x14181c260
namespace ns_insertUniqueFaceEdge_1 {
class hkgpConvexHull {
public:
    struct Triangle {
        char pad[0x28];
        hkUlong m_links[3];
    };
    int getPlaneIndex(const Triangle* t) const;
    const hkVector4f& getPlane(int i) const;
};

struct VertRef {
    hkUint16 m_idx;
    hkUint16 m_pad;
};

struct PairMetric {
    hkSimdFloat32 m_maxDist;
    hkSimdFloat32 m_minDist;

    __forceinline PairMetric() {
        m_maxDist.setZero();
        m_minDist = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

void insertUniqueFaceEdge_1(
    const hkgpConvexHull* hull,
    const hkgpConvexHull::Triangle* tri,
    const hkVector4f* verts,
    const VertRef* vertRefs,
    const int* planeOffsets,
    hkArray<hkUint32>& pairs,
    hkArray<PairMetric, hkContainerTempAllocator>& metrics)
{
    const hkgpConvexHull::Triangle* adj = (const hkgpConvexHull::Triangle*)(tri->m_links[1] & ~((hkUlong)3));
    if (hull->getPlaneIndex(tri) != hull->getPlaneIndex(adj)) {
        hkUint32 p0 = (hkUint32)hull->getPlaneIndex(tri);
        hkUint32 p1 = (hkUint32)hull->getPlaneIndex(adj);
        hkUint32 key = (p0 << 16) | (hkUint16)p1;
        if (pairs.indexOf(key) == -1) {
            pairs.pushBackUnchecked(key);
            PairMetric& m = metrics.expandOne();
            for (int i = planeOffsets[p0]; i < planeOffsets[p0 + 1]; ++i) {
                hkSimdFloat32 d = hull->getPlane(p1).dot4xyz1(verts[vertRefs[i].m_idx]);
                hkSimdFloat32 negD;
                negD.setZero();
                negD.sub(d);
                m.m_maxDist.setMax(m.m_maxDist, negD);
            }
        }
    }
}
}   // namespace ns_insertUniqueFaceEdge_1

// @f4 0x14181c420
namespace ns_insertUniqueFaceEdge_2 {
class hkgpConvexHull {
public:
    struct Triangle {
        char pad[0x28];
        hkUlong m_links[3];
    };
    int getPlaneIndex(const Triangle* t) const;
    const hkVector4f& getPlane(int i) const;
};

struct VertRef {
    hkUint16 m_idx;
    hkUint16 m_pad;
};

struct PairMetric {
    hkSimdFloat32 m_maxDist;
    hkSimdFloat32 m_minDist;

    __forceinline PairMetric() {
        m_maxDist.setZero();
        m_minDist = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

void insertUniqueFaceEdge_2(
    const hkgpConvexHull* hull,
    const hkgpConvexHull::Triangle* tri,
    const hkVector4f* verts,
    const VertRef* vertRefs,
    const int* planeOffsets,
    hkArray<hkUint32>& pairs,
    hkArray<PairMetric, hkContainerTempAllocator>& metrics)
{
    const hkgpConvexHull::Triangle* adj = (const hkgpConvexHull::Triangle*)(tri->m_links[2] & ~((hkUlong)3));
    if (hull->getPlaneIndex(tri) != hull->getPlaneIndex(adj)) {
        hkUint32 p0 = (hkUint32)hull->getPlaneIndex(tri);
        hkUint32 p1 = (hkUint32)hull->getPlaneIndex(adj);
        hkUint32 key = (p0 << 16) | (hkUint16)p1;
        if (pairs.indexOf(key) == -1) {
            pairs.pushBackUnchecked(key);
            PairMetric& m = metrics.expandOne();
            for (int i = planeOffsets[p0]; i < planeOffsets[p0 + 1]; ++i) {
                hkSimdFloat32 d = hull->getPlane(p1).dot4xyz1(verts[vertRefs[i].m_idx]);
                hkSimdFloat32 negD;
                negD.setZero();
                negD.sub(d);
                m.m_maxDist.setMax(m.m_maxDist, negD);
            }
        }
    }
}
}   // namespace ns_insertUniqueFaceEdge_2

// @f4 0x14182a720
namespace ns_hkgpAbstractMesh_getEdgeIterator_hkgpConvexHull {
// hkgpAbstractMesh<hkgpConvexHullImpl::Edge, Vertex, Triangle>::getEdgeIterator() const
// src: PC_PDB_2019 0x14182a720 (function name)
// src: PDB 1.10.155 (hkgpConvexHullImpl with its Edge, Vertex and Triangle: the members and layouts; Vertex::compare)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h and hkgpAbstractMesh.inl (EdgeIterator, getEdgeIterator), Topology/hkgpTopology.h

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline bool isNaked() const { return (!link().isValid()); }
        __forceinline bool isMaster() const { return (tVertex::isOrdered(start(), end()) || isNaked()); }

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

    private:
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };

        __forceinline T* getFirst() const { return (m_used); }

    private:
        ListAlloc m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
        static __forceinline bool isOrdered(const VERTEX* a, const VERTEX* b)
        {
            const int c((*a).compare(*b));
            if (c < 0) return (true);
            if (c > 0) return (false);
            return (true);
        }
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename MeshAlloc = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef TRIANGLE Triangle;
    typedef VERTEX Vertex;
    typedef EDGE Edge;

    typedef hkGeometryProcessing::PoolAllocator<VERTEX, 32, MeshAlloc> VertexPoolAllocator;
    typedef hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, MeshAlloc> TrianglePoolAllocator;

    typedef hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase, VertexPoolAllocator> VertexList;
    typedef hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase, TrianglePoolAllocator> TriangleList;

    /// Edge iterator
    /// \note Only iterate over master edges
    struct EdgeIterator
    {
    private:
        friend class hkgpAbstractMesh;
        EdgeIterator() {}
        EdgeIterator(Edge first) : m_edge(first) { if (m_edge.isValid() && !m_edge.isMaster()) next(); }
        Edge m_edge;

    private:
        void next();
    };

    EdgeIterator getEdgeIterator() const;

    VertexList m_vertices;
    TriangleList m_triangles;
};

class hkgpConvexHull
{
public:
    struct Vertex
    {
    };

    struct Triangle
    {
    };
};

class hkgpConvexHullImpl
{
public:
    struct Edge;
    struct Triangle;

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        // lexicographic order of the three integer coordinates
        int compare(const Vertex& other) const
        {
            for (int i = 0; i < 3; ++i)
            {
                if (m_x[i] < other.m_x[i]) return -1;
                if (m_x[i] > other.m_x[i]) return +1;
            }
            return 0;
        }

        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, hkgpConvexHull::Triangle, Vertex*>
    {
        hkUint8 m_plane[32];
        int m_pid;
        int m_index;
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle>
    {
        Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle>() {}
        Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle>(t, e) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle>(id) {}
    };
};

typedef hkgpAbstractMesh<hkgpConvexHullImpl::Edge, hkgpConvexHullImpl::Vertex, hkgpConvexHullImpl::Triangle> ConvexHullMeshBase;

template <>
ConvexHullMeshBase::EdgeIterator ConvexHullMeshBase::getEdgeIterator() const
{
    return (EdgeIterator(Edge(m_triangles.getFirst(), 0)));
}
}   // namespace ns_hkgpAbstractMesh_getEdgeIterator_hkgpConvexHull
