// Functions of Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <atomic>
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include "BSTArray.h"

// @f4 0x141abc210
namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_append {
// hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>::_append  // src: PC_PDB_2019 0x141abc210
// The element type and the array header as the game lays them out.  // src: PDB 1.10.155
struct hkClassAlloc
{
	const char* m_typeName;
	unsigned __int64 m_size;
	void* m_ptr;
	int m_flags;
};

struct hkArrayBaseClassAlloc
{
	hkClassAlloc* m_data;
	int m_size;
	int m_capacityAndFlags;

	void hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_append(void* alloc, const hkClassAlloc* a, int numtoinsert);
};

typedef int hkResult;

// hkArrayUtil::_reserve  // src: PDB 1.10.155
extern "C" void hkArrayUtil_reserve(hkResult* result, void* alloc, void** data, int capacity, int itemSize);

void hkArrayBaseClassAlloc::hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_append(void* alloc, const hkClassAlloc* a, int numtoinsert)
{
	const int newSize = m_size + numtoinsert;
	const int capacity = m_capacityAndFlags & 0x3FFFFFFF;
	if (newSize > capacity)
	{
		std::atomic_signal_fence(std::memory_order_seq_cst);
		if (capacity < newSize)
		{
			int newCapacity = newSize;
			const int doubled = capacity * 2;
			if (newSize < doubled)
				newCapacity = doubled;
			hkResult result;
			hkArrayUtil_reserve(&result, alloc, (void**)&m_data, newCapacity, 32);
		}
	}
	hkClassAlloc* dest = m_data + m_size;
	const __int64 count = numtoinsert;
	std::atomic_signal_fence(std::memory_order_seq_cst);
	for (__int64 i = 0; i < count; ++i)
	{
		hkClassAlloc* current = dest + i;
		if (current)
			*current = a[i];
	}
	m_size = newSize;
}
}   // namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_append

// @f4 0x141abc2d0
namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141abc2d0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint64_t f[4];
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_clearAndDeallocate

// @f4 0x141abc330
namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_expandOne {
struct Entry
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct EntryArray
{
    Entry* data;
    int32_t size;
    uint32_t flags;
};

void hkArrayUtil_reserveMore(void* lock, EntryArray* array, uint32_t itemSize);

Entry* hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_expandOne(EntryArray* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x20);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_expandOne

// @f4 0x141abc380
namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_reserve {
struct HashSlot_141ab6830;
struct HashTable_141ab6830;

struct HashSlot_141abc380
{
    uint32_t value;
};

struct HashTable_141abc380
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141ab6830*,void*,HashTable_141ab6830*,int,int);

HashSlot_141abc380* hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_reserve(HashTable_141abc380* table, HashSlot_141abc380* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141ab6830*)slot, key, (HashTable_141ab6830*)table, capacity, 0x20);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_reserve

// @f4 0x141abc3e0
namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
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
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x141abc3e0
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
}   // namespace ns_hkArrayBase_hkDefaultMemoryTracker_ClassAlloc_setSize

// @f4 0x142bfcb30
namespace ns_atexit_s_malloc {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char s_malloc;
void hkMemoryAllocator_dtor(void *object);

void atexit_s_malloc() { hkMemoryAllocator_dtor(&s_malloc); }
}   // namespace ns_atexit_s_malloc
