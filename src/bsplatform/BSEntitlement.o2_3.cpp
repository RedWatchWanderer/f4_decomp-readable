// Functions of bsplatform/BSEntitlement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <utility>
#include <vector>
#include <new>

// @f4 0x14263a170
namespace ns_std_Med3_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char {
// src: PDB 1.10.155

int bnet_impl_StringUtil_Compare_char_uint64(const void* apFirst, const void* apSecond, size_t auiCount);

namespace bnet {
	namespace _impl {
		class FixedString10 {
		public:
			char* m_pFirst;
			char* m_pLast;
			char* m_pEnd;
			size_t m_uiLength;
			char m_acBuffer[10];

			const char* GetData() const { return m_pEnd == m_pFirst ? m_acBuffer : m_pFirst; }

			bool operator<(const FixedString10& arOther) const
			{
				return bnet_impl_StringUtil_Compare_char_uint64(GetData(), arOther.GetData(), std::min(m_uiLength + 1, arOther.m_uiLength + 1)) < 0;
			}
		};
	}
}

typedef bnet::_impl::FixedString10 FixedStringT;

void std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(FixedStringT* apLeft, FixedStringT* apRight);

void std_Med3_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(FixedStringT* apFirst, FixedStringT* apMid, FixedStringT* apLast)
{
	if (*apMid < *apFirst)
		std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(apMid, apFirst);
	if (*apLast < *apMid) {
		std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(apLast, apMid);
		if (*apMid < *apFirst)
			std_swap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(apMid, apFirst);
	}
}
}   // namespace ns_std_Med3_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char

// @f4 0x14263a690
namespace ns_std_Push_heap_FixedString {
extern void (*bnet_impl_detail_ToValue_ctor_helper)(void* memory);

template <class T>
struct HeapAllocator : std::allocator<T>
{
    template <class U> struct rebind { typedef HeapAllocator<U> other; };
    HeapAllocator() {}
    template <class U> HeapAllocator(const HeapAllocator<U>&) {}
    void deallocate(T* memory, size_t) { bnet_impl_detail_ToValue_ctor_helper(memory); }
};

// Growable character buffer with a small inline store, used as a heap element.
struct bnet__impl__detail_FixedString
{
    std::vector<char, HeapAllocator<char> > m_dynamicBuffer;
    uint64_t m_length;
    char local[16];

    const char* Data() const { return m_dynamicBuffer.capacity() != 0 ? m_dynamicBuffer.data() : local; }

    void Reset()
    {
        m_length = 0;
        local[0] = 0;
        m_dynamicBuffer.clear();
    }

    bnet__impl__detail_FixedString& operator=(bnet__impl__detail_FixedString&& other);
};

void bnet_impl_detail_FixedString_Append_10_uint64(bnet__impl__detail_FixedString* buffer, const char* text, uint64_t length);
int bnet_impl_StringUtil_Compare_char_uint64(const char* lhs, const char* rhs, uint64_t count);

inline bnet__impl__detail_FixedString& bnet__impl__detail_FixedString::operator=(bnet__impl__detail_FixedString&& other)
{
    Reset();
    if (other.m_dynamicBuffer.capacity() != 0) {
        m_dynamicBuffer = std::move(other.m_dynamicBuffer);
        m_length = other.m_length;
    } else {
        bnet_impl_detail_FixedString_Append_10_uint64(this, other.local, other.m_length);
    }
    other.Reset();
    return *this;
}

inline bool operator<(const bnet__impl__detail_FixedString& lhs, const bnet__impl__detail_FixedString& rhs)
{
    return bnet_impl_StringUtil_Compare_char_uint64(lhs.Data(), rhs.Data(), std::min(lhs.m_length + 1, rhs.m_length + 1)) < 0;
}

// Sift a value up from the hole toward the top of a binary heap (std::_Push_heap).
void std_Push_heap_FixedString(bnet__impl__detail_FixedString* heap, int64_t hole, int64_t top, bnet__impl__detail_FixedString* value)
{
    for (int64_t parent = (hole - 1) / 2; top < hole && heap[parent] < *value; parent = (hole - 1) / 2) {
        heap[hole] = static_cast<bnet__impl__detail_FixedString&&>(heap[parent]);
        hole = parent;
    }
    heap[hole] = static_cast<bnet__impl__detail_FixedString&&>(*value);
}
}   // namespace ns_std_Push_heap_FixedString

// @f4 0x14263a870
namespace ns_std_Sort_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_int64 {
// src: PDB 1.10.155

int bnet_impl_StringUtil_Compare_char_uint64(const void* apFirst, const void* apSecond, size_t auiCount);

namespace bnet {
	namespace _impl {
		class FixedString10 {
		public:
			char* m_pFirst;
			char* m_pLast;
			char* m_pEnd;
			size_t m_uiLength;
			char m_acBuffer[10];

			const char* GetData() const { return m_pEnd == m_pFirst ? m_acBuffer : m_pFirst; }

			bool operator<(const FixedString10& arOther) const
			{
				return bnet_impl_StringUtil_Compare_char_uint64(GetData(), arOther.GetData(), std::min(m_uiLength + 1, arOther.m_uiLength + 1)) < 0;
			}
		};
	}
}

typedef bnet::_impl::FixedString10 FixedStringT;

std::pair<FixedStringT*, FixedStringT*> std_Unguarded_partition_FixedString(FixedStringT* apFirst, FixedStringT* apLast);
void std_Make_heap_FixedString(FixedStringT* apFirst, FixedStringT* apLast, __int64* apDiff, FixedStringT* apValue);
void std_Sort_heap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(FixedStringT* apFirst, FixedStringT* apLast);
void std_Insertion_sort1_FixedString(FixedStringT* apFirst, FixedStringT* apLast, FixedStringT* apValue);

void std_Sort_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_int64(FixedStringT* apFirst, FixedStringT* apLast, __int64 aiIdeal)
{
	__int64 iCount;
	for (; 32 < (iCount = apLast - apFirst) && 0 < aiIdeal;) {
		std::pair<FixedStringT*, FixedStringT*> kMid = std_Unguarded_partition_FixedString(apFirst, apLast);
		aiIdeal /= 2;
		aiIdeal += aiIdeal / 2;
		if (kMid.first - apFirst < apLast - kMid.second) {
			std_Sort_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_int64(apFirst, kMid.first, aiIdeal);
			apFirst = kMid.second;
		} else {
			std_Sort_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_int64(kMid.second, apLast, aiIdeal);
			apLast = kMid.first;
		}
	}
	if (32 < iCount) {
		if (1 < apLast - apFirst)
			std_Make_heap_FixedString(apFirst, apLast, 0, 0);
		std_Sort_heap_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char(apFirst, apLast);
	} else if (1 < iCount) {
		std_Insertion_sort1_FixedString(apFirst, apLast, 0);
	}
}
}   // namespace ns_std_Sort_bnet_impl_FixedString_10_1_1_bnet_impl_StdAllocator_char_int64
