// Functions of Havok/physics/physics/dynamics/simulation/multithreaded/hknpSolverTask in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1418ff020
namespace ns_hkArrayBase_hknpIdxRange_reserve {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot_1418ff020
{
    uint32_t value;
};

struct HashTable_1418ff020
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418ff020* hkArrayBase_hknpIdxRange_reserve(HashTable_1418ff020* table, HashSlot_1418ff020* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)slot, key, (HashTable_1418f6390*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hknpIdxRange_reserve

// @f4 0x1418ff070
namespace ns_hkArrayBase_hknpSolverSchedulerTask_reserve {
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
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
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
class hknpSolverSchedulerTask { public: uint64_t m_data[6]; };

// src: PC_PDB_2019 0x1418ff070
template <>
hkResult hkArrayBase<hknpSolverSchedulerTask>::_reserve(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        return hkArrayUtil::_reserve(alloc, this, cc, sizeof(hknpSolverSchedulerTask));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_hknpSolverSchedulerTask_reserve

// @f4 0x1418ff0c0
namespace ns_hkArrayBase_setSize_hknpSolverTask {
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
    // src: PC_PDB_2019 0x1418ff0c0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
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

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
};

typedef hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> TaskId;

template void hkArrayBase<TaskId>::_setSize(hkMemoryAllocator& alloc, int n, TaskId const& fill);
}   // namespace ns_hkArrayBase_setSize_hknpSolverTask

// @f4 0x1418ff150
namespace ns_hkArrayBase_hknpIdxRange_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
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
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418ff150
template <>
void hkArrayBase<Elem>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hknpIdxRange_setSize

// @f4 0x1418ff1e0
namespace ns_hkArrayBase_hknpSolverSchedulerTask_clear {
struct Element {
    virtual void unk00(int flags);
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct ElementArray {
    Element* data;
    uint32_t size;
    uint32_t capacity;
};

void hkArrayBase_hknpSolverSchedulerTask_clear(ElementArray* array)
{
    Element* items = array->data;
    for (int index = (int)array->size - 1; index >= 0; --index) {
        items[index].unk00(0);
    }
    array->size = 0;
}
}   // namespace ns_hkArrayBase_hknpSolverSchedulerTask_clear

// @f4 0x1418ff250
namespace ns_hkArray_hknpIdxRange_hkContainerHeapAllocator_clearAndDeallocate {
struct hknpIdxRange {
    uint32_t m_a;
    uint32_t m_b;
};

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator {
    struct Allocator : hkMemoryAllocator {
        virtual void* blockAlloc(int numBytes);
    };

    static hkMemoryAllocator& get(const void*);
};

extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*) {
    return hkContainerHeapAllocator_s_alloc;
}

template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1418ff250
template <>
void hkArray<hknpIdxRange, hkContainerHeapAllocator>::clearAndDeallocate() {
    static const int CAPACITY_MASK = 0x3FFFFFFF;
    static const int DONT_DEALLOCATE_FLAG = static_cast<int>(0x80000000);

    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        hkContainerHeapAllocator::get(this).bufFree(
            m_data,
            (m_capacityAndFlags & CAPACITY_MASK) * static_cast<int>(sizeof(hknpIdxRange)));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_hknpIdxRange_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418ff2b0
namespace ns_hkArray_clearAndDeallocate_hknpSolverTask {
// src: PC_PDB_2019 0x1418ff2b0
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

namespace hknpSolver
{
	struct SolverTaskB
	{
		virtual ~SolverTaskB();

		char m_pad[40];
	};
}

template <typename T, typename A>
class hkArrayOutB
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOutB();
};

// src: PC_PDB_2019 0x1418ff2b0
template <typename T, typename A>
hkArrayOutB<T, A>::~hkArrayOutB()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArrayOutB<hknpSolver::SolverTaskB, hkContainerHeapAllocator>::~hkArrayOutB();
}   // namespace ns_hkArray_clearAndDeallocate_hknpSolverTask

// @f4 0x1418ff3d0
namespace ns_hkArray_hknpSolverSchedulerTask_hkContainerHeapAllocator_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1418ff3d0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[48];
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

// src: PC_PDB_2019 0x1418ff3d0
template <>
hkResult hkArray<Elem, Alloc_1418ff3d0>::reserve(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(Alloc_1418ff3d0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArray_hknpSolverSchedulerTask_hkContainerHeapAllocator_reserve

// @f4 0x1418ff460
namespace ns_hkArray_setSize_int_hkHandle_u_short_65535_hkTaskGraph_TaskIdDiscriminant {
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

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    TYPE m_value;
};

class hkTaskGraph
{
public:
    struct TaskIdDiscriminant;
};

typedef hkHandle<unsigned short, 65535, hkTaskGraph::TaskIdDiscriminant> TaskId;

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
    // src: PC_PDB_2019 0x1418ff460
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<TaskId, hkContainerHeapAllocator>::setSize(int n, TaskId const& fill);
}   // namespace ns_hkArray_setSize_int_hkHandle_u_short_65535_hkTaskGraph_TaskIdDiscriminant

// @f4 0x1418ff500
namespace ns_hkArray_hknpIdxRange_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator;
extern char hkContainerHeapAllocator_s_alloc[];   // hkContainerHeapAllocator::s_alloc
struct hkResult {
    hkResult() {}
    int m_enum;
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqCapacity, int sizeElem);
};
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc); }
};
struct hknpIdxRange {
    int m_start;
    int m_numElements;
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void reserve(int n) {
        const int capacity = this->getCapacity();
        if (capacity < n) {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(Allocator::get(), this, newSize, sizeof(T));
        }
    }
    void setSize(int size);
};

// src: PC_PDB_2019 0x1418ff500
template <>
void hkArray<hknpIdxRange, hkContainerHeapAllocator>::setSize(int size) {
    reserve(size);
    m_size = size;
}
}   // namespace ns_hkArray_hknpIdxRange_hkContainerHeapAllocator_setSize

// @f4 0x1418ff560
namespace ns_hknpGrid_hknpIdxRange_setSize {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

struct hkResult
{
    hkResult(int result) : m_result(result) {}
    int m_result;
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& allocator, void* array, int capacity, int elementSize);
};

template <class T>
class hkArrayBase
{
protected:
    enum { CAPACITY_MASK = 0x3fffffff };
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size)
    {
        const int capacity = m_capacityAndFlags & CAPACITY_MASK;
        if (capacity < size)
        {
            const int doubledCapacity = capacity * 2;
            hkArrayUtil::_reserve(Allocator::get(), this, size < doubledCapacity ? doubledCapacity : size, sizeof(T));
        }
        m_size = size;
    }

    int getSize() const { return m_size; }
    T& operator[](int index) { return m_data[index]; }
};

struct hknpIdxRange
{
    int m_start;
    int m_count;

    void clear()
    {
        m_start = -1;
        m_count = 0;
    }
};

template <class T>
class hknpGrid
{
public:
    void setSize(int size);

private:
    hkArray<T, hkContainerHeapAllocator> m_entries;
};

// src: PC_PDB_2019 0x1418ff560
template <>
void hknpGrid<hknpIdxRange>::setSize(int size)
{
    m_entries.setSize(size);
    for (int index = 0; index < m_entries.getSize(); ++index)
        m_entries[index].clear();
}
}   // namespace ns_hknpGrid_hknpIdxRange_setSize
