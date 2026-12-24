// Functions of Havok/common/base/memory/allocator/lifo/hkLifoAllocator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x141507190
namespace ns_hkLifoAllocator_slowBlockFree {
// src: PC_PDB_2019 0x141507190

struct hkMemoryAllocator
{
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytesIn) = 0;
    virtual void blockFree(void* p, int numBytesIn) = 0;
};

struct LifoImplementation
{
    uint64_t reserved0;
    uint64_t reserved1;
    uint64_t reserved2;
    uint64_t reserved3;
    uint32_t m_numExternalAllocations; // 0x20
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    LifoImplementation* m_impl;            // 0x08
    const int m_slabSize;                  // 0x10
    void* m_cur;                           // 0x18
    void* m_end;                           // 0x20
    void* m_firstNonLifoEnd;               // 0x28
    void* m_cachedEmptySlab;               // 0x30
    hkMemoryAllocator* m_slabAllocator;    // 0x38
    hkMemoryAllocator* m_largeAllocator;   // 0x40
    hkMemoryAllocator* m_internalAllocator;// 0x48

    void slowBlockFree(void* p, int numBytesIn); // src: PC_PDB_2019 0x141507190
};

void hkLifoAllocator_popNonLifoFrees(hkLifoAllocator* allocator);                       // popNonLifoFrees
void hkLifoAllocator_insertNonLifoFree(hkLifoAllocator* allocator, void* p, int aligned); // insertNonLifoFree

void hkLifoAllocator::slowBlockFree(void* p, int numBytesIn)
{
    if (p == nullptr)
        return;

    if (numBytesIn <= m_slabSize)
    {
        int aligned = (numBytesIn + 15) & 0xfffffff0;
        if (static_cast<char*>(p) + aligned == m_cur)
        {
            m_cur = p;
            hkLifoAllocator_popNonLifoFrees(this);
        }
        else
        {
            hkLifoAllocator_insertNonLifoFree(this, p, aligned);
        }
    }
    else
    {
        --m_impl->m_numExternalAllocations;
        m_largeAllocator->blockFree(p, numBytesIn);
    }
}
}   // namespace ns_hkLifoAllocator_slowBlockFree

// @f4 0x1415071e0
namespace ns_hkLifoAllocator_insertNonLifoFree {
// src: PC_PDB_2019 0x1415071e0

struct hkLifoFreeBlock {
    void* m_start;
    void* m_end;
    int m_slabIndex;
    int m_pad;
};

struct hkLifoImpl {
    hkArrayBase<hkLifoFreeBlock> m_blocks;
    hkArrayBase<void*> m_sortedSlabs;
};

class hkLifoAllocatorAccess : public hkLifoAllocator {
public:
    void hkLifoAllocator_insertNonLifoFree(void* pstart, int nbytes);
};

// src: PC_PDB_2019 0x1415071e0
void hkLifoAllocatorAccess::hkLifoAllocator_insertNonLifoFree(void* pstart, int nbytes)
{
    int slabIndex = -1;
    for (int i = reinterpret_cast<hkLifoImpl*>(m_impl)->m_sortedSlabs.getSize() - 1; i >= 0; --i) {
        uintptr_t delta = (uintptr_t)pstart - (uintptr_t)reinterpret_cast<hkLifoImpl*>(m_impl)->m_sortedSlabs[i];
        if (delta < (uintptr_t)(intptr_t)m_slabSize) {
            slabIndex = i;
            break;
        }
    }

    void* pend = (char*)pstart + nbytes;
    int insertIndex = 0;
    for (int i = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks.getSize() - 1; i >= 0; --i) {
        hkLifoFreeBlock& block = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks[i];
        if (block.m_slabIndex == slabIndex) {
            if (pstart == block.m_end) {
                block.m_end = pend;
                goto updateTail;
            }
            if (pend == block.m_start) {
                block.m_start = pstart;
                goto updateTail;
            }
            if (pstart > block.m_start) {
                insertIndex = i + 1;
                break;
            }
        } else if (block.m_slabIndex < slabIndex) {
            insertIndex = i + 1;
            break;
        }
    }

    {
        hkLifoFreeBlock* newBlock = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks._expandAt(*m_internalAllocator, insertIndex, 1);
        newBlock->m_start = pstart;
        newBlock->m_end = pend;
        newBlock->m_slabIndex = slabIndex;
    }

updateTail:
    if (reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks.getSize() != 0) {
        m_firstNonLifoEnd = reinterpret_cast<hkLifoImpl*>(m_impl)->m_blocks.back().m_end;
    } else {
        m_firstNonLifoEnd = 0;
    }
}
}   // namespace ns_hkLifoAllocator_insertNonLifoFree

// @f4 0x141507530
namespace ns_hkLifoAllocator_scalar_deleting_dtor {
void hkMemoryAllocator_dtor(void*);

void* hkLifoAllocator_scalar_deleting_dtor(void* apArg1)
{
    hkMemoryAllocator_dtor(apArg1);
    return apArg1;
}
}   // namespace ns_hkLifoAllocator_scalar_deleting_dtor

// @f4 0x141507550
namespace ns_hkArrayBase_void_clearAndDeallocate_hkLifoAllocator {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
    virtual void* bufRealloc(void* pold, int oldNumBytes, int& reqNumBytesInOut);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};


// src: PC_PDB_2019 0x141507550
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    void _clearAndDeallocate(hkMemoryAllocator& alloc);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <>
void hkArrayBase<void*>::_clearAndDeallocate(hkMemoryAllocator& alloc) {
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(void*));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_void_clearAndDeallocate_hkLifoAllocator

// @f4 0x1415075b0
namespace ns_hkArrayBase_clearAndDeallocate_hkLifoAllocator {
// src: PC_PDB_2019 0x1415075b0

struct hkMemoryAllocator {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void blockFree(void* p, int32_t numBytes);
};

struct hkArrayBase {
    void* m_data;
    int32_t m_size;
    uint32_t m_capacityAndFlags;
};

void target(hkArrayBase* self, hkMemoryAllocator* alloc) {
    self->m_size = 0;
    if ((self->m_capacityAndFlags & 0x80000000u) == 0) {
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 24u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkLifoAllocator

// @f4 0x141507600
namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_expandAt {
class hkMemoryAllocator;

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

namespace hkMemUtil
{
    void memMove(void* dest, const void* src, int numBytes);
}

namespace hkLifoAllocator
{
    namespace Implementation
    {
        struct NonLifoFree
        {
            void* start;
            void* end;
            int slabIndex;
        };
    }
}

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
public:
    hkLifoAllocator::Implementation::NonLifoFree* _expandAt(hkMemoryAllocator& alloc, int index, int numtoinsert);
};

// src: PC_PDB_2019 0x141507600
template <>
hkLifoAllocator::Implementation::NonLifoFree* hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::_expandAt(hkMemoryAllocator& alloc, int index, int numtoinsert)
{
    typedef hkLifoAllocator::Implementation::NonLifoFree NonLifoFree;
    int oldSize = m_size;
    int newSize = oldSize + numtoinsert;
    int capacity = m_capacityAndFlags & 0x3fffffff;
    int numToMove = oldSize - index;
    if (newSize > capacity && (m_capacityAndFlags & 0x3fffffff) < newSize)
    {
        int doubled = capacity + capacity;
        int reserveSize = (newSize < doubled) ? doubled : newSize;
        hkArrayUtil::_reserve(alloc, this, reserveSize, sizeof(NonLifoFree));
    }
    hkMemUtil::memMove(m_data + index + numtoinsert, m_data + index, numToMove * sizeof(NonLifoFree));
    m_size = newSize;
    return m_data + index;
}
}   // namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_expandAt

// @f4 0x1415076b0
namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_expandOne {
// src: PC_PDB_2019 0x1415076b0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkLifoAllocator
{
	namespace Implementation
	{
		struct NonLifoFree
		{
			char m_pad[24];
		};
	}
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1415076b0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>;
}   // namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_expandOne

// @f4 0x141507700
namespace ns_hkArrayBase_void_pushBack_hkLifoAllocator {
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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141507700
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

template void hkArrayBase<void*>::_pushBack(hkMemoryAllocator& alloc, void* const& t);
}   // namespace ns_hkArrayBase_void_pushBack_hkLifoAllocator

// @f4 0x141507750
namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_reserve {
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

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_reserve

// @f4 0x1415077f0
namespace ns_hkLifoAllocator_getAllocatedSize {
int hkLifoAllocator_getAllocatedSize(__int64, __int64, int p)
{
    return p;
}
}   // namespace ns_hkLifoAllocator_getAllocatedSize

// @f4 0x141507800
namespace ns_hkArrayBase_void_getCapacity {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkArrayBase_void_getCapacity(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_void_getCapacity

// @f4 0x141507810
namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_getCapacity {
struct Object;

struct Object
{
    uint8_t pad0[0xc];
    int mc; // +0xc
};


int hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_getCapacity(Object* apArg1)
{
    return apArg1->mc & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_getCapacity

// @f4 0x141507820
namespace ns_hkLifoAllocator_getMemoryStatistics {
class hkMemoryAllocator
{
public:
    struct MemoryStatistics;
};

class hkLifoAllocator : public hkMemoryAllocator
{
public:
    virtual void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& u) const;
};

// src: PC_PDB_2019 0x141507820
void hkLifoAllocator::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& u) const
{
}
}   // namespace ns_hkLifoAllocator_getMemoryStatistics

// @f4 0x141507830
namespace ns_hkArrayBase_void_getSize {
// src: PC_PDB_2019 0x141507830  void hkArrayBase<void*>::popBack(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_void_getSize

// @f4 0x141507840
namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_getSize {
// src: PC_PDB_2019 0x141507840  int hkArrayBase<void*>::getSize() const
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    int getSize() const;
};

int hkArrayBase::getSize() const
{
    return size;
}
}   // namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_getSize

// @f4 0x141507850
namespace ns_hkArrayBase_void_isEmpty {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};

struct Object2
{
    unsigned char m0; // +0x0
};


Object2* hkArrayBase_void_isEmpty(Object* apArg1, Object2* apArg2)
{
    apArg2->m0 = (apArg1->m8 == 0);
    return apArg2;
}
}   // namespace ns_hkArrayBase_void_isEmpty

// @f4 0x141507860
namespace ns_hkArrayBase_void_popBack {
// src: PC_PDB_2019 0x141507860  hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::popBack
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void popBack(int numToRemove);
};

void hkArrayBase::popBack(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace ns_hkArrayBase_void_popBack

// @f4 0x141507870
namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_popBack {
// src: PC_PDB_2019 0x141507870  hkArrayBase<hkLifoAllocator::Implementation::NonLifoFree>::popBack
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void popBack(int numToRemove);
};

void hkArrayBase::popBack(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace ns_hkArrayBase_hkLifoAllocator_Implementation_NonLifoFree_popBack
