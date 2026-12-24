// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>

// @f4 0x1419815f0
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullInternals {
// src: PC_PDB_2019 0x1419815f0 (declaration types; members are read and written at byte offsets)

uint8_t* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull(uint8_t*);

uint8_t* hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullInternals(uint8_t* self)
{
    uint8_t* v0;
    uint8_t* v1;
    uint64_t v2;
    uint64_t t0;
    uint8_t* r1;
    uint8_t* r2;
    uint64_t t3;
    uint64_t t4;
    t0 = *(uint64_t*)(self);
    if ((t0 != (uint64_t)0)) {
        if ((*(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x1000) == (uint64_t)0)) {
            r1 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull(self);
            v0 = r1;
        } else {
            v0 = (uint8_t*)t0;
        }
        v1 = v0;
    } else {
        r2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull(self);
        v1 = r2;
    }
    if (((uint64_t)v1 != (uint64_t)0)) {
        t3 = *(uint64_t*)(v1 + 0x1000);
        *(uint64_t*)(v1 + 0x1000) = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x70) = (uint64_t)v1;
        *(uint32_t*)(v1 + 0x1018) = (*(uint32_t*)(v1 + 0x1018) + 1);
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x58) = 0xffffffffu;
        *(uint32_t*)((uint8_t*)(uint8_t*)t3 + 0x64) = 0xffffffffu;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3 + 0x8) = (uint64_t)0;
        *(uint64_t*)((uint8_t*)(uint8_t*)t3) = *(uint64_t*)(self + 0x8);
        t4 = *(uint64_t*)(self + 0x8);
        if ((t4 != (uint64_t)0)) {
            *(uint64_t*)((uint8_t*)(uint8_t*)t4 + 0x8) = t3;
            v2 = t4;
        } else {
            v2 = (uint64_t)0;
        }
        *(uint32_t*)(self + 0x10) = (*(uint32_t*)(self + 0x10) + 1);
        *(uint64_t*)(self + 0x8) = t3;
        return (uint8_t*)t3;
    } else {
        return 0;
    }
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullInternals

// @f4 0x141981670
namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullInternals_2 {
int64_t hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull_2(void);

void Help_1(int64_t * pl1, int64_t * a1)
{
    *pl1 = *(a1 + 1);
    if (a1[1]) {
        *(int64_t **)(a1[1] + 8) = pl1;
    }
    ++*(uint32_t *)((((uint8_t *)a1)) + 0x10);
    *(a1 + 1) = (int64_t)pl1;
}

int64_t * hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullInternals_2(int64_t *a1)
{
    int64_t * __restrict ret_p2;

    {
      int64_t l2;

      l2 = *a1;
      if ((l2 == 0) || (*(int64_t *)(0xa00 + l2) == 0)) {
          l2 = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull_2();
      }
      if (l2 != 0) {
          int64_t *pl1;
          pl1 = *(int64_t **)(0xa00 + l2);
          *(int64_t *)(l2 + 0xa00) = *pl1;
          pl1[8] = l2;
          ++*(uint32_t *)((bool *)l2 + 0xa18);
          *(uint32_t *)((bool *)pl1 + 0x2c) = 0;
          *(uint32_t *)((char *)pl1 + 0x34) = 0xffffffff;
          (&*(1 + pl1))[0] = 0;
          Help_1(pl1, a1);
          { ret_p2 = pl1; goto exit_p2; }
      }
    }
    ret_p2 = (int64_t *)0x0;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_hkgpAbstractMeshDefinitions_List_allocate_hkgpConvexHullInternals_2

// @f4 0x1419816f0
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullInternals {
struct Node
{
    Node* next;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    int32_t unk58;
    int32_t unk5c;
    int32_t unk60;
    int32_t unk64;
    int32_t unk68;
    int32_t unk6c;
    void* owner;
};

struct PoolBlock
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
};

struct Pool
{
    PoolBlock block000;
    PoolBlock block080;
    PoolBlock block100;
    PoolBlock block180;
    PoolBlock block200;
    PoolBlock block280;
    PoolBlock block300;
    PoolBlock block380;
    PoolBlock block400;
    PoolBlock block480;
    PoolBlock block500;
    PoolBlock block580;
    PoolBlock block600;
    PoolBlock block680;
    PoolBlock block700;
    PoolBlock block780;
    PoolBlock block800;
    PoolBlock block880;
    PoolBlock block900;
    PoolBlock block980;
    PoolBlock blocka00;
    PoolBlock blocka80;
    PoolBlock blockb00;
    PoolBlock blockb80;
    PoolBlock blockc00;
    PoolBlock blockc80;
    PoolBlock blockd00;
    PoolBlock blockd80;
    PoolBlock blocke00;
    PoolBlock blocke80;
    PoolBlock blockf00;
    PoolBlock blockf80;
    Node* head;
    uint64_t unk1008;
    uint64_t unk1010;
    uint32_t count;
};

struct Owner
{
    Pool* pool;
};

Pool* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull(Owner* owner);

Node* hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullInternals(Owner* owner)
{
    Pool* pool = owner->pool;
    if (!pool || !pool->head)
        pool = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull(owner);
    if (pool)
    {
        Node* node = pool->head;
        pool->head = node->next;
        node->owner = pool;
        ++pool->count;
        node->unk58 = -1;
        node->unk64 = -1;
        return node;
    }
    return 0;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullInternals

// @f4 0x141981750
namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullInternals_2 {
struct Manager;

struct Node
{
    Node* next;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    Manager* owner;
};

struct Manager
{
    uint8_t unk00[0xa00];
    Node* freeList;
    uint8_t unkA08[0x10];
    uint32_t count;
};

struct Holder
{
    Manager* manager;
};

Manager* hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull_2();

Node* hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullInternals_2(Holder* holder)
{
    Manager* manager = holder->manager;

    if (manager == 0 || manager->freeList == 0)
        manager = hkGeometryProcessing_PoolAllocator_allocateNewPool_hkgpConvexHull_2();

    if (manager != 0)
    {
        Node* node = manager->freeList;
        manager->freeList = node->next;
        node->owner = manager;
        ++manager->count;
        node->unk2c = 0;
        node->unk34 = 0xffffffff;
        return node;
    }
    return 0;
}
}   // namespace ns_hkGeometryProcessing_PoolAllocator_allocate_hkgpConvexHullInternals_2

// @f4 0x1419817b0
namespace ns_hkgpConvexHullImpl_clearHorizon {
class hkgpConvexHullImpl {
public:
  struct Vertex;
  struct Triangle;
  template <class T, int N> struct Pool {
    char m_blocks[N];
    void *m_free;
    Pool *m_prev, *m_next;
    int m_used;
  };
  typedef Pool<Vertex, 0xa00> VertexPool;
  typedef Pool<Triangle, 0x1000> TrianglePool;
  template <class T, class P> struct Storage {
    struct Item {
      __declspec(align(16)) char m_object[(sizeof(T) + 15) & ~15];
      P *m_pool;
    };
    P *m_pool;
    T *m_first;
    int m_count;
    __forceinline void release(T *p) {
      T *next = p->m_next, *previous = p->m_prev;
      if (next)
        next->m_prev = previous;
      if (previous)
        previous->m_next = next;
      else
        m_first = next;
      --m_count;
      P *pool = reinterpret_cast<Item *>(p)->m_pool;
      if (!--pool->m_used) {
        if (pool->m_prev)
          pool->m_prev->m_next = pool->m_next;
        else
          m_pool = pool->m_next;
        if (pool->m_next)
          pool->m_next->m_prev = pool->m_prev;
        hkContainerHeapAllocator().get(this).blockFree(pool, sizeof(P));
      }
    }
  };
  struct Edge;
  char m_config[16];
  void *m_hull;
  struct Mesh {
    void *vtable;
    hkUint32 referenceInfo[2];
    Storage<Vertex, VertexPool> vertices;
    Storage<Triangle, TrianglePool> triangles;
  } m_mesh;
  char m_geometryProperties[0x1e0 - 0x58];
  int m_dimensions, m_pid;
  void clearHorizon(const Vertex &, const Edge &, Edge &);
};
struct hkgpConvexHullImpl::Vertex {
  Vertex *m_next, *m_prev;
  hkVector4f m_source;
  int m_x[3];
  float m_scratch;
  int m_refs, m_index;
};
struct hkgpConvexHullImpl::Triangle {
  Triangle *m_next, *m_prev;
  Vertex *m_vertices[3];
  hkUlong m_links[3];
  struct HullPlane {
    int m_c[3];
    hkInt64 m_d;
    int m_index;
    hkInt64 distance(const Vertex &v) const {
      return hkInt64(m_c[0]) * v.m_x[0] + hkInt64(m_c[1]) * v.m_x[1] +
             hkInt64(m_c[2]) * v.m_x[2] + m_d;
    }
  } m_plane;
  int m_pid, m_index;
};
struct hkgpConvexHullImpl::Edge {
  Triangle *m_triangle;
  int m_index;
  Edge Next() const {
    Edge e;
    e.m_triangle = m_triangle;
    e.m_index = (9 >> (m_index * 2)) & 3;
    return e;
  }
  Edge Prev() const {
    Edge e;
    e.m_triangle = m_triangle;
    e.m_index = (18 >> (m_index * 2)) & 3;
    return e;
  }
  Edge Adjacent() const {
    hkUlong p = m_triangle->m_links[m_index];
    Edge e;
    e.m_index = int(p) & 3;
    e.m_triangle = reinterpret_cast<Triangle *>(p & ~hkUlong(3));
    return e;
  }
  void Unlink() const {
    if (m_triangle->m_links[m_index] & ~hkUlong(3)) {
      Edge other = Adjacent();
      other.m_triangle->m_links[other.m_index] = 0;
    }
    m_triangle->m_links[m_index] = 0;
  }
};

// src: PC_PDB_2019 0x1419817b0
void hkgpConvexHullImpl::clearHorizon(const Vertex &vertex, const Edge &root,
                                      Edge &horizon) {
  if (!root.m_triangle || root.m_triangle->m_pid == m_pid)
    return;
  root.m_triangle->m_pid = m_pid;
  if (root.m_triangle->m_plane.distance(vertex) >= 0) {
    clearHorizon(vertex, root.Adjacent(), horizon);
    clearHorizon(vertex, root.Next().Adjacent(), horizon);
    clearHorizon(vertex, root.Prev().Adjacent(), horizon);
    root.Unlink();
    root.Next().Unlink();
    root.Prev().Unlink();
    Triangle *face = root.m_triangle;
    for (int i = 0; i < 3; ++i) {
      const int &references = face->m_vertices[i]->m_refs;
      --face->m_vertices[i]->m_refs;
      if (!references)
        m_mesh.vertices.release(face->m_vertices[i]);
    }
    m_mesh.triangles.release(face);
  } else
    horizon = root;
}
}   // namespace ns_hkgpConvexHullImpl_clearHorizon

// @f4 0x141981ad0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_hkgpConvexHullImpl_computeProjectionPlane {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf

class hkgpConvexHullImpl
{
public:
    void computeProjectionPlane(const hkVector4f* points, int numPoints, hkVector4f& plane);
};

// src: PC_PDB_2019 0x141981ad0
void hkgpConvexHullImpl::computeProjectionPlane(const hkVector4f* points, int numPoints, hkVector4f& plane)
{
    hkSimdFloat32 areaSquaredThreshold;
    areaSquaredThreshold.setFromFloat(1.0e-5f);
    plane.setZero();
    hkSimdFloat32 bestAreaSquared;
    bestAreaSquared.setZero();

    for (int i = 0; i < numPoints; ++i) {
        const hkVector4f origin = points[i];
        for (int j = i + 1; j < numPoints; ++j) {
            hkVector4f edgeAB;
            edgeAB.setSub(points[j], origin);
            for (int k = j + 1; k < numPoints; ++k) {
                hkVector4f edgeAC;
                edgeAC.setSub(points[k], origin);
                hkVector4f normal;
                normal.setCross(edgeAB, edgeAC);
                const hkSimdFloat32 areaSquared = normal.lengthSquared<3>();
                if (areaSquared.isGreater(bestAreaSquared)) {
                    plane = normal;
                    bestAreaSquared = areaSquared;
                    if (areaSquared.isGreater(areaSquaredThreshold)) {
                        i = j = k = numPoints;
                    }
                }
            }
        }
    }

    if (!plane.normalizeIfNotZero<3>()) {
        plane = hkVector4f::getConstant<HK_QUADREAL_1000>();
    }
    plane.setW(-plane.dot<3>(points[0]));
}
}   // namespace ns_hkgpConvexHullImpl_computeProjectionPlane
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141981cf0
namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_copy {
class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkgpConvexHull
{
public:
    struct Vertex
    {
    };
};

struct hkgpAbstractMeshDefinitions
{
    // List item: the links belong to the owning list and are not copied by assignment.
    template<typename T, typename BASE>
    struct Vertex : public BASE
    {
        Vertex& operator=(const Vertex&) { return *this; }

        T* m_prev;
        T* m_next;
    };
};

class hkgpConvexHullImpl
{
public:
    struct Vertex : public hkgpAbstractMeshDefinitions::Vertex<Vertex, hkgpConvexHull::Vertex>
    {
        hkVector4f m_source;
        int m_x[3];
        float m_scratch;
        int m_refs;
        int m_index;
    };
};

template<typename T>
class hkArrayBase
{
public:
    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x141981cf0
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkgpConvexHullImpl::Vertex>::copy(hkgpConvexHullImpl::Vertex* dst, const hkgpConvexHullImpl::Vertex* src, int n);
}   // namespace ns_hkArrayBase_hkgpConvexHullImpl_Vertex_copy
