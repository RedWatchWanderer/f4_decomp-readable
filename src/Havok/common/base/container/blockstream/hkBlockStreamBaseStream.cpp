// Functions of Havok/common/base/container/blockstream/hkBlockStreamBaseStream in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>
#include <atomic>
#include "hkPlanarPrelude.h"

// @f4 0x14175e040
namespace ns_hkBlockStreamBase_Stream_popBack {
extern void hkThreadLocalBlockStreamAllocator_blockFree(uint64_t, uint64_t);

int64_t hkBlockStreamBase_Stream_popBack(int64_t argument1,uint64_t argument2)
{
  int64_t value1;

  value1 = *(int64_t *)
           (*(int64_t *)(argument1 + 0x20) + -0x10 + (int64_t)*(int *)(argument1 + 0x28) * 8);
  hkThreadLocalBlockStreamAllocator_blockFree((uint64_t)(argument2), (uint64_t)(*(uint64_t *)
                         (*(int64_t *)(argument1 + 0x20) + -8 +
                         (int64_t)*(int *)(argument1 + 0x28) * 8)));
  *(uint64_t *)(value1 + 8) = 0;
  *(int *)(argument1 + 0x28) = *(int *)(argument1 + 0x28) + -1;
  return value1;
}
}   // namespace ns_hkBlockStreamBase_Stream_popBack

// @f4 0x14175e090
namespace ns_hkBlockStreamBase_Stream_freeBlockWithIndex {
extern void hkThreadLocalBlockStreamAllocator_blockFree(uint64_t, uint64_t);

void hkBlockStreamBase_Stream_freeBlockWithIndex(int64_t argument1,uint64_t argument2,uint64_t argument3,int argument4)
{
  *(uint64_t *)(*(int64_t *)(argument1 + 0x20) + (int64_t)argument4 * 8) = 0;
  *(uint8_t *)(argument1 + 0x18) = 1;
  hkThreadLocalBlockStreamAllocator_blockFree((uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace ns_hkBlockStreamBase_Stream_freeBlockWithIndex

// @f4 0x14175e0c0
namespace ns_hkArrayUtil_construct_hkBlockStreamBase_Block {
struct hkBlockStreamBase
{
    struct Block;
};

namespace hkTrait
{
    template <bool b> struct TraitBool {};
}

template <class T> struct TraitValue { enum { value = 0 }; };
template <> struct TraitValue<hkBlockStreamBase::Block*> { enum { value = 1 }; };

struct hkArrayUtil
{
    template <class T>
    static void construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>);
};

template <class T>
void hkArrayUtil::construct(T* t, int n, hkTrait::TraitBool<TraitValue<T>::value>)
{
}

// src: PC_PDB_2019 0x14175e0c0
template void hkArrayUtil::construct<hkBlockStreamBase::Block*>(hkBlockStreamBase::Block** t, int n, hkTrait::TraitBool<true>);
}   // namespace ns_hkArrayUtil_construct_hkBlockStreamBase_Block

// @f4 0x14175e0d0
namespace ns_hkArrayUtil_constructWithArray_hkBlockStreamBase_Block {
void hkArrayUtil_constructWithArray_hkBlockStreamBase_Block(uint64_t *argument1,int argument2,int64_t argument3)
{
  uint64_t *value1;
  int64_t value2;

  value2 = (int64_t)argument2;
  if (0 < argument2) {
    value1 = argument1;
    do {
      *value1 = *(uint64_t *)((argument3 - (int64_t)argument1) + (int64_t)value1);
      value2 = value2 + -1;
      value1 = value1 + 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkBlockStreamBase_Block

// @f4 0x14175e100
namespace ns_hkArrayUtil_constructWithCopy_hkBlockStreamBase_Block {
// src: PC_PDB_2019 0x14175e100
// hkArrayUtil::constructWithCopy<hkBlockStreamBase::Block*>
// Copies one element value into each of the n slots.

namespace hkTrait
{

template <int N>
struct TraitBool
{
};

}   // namespace hkTrait

class hkBlockStreamBase
{
public:
	struct Block
	{
	};
};

struct hkArrayUtil
{
	template <class T>
	static void constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>);
};

template <class T>
void hkArrayUtil::constructWithCopy(T* t, int n, T const& tcopy, hkTrait::TraitBool<1>)
{
	for (int i = 0; i < n; ++i)
	{
		t[i] = tcopy;
	}
}

template void hkArrayUtil::constructWithCopy<hkBlockStreamBase::Block*>(hkBlockStreamBase::Block** t, int n, hkBlockStreamBase::Block* const& tcopy, hkTrait::TraitBool<1>);
}   // namespace ns_hkArrayUtil_constructWithCopy_hkBlockStreamBase_Block

// @f4 0x14175e130
namespace ns_hkArrayBase_hkBlockStreamBase_Block_operator_index_hkBlockStreamBaseStream {
struct PointerArray {
    void** data;
};

void** hkArrayBase_hkBlockStreamBase_Block_operator_index_hkBlockStreamBaseStream(const PointerArray* array, int index)
{
    return array->data + index;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Block_operator_index_hkBlockStreamBaseStream

// @f4 0x14175e140
namespace ns_hkArrayBase_hkBlockStreamBase_Block_operator_index_hkBlockStreamBaseStream_2 {
struct PointerArray {
    void** data;
};

void** hkArrayBase_hkBlockStreamBase_Block_operator_index_hkBlockStreamBaseStream_2(const PointerArray* array, int index)
{
    return array->data + index;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Block_operator_index_hkBlockStreamBaseStream_2

// @f4 0x14175e150
namespace ns_hkPadSpu_hkBlockStreamAllocator_operator_cast_hkBlockStreamAllocator {
// src: PC_PDB_2019 0x14175e150  hkPadSpu<hkBlockStreamAllocator*>::operator hkBlockStreamAllocator*
struct hkPadSpu
{
    void* ptr;                // 0x00
    void* hkPadSpu_hkBlockStreamAllocator_operator_cast_hkBlockStreamAllocator() const;
};

void* hkPadSpu::hkPadSpu_hkBlockStreamAllocator_operator_cast_hkBlockStreamAllocator() const
{
    return ptr;
}
}   // namespace ns_hkPadSpu_hkBlockStreamAllocator_operator_cast_hkBlockStreamAllocator

// @f4 0x14175e160
namespace ns_hkArrayBase_hkBlockStreamBase_Block_insertAt {
// src: PC_PDB_2019 0x14175e160
// hkArrayBase<hkBlockStreamBase::Block*>::_insertAt
// Inserts count elements at the given index through the splice path.

class hkMemoryAllocator
{
};

class hkBlockStreamBase
{
public:
	struct Block
	{
	};
};

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
	void _spliceInto(hkMemoryAllocator& alloc, int i, int front, T const* t, int count);
};

template <class T>
void hkArrayBase<T>::_insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count)
{
	_spliceInto(alloc, i, 0, t, count);
}

template void hkArrayBase<hkBlockStreamBase::Block*>::_insertAt(hkMemoryAllocator& alloc, int i, hkBlockStreamBase::Block* const* t, int count);
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Block_insertAt

// @f4 0x14175e180
namespace ns_hkArrayBase_hkBlockStreamBase_Block_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hkBlockStreamBase { struct Block; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x14175e180
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hkBlockStreamBase::Block*>::_pushBack(hkMemoryAllocator& alloc, hkBlockStreamBase::Block* const& t);
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Block_pushBack

// @f4 0x14175e1d0
namespace ns_hkArrayBase_hkBlockStreamBase_Block_reserve {
struct HashSlot_14175e1d0
{
    uint32_t value;
};

struct HashTable_14175e1d0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_14175e1d0* slot, void* key, HashTable_14175e1d0* table, int capacity, int mode);

HashSlot_14175e1d0* hkArrayBase_hkBlockStreamBase_Block_reserve(HashTable_14175e1d0* table, HashSlot_14175e1d0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Block_reserve

// @f4 0x14175e220
namespace ns_hkArrayBase_hkBlockStreamBase_Block_spliceInto {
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

namespace hkMemUtil
{
    void memMove(void* dst, const void* src, int nbytes);
}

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

    template<typename T>
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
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

    // Replaces numdel elements at index with numtoinsert elements copied from p (POD).
    // src: PC_PDB_2019 0x14175e220
    void _spliceInto(hkMemoryAllocator& alloc, int index, int numdel, const T* p, int numtoinsert)
    {
        int newsize = m_size - numdel + numtoinsert;
        int numToMove = m_size - index - numdel;
        if (newsize > getCapacity())
        {
            _reserve(alloc, newsize);
        }
        hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index + numdel, numToMove * static_cast<int>(sizeof(T)));
        hkArrayUtil::copy<T>(m_data + index, p, numtoinsert);
        m_size = newsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkBlockStreamBase {
struct Block;
}

template void hkArrayBase<hkBlockStreamBase::Block*>::_spliceInto(hkMemoryAllocator& alloc, int index, int numdel, hkBlockStreamBase::Block* const* p, int numtoinsert);
}   // namespace ns_hkArrayBase_hkBlockStreamBase_Block_spliceInto

// @f4 0x14175e350
namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_insertAt {
// src: PC_PDB_2019 0x14175e350
// hkArray<hkBlockStreamBase::Block*, hkContainerHeapAllocator>::insertAt
// Inserts count elements at the given index through the array base's splice path.

class hkMemoryAllocator
{
};

struct hkContainerHeapAllocator
{
};

struct hkContainerTempAllocator
{
};

class hkBlockStreamBase
{
public:
	struct Block
	{
	};
};

// The engine's allocator instances.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T>
class hkArrayBase
{
public:
	void _insertAt(hkMemoryAllocator& alloc, int i, T const* t, int count);
};

template <class T, class ALLOC>
class hkArray : public hkArrayBase<T>
{
public:
	void insertAt(int i, T const* t, int count);
};

template <class T, class ALLOC>
void hkArray<T, ALLOC>::insertAt(int i, T const* t, int count)
{
	_insertAt(hkContainerHeapAllocator_s_alloc, i, t, count);
}

template void hkArray<hkBlockStreamBase::Block*, hkContainerHeapAllocator>::insertAt(int i, hkBlockStreamBase::Block* const* t, int count);
}   // namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_insertAt

// @f4 0x14175e3c0
namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_pushBack {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_pushBack

// @f4 0x14175e490
namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_reserve {
struct HashSlot_14175e1d0;
struct HashTable_14175e1d0;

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
void hkArrayUtil_reserve(HashSlot_14175e1d0*,void*,HashTable_14175e1d0*,int,int);

HashSlot* hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_reserve(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_14175e1d0*)slot, &hkContainerHeapAllocator_s_alloc, (HashTable_14175e1d0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArray_hkBlockStreamBase_Block_hkContainerHeapAllocator_reserve
