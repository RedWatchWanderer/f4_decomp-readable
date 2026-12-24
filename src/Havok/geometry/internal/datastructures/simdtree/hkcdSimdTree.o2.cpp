// Functions of Havok/geometry/internal/datastructures/simdtree/hkcdSimdTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141845180
namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_hkcdSimdTree {
void operator_delete_void(void *object);

extern void *hkcdSimdTreeUtils_Build_IRefit_vftable;

struct UnkObject {
    void *vftable;   // 00
};

// Releases the object when the delete flag is set.
UnkObject *hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_hkcdSimdTree(UnkObject *object, unsigned char flags)
{
    object->vftable = &hkcdSimdTreeUtils_Build_IRefit_vftable;
    if (flags & 1)
        operator_delete_void(object);
    return object;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_hkcdSimdTree

// @f4 0x1418451b0
namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_hkcdSimdTree_2 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkcdSimdTreeUtils_Build_IRefit_vftable[];
void operator_delete_void(Object*, unsigned char);

void* hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_hkcdSimdTree_2(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkcdSimdTreeUtils_Build_IRefit_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_hkcdSimdTree_2

// @f4 0x1418451e0
namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_hkcdSimdTree_3 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkcdSimdTreeUtils_Build_IRefit_vftable[];
void operator_delete_void(Object*, unsigned char);

void* hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_hkcdSimdTree_3(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkcdSimdTreeUtils_Build_IRefit_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_hkcdSimdTree_3

// @f4 0x141845210
namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_hkcdSimdTree_4 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkcdSimdTreeUtils_Build_IRefit_vftable[];
void operator_delete_void(Object*, unsigned char);

void* hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_hkcdSimdTree_4(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkcdSimdTreeUtils_Build_IRefit_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_RefitT_scalar_deleting_dtor_hkcdSimdTree_4

// @f4 0x141845240
namespace ns_hkcdSimdTreeUtils_Build_EmptyRunnable_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkcdSimdTree_IParallelBuild_IRunnable_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdSimdTreeUtils_Build_EmptyRunnable_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkcdSimdTree_IParallelBuild_IRunnable_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_EmptyRunnable_scalar_deleting_dtor

// @f4 0x141845280
namespace ns_hkcdSimdTreeUtils_Build_IRefit_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkcdSimdTreeUtils_Build_IRefit_vftable[];
void operator_delete_void(Object*, unsigned char);

void* hkcdSimdTreeUtils_Build_IRefit_scalar_deleting_dtor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = hkcdSimdTreeUtils_Build_IRefit_vftable;
    if ((apArg2 & 1) != 0)
    {
        operator_delete_void(apArg1, apArg2);
    }
    return apArg1;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_IRefit_scalar_deleting_dtor

// @f4 0x1418452b0
namespace ns_hkcdSimdTree_IParallelBuild_IRunnable_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkcdSimdTree_IParallelBuild_IRunnable_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdSimdTree_IParallelBuild_IRunnable_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkcdSimdTree_IParallelBuild_IRunnable_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkcdSimdTree_IParallelBuild_IRunnable_scalar_deleting_dtor

// @f4 0x1418452f0
namespace ns_hkcdSimdTreeUtils_Build_Task_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkcdSimdTree_IParallelBuild_IRunnable_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkcdSimdTreeUtils_Build_Task_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkcdSimdTree_IParallelBuild_IRunnable_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkcdSimdTreeUtils_Build_Task_scalar_deleting_dtor

// @f4 0x141845330
namespace ns_hkArrayBase_bool_clearAndDeallocate {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Memory/Allocator/hkMemoryAllocator.h
// src: PC_PDB_2019 0x141845330 (void hkArrayBase<bool>::_clearAndDeallocate(class hkMemoryAllocator &))

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut);
    // src: PC_PDB_2019 0x14174c9b0 (hkMemoryAllocator::bufFree)
    virtual void bufFree(void* p, int numBytes);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF), DONT_DEALLOCATE_FLAG = int(0x80000000) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    void clear() { m_size = 0; }
    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <typename T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        const int SIZE_ELEM = sizeof(T);
        int numBytes = getCapacity() * SIZE_ELEM;
        void* dataPtr = m_data;
        alloc.bufFree(dataPtr, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template void hkArrayBase<bool>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_bool_clearAndDeallocate

// @f4 0x141845390
namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_expandBy {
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

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141845390
    T* _expandBy(hkMemoryAllocator& alloc, int n)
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

namespace hkcdDynamicSimdTree {
struct Location
{
    uint32_t unk00;
};
}

template hkcdDynamicSimdTree::Location* hkArrayBase<hkcdDynamicSimdTree::Location>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_expandBy

// @f4 0x141845400
namespace ns_hkArrayBase_hkcdSimdTree_Node_expandBy {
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

    // Appends n uninitialized elements and returns the first (POD).
    // src: PC_PDB_2019 0x141845400
    T* _expandBy(hkMemoryAllocator& alloc, int n)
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

template hkcdSimdTree::Node* hkArrayBase<hkcdSimdTree::Node>::_expandBy(hkMemoryAllocator& alloc, int n);
}   // namespace ns_hkArrayBase_hkcdSimdTree_Node_expandBy

// @f4 0x141845470
namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_expandOne {
struct IntArray_141846f30;

struct IntArray_141845470
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*,IntArray_141846f30*,uint32_t);

int32_t* hkArrayBase_hkcdDynamicSimdTree_Location_expandOne(IntArray_141845470* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (IntArray_141846f30*)array, 4);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_expandOne

// @f4 0x1418454c0
namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_reserve {
struct HashSlot_14184a9c0;
struct HashTable_14184a9c0;

struct HashSlot_1418454c0
{
    uint32_t value;
};

struct HashTable_1418454c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_14184a9c0*,void*,HashTable_14184a9c0*,int,int);

HashSlot_1418454c0* hkArrayBase_hkcdDynamicSimdTree_Location_reserve(HashTable_1418454c0* table, HashSlot_1418454c0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_14184a9c0*)slot, key, (HashTable_14184a9c0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_reserve

// @f4 0x141845510
namespace ns_hkArrayBase_bool_reserve {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem {
    uint8_t unk00[1];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    hkResult _reserve(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141845510
template <>
hkResult hkArrayBase<Elem>::_reserve(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        return hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem)));
    }
    return hkResult(0);
}
}   // namespace ns_hkArrayBase_bool_reserve

// @f4 0x141845560
namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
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
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141845560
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
}   // namespace ns_hkArrayBase_hkcdDynamicSimdTree_Location_setSize

// @f4 0x1418455c0
namespace ns_hkArrayBase_bool_setSize_hkMemoryAllocator_int_bool {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }

    // Allocates room for at least numInOut elements and returns how many fit.
    template <class T>
    T* _bufAlloc(int& numInOut)
    {
        int numBytes = numInOut * int(sizeof(T));
        T* p = static_cast<T*>(bufAlloc(numBytes));
        numInOut = numBytes / int(sizeof(T));
        return p;
    }
};

namespace hkTrait
{
template <bool B>
struct TraitBool
{
    enum
    {
        result = B
    };
};
}

struct hkResult
{
    enum hkResultEnum
    {
        HK_SUCCESS,
        HK_FAILURE
    };

    hkResult(hkResultEnum e) : m_enum(e) {}

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    // Destroys n elements, last first.
    template <class T>
    static __forceinline void destruct(T* ptr, int numElements)
    {
        for (int i = numElements - 1; i >= 0; --i)
            ptr[i].~T();
    }

    // Copy-constructs n plain-data elements from one value.
    template <class T>
    static __forceinline void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }

    // Copies n plain-data elements.
    template <class T>
    static __forceinline void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
            dst[i] = src[i];
    }

    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    void _pushBack(hkMemoryAllocator& alloc, const T& t);
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill);

protected:
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a, hkTrait::TraitBool<true>);

public:

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

template <class T>
__forceinline void hkArrayBase<T>::_pushBack(hkMemoryAllocator& alloc, const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(alloc, this, int(sizeof(T)));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template <class T>
__forceinline void hkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n, const T& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(T)));
    }
    hkArrayUtil::destruct<T>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, n - m_size, fill);
    m_size = n;
}

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void pushBack(const T& t);
    void clearAndDeallocate();
    T* expandBy(int n);
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::pushBack(const T& t)
{
    this->_pushBack(Allocator::get(), t);
}

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    this->_clearAndDeallocate(Allocator::get());
}

template <class T, class Allocator>
__forceinline T* hkArray<T, Allocator>::expandBy(int n)
{
    const int oldSize = this->m_size;
    const int newSize = oldSize + n;
    const int cap = this->getCapacity();
    if (cap < newSize)
    {
        int cap2 = 2 * cap;
        hkArrayUtil::_reserve(Allocator::get(), this, (newSize < cap2) ? cap2 : newSize, int(sizeof(T)));
    }
    this->m_size += n;
    return this->m_data + oldSize;
}

// src: PC_PDB_2019 0x1418455c0
template <>
void hkArrayBase<bool>::_setSize(hkMemoryAllocator& alloc, int n, bool const& fill)
{
    const int cap = getCapacity();
    if (cap < n)
    {
        int cap2 = 2 * cap;
        int newSize = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newSize, int(sizeof(bool)));
    }
    hkArrayUtil::destruct<bool>(m_data + n, m_size - n);
    hkArrayUtil::constructWithCopy<bool>(m_data + m_size, n - m_size, fill);
    m_size = n;
}
}   // namespace ns_hkArrayBase_bool_setSize_hkMemoryAllocator_int_bool

// @f4 0x141845650
namespace ns_hkcdDynamicSimdTree_allocateNodeAndSetParent {
struct hkcdSimdTree
{
	struct Node
	{
		float m_bounds[24];
		unsigned int m_data[4];
	};

	struct NodeArray
	{
		Node* m_data;
		int m_size;
		int m_capacityAndFlags;

		Node& operator[](int i) { return m_data[i]; }
	};

	void* m_pad00;
	NodeArray m_nodes;
};

struct hkcdDynamicSimdTree : public hkcdSimdTree
{
	struct Location
	{
		unsigned int m_node : 30;
		unsigned int m_child : 2;

		bool isValid() const { return m_node != 0; }
	};

	struct ThreadContext
	{
		int* m_data;
		int m_size;
		int m_capacityAndFlags;

		bool isEmpty() const { return m_size == 0; }
		int& operator[](int i) { return m_data[i]; }
		void popBack() { m_size--; }
	};

	unsigned char m_pad18[0x238 - 0x18];
	Location* m_nodesParents;

	int allocateNode(bool threadSafe);
	int allocateNodeAndSetParent(Location parent, ThreadContext* threadContext);
};

// src: PC_PDB_2019 0x141845650
int hkcdDynamicSimdTree::allocateNodeAndSetParent(Location parent, ThreadContext* threadContext)
{
	int node;
	if (threadContext && !threadContext->isEmpty())
	{
		node = (*threadContext)[threadContext->m_size - 1];
		threadContext->popBack();
	}
	else
	{
		node = allocateNode(threadContext != 0);
	}
	m_nodesParents[node] = parent;
	if (parent.isValid())
	{
		m_nodes[parent.m_node].m_data[parent.m_child] = node * 2;
	}
	return node;
}
}   // namespace ns_hkcdDynamicSimdTree_allocateNodeAndSetParent

// @f4 0x14184a960
namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_reserve {
struct HashSlot_14184a9c0;
struct HashTable_14184a9c0;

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
void hkArrayUtil_reserve(HashSlot_14184a9c0*,void*,HashTable_14184a9c0*,int,int);

HashSlot* hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_14184a9c0*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable_14184a9c0*)table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_hkcdDynamicSimdTree_Location_hkContainerHeapAllocator_reserve

// @f4 0x14184a9c0
namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_reserve {
struct HashSlot_14184a9c0
{
    uint32_t value;
};

struct HashTable_14184a9c0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserve(HashSlot_14184a9c0* slot, void* key, HashTable_14184a9c0* table, int capacity, int mode);

HashSlot_14184a9c0* hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_reserve(HashTable_14184a9c0* table, HashSlot_14184a9c0* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, &hkContainerHeapAllocator_s_alloc, table, capacity, 0x70);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_hkcdSimdTree_Node_hkContainerHeapAllocator_reserve

// @f4 0x14184aa20
namespace ns_hkcdSimdTreeUtils_Build_EmptyRunnable_run {
void hkcdSimdTreeUtils_Build_EmptyRunnable_run()
{
}
}   // namespace ns_hkcdSimdTreeUtils_Build_EmptyRunnable_run
