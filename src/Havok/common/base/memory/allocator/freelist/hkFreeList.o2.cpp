// Functions of Havok/common/base/memory/allocator/freelist/hkFreeList in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <Windows.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419ea030
namespace ns_hkAlgorithm_sortList_hkFreeList_Block {
void hkAlgorithm_sortList();

void hkAlgorithm_sortList_hkFreeList_Block(void)
{
    hkAlgorithm_sortList();
    return;
}
}   // namespace ns_hkAlgorithm_sortList_hkFreeList_Block

// @f4 0x1419ea040
namespace ns_hkAlgorithm_sortList_hkFreeList_Element {
void hkAlgorithm_sortList();

void hkAlgorithm_sortList_hkFreeList_Element(void)
{
    hkAlgorithm_sortList();
    return;
}
}   // namespace ns_hkAlgorithm_sortList_hkFreeList_Element

// @f4 0x1419ea050
namespace ns_hkEnum_hkMemorySnapshot_StatusBits_signed_char_ctor {
// src: PC_PDB_2019 0x1419ea050
//
// hkEnum<enum hkMemorySnapshot::StatusBits, signed char>::hkEnum
// Stores the enum value into the single-byte storage field and returns this.

namespace hkMemorySnapshot {
    enum StatusBits : signed char {
        STATUS_NONE = 0
    };
}

struct hkEnumStorage {
    char m_storage;
};

hkEnumStorage* hkEnum_hkMemorySnapshot_StatusBits_signed_char_ctor(hkEnumStorage* self, hkMemorySnapshot::StatusBits e) {
    self->m_storage = static_cast<char>(e);
    return self;
}
}   // namespace ns_hkEnum_hkMemorySnapshot_StatusBits_signed_char_ctor

// @f4 0x1419ea060
namespace ns_hkFixedArray_hkFreeList_Element_ctor {
// src: PC_PDB_2019 0x1419ea060  hkFixedArray<hkFreeList::Element*>::hkFixedArray<hkFreeList::Element*>()
struct hkFixedArray_hkFreeList_Element_ctor
{
    hkFixedArray_hkFreeList_Element_ctor();
};

hkFixedArray_hkFreeList_Element_ctor::hkFixedArray_hkFreeList_Element_ctor()
{
}
}   // namespace ns_hkFixedArray_hkFreeList_Element_ctor

// @f4 0x1419ea070
namespace ns_hkLocalBuffer_hkFreeList_Element_ctor {
extern DWORD hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;

protected:
    void* allocateFromNewSlab(int numBytes);

public:
    char* blockAlloc(int numBytes)
    {
        char* p = m_cur;
        char* end = p + numBytes;
        if (numBytes > m_slabSize || end > m_end)
            return static_cast<char*>(allocateFromNewSlab(numBytes));
        m_cur = end;
        return p;
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    hkLocalBuffer(int capacity, const char* what);
};

class hkFreeList { public: struct Element; };

// src: PC_PDB_2019 0x1419ea070
template <>
hkLocalBuffer<hkFreeList::Element*>::hkLocalBuffer(int capacity, const char*)
{
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (capacity * static_cast<int>(sizeof(hkFreeList::Element*)) + 127) & ~127;
    m_data = reinterpret_cast<hkFreeList::Element**>(allocator->blockAlloc(numBytes));
    m_size = capacity;
}
}   // namespace ns_hkLocalBuffer_hkFreeList_Element_ctor

// @f4 0x1419ea0e0
namespace ns_hkLocalBuffer_hkFreeList_Element_dtor {
extern "C" void* (__stdcall* __imp_TlsGetValue)(unsigned long dwTlsIndex);

// src: PC_PDB_2019 0x1419ea0e0
extern unsigned int hkMemoryRouter_s_memoryRouter;

class hkLifoAllocator
{
public:
	static void free(void* p, int numBytes)
	{
		int iSize = (numBytes + 0x7F) & ~0x7F;
		hkLifoAllocator* pAlloc = (hkLifoAllocator*)__imp_TlsGetValue(hkMemoryRouter_s_memoryRouter);
		int iSize16 = (iSize + 0xF) & ~0xF;
		if (iSize <= pAlloc->m_iBlockSize
			&& (char*)p + iSize16 == pAlloc->m_pCur
			&& pAlloc->m_pBlockStart != p)
		{
			pAlloc->m_pCur = (char*)p;
			return;
		}
		pAlloc->slowBlockFree(p, iSize16);
	}

	char m_pad0[0x10];
	int m_iBlockSize;
	char m_pad1[4];
	char* m_pCur;
	char m_pad2[8];
	void* m_pBlockStart;

protected:
	void slowBlockFree(void* p, int numBytes);
};

struct Elem
{
	char m_pad[8];
};

template <typename T>
class hkLocalBuffer
{
public:
	T* m_pData;
	int m_iSize;

	~hkLocalBuffer()
	{
		hkLifoAllocator::free(m_pData, m_iSize * (int)sizeof(T));
	}
};

template class hkLocalBuffer<Elem>;
}   // namespace ns_hkLocalBuffer_hkFreeList_Element_dtor

// @f4 0x1419ea1b0
namespace ns_hkFreeList_compareElements {
bool* hkFreeList_compareElements(bool* result, uint64_t left, uint64_t right)
{
    *result = left < right;
    return result;
}
}   // namespace ns_hkFreeList_compareElements
