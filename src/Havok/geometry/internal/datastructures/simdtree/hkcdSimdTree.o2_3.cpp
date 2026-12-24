// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141844290
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_hkcdSimdTree_8 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkcdFourAabb
struct hkcdFourAabb {
    hkVector4f m_lx, m_hx, m_ly, m_hy, m_lz, m_hz;

    // Reasoned name for reducing the four stored boxes to their enclosing box.
    void getAabb(hkAabb &bounds) const {
        bounds.m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(),
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        bounds.m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(),
                         hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    }
};

struct hkcdSimdTree {
    struct Node : hkcdFourAabb {
        unsigned int m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {
// src: PC_PDB_2019 hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres
struct GetLeafAabbFromSpheres {
    const hkVector4f *m_spheres;

    // The functor interface is reconstructed from the leaf branch.
    void operator()(unsigned int index, hkAabb *bounds) const {
        const hkVector4f &sphere = m_spheres[index];
        bounds->m_max.setBroadcast<3>(sphere);
        bounds->m_min.setSub(sphere, bounds->m_max);
        bounds->m_max.add(sphere);
    }
};

// src: PC_PDB_2019 hkcdSimdTreeUtils::Build::IRefit
struct IRefit {
    virtual ~IRefit();

  protected:
    // The generic signature is also mapped for the GetClusterAabb instantiations.
    template <int I, class GetLeafAabb>
    static void _getAabb(const GetLeafAabb &getLeafAabb, const hkcdSimdTree::Node *nodes,
                         hkcdSimdTree::Node *__restrict node, hkAabb *__restrict bounds) {
        unsigned int data = node->m_data[I];
        if (data) {
            if (data & 1)
                getLeafAabb(data >> 1, bounds);
            else {
                const hkcdSimdTree::Node *child = nodes + (data >> 1);
                child->getAabb(*bounds);
            }
        } else {
            bounds->setEmpty();
        }
    }

    template <class GetLeafAabb>
    static void _refitNode(const GetLeafAabb &getLeafAabb, const hkcdSimdTree::Node *nodes,
                           hkcdSimdTree::Node *__restrict node);
};

// src: PC_PDB_2019 0x141844290
template <>
void IRefit::_refitNode<GetLeafAabbFromSpheres>(const GetLeafAabbFromSpheres &getLeafAabb,
                                                const hkcdSimdTree::Node *nodes,
                                                hkcdSimdTree::Node *__restrict node) {
    hkAabb aabb0, aabb1, aabb2, aabb3;
    _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
    _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
    _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
    _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

    {
        // Shared SDK four-vector transpose, retaining all four output lanes.
        __m128 tmp3, tmp2, tmp1, tmp0;
        tmp0 = _mm_shuffle_ps(aabb0.m_min.m_quad, aabb1.m_min.m_quad, 0x44);
        tmp2 = _mm_shuffle_ps(aabb0.m_min.m_quad, aabb1.m_min.m_quad, 0xee);
        tmp1 = _mm_shuffle_ps(aabb2.m_min.m_quad, aabb3.m_min.m_quad, 0x44);
        tmp3 = _mm_shuffle_ps(aabb2.m_min.m_quad, aabb3.m_min.m_quad, 0xee);
        aabb0.m_min.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0x88);
        aabb1.m_min.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0xdd);
        aabb2.m_min.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0x88);
        aabb3.m_min.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0xdd);
    }
    {
        // Shared SDK four-vector transpose, retaining all four output lanes.
        __m128 tmp3, tmp2, tmp1, tmp0;
        tmp0 = _mm_shuffle_ps(aabb0.m_max.m_quad, aabb1.m_max.m_quad, 0x44);
        tmp2 = _mm_shuffle_ps(aabb0.m_max.m_quad, aabb1.m_max.m_quad, 0xee);
        tmp1 = _mm_shuffle_ps(aabb2.m_max.m_quad, aabb3.m_max.m_quad, 0x44);
        tmp3 = _mm_shuffle_ps(aabb2.m_max.m_quad, aabb3.m_max.m_quad, 0xee);
        aabb0.m_max.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0x88);
        aabb1.m_max.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0xdd);
        aabb2.m_max.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0x88);
        aabb3.m_max.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0xdd);
    }
    node->m_lx = aabb0.m_min;
    node->m_hx = aabb0.m_max;
    node->m_ly = aabb1.m_min;
    node->m_hy = aabb1.m_max;
    node->m_lz = aabb2.m_min;
    node->m_hz = aabb2.m_max;
}
} // namespace Build
} // namespace hkcdSimdTreeUtils

static_assert(sizeof(hkAabb) == 32, "shared box layout");
static_assert(sizeof(hkcdFourAabb) == 96, "four-box layout");
static_assert(sizeof(hkcdSimdTree::Node) == 112, "tree node layout");
static_assert(sizeof(hkcdSimdTreeUtils::Build::IRefit) == 8, "refit interface layout");
static_assert(sizeof(hkcdSimdTreeUtils::Build::GetLeafAabbFromSpheres) == 8,
              "sphere functor layout");
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_refitNode_hkcdSimdTree_8
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")

// @f4 0x141844c40
namespace ns_hkArray_bool_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141844c40

extern char hkContainerHeapAllocator_s_alloc[];

class HeapAllocator {
public:
    virtual void Method0();
    virtual void Method1();
    virtual void Method2();
    virtual void Method3();
    virtual void Free(void* p, int size);
};

class BoolArray {
public:
    bool* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArray_bool_hkContainerHeapAllocator_dtor(BoolArray* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        HeapAllocator* allocator = reinterpret_cast<HeapAllocator*>(hkContainerHeapAllocator_s_alloc);
        allocator->Free(self->m_data,
            (self->m_capacityAndFlags & 0x3fffffff) * static_cast<int>(sizeof(bool)));
        self->m_data = 0;
        self->m_capacityAndFlags = 0x80000000;
        return;
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_bool_hkContainerHeapAllocator_dtor

// @f4 0x141844cb0
namespace ns_hkInplaceArray_int_64_hkContainerHeapAllocator_dtor {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkInplaceArray_int_64_hkContainerHeapAllocator_dtor(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkInplaceArray_int_64_hkContainerHeapAllocator_dtor

// @f4 0x141844d50
namespace ns_hkcdSimdTree_IParallelBuild_IRunnable_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkcdSimdTree_IParallelBuild_IRunnable_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return;
}
}   // namespace ns_hkcdSimdTree_IParallelBuild_IRunnable_operator_delete

// @f4 0x141844e00
#pragma push_macro("IREFIT_GET_INLINE")
#pragma push_macro("IREFIT_NODE_INLINE")
#pragma push_macro("IREFIT_OP_INLINE")
#pragma push_macro("g_vectordConstants")
#pragma push_macro("g_vectorfConstants")
namespace ns_hkcdSimdTreeUtils_Build_IRefit_GetClusterAabb_operator_call_hkcdSimdTree {
// src: PC_PDB_2019 0x141844e00
#define IREFIT_OP_INLINE
#define IREFIT_GET_INLINE __forceinline
#define IREFIT_NODE_INLINE __forceinline
#define g_vectorfConstants g_vectorfConstants_2
#define g_vectordConstants g_vectordConstants_2

struct hkAabb16 {
    hkUint16 m_min[3];
    hkUint16 m_key;
    hkUint16 m_max[3];
    hkUint16 m_key1;
};

class hkIntSpaceUtil {
public:
    __forceinline void restoreAabb(const hkAabb16& aabbI, hkAabb& aabbOut) const
    {
        hkIntVector iv;
        iv.load<4>(reinterpret_cast<const hkUint32*>(&aabbI));
        hkIntVector zero;
        zero.setZero();
        hkIntVector miI, maI;
        miI.setCombineHead16To32(zero, iv);
        maI.setCombineTail16To32(zero, iv);
        hkVector4f mi, ma;
        miI.convertS32ToF32(mi);
        maI.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.mul(m_bitScaleInv);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

struct hkcdFourAabb {
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree {
    struct ICustomRefit {
        virtual ~ICustomRefit();
        virtual void getLeafAabb(hkUint32 leafKey, hkAabb* aabb) const = 0;
    };

    struct Node : public hkcdFourAabb {
        enum {
            FLAGS_IS_LEAF = 1
        };

        __forceinline void getCompoundAabb(hkAabb* __restrict aabb) const
        {
            const hkSimdFloat32 z0 = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            aabb->m_min.set(m_lx.horizontalMin<4>(), m_ly.horizontalMin<4>(), m_lz.horizontalMin<4>(), z0);
            aabb->m_max.set(m_hx.horizontalMax<4>(), m_hy.horizontalMax<4>(), m_hz.horizontalMax<4>(), z0);
        }

        hkUint32 m_data[4];
    };
};

namespace hkcdSimdTreeUtils {
namespace Build {

struct GetLeafAabbFromAabbs {
    const hkAabb* m_aabbs;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        *aabb = m_aabbs[leafIdx];
    }
};

struct GetLeafAabbFromAabbs16 {
    const hkIntSpaceUtil m_intSpace;
    const hkUint8* m_aabbs;
    const int m_stride;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkAabb16* aabb16 = reinterpret_cast<const hkAabb16*>(m_aabbs + leafIdx * static_cast<hkUint32>(m_stride));
        m_intSpace.restoreAabb(*aabb16, *aabb);
    }
};

struct GetLeafAabbFromICustomRefit {
    const hkcdSimdTree::ICustomRefit* m_customRefit;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        m_customRefit->getLeafAabb(leafIdx, aabb);
    }
};

struct GetLeafAabbFromSpheres {
    const hkVector4f* m_spheres;

    __forceinline void operator()(hkUint32 leafIdx, hkAabb* __restrict aabb) const
    {
        const hkVector4f s = m_spheres[leafIdx];
        const hkSimdFloat32 r = s.getW();
        aabb->m_min.setSub(s, r);
        aabb->m_max.setAdd(s, r);
    }
};

struct IRefit {
    virtual ~IRefit();

    template <typename TGetLeafAabb>
    struct GetClusterAabb {
        const TGetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const hkUint32 m_clusterSizeMask;

        IREFIT_OP_INLINE void operator()(hkUint32 cluster, hkAabb* __restrict aabb) const
        {
            const int clusterSize = static_cast<int>(cluster & m_clusterSizeMask) + 1;
            const int clusterOrigin = static_cast<int>(cluster >> m_log2ClusterSize);
            m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin].getInt24W()), aabb);
            for (int i = 1; i < clusterSize; ++i) {
                hkAabb tmp;
                m_getLeafAabb(static_cast<hkUint32>(m_points[clusterOrigin + i].getInt24W()), &tmp);
                aabb->includeAabb(tmp);
            }
        }
    };

protected:
    template <int IDX, typename TGetLeafAabb>
    static IREFIT_GET_INLINE void __cdecl _getAabb(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node,
        hkAabb* __restrict aabb)
    {
        const hkUint32 d = node->m_data[IDX];
        if (d != 0) {
            if (d & 1) {
                getLeafAabb(d >> 1, aabb);
            } else {
                const hkcdSimdTree::Node* __restrict child = nodes + (d >> 1);
                child->getCompoundAabb(aabb);
            }
        } else {
            aabb->setEmpty();
        }
    }

    template <typename TGetLeafAabb>
    static IREFIT_NODE_INLINE void __cdecl _refitNode(
        const TGetLeafAabb& getLeafAabb,
        const hkcdSimdTree::Node* nodes,
        hkcdSimdTree::Node* __restrict node)
    {
        hkAabb aabb0, aabb1, aabb2, aabb3;
        _getAabb<0>(getLeafAabb, nodes, node, &aabb0);
        _getAabb<1>(getLeafAabb, nodes, node, &aabb1);
        _getAabb<2>(getLeafAabb, nodes, node, &aabb2);
        _getAabb<3>(getLeafAabb, nodes, node, &aabb3);

        hkVector4UtilImpl<float>::transpose(aabb0.m_min, aabb1.m_min, aabb2.m_min, aabb3.m_min);
        hkVector4UtilImpl<float>::transpose(aabb0.m_max, aabb1.m_max, aabb2.m_max, aabb3.m_max);

        node->m_lx = aabb0.m_min;
        node->m_ly = aabb1.m_min;
        node->m_lz = aabb2.m_min;
        node->m_hx = aabb0.m_max;
        node->m_hy = aabb1.m_max;
        node->m_hz = aabb2.m_max;
    }

    template <typename TGetLeafAabb>
    static void __cdecl _refitBranch(
        const TGetLeafAabb& getLeafAabb,
        hkcdSimdTree::Node* __restrict nodes,
        int firstNode,
        int numNodes)
    {
        if (numNodes > 0) {
            hkcdSimdTree::Node* stopNode = nodes + firstNode;
            hkcdSimdTree::Node* currentNode = stopNode + numNodes - 1;
            do {
                _refitNode(getLeafAabb, nodes, currentNode);
                --currentNode;
            } while (currentNode >= stopNode);
        }
    }
};

} // namespace Build
} // namespace hkcdSimdTreeUtils

template void hkcdSimdTreeUtils::Build::IRefit::GetClusterAabb<hkcdSimdTreeUtils::Build::GetLeafAabbFromAabbs16>::operator()(hkUint32, hkAabb* __restrict) const;
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_GetClusterAabb_operator_call_hkcdSimdTree
#pragma pop_macro("IREFIT_GET_INLINE")
#pragma pop_macro("IREFIT_NODE_INLINE")
#pragma pop_macro("IREFIT_OP_INLINE")
#pragma pop_macro("g_vectordConstants")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141844f80
namespace ns_hkcdSimdTreeUtils_Build_IRefit_GetClusterAabb_operator_call_hkcdSimdTree_2 {
struct hkVector4f
{
    __m128 m_quad;
    int getInt24W() const { return ((const int*)&m_quad)[3] & 0xc0ffffff; }
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
    void includeAabb(const hkAabb& a)
    {
        m_min.m_quad = _mm_min_ps(m_min.m_quad, a.m_min.m_quad);
        m_max.m_quad = _mm_max_ps(m_max.m_quad, a.m_max.m_quad);
    }
};

class hkcdSimdTreeICustomRefit
{
public:
    virtual void Slot0();
    virtual void getLeafAabb(unsigned int leaf, hkAabb& aabb) const = 0;
};

namespace hkcdSimdTreeUtils { namespace Build {

struct GetLeafAabbFromICustomRefit
{
    void operator()(unsigned int leaf, hkAabb& aabb) const { m_refit->getLeafAabb(leaf, aabb); }
    const hkcdSimdTreeICustomRefit* m_refit;
};

class IRefit
{
public:
    template<class GetLeafAabb>
    struct GetClusterAabb
    {
        // src: PC_PDB_2019 0x141844f80
        void operator()(unsigned int cluster, hkAabb* __restrict aabb) const;

        GetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        const int m_log2ClusterSize;
        const unsigned int m_clusterSizeMask;
    };
};

template<class GetLeafAabb>
void IRefit::GetClusterAabb<GetLeafAabb>::operator()(unsigned int cluster, hkAabb* __restrict aabb) const
{
    int clusterSize = (cluster & m_clusterSizeMask) + 1;
    int clusterOrigin = (int)(cluster >> m_log2ClusterSize);
    m_getLeafAabb(m_points[clusterOrigin].getInt24W(), *aabb);
    for (long long i = 1; i < clusterSize; i++)
    {
        hkAabb tmp_aabb;
        m_getLeafAabb(m_points[clusterOrigin + i].getInt24W(), tmp_aabb);
        aabb->includeAabb(tmp_aabb);
    }
}

template struct IRefit::GetClusterAabb<GetLeafAabbFromICustomRefit>;

}}
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_GetClusterAabb_operator_call_hkcdSimdTree_2

// @f4 0x14184b140
namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_14184b140 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x14184b140
template <>
void hkArray<Elem, Alloc_14184b140>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14184b140::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_setSize

// @f4 0x14184b1a0
namespace ns_hkArray_bool_hkContainerHeapAllocator_setSize_int_bool {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x14184b1a0
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<bool, hkContainerHeapAllocator>::setSize(int n, bool const& fill);
}   // namespace ns_hkArray_bool_hkContainerHeapAllocator_setSize_int_bool

// @f4 0x14184b230
namespace ns_hkcdSimdTreeUtils_Build_splitRange {
struct hkcdSimdTree {
    struct IParallelBuild;

    struct BuildContext {
        virtual ~BuildContext();

        IParallelBuild* m_parallel;
        int m_numLevelToUnfold;
        int m_log2ClusterSize;
        int m_singlePassThreshold;
        bool m_refitOnly;
        hkArray<hkVector4f, hkContainerHeapAllocator> m_points;
    };
};

namespace hkcdSimdTreeUtils {
struct Build {
    struct Range {
        int m_origin;
        int m_size;
        int m_root;
    };

    static void splitRange(hkcdSimdTree::BuildContext& context, const Range& range, int axis, float axisValue,
                           int minItems, Range* __restrict lRange, Range* __restrict rRange);
};

// src: PC_PDB_2019 0x14184b230
void Build::splitRange(hkcdSimdTree::BuildContext& context, const Range& range, int axis, float axisValue,
                       int minItems, Range* __restrict lRange, Range* __restrict rRange)
{
    const int size = range.m_size;
    const int origin = range.m_origin;
    hkVector4f* set0 = context.m_points.begin() + origin;
    const hkVector4f* const setBase = set0;
    hkVector4f* set1 = set0 + size - 1;

    for (; set0 <= set1; ++set0) {
        if (!(*set0->getComponentAddress(axis) < axisValue)) {
            break;
        }
    }
    for (; set1 > set0; --set1) {
        if (*set1->getComponentAddress(axis) < axisValue) {
            break;
        }
    }
    while (set0 < set1) {
        hkVector4f* const __restrict left = set0;
        hkVector4f* const __restrict right = set1;
        const hkVector4f point = *left;
        *left = *right;
        *right = point;
        do {
            ++set0;
        } while (set0 < set1 && *set0->getComponentAddress(axis) < axisValue);
        do {
            --set1;
        } while (set1 > set0 && !(*set1->getComponentAddress(axis) < axisValue));
    }

    const int leftSize = static_cast<int>(set0 - setBase);
    lRange->m_origin = origin;
    lRange->m_size = leftSize;
    rRange->m_origin = origin + leftSize;
    rRange->m_size = size - leftSize;
    if (lRange->m_size < minItems || rRange->m_size < minItems) {
        lRange->m_size = size >> 1;
        rRange->m_origin = origin + lRange->m_size;
        rRange->m_size = size - lRange->m_size;
    }
}
} // namespace hkcdSimdTreeUtils
}   // namespace ns_hkcdSimdTreeUtils_Build_splitRange

// @f4 0x14184b420
namespace ns_hkcdSimdTreeUtils_Build_splitRangeInFour {
// Havok hkcdSimdTree build: split a point range into (up to) four sub ranges.

namespace hkcdSimdTree
{
    struct IParallelBuild;

    struct BuildContext
    {
        virtual ~BuildContext();

        IParallelBuild* m_parallel;     // 0x08
        int m_numLevelToUnfold;         // 0x10
        int m_log2ClusterSize;          // 0x14
        int m_singlePassThreshold;      // 0x18
        bool m_refitOnly;               // 0x1c
        // 0x20 hkArray<hkVector4f, hkContainerHeapAllocator> m_points (not used here)
    };
}

namespace hkcdSimdTreeUtils
{
    struct Build
    {
        struct Range
        {
            int m_origin;
            int m_size;
            int m_root;
        };

        static int splitRangeInFour(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRanges, int minRangeSize, bool singlePass);
        static void splitRangeInFourSinglePass(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRanges);
        static void splitRangeInTwo(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRangeA, Range* __restrict subRangeB);
    };
}

// src: PC_PDB_2019 0x14184b420
int hkcdSimdTreeUtils::Build::splitRangeInFour(hkcdSimdTree::BuildContext& context, const Range& range, Range* __restrict subRanges, int minRangeSize, bool singlePass)
{
    int numSubRanges = 2;
    if (singlePass && (range.m_size >> context.m_log2ClusterSize) >= context.m_singlePassThreshold)
    {
        splitRangeInFourSinglePass(context, range, subRanges);
        numSubRanges = 4;
    }
    else
    {
        splitRangeInTwo(context, range, subRanges, subRanges + 1);
        while (numSubRanges < 4)
        {
            int maxIndex = 0;
            int maxSize = subRanges[0].m_size;
            for (int i = 1; i < numSubRanges; i++)
            {
                if (subRanges[i].m_size > maxSize)
                {
                    maxSize = subRanges[i].m_size;
                    maxIndex = i;
                }
            }
            if (subRanges[maxIndex].m_size <= minRangeSize)
                break;
            splitRangeInTwo(context, subRanges[maxIndex], subRanges + maxIndex, subRanges + numSubRanges++);
        }
    }

    // Split ranges of two points to fill the remaining slots.
    for (int i = numSubRanges; i < 4; i++)
    {
        int index = -1;
        for (int j = 0; j < i; j++)
        {
            if (subRanges[j].m_size == 2)
            {
                index = j;
                break;
            }
        }
        if (index == -1)
            break;

        subRanges[i] = subRanges[index];
        numSubRanges++;
        subRanges[i].m_origin++;
        subRanges[i].m_size = 1;
        subRanges[index].m_size = 1;
    }

    return numSubRanges;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_splitRangeInFour
