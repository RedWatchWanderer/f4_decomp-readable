// Functions of Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>

// @f4 0x141f2e4a0
namespace ns_hkcdPlanarSolid_optimizeStorage {
// Havok: rebuilds the node storage of a planar solid without the free nodes and remaps every node id.

// src: Havok (class name)
struct hkResult {
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;  // src: Havok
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
    // src: PC_PDB_2019 0x1414d7140
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elementSize);
    // src: PC_PDB_2019 0x1414d7200
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
    // src: PC_PDB_2019 0x1414d72a0
    static void _reduce(hkMemoryAllocator& alloc, void* array, int elementSize, char* inplaceMem, int requestedCapacity);
};

// src: Havok (class name)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    enum {
        CAPACITY_MASK = 0x3FFFFFFF,         // src: Havok
        DONT_DEALLOCATE_FLAG = 0x80000000   // src: Havok
    };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    ~hkArray() { _clearAndDeallocate(Allocator::get()); }

    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T& operator[](int i) { return m_data[i]; }

    hkResult reserve(int n)
    {
        const int capacity = getCapacity();
        if (capacity < n) {
            const int cap2 = 2 * capacity;
            const int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, newSize, int(sizeof(T)));
        }
        return hkResult(0);
    }

    void setSize(int n, const T& fill)
    {
        reserve(n);
        T* dst = m_data + m_size;
        const int numToAssign = n - m_size;
        for (int i = 0; i < numToAssign; ++i) {
            dst[i] = fill;
        }
        m_size = n;
    }

    void pushBack(const T& t)
    {
        if (m_size == getCapacity()) {
            hkArrayUtil::_reserveMore(Allocator::get(), this, int(sizeof(T)));
        }
        new (m_data + m_size) T(t);
        m_size++;
    }

    void optimizeCapacity(int numFreeElemsLeft)
    {
        const int totalSize = numFreeElemsLeft + m_size;
        if (totalSize < getCapacity()) {
            hkArrayUtil::_reduce(Allocator::get(), this, int(sizeof(T)), 0, totalSize);
        }
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
            alloc.bufFree(m_data, getCapacity() * int(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    hkHandle() {}
    explicit hkHandle(TYPE i) : m_value(i) {}

    TYPE value() const { return m_value; }
    bool isValid() const { return m_value != INVALID_VALUE; }
    static hkHandle invalid() { return hkHandle(INVALID_VALUE); }

    TYPE m_value;  // src: Havok
};

// src: Havok (class name)
class hkcdPlanarSolid {
public:
    // src: PC_PDB_2019 (class name)
    struct NodeIdDiscriminant;
    typedef hkHandle<uint32_t, 0xFFFFFFFF, NodeIdDiscriminant> NodeId;

    enum {
        NODE_TYPE_FREE = 0xF   // src: reasoned name
    };
    // src: Havok (class name)
    struct Node {
        NodeId m_parent;       // src: reasoned name
        NodeId m_left;         // src: Havok
        NodeId m_right;        // src: Havok
        uint32_t unk0C;
        uint32_t unk10;
        uint32_t unk14;
        uint32_t m_typeAndFlags;  // src: reasoned name
    };

    // src: Havok (class name)
    struct NodeStorage {
        // src: PC_PDB_2019 0x141f34750
        void swapStorage(hkArray<Node>& nodes);
        // src: PC_PDB_2019 0x141f33890
        void compact();

        virtual ~NodeStorage();

        uint64_t unk08;
        hkArray<Node> m_storage;  // src: reasoned name
        NodeId m_firstFree;       // src: reasoned name
    };

    void optimizeStorage();

    virtual ~hkcdPlanarSolid();

    uint64_t unk08;
    uint64_t unk10;
    NodeStorage* m_nodes;  // src: Havok
    uint64_t unk20;
    NodeId m_rootNodeId;   // src: Havok
};

void hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_swap(hkArray<hkcdPlanarSolid::Node>* array, hkArray<hkcdPlanarSolid::Node>* other);

inline void hkcdPlanarSolid::NodeStorage::swapStorage(hkArray<Node>& nodes)
{
    hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_swap(&m_storage, &nodes);
    m_firstFree = NodeId::invalid();
}

inline void hkcdPlanarSolid::NodeStorage::compact()
{
    m_storage.optimizeCapacity(0);
    m_firstFree = NodeId::invalid();
}

// src: PC_PDB_2019 0x141f2e4a0
void hkcdPlanarSolid::optimizeStorage()
{
    const int numNodes = m_nodes->m_storage.getSize();
    hkArray<Node> newNodes;
    newNodes.reserve(numNodes);
    hkArray<NodeId> remapTable;
    remapTable.setSize(numNodes, NodeId::invalid());

    // Copy the allocated nodes and remember where each one went.
    for (int ni = 0, k = 0; ni < numNodes; ni++) {
        const Node& node = m_nodes->m_storage[ni];
        if (node.m_typeAndFlags != NODE_TYPE_FREE) {
            newNodes.pushBack(node);
            remapTable[ni] = NodeId(k++);
        }
    }

    // Remap the node links.
    for (int i = 0; i < newNodes.getSize(); i++) {
        Node& node = newNodes[i];
        if (node.m_left.isValid()) {
            node.m_left = remapTable[node.m_left.value()];
        }
        if (node.m_right.isValid()) {
            node.m_right = remapTable[node.m_right.value()];
        }
        if (node.m_parent.isValid()) {
            node.m_parent = remapTable[node.m_parent.value()];
        }
    }
    if (m_rootNodeId.isValid()) {
        m_rootNodeId = remapTable[m_rootNodeId.value()];
    }

    m_nodes->swapStorage(newNodes);
    m_nodes->compact();
}
}   // namespace ns_hkcdPlanarSolid_optimizeStorage

// @f4 0x141f31780
namespace ns_hkArrayUtil_constructWithCopy_hkcdPlanarSolid {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);

    template <class T>
    T* _bufAlloc(int& reqNumInOut) {
        int n = reqNumInOut * static_cast<int>(sizeof(T));
        void* p = bufAlloc(n);
        reqNumInOut = n / static_cast<int>(sizeof(T));
        return static_cast<T*>(p);
    }
};

struct hkContainerHeapAllocator {
    struct Allocator : public hkMemoryAllocator {};

    static hkMemoryAllocator& get();
};

// hkContainerHeapAllocator::s_alloc (RTTI: hkContainerHeapAllocator::Allocator).
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get() { return hkContainerHeapAllocator_s_alloc; }

namespace hkcdPlanarGeometryPrimitives {
struct PlaneIdDiscriminant {};
} // namespace hkcdPlanarGeometryPrimitives

template <class T, T INVALID, class Discriminant>
struct hkHandle {
    T m_value;
};

namespace hkTrait {
template <int V>
struct TraitBool {};
} // namespace hkTrait

template <class T, class Allocator>
class hkArray {
public:
    enum {
        DONT_DEALLOCATE_FLAG = 0x80000000,
    };

    hkArray(const hkArray& a) : m_data(nullptr), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {
        int capacity = a.m_size;
        const int n = capacity;
        T* p = n ? Allocator::get()._bufAlloc<T>(capacity) : nullptr;
        m_data = p;
        m_size = n;
        m_capacityAndFlags = capacity ? capacity : DONT_DEALLOCATE_FLAG;
        copy(p, a.m_data, n);
    }

    static void copy(T* dst, const T* src, int n) {
        for (int i = 0; i < n; ++i) {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkArrayUtil {
public:
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy, hkTrait::TraitBool<0>);
};

typedef hkHandle<unsigned int, 268435455, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;
typedef hkArray<PlaneId, hkContainerHeapAllocator> PlaneIdArray;

// src: PC_PDB_2019 0x141f31780
template <>
void hkArrayUtil::constructWithCopy<PlaneIdArray>(PlaneIdArray* t, int n, const PlaneIdArray& tcopy,
                                                  hkTrait::TraitBool<0>) {
    for (int i = 0; i < n; ++i) {
        new (t + i) PlaneIdArray(tcopy);
    }
}
}   // namespace ns_hkArrayUtil_constructWithCopy_hkcdPlanarSolid
