// Functions of Havok/common/geometryutilities/misc/hkGeometryUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>

// @f4 0x1418357d0
namespace ns_hkArrayUtil_constructWithArray_hkGeometryUtils_Node_Edge {
template <typename T, typename A>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

struct hkContainerHeapAllocator;

struct hkGeometryUtils {
    struct Node {
        struct Triangle;
        struct Edge {
            Edge(Edge const& other);
            uint32_t m_endpointIndex;
            hkArray<Triangle, hkContainerHeapAllocator> m_triangles;
            hkArray<uint32_t, hkContainerHeapAllocator> m_triangleIndices;
            int m_numIncoming;
            int m_numOutgoing;
            bool m_nonManifold;
            bool m_inconsistentWinding;
            bool m_processed;
        };
    };
};

namespace hkTrait {
template <int V>
struct TraitBool {};
}

struct hkArrayUtil {
    template <typename T>
    static void constructWithArray(T* t, int n, T const* tcopy, hkTrait::TraitBool<0> formal);
};

// src: PC_PDB_2019 0x1418357d0
template <>
void hkArrayUtil::constructWithArray<hkGeometryUtils::Node::Edge>(hkGeometryUtils::Node::Edge* t, int n,
                                                                  hkGeometryUtils::Node::Edge const* tcopy,
                                                                  hkTrait::TraitBool<0> formal)
{
    for (int i = 0; i < n; ++i) {
        ::new (static_cast<void*>(&t[i])) hkGeometryUtils::Node::Edge(tcopy[i]);
    }
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkGeometryUtils_Node_Edge

// @f4 0x141836c40
namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_clearAndDeallocate {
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
    static __forceinline void destruct(T* p, int n) {
        for (int64_t i = n - 1; i >= 0; --i)
            p[i].~T();
    }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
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
namespace hkGeometryUtils {
struct Node {
    struct Triangle { uint64_t a, b, c; };
    struct Edge {
        uint64_t m_key;                                            // 00
        hkArray<Triangle, hkContainerHeapAllocator> m_triangles;   // 08
        hkArray<int, hkContainerHeapAllocator> m_triangleIndices;  // 18
        uint64_t m_unk28, m_unk30;
    };
};
}
typedef hkGeometryUtils::Node::Edge GEdge;

// src: PC_PDB_2019 0x141836c40
template <>
void hkArrayBase<GEdge>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    destruct(m_data, m_size);
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(GEdge));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkGeometryUtils_Node_Edge_clearAndDeallocate
