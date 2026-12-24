// Functions of Havok/common/internal/geometryprocessing/mesh/hkgpMesh in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"

// @f4 0x141973900
namespace ns_hkgpAbstractMesh_EdgeIterator_next_hkgpMesh {
// src: PC_PDB_2019 0x141973900

struct hkgpMeshBase
{
    struct Vertex;
    struct Triangle;
    struct Edge;
};

struct hkgpMeshBase::Vertex
{
    char m_pad[0x20];
    float m_position[4];

    static bool isOrdered(const Vertex* a, const Vertex* b)
    {
        for (int i = 0; i < 3; ++i)
        {
            if (a->m_position[i] < b->m_position[i]) return true;
            if (a->m_position[i] > b->m_position[i]) return false;
        }
        return true;
    }
};

struct hkgpMeshBase::Triangle
{
    Triangle* m_next;
    Triangle* m_prev;
    Vertex* m_vertices[3];
    unsigned long long m_links[3];
};

struct hkgpMeshBase::Edge
{
    Triangle* m_triangle;
    int m_index;

    Edge() {}
    Edge(Triangle* t, int i) : m_triangle(t), m_index(i) {}

    static int ip1mod3(unsigned int i) { return (9 >> (i << 1)) & 3; }

    Edge next() const { return Edge(m_triangle, ip1mod3(m_index)); }
    Triangle* triangle() const { return m_triangle; }
    int index() const { return m_index; }
    bool isValid() const { return m_triangle != 0; }
    bool isNaked() const { return (m_triangle->m_links[m_index] & ~3ull) == 0; }

    bool isMaster() const
    {
        return Vertex::isOrdered(m_triangle->m_vertices[m_index],
                                 m_triangle->m_vertices[ip1mod3(m_index)]) || isNaked();
    }
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR>
class hkgpAbstractMesh
{
public:
    struct EdgeIterator;
};

template <typename EDGE, typename VERTEX, typename TRIANGLE, typename ALLOCATOR>
struct hkgpAbstractMesh<EDGE, VERTEX, TRIANGLE, ALLOCATOR>::EdgeIterator
{
    EDGE m_edge;
    void next();
};

template <>
void hkgpAbstractMesh<hkgpMeshBase::Edge, hkgpMeshBase::Vertex,
                      hkgpMeshBase::Triangle, hkContainerHeapAllocator>::EdgeIterator::next()
{
    for (; m_edge.isValid(); )
    {
        do
        {
            m_edge = m_edge.next();
        } while (m_edge.index() && !m_edge.isMaster());
        if (m_edge.index() == 0 || !m_edge.isMaster())
        {
            m_edge = hkgpMeshBase::Edge(m_edge.triangle()->m_next, 0);
            if (m_edge.isValid() && m_edge.isMaster()) break;
        }
        else break;
    }
}
}   // namespace ns_hkgpAbstractMesh_EdgeIterator_next_hkgpMesh
