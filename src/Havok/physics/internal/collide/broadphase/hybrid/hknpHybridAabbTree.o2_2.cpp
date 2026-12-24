// Functions of Havok/physics/internal/collide/broadphase/hybrid/hknpHybridAabbTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>

// @f4 0x14191a7d0
namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_quickSortAabbs {
// addr: 0x1418fb330
// src: reasoned name

struct SubTask
{
};

struct Less
{
};

extern "C" void hkAlgorithm_quickSortRecursive_hkAabb16_hkAlgorithm_less_hkAabb16(SubTask* arr, int low, int high, Less comp);

void hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_quickSortAabbs(SubTask* arr, int size)
{
    Less comp = {};
    if (size > 1)
        hkAlgorithm_quickSortRecursive_hkAabb16_hkAlgorithm_less_hkAabb16(arr, 0, size - 1, comp);
}
}   // namespace ns_hknpHybridAabbTree_unsigned_int_unsigned_int_hkAabb16_quickSortAabbs

// @f4 0x14191a7f0
namespace ns_hknpHybridAabbTree_NodeManager_removeAt {
struct IntArray {
    int32_t* data;
    uint32_t unk08;
    uint32_t unk0c;
};

struct IntArrayOwner {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray* array, uint32_t allocatorTag);

void hknpHybridAabbTree_NodeManager_removeAt(IntArrayOwner* owner, int32_t value)
{
    IntArray* array = (IntArray*)&owner->unk10;

    if (array->unk08 == (array->unk0c & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    array->data[(int64_t)(int32_t)array->unk08] = value;
    array->unk08++;
}
}   // namespace ns_hknpHybridAabbTree_NodeManager_removeAt

// @f4 0x14191a840
namespace ns_hknpHybridAabbTree_NodeManager_reserve {
// Havok: grows the node pool of a hybrid AABB tree and queues the new node indices as free.

// src: Havok (class name)
struct hkResult {
    hkResult(int result) : m_enum(result) {}

    int m_enum;
};

// src: Havok (class name)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok (class name)
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok (class name)
class hkArrayUtil {
public:
    // src: PC_PDB_2019 (symbol name)
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF  // src: Havok
    };

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            const int doubled = capacity * 2;
            hkArrayUtil::_reserve(Allocator::get(), this, n < doubled ? doubled : n, sizeof(T));
        }
    }

    void setSize(int n)
    {
        reserve(n);
        m_size = n;
    }

    void pushBackUnchecked(const T& value)
    {
        m_data[m_size] = value;
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
struct hkAabb16 {
    uint16_t m_min[3];  // src: Havok
    uint16_t m_key;     // src: Havok
    uint16_t m_max[3];  // src: Havok
    uint16_t m_key1;    // src: Havok
};

// src: Havok (class name)
template <class KeyType, class IndexType, class AabbType>
class hknpHybridAabbTree {
public:
    // src: Havok (class name)
    struct Node {
        AabbType m_aabb;         // src: reasoned name
        IndexType m_children[2];  // src: reasoned name
        IndexType m_parent;      // src: reasoned name
        KeyType m_key;           // src: reasoned name
    };

    // src: Havok (class name)
    class NodeManager {
    public:
        void reserve(unsigned int numNodes);

        hkArray<Node> m_nodes;     // src: reasoned name
        hkArray<int> m_freeNodes;  // src: reasoned name
    };
};

// src: PC_PDB_2019 0x14191a840
template <class KeyType, class IndexType, class AabbType>
void hknpHybridAabbTree<KeyType, IndexType, AabbType>::NodeManager::reserve(unsigned int numNodes)
{
    const int oldSize = m_nodes.getSize();
    if (oldSize < int(numNodes)) {
        m_nodes.setSize(numNodes);
        m_freeNodes.reserve(numNodes);
        for (int i = int(numNodes) - 1; i >= oldSize; i--) {
            m_freeNodes.pushBackUnchecked(i);
        }
    }
}

template void hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager::reserve(unsigned int);
}   // namespace ns_hknpHybridAabbTree_NodeManager_reserve

// @f4 0x14191a900
namespace ns_hknpHybridAabbTree_NodeManager_reserveFreeListBy {
struct hkAabb16;

template <class T0, class T1, class T2>
struct hknpHybridAabbTree {
    struct NodeManager {
        char m_space[8];
        unsigned int m_base;
        char m_space2[0xc];
        unsigned int m_field18;
        void reserve(unsigned int);
        void reserveFreeListBy(unsigned int count);
    };
};

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::NodeManager Manager;

void Manager::reserveFreeListBy(unsigned int count) {
    unsigned int current = m_field18;
    if (current >= count)
        return;
    unsigned int delta = m_base - current + count;
    reserve(delta);
}
}   // namespace ns_hknpHybridAabbTree_NodeManager_reserveFreeListBy

// @f4 0x14191a920
namespace ns_hkAabb16_set {
// hkAabb16_set: copy one aligned 16-byte SSE vector from src to dst.
void hkAabb16_set(__m128* dst, const __m128* src) {
    *dst = *src;
}
}   // namespace ns_hkAabb16_set

// @f4 0x14191a930
namespace ns_hkArray_setSize_hknpHybridAabbTree {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_14191a930 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[512];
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

// src: PC_PDB_2019 0x14191a930
template <>
void hkArray<Elem, Alloc_14191a930>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14191a930::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_setSize_hknpHybridAabbTree

// @f4 0x14191a990
namespace ns_hkArray_setSize_hknpHybridAabbTree_2 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_14191a990 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[32];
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

// src: PC_PDB_2019 0x14191a990
template <>
void hkArray<Elem, Alloc_14191a990>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14191a990::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_setSize_hknpHybridAabbTree_2

// @f4 0x14191a9f0
namespace ns_hkArray_setSize_hknpHybridAabbTree_3 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_14191a9f0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[16];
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

// src: PC_PDB_2019 0x14191a9f0
template <>
void hkArray<Elem, Alloc_14191a9f0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_14191a9f0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_setSize_hknpHybridAabbTree_3
