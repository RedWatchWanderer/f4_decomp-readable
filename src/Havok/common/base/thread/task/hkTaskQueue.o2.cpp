// Functions of Havok/common/base/thread/task/hkTaskQueue in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x141764040
namespace ns_hkArray_clearAndDeallocate_hkTaskQueue {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };
template <typename T, typename Allocator>
class hkArray {
public:
    void clearAndDeallocate();
    void clear() {
        T* p = m_data;
        for (int i = m_size - 1; i >= 0; --i)
            p[i].~T();
        m_size = 0;
    }
    void releaseMemory() {
        if ((m_capacityAndFlags & 0x80000000) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
struct hkTaskQueue { struct GraphInfo {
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
    }; };
template <typename T> struct hkFreeListArrayElement { T m_element; };

// src: PC_PDB_2019 0x141764040
template <>
void hkArray<hkFreeListArrayElement<hkTaskQueue::GraphInfo>, hkContainerHeapAllocator>::clearAndDeallocate() {
    clear();
    releaseMemory();
}
}   // namespace ns_hkArray_clearAndDeallocate_hkTaskQueue

// @f4 0x1417640a0
namespace ns_hkArray_clearAndDeallocate_hkTaskQueue_2 {
// src: PC_PDB_2019 0x1417640a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkContainerTempAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

class Unnamed;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1417640a0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

// src: PC_PDB_2019 0x1417640a0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * 2);
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}

template void hkArray<Unnamed, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkTaskQueue_2

// @f4 0x141764100
namespace ns_hkArray_clearAndDeallocate_hkTaskQueue_3 {
// src: PC_PDB_2019 0x140060630 (twin 0x141764100)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkTaskQueue_3

// @f4 0x141764160
namespace ns_hkArray_clearAndDeallocate_hkTaskQueue_4 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141764160)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[3];
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    ~hkArray() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hkTaskQueue_4

// @f4 0x1417641c0
namespace ns_hkMinHeap_downHeap {
// Havok 2014.1 hkTaskQueue.h
class hkTaskQueue
{
	public:
		typedef hkUint8 Multiplicity;
		struct GraphIdDiscriminant {};
		typedef hkHandle<hkUint8, 0xFF, GraphIdDiscriminant> GraphId;

		struct PrioritizedTask
		{
			__forceinline hkBool32 operator<( const PrioritizedTask& other ) const
			{
				return ( this->m_priorityAndTaskId < other.m_priorityAndTaskId );
			}

			hkUint32 m_priorityAndTaskId;
			GraphId m_graphId;
			Multiplicity m_reaminingMultiplicity;
		};
};

// Havok 2014.1 hkMinHeap.h
template <typename T>
struct hkMinHeapDefaultOperations
{
	public:
		__forceinline static hkBool32 lessThan( const T& a, const T& b ) { return ( a < b ); }
		__forceinline static void swap( T& a, T& b ) { hkMath::swap( a, b ); }
};

template <typename T, typename OPS = hkMinHeapDefaultOperations<T> >
class hkMinHeap
{
	public:
		int downHeap( int i );

	protected:
		int _getSmallerChild( int i ) const;

		hkArray<T> m_contents;
};

// Havok 2014.1 hkMinHeap.inl
// src: PC_PDB_2019 0x1417641c0
template <>
int hkMinHeap<hkTaskQueue::PrioritizedTask>::downHeap( int i )
{
	int currentIndex = i;
	int heapSize = m_contents.getSize();

	int swapIndex = _getSmallerChild( currentIndex );

	while ( swapIndex < heapSize && hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>::lessThan( m_contents[swapIndex], m_contents[currentIndex] ) )
	{
		hkMinHeapDefaultOperations<hkTaskQueue::PrioritizedTask>::swap( m_contents[currentIndex], m_contents[swapIndex] );

		currentIndex = swapIndex;
		swapIndex = _getSmallerChild( currentIndex );
	}

	return currentIndex;
}
}   // namespace ns_hkMinHeap_downHeap

// @f4 0x1417643c0
namespace ns_hkFreeListArray_grow_hkTaskQueue {
// Havok: free-list array of task-queue graph records; grow() enlarges the storage and threads the new slots onto the free list.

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

    void reserveExactly(int n)
    {
        if (getCapacity() < n) {
            hkArrayUtil::_reserve(Allocator::get(), this, n, int(sizeof(T)));
        }
    }

    void expandByUnchecked(int n) { m_size += n; }

    T& operator[](int i) { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok (class name)
template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle {
    explicit hkHandle(int value) : m_value(static_cast<TYPE>(value)) {}
    TYPE value() const { return m_value; }

    TYPE m_value;  // src: Havok
};

// src: Havok (class name)
class hkTaskQueue {
public:
    // src: Havok (nested type name)
    struct GraphIdDiscriminant {
    };

    // src: Havok (nested type name)
    struct GraphInfo {
        GraphInfo() {}

        // src: Havok (nested type name)
        struct FreeListArrayOperations {
            static void setEmpty(GraphInfo& info, uint32_t next)
            {
                info.unk00 = next;
                info.unk4C = 1;
            }
        };

        uint32_t unk00;
        uint32_t unk04;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint32_t unk48;
        uint8_t unk4C;
        uint8_t unk4D;
        uint16_t unk4E;
        uint64_t unk50;
    };
};

// src: Havok (class name)
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
class hkFreeListArray {
public:
    void grow(int growth);

    hkArray<ELEMENT> m_elements;  // src: Havok
    int m_firstFree;              // src: Havok
};

// src: PC_PDB_2019 0x1417643c0
template <typename ELEMENT, typename INDEX, int GROWTH, typename OPERATIONS>
void hkFreeListArray<ELEMENT, INDEX, GROWTH, OPERATIONS>::grow(int growth)
{
    const int oldCapacity = m_elements.getSize();
    int newCapacity = oldCapacity ? oldCapacity * 2 : 1;
    if (oldCapacity + growth > newCapacity) {
        newCapacity = oldCapacity + growth;
    }
    const int numAdded = newCapacity - oldCapacity;
    m_elements.reserveExactly(newCapacity);
    m_elements.expandByUnchecked(numAdded);

    // Link the new slots into the free list, the last one onto the old head.
    const int lastIndex = newCapacity - 1;
    for (int i = oldCapacity; i <= lastIndex; ++i) {
        ELEMENT* element = &m_elements[INDEX(i).value()];
        const int next = (i < lastIndex) ? i + 1 : m_firstFree;
        new (element) ELEMENT();
        OPERATIONS::setEmpty(*element, next);
    }
    m_firstFree = oldCapacity;
}

template void hkFreeListArray<hkTaskQueue::GraphInfo, hkHandle<uint8_t, 0xFF, hkTaskQueue::GraphIdDiscriminant>, 8,
                              hkTaskQueue::GraphInfo::FreeListArrayOperations>::grow(int);
}   // namespace ns_hkFreeListArray_grow_hkTaskQueue

// @f4 0x1417644f0
namespace ns_hkTaskQueue_EmptyTask_process {
class hkTaskQueue
{
public:
    class EmptyTask
    {
    public:
        virtual void process();
    };
};

// src: PC_PDB_2019 0x1417644f0
void hkTaskQueue::EmptyTask::process()
{
}
}   // namespace ns_hkTaskQueue_EmptyTask_process

// @f4 0x141764500
namespace ns_hkArray_hkTaskQueue_PrioritizedTask_hkContainerHeapAllocator_pushBack {
struct PtrArray;

struct EntryArray {
    uint64_t* items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern uint8_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,PtrArray*,int32_t);

void hkArray_hkTaskQueue_PrioritizedTask_hkContainerHeapAllocator_pushBack(EntryArray* array, const uint64_t* value)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (PtrArray*)array, 8);

    uint64_t* slot = &array->items[array->size];
    if (slot != 0)
        *slot = *value;
    ++array->size;
}
}   // namespace ns_hkArray_hkTaskQueue_PrioritizedTask_hkContainerHeapAllocator_pushBack

// @f4 0x141764560
namespace ns_hkFreeListArray_release_hkHandle_u_char_255_hkTaskQueue_GraphIdDiscriminant {
struct hkTaskQueue_GraphInfo
{
    int32_t firstFree;
    uint8_t pad04[0x48];
    uint8_t flag;
    uint8_t pad4d[3];
};

struct hkHandle
{
    uint8_t value;
};

struct hkFreeListArray
{
    hkTaskQueue_GraphInfo* elements;
    uint8_t pad08[8];
    int32_t firstFree;
};

extern "C" void hkTaskScheduler_dtor(hkTaskQueue_GraphInfo* element);

// src: PC_PDB_2019 0x141764560
void release(hkFreeListArray* owner, hkHandle index)
{
    uint64_t offset = (uint64_t)index.value * 0x58;
    hkTaskQueue_GraphInfo* element = (hkTaskQueue_GraphInfo*)((uint8_t*)owner->elements + offset);
    hkTaskScheduler_dtor(element);
    element->firstFree = (&owner->firstFree)[0];
    (&element->flag)[0] = 1;
    owner->firstFree = (&index.value)[0];
}
}   // namespace ns_hkFreeListArray_release_hkHandle_u_char_255_hkTaskQueue_GraphIdDiscriminant

// @f4 0x1417645a0
namespace ns_hkMinHeap_removeEntry {
struct Element {
    uint32_t key;
    uint8_t flag4;
    uint8_t flag5;
    uint8_t unk06;
    uint8_t unk07;
};

struct Object {
    Element* elements;
    uint32_t count;
};

void hkMinHeap_upHeap(Object* array, int index);
void hkMinHeap_downHeap(Object* array, int index);

void hkMinHeap_removeEntry(Object* array, int index)
{
    int lastIndex = (int)(array->count - 1);
    if (index == lastIndex) {
        array->count = lastIndex;
        return;
    }
    Element* last = &array->elements[lastIndex];
    Element* slot = &array->elements[index];
    uint32_t lastKey = last->key;
    uint32_t moveUp = lastKey < slot->key;
    slot->key = lastKey;
    slot->flag4 = last->flag4;
    slot->flag5 = last->flag5;
    array->count--;
    if (moveUp)
        return hkMinHeap_upHeap(array, index);
    return hkMinHeap_downHeap(array, index);
}
}   // namespace ns_hkMinHeap_removeEntry

// @f4 0x141764600
namespace ns_hkArray_reserveExactly_hkTaskQueue {
struct HashSlot;
struct HashTable;

extern uint8_t hkContainerHeapAllocator_s_alloc;

struct Source {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t index;
};

struct Target {
    uint32_t result;
};
void hkArrayUtil_reserve(HashSlot*,void*,HashTable*,int,int);

Target* hkArray_reserveExactly_hkTaskQueue(Source* source, Target* target, int limit)
{
    uint32_t index = source->index;
    if ((int)(index & 0x3fffffff) < limit) {
        hkArrayUtil_reserve((HashSlot*)target, (void*)&hkContainerHeapAllocator_s_alloc, (HashTable*)source, limit, 0x58);
        return target;
    }
    target->result = 0;
    return target;
}
}   // namespace ns_hkArray_reserveExactly_hkTaskQueue

// @f4 0x1417646c0
namespace ns_hkMinHeap_upHeap {
typedef uint8_t hkUint8;
typedef uint32_t hkUint32;

class hkMemoryAllocator;

struct hkContainerHeapAllocator
{
    // hkContainerHeapAllocator::s_alloc
    static hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int elementSize);
};

class hkPlacementNewArg;
inline void* operator new(size_t, hkPlacementNewArg* p) throw() { return p; }
inline void operator delete(void*, hkPlacementNewArg*) throw() {}

template<typename T, typename Allocator>
class hkArray
{
public:
    int getSize() const { return m_size; }
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    void pushBack(const T& e)
    {
        if (m_size == getCapacity())
            hkArrayUtil::_reserveMore(Allocator::hkContainerHeapAllocator_s_alloc, this, sizeof(T));
        ::new (reinterpret_cast<hkPlacementNewArg*>(&m_data[m_size])) T(e);
        m_size++;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkAlgorithm
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }
}

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    void operator=(const hkHandle& other) { m_value = other.m_value; }

    TYPE m_value;
};

class hkTaskQueue
{
public:
    struct GraphIdDiscriminant;
    typedef hkHandle<hkUint8, 255, GraphIdDiscriminant> GraphId;

    struct PrioritizedTask
    {
        bool operator<(const PrioritizedTask& other) const { return m_priorityAndTaskId < other.m_priorityAndTaskId; }

        hkUint32 m_priorityAndTaskId;
        GraphId m_graphId;
        hkUint8 m_reaminingMultiplicity;
    };
};

template<typename T>
struct hkMinHeapDefaultOperations
{
    static bool lessThan(const T& a, const T& b) { return a < b; }
};

template<typename T, typename Operations = hkMinHeapDefaultOperations<T> >
class hkMinHeap
{
public:
    void addEntry(const T& entry);
    int upHeap(int i);
    int downHeap(int i);

protected:
    int _getSmallerChild(int i) const;

public:
    hkArray<T, hkContainerHeapAllocator> m_contents;
};

// Moves the entry at i towards the root while its parent is not smaller; returns its final index.
// src: PC_PDB_2019 0x1417646c0
template<typename T, typename Operations>
int hkMinHeap<T, Operations>::upHeap(int i)
{
    int index = i;
    int parent = (index - 1) >> 1;
    while (parent >= 0 && !Operations::lessThan(m_contents[parent], m_contents[index]))
    {
        hkAlgorithm::swap(m_contents[index], m_contents[parent]);
        index = parent;
        parent = (index - 1) >> 1;
    }
    return index;
}

template int hkMinHeap<hkTaskQueue::PrioritizedTask>::upHeap(int i);
}   // namespace ns_hkMinHeap_upHeap
