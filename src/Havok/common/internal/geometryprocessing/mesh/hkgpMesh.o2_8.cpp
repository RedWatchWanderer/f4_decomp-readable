// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14194dbc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpMesh_assignVertexNormals {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkgpMeshBase
{
struct Vertex
{
    Vertex *m_next;
    Vertex *m_prev;
    hkVector4f m_source, m_position, m_normal;
};
struct Triangle
{
    Triangle *m_next;
    Triangle *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3];
    hkVector4f m_plane;
};
}
class hkgpMesh : public hkReferencedObject
{
    typedef hkgpMeshBase::Vertex Vertex;
    typedef hkgpMeshBase::Triangle Triangle;
    template <class T> struct List
    {
        void *m_allocator;
        T *m_first;
        int m_size;
    };
    List<Vertex> m_vertices;
    List<Triangle> m_triangles;
    const void *m_iconvexoverlap;
    void *m_trianglesTree;
    hkArray<hkVector4f> m_randSamples, m_planes;
    hkArray<Triangle *> m_planeRoots;
    class hkgpConvexHull *m_convexHull;
    bool m_hasErrors, m_hasPerVertexNormals;

  public:
    void assignVertexNormals();
};

extern const __m128 linearLimit_hkgpMesh;
extern const __m128 coeff4_hkgpMesh;
extern const __m128 coeff3_hkgpMesh;
extern const __m128 coeff2_hkgpMesh;
extern const __m128 coeff1_hkgpMesh;
extern const __m128 coeff0_hkgpMesh;

static __forceinline hkSimdFloat32 cornerAngle(hkSimdFloat32Parameter cosine)
{
    const __m128 input = cosine.m_real;
    __m128 magnitude = _mm_andnot_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_signMask), input);
    magnitude = _mm_min_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_floatOne), magnitude);
    __m128 sign = _mm_and_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_signMask), input);
    __m128 smallAngle = _mm_cmplt_ps(magnitude, linearLimit_hkgpMesh);
    __m128 reducedSquared =
        _mm_mul_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_floatHalf),
                   _mm_sub_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_floatOne), magnitude));
    __m128 reduced = _mm_sqrt_ps(reducedSquared);
    __m128 direct = magnitude;
    __m128 directSquared = _mm_mul_ps(direct, direct);
    __m128 reduceRange = _mm_cmpgt_ps(magnitude, *reinterpret_cast<const __m128 *>(hkMath::hkSse_floatHalf));
    __m128 x = _mm_or_ps(_mm_andnot_ps(reduceRange, direct), _mm_and_ps(reduceRange, reduced));
    __m128 z = _mm_or_ps(_mm_andnot_ps(reduceRange, directSquared), _mm_and_ps(reduceRange, reducedSquared));
    __m128 asinValue = _mm_mul_ps(coeff4_hkgpMesh, z);
    asinValue = _mm_add_ps(coeff3_hkgpMesh, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_add_ps(coeff2_hkgpMesh, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_add_ps(coeff1_hkgpMesh, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_add_ps(coeff0_hkgpMesh, asinValue);
    asinValue = _mm_mul_ps(asinValue, z);
    asinValue = _mm_mul_ps(asinValue, x);
    asinValue = _mm_add_ps(asinValue, x);
    __m128 reducedAsin = _mm_add_ps(asinValue, asinValue);
    reducedAsin = _mm_sub_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_piOver2), reducedAsin);
    asinValue = _mm_or_ps(_mm_andnot_ps(reduceRange, asinValue), _mm_and_ps(reduceRange, reducedAsin));
    asinValue = _mm_or_ps(_mm_andnot_ps(smallAngle, asinValue), _mm_and_ps(smallAngle, magnitude));
    asinValue = _mm_xor_ps(asinValue, sign);
    hkSimdFloat32 angle;
    angle.m_real = _mm_sub_ps(*reinterpret_cast<const __m128 *>(hkMath::hkSse_piOver2), asinValue);
    return angle;
}

// src: PC_PDB_2019 0x14194dbc0
void hkgpMesh::assignVertexNormals()
{
    for (Vertex *v = m_vertices.m_first; v; v = v->m_next)
        v->m_normal.setZero();

    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    for (Triangle *t = m_triangles.m_first; t; t = t->m_next)
    {
        const Vertex *vertex1 = t->m_vertices[1];
        const hkVector4f p1 = vertex1->m_position;
        const Vertex *vertex0 = t->m_vertices[0];
        const hkVector4f p0 = vertex0->m_position;
        const Vertex *vertex2 = t->m_vertices[2];
        const hkVector4f &p2 = vertex2->m_position;
        const hkSimdFloat32 a = p0.distanceTo3(p1);
        const hkSimdFloat32 b = p1.distanceTo3(p2);
        const hkSimdFloat32 c = p2.distanceTo3(p0);
        const hkSimdFloat32 aSq = a * a;
        const hkSimdFloat32 bSq = b * b;
        const hkSimdFloat32 cSq = c * c;
        const hkSimdFloat32 numerator0 = aSq + cSq - bSq;
        const hkSimdFloat32 numerator1 = aSq + bSq - cSq;
        const hkSimdFloat32 numerator2 = bSq + cSq - aSq;
        const hkSimdFloat32 denominator0 = two * a * c;
        const hkSimdFloat32 denominator1 = two * a * b;
        const hkSimdFloat32 denominator2 = two * b * c;
        hkSimdFloat32 ca[3];
        ca[0] = numerator0 / denominator0;
        ca[1] = numerator1 / denominator1;
        ca[2] = numerator2 / denominator2;
        hkVector4f normal = t->m_plane;
        for (int i = 0; i < 3; ++i)
        {
            if (ca[i].isGreater(-one) && ca[i].isLess(one))
                t->m_vertices[i]->m_normal.addMul(cornerAngle(ca[i]), normal);
        }
    }
    for (Vertex *v = m_vertices.m_first; v; v = v->m_next)
    {
        if (!v->m_normal.normalizeIfNotZero<3>())
            v->m_normal.setZero();
        v->m_normal.zeroComponent<3>();
    }
    m_hasPerVertexNormals = true;
}
}   // namespace ns_hkgpMesh_assignVertexNormals
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14194fb90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpMesh_computeOffsetPoint {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkgpMeshBase {
    struct Triangle;
    struct Edge {
        Triangle *m_triangle;
        int m_index;
        Edge() : m_triangle(0), m_index(0) {}
        static const Edge &invalid();
    };
};
extern unsigned hkgpTopology_Edge_local_static_guard_2;
extern hkgpMeshBase::Edge hkgpTopology_Edge_e_2;

inline const hkgpMeshBase::Edge &hkgpMeshBase::Edge::invalid() {
    if (!(hkgpTopology_Edge_local_static_guard_2 & 1)) {
        hkgpTopology_Edge_local_static_guard_2 |= 1;
        hkgpTopology_Edge_e_2.m_triangle = 0;
        hkgpTopology_Edge_e_2.m_index = 0;
    }
    return hkgpTopology_Edge_e_2;
}
class hkgpMesh : public hkgpMeshBase {
  public:
    struct Location {
        struct Region {
            int m_type;
            Edge m_feature;
            Region() : m_type(0), m_feature(Edge::invalid()) {}
        };
        hkVector4f m_normal, m_pseudoNormal, m_coordinates, m_projection;
        hkSimdFloat32 m_squaredDistance, m_inside;
        Region m_region;
        __forceinline hkSimdFloat32 stepLength(const hkSimdFloat32 &offset,
                                               const hkSimdFloat32 &projection) const {
            return (offset - m_inside * m_squaredDistance.sqrt()) / projection;
        }
        Location() {
            m_normal.setZero();
            m_pseudoNormal.setZero();
            m_coordinates.setZero();
            m_squaredDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
            m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
        }
    };
    void locate(const hkVector4f &, Location &, hkBool useTree) const;
    bool computeOffsetPoint(const hkSimdFloat32 &, const hkVector4f &, hkVector4f &, int, bool) const;
};

// src: PC_PDB_2019 0x14194fb90
bool hkgpMesh::computeOffsetPoint(const hkSimdFloat32 &offset, const hkVector4f &normal, hkVector4f &point,
                                  int maxIterations, bool checkInside) const {
    const hkSimdFloat32 minimum = offset * hkSimdFloat32::fromFloat(0.99f);
    const hkSimdFloat32 minimumSquared = minimum * minimum;
    const hkSimdFloat32 maximum = offset * hkSimdFloat32::getConstant<HK_QUADREAL_4>();
    Location location;
    hkSimdFloat32 zero;
    zero.setZero();
    bool inside = false;
    for (int i = 0; i < maxIterations; ++i) {
        locate(point, location, true);
        inside = checkInside ? (location.m_inside < zero) : false;
        const hkSimdFloat32 epsilon = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
        if (location.m_squaredDistance + epsilon >= minimumSquared)
            break;
        if (i && inside)
            return false;
        hkVector4f direction = location.m_normal;
        if (direction.lengthSquared<3>().isLessEqual(epsilon) | location.m_squaredDistance.isLessEqual(epsilon))
            direction = normal;
        if (!direction.normalizeIfNotZero<3>())
            return false;
        const hkSimdFloat32 projection = direction.dot<3>(normal);
        const hkSimdFloat32 step = location.stepLength(offset, projection);
        if (projection < epsilon || step > maximum)
            break;
        point.addMul(step, normal);
    }
    const hkSimdFloat32 distance = location.m_squaredDistance.sqrt();
    point.setW(distance);
    return !inside && distance >= minimum && distance < maximum;
}
}   // namespace ns_hkgpMesh_computeOffsetPoint
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141954180
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpMesh_flipPartOrientation {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" void hkgpMesh_bindEdgeList(void* mesh, void* edges);

// src: RTTI and bindEdgeList signature
struct hkgpMeshBase
{
    struct Vertex;

    // src: reasoned from triangle traversal and edge adjacency
    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_prev;
        Vertex* m_vertices[3];
        hkUlong m_links[3];
        hkVector4f m_plane;
        int m_partId;
    };

    // src: reasoned from the stored triangle and edge index
    struct Edge
    {
        Edge() {}
        Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}

        Triangle* m_triangle;
        int m_index;

        // src: reasoned from the triangle pointer and index packed together
        hkUlong getLinkBits() const
        {
            return m_triangle->m_links[m_index];
        }

        // src: reasoned from clearing the triangle's link for this side
        void clearLink() const
        {
            m_triangle->m_links[m_index] = 0;
        }

        // src: twin hkgpConvexHullImpl edge unbind
        void unbind() const
        {
            if (getLinkBits() & ~hkUlong(3))
            {
                const hkUlong link = getLinkBits();
                Edge adjacent;
                adjacent.m_index = static_cast<int>(link) & 3;
                adjacent.m_triangle = reinterpret_cast<Triangle*>(link & ~hkUlong(3));
                adjacent.clearLink();
            }
            clearLink();
        }
    };
};

// src: RTTI and the mesh base layout
template <class Edge, class Vertex, class Triangle, class Allocator>
class hkgpAbstractMesh
{
public:
    virtual ~hkgpAbstractMesh();

protected:
    // src: reasoned from the mesh's storage and intrusive lists
    hkArray<Vertex*, Allocator> m_vertexStorage;
    hkArray<Triangle*, Allocator> m_triangleStorage;
    Vertex* m_firstVertex;
    Triangle* m_firstTriangle;
    Triangle* m_lastTriangle;
};

class hkgpConvexHull;

// src: PC_PDB_2019 0x141954180
class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                                          hkgpMeshBase::Triangle, hkContainerHeapAllocator>
{
public:
    void flipPartOrientation(int id);
    // src: PC_PDB_2019 0x141951650
    void bindEdgeList(hkArray<hkgpMeshBase::Edge, hkContainerHeapAllocator>& edges);

private:
    struct IConvexOverlap;
    const IConvexOverlap* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f> m_randSamples;
    hkArray<hkVector4f> m_planes;
    hkArray<hkgpMeshBase::Triangle*> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

// src: PC_PDB_2019 0x141954180
void hkgpMesh::flipPartOrientation(int id)
{
    typedef hkgpMeshBase::Edge Edge;
    typedef hkgpMeshBase::Triangle Triangle;

    Triangle* triangle = m_firstTriangle;
    hkArrayBase<Edge> toBind;
    for (; triangle; triangle = triangle->m_next)
    {
        if (triangle->m_partId == id)
        {
            const __m128i sign = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
            const __m128 signs = _mm_castsi128_ps(_mm_shuffle_epi32(sign, 0));
            triangle->m_plane.m_quad = _mm_xor_ps(signs, triangle->m_plane.m_quad);
            for (int index = 0; index < 3; ++index)
            {
                toBind._pushBack(hkContainerHeapAllocator::s_alloc, Edge(triangle, index));
            }
            hkMath::swap(triangle->m_vertices[0], triangle->m_vertices[1]);
        }
    }

    int index = 0;
    if (toBind.getSize() > 0)
    {
        do
        {
            const Edge& edge = toBind[index];
            edge.unbind();
            ++index;
        } while (index < toBind.getSize());
    }

    hkgpMesh_bindEdgeList(this, &toBind);
    m_hasPerVertexNormals = false;
    toBind._clearAndDeallocate(hkContainerHeapAllocator::s_alloc);
}
}   // namespace ns_hkgpMesh_flipPartOrientation
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195d3a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdDynamicTree_Tree_processLeaf_hkgpMesh_4 {
// hkcdDynamicTree::Tree<DynamicStoragePtr>::processLeaf<ClosestFromPointWrapper<NearestFeaturePolicy>> (hkgpMesh.cpp):
// the tree hands a leaf to the closest-from-point wrapper, which runs the nearest-triangle policy on it.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometryProcessing
{
    static hkSimdFloat32 squaredDistanceFromPointToTriangle(const hkVector4f& x, const hkVector4f& a, const hkVector4f& b,
                                                            const hkVector4f& c, hkVector4f& projection,
                                                            hkVector4f* barycentric);
};

struct hkgpMeshBase
{
    struct Vertex
    {
        void* m_links[4];
        hkVector4f m_position;
    };

    struct Triangle
    {
        void* m_links[2];
        Vertex* m_vertices[3];

        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkVector4f position(int i) const { return m_vertices[i]->m_position; }
    };
};

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        hkAabb m_aabb;
        hkUint64 m_parent;
        hkUint64 m_children[2];

        __forceinline hkUint64 getData() const { return m_children[1]; }
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef CodecRawUlong Node;
        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct NodeContext
        {
            hkAabb m_aabb;
            const CodecRawUlong* m_node;
            hkUint64 m_index;
        };

        template <typename QUERY>
        void processLeaf(QUERY& q, const NodeContext& leaf) const;
    };
};

struct NearestFeaturePolicy
{
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf,
                                       const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        return processLeaf((hkgpMeshBase::Triangle*)leaf.m_node->getData(), point, distanceSquared);
    }

    __forceinline hkUint32 processLeaf(hkgpMeshBase::Triangle* t, const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        hkVector4f v[3] = { t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position };
        hkVector4f projection, coordinates;
        const hkSimdFloat32 d2 = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v[0], v[1], v[2], projection, &coordinates);
        if (d2 < distanceSquared)
        {
            distanceSquared = d2;
            m_normal = projection;
            m_coordinates = coordinates;
            m_nearestTriangle = t;
        }
        return 1;
    }

    hkVector4f m_normal;
    hkVector4f m_coordinates;
    hkgpMeshBase::Triangle* m_nearestTriangle;
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct ClosestFromPointWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            this->m_query->processLeaf(leaf, m_point, m_distanceSquared);
        }

        hkVector4f m_point;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195d3a0
template <>
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::processLeaf<
    hkcdDynamicQueries64::ClosestFromPointWrapper<NearestFeaturePolicy> >(
    hkcdDynamicQueries64::ClosestFromPointWrapper<NearestFeaturePolicy>& q, const NodeContext& leaf) const
{
    q.processLeaf(leaf);
}
}   // namespace ns_hkcdDynamicTree_Tree_processLeaf_hkgpMesh_4
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195daa0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_ClosestFromPointWrapper_processLeaf {
// hkcdTreeQueries<Dynamic,64,0>::ClosestFromPointWrapper<NearestFeaturePolicy>::processLeaf<NodeContext> (hkgpMesh.cpp):
// forwards a leaf to the nearest-triangle policy with the wrapper's point and running squared distance.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometryProcessing
{
    static hkSimdFloat32 squaredDistanceFromPointToTriangle(const hkVector4f& x, const hkVector4f& a, const hkVector4f& b,
                                                            const hkVector4f& c, hkVector4f& projection,
                                                            hkVector4f* barycentric);
};

struct hkgpMeshBase
{
    struct Vertex
    {
        void* m_links[4];
        hkVector4f m_position;
    };

    struct Triangle
    {
        void* m_links[2];
        Vertex* m_vertices[3];

        __forceinline Vertex* vertex(int i) const { return m_vertices[i]; }
        __forceinline hkVector4f position(int i) const { return m_vertices[i]->m_position; }
    };
};

class hkcdDynamicTree
{
public:
    struct CodecRawUlong
    {
        hkAabb m_aabb;
        hkUint64 m_parent;
        hkUint64 m_children[2];

        __forceinline hkUint64 getData() const { return m_children[1]; }
    };

    struct DynamicStoragePtr
    {
        typedef hkUint64 Index;
        typedef CodecRawUlong Node;
        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        struct NodeContext
        {
            hkAabb m_aabb;
            const CodecRawUlong* m_node;
            hkUint64 m_index;
        };
    };
};

struct NearestFeaturePolicy
{
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf,
                                       const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        return processLeaf((hkgpMeshBase::Triangle*)leaf.m_node->getData(), point, distanceSquared);
    }

    __forceinline hkUint32 processLeaf(hkgpMeshBase::Triangle* t, const hkVector4f& point, hkSimdFloat32& distanceSquared)
    {
        hkVector4f v[3] = { t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position };
        hkVector4f projection, coordinates;
        const hkSimdFloat32 d2 = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v[0], v[1], v[2], projection, &coordinates);
        if (d2 < distanceSquared)
        {
            distanceSquared = d2;
            m_normal = projection;
            m_coordinates = coordinates;
            m_nearestTriangle = t;
        }
        return 1;
    }

    hkVector4f m_normal;
    hkVector4f m_coordinates;
    hkgpMeshBase::Triangle* m_nearestTriangle;
};

struct hkcdTreeQueriesStacks
{
    template <int N, typename T>
    struct Dynamic
    {
    };
};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct ClosestFromPointWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);

        hkVector4f m_point;
        hkSimdFloat32 m_distanceSquared;
        int m_selectResult;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195daa0
template <>
template <>
template <>
void hkcdDynamicQueries64::ClosestFromPointWrapper<NearestFeaturePolicy>::processLeaf<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    this->m_query->processLeaf(leaf, m_point, m_distanceSquared);
}
}   // namespace ns_hkcdTreeQueries_ClosestFromPointWrapper_processLeaf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195efc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkgpMesh_6 {
// src: PC_PDB_2019 0x14195efc0 (names/layouts); control flow written from the game's listing
#define HK_DISABLE_MATH_CONSTRUCTORS


template<class T0> class hkLocalArray : public hkArray<T0,hkContainerHeapAllocator>
{
public:
    T0* m_localMemory;
    int m_initialCapacity;
};
struct hkcdTreeQueriesStacks
{
    template<int V0, class T1> struct Dynamic
    {
        hkLocalArray<T1> m_stack;
    };
};
namespace hkcdDynamicTree {
    template<class T0> struct CodecRaw
    {
        hkAabb m_aabb;
        T0 m_parent;
        T0 m_children[2];
    };
    struct CodecRawUlong : public CodecRaw<unsigned __int64> {};
    struct DynamicStoragePtr
    {
        hkArray<CodecRawUlong,hkContainerHeapAllocator> m_nodes;
        unsigned __int64 m_firstFree;
    };
    template<class T0> struct Tree : public T0
    {
        unsigned int m_numLeaves;
        unsigned int m_path;
        unsigned __int64 m_root;
    };
}
struct hkgpMeshBase { struct Triangle; };
struct hkgpMeshInternals
{
    struct SimpleCollector
    {
        hkArray<hkgpMeshBase::Triangle *,hkContainerHeapAllocator> m_triangles;
        hkBool32 processLeaf(const unsigned __int64& key)
        {
            m_triangles.pushBack(*(hkgpMeshBase::Triangle* const*)&key);
            return 1;
        }
    };
};

template<template<int, class> class T0, int V1, int V2> struct hkcdTreeQueries
{
    template<class T0> struct BaseWrapper
    {
        T0& m_query;
    };
    template<class T0> struct AabbOverlapsWithEarlyExitWrapper : public BaseWrapper<T0>
    {
        unsigned int m_continue;
        hkAabb m_aabb;

        hkBool32 aabbOverlaps(const hkAabb& box) const
        {
            return m_continue && box.overlaps(m_aabb);
        }
        __forceinline void leaf(const unsigned __int64& key)
        {
            m_continue = m_continue ? this->m_query.processLeaf(key) : 0;
        }
    };

    template<class T0, class T1, class T2> static void unary(T0 const & tree, T1 & stackInstance, T2 & query)
    {
        if (tree.m_root == 0)
        {
            return;
        }
        const hkcdDynamicTree::CodecRawUlong* node = tree.m_nodes.begin() + tree.m_root;
        const int base = stackInstance.m_stack.getSize();
        const hkAabb rootBox = node->m_aabb;
        if (!query.aabbOverlaps(rootBox))
        {
            return;
        }
        for (;;)
        {
            if ((unsigned int)node->m_children[0] != 0)
            {
                const unsigned __int64 i0 = node->m_children[0];
                const unsigned __int64 i1 = node->m_children[1];
                const hkcdDynamicTree::CodecRawUlong* left = tree.m_nodes.begin() + i0;
                node = tree.m_nodes.begin() + i1;
                const hkAabb b0 = left->m_aabb;
                const hkAabb b1 = node->m_aabb;
                const int hit = (query.aabbOverlaps(b0) ? 1 : 0) | (query.aabbOverlaps(b1) ? 2 : 0);
                if (hit != 0)
                {
                    switch (hit)
                    {
                    case 1:
                        node = left;
                        continue;
                    case 2:
                        continue;
                    case 3:
                        stackInstance.m_stack.expandOne() = i1;
                        node = left;
                        continue;
                    }
                }
            }
            else
            {
                query.leaf(node->m_children[1]);
            }
            if (stackInstance.m_stack.getSize() <= base)
            {
                break;
            }
            const unsigned __int64& top = stackInstance.m_stack.back();
            stackInstance.m_stack.popBack();
            node = tree.m_nodes.begin() + top;
        }
    }
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::unary<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>,hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::SimpleCollector> >(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>&, hkcdTreeQueriesStacks::Dynamic<64,unsigned __int64>&, hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::SimpleCollector>&);

}   // namespace ns_hkcdTreeQueries_unary_hkgpMesh_6
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195f1b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkgpMesh_7 {
// src: PC_PDB_2019 0x14195f1b0
#define HK_DISABLE_MATH_CONSTRUCTORS
extern "C" { extern __declspec(align(16)) const unsigned int hkcdStaticTree_Codec3Axis_v_mask[4]; }

hkUint32 __cdecl hkcdIntersectTriangleTriangle(const hkVector4f (&vertsA)[3], const hkVector4f (&vertsB)[3]);

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};
	};

	template <typename T>
	struct CodecRaw
	{
		typedef T Handle;
		static const T INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return (hkBool32)m_children[0]; }
		__forceinline T getParent() const { return m_parent; }
		__forceinline void setParent(T p) { m_parent = p; }
		__forceinline T getChild(int i) const { return m_children[i]; }
		__forceinline void setChild(int i, T c) { m_children[i] = c; }
		__forceinline T getData() const { return m_children[1]; }
		__forceinline void setData(T d) { m_children[0] = 0; m_children[1] = d; }
		__forceinline void getAabb(hkAabb& out) const { out = m_aabb; }
		__forceinline void setAabb(const hkAabb& in) { m_aabb = in; }

		hkAabb m_aabb;
		T m_parent;
		T m_children[2];
	};

	struct CodecRawUint : CodecRaw<hkUint32>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	struct CodecRawUlong : CodecRaw<hkUlong>
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};

	template <typename STORAGE>
	struct Tree : STORAGE
	{
		typedef typename STORAGE::Codec Codec;
		typedef typename STORAGE::Handle Handle;

		struct NodeContext
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			const Codec* m_node;
			Handle m_index;
		};

		hkUint32 m_numLeaves;
		hkUint32 m_path;
		Handle m_root;

		__forceinline Codec* getNode(Handle i) { return this->m_nodes.begin() + i; }
		__forceinline const Codec* getNode(Handle i, bool prefetch = true) const { (void)prefetch; return this->m_nodes.begin() + i; }

		typedef Handle Slot;
		__forceinline bool isEmpty() const { return m_root == 0; }
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			setContextFromSlot(m_root, context, prefetch);
		}
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot;
			context.m_node = getNode(slot, prefetch);
			context.m_node->getAabb(context.m_aabb);
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			setContextFromSlot(parent.m_node->getChild(0), children[0], prefetch);
			setContextFromSlot(parent.m_node->getChild(1), children[1], prefetch);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTree48Storage : public Tree<DynamicStorage32>
	{
	};
}

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& leftNode, const Codec3Axis& rightNode, hkAabb& leftOut, hkAabb& rightOut)
		{
			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_226>());

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(hkcdStaticTree_Codec3Axis_v_mask);

			hkIntVector v0; v0.loadNotAligned<1>((const hkUint32*)leftNode.m_xyz);
			v0.setSplit8To32(v0);
			hkIntVector hi0; hi0.setShiftRight32<4>(v0);
			hkIntVector lo0; lo0.setAnd(v0, mask);

			hkIntVector v1; v1.loadNotAligned<1>((const hkUint32*)rightNode.m_xyz);
			v1.setSplit8To32(v1);
			hkIntVector hi1; hi1.setShiftRight32<4>(v1);
			hkIntVector lo1; lo1.setAnd(v1, mask);

			hkVector4f fLo0, fHi0, fLo1, fHi1;
			hi0.convertS32ToF32(fHi0);
			lo0.convertS32ToF32(fLo0);
			hi1.convertS32ToF32(fHi1);
			lo1.convertS32ToF32(fLo1);

			fLo0.mul(fLo0); fHi0.mul(fHi0); fLo1.mul(fLo1); fHi1.mul(fHi1);
			leftOut.m_min.setAddMul(parent.m_min, fHi0, scale);
			leftOut.m_max.setSubMul(parent.m_max, fLo0, scale);
			rightOut.m_min.setAddMul(parent.m_min, fHi1, scale);
			rightOut.m_max.setSubMul(parent.m_max, fLo1, scale);
		}
	};

	struct Codec3Axis6 : Codec3Axis
	{
		hkUint8 m_hiData;
		hkUint16 m_loData;
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		__forceinline hkBool32 isInternal() const { return (hkInt8)m_hiData < 0; }
		__forceinline int getDelta() const { return m_loData | ((m_hiData & 0x7F) << 16); }
		__forceinline int getData() const { return m_loData | ((int)m_hiData << 16); }
	};

	template <typename CODEC>
	struct DynamicStorage
	{
		typedef CODEC Codec;
		typedef int Handle;
		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		__forceinline int getNumNodes() const { return m_nodes.getSize(); }
		__forceinline CODEC* getNode(int i) { return &m_nodes[i]; }
		__forceinline const CODEC* getNode(int i, bool prefetch = true) const { (void)prefetch; return &m_nodes[i]; }
	};

	class DynamicStorage6 : public DynamicStorage<Codec3Axis6> {};

	template <typename STORAGE>
	class Tree : public STORAGE
	{
	public:
		typedef typename STORAGE::Codec Codec;
		struct Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			hkAabb m_aabb;
			hkPadSpu<int> m_index;
		};
		struct NodeContext : Slot
		{
			hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
			const Codec* m_node;
		};
		hkAabb m_domain;
		__forceinline bool isEmpty() const { return this->getNumNodes() == 0; }
		__forceinline void initializeRootContext(NodeContext& context, bool prefetch = true) const
		{
			context.m_aabb = m_domain;
			context.m_node = this->getNode(0, prefetch);
			context.m_index = 0;
		}
		__forceinline hkBool32 isInternal(const NodeContext& context) const { return context.m_node->isInternal(); }
		__forceinline void setContextFromSlot(const Slot& slot, NodeContext& context, bool prefetch = true) const
		{
			context.m_index = slot.m_index;
			context.m_node = this->getNode(slot.m_index, prefetch);
			context.m_aabb = slot.m_aabb;
		}
		__forceinline void setSlotFromContext(const NodeContext& context, Slot& slot) const
		{
			slot.m_aabb = context.m_aabb;
			slot.m_index = context.m_index;
		}
		__forceinline void fetchChildren(const NodeContext& parent, NodeContext* children, bool prefetch = true) const
		{
			const int c0 = parent.m_index + 1;
			const int c1 = parent.m_index + 2 * parent.m_node->getDelta();
			children[0].m_index = c0;
			children[1].m_index = c1;
			children[0].m_node = this->getNode(c0, prefetch);
			children[1].m_node = this->getNode(c1, prefetch);
			Codec::unpack(parent.m_aabb, *children[0].m_node, *children[1].m_node, children[0].m_aabb, children[1].m_aabb);
		}
		template <typename QUERY>
		__forceinline void processLeaf(const NodeContext& context, QUERY& query) const
		{
			query.processLeaf(context);
		}
	};

	class DefaultTreeStorage6 : public Tree<DynamicStorage6> {};
}

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
	__forceinline hkLocalArray(int capacity)
	{
		m_initialCapacity = capacity;
		m_localMemory = hkAllocateStack<T>(capacity);
		this->setDataUserFree(m_localMemory, 0, capacity);
	}
	__forceinline ~hkLocalArray()
	{
		if (this->m_data != m_localMemory)
		{
			this->clearAndDeallocate();
		}
		hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
	}
	T* m_localMemory;
	int m_initialCapacity;
};

struct hkcdTreeQueriesStacks
{
	template <int N, typename T>
	struct Dynamic
	{
		__forceinline Dynamic() : m_stack(N) {}
		__forceinline T& push() { return m_stack.expandOne(); }
		__forceinline const T& pop()
		{
			const int s = m_stack.getSize() - 1;
			const T& top = *(m_stack.begin() + s);
			m_stack.popBack();
			return top;
		}
		hkLocalArray<T> m_stack;
	};
};

struct hkcdRay
{
	hkVector4f m_origin;
	hkVector4f m_direction;
	hkVector4f m_invDirection;

	__forceinline hkSimdFloat32 getFraction() const
	{
		return m_direction.getComponent<3>();
	}
	__forceinline void setFraction(const hkSimdFloat32& f)
	{
		m_direction.setComponent<3>(f);
	}
};

static __forceinline hkBool32 hkcdRayDirectionAabbIntersect(
	const hkcdRay& ray,
	const hkAabb& aabb,
	hkSimdFloat32& fractionOut)
{
	hkVector4f d0; d0.setSub(aabb.m_min, ray.m_origin);
	hkVector4f d1; d1.setSub(aabb.m_max, ray.m_origin);
	d0.mul(ray.m_invDirection);
	d1.mul(ray.m_invDirection);
	hkVector4f tMin; tMin.setMin(d0, d1);
	hkVector4f tMax; tMax.setMax(d0, d1);
	hkSimdFloat32 nearVal = tMin.horizontalMax<3>();
	hkSimdFloat32 farVal = tMax.horizontalMin<3>();
	nearVal.setMax(nearVal, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	farVal.setMin(farVal, ray.getFraction());
	fractionOut = nearVal;
	return nearVal <= farVal;
}

static __forceinline hkBool32 hkcdIntersectRayAabb(
	const hkcdRay& ray,
	const hkAabb& aabb,
	hkSimdFloat32* fractionOut)
{
	return hkcdRayDirectionAabbIntersect(ray, aabb, *fractionOut);
}

class hkcdAabbTreeQueries
{
public:
	class RaycastCollector
	{
	public:
		virtual ~RaycastCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, hkSimdFloat32& fractionInOut) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedRaycastQuery
{
	hkcdAabbTreeQueries::RaycastCollector* m_collector;
	hkUint32 m_hasHit;
	__forceinline void processLeaf(const typename TREE::NodeContext& context, hkcdRay& ray)
	{
		hkSimdFloat32 fraction = ray.getFraction();
		m_hasHit |= m_collector->processLeaf(context.m_node->getData(), context.m_aabb, fraction);
		ray.setFraction(fraction);
	}
};

template <typename TREE>
struct WrappedClosestPointQuery
{
	typedef typename TREE::Handle Handle;
	Handle m_bestIndex;
	hkVector4f m_closestPoint;
	hkcdAabbTreeQueries::ClosestPointCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkVector4f closestPoint = point;
		hkSimdFloat32 distSq;
		if (m_collector)
		{
			distSq = m_collector->processLeaf(context.m_node->getData(), context.m_aabb, point, closestPoint, maxDistanceSquaredInOut);
		}
		else
		{
			closestPoint.setMax(closestPoint, context.m_aabb.m_min);
			closestPoint.setMin(closestPoint, context.m_aabb.m_max);
			distSq = closestPoint.distanceToSquared3(point);
		}
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_closestPoint = closestPoint;
			m_bestIndex = context.m_node->getData();
		}
		return 1;
	}
};

namespace hkgpMeshBase
{
	struct Vertex
	{
		hkUint8 m_pad0[0x10];
		hkVector4f m_source;
		hkVector4f m_position;
		hkVector4f m_normal;
		hkVector4f m_data;
		int m_refs;
		int m_tag;
	};
	struct Triangle
	{
		hkUint8 m_pad0[0x10];
		Vertex* m_vertices[3];
		hkUlong m_links[3];
		hkVector4f m_plane;
		int m_partId;
		int m_planeId;
		int m_material;
		hkUlong m_tag;
		hkUlong m_leafIdx;
	};
}

namespace hkgpMeshInternals
{
	struct SimpleCollector
	{
		hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator> m_triangles;
		__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context)
		{
			m_triangles.pushBack(reinterpret_cast<hkgpMeshBase::Triangle*>(context.m_node->getData()));
			return 1;
		}
	};

	struct TriangleOverlap
	{
		hkUint32 m_found;
		hkVector4f m_vertices[3];
		__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context)
		{
			const hkgpMeshBase::Triangle* tri = reinterpret_cast<const hkgpMeshBase::Triangle*>(context.m_node->getData());
			hkVector4f triVerts[3] = {
				tri->m_vertices[0]->m_position,
				tri->m_vertices[1]->m_position,
				tri->m_vertices[2]->m_position
			};
			m_found |= hkcdIntersectTriangleTriangle(m_vertices, triVerts);
			return !m_found;
		}
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
	};

	template <typename QUERY>
	struct AabbOverlapsWithEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkUint32 m_continue;
		hkAabb m_aabb;
		static __forceinline hkBool32 aabbOverlaps(const hkAabb& x, const hkAabb& y)
		{
			hkVector4fComparison r = x.m_max.greaterEqual(y.m_min);
			r.setAnd(r, y.m_max.greaterEqual(x.m_min));
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return m_continue && aabbOverlaps(m_aabb, context.m_aabb);
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			m_continue = m_continue && this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
	};

	template <typename QUERY>
	struct ClosestFromPointWrapper : BaseWrapper<QUERY>
	{
		hkVector4f m_point;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		static __forceinline hkSimdFloat32 pointAabbDistanceSquared(const hkVector4f& point, const hkAabb& aabb)
		{
			hkVector4f cp;
			cp.setMax(aabb.m_min, point);
			cp.setMin(aabb.m_max, cp);
			return point.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return pointAabbDistanceSquared(m_point, context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = pointAabbDistanceSquared(m_point, children[0].m_aabb);
			const hkSimdFloat32 d1 = pointAabbDistanceSquared(m_point, children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_point, m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct RayCastWrapper : BaseWrapper<QUERY>
	{
		hkcdRay m_ray;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkSimdFloat32 frac;
			return hkcdIntersectRayAabb(m_ray, context.m_aabb, &frac);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkSimdFloat32 d0, d1;
			const hkUint32 b0 = hkcdIntersectRayAabb(m_ray, children[0].m_aabb, &d0) ? 1 : 0;
			const hkUint32 b1 = hkcdIntersectRayAabb(m_ray, children[1].m_aabb, &d1) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_ray);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename QUERY>
	struct SphereCastWrapper : BaseWrapper<QUERY>
	{
		hkcdRay m_ray;
		hkSimdFloat32 m_radius;
		int m_selectResult;

		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			hkAabb aabb;
			aabb.m_min.setSub(context.m_aabb.m_min, m_radius);
			aabb.m_max.setAdd(context.m_aabb.m_max, m_radius);
			hkSimdFloat32 frac;
			return hkcdIntersectRayAabb(m_ray, aabb, &frac);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			hkAabb aabb0, aabb1;
			aabb0.m_min.setSub(children[0].m_aabb.m_min, m_radius);
			aabb0.m_max.setAdd(children[0].m_aabb.m_max, m_radius);
			aabb1.m_min.setSub(children[1].m_aabb.m_min, m_radius);
			aabb1.m_max.setAdd(children[1].m_aabb.m_max, m_radius);
			hkSimdFloat32 d0, d1;
			const hkUint32 b0 = hkcdIntersectRayAabb(m_ray, aabb0, &d0) ? 1 : 0;
			const hkUint32 b1 = hkcdIntersectRayAabb(m_ray, aabb1, &d1) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				m_selectResult = (d1 < d0);
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context, m_ray);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
template <typename TREE, typename STACK, typename QUERY>
void hkcdTreeQueries<STACK_TYPE, N_SIZE, HAS_GET_LEAF_TREE>::unary(const TREE& tree, STACK& stackInstance, QUERY& query)
{
	if (!tree.isEmpty())
	{
		const int stackBottom = stackInstance.m_stack.getSize();
		typename TREE::NodeContext context;
		tree.initializeRootContext(context);
		if (query.processNode(context))
		{
			while (true)
			{
				if (tree.isInternal(context))
				{
					typename TREE::NodeContext children[2];
					tree.fetchChildren(context, children);
					const hkUint32 mask = query.processChildren(children);
					if (mask)
					{
						switch (mask)
						{
						case 1:
							context = children[0];
							continue;
						case 2:
							context = children[1];
							continue;
						case 3:
							{
								const int first = query.select();
								tree.setSlotFromContext(children[1 - first], stackInstance.push());
								context = children[first];
								continue;
							}
						default:
							break;
						}
					}
				}
				else
				{
					tree.processLeaf(context, query);
				}
				if (stackInstance.m_stack.getSize() <= stackBottom)
				{
					break;
				}
				tree.setContextFromSlot(stackInstance.pop(), context);
			}
		}
	}
}

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,
    hkcdTreeQueriesStacks::Dynamic<64, hkUlong>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::TriangleOverlap>
>(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>&,
    hkcdTreeQueriesStacks::Dynamic<64, hkUlong>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<hkgpMeshInternals::TriangleOverlap>&
);
}   // namespace ns_hkcdTreeQueries_unary_hkgpMesh_7
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141974640
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_NearestFeaturePolicy_processLeaf_hkgpMeshBase_Triangle_hkVector4f_hkSimdFloat32 {
#define HK_DISABLE_MATH_CONSTRUCTORS


struct hkgpMeshBase
{
    struct Vertex;
    struct Triangle
    {
        Triangle* m_prev;
        Triangle* m_next;
        Vertex* m_vertices[3];
    };
};
struct hkGeometryProcessing
{
    static hkSimdFloat32 squaredDistanceFromPointToTriangle(const hkVector4f& point,
        const hkVector4f& a, const hkVector4f& b, const hkVector4f& c,
        hkVector4f& normal, hkVector4f* coordinates);
};
struct NearestFeaturePolicy
{
    hkVector4f m_normal;
    hkVector4f m_coordinates;
    hkgpMeshBase::Triangle* m_nearestTriangle;
    unsigned int processLeaf(hkgpMeshBase::Triangle* triangle,
        const hkVector4f& point, hkSimdFloat32& distanceSquared);
};

// src: PC_PDB_2019 0x141974640
unsigned int NearestFeaturePolicy::processLeaf(hkgpMeshBase::Triangle* triangle,
    const hkVector4f& point, hkSimdFloat32& distanceSquared)
{
    hkVector4f v[3] = {
        *reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(triangle->m_vertices[0]) + 32),
        *reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(triangle->m_vertices[1]) + 32),
        *reinterpret_cast<const hkVector4f*>(reinterpret_cast<const char*>(triangle->m_vertices[2]) + 32)
    };
    hkVector4f c, n;
    hkSimdFloat32 sqd = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v[0], v[1], v[2], n, &c);
    if (sqd.isLess(distanceSquared))
    {
        distanceSquared = sqd;
        m_nearestTriangle = triangle;
        m_normal = n;
        m_coordinates = c;
    }
    return 1;
}

}   // namespace ns_NearestFeaturePolicy_processLeaf_hkgpMeshBase_Triangle_hkVector4f_hkSimdFloat32
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
