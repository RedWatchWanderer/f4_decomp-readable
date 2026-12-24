// Functions of Havok/geometry/collide/datastructures/planar/solid/hkcdPlanarSolid in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include <algorithm>
#include <intrin.h>

// @f4 0x141f318a0
namespace ns_hkArrayUtil_destruct_hkcdPlanarSolid {
// src: PC_PDB_2019 0x141f318a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct CellLike
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141f318a0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<CellLike>(CellLike* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkcdPlanarSolid

// @f4 0x141f31970
namespace ns_hkAlgorithm_intersectionOfSortedLists_hkcdPlanarSolid {
template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    bool operator<(const hkHandle& other) const { return m_value < other.m_value; }
    bool operator==(const hkHandle& other) const { return m_value == other.m_value; }
    void operator=(const hkHandle& other) { m_value = other.m_value; }

    TYPE m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkHandle<unsigned int, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

namespace hkAlgorithm
{
    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    template<typename T>
    class eq
    {
    public:
        bool operator()(const T& a, const T& b) { return a == b; }
    };

    // Writes the elements present in both sorted lists to elementsAB; returns their number.
    // (The overload with hkAlgorithm::less / eq comparators, inlined.)
    // src: PC_PDB_2019 0x141f31970
    template<typename T>
    int intersectionOfSortedLists(const T* __restrict elementsA, int numElementsA, const T* __restrict elementsB, int numElementsB,
                                  T* __restrict elementsAB)
    {
        less<T> cmpLess;
        eq<T> cmpEq;
        int numAB = 0;
        int a = 0;
        int b = 0;
        while (a < numElementsA && b < numElementsB)
        {
            const T& eA = elementsA[a];
            const T& eB = elementsB[b];
            if (cmpLess(eA, eB))
            {
                a++;
            }
            else if (cmpEq(eA, eB))
            {
                elementsAB[numAB++] = eA;
                a++;
                b++;
            }
            else
            {
                b++;
            }
        }
        return numAB;
    }

    template int intersectionOfSortedLists<PlaneId>(const PlaneId* __restrict elementsA, int numElementsA, const PlaneId* __restrict elementsB,
                                                    int numElementsB, PlaneId* __restrict elementsAB);
}
}   // namespace ns_hkAlgorithm_intersectionOfSortedLists_hkcdPlanarSolid

// @f4 0x141f319f0
namespace ns_hkAlgorithm_intersectionOfSortedLists_hkcdPlanarSolid_2 {
template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    bool operator<(const hkHandle& other) const { return m_value < other.m_value; }
    bool operator==(const hkHandle& other) const { return m_value == other.m_value; }
    void operator=(const hkHandle& other) { m_value = other.m_value; }

    TYPE m_value;
};

namespace hkcdPlanarGeometryPrimitives
{
    struct PlaneIdDiscriminant;
}

typedef hkHandle<unsigned int, 0x0FFFFFFF, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant> PlaneId;

namespace hkAlgorithm
{
    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    template<typename T>
    class eq
    {
    public:
        bool operator()(const T& a, const T& b) { return a == b; }
    };

    // Writes the elements present in both sorted lists to elementsAB; returns their number.
    // src: PC_PDB_2019 0x141f319f0
    template<typename T, typename L, typename E>
    int intersectionOfSortedLists(const T* __restrict elementsA, int numElementsA, const T* __restrict elementsB, int numElementsB,
                                  T* __restrict elementsAB, L cmpLess, E cmpEq)
    {
        int numAB = 0;
        int a = 0;
        int b = 0;
        while (a < numElementsA && b < numElementsB)
        {
            const T& eA = elementsA[a];
            const T& eB = elementsB[b];
            if (cmpLess(eA, eB))
            {
                a++;
            }
            else if (cmpEq(eA, eB))
            {
                elementsAB[numAB++] = eA;
                a++;
                b++;
            }
            else
            {
                b++;
            }
        }
        return numAB;
    }

    template int intersectionOfSortedLists<PlaneId, less<PlaneId>, eq<PlaneId> >(const PlaneId* __restrict elementsA, int numElementsA,
        const PlaneId* __restrict elementsB, int numElementsB, PlaneId* __restrict elementsAB, less<PlaneId> cmpLess, eq<PlaneId> cmpEq);
}
}   // namespace ns_hkAlgorithm_intersectionOfSortedLists_hkcdPlanarSolid_2

// @f4 0x141f31af0
namespace ns_hkAlgorithm_quickSort_hkcdPlanarSolid {
// src: PC_PDB_2019 0x141f31af0
// hkAlgorithm::quickSort<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkAlgorithm::less<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>>
// Sorts the array with the given comparison.

namespace hkAlgorithm
{

template <class T>
class less
{
};

template <class T, class LESS>
void quickSortRecursive(T* pArr, int iLeft, int iRight, LESS cmpLess);

template <class T, class LESS>
void quickSort(T* pArr, int iSize, LESS cmpLess)
{
	if (iSize > 1)
	{
		quickSortRecursive(pArr, 0, iSize - 1, cmpLess);
	}
}

}   // namespace hkAlgorithm

class hkcdPlanarGeometryPolygonCollection
{
public:
	struct PolygonIdDiscriminant
	{
	};
};

template <typename T, int N, class D>
struct hkHandle
{
};

template void hkAlgorithm::quickSort<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>, hkAlgorithm::less<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>>>(hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>* pArr, int iSize, hkAlgorithm::less<hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant>> cmpLess);
}   // namespace ns_hkAlgorithm_quickSort_hkcdPlanarSolid

// @f4 0x141f31b30
namespace ns_hkAlgorithm_quickSortRecursive_hkcdPlanarSolid {
template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    bool operator<(const hkHandle& other) const { return m_value < other.m_value; }

    TYPE m_value;
};

class hkcdPlanarGeometryPolygonCollection
{
public:
    struct PolygonIdDiscriminant;
};

namespace hkAlgorithm
{
    template<typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }

    template<typename T>
    class less
    {
    public:
        bool operator()(const T& a, const T& b) { return a < b; }
    };

    // Sorts pArr[d..h] (inclusive): partition around the middle element, recurse left, loop right.
    // src: PC_PDB_2019 0x141f31b30
    template<typename T, typename L>
    void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
    {
        int i;
        int j;
        T str;
    begin:
        i = d;
        j = h;
        str = pArr[(d + h) >> 1];
        do
        {
            while (cmpLess(pArr[i], str))
            {
                i++;
            }
            while (cmpLess(str, pArr[j]))
            {
                j--;
            }
            if (j >= i)
            {
                if (j != i)
                {
                    swap(pArr[j], pArr[i]);
                }
                j--;
                i++;
            }
        } while (i <= j);

        if (d < j)
        {
            quickSortRecursive(pArr, d, j, cmpLess);
        }
        if (i < h)
        {
            d = i;
            goto begin;
        }
    }

    typedef hkHandle<unsigned int, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> PolygonId;
    template void quickSortRecursive<PolygonId, less<PolygonId> >(PolygonId* pArr, int d, int h, less<PolygonId> cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkcdPlanarSolid

// @f4 0x141f31c00
namespace ns_hkAlgorithm_quickSortRecursive_hkcdPlanarSolid_2 {
// src: PC_PDB_2019 0x141f31c00

class hkBool {
    char m_bool;
public:
    __forceinline hkBool() {}
    __forceinline hkBool(bool b) : m_bool(static_cast<char>(b)) {}
    __forceinline operator bool() const { return m_bool != 0; }
};

template <typename TYPE, uint32_t INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    TYPE m_value;
    __forceinline hkHandle() {}
    __forceinline hkHandle& operator=(hkHandle other) {
        m_value = other.m_value;
        return *this;
    }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
};

struct hkcdPlanarGeometryPolygonCollection { struct PolygonIdDiscriminant {}; };
namespace hkcdBspImpl { struct MatPoly { uint32_t m_matId; hkHandle<uint32_t, 0, hkcdPlanarGeometryPolygonCollection::PolygonIdDiscriminant> m_polyId; }; }
typedef unsigned int (*CmpFn)(const hkcdBspImpl::MatPoly&, const hkcdBspImpl::MatPoly&);

namespace hkAlgorithm {

template <typename T>
class less {
public:
    __forceinline int operator()(const T& a, const T& b) const {
        return (a < b);
    }
};

template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess);

template <>
void quickSortRecursive<hkcdBspImpl::MatPoly, CmpFn>(hkcdBspImpl::MatPoly* pArr, int d, int h, CmpFn cmpLess) {
    int i, j;
    __declspec(align(16)) hkcdBspImpl::MatPoly str;

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) {
            j++;
        }
        while (cmpLess(str, pArr[i])) {
            i--;
        }
        if (i >= j) {
            if (i != j) {
                hkcdBspImpl::MatPoly zal;
                zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}

} // namespace hkAlgorithm
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkcdPlanarSolid_2

// @f4 0x141f34100
namespace ns_hkArray_pushBack_hkcdPlanarSolid {
// src: PC_PDB_2019 0x141f34100
class hkMemoryAllocator;
struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkcdPlanarGeometryPrimitives { public: struct PlaneIdDiscriminant; };

template<class Value, Value Invalid, class Domain>
struct hkHandle
{
    Value m_value;
};
struct hkContainerHeapAllocator;
struct hkContainerTempAllocator;

template<class T>
class hkArrayBase
{
protected:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

public:
    void _pushBack(hkMemoryAllocator& allocator, const T& item);
};

template<class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& item);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template<>
void hkArray<hkHandle<unsigned int, 268435455u, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>, hkContainerHeapAllocator>::pushBack(const hkHandle<unsigned int, 268435455u, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>& item)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkHandle<unsigned int, 268435455u, hkcdPlanarGeometryPrimitives::PlaneIdDiscriminant>));
    }
    std::copy_n(&item, 1, m_data + m_size);
    ++m_size;
}
}   // namespace ns_hkArray_pushBack_hkcdPlanarSolid

// @f4 0x141f34150
namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator { public: virtual ~hkMemoryAllocator(); };
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkArrayUtil {
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* arr, int elemSize);
};

struct hkContainerHeapAllocator {};

struct hkcdPlanarSolid {
    struct Node {
        static void* operator new(size_t, void* p) { return p; }
        static void operator delete(void*, void*) {}
        Node(const Node& o)
            : m_parent(o.m_parent), m_left(o.m_left), m_right(o.m_right), m_nextFreeNodeId(o.m_nextFreeNodeId),
              m_planeId(o.m_planeId), m_data(o.m_data), m_typeAndFlags(o.m_typeAndFlags) {}
        uint32_t m_parent;
        uint32_t m_left;
        uint32_t m_right;
        uint32_t m_nextFreeNodeId;
        uint32_t m_planeId;
        uint32_t m_data;
        uint32_t m_typeAndFlags;
    };
};

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename A>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
};

// src: PC_PDB_2019 0x141f34150
template <>
void hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::pushBack(const hkcdPlanarSolid::Node& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkcdPlanarSolid::Node));
    new (m_data + m_size) hkcdPlanarSolid::Node(e);
    m_size++;
}
}   // namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_pushBack

// @f4 0x141f34360
namespace ns_hkArray_reserve_hkcdPlanarSolid {
struct HashSlot_141f32fa0;
struct HashTable_141f32fa0;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_141f32fa0*,void*,HashTable_141f32fa0*,int,int);

HashSlot* hkArray_reserve_hkcdPlanarSolid(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f32fa0*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable_141f32fa0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hkcdPlanarSolid

// @f4 0x141f343c0
namespace ns_hkArray_reserve_hkcdPlanarSolid_2 {
struct HashSlot_141f32fa0;
struct HashTable_141f32fa0;
struct HashSlot_1414e1450;
struct HashTable_1414e1450;

struct HashSlot_141f343c0
{
    uint32_t value;
};

struct HashTable_141f343c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_141f32fa0*, void*, HashTable_141f32fa0*, int, int);

HashSlot_141f343c0* hkArray_reserve_hkcdPlanarSolid_2(HashTable_141f343c0* table, HashSlot_141f343c0* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(reinterpret_cast<HashSlot_141f32fa0*>((HashSlot_1414e1450*)slot), &hkContainerHeapAllocator_s_alloc, reinterpret_cast<HashTable_141f32fa0*>((HashTable_1414e1450*)table), capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_reserve_hkcdPlanarSolid_2

// @f4 0x141f34420
namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f34420 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[20];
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
    hkResult reserve(int n);
};

// src: PC_PDB_2019 0x141f34420
template <>
hkResult hkArray<Elem, Alloc_141f34420>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_141f34420::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hkcdBspImpl_Job_hkContainerHeapAllocator_reserve

// @f4 0x141f34480
namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_reserve {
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
    hkResult reserve(int size);
    hkResult reserveImpl(int n) {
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
class hkcdPlanarSolid { public: struct Node { uint32_t m_data[7]; }; };

// src: PC_PDB_2019 0x141f34480
template <>
hkResult hkArray<hkcdPlanarSolid::Node, hkContainerHeapAllocator>::reserve(int size) {
    return reserveImpl(size);
}
}   // namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_reserve

// @f4 0x141f344e0
namespace ns_hkArray_reserveExactly_hkcdPlanarSolid {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hkContainerHeapAllocator;

enum hkResultEnum
{
    HK_SUCCESS
};

struct hkResult
{
    hkResult(hkResultEnum result) : m_enum(result) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    hkResult reserveExactly(int size);
};

class hkcdPlanarSolid { public: struct ArraySlot; };

template <class Element>
struct hkFreeListArrayElement;

// src: PC_PDB_2019 0x141f344e0
template <>
hkResult hkArray<hkFreeListArrayElement<hkcdPlanarSolid::ArraySlot>, hkContainerHeapAllocator>::reserveExactly(int size)
{
    const int capacityMask = 0x3fffffff;
    const int elementSize = 8;
    if ((m_capacityAndFlags & capacityMask) < size)
        return hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, size, elementSize);
    return HK_SUCCESS;
}
}   // namespace ns_hkArray_reserveExactly_hkcdPlanarSolid

// @f4 0x141f34530
namespace ns_hkRefPtr_hkcdPlanarSolid_NodeStorage_setAndDontIncrementRefCount {
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();

    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x141f34530
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkcdPlanarSolid_NodeStorage_setAndDontIncrementRefCount

// @f4 0x141f345f0
namespace ns_hkArray_setSize_hkcdPlanarSolid {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
    hkResult(hkResultEnum value) : m_enum(value) {}
    hkResultEnum m_enum;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

namespace hkcdPlanarSolid
{
struct NodeIdDiscriminant
{
};
}

template <class T, unsigned int INVALID_VALUE, class DISCRIMINANT>
struct hkHandle
{
    unsigned int m_value;
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void setSize(int size, const Element& fill);
};

// src: PC_PDB_2019 0x141f345f0
template <>
void hkArray<hkHandle<unsigned int, 0xffffffff, hkcdPlanarSolid::NodeIdDiscriminant>, hkContainerHeapAllocator>::setSize(
    int size, const hkHandle<unsigned int, 0xffffffff, hkcdPlanarSolid::NodeIdDiscriminant>& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity,
                              sizeof(hkHandle<unsigned int, 0xffffffff, hkcdPlanarSolid::NodeIdDiscriminant>));
    }
    int count = size - m_size;
    hkHandle<unsigned int, 0xffffffff, hkcdPlanarSolid::NodeIdDiscriminant>* dest = m_data + m_size;
    for (int i = 0; i < count; ++i)
    {
        dest[i] = fill;
    }
    m_size = size;
}
}   // namespace ns_hkArray_setSize_hkcdPlanarSolid

// @f4 0x141f34690
namespace ns_hkArray_hkcdBspImpl_MatPoly_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f34690 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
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

// src: PC_PDB_2019 0x141f34690
template <>
void hkArray<Elem, Alloc_141f34690>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f34690::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hkcdBspImpl_MatPoly_hkContainerHeapAllocator_setSize

// @f4 0x141f346f0
namespace ns_hkArray_swap_hkcdPlanarSolid {
void hkArray_swap_hkcdPlanarSolid(uint64_t *argument1,uint64_t *argument2)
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
}   // namespace ns_hkArray_swap_hkcdPlanarSolid

// @f4 0x141f34720
namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_swap {
void hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_swap(uint64_t *argument1,uint64_t *argument2)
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
}   // namespace ns_hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_swap

// @f4 0x141f34750
namespace ns_hkcdPlanarSolid_NodeStorage_swapStorage {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
    uint8_t pad11[0xf];
    unsigned int m20; // +0x20
};

void hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_swap(void*);

void hkcdPlanarSolid_NodeStorage_swapStorage(Object* apArg1)
{
    hkArray_hkcdPlanarSolid_Node_hkContainerHeapAllocator_swap(&apArg1->m10);
    apArg1->m20 = 0xffffffff;
}
}   // namespace ns_hkcdPlanarSolid_NodeStorage_swapStorage
