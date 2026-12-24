// Functions of Havok/geometry/internal/datastructures/statictree/hkcdStaticAabbTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141f3eab0
namespace ns_hkcdTreeQueries_closest_hkcdStaticTree_DefaultTreeStorage6 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" const __m128 g_vectorfConstants_18_m128_f32_0;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int elemSize);
};

class hkLifoAllocator : public hkMemoryAllocator {
public:
    void* m_impl;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;

protected:
    void* allocateFromNewSlab(int numBytes);
    void slowBlockFree(void* p, int numBytesAligned);

public:
    __forceinline void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        void* cur = m_cur;
        void* next = static_cast<char*>(cur) + numBytes;
        if (numBytes <= m_slabSize && next <= m_end) {
            m_cur = next;
            return cur;
        }
        return allocateFromNewSlab(numBytes);
    }

    __forceinline void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize &&
            static_cast<char*>(p) + numBytes == static_cast<char*>(m_cur) &&
            m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            slowBlockFree(p, numBytes);
        }
    }
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};
    __forceinline hkMemoryAllocator& get() const;
};

extern "C" hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get() const
{
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    __forceinline hkArrayBase()
        : m_data(nullptr), m_size(0), m_capacityAndFlags(static_cast<int>(0x80000000u))
    {
    }
};

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray : public hkArrayBase<T> {
public:
    __forceinline hkArray() : hkArrayBase<T>() {}
    __forceinline ~hkArray()
    {
        int capFlags = this->m_capacityAndFlags;
        this->m_size = 0;
        if (capFlags >= 0) {
            Allocator().get().bufFree(this->m_data, (capFlags & 0x3fffffff) * static_cast<int>(sizeof(T)));
        }
    }
};

template <typename T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    T* m_localMemory;
    int m_initialCapacity;

    __forceinline explicit hkLocalArray(int capacity)
        : hkArray<T, hkContainerHeapAllocator>(), m_initialCapacity(capacity)
    {
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        int bytes = (capacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        T* mem = static_cast<T*>(alloc->fastBlockAlloc(bytes));
        this->m_data = mem;
        m_localMemory = mem;
        this->m_capacityAndFlags = capacity | static_cast<int>(0x80000000u);
    }

    __forceinline ~hkLocalArray()
    {
        T* localMem = m_localMemory;
        if (localMem == this->m_data) {
            this->m_size = 0;
        }
        int bytes = (m_initialCapacity * static_cast<int>(sizeof(T)) + 127) & ~127;
        hkLifoAllocator* alloc = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        alloc->fastBlockFree(localMem, bytes);
    }
};

class hkVector4f {
public:
    __m128 m_quad;

    __forceinline void operator=(const hkVector4f& o) { m_quad = o.m_quad; }
};

class hkSimdFloat32 {
public:
    __m128 m_real;

    __forceinline void operator=(const hkSimdFloat32& o) { m_real = o.m_real; }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;

    __forceinline void operator=(const hkAabb& other)
    {
        m_min.m_quad = other.m_min.m_quad;
        m_max.m_quad = other.m_max.m_quad;
    }
    __forceinline void getCenter(hkVector4f& c) const
    {
        c.m_quad = _mm_mul_ps(_mm_add_ps(m_min.m_quad, m_max.m_quad), g_vectorfConstants_18_m128_f32_0);
    }
    __forceinline void getHalfExtents(hkVector4f& he) const
    {
        he.m_quad = _mm_mul_ps(_mm_sub_ps(m_max.m_quad, m_min.m_quad), g_vectorfConstants_18_m128_f32_0);
    }
};

namespace hkcdTreeQueriesStacks {
    template <int N, typename T>
    struct Dynamic {
        hkLocalArray<T> m_stack;
        __forceinline Dynamic() : m_stack(N) {}
        __forceinline ~Dynamic() {}
    };
}

namespace hkcdStaticTree { class DynamicStorage6 {}; template <class S> struct Tree { struct Slot { hkVector4f m_vecs[3]; }; }; class DefaultTreeStorage6 : public Tree<DynamicStorage6> { public: typedef Slot NodeHandle; }; }
template <class T> struct WrappedClosestPointQuery {};

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class QUERY>
    struct ClosestFromPointWrapper {
        QUERY* m_query;
        hkVector4f m_point;
        hkSimdFloat32 m_bestDistanceSquared;
        uint32_t m_hasHit;

        __forceinline ClosestFromPointWrapper(const hkVector4f& point, QUERY& query, const hkSimdFloat32& initDistSq)
            : m_query(&query), m_hasHit(0)
        {
            m_point = point;
            m_bestDistanceSquared = initDistSq;
        }
    };

    template <class TREE, class STACK_INST, class WRAPPER>
    static void unary(const TREE& tree, STACK_INST& stack, WRAPPER& wrapper);

    template <class TREE, class WRAPPER>
    static __forceinline void unary(const TREE& tree, WRAPPER& wrapper)
    {
        STACK<STACK_SIZE, typename TREE::NodeHandle> stack;
        unary(tree, stack, wrapper);
    }

    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(
        const TREE& tree,
        const hkVector4f& point,
        QUERY& query,
        const hkSimdFloat32& initialDistanceSquared);
};

// src: PC_PDB_2019 0x141f3eab0
template <>
template <>
hkSimdFloat32 hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest<
    hkcdStaticTree::DefaultTreeStorage6,
    WrappedClosestPointQuery<hkcdStaticTree::DefaultTreeStorage6> >(
    const hkcdStaticTree::DefaultTreeStorage6& tree,
    const hkVector4f& point,
    WrappedClosestPointQuery<hkcdStaticTree::DefaultTreeStorage6>& query,
    const hkSimdFloat32& initialDistanceSquared)
{
    ClosestFromPointWrapper<WrappedClosestPointQuery<hkcdStaticTree::DefaultTreeStorage6> > masterQuery(point, query, initialDistanceSquared);
    unary(tree, masterQuery);
    return masterQuery.m_bestDistanceSquared;
}
}   // namespace ns_hkcdTreeQueries_closest_hkcdStaticTree_DefaultTreeStorage6

// @f4 0x141f3ec30
namespace ns_hkcdStaticTree_Tree_convertFromDynamicTree_DefaultTree48Storage {
extern "C" const hkVector4 g_vectorfConstants_33_m128_f32_0;

namespace hkcdDynamicTree {

struct DynamicStorage32 {
    struct Node {
        hkAabb m_bounds;
        int m_parent;
        int m_left;
        int m_rightOrData;
    };

    DynamicStorage32() {
        m_nodes.clearAndDeallocate();
        m_firstFree = 0;
    }

    hkArray<Node> m_nodes;
    int m_firstFree;
};

template <typename Storage>
class Tree : public Storage {
public:
    Tree() {
        m_path = 0;
        m_root = 0;
        m_numLeaves = 0;
    }

    template <typename Destination>
    void copyTo(Destination& destination) const;

    int m_numLeaves;
    int m_path;
    int m_root;
};

class DefaultTree48Storage : public Tree<DynamicStorage32> {};

} // namespace hkcdDynamicTree

namespace hkcdStaticTree {

struct Codec3Axis {
    static void pack(const hkAabb& domain, const hkAabb& bounds, Codec3Axis& node);
    static void unpack(const hkAabb& domain, const Codec3Axis& node, hkAabb& bounds);

    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

class DynamicStorage6 {
public:
    hkArray<Codec3Axis> m_nodes;
    hkAabb m_domain;
};

template <typename Storage>
class Tree : public Storage {
public:
    template <typename DynamicTree>
    void convertFromDynamicTree(const DynamicTree& source);
};

// src: known decorated symbol
template <typename Storage>
template <typename DynamicTree>
void Tree<Storage>::convertFromDynamicTree(const DynamicTree& source) {
    this->m_nodes.clear();
    this->m_domain.m_min = g_vectorfConstants_33_m128_f32_0;
    this->m_domain.m_max.template setNeg<4>(this->m_domain.m_min);
    if (source.m_numLeaves == 0) {
        return;
    }

    DynamicTree ordered;
    source.copyTo(ordered);
    const int nodeCount = 2 * ordered.m_numLeaves - 1;
    hkArray<hkAabb> domains(nodeCount + 1);
    // The root is node one; entry zero is its uncompressed parent domain.
    domains[0] = ordered.m_nodes[1].m_bounds;
    this->m_nodes.setSize(nodeCount);
    this->m_domain = domains[0];

    Codec3Axis* packedNodes = this->m_nodes.begin();
    const typename DynamicTree::Node* orderedNodes = ordered.m_nodes.begin();
    for (int index = 0; index < nodeCount; ++index) {
        const typename DynamicTree::Node& node = orderedNodes[index + 1];
        const hkAabb bounds = node.m_bounds;
        const hkAabb& parentDomain = domains[node.m_parent];
        const int data = node.m_rightOrData;
        Codec3Axis& packed = packedNodes[index];
        Codec3Axis::pack(parentDomain, bounds, packed);
        // Child nodes are encoded relative to the bounds the decoder will see.
        Codec3Axis::unpack(parentDomain, packed, domains[index + 1]);

        if (node.m_left != 0) {
            const int offset = (data - index - 1) >> 1;
            packedNodes[index].m_hiData = static_cast<hkUint8>((offset >> 16) | 0x80);
            packedNodes[index].m_loData = static_cast<hkUint16>(offset);
        } else {
            packedNodes[index].m_hiData = static_cast<hkUint8>((data >> 16) & 0x7f);
            packedNodes[index].m_loData = static_cast<hkUint16>(data);
        }
    }
}

template void Tree<DynamicStorage6>::convertFromDynamicTree(const hkcdDynamicTree::DefaultTree48Storage& source);

} // namespace hkcdStaticTree
}   // namespace ns_hkcdStaticTree_Tree_convertFromDynamicTree_DefaultTree48Storage

// @f4 0x141f3eef0
namespace ns_hkcdDynamicTree_Tree_copyTo_DefaultTree48Storage {
namespace hkcdDynamicTree
{

struct AnisotropicMetric;

struct CodecRawUint
{
    struct Node
    {
        hkAabb m_aabb;
        hkUint32 m_parent;
        hkUint32 m_children[2];

        hkUint32 getNextFree() const
        {
            // Free nodes use the first word of the bounds as a free-list link.
            hkUint32 next;
            memcpy(&next, &m_aabb.m_min, sizeof(next));
            return next;
        }
    };
};

struct DynamicStorage32;
class DefaultTree48Storage;

template <int Options, typename Metric, typename Codec>
struct DynamicStorage
{
    typedef typename Codec::Node Node;

    hkResult reserveNodes(int count);

    void clearStorage()
    {
        m_nodes.clearAndDeallocate();
        m_firstFree = 0;
    }

    hkUint32 allocNode()
    {
        if (!m_firstFree) {
            reserveNodes(1);
        }
        const hkUint32 node = m_firstFree;
        m_firstFree = m_nodes[node].getNextFree();
        return node;
    }

    const Node& getNode(hkUint32 node) const { return m_nodes.begin()[node]; }
    Node& getNode(hkUint32 node) { return m_nodes.begin()[node]; }

    hkArray<Node> m_nodes;
    hkUint32 m_firstFree;
};

struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint>
{};

template <typename Storage>
class Tree : public Storage
{
public:
    void clear()
    {
        this->clearStorage();
        m_path = 0;
        m_root = 0;
        m_numLeaves = 0;
    }

    template <typename Destination>
    void copyTo(Destination& destination) const;

    int m_numLeaves;
    hkUint32 m_path;
    hkUint32 m_root;
};

class DefaultTree48Storage : public Tree<DynamicStorage<0, AnisotropicMetric, CodecRawUint>>
{};

// src: REASONED 0x141f3eef0
template <typename Storage>
template <typename Destination>
void Tree<Storage>::copyTo(Destination& destination) const
{
    destination.clear();
    destination.reserveNodes(2 * m_numLeaves);

    if (m_root) {
        hkArray<hkUint32> parents;
        parents.setSize(this->m_nodes.getSize(), 0);

        hkUint32 current = m_root;
        hkInplaceArray<hkUint32, 64> pending;
        pending.pushBack(0);
        int childSlot = 0;

        do {
            const typename Storage::Node& source = this->getNode(current);
            const hkUint32 parent = parents[current];
            const hkAabb bounds = source.m_aabb;
            const hkUint32 copied = destination.allocNode();
            typename Destination::Node& node = destination.getNode(copied);
            node.m_parent = parent;
            node.m_aabb = bounds;

            if (parent) {
                destination.getNode(parent).m_children[childSlot] = copied;
            } else {
                destination.m_root = copied;
            }

            const hkUint32 left = source.m_children[0];
            const hkUint32 right = source.m_children[1];
            if (left) {
                parents[left] = copied;
                parents[right] = copied;
                pending.pushBack(right);
                current = left;
                childSlot = 0;
            } else {
                node.m_children[0] = source.m_children[0];
                node.m_children[1] = right;
                current = pending.back();
                pending.popBack();
                childSlot = 1;
            }
        } while (current);
    }

    destination.m_numLeaves = m_numLeaves;
    destination.m_path = m_path;
}

template void Tree<DynamicStorage32>::copyTo(DefaultTree48Storage&) const;

} // namespace hkcdDynamicTree
}   // namespace ns_hkcdDynamicTree_Tree_copyTo_DefaultTree48Storage

// @f4 0x141f42270
namespace ns_hkLocalArray_ctor_DefaultTreeStorage6 {
// class key unknown (no RTTI)
struct hkcdSlotPairStorage6 {
    unsigned char data[0x60];
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x141f42270
template <>
hkLocalArray<hkcdSlotPairStorage6>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hkcdSlotPairStorage6>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_ctor_DefaultTreeStorage6

// @f4 0x141f42420
namespace ns_hkLocalArray_dtor_DefaultTreeStorage6 {
extern "C" void* (__stdcall* imp_TlsGetValue)(unsigned long dwTlsIndex);   // TlsGetValue import
extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(imp_TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
template <class T>
inline void hkDeallocateStack(T* p, int n) {
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * static_cast<int>(sizeof(T)) + 127) & ~127);
}
template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator> {
public:
    ~hkLocalArray();
    T* m_localMemory;        // 10
    int m_initialCapacity;   // 18
};
namespace hkcdStaticTree { class DefaultTreeStorage6; }
struct hkcdTreeQueriesStacks { struct Dynamic; };
template <class S, int N, int M>
struct hkcdTreeQueries {
    template <class A, class B> struct SlotPair { uint8_t data[0x60]; };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::SlotPair<hkcdStaticTree::DefaultTreeStorage6, hkcdStaticTree::DefaultTreeStorage6> TQSlotPair;

// src: PC_PDB_2019 0x141f42420
template <>
hkLocalArray<TQSlotPair>::~hkLocalArray() {
    if (m_localMemory == this->m_data)
        this->m_size = 0;
    hkDeallocateStack(m_localMemory, m_initialCapacity);
}
}   // namespace ns_hkLocalArray_dtor_DefaultTreeStorage6
