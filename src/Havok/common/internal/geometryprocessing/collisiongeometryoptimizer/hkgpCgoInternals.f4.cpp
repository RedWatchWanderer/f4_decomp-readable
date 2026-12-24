// Functions of Havok/common/internal/geometryprocessing/collisiongeometryoptimizer/hkgpCgoInternals in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1419f10a0
namespace ns_hkgpCgoInternal_analyze {
class hkgpCgo
{
public:
    struct ClusterData
    {
        float m_minError;
        float m_maxError;
        int m_count;

        bool operator<(const ClusterData& other) const { return m_minError < other.m_minError; }
    };
};

namespace hkAlgorithm
{
    template <typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) const { return a < b; }
    };

    template <typename T, typename Less>
    void __cdecl quickSortRecursive(T* data, int first, int last, Less compare);

    template <typename T, typename Less>
    inline void quickSort(T* data, int count, Less compare)
    {
        if (count > 1) {
            quickSortRecursive(data, 0, count - 1, compare);
        }
    }
}

class hkGeometryProcessing
{
public:
    static void generateClusters(const hkArray<float>& values, const hkArray<hkSimdFloat32>* weights,
        int clusterCount, hkArray<int>& clusterIndices, int maxIterations);
};

template <typename Key, typename Compare, typename Index, int BlockSize>
class hkSortedTree
{
    struct Node
    {
        Key m_key;
        Index m_left;
        Index m_right;
        Index m_parent;
        Index m_balance;
    };

    hkArray<Node> m_nodes;
    Index m_freeNode;
    Index m_root;
    int m_size;
    hkUint32 m_randomState[5];

public:
    template <typename Visitor>
    void traverseMinMax(Visitor& visitor, Index root) const;

    template <typename Visitor>
    __forceinline void traverseMinMax(Visitor& visitor) const
    {
        if (m_root != 0) {
            const Node& node = m_nodes[m_root];
            if (node.m_left != 0) {
                traverseMinMax(visitor, node.m_left);
            }
            visitor(m_root, node.m_key);
            if (node.m_right != 0) {
                traverseMinMax(visitor, node.m_right);
            }
        }
    }
};

static const float kUnboundedError = 3.40282e+38f;

class hkgpCgoInternal
{
public:
    struct EdgeInfo
    {
        unsigned char m_edgeState[0x20];
        float m_error;
    };

    struct ErrorCollector
    {
        hkArray<float> m_errors;

        void operator()(int, const EdgeInfo* edge)
        {
            if (edge->m_error < kUnboundedError) {
                m_errors.pushBack(edge->m_error);
            }
        }
    };

    void analyze(hkArray<hkgpCgo::ClusterData>& clusters) const;

private:
    unsigned char m_meshState[0x120];
    hkSortedTree<EdgeInfo*, EdgeInfo, int, 16> m_edgeQueue;
};

// src: PC_PDB_2019 0x1419f10a0
void hkgpCgoInternal::analyze(hkArray<hkgpCgo::ClusterData>& clusters) const
{
    ErrorCollector collector;
    m_edgeQueue.traverseMinMax(collector);

    hkArray<int> clusterIndices;
    hkGeometryProcessing::generateClusters(collector.m_errors, 0, clusters.getSize(), clusterIndices, 512);

    for (int i = 0; i < clusters.getSize(); ++i) {
        clusters[i].m_minError = kUnboundedError;
        clusters[i].m_maxError = -kUnboundedError;
        clusters[i].m_count = 0;
    }

    for (int i = 0; i < collector.m_errors.getSize(); ++i) {
        hkgpCgo::ClusterData& cluster = clusters[clusterIndices[i]];
        cluster.m_minError = hkMath::min2(cluster.m_minError, collector.m_errors[i]);
        cluster.m_maxError = hkMath::max2(cluster.m_maxError, collector.m_errors[i]);
        ++cluster.m_count;
    }

    hkAlgorithm::quickSort(clusters.begin(), clusters.getSize(), hkAlgorithm::less<hkgpCgo::ClusterData>());
    for (int i = 0; i < clusters.getSize(); ++i) {
        if (clusters[i].m_count == 0) {
            clusters.removeAtAndCopy(i);
            --i;
        }
    }
}
}   // namespace ns_hkgpCgoInternal_analyze

// @f4 0x1419f3d20
namespace ns_hkgpCgoInternal_getPlanes {
struct CgoFace {
    char geometry[64];
    int m_index;
};
struct CgoVertex {
    hkArray<int> m_planes;
    hkArray<CgoFace*> m_ring;
    char topology[32];
};
struct CgoTriangle {
    hkVector4f m_plane;
    hkVector4f geometry[3];
};
extern void computeUnionOfSortedArray_hkgpCgoInternal_HTriangle(const hkArray<CgoFace*>&, const hkArray<CgoFace*>&, hkArray<CgoFace*>&);
extern void computeUnionOfSortedArray_int(const hkArray<int>&, const hkArray<int>&, hkArray<int>&);
class hkgpCgoInternal {
    char configAndTopology[240];
    hkArray<CgoVertex> m_vertices;
    hkArray<CgoTriangle> m_triangles;
public:
    void getPlanes(int v0, int v1, hkArray<hkVector4f>& planes) const;
};

// src: PC_PDB_2019 0x1419f3d20
void hkgpCgoInternal::getPlanes(int v0, int v1, hkArray<hkVector4f>& planes) const {
    hkArray<CgoFace*> ring;
    computeUnionOfSortedArray_hkgpCgoInternal_HTriangle(m_vertices[v0].m_ring, m_vertices[v1].m_ring, ring);
    hkArray<int> pidx;
    computeUnionOfSortedArray_int(m_vertices[v0].m_planes, m_vertices[v1].m_planes, pidx);
    planes.clear();
    planes.reserve(ring.getSize() + pidx.getSize());
    for (int i = 0; i < ring.getSize(); ++i)
        planes.pushBack(m_triangles[ring[i]->m_index].m_plane);
    for (int i = 0; i < pidx.getSize(); ++i)
        planes.pushBack(m_triangles[pidx[i]].m_plane);
}
}   // namespace ns_hkgpCgoInternal_getPlanes

// @f4 0x1419f3f40
namespace ns_hkgpCgoInternal_checkIntegrity {
extern const char string_1645[];

struct CgoVertex {
    CgoVertex *m_next, *m_prev;
    hkUlong m_index;
};
struct CgoTriangle {
    CgoTriangle *m_next, *m_prev;
    CgoVertex *m_vertices[3];
    bool degenerate() const {
        return m_vertices[0] == m_vertices[1] ||
               m_vertices[0] == m_vertices[2] ||
               m_vertices[1] == m_vertices[2];
    }
    hkUlong m_links[3];
    hkUlong m_index;
};
struct CgoIterator {
    CgoTriangle *m_current;
    operator const void*() const { return m_current ? this : 0; }
};
struct CgoEdge {
    CgoTriangle *m_triangle;
    unsigned m_index;
    static CgoEdge fromLink(hkUlong link) {
        CgoEdge edge;
        edge.m_index = static_cast<unsigned>(link & 3);
        edge.m_triangle = reinterpret_cast<CgoTriangle*>(link & ~hkUlong(3));
        return edge;
    }
    hkUlong encoded() const { return reinterpret_cast<hkUlong>(m_triangle) + m_index; }
};
struct hkgpCgoInternal {
    struct EdgeInfo { CgoEdge m_edge; };
    struct TriangleInfo {
        hkVector4f m_plane;
        EdgeInfo *m_edges[3];
        int m_planes[3], m_cid;
        bool m_removed;
    };
    struct HTriangle {
        CgoTriangle *m_triangle;
        HTriangle(CgoTriangle *triangle) : m_triangle(triangle) {}
        bool operator==(const HTriangle& other) const { return m_triangle == other.m_triangle; }
    };
    struct VertexInfo {
        hkArray<int> m_planes;
        hkArray<HTriangle> m_ring;
        hkArray<int> m_cluster;
        float m_error;
        bool m_isFixed, m_isNaked;
        int m_material;
    };
    struct TriangleList {
        void *m_allocator;
        CgoTriangle *m_first;
        int m_size;
    };
    struct Topology : hkReferencedObject {
        char m_vertices[24];
        TriangleList m_triangles;
        char m_vertexAndEdgeMaps[80];
    };
    char m_config[80];
    void *m_cstMetric, *m_geometry;
    Topology m_topology;
    hkArray<VertexInfo> m_vertices;
    hkArray<TriangleInfo> m_triangles;
    bool checkIntegrity() const;
};

// src: PC_PDB_2019 0x1419f3f40
bool hkgpCgoInternal::checkIntegrity() const
{
    bool valid = true;
    CgoIterator iterator = { m_topology.m_triangles.m_first };
    for (; iterator; iterator.m_current = iterator.m_current->m_next) {
        CgoTriangle *triangle = iterator.m_current;
        if (triangle->degenerate()) {
            {
                char assertBuf[512];
                hkErrStream ostr(assertBuf, sizeof(assertBuf));
                ostr << "Invalid triangle vertices";
                if (hkError::messageError(0x1fd03a80, assertBuf, string_1645, 1243))
                    __debugbreak();
            }
            valid = false;
        }
        const TriangleInfo* info = m_triangles.begin() + static_cast<int>(triangle->m_index);
        for (int i = 0; i < 3; ++i) {
            CgoVertex* const& vertexSlot = triangle->m_vertices[i];
            EdgeInfo *edge = info->m_edges[i];
            CgoEdge current = {triangle, static_cast<unsigned>(i)};
            hkUlong link = current.m_triangle->m_links[static_cast<int>(current.m_index)];
            const CgoEdge linked = CgoEdge::fromLink(link);
            EdgeInfo *opposite = linked.m_triangle
                ? m_triangles[static_cast<int>(linked.m_triangle->m_index)].m_edges[static_cast<int>(linked.m_index)]
                : 0;
            if (edge) {
                if (edge->m_edge.encoded() != current.encoded()) {
                    {
                        char assertBuf[512];
                        hkErrStream ostr(assertBuf, sizeof(assertBuf));
                        ostr << "Invalid edge reference";
                        if (hkError::messageError(0x166bbc3c, assertBuf, string_1645, 1258))
                            __debugbreak();
                    }
                    valid = false;
                }
                if ((current.m_triangle->m_links[static_cast<int>(current.m_index)] & ~hkUlong(3)) && opposite) {
                    {
                        char assertBuf[512];
                        hkErrStream ostr(assertBuf, sizeof(assertBuf));
                        ostr << "Non-null edge info";
                        if (hkError::messageError(0x6029180d, assertBuf, string_1645, 1263))
                            __debugbreak();
                    }
                    valid = false;
                }
            } else if ((current.m_triangle->m_links[static_cast<int>(current.m_index)] & ~hkUlong(3)) && !opposite) {
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "Null edge info";
                    if (hkError::messageError(0x6c583399, assertBuf, string_1645, 1271))
                        __debugbreak();
                }
                valid = false;
            }
            const VertexInfo& vertex = m_vertices[static_cast<int>(vertexSlot->m_index)];
            if (vertex.m_ring.indexOf(triangle) == -1) {
                {
                    char assertBuf[512];
                    hkErrStream ostr(assertBuf, sizeof(assertBuf));
                    ostr << "Cannot find triangle reference in vertex ring";
                    if (hkError::messageError(0x109ee5be, assertBuf, string_1645, 1278))
                        __debugbreak();
                }
                valid = false;
            }
        }
    }
    return valid;
}
}   // namespace ns_hkgpCgoInternal_checkIntegrity

// @f4 0x1419f6c40
namespace ns_hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_run {
class hkgpCgoInternal
{
public:
	struct EdgeInfo;
	struct HTriangle
	{
		EdgeInfo* m_edge;
	};

	struct Action
	{
		Action() : m_flip(0), m_collapse(0) {}

		unsigned int m_flip : 1;
		unsigned int m_collapse : 1;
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
		hkSimdFloat32 m_maxError;
		hkVector4f m_vertex;
	};

	struct UpdateJob
	{
		__forceinline void run() const
		{
			ProcessConfig config;
			for (int i = 0; i < m_count; ++i)
			{
				m_instance->updateEdge(config, m_edges[i]);
			}
		}

		hkgpCgoInternal* m_instance;
		EdgeInfo** m_edges;
		int m_count;
	};

	void updateEdge(ProcessConfig& config, EdgeInfo* edge);
};

class hkgpJobQueue
{
public:
	struct IJob
	{
		virtual ~IJob() {}
		virtual void run() const = 0;
		hkUint8 m_pad08[0x40 - 0x08];
	};
	template <typename T>
	struct Box : public IJob
	{
		virtual void run() const;
		T m_job;
	};
};

// src: PC_PDB_2019 0x1419f6c40
template <>
void hkgpJobQueue::Box<hkgpCgoInternal::UpdateJob>::run() const
{
	m_job.run();
}
}   // namespace ns_hkgpJobQueue_Box_hkgpCgoInternal_UpdateJob_run

// @f4 0x1419f6d50
namespace ns_hkgpCgoInternal_UpdateJob_run {
// Layout notes: hkgpCgoInternal::UpdateJob per PDB (hkgpcgointernals.h:165, size 0x18). ProcessConfig is not in the PDB facts;
// a private stand-in carries the two arrays and the flag word the function touches (Q5 advisory).

struct hkgpCgoInternal
{
    struct EdgeInfo;
    struct ProcessConfig
    {
        struct Flags
        {
            Flags() { m_flagA = 0; m_flagB = 0; }
            unsigned m_flagA : 1;
            unsigned m_flagB : 1;
        };
        hkArray<void*, hkContainerHeapAllocator> m_pointers;   // 0x0
        hkArray<hkVector4f, hkContainerHeapAllocator> m_vectors;   // 0x10
        hkVector4f m_p0;   // 0x20
        hkVector4f m_p1;   // 0x30
        hkVector4f m_p2;   // 0x40
        hkVector4f m_p3;   // 0x50
        hkVector4f m_p4;   // 0x60
        Flags m_flags;   // 0x70
        hkVector4f m_p5;   // 0x80
        hkVector4f m_p6;   // 0x90
    };
    void updateEdge(ProcessConfig& config, EdgeInfo* edge);

    struct UpdateJob
    {
        void run();
        hkgpCgoInternal* m_instance;   // 0x0
        hkgpCgoInternal::EdgeInfo** m_edges;   // 0x8
        int m_count;   // 0x10
    };
};

void hkgpCgoInternal::UpdateJob::run()
{
    hkgpCgoInternal::ProcessConfig pcfg;
    for (int i = 0; i < m_count; ++i)
    {
        m_instance->updateEdge(pcfg, m_edges[i]);
    }
}
}   // namespace ns_hkgpCgoInternal_UpdateJob_run
