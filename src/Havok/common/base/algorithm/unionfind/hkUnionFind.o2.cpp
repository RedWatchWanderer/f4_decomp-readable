// Functions of Havok/common/base/algorithm/unionfind/hkUnionFind in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <windows.h>

// @f4 0x1418e4030
namespace ns_hkUnionFind_unionRoots_hkUnionFind {
// addr: 0x1418e4030

template <class T>
class hkArray {
public:
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkUnionFind {
public:
    void hkUnionFind_unionRoots_hkUnionFind(int r1, int r2);
    hkArray<int>& m_parents;
};

// src: reasoned - union-find root merge (parent array stores negative set sizes)
void hkUnionFind::hkUnionFind_unionRoots_hkUnionFind(int r1, int r2) {
    int& n1 = m_parents[r1];
    int s1 = n1;
    if (r1 < r2) {
        n1 += m_parents[r2];
        m_parents[r2] = r1;
    } else {
        m_parents[r2] += s1;
        m_parents[r1] = r2;
    }
}
}   // namespace ns_hkUnionFind_unionRoots_hkUnionFind

// @f4 0x1418e40a0
namespace ns_hkUnionFind_merge {
struct IntArrayHolder {
    int* data;
};

struct IntSource {
    IntArrayHolder* holder;
};

struct IntTarget {
    uint32_t unk00;
    uint32_t unk04;
    int count;
    int unk0c;
};

void hkUnionFind_addEdge(IntTarget* target, int index, int value);

void hkUnionFind_merge(IntTarget* target, IntSource* source)
{
    target->unk0c = 0;
    for (int i = 0; i < target->count; ++i) {
        int value = source->holder->data[i];
        if (value >= 0)
            hkUnionFind_addEdge(target, i, value);
    }
}
}   // namespace ns_hkUnionFind_merge

// @f4 0x1418e4110
namespace ns_hkUnionFind_collapseTree {
template <typename T>
class hkFixedArray
{
public:
    T* begin() { return m_data; }
    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
};

class hkUnionFind
{
public:
    int collapseTree();

    hkFixedArray<int>& m_parents;
    int m_numNodes;
    unsigned int m_isCollapsed;
    int m_numRoots;
    unsigned int m_isAddingEdges;
};

// src: PC_PDB_2019 0x1418e4110
int hkUnionFind::collapseTree()
{
    if (m_isCollapsed)
    {
        return m_numRoots;
    }

    int numRoots = m_numNodes;
    int* p = m_parents.begin();
    int* end = p + numRoots;
    for (; p != end; ++p)
    {
        if (*p >= 0)
        {
            --numRoots;
            while (m_parents[*p] >= 0)
            {
                *p = m_parents[*p];
            }
        }
    }

    m_isCollapsed = 1;
    m_numRoots = numRoots;
    return numRoots;
}
}   // namespace ns_hkUnionFind_collapseTree

// @f4 0x1418e42a0
namespace ns_hkUnionFind_unionRoots_hkUnionFind_2 {
// addr: 0x1418e4030

template <class T>
class hkArray {
public:
    T& operator[](int i) { return m_data[i]; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
class hkUnionFind {
public:
    void hkUnionFind_unionRoots_hkUnionFind_2(int r1, int r2);
    hkArray<int>& m_parents;
};

// src: reasoned - union-find root merge (parent array stores negative set sizes)
void hkUnionFind::hkUnionFind_unionRoots_hkUnionFind_2(int r1, int r2) {
    int& n1 = m_parents[r1];
    int s1 = n1;
    if (r1 < r2) {
        n1 += m_parents[r2];
        m_parents[r2] = r1;
    } else {
        m_parents[r2] += s1;
        m_parents[r1] = r2;
    }
}
}   // namespace ns_hkUnionFind_unionRoots_hkUnionFind_2

// @f4 0x1418e4300
namespace ns_hkArray_int_hkContainerHeapAllocator_trySetSize {
struct HashSlot;
struct HashTable;

struct HashSlot_1418e4300
{
    uint32_t value;
};

struct HashTable_1418e4300
{
    int unk00;
    int unk04;
    uint32_t unk08;
    uint32_t count;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

HashSlot_1418e4300* hkArray_int_hkContainerHeapAllocator_trySetSize(HashTable_1418e4300* table, HashSlot_1418e4300* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        int newCapacity = capacity;
        void* key = &hkContainerHeapAllocator_s_alloc;
        if (capacity < doubled)
            newCapacity = doubled;
        hkArrayUtil_reserve((HashSlot*)slot, key, (HashTable*)table, newCapacity, 4);
        if (slot->value != 0)
            return slot;
    }
    else
    {
        slot->value = 0;
    }
    table->unk08 = capacity;
    return slot;
}
}   // namespace ns_hkArray_int_hkContainerHeapAllocator_trySetSize

// @f4 0x1418e4380
namespace ns_hkArray_int_hkContainerTempAllocator_trySetSize {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum value) : m_enum(value) {}
    bool operator!=(hkResultEnum value) const { return m_enum != value; }

    hkResultEnum m_enum;
};

class hkMemoryAllocator;

// The temporary-allocation allocator (hkContainerTempAllocator's shared instance).
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElements, int sizeOfElement);
};

struct hkContainerTempAllocator
{
    static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; }
};

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkResult trySetSize(int size);

    // Grows the storage (at least doubling it) when it cannot hold the given number of elements.
    hkResult EnsureCapacity(int required)
    {
        int capacity = this->getCapacity();
        if (capacity < required)
        {
            int doubled = capacity * 2;
            int newCapacity = required < doubled ? doubled : required;
            return hkArrayUtil::_reserve(hkContainerTempAllocator::get(), this, newCapacity, sizeof(T));
        }
        return HK_SUCCESS;
    }
};

// src: PC_PDB_2019 0x1418e4380
template <>
hkResult hkArray<int, hkContainerTempAllocator>::trySetSize(int size)
{
    hkResult result = EnsureCapacity(size);
    if (result.m_enum == HK_SUCCESS)
        m_size = size;
    return result;
}
}   // namespace ns_hkArray_int_hkContainerTempAllocator_trySetSize
