// Functions of Havok/common/internal/geometryprocessing/convexhull/hkgpConvexHullInternals in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1419840c0
namespace ns_hkgpConvexHullImpl_removeTriangle {
class hkgpConvexHullImpl;
class hkgpConvexHullImpl {
public:
    struct Triangle;
public:
    void removeTriangle(hkgpConvexHullImpl::Triangle * t);
};

extern uint8_t * hkContainerHeapAllocator_s_alloc;

// src: PC_PDB_2019 0x1419840c0
void hkgpConvexHullImpl::removeTriangle(hkgpConvexHullImpl::Triangle * t)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)t;
    int *v1;
    int64_t v2;
    int64_t *v3;
    int64_t *v4;
    struct { uint8_t *v; } w_v5;
    int64_t v6;

    w_v5.v = a1 + 0x10;
    v6 = 3;
    do {
        v2 = *(int64_t *)w_v5.v;
        v1 = (int *)(v2 + 0x30);
        *v1 = *v1 + -1;
        if (*(int *)(v2 + 0x30) == 0) {
            v3 = *(int64_t **)w_v5.v;
            v2 = *v3;
            v4 = (int64_t *)v3[1];
            if (v2 != 0) {
                *(int64_t **)(v2 + 8) = v4;
            }
            if (v4 != (int64_t *)0x0) {
                *v4 = v2;
            }
            else {
                *(int64_t *)(self + 0x30) = v2;
            }
            *(int *)(self + 0x38) = *(int *)(self + 0x38) + -1;
            v2 = v3[8];
            v1 = (int *)(v2 + 0xa18);
            *v1 = *v1 + -1;
            if (*v1 == 0) {
                if (*(int64_t *)(v2 + 0xa08) != 0) {
                    *(uint64_t *)(*(int64_t *)(v2 + 0xa08) + 0xa10) = *(uint64_t *)(v2 + 0xa10);
                }
                else {
                    *(uint64_t *)(self + 0x28) = *(uint64_t *)(v2 + 0xa10);
                }
                if (*(int64_t *)(v2 + 0xa10) != 0) {
                    *(uint64_t *)(*(int64_t *)(v2 + 0xa10) + 0xa08) = *(uint64_t *)(v2 + 0xa08);
                }
                (*(void (**)(uint8_t * *, int64_t, uint64_t))(hkContainerHeapAllocator_s_alloc + 0x10))(&hkContainerHeapAllocator_s_alloc,v2,0xa20);
            }
        }
        w_v5.v = w_v5.v + 8;
        v6 = v6 + -1;
    } while (v6 != 0);
    v6 = *(int64_t *)a1;
    v3 = *(int64_t **)(a1 + 8);
    if (v6 != 0) {
        *(int64_t **)(v6 + 8) = v3;
    }
    if (v3 != (int64_t *)0x0) {
        *v3 = v6;
    }
    else {
        *(int64_t *)(self + 0x48) = v6;
    }
    *(int *)(self + 0x50) = *(int *)(self + 0x50) + -1;
    v6 = *(int64_t *)(a1 + 0x70);
    v1 = (int *)(v6 + 0x1018);
    *v1 = *v1 + -1;
    if (*v1 == 0) {
        if (*(int64_t *)(v6 + 0x1008) != 0) {
            *(uint64_t *)(*(int64_t *)(v6 + 0x1008) + 0x1010) = *(uint64_t *)(v6 + 0x1010);
        }
        else {
            *(uint64_t *)(self + 0x40) = *(uint64_t *)(v6 + 0x1010);
        }
        if (*(int64_t *)(v6 + 0x1010) != 0) {
            *(uint64_t *)(*(int64_t *)(v6 + 0x1010) + 0x1008) = *(uint64_t *)(v6 + 0x1008);
        }
        (*(void (**)(uint8_t * *, int64_t, uint64_t))(hkContainerHeapAllocator_s_alloc + 0x10))(&hkContainerHeapAllocator_s_alloc,v6,0x1020);
    }
    return;
}
}   // namespace ns_hkgpConvexHullImpl_removeTriangle

// @f4 0x141984230
namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_swap {
void hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_swap(uint64_t *argument1,uint64_t *argument2)
{
  uint32_t value1;
  uint64_t value2;

  value2 = *argument1;
  *argument1 = *argument2;
  *argument2 = value2;
  value1 = *(uint32_t *)(argument1 + 1);
  *(uint32_t *)(argument1 + 1) = *(uint32_t *)(argument2 + 1);
  *(uint32_t *)(argument2 + 1) = value1;
  value1 = *(uint32_t *)((int64_t)argument1 + 0xc);
  *(uint32_t *)((int64_t)argument1 + 0xc) = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(uint32_t *)((int64_t)argument2 + 0xc) = value1;
  return;
}
}   // namespace ns_hkArray_hkgpConvexHullImpl_Vertex_hkContainerHeapAllocator_swap

// @f4 0x141984260
namespace ns_hkgpTopology_Edge_unbind {
namespace hkgpConvexHullImpl {
struct Edge;
struct Vertex;
struct Triangle {
    Triangle* previous;
    Triangle* next;
    Vertex* vertices[3];
    uintptr_t links[3];
};
}

namespace hkgpTopology {
template<class E, class V, class T, class P> class Edge {
public:
    T* triangle;
    int index;

    Edge opposite() const {
        uintptr_t link = triangle->links[index];
        Edge other;
        other.index = static_cast<int>(link) & 3;
        other.triangle = reinterpret_cast<T*>(link & ~uintptr_t(3));
        return other;
    }
    void clear() const { triangle->links[index] = 0; }
    void unbind() const;
};
using namespace hkgpConvexHullImpl;
// src: PC_PDB_2019 0x141984260
template<> void Edge<hkgpConvexHullImpl::Edge, Vertex, Triangle, Vertex*>::unbind() const {
    if (opposite().triangle)
        opposite().clear();
    clear();
}
}
}   // namespace ns_hkgpTopology_Edge_unbind
