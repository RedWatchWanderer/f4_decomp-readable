// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x14194a560
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpMesh_locate {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkgpMeshBase
{
	struct Triangle;

	struct Vertex
	{
		Vertex*		m_next;
		Vertex*		m_prev;
		void*		m_reserved[2];
		hkVector4f	m_position;
		hkVector4f	m_normal;
	};

	struct Edge
	{
		Edge() {}
		Edge(Triangle* t, int index) : m_triangle(t), m_index(index) {}

		Triangle*	m_triangle;
		int			m_index;
	};

	struct Triangle
	{
		Triangle*	next() const { return m_next; }
		Vertex*		vertex(int i) const { return m_vertices[i]; }
		Triangle*	link(int i) const { return (Triangle*)(m_links[i] & ~(hkUlong)3); }

		Triangle*	m_next;
		Triangle*	m_prev;
		Vertex*		m_vertices[3];
		hkUlong		m_links[3];
		hkVector4f	m_plane;
	};
};

// Function-local static Edge shared by the mesh queries (an invalid edge) and its init guard.
extern hkgpMeshBase::Edge hkgpTopology_Edge_e_2;
extern unsigned int hkgpTopology_Edge_local_static_guard_2;

struct NearestFeaturePolicy
{
	NearestFeaturePolicy() : m_triangle(0) { m_normal.setZero(); }

	hkVector4f					m_normal;
	hkVector4f					m_barycentric;
	hkgpMeshBase::Triangle*		m_triangle;
};

struct hkGeometryProcessing
{
	static hkSimdFloat32 __cdecl squaredDistanceFromPointToTriangle(const hkVector4f& x, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& normal, hkVector4f* barycentric);
};

// hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::closest<hkcdDynamicTree::Tree<DynamicStoragePtr>,NearestFeaturePolicy>
hkSimdFloat32 hkcdTreeQueries_closest_hkgpMesh(const void* tree, const hkVector4f& x, NearestFeaturePolicy& policy, const hkSimdFloat32& maxDistance);

class hkgpMesh
{
public:
	struct Location
	{
		struct Region
		{
			enum Type { NONE, TRIANGLE, EDGE, VERTEX };
			Region() {}
			Region(Type type, const hkgpMeshBase::Edge& feature) : m_type(type), m_feature(feature) {}
			Type				m_type;
			hkgpMeshBase::Edge	m_feature;
		};

		hkVector4f		m_normal;
		hkVector4f		m_pseudoNormal;
		hkVector4f		m_coordinates;
		hkVector4f		m_projection;
		hkSimdFloat32	m_squaredDistance;
		hkSimdFloat32	m_inside;
		Region			m_region;
	};

	void locate(const hkVector4f& x, Location& location, hkBool useTree) const;

	void*						m_reserved0[6];
	hkgpMeshBase::Triangle*		m_triangles;
	void*						m_reserved1;
	const void*					m_iconvexoverlap;
	void*						m_trianglesTree;
	hkArray<hkVector4f>			m_randSamples;
	hkArray<hkVector4f>			m_planes;
	hkArray<hkgpMeshBase::Triangle*>	m_planeRoots;
	void*						m_convexHull;
	bool						m_hasErrors;
	bool						m_hasPerVertexNormals;
	hkReal						m_epsMinEdgeSqLength;
	hkReal						m_epsMinTwiceTriangleArea;
};

static inline hkBool tryTree(const hkgpMesh* mesh, hkBool useTree, const hkVector4f& x, NearestFeaturePolicy& nfp, hkSimdFloat32& minDistance, const hkSimdFloat32& maxDist)
{
	if (useTree) { minDistance = hkcdTreeQueries_closest_hkgpMesh(mesh->m_trianglesTree, x, nfp, maxDist); return true; }
	return false;
}

// src: PC_PDB_2019 0x14194a560
void hkgpMesh::locate(const hkVector4f& x, Location& location, hkBool useTree) const
{
	if (!m_hasPerVertexNormals)
	{
		char assertBuf[512];
		hkErrStream ostr(assertBuf, sizeof(assertBuf));
		ostr << "assignVertexNormals not called";
		if (hkError::messageError(0x672b48d7, assertBuf, "GeometryProcessing\\Mesh\\hkgpMesh.cpp", 969))
		{
			__debugbreak();
		}
	}

	// Q14: zero vector made first, compared against the coordinates below
	hkVector4f zero; zero.setZero();
	NearestFeaturePolicy nfp;
	hkSimdFloat32 minDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
	if (tryTree(this, useTree, x, nfp, minDistance, hkSimdFloat32::getConstant<HK_QUADREAL_MAX>()))
	{
	}
	else
	{
		for (hkgpMeshBase::Triangle* t = m_triangles; t; t = t->next())
		{
			hkVector4f normal, barycentric;
			const hkVector4f vertices[3] = { t->vertex(0)->m_position, t->vertex(1)->m_position, t->vertex(2)->m_position };
			const hkSimdFloat32 distanceSquared = hkGeometryProcessing::squaredDistanceFromPointToTriangle(x, vertices[0], vertices[1], vertices[2], normal, &barycentric);
			if (distanceSquared.isLess(minDistance))
			{
				nfp.m_triangle = t;
				nfp.m_normal = normal;
				nfp.m_barycentric = barycentric;
				minDistance = distanceSquared;
			}
		}
	}

	hkSimdFloat32 absDistance; absDistance.setAbs(minDistance);
	const hkVector4fComparison isZero = absDistance.less(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
	hkSimdFloat32 squaredDistance = minDistance;
	squaredDistance.zeroIfTrue(isZero);

	location.m_pseudoNormal.setZero();
	if (nfp.m_triangle)
	{
		hkgpMeshBase::Triangle* t = nfp.m_triangle;
		location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
		location.m_normal = nfp.m_normal;
		location.m_coordinates = nfp.m_barycentric;
		location.m_squaredDistance = squaredDistance;
		location.m_normal.normalizeIfNotZero<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();

		const hkgpMeshBase::Vertex* v0 = t->vertex(0);
		const hkgpMeshBase::Vertex* v1 = t->vertex(1);
		const hkgpMeshBase::Vertex* v2 = t->vertex(2);
		location.m_projection.setMul(t->vertex(0)->m_position, location.m_coordinates.getComponent<0>());
		location.m_projection.addMul(t->vertex(1)->m_position, location.m_coordinates.getComponent<1>());
		location.m_projection.addMul(t->vertex(2)->m_position, location.m_coordinates.getComponent<2>());
		// Q14: region mask taken after the projection
		const int mask = location.m_coordinates.notEqual(zero).getMask<hkVector4ComparisonMask::MASK_XYZ>();

		location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		location.m_pseudoNormal = t->m_plane;
		location.m_region = Location::Region(Location::Region::TRIANGLE, hkgpMeshBase::Edge(t, 0));

		switch (mask)
		{
		case hkVector4ComparisonMask::MASK_Z:
			location.m_pseudoNormal = v2->m_normal;
			location.m_region = Location::Region(Location::Region::VERTEX, hkgpMeshBase::Edge(t, 2));
			break;
		case hkVector4ComparisonMask::MASK_Y:
			location.m_pseudoNormal = v1->m_normal;
			location.m_region = Location::Region(Location::Region::VERTEX, hkgpMeshBase::Edge(t, 1));
			break;
		case hkVector4ComparisonMask::MASK_YZ:
			if (hkgpMeshBase::Triangle* n = t->link(1)) location.m_pseudoNormal.add(n->m_plane);
			location.m_region = Location::Region(Location::Region::EDGE, hkgpMeshBase::Edge(t, 1));
			break;
		case hkVector4ComparisonMask::MASK_X:
			location.m_pseudoNormal = v0->m_normal;
			location.m_region = Location::Region(Location::Region::VERTEX, hkgpMeshBase::Edge(t, 0));
			break;
		case hkVector4ComparisonMask::MASK_XZ:
			if (hkgpMeshBase::Triangle* n = t->link(2)) location.m_pseudoNormal.add(n->m_plane);
			location.m_region = Location::Region(Location::Region::EDGE, hkgpMeshBase::Edge(t, 2));
			break;
		case hkVector4ComparisonMask::MASK_XY:
			if (hkgpMeshBase::Triangle* n = t->link(0)) location.m_pseudoNormal.add(n->m_plane);
			location.m_region = Location::Region(Location::Region::EDGE, hkgpMeshBase::Edge(t, 0));
			break;
		case hkVector4ComparisonMask::MASK_XYZ:
			if (location.m_squaredDistance.isEqualZero()) location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
			break;
		default:
			break;
		}

		if (!location.m_normal.dot<3>(location.m_pseudoNormal).isGreaterZero())
		{
			location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
		}
	}
	else
	{
		location.m_normal.setZero();
		location.m_coordinates.setZero();
		location.m_squaredDistance = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
		location.m_inside = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
		location.m_region.m_type = Location::Region::NONE;
		if (!(hkgpTopology_Edge_local_static_guard_2 & 1))
		{
			hkgpTopology_Edge_local_static_guard_2 |= 1;
			hkgpTopology_Edge_e_2.m_triangle = 0;
			hkgpTopology_Edge_e_2.m_index = 0;
		}
		location.m_region.m_feature = hkgpTopology_Edge_e_2;
	}
}
}   // namespace ns_hkgpMesh_locate
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14194ae40
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpMesh_append {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkGeometryProcessing
{
    template <typename T, const int PoolSize, typename ItemAlloc = hkContainerHeapAllocator>
    struct PoolAllocator
    {
        struct Pool;

        struct Item
        {
            T m_data;
            Pool* m_pool;
        };

        struct Pool
        {
            Item m_items[PoolSize];
            Item* m_free;
            Pool* m_prev;
            Pool* m_next;
            int m_used;
        };

        T* allocate(const T& x)
        {
            Pool* pool = m_firstPool;
            if (!pool || !pool->m_free) pool = allocateNewPool();
            if (pool)
            {
                Item* item = pool->m_free;
                pool->m_free = *(Item**)item;
                item->m_pool = pool;
                pool->m_used++;
                new (&item->m_data) T(x);
                return &item->m_data;
            }
            return 0;
        }

    private:
        Pool* allocateNewPool();
        Pool* m_firstPool;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkUlong Uid;

    template <typename T, typename BASE, typename ListAlloc = hkGeometryProcessing::PoolAllocator<T, 32> >
    struct List
    {
        struct Item : public BASE
        {
            T* next() const { return (m_next); }
            T* prev() const { return (m_prev); }

            Item() {}
            Item(const Item&) {}
            T* m_next;
            T* m_prev;
        };

        T* getFirst() const { return (m_used); }

        T* allocate(const T& x)
        {
            T* item = m_allocator.allocate(x);
            if (item)
            {
                item->m_prev = 0;
                item->m_next = m_used;
                if (m_used) m_used->m_prev = item;
                m_numUsed++;
                m_used = item;
            }
            return (item);
        }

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
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        VERTEX& vertex(int i) { return (m_vertices[i]); }
        Uid& link(int i) { return (m_links[i]); }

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

    VertexList m_vertices;
    TriangleList m_triangles;
};

struct hkgpMeshBase
{
    struct BaseVertex
    {
    };

    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, BaseVertex>
    {
        hkVector4 m_source;
        hkVector4 m_position;
        hkVector4 m_normal;
        hkVector4 m_data;
        int m_refs;
        int m_tag;
    };

    struct BaseTriangle
    {
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, BaseTriangle, Vertex*>
    {
        hkVector4 m_plane;
        int m_partId;
        int m_tag;      // src: reasoned (copied with the triangle; meaning not seen here)
        int m_marker;   // src: reasoned
        void* m_userData[2];  // src: reasoned (two pointer-sized fields at 0x60)
    };

    struct Edge
    {
        typedef Triangle tTriangle;
        typedef hkUlong Uid;
        Edge() {}
        Edge(Triangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        // Q14: the uid by value, index decoded first, as in the verified hkgpMesh Edge (0x141949820)
        Edge(Uid id) { m_index = (int)(id & 3); m_triangle = (Triangle*)(id & ~(hkUlong)3); }
        Edge link() const { return (Edge(m_triangle->link(m_index))); }
        Uid uid() const { return (hkUlong)m_triangle + (unsigned int)m_index; }
        Triangle* triangle() const { return (m_triangle); }
        bool isValid() const { return (triangle() != 0); }
        void bind(const Edge& edge) const
        {
            m_triangle->link(m_index) = edge.uid();
            if (edge.isValid()) edge.m_triangle->link(edge.m_index) = uid();
        }
    private:
        Triangle* m_triangle;
        int m_index;
    };
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle>
{
public:
    void append(hkgpMesh* other);
    void invalidateConvexHull();
};

// Q14: the game calls this instance's kept copy (0x1419657d0) while it inlines the vertex list's allocate;
// declared here, not defined, so it stays a call.
template <>
hkgpMeshBase::Triangle* hkgpMesh::TriangleList::allocate(const hkgpMeshBase::Triangle& x);

// src: PC_PDB_2019 0x14194ae40
void hkgpMesh::append(hkgpMesh* other)
{
    hkMap<hkUlong, hkUlong> vmap;
    hkMap<hkUlong, hkUlong> emap;
    for (Vertex* v = other->m_vertices.getFirst(); v; v = v->next())
    {
        vmap.insert((hkUlong)v, (hkUlong)m_vertices.allocate(*v));
    }
    for (Triangle* t = other->m_triangles.getFirst(); t; t = t->next())
    {
        Triangle* nt = m_triangles.allocate(*t);
        for (int i = 0; i < 3; ++i)
        {
            nt->vertex(i) = (Vertex*)vmap.getWithDefault((hkUlong)nt->vertex(i), 0);
        }
        for (int i = 0; i < 3; ++i)
        {
            Edge te(t, i);
            Edge ne(nt, i);
            // Q14: the link read through ne.link() at the test and again for the key (the game tests the raw link with
            // test reg,-4 and decodes it after); a named link Edge decodes it before the test.
            if (ne.link().isValid())
            {
                Edge le(emap.getWithDefault(ne.link().uid(), 0));
                if (le.isValid())
                {
                    emap.remove(te.uid());
                    ne.bind(le);
                }
                else
                {
                    emap.insert(te.uid(), ne.uid());
                }
            }
        }
    }
    invalidateConvexHull();
}
}   // namespace ns_hkgpMesh_append
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14194c850
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkgpMesh_appendFromGeometryRaw {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants g_vectorfConstants_2

extern void* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_5(void* self);
extern void* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_3(void* self);

namespace hkgpMeshBase
{
template <class T> struct Pool
{
    T m_storage[32];
    T* m_free;
    Pool *m_next, *m_previous;
    int m_count;
};

struct Vertex;
struct VertexData
{
    Vertex *m_next, *m_prev;
    hkVector4f m_source, m_position, m_normal, m_data;
    int m_refs, m_tag;
    void init() { m_refs = m_tag = -1; }
};

struct Vertex : VertexData
{
    Pool<Vertex>* m_pool;
    static Pool<Vertex>* allocateNewPool(void* allocator)
    {
        return static_cast<Pool<Vertex>*>(hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_5(allocator));
    }
};

struct Triangle
{
    Triangle *m_next, *m_prev;
    Vertex* m_vertices[3];
    hkUlong m_links[3];
    hkVector4f m_plane;
    int m_winding, m_flags, m_material;
    hkUlong m_userData;
    hkUlong m_tag;
    Pool<Triangle>* m_pool;
    void init() {}

    static Pool<Triangle>* allocateNewPool(void* allocator)
    {
        return static_cast<Pool<Triangle>*>(hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpMesh_3(allocator));
    }
};

template <class T> struct List
{
    Pool<T>* m_pool;
    T* m_first;
    int m_size;

    __forceinline T* allocate()
    {
        Pool<T>* pool = m_pool;
        if (!pool || !pool->m_free)
            pool = T::allocateNewPool(this);
        if (pool)
        {
            T* item = pool->m_free;
            pool->m_free = item->m_next;
            item->m_pool = pool;
            ++pool->m_count;
            item->init();
            item->m_prev = 0;
            item->m_next = m_first;
            if (m_first)
                m_first->m_prev = item;
            ++m_size;
            m_first = item;
            return item;
        }
        return 0;
    }
};

struct Edge
{
    Triangle* m_triangle;
    unsigned m_index;

    Edge(Triangle* t = 0, int i = 0) : m_triangle(t), m_index(i) {}
    hkUlong encoded() const { return hkUlong(m_triangle) + m_index; }
    void bind(const Edge& other) const
    {
        m_triangle->m_links[int(m_index)] = other.encoded();
        if (other.m_triangle)
            other.m_triangle->m_links[int(other.m_index)] = encoded();
    }
    static const Edge& null();
};
}

using namespace hkgpMeshBase;
extern unsigned hkgpTopology_Edge_local_static_guard_2;
extern Edge hkgpTopology_Edge_e_2;

__forceinline const Edge& Edge::null()
{
    if (!(hkgpTopology_Edge_local_static_guard_2 & 1))
    {
        hkgpTopology_Edge_local_static_guard_2 |= 1;
        hkgpTopology_Edge_e_2.m_triangle = 0;
        hkgpTopology_Edge_e_2.m_index = 0;
    }
    return hkgpTopology_Edge_e_2;
}

struct hkGeometry : hkReferencedObject
{
    struct Triangle
    {
        int m_a, m_b, m_c, m_material;
    };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkgpMesh : public hkReferencedObject
{
    List<Vertex> m_vertices;
    List<Triangle> m_triangles;

  public:
    void invalidateConvexHull();
    void appendFromGeometryRaw(const hkGeometry& geometry, const hkMatrix4f& transform, bool flip);
};

extern void hkgpMesh_reportDuplicatedEdge(hkgpMesh* self, const hkVector4f& a, const hkVector4f& b);
extern void hkgpMesh_reportInvalidEdgeWinding(hkgpMesh* self, const hkVector4f& a, const hkVector4f& b);

struct EdgeRecord
{
    Vertex *m_a, *m_b;
    Edge m_edge;
    int m_count;

    EdgeRecord(Vertex* a = 0, Vertex* b = 0) : m_a(a), m_b(b), m_count(0) {}

    bool operator==(const EdgeRecord& other) const
    {
        return (other.m_a == m_a && other.m_b == m_b) || (other.m_a == m_b && other.m_b == m_a);
    }

    unsigned hash() const
    {
        int a = int(hkUlong(m_a)), b = int(hkUlong(m_b));
        if (a > b)
        {
            int temp = a;
            a = b;
            b = temp;
        }
        return int((a * 0x2b743e5u) ^ (b * 0x5b23451u)) % 0x54e9d7;
    }
};

struct EdgeTable
{
    typedef hkArray<EdgeRecord> Bucket;
    hkArray<Bucket> m_buckets;
    int m_size;
    EdgeTable() : m_size(0) {}
    __forceinline void reset(int capacity)
    {
        m_buckets.clear();
        m_size = 0;
        m_buckets.setSize(capacity);
        for (int i = 0; i < capacity; ++i)
            m_buckets[i].clear();
    }
    EdgeRecord* find(const EdgeRecord& key)
    {
        Bucket& bucket = m_buckets[key.hash() % m_buckets.getSize()];
        int i = bucket.indexOf(key);
        return i == -1 ? 0 : &bucket[i];
    }
    EdgeRecord* insert(const EdgeRecord& key)
    {
        Bucket& bucket = m_buckets[key.hash() % m_buckets.getSize()];
        ++m_size;
        bucket.expandOne() = key;
        return &bucket.back();
    }
};

// src: PC_PDB_2019 0x14194c850
void hkgpMesh::appendFromGeometryRaw(const hkGeometry& geometry, const hkMatrix4f& transform, bool flip)
{
    const bool identity = transform.isApproximatelyEqual(hkMatrix4f::getIdentity(),
                                                         hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
    hkArray<Vertex*> vertices;
    EdgeTable edges;
    vertices.setSize(geometry.m_vertices.getSize(), 0);
    edges.reset(8209);
    for (int i = 0; i < geometry.m_triangles.getSize(); ++i)
    {
        const hkGeometry::Triangle& src = geometry.m_triangles[i];
        int indices[3];
        indices[0] = src.m_a;
        if (flip)
        {
            indices[1] = src.m_c;
            indices[2] = src.m_b;
        }
        else
        {
            indices[1] = src.m_b;
            indices[2] = src.m_c;
        }
        Vertex* v[3] = {0, 0, 0};
        for (int j = 0; j < 3; ++j)
        {
            Vertex*& vertex = vertices[indices[j]];
            if (!vertex)
            {
                vertex = m_vertices.allocate();
                vertex->m_source = geometry.m_vertices[indices[j]];
                vertex->m_data.setZero();
                if (identity)
                    vertex->m_position = vertex->m_source;
                else
                    transform.transformPosition(vertex->m_source, vertex->m_position);
                vertex->m_position.setW(vertex->m_source.getComponent<3>());
            }
            v[j] = vertex;
        }

        Vertex* first = v[0];
        hkVector4f ab, ac, plane;
        ab.setSub(v[1]->m_position, first->m_position);
        ac.setSub(v[2]->m_position, first->m_position);
        plane.setCross(ab, ac);
        if (!plane.normalizeIfNotZero<3>())
            continue;
        plane.setW(-first->m_position.dot<3>(plane));

        Triangle* triangle = m_triangles.allocate();
        triangle->m_winding = src.m_a < src.m_b;
        triangle->m_links[2] = triangle->m_links[1] = triangle->m_links[0] = 0;
        triangle->m_material = geometry.m_triangles[i].m_material;
        triangle->m_userData = 0;
        triangle->m_plane = plane;
        triangle->m_vertices[0] = v[0];
        triangle->m_vertices[1] = v[1];
        triangle->m_vertices[2] = v[2];
        for (int j = 0, prev = 2; j < 3; prev = j++)
        {

            EdgeRecord key(triangle->m_vertices[prev], triangle->m_vertices[j]);
            EdgeRecord* record = edges.find(key);
            if (!record)
                record = edges.insert(key);
            Vertex *a = key.m_a, *b = key.m_b;
            switch (++record->m_count)
            {
            case 1:
                record->m_edge = Edge(triangle, prev);
                break;
            case 2:
                if (a == record->m_b && b == record->m_a)
                {
                    Edge(triangle, prev).bind(record->m_edge);
                    record->m_edge = Edge::null();
                }
                else
                    hkgpMesh_reportInvalidEdgeWinding(this, a->m_position, b->m_position);
                break;
            default:
                hkgpMesh_reportDuplicatedEdge(this, a->m_position, b->m_position);
            }
        }
    }
    invalidateConvexHull();
}
}   // namespace ns_hkgpMesh_appendFromGeometryRaw
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141954350
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpMesh_retriangulateFromPlanes {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK
struct hkStridedVertices
{
    const hkReal* m_vertices;
    int m_numVertices;
    int m_striding;

    int getSize() const { return m_numVertices; }

    hkStridedVertices(const hkArrayBase<hkVector4>& vertices) { set(vertices); }

    void set(const hkArrayBase<hkVector4>& vertices)
    {
        set(vertices.begin(), vertices.getSize());
    }

    template <typename T>
    void set(const T* vertices, int count)
    {
        m_vertices = reinterpret_cast<const hkReal*>(vertices);
        m_numVertices = count;
        m_striding = sizeof(T);
    }
};

// src: Havok 2014.1.0 SDK
struct hkGeometryProcessing
{
    template <typename T, int N, typename ALLOCATOR>
    struct PoolAllocator
    {
        struct Item
        {
            __declspec(align(16)) hkUint8 m_data[sizeof(T)];
            __declspec(align(16)) void* m_pool;
        };

        struct Pool
        {
            Item m_items[N];
            Item* m_free;
            Pool* m_links[2];
            int m_used;
        };

        PoolAllocator() : m_firstPool(0) {}
        ~PoolAllocator() { clear(); }

        T* allocate() { return new (allocateItem()) T(); }

        void release(T* object)
        {
            if (object)
            {
                object->~T();
                Item* item((Item*)object);
                Pool* pool((Pool*)item->m_pool);
                if (0 == --pool->m_used)
                    releasePool(pool);
            }
        }

        bool needRelease() const { return false; }

        void clear()
        {
            while (m_firstPool)
                releasePool(m_firstPool);
        }

    private:
        Pool* allocateNewPool();

        Item* allocateItem()
        {
            Pool* pool = (m_firstPool && m_firstPool->m_free) ? m_firstPool : allocateNewPool();
            if (pool)
            {
                Item* item = pool->m_free;
                pool->m_free = *(Item**)item;
                item->m_pool = pool;
                ++pool->m_used;
                return item;
            }
            else
            {
                return 0;
            }
        }

        void releasePool(Pool* pool)
        {
            ALLOCATOR allocatorType;
            hkMemoryAllocator& allocator(allocatorType.get(0));
            if (pool->m_links[0]) pool->m_links[0]->m_links[1] = pool->m_links[1]; else m_firstPool = pool->m_links[1];
            if (pool->m_links[1]) pool->m_links[1]->m_links[0] = pool->m_links[0];
            pool->~Pool();
            allocator.blockFree(pool, sizeof(Pool));
        }

        Pool* m_firstPool;
    };
};

// src: Havok 2014.1.0 SDK
struct hkgpAbstractMeshDefinitions
{
    template <typename T, typename BASE, typename ALLOCATOR = hkGeometryProcessing::PoolAllocator<T, 32, hkContainerHeapAllocator> >
    struct List
    {
        struct Item : BASE
        {
            T* m_next;
            T* m_prev;
            Item() : BASE() {}
            T*& next() { return m_next; }
            T*& prev() { return m_prev; }
        };

        ALLOCATOR m_allocator;
        T* m_used;
        int m_numUsed;
        hkUint32 m_uid;

        List() : m_used(0), m_numUsed(0) {}
        ~List()
        {
            reset();
        }
        void reset()
        {
            if (m_allocator.needRelease())
            {
                while (m_used) release(m_used);
            }
            else
            {
                m_allocator.clear();
                m_used = 0;
                m_numUsed = 0;
            }
        }
        void release(T* item)
        {
            T* n = item->next();
            T* p = item->prev();
            if (n) n->prev() = p;
            if (p) p->next() = n; else m_used = n;
            m_numUsed--;
            m_allocator.release(item);
        }
        T* getFirst() const { return m_used; }
        T* allocate()
        {
            T* item = m_allocator.allocate();
            if (item)
            {
                item->prev() = 0;
                item->next() = m_used;
                if (m_used)
                    m_used->prev() = item;
                m_used = item;
                m_numUsed++;
            }
            return item;
        }
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : List<TRIANGLE, BASE>::Item
    {
        VERTEX m_vertices[3];
        hkUlong m_links[3];
        VERTEX& vertex(int i) { return m_vertices[i]; }
        hkUlong link(int i) const { return m_links[i]; }
        void setVertices(const VERTEX& a, const VERTEX& b, const VERTEX& c)
        {
            m_vertices[0] = a;
            m_vertices[1] = b;
            m_vertices[2] = c;
        }
    };
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
    typedef VERTEX Vertex;
    typedef TRIANGLE Triangle;
    typedef EDGE Edge;
    hkgpAbstractMeshDefinitions::List<VERTEX, typename VERTEX::tBase,
        hkGeometryProcessing::PoolAllocator<VERTEX, 32, ALLOCATOR> > m_vertices;
    hkgpAbstractMeshDefinitions::List<TRIANGLE, typename VERTEX::tBase,
        hkGeometryProcessing::PoolAllocator<TRIANGLE, 32, ALLOCATOR> > m_triangles;
    virtual ~hkgpAbstractMesh() {}
};

// src: Havok 2014.1.0 SDK
struct hkgpTopology
{
    // src: Havok 2014.1.0 SDK hkgpTopology.h (packed Uid: HKGP_TOPOLOGY_UNPACKED_UID 0)
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i) { i = (hkUint32)(uid & 3); uid = hkClearBits(uid, 3); t = *(T**)&uid; }
    typedef hkUlong Uid;
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }
    template <typename EDGE, typename TRIANGLE, typename VERTEX>
    struct Edge
    {
        TRIANGLE* m_triangle;
        hkUint32 m_index;

        Edge() {}
        Edge(TRIANGLE* t, unsigned i) : m_triangle(t), m_index(i) {}
        Edge(const hkgpTopology::Uid& id) { hkgpTopology::unpackUid(id, m_triangle, m_index); }
        static unsigned ip1mod3(unsigned i) { return (0x09 >> (i << 1)) & 3; }
        TRIANGLE* triangle() const { return m_triangle; }
        // src: Havok 2014.1.0 SDK hkgpTopology.h
        bool isValid() const { return (triangle() != 0); }
        bool isNaked() const { return (!link().isValid()); }
        int index() const { return (int)m_index; }
        VERTEX& start() const { return m_triangle->vertex(m_index); }
        VERTEX& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
        EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
    };
};

// src: Havok 2014.1.0 SDK
namespace __hkMatrix4UtilAlgo
{
    hkResult setInverse(const hkMatrix4f& m, hkMatrix4f& out, hkSimdFloat32Parameter epsilon);
}

// src: Havok 2014.1.0 SDK
struct hkgpTriangulatorBase
{
    struct VertexBase {};
    struct TriangleBase {};

    template <typename ALLOCATOR>
    struct DefaultEdgeData
    {
        hkInplaceArray<hkUlong, 2, ALLOCATOR> m_tags;
        explicit DefaultEdgeData(hkUlong tag) { m_tags.pushBack(tag); }
    };

    template <typename EDGEDATA, typename ALLOCATOR>
    struct SparseEdgeDataPolicy
    {
        struct EdgeDataHashTable;
        EdgeDataHashTable* m_edgeData;
        hkGeometryProcessing::PoolAllocator<EDGEDATA, 32, ALLOCATOR> m_edgeDataAllocator;
        SparseEdgeDataPolicy() : m_edgeData(0) {}
        ~SparseEdgeDataPolicy();
    };
};

template <typename ALLOCATOR, typename VERTEXBASE, typename TRIANGLEBASE,
          typename EDGEDATA, typename EDGEDATAPOLICY, int ORIENTATION, int ROOT_BITS, int BITS, int SETS>
class hkgpTriangulatorType : public hkReferencedObject
{
public:
    struct Vertex;

    // The low bit of the region determines whether a face is inside.
    struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle, TRIANGLEBASE, Vertex*>
    {
        hkUint16 m_sets;
        hkUint16 m_constraints : 3;
        hkUint16 m_root : 1;
        hkUint16 m_marker : 1;
        hkUint16 m_region : 11;
    };

    struct Edge : hkgpTopology::Edge<Edge, Triangle, Vertex*> {};

    struct Location
    {
        int m_type;
        Edge m_edge;
    };

    struct Insertion
    {
        enum Type { SUCCESS = 0 };
        Type m_type;
        Edge m_edge;
    };

    typedef hkgpAbstractMesh<Edge, Vertex, Triangle, ALLOCATOR> Mesh;
    Mesh m_mesh;
    hkInplaceArray<Edge, 64, ALLOCATOR> m_stack;
    EDGEDATAPOLICY m_edgeDataPolicy;
    Triangle* m_roots[1 << (2 * ROOT_BITS)];
    int m_margin;
    hkUint8 m_status;
    hkMatrix4 m_localToWorld;
    hkMatrix4 m_worldToLocal;

    hkgpTriangulatorType()
    {
        m_status = 0;
        hkVector4 dmin, dmax;
        dmin.set(-1, -1, 0, 0);
        dmax.set(1, 1, 0, 0);
        setDomain(dmin, dmax, 0, true);
    }
    virtual ~hkgpTriangulatorType() { reset(); }

    enum { cfgBoundary = (1 << BITS) - 1 };

    // src: Havok 2014.1.0 SDK
    void setDomain(const hkVector4& dmin, const hkVector4& dmax, hkReal angle, bool margin)
    {
        m_margin = margin ? 1 : 0;
        hkSimdReal invExt;
        invExt.setReciprocal<HK_ACC_FULL, HK_DIV_IGNORE>(hkSimdReal::fromInt32(cfgBoundary - m_margin * 2));
        hkVector4 scl;
        hkSimdReal s, c;
        hkVector4Util::sinCos(hkSimdReal::fromFloat(angle), s, c);
        scl.setSub(dmax, dmin);
        scl.mul(invExt);

        hkSimdReal zero;
        zero.setZero();
        m_localToWorld.setIdentity();

        m_localToWorld.getColumn(0).set(c * scl.getComponent<0>(), -s * scl.getComponent<0>(), zero, zero);
        m_localToWorld.getColumn(1).set(s * scl.getComponent<1>(), c * scl.getComponent<1>(), zero, zero);
        hkVector4& column = m_localToWorld.getColumn(3);
        column.setSelect<hkVector4ComparisonMask::MASK_XY>(dmin, hkVector4::getConstant<HK_QUADREAL_0001>());

        __hkMatrix4UtilAlgo::setInverse(m_localToWorld, m_worldToLocal, zero);
        reset();
    }

    void setDomainFromPoints(const hkStridedVertices& points, const hkMatrix4& worldToXYPlane, bool margin, bool keepRatio)
    {
        /* Calculate domain bounds */
        hkVector4 dmin;
        dmin.setConstant<HK_QUADREAL_MAX>();
        hkVector4 dmax;
        dmax.setConstant<HK_QUADREAL_MINUS_MAX>();
        for (int i = 0, ni = points.getSize(); i < ni; ++i)
        {
            hkVector4 tp;
            hkVector4 vt;
            vt.load<3, HK_IO_NATIVE_ALIGNED>(hkAddByteOffsetConst(points.m_vertices, i * points.m_striding));
            vt.zeroComponent<3>(); // avoid calc with NaNs
            worldToXYPlane.transformPosition(vt, tp);
            dmin.setMin(dmin, tp);
            dmax.setMax(dmax, tp);
        }
        /* Fixup zero bounds */
        {
            const hkSimdReal minExtend = hkSimdReal::getConstant<HK_QUADREAL_EPS>() * hkSimdReal::fromFloat(100.0f);
            hkVector4 diff;
            diff.setSub(dmax, dmin);
            hkVector4 minExtendV;
            minExtendV.setAll(minExtend);
            const hkVector4Comparison diffLTminExtend = diff.less(minExtendV);
            hkVector4 minSub;
            minSub.setSub(dmin, minExtend);
            hkVector4 maxAdd;
            maxAdd.setAdd(dmax, minExtend);
            dmin.setSelect(diffLTminExtend, minSub, dmin);
            dmax.setSelect(diffLTminExtend, maxAdd, dmax);
        }
        /* Keep ratio */
        hkVector4 extents;
        extents.setSub(dmax, dmin);
        if (keepRatio)
        {
            if (extents.getComponent<0>().isGreater(extents.getComponent<1>()))
            {
                const hkSimdReal half = (extents.getComponent<0>() - extents.getComponent<1>()) * hkSimdReal::getConstant<HK_QUADREAL_INV_2>();
                dmin.setComponent<1>(dmin.getComponent<1>() - half);
                dmax.setComponent<1>(dmax.getComponent<1>() + half);
                extents.broadcast<0>();
            }
            else
            {
                const hkSimdReal half = (extents.getComponent<1>() - extents.getComponent<0>()) * hkSimdReal::getConstant<HK_QUADREAL_INV_2>();
                dmin.setComponent<0>(dmin.getComponent<0>() - half);
                dmax.setComponent<0>(dmax.getComponent<0>() + half);
                extents.broadcast<1>();
            }
        }
        /* Evaluate transforms */
        m_margin = margin ? 1 : 0;
        hkVector4 ext;
        ext.setAll(hkSimdReal::fromInt32(cfgBoundary - m_margin * 2));
        ext.div<HK_ACC_MID, HK_DIV_SET_ZERO>(extents);
        ext.setComponent<2>(hkSimdReal::getConstant<HK_QUADREAL_1>());
        ext.setComponent<3>(hkSimdReal::getConstant<HK_QUADREAL_1>());
        hkMatrix4 trs;
        trs.setDiagonal(ext);
        hkVector4 offDiag;
        offDiag.setAll(hkSimdReal::fromInt32(m_margin));
        offDiag.subMul(dmin, ext);
        hkVector4 col3;
        col3.setSelect<hkVector4ComparisonMask::MASK_XY>(offDiag, trs.getColumn<3>());
        trs.setColumn<3>(col3);
        m_worldToLocal.setMul(trs, worldToXYPlane);
        __hkMatrix4UtilAlgo::setInverse(m_worldToLocal, m_localToWorld, hkSimdReal::getConstant<HK_QUADREAL_0>());
        reset();
    }

    void setDomainFromPlanarPoints(const hkStridedVertices& points, hkVector4Parameter planeNormal, bool margin, bool keepRatio, bool useMainAxis)
    {
        hkMatrix4 mat;
        mat.setIdentity();
        if (useMainAxis)
        {
            int majorAxis = planeNormal.getIndexOfMaxAbsComponent<3>();
            hkVector4 t = mat.getColumn<2>();
            mat.setColumn<2>(mat.getColumn(majorAxis));
            mat.setColumn(majorAxis, t);
            if (majorAxis < 2 && planeNormal.getComponent(majorAxis).isGreaterZero())
            {
                hkVector4 c0;
                c0.setNeg<4>(mat.getColumn<0>());
                hkVector4 c1;
                c1.setNeg<4>(mat.getColumn<1>());
                mat.setColumn<0>(c0);
                mat.setColumn<1>(c1);
            }
            else if (majorAxis == 2 && planeNormal.getComponent(majorAxis).isLessZero())
            {
                hkVector4 c0;
                c0.setNeg<4>(mat.getColumn<0>());
                mat.setColumn<0>(c0);
            }
        }
        else
        {
            const hkVector4& xyPlane = hkVector4::getConstant<HK_QUADREAL_0010>();
            hkQuaternion rot;
            hkQuaternionUtil::_computeShortestRotation(planeNormal, xyPlane, rot);
            hkTransform trs;
            trs.setRotation(rot);
            trs.setTranslation(hkVector4::getZero());
            mat.set(trs);
        }

        setDomainFromPoints(points, mat, margin, keepRatio);
    }

    void reset(bool createDomainTriangulation = true);
    Location locateVertex(int, int) const;
    Insertion insertVertex(int, int, bool, const Location&, bool);
    Insertion insertEdge(int, int, int, int, bool, const EDGEDATA*);
    Insertion insertEdge(const Vertex& v0, const Vertex& v1, bool conform, const EDGEDATA* data)
    {
        return insertEdge(v0.m_x, v0.m_y, v1.m_x, v1.m_y, conform, data);
    }

    Insertion insertEdge(const Vertex& v0, const Vertex& v1, bool conform, const EDGEDATA& data)
    {
        return insertEdge(v0, v1, conform, &data);
    }

    int partition();
    void conformEdges();

    void quantize(hkVector4Parameter v, Vertex& result) const
    {
        const int bmi = m_margin;
        const int bmx = cfgBoundary - m_margin;
        hkVector4 negRound, posRound, rounded;
        negRound.setSub(v, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
        posRound.setAdd(v, hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
        rounded.setSelect(v.lessZero(), negRound, posRound);
        hkIntVector roundedInt;
        roundedInt.setConvertF32toS32(rounded);
        result.m_x = hkMath::clamp(int(roundedInt.getU32<0>()), bmi, bmx);
        result.m_y = hkMath::clamp(int(roundedInt.getU32<1>()), bmi, bmx);
    }

    void transformUnquantized(hkVector4Parameter v, hkVector4& x) const
    {
        m_worldToLocal.transformPosition(v, x);
    }

    void transform(hkVector4Parameter v, Vertex& result) const
    {
        hkVector4 x;
        transformUnquantized(v, x);
        quantize(x, result);
    }

    Insertion insertVertex(int x, int y, bool conform)
    {
        const Location location(locateVertex(x, y));
        return insertVertex(x, y, conform, location, false);
    }

    Insertion insertVertex(const Vertex& v, bool conform)
    {
        return insertVertex(v.m_x, v.m_y, conform);
    }
};

template <typename ALLOCATOR, typename VERTEXBASE, typename TRIANGLEBASE,
          typename EDGEDATA, typename EDGEDATAPOLICY, int ORIENTATION, int ROOT_BITS, int BITS, int SETS>
struct hkgpTriangulatorType<ALLOCATOR, VERTEXBASE, TRIANGLEBASE, EDGEDATA, EDGEDATAPOLICY,
                            ORIENTATION, ROOT_BITS, BITS, SETS>::Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex, VERTEXBASE>
{
    int m_x, m_y;
    hkUlong m_constraint : 1;
    hkUlong m_marker : 1;
    hkUlong m_data : 62;
};

typedef hkgpTriangulatorBase::DefaultEdgeData<hkContainerHeapAllocator> EdgeData;
typedef hkgpTriangulatorType<hkContainerHeapAllocator, hkgpTriangulatorBase::VertexBase,
    hkgpTriangulatorBase::TriangleBase, EdgeData,
    hkgpTriangulatorBase::SparseEdgeDataPolicy<EdgeData, hkContainerHeapAllocator>,
    -1, 4, 15, 0> Triangulator;

// src: PC_PDB_2019 0x141954350
// Vertex and triangle fields inferred from mesh access and pool allocation.
struct hkgpMeshBase
{
    struct VertexBase {};
    struct TriangleBase {};

    struct Vertex : hkgpAbstractMeshDefinitions::Vertex<Vertex, VertexBase>
    {
        int m_index;
        hkVector4 m_position;
    };
    struct Triangle : hkgpAbstractMeshDefinitions::Triangle<Triangle, TriangleBase, Vertex*>
    {
        // src: Havok 2013.2 SDK hkgpMesh.h
        hkVector4& position(int i) { return (vertex(i)->m_position); }

        hkVector4 m_plane;
        int m_index;
        int m_planeIndex;
        int m_material;
        hkUlong m_data;
    };
    struct Edge : hkgpTopology::Edge<Edge, Triangle, Vertex*>
    {
        Edge(Triangle* t, unsigned i) : hkgpTopology::Edge<Edge, Triangle, Vertex*>(t, i) {}
        Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Triangle, Vertex*>(id) {}
    };
};

class hkgpMesh : public hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle>
{
public:
    struct IConvexOverlap;
    const IConvexOverlap* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4> m_randSamples;
    hkArray<hkVector4> m_planes;
    hkArray<Triangle*> m_planeRoots;
    class hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;

    void remapPlaneIndex(int, int);
    void removePlaneTriangles(int);
    int removeOrphanVertices();
    void rebuildTrianglesTree(float);
    void retriangulateFromPlanes();
};

// src: PC_PDB_2019 0x141954350
void hkgpMesh::retriangulateFromPlanes()
{
    // Move superseded triangles to a single unused plane index for removal.
    const int retiredPlane = m_planes.getSize();
    if (!retiredPlane)
        return;

    hkArray<hkArray<Edge> > planesBoundaries;
    hkArray<int> planesMaterials;
    planesBoundaries.setSize(m_planes.getSize());
    planesMaterials.setSize(m_planes.getSize(), -1);

    // Keep only edges with no neighbor on the same plane.
    for (Triangle* t = m_triangles.getFirst(); t; t = t->next())
    {
        const int plane = t->m_planeIndex;
        if (plane < 0)
            continue;
        planesMaterials[plane] = t->m_material;
        for (int i = 0; i < 3; ++i)
        {
            Edge e(t, i);
            if (e.isNaked() || e.link().triangle()->m_planeIndex != plane)
                planesBoundaries[plane].pushBack(e);
        }
    }

    for (int plane = 0; plane < planesBoundaries.getSize(); ++plane)
    {
        const hkArray<Edge>& boundary = planesBoundaries[plane];
        hkArray<hkVector4> allVertices;
        allVertices.setSize(boundary.getSize());
        for (int i = 0; i < boundary.getSize(); ++i)
            allVertices[i] = boundary[i].triangle()->position(boundary[i].index());

        Triangulator triangulator;
        triangulator.setDomainFromPlanarPoints(allVertices, m_planes[plane], true, true, false);
        for (int i = 0; i < allVertices.getSize(); ++i)
        {
            Triangulator::Vertex v;
            triangulator.transform(allVertices[i], v);
            Triangulator::Insertion ins = triangulator.insertVertex(v, true);
            if (ins.m_type == Triangulator::Insertion::SUCCESS)
                ins.m_edge.start()->m_data = i;
        }

        for (int i = 0; i < boundary.getSize(); ++i)
        {
            Triangulator::Vertex a, b;
            triangulator.transform(boundary[i].triangle()->position(boundary[i].index()), a);
            triangulator.transform(boundary[i].end()->m_position, b);
            EdgeData data(reinterpret_cast<hkUlong>(&boundary[i]));
            triangulator.insertEdge(a, b, true, data);
        }

        if (triangulator.partition() > 1)
        {
            triangulator.conformEdges();
            remapPlaneIndex(plane, retiredPlane);
            for (Triangulator::Triangle* t = triangulator.m_mesh.m_triangles.getFirst(); t; t = t->next())
            {
                if (!(t->m_region & 1))
                    continue;

                Vertex* a = boundary[int(t->vertex(0)->m_data)].start();
                Vertex* b = boundary[int(t->vertex(1)->m_data)].start();
                Vertex* c = boundary[int(t->vertex(2)->m_data)].start();
                Triangle* replacement = m_triangles.allocate();
                replacement->m_index = -1;
                for (int j = 0; j < 3; ++j)
                    replacement->m_links[j] = 0;
                replacement->m_plane = m_planes[plane];
                replacement->m_planeIndex = plane;
                replacement->m_material = planesMaterials[plane];
                replacement->setVertices(a, b, c);
            }
        }
    }

    removePlaneTriangles(retiredPlane);
    removeOrphanVertices();
    rebuildTrianglesTree(0.0f);
    m_hasPerVertexNormals = false;
}
}   // namespace ns_hkgpMesh_retriangulateFromPlanes
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195d460
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hkgpMesh {
// hkcdTreeQueries<Dynamic,64,0>::UnaryTrampoline<..,0>::processLeaf<Tree<DynamicStoragePtr>, Dynamic<64,hkUint64>,
// AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>> (hkgpMesh.cpp): the unary tree walk hands a leaf to the
// early-exit wrapper, which runs the convex-shape/triangle overlap policy on it while the query has not asked to stop.
#define HK_DISABLE_MATH_CONSTRUCTORS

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
        hkUint8 m_pad28[0x18];
        hkVector4f m_plane;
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

struct hkgpMesh : public hkgpMeshBase
{
    struct IConvexOverlap
    {
        struct IConvexShape
        {
            virtual ~IConvexShape() {}
            virtual int getMaxIndex() const = 0;
            virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const = 0;
        };

        virtual ~IConvexOverlap() {}
        virtual hkReal distance(const IConvexShape* shapeA, const IConvexShape* shapeB, bool allowPenetration) const = 0;
    };

    struct TriangleShape : public IConvexOverlap::IConvexShape
    {
        __forceinline TriangleShape(const Triangle* triangle) : m_triangle(triangle) {}
        int getMaxIndex() const;
        void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const;

        const Triangle* m_triangle;
    };
};

struct CollideShapeTriangle
{
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
    {
        hkgpMeshBase::Triangle* t = (hkgpMeshBase::Triangle*)leaf.m_node->getData();
        const hkVector4f plane = t->m_plane;
        hkVector4f negPlane; negPlane.setNeg<4>(t->m_plane);
        hkSimdFloat32 margin; margin.setMax(hkSimdFloat32::fromFloat(1e-6f), -m_minDist);
        hkVector4f support;
        m_shape->getSupportingVertex(plane, support);
        if (t->m_plane.dot4xyz1(support) < margin) return 1;
        m_shape->getSupportingVertex(negPlane, support);
        if (t->m_plane.dot4xyz1(support) > -margin) return 1;
        hkgpMesh::TriangleShape triShape(t);
        const hkSimdFloat32 d = hkSimdFloat32::fromFloat(m_ioverlap->distance(m_shape, &triShape, m_allowPenetration));
        if (d > m_minDist) return 1;
        m_overlapping = true;
        if (m_triangles)
        {
            m_triangles->pushBack(t);
            return 1;
        }
        return 0;
    }

    hkSimdFloat32 m_minDist;
    const hkgpMesh::IConvexOverlap* m_ioverlap;
    hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
    bool m_overlapping;
    bool m_allowPenetration;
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
    struct AabbOverlapsWithEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        __forceinline void processLeaf(const NODE_CONTEXT& leaf)
        {
            m_continue = m_continue && this->m_query->processLeaf(leaf);
        }

        hkUint32 m_continue;
        hkAabb m_aabb;
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline
    {
        template <typename TREE, typename STACK, typename QUERY>
        static void processLeaf(const TREE& tree, STACK& stack, QUERY& query, const typename TREE::NodeContext& context);
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195d460
template <>
template <>
template <>
void hkcdDynamicQueries64::UnaryTrampoline<hkcdDynamicQueries64, 0>::processLeaf<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>, hkcdTreeQueriesStacks::Dynamic<64, hkUint64>,
    hkcdDynamicQueries64::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle> >(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>& tree, hkcdTreeQueriesStacks::Dynamic<64, hkUint64>& stack,
    hkcdDynamicQueries64::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>& query,
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context)
{
    query.processLeaf(context);
}
}   // namespace ns_hkcdTreeQueries_UnaryTrampoline_processLeaf_hkgpMesh
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195d7e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_hkgpMesh {
// hkcdTreeQueries<Dynamic,64,0>::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>::processLeaf<NodeContext> (hkgpMesh.cpp):
// runs the convex-shape/triangle overlap policy on a leaf while the query has not asked to stop.
#define HK_DISABLE_MATH_CONSTRUCTORS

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
        hkUint8 m_pad28[0x18];
        hkVector4f m_plane;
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

struct hkgpMesh : public hkgpMeshBase
{
    struct IConvexOverlap
    {
        struct IConvexShape
        {
            virtual ~IConvexShape() {}
            virtual int getMaxIndex() const = 0;
            virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const = 0;
        };

        virtual ~IConvexOverlap() {}
        virtual hkReal distance(const IConvexShape* shapeA, const IConvexShape* shapeB, bool allowPenetration) const = 0;
    };

    struct TriangleShape : public IConvexOverlap::IConvexShape
    {
        __forceinline TriangleShape(const Triangle* triangle) : m_triangle(triangle) {}
        int getMaxIndex() const;
        void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const;

        const Triangle* m_triangle;
    };
};

struct CollideShapeTriangle
{
    __forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
    {
        hkgpMeshBase::Triangle* t = (hkgpMeshBase::Triangle*)leaf.m_node->getData();
        const hkVector4f plane = t->m_plane;
        hkVector4f negPlane; negPlane.setNeg<4>(t->m_plane);
        hkSimdFloat32 margin; margin.setMax(hkSimdFloat32::fromFloat(1e-6f), -m_minDist);
        hkVector4f support;
        m_shape->getSupportingVertex(plane, support);
        if (t->m_plane.dot4xyz1(support) < margin) return 1;
        m_shape->getSupportingVertex(negPlane, support);
        if (t->m_plane.dot4xyz1(support) > -margin) return 1;
        hkgpMesh::TriangleShape triShape(t);
        const hkSimdFloat32 d = hkSimdFloat32::fromFloat(m_ioverlap->distance(m_shape, &triShape, m_allowPenetration));
        if (d > m_minDist) return 1;
        m_overlapping = true;
        if (m_triangles)
        {
            m_triangles->pushBack(t);
            return 1;
        }
        return 0;
    }

    hkSimdFloat32 m_minDist;
    const hkgpMesh::IConvexOverlap* m_ioverlap;
    hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
    bool m_overlapping;
    bool m_allowPenetration;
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
    struct AabbOverlapsWithEarlyExitWrapper : public BaseWrapper<QUERY>
    {
        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);

        hkUint32 m_continue;
        hkAabb m_aabb;
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;

// src: PC_PDB_2019 0x14195d7e0
template <>
template <>
template <>
void hkcdDynamicQueries64::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>::processLeaf<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext>(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    m_continue = m_continue && this->m_query->processLeaf(leaf);
}
}   // namespace ns_hkcdTreeQueries_AabbOverlapsWithEarlyExitWrapper_processLeaf_hkgpMesh
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14195ec70
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkcdTreeQueries_unary_hkgpMesh_5 {
// src: PC_PDB_2019 0x14195ec70
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkcdDynamicTree
{
	struct AnisotropicMetric
	{
		struct MetricData
		{
			hkVector4f m_center;
			hkVector4f m_extent;
		};

		__forceinline void metricInitialize(const hkAabb& aabb, MetricData& data) const
		{
			aabb.getCenter2(data.m_center);
			aabb.getExtents(data.m_extent);
		}

		template <typename CODEC>
		__forceinline int metricSelect(const MetricData& data, const CODEC* __restrict nodeA, const CODEC* __restrict nodeB) const
		{
			hkAabb aabbA, aabbB;
			nodeA->getAabb(aabbA);
			nodeB->getAabb(aabbB);

			hkVector4f cA, cB, eA, eB;
			aabbA.getExtents(eA);
			aabbB.getExtents(eB);
			aabbA.getCenter2(cA);
			aabbB.getCenter2(cB);

			cA.sub(data.m_center);
			cB.sub(data.m_center);
			eA.add(data.m_extent);
			eB.add(data.m_extent);

			const hkSimdFloat32 costA = cA.lengthSquared<3>() * eA.horizontalAdd<3>();
			const hkSimdFloat32 costB = cB.lengthSquared<3>() * eB.horizontalAdd<3>();
			return (costA > costB) ? 1 : 0;
		}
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
		__forceinline void include(const hkAabb& aabb) { m_aabb.includeAabb(aabb); }
		__forceinline void merge(const hkAabb& a, const hkAabb& b) { m_aabb.setUnion(a, b); }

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

	struct Codec32
	{
		typedef hkUint16 Handle;
		static const hkUint16 INVALID_NODE_HANDLE = 0;

		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

		__forceinline hkBool32 isInternal() const { return getChild(0) != 0; }
		__forceinline hkUint16 getParent() const { return (hkUint16)m_aabb.m_min.getInt16W(); }
		__forceinline void setParent(hkUint16 p) { m_aabb.m_min.setInt24W((int)p); }
		__forceinline hkUint16 getChild(int i) const { return reinterpret_cast<const hkUint16*>(&m_aabb.m_max)[6 + i]; }
		__forceinline void setChild(int i, hkUint16 c) { reinterpret_cast<hkUint16*>(&m_aabb.m_max)[6 + i] = c; }
		__forceinline hkUint16 getData() const { return getChild(1); }
		__forceinline void setData(hkUint16 d) { setChild(0, 0); setChild(1, d); }
		__forceinline void getAabb(hkAabb& out) const
		{
			out.m_min = m_aabb.m_min;
			out.m_max.setXYZ_0(m_aabb.m_max);
		}
		__forceinline void setAabb(const hkAabb& in)
		{
			m_aabb.m_min.setXYZ(in.m_min);
			m_aabb.m_max.setXYZ(in.m_max);
		}
		__forceinline void include(const hkAabb& aabb)
		{
			hkAabb box;
			box.m_max.setXYZ_0(m_aabb.m_max);
			box.m_min.setMin(aabb.m_min, m_aabb.m_min);
			box.m_max.setMax(aabb.m_max, box.m_max);
			setAabb(box);
		}
		__forceinline void merge(const hkAabb& a, const hkAabb& b)
		{
			hkAabb u;
			u.setUnion(a, b);
			setAabb(u);
		}

		hkAabb m_aabb;
	};

	template <int STORAGE_FLAGS, typename METRIC, typename CODEC>
	struct DynamicStorage : METRIC
	{
		typedef CODEC Codec;
		typedef typename CODEC::Handle Handle;

		hkArray<CODEC, hkContainerHeapAllocator> m_nodes;
		Handle m_firstFree;

		__forceinline void releaseAll()
		{
			m_nodes.clearAndDeallocate();
			m_firstFree = 0;
		}
		__forceinline DynamicStorage() { releaseAll(); }
		__forceinline ~DynamicStorage() {}

		hkResult reserveNodes(int numNodes);

		__forceinline void releaseNode(Handle idx)
		{
			*reinterpret_cast<Handle*>(&m_nodes[(int)idx]) = m_firstFree;
			m_firstFree = idx;
		}

		__forceinline Handle getNextFreeNode(Handle node) const
		{
			return *reinterpret_cast<const Handle*>(&m_nodes[(int)node]);
		}

		__forceinline Handle allocateNode()
		{
			if (m_firstFree == 0)
			{
				reserveNodes(1);
			}
			const Handle index = m_firstFree;
			m_firstFree = getNextFreeNode(m_firstFree);
			return index;
		}
	};

	template <typename CODEC>
	struct DefaultDynamicStorage : DynamicStorage<0, AnisotropicMetric, CODEC>
	{
	};

	struct DynamicStoragePtr : DefaultDynamicStorage<CodecRawUlong> {};
	struct DynamicStorage32 : DefaultDynamicStorage<CodecRawUint> {};
	struct DynamicStorage16 : DefaultDynamicStorage<Codec32> {};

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
		__forceinline Handle getIndex(const Codec* n) const { return (Handle)(n - this->m_nodes.begin()); }

		__forceinline int internalIndex(Handle parentIdx, Handle childIdx) const
		{
			return getNode(parentIdx)->getChild(1) == childIdx ? 1 : 0;
		}

		__forceinline void replaceChild(Handle parentIdx, Handle oldChild, Handle newChild)
		{
			getNode(parentIdx)->setChild(internalIndex(parentIdx, oldChild), newChild);
		}

		__forceinline hkUlong getRoot() const { return m_root; }

		__forceinline int getLevel(Handle node) const
		{
			int level = 0;
			for (Handle p = getNode(node)->getParent(); p != 0; p = getNode(p)->getParent())
			{
				++level;
			}
			return level;
		}

		__forceinline Handle nextLeftNode(Handle node, Handle root = 0) const
		{
			const Codec* n = getNode(node);
			if (n->isInternal())
			{
				return n->getChild(0);
			}
			else
			{
				Handle p = n->getParent();
				Handle c = node;
				while (p != root && getNode(p)->getChild(1) == c)
				{
					c = p;
					p = getNode(p)->getParent();
				}
				const Handle next = (p != 0) ? getNode(p)->getChild(1) : c;
				return (p == root && next == c) ? 0 : next;
			}
		}

		__forceinline int getHeight(Handle node) const
		{
			int maxHeight = 0;
			if (node != 0)
			{
				const int baseLevel = getLevel(node);
				for (Handle n = node; n != 0; n = nextLeftNode(n, node))
				{
					if (!getNode(n)->isInternal())
					{
						const int h = getLevel(n) - baseLevel;
						if (maxHeight < h)
						{
							maxHeight = h;
						}
					}
				}
			}
			return maxHeight;
		}

		__forceinline int countLeaves(Handle node) const
		{
			int count = 0;
			if (node != 0)
			{
				if (getNode(node)->isInternal())
				{
					for (Handle n = getNode(node)->getChild(0); n != 0; n = nextLeftNode(n, node))
					{
						count += !getNode(n)->isInternal();
					}
				}
				else
				{
					count = 1;
				}
			}
			return count;
		}

		__forceinline hkSimdFloat32 surfaceArea(Handle node) const
		{
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			hkVector4f extents;
			aabb.getExtents(extents);
			hkVector4f yzx;
			yzx.setPermutation<hkVectorPermutation::YZXW>(extents);
			return extents.dot<3>(yzx);
		}

		__forceinline void updateAabbFromChildren(Handle node)
		{
			Codec* n = getNode(node);
			hkAabb a, b;
			getNode(n->getChild(0))->getAabb(a);
			getNode(n->getChild(1))->getAabb(b);
			n->merge(a, b);
		}

		__forceinline hkBool32 updateAabbFromChildrenAndCheckContainement(Handle node, const hkAabb& childAabb)
		{
			updateAabbFromChildren(node);
			hkAabb aabb;
			getNode(node)->getAabb(aabb);
			return aabb.contains(childAabb);
		}

		__forceinline Handle internalRemove(Handle leaf, const hkAabb& leafAabb)
		{
			if (leaf == m_root)
			{
				m_root = 0;
				return 0;
			}
			const Handle parentIdx = getNode(leaf)->getParent();
			Codec* parent = getNode(parentIdx);
			const Handle siblingIdx = parent->getChild(1 - internalIndex(parentIdx, leaf));
			Codec* sibling = getNode(siblingIdx);
			if (parent->getParent() != 0)
			{
				const Handle grandParent = parent->getParent();
				sibling->setParent(grandParent);
				replaceChild(grandParent, parentIdx, siblingIdx);
				this->releaseNode(parentIdx);
				for (Handle p = grandParent; p != 0; p = getNode(p)->getParent())
				{
					if (updateAabbFromChildrenAndCheckContainement(p, leafAabb))
					{
						break;
					}
				}
				return grandParent;
			}
			else
			{
				this->releaseNode(m_root);
				m_root = getIndex(sibling);
				sibling->setParent(0);
				return 0;
			}
		}

		hkUlong rotateLeft(hkUlong node);
		hkUlong rotateRight(hkUlong node);

	protected:
		void internalInsert(Handle leafIndex, Handle insertionPoint, const hkAabb& leafAabb);
		void internalInsert(Handle leafIndex, Handle insertionPoint);

	public:
		template <typename T>
		Handle insert(const hkAabb& aabb, T data);
		void update(Handle leaf, const hkAabb& aabb);
		void balance(int maxDelta, Handle node);
		hkSimdFloat32 computeCost() const;
		void attachBranch(const Tree<STORAGE>& branch, Handle leaf);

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

class hkcdAabbTreeQueries
{
public:
	class AabbCollector
	{
	public:
		virtual ~AabbCollector() {}
		virtual hkUint32 processLeaf(hkUint32 leafKey, const hkAabb& aabb) = 0;
	};
	class ClosestPointCollector
	{
	public:
		virtual ~ClosestPointCollector() {}
		virtual hkSimdFloat32 processLeaf(hkUint32 leafKey, const hkAabb& aabb, const hkVector4f& point, hkVector4f& closestPointOut, const hkSimdFloat32& maxDistanceSquared) = 0;
	};
};

template <typename TREE>
struct WrappedAabbHitsQuery
{
	hkArray<hkUint32, hkContainerTempAllocator>& m_hits;
	hkResult& m_resultOut;
	__forceinline WrappedAabbHitsQuery(hkArray<hkUint32, hkContainerTempAllocator>& hits, hkResult& resultOut) : m_hits(hits), m_resultOut(resultOut) {}
	__forceinline void processLeaf(const typename TREE::NodeContext& context)
	{
		if (m_resultOut == HK_SUCCESS)
		{
			if (m_hits.reserve(m_hits.getSize() + 1) != HK_SUCCESS)
			{
				m_resultOut = HK_FAILURE;
			}
			else
			{
				m_hits.pushBackUnchecked(context.m_node->getData());
			}
		}
	}
};

template <typename TREE>
struct WrappedAabbQuery
{
	hkcdAabbTreeQueries::AabbCollector* m_collector;
	__forceinline hkUint32 processLeaf(const typename TREE::NodeContext& context)
	{
		return m_collector->processLeaf(context.m_node->getData(), context.m_aabb);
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

namespace hkcdStaticTree
{
	struct Codec3Axis
	{
		hkUint8 m_xyz[3];
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		static __forceinline void unpack(const hkAabb& parent, const Codec3Axis& c0, const Codec3Axis& c1, hkAabb& aabb0, hkAabb& aabb1)
		{
			static __declspec(align(16)) const hkFloat32 s_inv226[4] = { 1.0f / 226.0f, 1.0f / 226.0f, 1.0f / 226.0f, 1.0f / 226.0f };
			static __declspec(align(16)) const hkUint32 s_mask[4] = { 15, 15, 15, 0 };

			hkVector4f scale;
			scale.setSub(parent.m_max, parent.m_min);
			scale.mul(*reinterpret_cast<const hkVector4f*>(s_inv226));

			const hkIntVector& mask = *reinterpret_cast<const hkIntVector*>(s_mask);

			hkIntVector raw0; raw0.load<1>((const hkUint32*)c0.m_xyz);
			hkIntVector unpacked0; unpacked0.setSplit8To32(raw0);
			hkIntVector raw1; raw1.load<1>((const hkUint32*)c1.m_xyz);
			hkIntVector unpacked1; unpacked1.setSplit8To32(raw1);

			hkIntVector hi0; hi0.setShiftRight32(unpacked0, 4);
			hkIntVector lo0; lo0.setAnd(unpacked0, mask);
			hkIntVector hi1; hi1.setShiftRight32(unpacked1, 4);
			hkIntVector lo1; lo1.setAnd(unpacked1, mask);

			hkVector4f fMin0, fMax0, fMin1, fMax1;
			hi0.convertS32ToF32(fMin0);
			lo0.convertS32ToF32(fMax0);
			hi1.convertS32ToF32(fMin1);
			lo1.convertS32ToF32(fMax1);

			fMin0.mul(fMin0); fMin0.mul(scale); fMin0.add(parent.m_min); aabb0.m_min = fMin0;
			fMax0.mul(fMax0); fMax0.mul(scale); aabb0.m_max.setSub(parent.m_max, fMax0);
			fMin1.mul(fMin1); fMin1.mul(scale); fMin1.add(parent.m_min); aabb1.m_min = fMin1;
			fMax1.mul(fMax1); fMax1.mul(scale); aabb1.m_max.setSub(parent.m_max, fMax1);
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

namespace hknpExternMeshShapeInternals
{
	struct GetClosestPointsToConvexQueryUnscaled
	{
		hkUint8 m_pad[0xa0];
		hkUint32 processLeaf(int leafData, hkSimdFloat32& maxDistanceSquaredInOut);
	};
}

template <template <int, typename> class STACK_TYPE, int N_SIZE, int HAS_GET_LEAF_TREE>
struct hkcdTreeQueries
{
	static __forceinline hkUint32 zeroOrOne(hkUint32 x) { return x ? 1 : 0; }

	template <typename QUERY>
	struct BaseWrapper
	{
		QUERY& m_query;
		__forceinline BaseWrapper(QUERY& q) : m_query(q) {}
	};

	template <typename QUERY>
	struct AabbOverlapsNoEarlyExitWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			const hkVector4fComparison a = m_aabb.m_max.greaterEqual(context.m_aabb.m_min);
			const hkVector4fComparison b = context.m_aabb.m_max.greaterEqual(m_aabb.m_min);
			hkVector4fComparison r; r.setAnd(a, b);
			return r.allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children) const
		{
			return (processNode(children[0]) ? 1 : 0) | (processNode(children[1]) ? 2 : 0);
		}
		__forceinline int select() const { return 0; }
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
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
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
	struct ClosestFromAabbWrapper : BaseWrapper<QUERY>
	{
		hkAabb m_aabb;
		hkVector4f m_center;
		hkVector4f m_extents;
		hkSimdFloat32 m_distanceSquared;
		int m_selectResult;

		__forceinline hkSimdFloat32 AabbAabbDistanceSquared(const hkAabb& aabb) const
		{
			hkAabb enlarged;
			enlarged.m_min.setSub(aabb.m_min, m_extents);
			enlarged.m_max.setAdd(aabb.m_max, m_extents);
			hkVector4f cp;
			cp.setMax(enlarged.m_min, m_center);
			cp.setMin(enlarged.m_max, cp);
			return m_center.distanceToSquared3(cp);
		}
		template <typename NODE_CONTEXT>
		__forceinline hkBool32 processNode(const NODE_CONTEXT& context) const
		{
			return AabbAabbDistanceSquared(context.m_aabb) <= m_distanceSquared;
		}
		template <typename NODE_CONTEXT>
		__forceinline hkUint32 processChildren(const NODE_CONTEXT* children)
		{
			const hkSimdFloat32 d0 = AabbAabbDistanceSquared(children[0].m_aabb);
			const hkSimdFloat32 d1 = AabbAabbDistanceSquared(children[1].m_aabb);
			const hkUint32 b0 = (d0 <= m_distanceSquared);
			const hkUint32 b1 = (d1 <= m_distanceSquared) ? 2 : 0;
			const hkUint32 mask = b0 | b1;
			if (mask == 3)
			{
				if (d1 < d0) m_selectResult = 1; else m_selectResult = 0;
			}
			return mask;
		}
		template <typename NODE_CONTEXT>
		__forceinline void processLeaf(const NODE_CONTEXT& context)
		{
			this->m_query.processLeaf(context.m_node->getData(), m_distanceSquared);
		}
		__forceinline int select() const { return m_selectResult; }
	};

	template <typename TREE, typename STACK, typename QUERY>
	static void unary(const TREE& tree, STACK& stackInstance, QUERY& query);
};

template <typename TREE>
struct HkcdUnaryLeafDispatch
{
	template <typename STACK, typename QUERY>
	static __forceinline void processLeaf(const TREE& tree, STACK& stackInstance, QUERY& query, const typename TREE::NodeContext& context)
	{
		tree.processLeaf(context, query);
	}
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

struct hkGeometry : hkReferencedObject
{
	struct Triangle
	{
		hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;
		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};
	hkArray<hkVector4f, hkContainerHeapAllocator> m_vertices;
	hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
};

namespace hkgpIndexedMeshDefinitions
{
	struct Triangle
	{
		hkUint8 m_pad0[0x40];
		hkUlong m_index;
		int m_set;
		int m_material;
		int m_flags;
		int m_lidx;
	};
	struct Edge
	{
		Triangle* m_triangle;
		hkUint32 m_index;
	};
}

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

struct hkGeometryProcessing
{
	static hkSimdFloat32 __cdecl squaredDistanceFromPointToTriangle(const hkVector4f& point, const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, hkVector4f& normalOut, hkVector4f* coordsOut);
};

namespace hkGeometryProcessingInternals
{
	struct TJunctionsQuery
	{
		bool m_found;
		hkSimdFloat32 m_distanceSq;
		hkGeometry& m_geometry;
		hkgpIndexedMeshDefinitions::Edge m_edge;
		int m_verticesIndex[3];
		hkVector4f m_verticesPosition[3];

		bool processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context);
	};

	struct NearestFeaturePolicy
	{
		const hkcdDynamicTree::CodecRawUlong* m_leaf;
		__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
		{
			hkVector4f center;
			context.m_aabb.getCenter(center);
			const hkSimdFloat32 dSq = point.distanceToSquared3(center);
			if (dSq < maxDistanceSquaredInOut)
			{
				maxDistanceSquaredInOut = dSq;
				m_leaf = context.m_node;
			}
			return 1;
		}
	};
}

struct NearestFeaturePolicy
{
	hkVector4f m_normal;
	hkVector4f m_coordinates;
	hkgpMeshBase::Triangle* m_nearestTriangle;

	__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context, const hkVector4f& point, hkSimdFloat32& maxDistanceSquaredInOut)
	{
		hkgpMeshBase::Triangle* tri = reinterpret_cast<hkgpMeshBase::Triangle*>(context.m_node->getData());
		hkVector4f v0 = tri->m_vertices[0]->m_position;
		hkVector4f v1 = tri->m_vertices[1]->m_position;
		hkVector4f v2 = tri->m_vertices[2]->m_position;
		hkVector4f normal;
		hkVector4f coords;
		const hkSimdFloat32 distSq = hkGeometryProcessing::squaredDistanceFromPointToTriangle(point, v0, v1, v2, normal, &coords);
		if (distSq < maxDistanceSquaredInOut)
		{
			maxDistanceSquaredInOut = distSq;
			m_normal = normal;
			m_coordinates = coords;
			m_nearestTriangle = tri;
		}
		return 1;
	}
};

namespace hkgpMesh
{
	class IConvexOverlap
	{
	public:
		class IConvexShape
		{
		public:
			virtual ~IConvexShape() {}
			virtual int getMaxIndex() const { return 0; }
			virtual void getSupportingVertex(const hkVector4f& dir, hkVector4f& vertexOut) const = 0;
			virtual hkAabb getBoundingBox() const = 0;
		};
		virtual ~IConvexOverlap() {}
		virtual hkFloat32 distance(const IConvexShape* a, const IConvexShape* b, bool allowPenetration) const = 0;
		virtual bool checkOverlap(const IConvexShape* a, const IConvexShape* b, hkFloat32 minDist) const = 0;
	};

	struct TriangleShape : IConvexOverlap::IConvexShape
	{
		__forceinline TriangleShape(hkgpMeshBase::Triangle* tri) : m_triangle(tri) {}
		virtual ~TriangleShape() {}
		virtual void getSupportingVertex(const hkVector4f& dir, hkVector4f& vertexOut) const { (void)dir; (void)vertexOut; }
		virtual hkAabb getBoundingBox() const { hkAabb a; return a; }
		hkgpMeshBase::Triangle* m_triangle;
	};
}

struct CollideShapeTriangle
{
	hkSimdFloat32 m_minDist;
	const hkgpMesh::IConvexOverlap* m_ioverlap;
	hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
	hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
	bool m_overlapping;
	bool m_allowPenetration;

	__forceinline hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& context)
	{
		hkgpMeshBase::Triangle* tri = reinterpret_cast<hkgpMeshBase::Triangle*>(context.m_node->getData());
		const hkVector4f& plane = tri->m_plane;
		hkVector4f planeCopy = plane;
		hkVector4f negPlane; negPlane.setNeg<4>(plane);
		hkSimdFloat32 zero; zero.setZero();
		hkSimdFloat32 eps; eps.setFromFloat(1e-6f);
		hkSimdFloat32 thresh; thresh.setMax(eps, zero - m_minDist);
		hkVector4f sup;
		m_shape->getSupportingVertex(planeCopy, sup);
		if (plane.dot4xyz1(sup) < thresh)
		{
			return 1;
		}
		m_shape->getSupportingVertex(negPlane, sup);
		if (plane.dot4xyz1(sup) > zero - thresh)
		{
			return 1;
		}
		hkgpMesh::TriangleShape triShape(tri);
		const hkFloat32 dist = m_ioverlap->distance(m_shape, &triShape, m_allowPenetration);
		if (hkSimdFloat32::fromFloat(dist) > m_minDist)
		{
			return 1;
		}
		m_overlapping = true;
		if (m_triangles != 0)
		{
			m_triangles->pushBack(tri);
			return 1;
		}
		return 0;
	}
};

template void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::unary<
    hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,
    hkcdTreeQueriesStacks::Dynamic<64, hkUlong>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>
>(
    const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>&,
    hkcdTreeQueriesStacks::Dynamic<64, hkUlong>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<CollideShapeTriangle>&
);
}   // namespace ns_hkcdTreeQueries_unary_hkgpMesh_5
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419743e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_CollideShapeTriangle_processLeaf {
// CollideShapeTriangle::processLeaf (hkgpMesh.cpp): tests one mesh triangle of the dynamic tree against a convex shape
// (support points on both sides of the triangle plane, then the full overlap distance) and collects the overlapping ones.
#define HK_DISABLE_MATH_CONSTRUCTORS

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
        hkUint8 m_pad28[0x18];
        hkVector4f m_plane;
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

struct hkgpMesh : public hkgpMeshBase
{
    struct IConvexOverlap
    {
        struct IConvexShape
        {
            virtual ~IConvexShape() {}
            virtual int getMaxIndex() const = 0;
            virtual void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const = 0;
        };

        virtual ~IConvexOverlap() {}
        virtual hkReal distance(const IConvexShape* shapeA, const IConvexShape* shapeB, bool allowPenetration) const = 0;
    };

    struct TriangleShape : public IConvexOverlap::IConvexShape
    {
        __forceinline TriangleShape(const Triangle* triangle) : m_triangle(triangle) {}
        int getMaxIndex() const;
        void getSupportingVertex(const hkVector4f& direction, hkVector4f& vertexOut) const;

        const Triangle* m_triangle;
    };
};

struct CollideShapeTriangle
{
    hkUint32 processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf);

    hkSimdFloat32 m_minDist;
    const hkgpMesh::IConvexOverlap* m_ioverlap;
    hkgpMesh::IConvexOverlap::IConvexShape* m_shape;
    hkArray<hkgpMeshBase::Triangle*, hkContainerHeapAllocator>* m_triangles;
    bool m_overlapping;
    bool m_allowPenetration;
};

// src: PC_PDB_2019 0x1419743e0
hkUint32 CollideShapeTriangle::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>::NodeContext& leaf)
{
    hkgpMeshBase::Triangle* t = (hkgpMeshBase::Triangle*)leaf.m_node->getData();
    const hkVector4f plane = t->m_plane;
    hkVector4f negPlane; negPlane.setNeg<4>(t->m_plane);
    hkSimdFloat32 margin; margin.setMax(hkSimdFloat32::fromFloat(1e-6f), -m_minDist);
    hkVector4f support;
    m_shape->getSupportingVertex(plane, support);
    if (t->m_plane.dot4xyz1(support) < margin) return 1;
    m_shape->getSupportingVertex(negPlane, support);
    if (t->m_plane.dot4xyz1(support) > -margin) return 1;
    hkgpMesh::TriangleShape triShape(t);
    const hkSimdFloat32 d = hkSimdFloat32::fromFloat(m_ioverlap->distance(m_shape, &triShape, m_allowPenetration));
    if (d > m_minDist) return 1;
    m_overlapping = true;
    if (m_triangles)
    {
        m_triangles->pushBack(t);
        return 1;
    }
    return 0;
}
}   // namespace ns_CollideShapeTriangle_processLeaf
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
