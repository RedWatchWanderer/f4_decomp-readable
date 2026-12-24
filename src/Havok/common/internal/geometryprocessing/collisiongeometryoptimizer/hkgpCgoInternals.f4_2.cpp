// Functions of Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals in the original source (src: PDB 1.10.155).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419efdc0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpCgoInternal_load {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/hkGeometry.h
struct hkGeometry : public hkReferencedObject
{
	struct Triangle
	{
		int m_a;
		int m_b;
		int m_c;
		int m_material;
	};

	hkArray<hkVector4f> m_vertices;
	hkArray<Triangle> m_triangles;
};

// src: Havok 2014.1.0 SDK, Common/GeometryUtilities/Misc/hkGeometryUtils.h
class hkGeometryUtils
{
public:
	static void weldVertices(hkGeometry&, float);
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h
class hkgpTopology
{
public:
	typedef hkUlong Uid;

	static __forceinline Uid packUid(void* t, hkUint32 i) { return reinterpret_cast<hkUlong>(t) + i; }
	template <typename T>
	static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i)
	{
		i = static_cast<hkUint32>(uid & 3);
		uid = uid & ~hkUlong(3);
		t = reinterpret_cast<T*>(uid);
	}

	template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
	struct Edge
	{
		typedef VERTEX tVertex;
		typedef VERTEX_MEMBER tMVertex;
		typedef TRIANGLE tTriangle;

		static __forceinline unsigned ip1mod3(unsigned i) { return (0x09 >> (i << 1)) & 3; }
		static __forceinline unsigned ip2mod3(unsigned i) { return (0x12 >> (i << 1)) & 3; }

		__forceinline Edge() {}
		__forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
		__forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

		__forceinline EDGE next() const { return EDGE(m_triangle, ip1mod3(m_index)); }
		__forceinline EDGE prev() const { return EDGE(m_triangle, ip2mod3(m_index)); }
		__forceinline EDGE link() const { return EDGE(m_triangle->link(m_index)); }
		__forceinline tTriangle* triangle() const { return m_triangle; }
		__forceinline int index() const { return static_cast<int>(m_index); }
		__forceinline tMVertex& start() const { return m_triangle->vertex(m_index); }
		__forceinline tMVertex& end() const { return m_triangle->vertex(ip1mod3(m_index)); }
		__forceinline tMVertex& apex() const { return m_triangle->vertex(ip2mod3(m_index)); }
		__forceinline bool isValid() const { return triangle() != 0; }
		__forceinline bool isNaked() const { return !link().isValid(); }
		__forceinline bool isMaster() const { return tVertex::isOrdered(start(), end()) || isNaked(); }

	protected:
		tTriangle* m_triangle;
		hkUint32 m_index;
	};
};

// src: Havok 2013.2.0 SDK, hkgpIndexedMesh.h (mesh definitions)
struct hkgpIndexedMeshDefinitions
{
	struct Vertex
	{
		Vertex* m_next;
		Vertex* m_prev;
		hkUlong m_index;
		int m_lidx;
		int m_numRefs;

		__forceinline Vertex* next() const { return m_next; }
		__forceinline int compare(const Vertex& other) const
		{
			return m_index < other.m_index ? -1 : (m_index > other.m_index ? +1 : 0);
		}
		static __forceinline bool isOrdered(const Vertex* a, const Vertex* b)
		{
			const int c = a->compare(*b);
			if (c < 0) return true;
			if (c > 0) return false;
			return true;
		}
	};

	struct Triangle
	{
		Triangle* m_next;
		Triangle* m_prev;
		Vertex* m_vertices[3];
		hkUlong m_links[3];
		hkUlong m_index;
		int m_set;
		int m_material;
		int m_flags;
		int m_lidx;

		__forceinline Triangle* next() const { return m_next; }
		__forceinline Vertex*& vertex(int i) { return m_vertices[i]; }
		__forceinline Vertex* const& vertex(int i) const { return m_vertices[i]; }
		__forceinline hkUlong& link(int i) { return m_links[i]; }
		__forceinline hkUlong link(int i) const { return m_links[i]; }
	};

	struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
	{
		Edge() : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>() {}
		Edge(Triangle* t, unsigned e) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, e) {}
		Edge(hkgpTopology::Uid id) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(id) {}
	};
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR = hkContainerHeapAllocator>
class hkgpAbstractMesh : public hkReferencedObject
{
public:
	typedef ALLOCATOR Allocator;
	typedef TRIANGLE Triangle;
	typedef VERTEX Vertex;
	typedef EDGE Edge;

	struct VertexIterator
	{
	private:
		friend class hkgpAbstractMesh;
		VertexIterator() {}
		VertexIterator(Vertex* first) : m_vertex(first) {}
		Vertex* m_vertex;

	public:
		__forceinline VertexIterator& operator++() { if (m_vertex) m_vertex = m_vertex->next(); return *this; }
		__forceinline Vertex* operator()() const { return m_vertex; }
		operator const VertexIterator*() const { return m_vertex ? this : 0; }
	};

	struct TriangleIterator
	{
	private:
		friend class hkgpAbstractMesh;
		TriangleIterator() {}
		TriangleIterator(Triangle* first) : m_triangle(first) {}
		Triangle* m_triangle;

	public:
		__forceinline TriangleIterator& operator++() { if (m_triangle) m_triangle = m_triangle->next(); return *this; }
		__forceinline Triangle* operator()() const { return m_triangle; }
		__forceinline operator const TriangleIterator*() const { return m_triangle ? this : 0; }
	};

	struct EdgeIterator
	{
	private:
		friend class hkgpAbstractMesh;
		EdgeIterator() {}
		EdgeIterator(Edge first) : m_edge(first) { if (m_edge.isValid() && !m_edge.isMaster()) next(); }
		Edge m_edge;

	public:
		__forceinline EdgeIterator& operator++() { if (m_edge.isValid()) next(); return *this; }
		__forceinline Edge operator()() const { return m_edge; }
		__forceinline operator const EdgeIterator*() const { return m_edge.isValid() ? this : 0; }

	private:
		inline void next();
	};

	struct VertexList
	{
		void* m_firstPool;
		Vertex* m_used;
		int m_numUsed;
		hkUint32 m_uid;
		__forceinline Vertex* getFirst() const { return m_used; }
	};

	struct TriangleList
	{
		void* m_firstPool;
		Triangle* m_used;
		int m_numUsed;
		hkUint32 m_uid;
		__forceinline Triangle* getFirst() const { return m_used; }
	};

	virtual ~hkgpAbstractMesh();
	virtual void reset();

	__forceinline VertexIterator getVertexIterator() const { return VertexIterator(m_vertices.getFirst()); }
	__forceinline TriangleIterator getTriangleIterator() const { return TriangleIterator(m_triangles.getFirst()); }
	__forceinline EdgeIterator getEdgeIterator() const { return EdgeIterator(Edge(m_triangles.getFirst(), 0)); }

	VertexList m_vertices;
	TriangleList m_triangles;
};

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.inl
template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR>
inline void hkgpAbstractMesh<EDGE, VERTEX, TRIANGLE, ALLOCATOR>::EdgeIterator::next()
{
	for (; m_edge.isValid();)
	{
		do
		{
			m_edge = m_edge.next();
		} while (m_edge.index() && !m_edge.isMaster());
		if (m_edge.index() == 0 || !m_edge.isMaster())
		{
			m_edge = Edge(m_edge.triangle()->next(), 0);
			if (m_edge.isValid() && m_edge.isMaster()) break;
		}
		else break;
	}
}

// src: Havok 2013.2.0 SDK, hkgpIndexedMesh.h
class hkgpIndexedMesh : public hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator>
{
public:
	typedef hkgpAbstractMesh<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkContainerHeapAllocator> Parent;

	struct EdgeBarrier
	{
		virtual ~EdgeBarrier() {}
		virtual bool isBlocked(Edge e) const { return false; }
	};

	struct SetInfos
	{
		hkArray<int> m_links;
	};

	void appendFromGeometry(const hkGeometry& geometry);
	void computeSets(const EdgeBarrier& barriers);

	hkUint8 unknown040[0x10];
	hkUint8 unknown050[0x18];
	hkArray<hkUlong> m_invalidTriangles;
	int m_nakedEdges;
	hkArray<SetInfos> m_sets;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/BitField/hkBitField.h
template <class Storage>
struct hkBitFieldStorage
{
	__forceinline hkBitFieldStorage() : m_words(), m_numBits(0) {}
	Storage m_words;
	int m_numBits;
};

typedef hkBitFieldStorage< hkArray<hkUint32> > hkBitFieldArrayStorage;

template <class Storage>
class hkBitFieldBase
{
public:
	__forceinline hkBitFieldBase() : m_storage() {}
	inline ~hkBitFieldBase() {}

	__forceinline int get(int index) const
	{
		const int wordIdx = index >> 5;
		return (m_storage.m_words[wordIdx] >> (index & 31)) & 1;
	}

	__forceinline void set(int index)
	{
		const int wordIdx = index >> 5;
		m_storage.m_words[wordIdx] |= (1 << (index & 31));
	}

	void setSizeAndFill(int startBit, int numBits, int fillValue);

protected:
	Storage m_storage;
};

class hkBitField : public hkBitFieldBase< hkBitFieldArrayStorage >
{
public:
	typedef hkBitFieldBase< hkBitFieldArrayStorage > Base;
	__forceinline hkBitField() : Base() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Tree/hkSortedTree.h
struct hkSortedTreeBase
{
	struct Prng
	{
		__forceinline void reset() { m_x = 123456789; m_y = 234567891; m_z = 345678912; m_w = 456789123; m_c = 0; }
		__forceinline hkUint32 nextUint32()
		{
			m_y ^= (m_y << 5);
			m_y ^= (m_y >> 7);
			m_y ^= (m_y << 22);
			const int t = static_cast<int>(m_z + m_w + m_c);
			m_z = m_w;
			m_c = t < 0 ? 1 : 0;
			m_w = static_cast<hkUint32>(t & 2147483647);
			m_x += 1411392427;
			return m_x + m_y + m_w;
		}
		__forceinline int nextInt32() { return static_cast<int>(nextUint32() >> 1); }

		hkUint32 m_x, m_y, m_z, m_w, m_c;
	};
};

template <typename T, typename COMP, typename INDEX, int GROWTH>
struct hkSortedTree
{
	struct Node
	{
		T m_value;
		INDEX m_children[2];
		INDEX m_parent;
	};

	void preAllocateNodes(int count);

	hkArray<Node> m_nodes;
	int m_size;
	INDEX m_root;
	INDEX m_free;
	hkSortedTreeBase::Prng m_prng;
};

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/hkAlgorithm.h (functors and sort entry)
namespace hkAlgorithm
{
	template <typename T>
	class less
	{
	public:
		bool operator()(const T& a, const T& b) const;
	};

	template <typename T>
	class greater
	{
	public:
		bool operator()(const T& a, const T& b) const;
	};

	template <typename T>
	__forceinline void swap(T& a, T& b)
	{
		T t = a;
		a = b;
		b = t;
	}

	template <typename T, typename COMP>
	void quickSortRecursive(T* a, int lo, int hi, COMP comp);

	template <typename T, typename COMP>
	__forceinline void quickSort(T* pArr, int iSize, COMP cmpLess)
	{
		if (iSize > 1)
		{
			quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
		}
	}

	template <typename T>
	__forceinline void quickSort(T* pArr, int iSize)
	{
		quickSort(pArr, iSize, less<T>());
	}
}

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h
struct hkGeometryProcessing
{
	static __forceinline hkSimdFloat32 tetrahedronVolume6(const hkVector4f& a, const hkVector4f& b, const hkVector4f& c, const hkVector4f& d)
	{
		hkMatrix3f m;
		m.getColumn<0>().setSub(b, a);
		m.getColumn<1>().setSub(c, a);
		m.getColumn<2>().setSub(d, a);
		return m.getDeterminant();
	}
};

// src: Havok 2013.2.0 SDK, hkgpCgo.h
struct hkgpCgo
{
	struct Tracker
	{
		virtual ~Tracker() {}
		virtual void edgeFlip(int vertexFrom, int vertexTo) = 0;
		virtual void edgeCollapse(int vertexFrom, int vertexTo, const hkVector4f& position, float error) = 0;
		virtual void setClusterId(const int* triangleIndices, int numTriangles, int cid) {}
	};

	struct Config
	{
		enum VertexSemantic { VS_NONE, VS_WEIGHT, VS_DISTANCE, VS_FACTOR, VS_OFFSET };
		enum VertexCombinator { VC_MIN, VC_MAX, VC_MEAN };
		enum SolverAccuracy { SA_FAST = 4, SA_NORMAL = 8, SA_ACCURATE = 16, SA_HIGH = 64 };

		VertexSemantic m_semantic;
		VertexCombinator m_combinator;
		float m_maxDistance;
		float m_maxShrink;
		float m_maxAngle;
		float m_minEdgeRatio;
		float m_maxAngleDrift;
		float m_weldDistance;
		float m_updateThreshold;
		float m_degenerateTolerance;
		int m_maxVertices;
		hkBool m_inverseOrientation;
		hkBool m_proportionalShrinking;
		hkBool m_multiPass;
		hkBool m_multiThreaded;
		hkBool m_protectNakedBoundaries;
		hkBool m_protectMaterialBoundaries;
		hkBool m_decimateComponents;
		Tracker* m_tracker;
		SolverAccuracy m_solverAccuracy;
		float m_minDistance;
		float m_minConvergence;
		hkBool m_project;
		hkBool m_buildClusters;
		hkBool m_useAccumulatedError;
		hkBool m_useLegacySolver;
	};

protected:
	hkgpCgo() {}
};

struct hkgpCgoInternal : public hkgpCgo
{
	struct ICustomMetric
	{
		virtual ~ICustomMetric();
		virtual void onReset(hkgpCgoInternal*);
		virtual void onBake();
		virtual void onLoad(hkGeometry*);
	};

	struct HTriangle
	{
		hkgpIndexedMeshDefinitions::Triangle* m_triangle;
		HTriangle() : m_triangle(0) {}
		HTriangle(hkgpIndexedMeshDefinitions::Triangle* triangle) : m_triangle(triangle) {}
		bool operator<(const HTriangle& other) const;
		bool operator==(const HTriangle& other) const;
	};

	struct Action
	{
		unsigned m_flip : 1;
		unsigned m_collapse : 1;
		Action() : m_flip(0), m_collapse(0) {}
	};

	struct VertexInfo
	{
		hkArray<int> m_planes;
		hkArray<HTriangle> m_ring;
		hkArray<int> m_cluster;
		float m_error;
		bool m_isFixed;
		bool m_isNaked;
		int m_material;
		~VertexInfo();
	};

	struct EdgeInfo;

	struct TriangleInfo
	{
		hkVector4f m_plane;
		EdgeInfo* m_edges[3];
		int m_planes[3];
		int m_cid;
		bool m_removed;
	};

	struct EdgeInfo
	{
		hkgpIndexedMeshDefinitions::Edge m_edge;
		hkVector4f m_vertex;
		float m_error;
		Action m_action;
		int m_nodeIndex;
		int m_invalidIndex;
		static int compare(const EdgeInfo* a, const EdgeInfo* b);
	};

	struct Set
	{
		float m_error;
		int m_index;
		bool operator>(const Set& other) const;
	};

	Config m_config;
	ICustomMetric* m_cstMetric;
	hkGeometry* m_geometry;
	hkgpIndexedMesh m_topology;
	hkArray<VertexInfo> m_vertices;
	hkArray<TriangleInfo> m_triangles;
	hkArray<EdgeInfo> m_edgesStorage;
	hkSortedTree<EdgeInfo*, EdgeInfo, int, 16> m_edgesTree;
	hkArray<EdgeInfo*> m_invalidEdges;
	hkArray<Set> m_sets;
	hkUint8 unknown170[0xA8];
	hkUint8 unknown218[0x28];

	void load(hkGeometry* geometry);
	void reset();
	bool update();
	void setEdgeInfo(hkgpIndexedMeshDefinitions::Edge, EdgeInfo*);
};

static __forceinline void computeTrianglePlane(hkVector4f a, hkVector4f b, hkVector4f c, bool flip, hkVector4f& plane)
{
	hkVector4f ab; ab.setSub(b, a);
	hkVector4f ac; ac.setSub(c, a);
	hkVector4f n; n.setCross(ab, ac);
	n.normalize3();
	plane.setXYZ_W(n, -a.dot3(n));
	if (flip)
	{
		plane.setNeg<4>(plane);
	}
}

// src: PC_PDB_2019 0x1419efdc0
void hkgpCgoInternal::load(hkGeometry* geometry)
{
	reset();

	hkSimdFloat32 cosMaxAngle;
	cosMaxAngle.setFromFloat(hkMath::cos(m_config.m_maxAngle));

	if (m_cstMetric)
	{
		m_cstMetric->onLoad(geometry);
	}

	if (m_config.m_weldDistance >= 0.0f)
	{
		hkGeometryUtils::weldVertices(*geometry, m_config.m_weldDistance);
	}

	m_geometry = geometry;
	m_topology.appendFromGeometry(*geometry);

	m_vertices.setSize(m_geometry->m_vertices.getSize());
	m_triangles.setSize(m_geometry->m_triangles.getSize());

	for (int count = 0; count < m_vertices.getSize(); ++count)
	{
		m_vertices[count].m_isFixed = false;
		m_vertices[count].m_isNaked = false;
		m_vertices[count].m_material = 0;
		m_vertices[count].m_error = 0.0f;
		m_vertices[count].m_ring.clearAndDeallocate();
		m_vertices[count].m_planes.clearAndDeallocate();
	}

	for (int count = 0; count < m_triangles.getSize(); ++count)
	{
		m_triangles[count].m_plane.setZero();
		m_triangles[count].m_edges[0] = 0;
		m_triangles[count].m_edges[1] = 0;
		m_triangles[count].m_edges[2] = 0;
	}

	for (hkgpIndexedMesh::VertexIterator vi = m_topology.getVertexIterator(); vi; ++vi)
	{
		hkgpIndexedMeshDefinitions::Vertex* vertex = vi();
		m_vertices[static_cast<int>(vertex->m_index)].m_ring.reserve(vertex->m_numRefs);
	}

	{
		hkBitField hasMaterial;
		hasMaterial.setSizeAndFill(0, m_vertices.getSize(), 0);

		int cid = 0;
		for (hkgpIndexedMesh::TriangleIterator ti = m_topology.getTriangleIterator(); ti; ++ti)
		{
			hkgpIndexedMeshDefinitions::Triangle* triangle = ti();
			const int vi[3] = {
				static_cast<int>(triangle->vertex(0)->m_index),
				static_cast<int>(triangle->vertex(1)->m_index),
				static_cast<int>(triangle->vertex(2)->m_index)
			};
			const hkVector4f* verts = m_geometry->m_vertices.begin();
			const hkVector4f v[3] = { verts[vi[0]], verts[vi[1]], verts[vi[2]] };
			TriangleInfo& info = m_triangles[static_cast<int>(triangle->m_index)];
			const int material = m_geometry->m_triangles[static_cast<int>(triangle->m_index)].m_material;

			info.m_edges[0] = 0;
			info.m_edges[1] = 0;
			info.m_edges[2] = 0;
			info.m_planes[0] = -1;
			info.m_planes[1] = -1;
			info.m_planes[2] = -1;
			info.m_cid = cid++;
			info.m_removed = false;

			if (m_config.m_tracker && m_config.m_buildClusters)
			{
				m_config.m_tracker->setClusterId(&info.m_cid, 1, info.m_cid);
			}

			computeTrianglePlane(v[0], v[1], v[2], m_config.m_inverseOrientation, info.m_plane);

			for (int slot = 0; slot < 3; ++slot)
			{
				VertexInfo& vertex = m_vertices[vi[slot]];
				if (m_config.m_protectMaterialBoundaries && hasMaterial.get(vi[slot]) && vertex.m_material != material)
				{
					vertex.m_isFixed = true;
				}
				else
				{
					hasMaterial.set(vi[slot]);
					vertex.m_material = material;
				}
				vertex.m_ring.pushBack(HTriangle(triangle));
			}
		}
	}

	for (hkgpIndexedMesh::EdgeIterator ei = m_topology.getEdgeIterator(); ei; ++ei)
	{
		if (ei().isNaked())
		{
			m_vertices[static_cast<int>(ei().start()->m_index)].m_isNaked = true;
			m_vertices[static_cast<int>(ei().end()->m_index)].m_isNaked = true;

			if (m_config.m_protectNakedBoundaries)
			{
				m_vertices[static_cast<int>(ei().start()->m_index)].m_isFixed = true;
				m_vertices[static_cast<int>(ei().end()->m_index)].m_isFixed = true;
			}
			else
			{
				const hkVector4f tplane = m_triangles[static_cast<int>(ei().triangle()->m_index)].m_plane;
				const hkVector4f p0 = m_geometry->m_vertices[static_cast<int>(ei().start()->m_index)];
				const hkVector4f p1 = m_geometry->m_vertices[static_cast<int>(ei().end()->m_index)];
				hkVector4f d;
				d.setSub(p1, p0);
				hkVector4f plane;
				plane.setCross(d, tplane);
				plane.normalize3();
				plane.setPlaneConstant(p0);

				const int planeIndex = m_triangles.getSize();
				TriangleInfo& info = m_triangles.expandOne();
				info.m_edges[0] = 0;
				info.m_edges[1] = 0;
				info.m_edges[2] = 0;
				info.m_planes[0] = -1;
				info.m_planes[1] = -1;
				info.m_planes[2] = -1;
				info.m_plane = plane;
				info.m_cid = static_cast<int>(ei().triangle()->m_index);
				info.m_removed = false;

				m_triangles[static_cast<int>(ei().triangle()->m_index)].m_planes[ei().index()] = planeIndex;
				m_vertices[static_cast<int>(ei().start()->m_index)].m_planes.pushBack(planeIndex);
				m_vertices[static_cast<int>(ei().end()->m_index)].m_planes.pushBack(planeIndex);
			}
		}
		else if (m_config.m_maxAngle <= 3.1415927f)
		{
			const hkVector4f* positions = m_geometry->m_vertices.begin();
			const hkVector4f v[4] = {
				positions[ei().start()->m_index],
				positions[ei().end()->m_index],
				positions[ei().apex()->m_index],
				positions[ei().link().apex()->m_index]
			};
			const hkSimdFloat32 vol = hkGeometryProcessing::tetrahedronVolume6(v[0], v[1], v[2], v[3]);
			if (vol.isGreaterEqualZero())
			{
				const hkVector4f p0 = m_triangles[static_cast<int>(ei().triangle()->m_index)].m_plane;
				const hkVector4f p1 = m_triangles[static_cast<int>(ei().link().triangle()->m_index)].m_plane;
				if (p0.dot<3>(p1) < cosMaxAngle)
				{
					m_vertices[static_cast<int>(ei().start()->m_index)].m_isFixed = true;
					m_vertices[static_cast<int>(ei().end()->m_index)].m_isFixed = true;
				}
			}
		}
	}

	hkArray<hkgpIndexedMeshDefinitions::Edge> edges;
	edges.reserve(2 * m_triangles.getSize());

	for (hkgpIndexedMesh::EdgeIterator ei = m_topology.getEdgeIterator(); ei; ++ei)
	{
		edges.pushBack(ei());
	}

	for (int count = 0; count < edges.getSize(); ++count)
	{
		hkAlgorithm::swap(edges[count], edges[m_edgesTree.m_prng.nextInt32() % edges.getSize()]);
	}

	m_edgesTree.preAllocateNodes(edges.getSize());

	m_edgesStorage.setSize(edges.getSize());
	m_invalidEdges.setSize(edges.getSize());

	for (int count = 0; count < edges.getSize(); ++count)
	{
		EdgeInfo& info = m_edgesStorage[count];
		m_invalidEdges[count] = &info;
		info.m_edge = edges[count];
		info.m_vertex.setZero();
		info.m_error = 3.40282e38f;
		info.m_invalidIndex = count;
		info.m_nodeIndex = 0;
		setEdgeInfo(info.m_edge, &info);
	}

	for (int count = 0; count < m_vertices.getSize(); ++count)
	{
		hkAlgorithm::quickSort(m_vertices[count].m_planes.begin(), m_vertices[count].m_planes.getSize());
		hkAlgorithm::quickSort(m_vertices[count].m_ring.begin(), m_vertices[count].m_ring.getSize());
	}

	if (m_config.m_decimateComponents)
	{
		m_topology.computeSets(hkgpIndexedMesh::EdgeBarrier());

		hkAabb emptyBounds;
		emptyBounds.setEmpty();

		hkArray<hkAabb> setsAabb;
		setsAabb.setSize(m_topology.m_sets.getSize(), emptyBounds);

		for (hkgpIndexedMesh::TriangleIterator ti = m_topology.getTriangleIterator(); ti; ++ti)
		{
			hkgpIndexedMeshDefinitions::Triangle* triangle = ti();
			const int vi[3] = {
				static_cast<int>(triangle->vertex(0)->m_index),
				static_cast<int>(triangle->vertex(1)->m_index),
				static_cast<int>(triangle->vertex(2)->m_index)
			};
			const hkVector4f* verts = m_geometry->m_vertices.begin();
			const hkVector4f v[3] = { verts[vi[0]], verts[vi[1]], verts[vi[2]] };
			hkAabb triAabb;
			triAabb.setFromTriangle(v[0], v[1], v[2]);
			setsAabb[triangle->m_set].includeAabb(triAabb);
		}

		m_sets.setSize(m_topology.m_sets.getSize());

		for (int count = 0; count < setsAabb.getSize(); ++count)
		{
			(setsAabb[count].m_min.distanceTo(setsAabb[count].m_max) * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>()).store<1>(&m_sets[count].m_error);
			m_sets[count].m_index = count;
		}

		hkAlgorithm::quickSort(m_sets.begin(), m_sets.getSize(), hkAlgorithm::greater<Set>());
	}

	update();

	m_invalidEdges.clearAndDeallocate();
	m_invalidEdges.reserve(256);
}
}   // namespace ns_hkgpCgoInternal_load
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419f1380
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpCgoInternal_update {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PDB 1.10.155 (hkgpJobQueue, its IJob and Box members and appendJob)
struct hkgpJobQueue
{
    struct IJob
    {
        IJob(int multiplicity) : m_id(-1), m_multiplicity(multiplicity) {}
        virtual ~IJob() {}
        virtual void run() const = 0;

        int m_id;
        int m_multiplicity;
        hkInplaceArray<int, 8> m_dependencies;
    };

    template <typename T>
    struct Box : public IJob
    {
        // src: Havok 2014.1.0 SDK, hkMemoryRouter.h (the class allocator)
        __forceinline void* __cdecl operator new(hk_size_t) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(sizeof(Box))); }
        __forceinline void __cdecl operator delete(void* p, hk_size_t) { if (p) hkMemoryRouter::getInstance().heap().blockFree(p, static_cast<int>(sizeof(Box))); }

        Box(const T& job, int multiplicity) : IJob(multiplicity), m_job(job) {}
        void run() const;

        mutable T m_job;
    };

    template <typename T>
    void appendJob(const T& job, int multiplicity = 1) { push(new Box<T>(job, multiplicity)); }

    void waitForCompletion();

private:
    void push(IJob* job);

    unsigned char unknown000[0xa8];
};

// src: PDB 1.10.155 (the cost-gradient simplifier: its config with the multi-threaded flag at +0x2f)
struct hkgpCgo
{
    struct Config
    {
        unsigned char unknown000[0x2f];
        bool m_multiThreaded;
        unsigned char unknown030[0x20];
    };

    Config m_config;
};

namespace hkgpIndexedMeshDefinitions
{
    struct Triangle;
}

// src: PDB 1.10.155 (the internal simplifier: the triangle handle, the action, the process config, the update job, the invalid edge list and the job queue)
struct hkgpCgoInternal : hkgpCgo
{
    struct EdgeInfo;

    struct HTriangle
    {
        hkgpIndexedMeshDefinitions::Triangle* m_triangle;
    };

    struct Action
    {
        unsigned int m_flip : 1;
        unsigned int m_collapse : 1;

        Action(unsigned int flip = 0, unsigned int collapse = 0) : m_flip(flip), m_collapse(collapse) {}
    };

    struct ProcessConfig
    {
        hkArray<HTriangle, hkContainerHeapAllocator> m_ring;
        hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
        hkSimdFloat32 m_vtxError;
        hkSimdFloat32 m_vertexW;
        int m_edgeIndices[2];
        hkVector4f m_edgeVertices[2];
        Action m_action;
        unsigned char unknown074[0x0c];
        hkSimdFloat32 m_maxError;
        hkVector4f m_vertex;
    };

    struct UpdateJob
    {
        UpdateJob(hkgpCgoInternal* cgo, EdgeInfo** edges, int count)
            : m_instance(cgo), m_edges(edges), m_count(count) {}

        hkgpCgoInternal* m_instance;
        EdgeInfo** m_edges;
        int m_count;

        // @f4-second-body 0x1419f6d50
        __forceinline void run()
        {
            ProcessConfig config;
            EdgeInfo**& edges = m_edges; // Q14: alias of m_edges, kept for the bytes (the PDB lists no such local); the carried job body is 279 B with it (exact), 279 B without it with 2 bytes differing
            for (int i = 0; i < m_count; ++i)
            {
                m_instance->updateEdge(config, edges[i]);
            }
        }
    };

    bool update();
    void updateEdge(ProcessConfig& config, EdgeInfo* edge);
    EdgeInfo* getBestEdge();

    unsigned char unknown050[0x100];
    hkArray<EdgeInfo*, hkContainerHeapAllocator> m_invalidEdges;
    unsigned char unknown160[0x10];
    hkgpJobQueue m_jobQueue;
    unsigned char unknown218[0x28];
};

// src: PC_PDB_2019 0x1419f1380
bool hkgpCgoInternal::update()
{
    const bool multiThreaded = m_config.m_multiThreaded != 0;

    for (int i = 0; i < m_invalidEdges.getSize(); i += 16)
    {
        UpdateJob job(this, &m_invalidEdges[i], hkMath::min2(m_invalidEdges.getSize() - i, 16));
        if (multiThreaded)
        {
            m_jobQueue.appendJob(job);
        }
        else
        {
            job.run();
        }
    }

    m_jobQueue.waitForCompletion();
    m_invalidEdges.clear();
    return getBestEdge() != 0;
}
}   // namespace ns_hkgpCgoInternal_update
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419f2f90
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpCgoInternal_collapseEdge {
#define HK_DISABLE_MATH_CONSTRUCTORS
struct hkgpCgo {
  struct Tracker {
    virtual ~Tracker();
    virtual void flipEdge(int a, int b) = 0;
    virtual void collapseEdge(int a, int b, const hkVector4f &vertex, float error) = 0;
    virtual void updateCluster(const int *indices, int count, int clusterId) = 0;
  };
  struct Config {
    int m_semantic, m_combinator;
    float m_maxDistance, m_maxShrink, m_maxAngle, m_minEdgeRatio, m_maxAngleDrift;
    float m_weldDistance, m_updateThreshold, m_degenerateTolerance;
    int m_maxVertices;
    hkBool m_inverseOrientation, m_proportionalShrinking, m_multiPass, m_multiThreaded;
    hkBool m_protectNakedBoundaries, m_protectMaterialBoundaries, m_decimateComponents;
    Tracker *m_tracker;
    int m_solverAccuracy;
    float m_minDistance, m_minConvergence;
    hkBool m_project, m_buildClusters, m_useAccumulatedError, m_useLegacySolver;
  };
};
namespace hkgpIndexedMeshDefinitions {
struct Vertex;
}
struct hkgpIndexedMeshDefinitions::Vertex {
  void *m_listLinks[2];
  hkUlong m_index;
  int m_lidx, m_numRefs;
};
namespace hkgpIndexedMeshDefinitions {
struct Triangle {
  void *m_listLinks[2];
  Vertex *m_vertices[3];
  hkUlong m_links[3];
  hkUlong m_index;
};
struct Edge {
  Triangle *m_triangle;
  int m_index;
  int start() const { return int(m_triangle->m_vertices[m_index]->m_index); }
  int end() const { return int(m_triangle->m_vertices[(hkLong(9) >> (m_index * 2)) & 3]->m_index); }
};
} // namespace hkgpIndexedMeshDefinitions
using hkgpIndexedMeshDefinitions::Edge;
using hkgpIndexedMeshDefinitions::Triangle;
using hkgpIndexedMeshDefinitions::Vertex;
class hkgpIndexedMesh : public hkReferencedObject {
public:
  char m_topologyStorage[128];
  struct IVertexRemoval {
    virtual ~IVertexRemoval() {}
    virtual void removeVertex(Vertex *) = 0;
  };
  struct ITriangleRemoval : IVertexRemoval {
    virtual void removeTriangle(Triangle *) = 0;
  };
  struct IEdgeCollapse : ITriangleRemoval {
    virtual bool validTriangleSet(const hkArrayBase<Triangle *> &, const Vertex *, const Vertex *) = 0;
    virtual void bind(Edge, Edge) = 0;
  };
  void collapseEdge(Edge edge, Edge *edgeOut, IEdgeCollapse *itrf);
};
struct hkGeometry : hkReferencedObject {
  hkArray<hkVector4f> m_vertices;
};
struct hkgpCgoInternal : public hkgpCgo {
public:
  struct HTriangle {
    Triangle *m_triangle;
  };
  struct Action {
    unsigned m_flip : 1, m_collapse : 1;
  };
  struct EdgeInfo {
    Edge m_edge;
    hkVector4f m_vertex;
    float m_error;
    Action m_action;
  };
  struct VertexInfo {
    hkArray<int> m_planes;
    hkArray<HTriangle> m_ring;
    hkArray<int> m_cluster;
    float m_error;
    bool m_isFixed, m_isNaked;
    int m_material;
  };
  struct TriangleInfo {
    hkVector4f m_plane;
    EdgeInfo *m_edges[3];
    int m_planes[3], m_cid;
    bool m_removed;
  };
  class ICollapse : public hkgpIndexedMesh::IEdgeCollapse {
  public:
    hkgpCgoInternal *m_instance;
    VertexInfo *m_vertex;
    ICollapse(hkgpCgoInternal *instance, VertexInfo *vertex) : m_instance(instance), m_vertex(vertex) {}
    virtual void removeVertex(Vertex *);
    virtual void removeTriangle(Triangle *);
    virtual bool validTriangleSet(const hkArrayBase<Triangle *> &, const Vertex *, const Vertex *);
    virtual void bind(Edge, Edge);
  };
  struct ICustomMetric {
  public:
    virtual ~ICustomMetric();
    virtual void unresolved_vfunc_1();
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual bool canCollapse(EdgeInfo *edge, const hkArray<HTriangle> &ring);
  };
  hkgpCgo::Config m_config;
  ICustomMetric *m_cstMetric;
  hkGeometry *m_geometry;
  hkgpIndexedMesh m_topology;
  hkArray<VertexInfo> m_vertices;
  hkArray<TriangleInfo> m_triangles;
  void flipEdge(EdgeInfo *);
  bool checkTwist(int, int, const hkVector4f &, const hkArrayBase<HTriangle> &) const;
  void invalidateEdgeInfo(EdgeInfo *);
  void updatePlane(const Triangle *);
  bool collapseEdge(EdgeInfo *);
};
extern const char string_1644[];
extern void computeUnionOfSortedArray_hkgpCgoInternal_HTriangle(const hkArray<hkgpCgoInternal::HTriangle> &first,
                          const hkArray<hkgpCgoInternal::HTriangle> &second,
                          hkArray<hkgpCgoInternal::HTriangle> &merged);
extern void computeUnionOfSortedArray_int(const hkArray<int> &first, const hkArray<int> &second, hkArray<int> &merged);
// The call swaps the four-byte plane index arrays at the start of each vertex record.
extern void hkArray_int_hkContainerHeapAllocator_swap(hkArray<int> *first, hkArray<int> *second);
extern void hkArray_hkgpCgoInternal_HTriangle_hkContainerHeapAllocator_swap(hkArray<hkgpCgoInternal::HTriangle> *first,
                          hkArray<hkgpCgoInternal::HTriangle> *second);
extern void hkArrayBase_int_append(hkArrayBase<int> *self, hkMemoryAllocator &alloc, const int *data, int count);

// src: PC_PDB_2019 0x1419f2f90
bool hkgpCgoInternal::collapseEdge(EdgeInfo *e) {
  if (e->m_action.m_flip) {
    {
      char reportBuf[512];
      hkErrStream ostr(reportBuf, sizeof(reportBuf));
      ostr << string_1644 << e->m_error;
      hkError::messageReport(0, reportBuf, 0, 0);
    }
    if (m_config.m_tracker)
      m_config.m_tracker->flipEdge(e->m_edge.start(), e->m_edge.end());
    flipEdge(e);
  }
  if (e->m_action.m_collapse) {
    const Edge &edge = e->m_edge;
    const int indices[] = {edge.start(), edge.end()};
    VertexInfo *vertices[] = {&m_vertices[indices[0]], &m_vertices[indices[1]]};
    VertexInfo &from = *vertices[0];
    VertexInfo &to = *vertices[1];
    hkArray<HTriangle> ring;
    computeUnionOfSortedArray_hkgpCgoInternal_HTriangle(from.m_ring, to.m_ring, ring);
    hkArray<int> planes;
    computeUnionOfSortedArray_int(from.m_planes, to.m_planes, planes);
    if ((m_cstMetric && !m_cstMetric->canCollapse(e, ring)) ||
        (!m_cstMetric && !checkTwist(indices[0], indices[1], e->m_vertex, ring))) {
      invalidateEdgeInfo(e);
      return false;
    }
    if (m_config.m_buildClusters) {
      hkArrayBase_int_append(&to.m_cluster, hkContainerHeapAllocator::s_alloc, from.m_cluster.begin(),
                    from.m_cluster.getSize());
      from.m_cluster.clearAndDeallocate();
    }
    to.m_isFixed |= from.m_isFixed;
    to.m_error = e->m_error;
    hkArray_int_hkContainerHeapAllocator_swap(&to.m_planes, &planes);
    hkArray_hkgpCgoInternal_HTriangle_hkContainerHeapAllocator_swap(&to.m_ring, &ring);
    from.m_ring.clearAndDeallocate();
    from.m_planes.clearAndDeallocate();
    m_geometry->m_vertices[indices[1]] = e->m_vertex;
    for (int i = 0; i < to.m_ring.getSize(); ++i)
      updatePlane(to.m_ring[i].m_triangle);
    ICollapse collapse(this, m_config.m_buildClusters ? &to : 0);
    m_topology.collapseEdge(e->m_edge, 0, &collapse);
    if (m_config.m_buildClusters) {
      int id = m_triangles[to.m_cluster[0]].m_cid;
      for (int i = 1; i < to.m_cluster.getSize(); ++i)
        id = m_triangles[to.m_cluster[i]].m_cid < id ? m_triangles[to.m_cluster[i]].m_cid : id;
      for (int i = 0; i < to.m_cluster.getSize(); ++i)
        m_triangles[to.m_cluster[i]].m_cid = id;
      hkgpCgo::Tracker *tracker = m_config.m_tracker;
      if (tracker)
        tracker->updateCluster(to.m_cluster.begin(), to.m_cluster.getSize(), id);
    }
    if (m_config.m_tracker)
      m_config.m_tracker->collapseEdge(indices[0], indices[1], e->m_vertex, e->m_error);
  }
  return true;
}
}   // namespace ns_hkgpCgoInternal_collapseEdge
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1419f34f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace ns_hkgpCgoInternal_flipEdge {
#define HK_DISABLE_MATH_CONSTRUCTORS

namespace hkgpIndexedMeshDefinitions {
struct Vertex {
    Vertex *m_next, *m_prev;
    hkUlong m_index;
};
struct Triangle {
    Triangle *m_next, *m_prev;
    Vertex *m_vertices[3];
    hkUlong m_links[3], m_index;
};
struct Edge {
    Triangle *m_triangle;
    unsigned m_index;
    Edge() {}
    Edge(Triangle *t, unsigned index) : m_triangle(t), m_index(index) {}

    // Each two-bit field gives the adjacent corner for one of the three edge indices.
    unsigned nextIndex() const { return (9 >> (2 * m_index)) & 3; }
    unsigned prevIndex() const { return (18 >> (2 * m_index)) & 3; }
    Edge next() const { return Edge(m_triangle, nextIndex()); }
    Edge prev() const { return Edge(m_triangle, prevIndex()); }
    void set(Triangle *t, unsigned i) {
        m_triangle = t;
        m_index = i;
    }

    // The low bits encode the edge index in the neighboring triangle.
    Edge link() const {
        const hkUlong link = m_triangle->m_links[int(m_index)];
        Edge other;
        other.m_index = unsigned(link) & 3;
        other.m_triangle = reinterpret_cast<Triangle *>(link & ~hkUlong(3));
        return other;
    }

    int start() const { return int(m_triangle->m_vertices[int(m_index)]->m_index); }
    int apex() const {
        return int(m_triangle->m_vertices[(hkLong(18) >> hkLong(2 * m_index)) & 3]->m_index);
    }
};
} // namespace hkgpIndexedMeshDefinitions
using hkgpIndexedMeshDefinitions::Edge;
using hkgpIndexedMeshDefinitions::Triangle;
class hkgpIndexedMesh : public hkReferencedObject {
  public:
    char m_topologyStorage[128];
    Edge flipEdge(Edge edge);
};
class hkgpCgoInternal {
  public:
    struct EdgeInfo {
        Edge m_edge;
    };
    struct HTriangle {
        Triangle *m_triangle;
        HTriangle(Triangle *t) : m_triangle(t) {}
        bool operator==(const HTriangle &t) const { return m_triangle == t.m_triangle; }
        bool operator<(const HTriangle &t) const { return m_triangle->m_index < t.m_triangle->m_index; }
    };
    struct VertexInfo {
        hkArray<int> m_planes;
        hkArray<HTriangle> m_ring;
        hkArray<int> m_cluster;
        float m_error;
        bool m_isFixed, m_isNaked;
        int m_material;
    };
    struct TriangleInfo {
        hkVector4f m_plane;
        EdgeInfo *m_edges[3];
        int m_planes[3], m_cid;
        bool m_removed;
    };

    char m_config[80];
    void *m_cstMetric, *m_geometry;
    hkgpIndexedMesh m_topology;
    hkArray<VertexInfo> m_vertices;
    hkArray<TriangleInfo> m_triangles;

    EdgeInfo *getEdgeInfo(Edge edge) const;
    void setEdgeInfo(Edge edge, EdgeInfo *edgeInfo);
    void updatePlane(const Triangle *triangle);
    void invalidateEdgeInfo(EdgeInfo *edgeInfo);
    void flipEdge(EdgeInfo *e);
};

extern void computeUnionOfSortedArray_hkgpCgoInternal_HTriangle(const hkArray<hkgpCgoInternal::HTriangle> &left,
                          const hkArray<hkgpCgoInternal::HTriangle> &right,
                          hkArray<hkgpCgoInternal::HTriangle> &merged);

namespace hkAlgorithm {
template <class T> class less {
  public:
    bool operator()(const T &a, const T &b) const { return a < b; }
};
} // namespace hkAlgorithm

extern void hkAlgorithm_quickSortRecursive_hkgpCgoInternals_2(hkgpCgoInternal::HTriangle *pArr, int d, int h,
                          hkAlgorithm::less<hkgpCgoInternal::HTriangle> cmpLess);

static inline void sortRing(hkgpCgoInternal::HTriangle *data, int count,
                            hkAlgorithm::less<hkgpCgoInternal::HTriangle> cmpLess =
                                hkAlgorithm::less<hkgpCgoInternal::HTriangle>()) {
    if (count > 1)
        hkAlgorithm_quickSortRecursive_hkgpCgoInternals_2(data, 0, count - 1, cmpLess);
}

// src: PC_PDB_2019 0x1419f34f0
void hkgpCgoInternal::flipEdge(EdgeInfo *e) {
    Edge edge = e->m_edge;
    Edge opposite = edge.link();
    Triangle *old[] = {edge.m_triangle, opposite.m_triangle};

    EdgeInfo *neighbors[4];
    Edge adjacent;
    adjacent.set(edge.m_triangle, edge.nextIndex());
    neighbors[0] = getEdgeInfo(adjacent);
    adjacent.set(edge.m_triangle, edge.prevIndex());
    neighbors[1] = getEdgeInfo(adjacent);
    adjacent.set(opposite.m_triangle, opposite.nextIndex());
    neighbors[2] = getEdgeInfo(adjacent);
    adjacent.set(opposite.m_triangle, opposite.prevIndex());
    neighbors[3] = getEdgeInfo(adjacent);

    // The first pair loses the diagonal and the opposite corners gain it.
    VertexInfo *vertices[4];
    vertices[0] = &m_vertices[edge.start()];
    vertices[1] = &m_vertices[opposite.start()];
    vertices[2] = &m_vertices[edge.apex()];
    vertices[3] = &m_vertices[opposite.apex()];

    edge = m_topology.flipEdge(e->m_edge);
    opposite = edge.link();
    setEdgeInfo(edge, e);
    setEdgeInfo(edge.next(), neighbors[1]);
    setEdgeInfo(edge.prev(), neighbors[2]);
    setEdgeInfo(opposite.next(), neighbors[3]);
    setEdgeInfo(opposite.prev(), neighbors[0]);
    updatePlane(edge.m_triangle);
    updatePlane(edge.link().m_triangle);

    vertices[0]->m_ring.removeAtAndCopy(vertices[0]->m_ring.indexOf(old[1]));
    vertices[1]->m_ring.removeAtAndCopy(vertices[1]->m_ring.indexOf(old[0]));
    vertices[2]->m_ring.pushBack(old[1]);
    vertices[3]->m_ring.pushBack(old[0]);
    {
        const int count = vertices[2]->m_ring.getSize();
        sortRing(vertices[2]->m_ring.begin(), count);
    }
    {
        const int count = vertices[3]->m_ring.getSize();
        sortRing(vertices[3]->m_ring.begin(), count);
    }

    hkArray<HTriangle> ring01;
    computeUnionOfSortedArray_hkgpCgoInternal_HTriangle(vertices[0]->m_ring, vertices[1]->m_ring, ring01);
    hkArray<HTriangle> ring23;
    computeUnionOfSortedArray_hkgpCgoInternal_HTriangle(vertices[2]->m_ring, vertices[3]->m_ring, ring23);
    hkArray<HTriangle> ring;
    computeUnionOfSortedArray_hkgpCgoInternal_HTriangle(ring01, ring23, ring);
    for (int i = 0; i < ring.getSize(); ++i) {
        invalidateEdgeInfo(m_triangles[int(ring[i].m_triangle->m_index)].m_edges[0]);
        invalidateEdgeInfo(m_triangles[int(ring[i].m_triangle->m_index)].m_edges[1]);
        invalidateEdgeInfo(m_triangles[int(ring[i].m_triangle->m_index)].m_edges[2]);
    }
}
}   // namespace ns_hkgpCgoInternal_flipEdge
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
