// Functions of Havok/common/base/memory/tracker/scancalculator/hkTrackerSnapshot in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <stdint.h>
#include <emmintrin.h>

// @f4 0x141abba10
namespace ns_hkTrackerSnapshot_checkConsistent {
typedef unsigned __int64 hk_size_t;

enum hkResultEnum { HK_SUCCESS = 0, HK_FAILURE = 1 };
struct hkResult
{
	hkResult(hkResultEnum e) : m_enum(e) {}
	hkResult(const hkResult& o) : m_enum(o.m_enum) {}
	hkResultEnum m_enum;
};

template <typename T>
struct hkArrayBase
{
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
	int getSize() const { return m_size; }
	const T& operator[](int i) const { return m_data[i]; }
};

class hkMemoryAllocator;

struct hkMemorySnapshot
{
	struct Allocation
	{
		const void* m_start;
		int m_size;
		int m_sourceId;
		int m_status;
	};
	hkMemoryAllocator* m_mem;
	hkArrayBase<Allocation> m_allocations;
	char m_pad[0x60 - 0x18];
};

struct hkDefaultMemoryTracker
{
	struct ClassAlloc
	{
		enum { FLAG_REFERENCED_OBJECT = 1, FLAG_EXTERNAL = 2 };
		const char* m_typeName;
		hk_size_t m_size;
		void* m_ptr;
		int m_flags;
	};
};

class hkTrackerSnapshot
{
public:
	hkResult checkConsistent() const;

	hkMemoryAllocator* m_mem;
	hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> m_classAllocations;
	hkMemorySnapshot m_rawSnapshot;
	hkArrayBase<char> m_memSysStatistics;
};

// src: PC_PDB_2019 0x141abba10
hkResult hkTrackerSnapshot::checkConsistent() const
{
	const hkArrayBase<hkMemorySnapshot::Allocation>& allocs = m_rawSnapshot.m_allocations;

	for (int i = 0; i < allocs.getSize() - 1; i++)
	{
		if (allocs[i].m_start > allocs[i + 1].m_start)
		{
			return HK_FAILURE;
		}
	}

	const int numClassAllocs = m_classAllocations.getSize();
	for (int i = 0; i < numClassAllocs; i++)
	{
		const hkDefaultMemoryTracker::ClassAlloc& classAlloc = m_classAllocations[i];
		if (classAlloc.m_flags & hkDefaultMemoryTracker::ClassAlloc::FLAG_EXTERNAL)
		{
			continue;
		}

		int j = 0;
		for (; j < allocs.getSize(); j++)
		{
			const hkMemorySnapshot::Allocation& alloc = allocs[j];
			const char* start = (const char*)alloc.m_start;
			const char* end = start + alloc.m_size;
			const char* ptr = (const char*)classAlloc.m_ptr;
			if (ptr < start)
			{
				return HK_FAILURE;
			}
			if (ptr < end)
			{
				if (ptr + classAlloc.m_size > end)
				{
					return HK_FAILURE;
				}
				break;
			}
		}
		if (j >= allocs.getSize())
		{
			return HK_FAILURE;
		}
	}
	return HK_SUCCESS;
}
}   // namespace ns_hkTrackerSnapshot_checkConsistent

// @f4 0x141abbb80
namespace ns_hkTrackerSnapshot_findAllocationForClassAllocation {
// src: PC_PDB_2019 0x141abbb80

namespace hkMemorySnapshot {
struct Allocation {
    const void* m_start;
    int m_size;
    int m_sourceId;
    int m_traceId;
    signed char m_status;
};
}

namespace hkDefaultMemoryTracker {
struct ClassAlloc {
    const char* m_typeName;
    unsigned __int64 m_size;
    void* m_ptr;
    int m_flags;
};
}

struct hkTrackerSnapshot {
    char m_pad00[0x20];
    hkMemorySnapshot::Allocation* m_allocations;
    int m_numAllocations;
    char m_pad2c[0x68];

    hkMemorySnapshot::Allocation const* findAllocationForClassAllocation(
        hkDefaultMemoryTracker::ClassAlloc const& classAlloc);
};

// src: PC_PDB_2019 0x141abbb80
hkMemorySnapshot::Allocation const* hkTrackerSnapshot::findAllocationForClassAllocation(
    hkDefaultMemoryTracker::ClassAlloc const& classAlloc)
{
    hkMemorySnapshot::Allocation* base = m_allocations;
    int num = m_numAllocations;

    for (;;) {
        if (num <= 0) return 0;
        const char* ws = (const char*)classAlloc.m_ptr;
        const char* we = ws + classAlloc.m_size;
        int half = num / 2;
        hkMemorySnapshot::Allocation* a = base + half;
        const char* as = (const char*)a->m_start;

        if (we < as) {
            num = half;
        } else if (ws >= as + a->m_size) {
            num = num + (-1 - half);
            base = base + (half + 1);
        } else {
            if (ws < as || we > as + a->m_size) return 0;
            return a;
        }
    }
}
}   // namespace ns_hkTrackerSnapshot_findAllocationForClassAllocation

// @f4 0x141abbc70
namespace ns_hkTrackerSnapshot_ctor_void {
extern uint8_t s_malloc[];
extern void hkMemorySnapshot_ctor(uint64_t, uint64_t);

uint64_t * hkTrackerSnapshot_ctor_void(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(s_malloc);
  argument1[1] = 0;
  *(uint32_t *)(argument1 + 2) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x14) = 0x80000000;
  hkMemorySnapshot_ctor((uint64_t)(argument1 + 3), (uint64_t)(0));
  argument1[0xf] = 0;
  *(uint32_t *)(argument1 + 0x10) = 0;
  *(uint32_t *)((int64_t)argument1 + 0x84) = 0x80000000;
  return argument1;
}
}   // namespace ns_hkTrackerSnapshot_ctor_void

// @f4 0x141abbcd0
namespace ns_hkTrackerSnapshot_ctor_hkMemoryAllocator {
// src: PC_PDB_2019 0x141abbcd0 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

class hkMemoryAllocator;

struct hkArrayBase_hkDefaultMemoryTracker_ClassAlloc
{
    hkArrayBase_hkDefaultMemoryTracker_ClassAlloc() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkMemorySnapshot
{
public:
    hkMemorySnapshot(hkMemoryAllocator*);
    ~hkMemorySnapshot();

    uint8_t data[0x60];
};

struct hkArrayBase_char
{
    hkArrayBase_char() : unk00(0), unk08(0), unk0C((uint32_t)0x80000000) {}

    uint64_t unk00;   // 00
    uint32_t unk08;   // 08
    uint32_t unk0C;   // 0C
};

class hkTrackerSnapshot
{
public:
    hkTrackerSnapshot(hkMemoryAllocator*);

    hkMemoryAllocator* m_mem;   // 00
    hkArrayBase_hkDefaultMemoryTracker_ClassAlloc m_classAllocations;   // 08 hkArrayBase<hkDefaultMemoryTracker::ClassAlloc>
    hkMemorySnapshot m_rawSnapshot;   // 18
    hkArrayBase_char m_memSysStatistics;   // 78 hkArrayBase<char>
};

hkTrackerSnapshot::hkTrackerSnapshot(hkMemoryAllocator* mem)
    : m_mem(mem), m_classAllocations(), m_rawSnapshot(0), m_memSysStatistics()
{
}
}   // namespace ns_hkTrackerSnapshot_ctor_hkMemoryAllocator

// @f4 0x141abbd30
namespace ns_hkTrackerSnapshot_ctor_hkTrackerSnapshot {
class hkMemoryAllocator {};

namespace hkDefaultMemoryTracker {
struct ClassAlloc {
    uint64_t m_data;
};
}

template <class T>
struct hkArrayBase {
    hkArrayBase() : m_data(0), m_size(0), m_capacity(0x80000000) {}
    void _append(hkMemoryAllocator& alloc, const T* items, int count);

    T* m_data;
    int m_size;
    int m_capacity;
};

class hkMemorySnapshot {
public:
    hkMemorySnapshot(const hkMemorySnapshot& rhs);
    char m_storage[96];
};

class hkTrackerSnapshot {
public:
    hkMemoryAllocator* m_mem;
    hkArrayBase<hkDefaultMemoryTracker::ClassAlloc> m_classAllocations;
    hkMemorySnapshot m_rawSnapshot;
    hkArrayBase<char> m_memSysStatistics;

    hkTrackerSnapshot(const hkTrackerSnapshot& rhs);
};

// src: PC_PDB_2019 0x141abbd30
hkTrackerSnapshot::hkTrackerSnapshot(const hkTrackerSnapshot& rhs)
    : m_mem(rhs.m_mem)
    , m_classAllocations()
    , m_rawSnapshot(rhs.m_rawSnapshot)
    , m_memSysStatistics()
{
    m_classAllocations._append(*m_mem, rhs.m_classAllocations.m_data, rhs.m_classAllocations.m_size);
}
}   // namespace ns_hkTrackerSnapshot_ctor_hkTrackerSnapshot

// @f4 0x141abbdc0
namespace ns_hkTrackerSnapshot_dtor {
class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

void hkMemorySnapshot_dtor(void* nested);

struct Nested {
    uint8_t unk00[0x60];
};

struct DualBuffer {
    Allocator* allocator;
    void* data1;
    uint32_t unk10;
    int32_t count1;
    Nested nested;
    void* data2;
    uint32_t unk80;
    int32_t count2;
};

void hkTrackerSnapshot_dtor(DualBuffer* object)
{
    Allocator* allocator = object->allocator;
    int32_t count1 = object->count1;
    object->unk10 = 0;
    if (count1 >= 0)
    {
        uint32_t bytes1 = static_cast<uint32_t>(count1 & 0x3fffffff) * 32;
        allocator->unk20(object->data1, bytes1);
    }
    object->data1 = 0;
    (&object->count1)[0] = static_cast<int32_t>(0x80000000u);
    int32_t count2 = object->count2;
    allocator = object->allocator;
    object->unk80 = 0;
    if (count2 >= 0)
    {
        uint32_t bytes2 = static_cast<uint32_t>(count2 & 0x3fffffff);
        allocator->unk20(object->data2, bytes2);
    }
    object->data2 = 0;
    object->count2 = static_cast<int32_t>(0x80000000u);
    hkMemorySnapshot_dtor(&object->nested);
}
}   // namespace ns_hkTrackerSnapshot_dtor

// @f4 0x141abbe50
namespace ns_compareClassAllocs {
struct Record { unsigned char unknown[16]; uint64_t key; };

int compareClassAllocs(const Record* left, const Record* right)
{
    return left->key < right->key;
}
}   // namespace ns_compareClassAllocs

// @f4 0x141abbe70
namespace ns_arrayBaseSwap_hkDefaultMemoryTracker_ClassAlloc {
struct SwapItem
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
};

void arrayBaseSwap_hkDefaultMemoryTracker_ClassAlloc(SwapItem* a, SwapItem* b)
{
    void* aPtr = a->unk00;
    uint32_t aField8 = a->unk08;
    uint32_t aFieldC = a->unk0c;

    uint32_t bFieldC = b->unk0c;
    uint32_t bField8 = b->unk08;
    void* bPtr = b->unk00;

    a->unk00 = bPtr;
    a->unk08 = bField8;
    a->unk0c = bFieldC;

    b->unk00 = aPtr;
    b->unk08 = aField8;
    b->unk0c = aFieldC;
}
}   // namespace ns_arrayBaseSwap_hkDefaultMemoryTracker_ClassAlloc

// @f4 0x141abbf50
namespace ns_hkAlgorithm_quickSortRecursive_hkTrackerSnapshot {
// src: PC_PDB_2019 0x141abbf50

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

template <typename T>
struct hkPadSpu {
    T m_storage;
    __forceinline hkPadSpu() {}
    __forceinline void operator=(T val) { m_storage = val; }
    __forceinline operator T() const { return m_storage; }
};

struct __declspec(align(16)) hkVector4f {
    __m128 m_quad;
    __forceinline void operator=(const hkVector4f& v) {
        m_quad = v.m_quad;
    }
};

class hkDefaultMemoryTracker { public: struct ClassAlloc { const char* m_typeName; uint64_t m_size; void* m_ptr; int m_flags; }; };

namespace hkAlgorithm {
template <typename T> class less { public: __forceinline int operator()(const T& a, const T& b) const { return (a < b); } };
template <typename T, typename L> void quickSortRecursive(T* pArr, int d, int h, L cmpLess);
}
typedef unsigned int (*CmpFn_t)(const hkDefaultMemoryTracker::ClassAlloc&, const hkDefaultMemoryTracker::ClassAlloc&);
template <>
void hkAlgorithm::quickSortRecursive<hkDefaultMemoryTracker::ClassAlloc, CmpFn_t>(hkDefaultMemoryTracker::ClassAlloc* pArr, int d, int h, CmpFn_t cmpLess) {
    int i, j;
    __declspec(align(16)) hkDefaultMemoryTracker::ClassAlloc str;
begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];
    do {
        while (cmpLess(pArr[j], str)) { j++; }
        while (cmpLess(str, pArr[i])) { i--; }
        if (i >= j) {
            if (i != j) {
                hkDefaultMemoryTracker::ClassAlloc* pi = pArr + i;
                hkDefaultMemoryTracker::ClassAlloc* pj = pArr + j;
                __declspec(align(16)) hkDefaultMemoryTracker::ClassAlloc zal;
                zal = *pi; *pi = *pj; *pj = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) { quickSortRecursive(pArr, d, i, cmpLess); }
    if (j < h) { d = j; goto begin; }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkTrackerSnapshot

// @f4 0x142aeaed0
namespace ns_init_s_malloc {
void atexit_s_malloc();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_s_malloc()
{
    atexit_atonexit(atexit_s_malloc);
}
}   // namespace ns_init_s_malloc
