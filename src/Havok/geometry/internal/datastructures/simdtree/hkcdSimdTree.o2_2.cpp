// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include <new>

// @f4 0x141837e30
namespace ns_hkMath_pow {
void powf_2();

void hkMath_pow(void)
{
    powf_2();
    return;
}
}   // namespace ns_hkMath_pow

// @f4 0x141837e40
namespace ns_hkcdSimdTree_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern unsigned char hkcdSimdTree_vftable[];
void hkcdSimdTree_clear(Object*, int);

void* hkcdSimdTree_ctor(Object* apArg1, int apArg2)
{
    apArg1->m0 = hkcdSimdTree_vftable;
    if (apArg2 != 0)
    {
        if (apArg1->m10 < 2)
        {
            hkcdSimdTree_clear(apArg1, apArg2);
        }
    }
    return apArg1;
}
}   // namespace ns_hkcdSimdTree_ctor_hkFinishLoadedObjectFlag

// @f4 0x141846990
namespace ns_hkArray_bool_hkContainerHeapAllocator_clearAndDeallocate {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct ByteBuffer {
    void* data;
    uint32_t field08;
    int32_t count;
};

void hkArray_bool_hkContainerHeapAllocator_clearAndDeallocate(ByteBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_bool_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141846e50
namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandBy {
// src: placeholder name hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandBy (the real member is an hkArray method; shape and callee from local disassembly)
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct hkResult { int res; hkResult(int r) : res(r) {} };
struct hkArrayUtil { static hkResult _reserve(hkMemoryAllocator &allocator, void *array, int numElem, int sizeElem); };
struct hkElemStub { char bytes[4]; };
struct hkArrayStub {
    hkElemStub *data; int size; int capacityAndFlags;
    hkElemStub *hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandBy(int n);
};
hkElemStub *hkArrayStub::hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandBy(int n)
{
    int oldSize = size;
    int newSize = oldSize + n;
    int cap = capacityAndFlags & 0x3fffffff;
    if (cap < newSize) {
        int want = cap * 2;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newSize < want ? want : newSize, 4);
    }
    hkElemStub *p = data + oldSize;
    size += n;
    return p;
}
}   // namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandBy

// @f4 0x141846ec0
namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_expandBy {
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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkcdSimdTree {
struct Node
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
};
}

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
    // src: PC_PDB_2019 0x141846ec0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template hkcdSimdTree::Node* hkArray<hkcdSimdTree::Node, hkContainerHeapAllocator>::expandBy(int n);
}   // namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_expandBy

// @f4 0x141846f30
namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandOne {
struct IntArray
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray* array, uint32_t allocatorTag);

int32_t* hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandOne(IntArray* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_expandOne

// @f4 0x141846f80
namespace ns_hkcdDynamicSimdTree_findInsertionPoint {
// src: PC_PDB_2019 (hkVector4f, reduced)
struct hkVector4f
{
    __m128 m_quad;
};

// src: PC_PDB_2019 (hkAabb)
class hkAabb
{
public:
    hkVector4f m_min;   // 00
    hkVector4f m_max;   // 10
};

// src: PC_PDB_2019 (hkcdSimdTree, reduced)
struct hkcdSimdTree
{
    // src: PC_PDB_2019 (hkcdSimdTree::Node: four child boxes, transposed)
    struct Node
    {
        __m128 m_lx;        // 00
        __m128 m_hx;        // 10
        __m128 m_ly;        // 20
        __m128 m_hy;        // 30
        __m128 m_lz;        // 40
        __m128 m_hz;        // 50
        int m_data[4];      // 60
    };

    void* m_unk00;          // 00
    Node* m_nodes;          // 08 (hkArray<Node> data)
    int m_nodesSize;        // 10
    int m_nodesCapacity;    // 14
};

// src: PC_PDB_2019 (hkcdDynamicSimdTree, reduced)
struct hkcdDynamicSimdTree : public hkcdSimdTree
{
    // src: PC_PDB_2019 (hkcdDynamicSimdTree::Location)
    struct Location
    {
        unsigned int m_parent : 30;
        unsigned int m_slot : 2;
    };

    int findInsertionPoint(const hkAabb& aabb, int nodeIndex) const;

    char unk18[0x238 - 0x18];
    Location* m_nodesParents;   // 238 (hkArray<Location> data)
};

// src: PC_PDB_2019 0x141846f80
int hkcdDynamicSimdTree::findInsertionPoint(const hkAabb& aabb, int nodeIndex) const
{
    __m128 aabbT[6];
    aabbT[0] = _mm_shuffle_ps(aabb.m_min.m_quad, aabb.m_min.m_quad, 0x00);
    aabbT[1] = _mm_shuffle_ps(aabb.m_min.m_quad, aabb.m_min.m_quad, 0x55);
    aabbT[2] = _mm_shuffle_ps(aabb.m_min.m_quad, aabb.m_min.m_quad, 0xaa);
    aabbT[3] = _mm_shuffle_ps(aabb.m_max.m_quad, aabb.m_max.m_quad, 0x00);
    aabbT[4] = _mm_shuffle_ps(aabb.m_max.m_quad, aabb.m_max.m_quad, 0x55);
    aabbT[5] = _mm_shuffle_ps(aabb.m_max.m_quad, aabb.m_max.m_quad, 0xaa);

    Location location = m_nodesParents[nodeIndex];
    while (location.m_parent) {
        const Node& parentNode = m_nodes[location.m_parent];
        __m128 cx = _mm_and_ps(_mm_cmple_ps(parentNode.m_lx, aabbT[0]), _mm_cmple_ps(aabbT[3], parentNode.m_hx));
        __m128 cy = _mm_and_ps(_mm_cmple_ps(parentNode.m_ly, aabbT[1]), _mm_cmple_ps(aabbT[4], parentNode.m_hy));
        __m128 cz = _mm_and_ps(_mm_cmple_ps(parentNode.m_lz, aabbT[2]), _mm_cmple_ps(aabbT[5], parentNode.m_hz));
        __m128 cxy = _mm_and_ps(cx, cy);
        __m128 cxyz = _mm_and_ps(cxy, cz);
        if (_mm_movemask_ps(cxyz) & (1 << location.m_slot))
            break;
        nodeIndex = location.m_parent;
        location = m_nodesParents[nodeIndex];
    }
    return nodeIndex;
}
}   // namespace ns_hkcdDynamicSimdTree_findInsertionPoint

// @f4 0x141847320
namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_hkcdSimdTree {
struct hkVector4f
{
    __m128 m_quad;
};

namespace hkcdSimdTree
{
    struct Node;
}

namespace hkcdSimdTreeUtils { namespace Build {

struct GetLeafAabbFromAabbs16
{
    __m128 m_data[7];
};

class IRefit
{
public:
    template<class GetLeafAabb>
    struct GetClusterAabb
    {
        GetClusterAabb(const GetLeafAabb& getLeaf, const hkVector4f* points, int log2ClusterSize)
            : m_getLeafAabb(getLeaf), m_points(points), m_log2ClusterSize(log2ClusterSize), m_clusterMask((1 << log2ClusterSize) - 1) {}

        GetLeafAabb m_getLeafAabb;
        const hkVector4f* m_points;
        int m_log2ClusterSize;
        int m_clusterMask;
    };

    virtual void Slot0();
    virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* nodes, int firstNode, int numNodes) const = 0;

protected:
    template<class Getter>
    static void _refitBranch(const Getter& getter, hkcdSimdTree::Node* __restrict nodes, int firstNode, int numNodes);
};

template<class GetLeafAabb>
class RefitT : public IRefit
{
public:
    // src: PC_PDB_2019 0x141847320
    virtual void refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* nodes, int firstNode, int numNodes) const;

    GetLeafAabb m_getLeafAabb;
};

template<class GetLeafAabb>
void RefitT<GetLeafAabb>::refitBranch(const hkVector4f* points, int log2ClusterSize, hkcdSimdTree::Node* nodes, int firstNode, int numNodes) const
{
    if (log2ClusterSize)
    {
        GetClusterAabb<GetLeafAabb> getter(m_getLeafAabb, points, log2ClusterSize);
        _refitBranch(getter, nodes, firstNode, numNodes);
    }
    else
    {
        _refitBranch(m_getLeafAabb, nodes, firstNode, numNodes);
    }
}

template class RefitT<GetLeafAabbFromAabbs16>;

}}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_hkcdSimdTree

// @f4 0x1418473d0
namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_hkcdSimdTree_2 {
struct Owner
{
    uint32_t unk00;
    void* unk08;
};

struct Range
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree(Range* range, void* arg, uint32_t count, uint32_t extra);
void hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_4(void** slot, void* arg, uint32_t count, uint32_t extra);

void hkcdSimdTreeUtils_Build_RefitT_refitBranch_hkcdSimdTree(Owner* owner, void* arg, uint32_t bitCount, void* arg2, uint32_t extra, uint32_t extra2)
{
    if (bitCount != 0)
    {
        Range range;
        range.unk00 = owner->unk08;
        range.unk08 = arg;
        range.unk10 = bitCount;
        range.unk14 = (1u << bitCount) - 1;
        hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree(&range, arg2, extra, extra2);
    }
    else
    {
        hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_4(&owner->unk08, arg2, extra, extra2);
    }
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_hkcdSimdTree_2

// @f4 0x141847430
namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_hkcdSimdTree_3 {
struct Owner
{
    uint32_t unk00;
    void* unk08;
};

struct Range
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_2(Range* range, void* arg, uint32_t count, uint32_t extra);
void hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_5(void** slot, void* arg, uint32_t count, uint32_t extra);

void hkcdSimdTreeUtils_Build_RefitT_refitBranch_hkcdSimdTree_2(Owner* owner, void* arg, uint32_t bitCount, void* arg2, uint32_t extra, uint32_t extra2)
{
    if (bitCount != 0)
    {
        Range range;
        range.unk00 = owner->unk08;
        range.unk08 = arg;
        range.unk10 = bitCount;
        range.unk14 = (1u << bitCount) - 1;
        hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_2(&range, arg2, extra, extra2);
    }
    else
    {
        hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_5(&owner->unk08, arg2, extra, extra2);
    }
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_hkcdSimdTree_3

// @f4 0x141847490
namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_hkcdSimdTree_4 {
struct Owner
{
    uint32_t unk00;
    void* unk08;
};

struct Range
{
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

void hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_3(Range* range, void* arg, uint32_t count, uint32_t extra);
void hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_6(void** slot, void* arg, uint32_t count, uint32_t extra);

void hkcdSimdTreeUtils_Build_RefitT_refitBranch_hkcdSimdTree_3(Owner* owner, void* arg, uint32_t bitCount, void* arg2, uint32_t extra, uint32_t extra2)
{
    if (bitCount != 0)
    {
        Range range;
        range.unk00 = owner->unk08;
        range.unk08 = arg;
        range.unk10 = bitCount;
        range.unk14 = (1u << bitCount) - 1;
        hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_3(&range, arg2, extra, extra2);
    }
    else
    {
        hkcdSimdTreeUtils_Build_IRefit_refitBranch_hkcdSimdTree_6(&owner->unk08, arg2, extra, extra2);
    }
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_refitBranch_hkcdSimdTree_4
