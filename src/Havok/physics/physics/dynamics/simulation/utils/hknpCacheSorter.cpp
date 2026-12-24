// Functions of Havok/physics/physics/dynamics/simulation/utils/hknpCacheSorter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <cstdint>

// @f4 0x1418ee2c0
namespace ns_hkAllocateStack_CacheInfo {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }
};

extern DWORD hkMemoryRouter_s_memoryRouter;  // TLS slot of the memory router  src: reasoned

void* hkAllocateStack_CacheInfo(int count)
{
    hkLifoAllocator* stack = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    return stack->fastBlockAlloc(count * 24);
}
}   // namespace ns_hkAllocateStack_CacheInfo

// @f4 0x1418ee310
namespace ns_hkDeallocateStack_CacheInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// The thread's scrap heap: a stack of blocks; the newest block can be handed back by moving the top down.
struct ScrapHeap8ee310
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest block served from the stack
	int    unk14;    // 14
	char*  m_top;    // 18: end of the newest block
	void*  unk20;    // 20
	void*  m_floor;  // 28
};

// The TLS slot that holds the thread's scrap heap.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// The scrap heap's general free (block and its 16-byte aligned size).
void hkLifoAllocator_slowBlockFree(ScrapHeap8ee310* a_heap, void* a_block, int a_size);

// Frees a scrap block of a_count 24-byte elements: when it is the newest block on the thread's scrap stack, the top
// just moves back down to it; otherwise the heap's general free takes it.
void hkDeallocateStack_CacheInfo(void* a_block, int a_count)
{
	int size = (a_count * 24 + 0x7f) & ~0x7f;
	ScrapHeap8ee310* heap = static_cast<ScrapHeap8ee310*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	int aligned = (size + 0xf) & ~0xf;
	if (size <= heap->m_limit && static_cast<char*>(a_block) + aligned == heap->m_top && heap->m_floor != a_block) {
		heap->m_top = static_cast<char*>(a_block);
		return;
	}
	hkLifoAllocator_slowBlockFree(heap, a_block, aligned);
}
}   // namespace ns_hkDeallocateStack_CacheInfo

// @f4 0x1418ee3a0
namespace ns_hkAlgorithm_quickSort_CacheInfo_A0x00f55e97_CacheInfo_CompareBodyIds {
// src: PC_PDB_2019 0x1418ee3a0
// No name is bound to this address in the shared symbol map, so the entry keeps
// its placeholder name.

// The element the sort orders.
struct CacheInfo;

// The comparison functor the sort carries along.
struct Less
{
    unsigned char m_pad; // 0x00
};

// The engine's recursive sorter, called by its original address.
extern void hkAlgorithm_quickSortRecursive_CacheInfo_int_int_CacheInfo_CompareBodyIds(CacheInfo* pArr, int lo, int hi, Less cmpLess);

// Sorts the array through the recursive sorter.
void hkAlgorithm_quickSort_CacheInfo_A0x00f55e97_CacheInfo_CompareBodyIds(CacheInfo* pArr, int iSize, Less cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_CacheInfo_int_int_CacheInfo_CompareBodyIds(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace ns_hkAlgorithm_quickSort_CacheInfo_A0x00f55e97_CacheInfo_CompareBodyIds

// @f4 0x1418ee3c0
namespace ns_hkAlgorithm_quickSort_CacheInfo_hkAlgorithm_less_CacheInfo {
// src: REASONED - hkAlgorithm::quickSort over an element type in an anonymous namespace; the shared
// map holds no name for the element or for the recursive helper, so both are placed by address.

struct CacheInfo
{
};

class LessCacheInfo
{
public:
    unsigned char m_compare;   // 0x00
};

void hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo(CacheInfo *pArr, int iLow, int iHigh, unsigned char cmpLess);

void hkAlgorithm_quickSort_CacheInfo_hkAlgorithm_less_CacheInfo(CacheInfo *pArr, int iSize, LessCacheInfo cmpLess)
{
    if (iSize > 1)
        hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo(pArr, 0, iSize - 1, cmpLess.m_compare);
}
}   // namespace ns_hkAlgorithm_quickSort_CacheInfo_hkAlgorithm_less_CacheInfo

// @f4 0x1418ee3e0
namespace ns_hkAlgorithm_quickSortRecursive_CacheInfo_int_int_CacheInfo_CompareBodyIds {
struct hknpBodyId
{
	unsigned int m_value;

	hknpBodyId& operator=(hknpBodyId other) { m_value = other.m_value; return *this; }
};

struct hknpBodyIdPair
{
	hknpBodyId m_bodyA;
	hknpBodyId m_bodyB;
};

struct CacheInfo
{
	int m_linkIndex;
	hknpBodyIdPair m_bodyPair;
	const void* m_data;
};

struct CompareBodyIds
{
	bool operator()(const CacheInfo& a, const CacheInfo& b) const
	{
		return *(const unsigned __int64*)&a.m_bodyPair < *(const unsigned __int64*)&b.m_bodyPair;
	}
};

// src: PC_PDB_2019 0x1418ee3e0
void hkAlgorithm_quickSortRecursive_CacheInfo_int_int_CacheInfo_CompareBodyIds(CacheInfo* pArr, int d, int h, CompareBodyIds cmpLess)
{
	int i, j;
	__declspec(align(16)) CacheInfo str;
begin:
	i = h;
	j = d;

	str = pArr[(d + h) >> 1];

	do
	{
		while (cmpLess(pArr[j], str)) { j++; }
		while (cmpLess(str, pArr[i])) { i--; }

		if (i >= j)
		{
			if (i != j)
			{
				__declspec(align(16)) CacheInfo zal;
				CacheInfo& pi = pArr[i];
				CacheInfo& pj = pArr[j];
				zal = pi; pi = pj, pj = zal;
			}

			i--;
			j++;
		}
	} while (j <= i);

	if (d < i)
	{
		hkAlgorithm_quickSortRecursive_CacheInfo_int_int_CacheInfo_CompareBodyIds(pArr, d, i, cmpLess);
	}

	if (j < h)
	{
		d = j;
		goto begin;
	}
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_CacheInfo_int_int_CacheInfo_CompareBodyIds

// @f4 0x1418ee560
#pragma push_macro("HK_ALIGN16")
namespace ns_hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo {
#define HK_ALIGN16(x) __declspec(align(16)) x

// src: PDB 1.10.155
struct CacheInfo
{
    int m_linkIndex;
    unsigned int m_bodyAValue;
    unsigned int m_bodyBValue;
    const void* m_data;

    CacheInfo() {}

    CacheInfo(const CacheInfo& o)
        : m_linkIndex(o.m_linkIndex), m_bodyAValue(o.m_bodyAValue),
          m_bodyBValue(o.m_bodyBValue), m_data(o.m_data)
    {
    }

    CacheInfo& operator=(const CacheInfo& o)
    {
        m_linkIndex = o.m_linkIndex;
        m_bodyAValue = o.m_bodyAValue;
        m_bodyBValue = o.m_bodyBValue;
        m_data = o.m_data;
        return *this;
    }
};

// src: PDB 1.10.155
struct CacheInfoLess
{
    int operator()(const CacheInfo& a, const CacheInfo& b) const
    {
        if (a.m_linkIndex != b.m_linkIndex)
            return a.m_linkIndex < b.m_linkIndex;
        return *(const unsigned long long*)&a.m_bodyAValue < *(const unsigned long long*)&b.m_bodyAValue;
    }
};

void hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo(CacheInfo* pArr, int d, int h, CacheInfoLess cmpLess) // src: PC_PDB_2019 0x1418ee560
{
    int i, j;
    HK_ALIGN16(CacheInfo str);

begin:
    i = h;
    j = d;

    str = pArr[(d + h) >> 1];

    do
    {
        while (cmpLess(pArr[j], str))
            ++j;
        while (cmpLess(str, pArr[i]))
            --i;

        if (i >= j)
        {
            if (i != j)
            {
                HK_ALIGN16(CacheInfo zal);
                CacheInfo& pi = pArr[i];
                CacheInfo& pj = pArr[j];
                zal = pi;
                pi = pj, pj = zal;
            }
            --i;
            ++j;
        }
    } while (j <= i);

    if (d < i)
        hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo(pArr, d, i, cmpLess);

    if (j < h)
    {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_CacheInfo_hkAlgorithm_less_CacheInfo
#pragma pop_macro("HK_ALIGN16")

// @f4 0x1418ee770
namespace ns_hkLocalArray_CacheInfo_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Thread-local slot holding the calling thread's memory router.
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Stack-like (last in, first out) allocator: bump pointer inside the current slab.
class hkLifoAllocator
{

public:
    virtual ~hkLifoAllocator();

    void* BlockAlloc(int numBytes)
    {
        int alignedSize = (numBytes + 127) & ~127;
        void* block = m_cur;
        void* next = static_cast<char*>(block) + alignedSize;
        if (alignedSize <= m_slabSize && next <= m_end)
        {
            m_cur = next;
        }
        else
        {
            block = allocateFromNewSlab(alignedSize);
        }
        return block;
    }

protected:
    void* allocateFromNewSlab(int nbytes);

public:
    void* m_data;      // +0x08
    int m_slabSize;    // +0x10
    void* m_cur;       // +0x18
    void* m_end;       // +0x20
};

// Per-thread memory router; its stack allocator is the first member.
class hkMemoryRouter
{
public:
    hkLifoAllocator m_stack;

    static hkMemoryRouter& GetThreadRouter() { return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)); }
    hkLifoAllocator& stack() { return m_stack; }
};

template <class T>
inline T* AllocateStack(int count)
{
    return static_cast<T*>(hkMemoryRouter::GetThreadRouter().stack().BlockAlloc(count * static_cast<int>(sizeof(T))));
}

struct hkContainerHeapAllocator
{
};

template <class T, class Allocator>
class hkArray
{
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace
{
    struct CacheInfo
    {
        void* m_cache;
        int m_key;
        int m_index;
        void* m_extra;
    };
}

template <class T>
class hkLocalArray : public hkArray<T, hkContainerHeapAllocator>
{
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x1418ee770
template <>
hkLocalArray<CacheInfo>::hkLocalArray(int capacity) : m_initialCapacity(capacity)
{
    CacheInfo* memory = capacity ? AllocateStack<CacheInfo>(capacity) : 0;
    m_data = memory;
    m_localMemory = memory;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_CacheInfo_ctor

// @f4 0x1418ee800
namespace ns_hkLocalBuffer_CacheInfo_ctor {
// src: PC_PDB_2019 0x1418ee800
// hkLocalBuffer<`anonymous namespace'::CacheInfo>::hkLocalBuffer

extern "C" DWORD hkMemoryRouter_s_memoryRouter;

namespace
{
class CacheInfo
{
public:
    unsigned char m_storage[24];
};
}

class hkLifoAllocator
{
public:
    void* allocate(int byteCount)
    {
        int rounded = (byteCount + 0x7f) & ~0x7f;
        char* block = m_current;
        char* next = block + rounded;
        if (rounded <= m_slabSize && next <= m_slabEnd)
        {
            m_current = next;
            return block;
        }
        return allocateFromNewSlab(rounded);
    }

protected:
    void* allocateFromNewSlab(int byteCount);

private:
    unsigned char m_reserved[0x10];
    int m_slabSize;
    unsigned char m_reserved2[4];
    char* m_current;
    char* m_slabEnd;
};

template<class T>
class hkLocalBuffer
{
public:
    hkLocalBuffer(int capacity, const char* what);

    T* m_data;
    int m_size;
};

template<class T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
{
    hkLifoAllocator* allocator = (hkLifoAllocator*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    m_data = (T*)allocator->allocate((int)sizeof(T) * capacity);
    m_size = capacity;
}

template hkLocalBuffer<CacheInfo>::hkLocalBuffer(int, const char*);
}   // namespace ns_hkLocalBuffer_CacheInfo_ctor

// @f4 0x1418ee890
namespace ns_hkArray_CacheInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418ee890)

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
}   // namespace ns_hkArray_CacheInfo_hkContainerHeapAllocator_dtor

// @f4 0x1418ee900
namespace ns_hkLocalArray_CacheInfo_dtor {
// src: Havok (hkLocalArray<T>::~hkLocalArray): returns the local buffer to the thread's LIFO allocator (hkDeallocateStack; frees in place when it is
// the last block of the slab, otherwise hkLifoAllocator::slowBlockFree, hkLifoAllocator_slowBlockFree), then
// the hkArray base frees heap storage through hkContainerHeapAllocator::s_alloc (hkContainerHeapAllocator_s_alloc).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)

// src: Havok (hkLifoAllocator)
class LifoStack
{
public:
    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p)
            m_cur = p;
        else
            hkLifoAllocator_slowBlockFree(p, numBytes);
    }

    void hkLifoAllocator_slowBlockFree(void* p, int numBytes) throw();   // hkLifoAllocator::slowBlockFree

    void* m_vtable;              // 00
    void* m_impl;                // 08
    int m_slabSize;              // 10
    void* m_cur;                 // 18
    void* m_end;                 // 20
    void* m_firstNonLifoEnd;     // 28
};

// src: Havok (hkMemoryRouter, one per thread, found through a TLS slot; its LIFO stack comes first)
class MemRouter
{
public:
    static MemRouter& getInstance() { return *(MemRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    LifoStack& stack() { return m_stack; }

    LifoStack m_stack;   // 00
};

template <class T>
void hkDeallocateStack1418ee900(T* p, int n)
{
    MemRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}

// src: Havok (hkMemoryAllocator)
class MemAlloc
{
public:
    virtual ~MemAlloc();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);   // slot 4
};

extern MemAlloc hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc

struct Element
{
    char data[0x18];
};

// src: Havok (hkArrayBase<T> / hkArray<T, hkContainerHeapAllocator>)
template <class T>
class hkArray1418ee900
{
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };

    ~hkArray1418ee900() { _clearAndDeallocate(hkContainerHeapAllocator_s_alloc); }

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }

    void _clearAndDeallocate(MemAlloc& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            alloc.bufFree(m_data, getCapacity() * (int)sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkLocalArray<T>: an hkArray whose first buffer comes from the thread's LIFO allocator)
template <class T>
class hkLocalArray1418ee900 : public hkArray1418ee900<T>
{
public:
    ~hkLocalArray1418ee900()
    {
        if (m_localMemory == this->m_data)
            this->m_size = 0;
        hkDeallocateStack1418ee900(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;          // 10
    int m_initialCapacity;     // 18
};

template class hkLocalArray1418ee900<Element>;
}   // namespace ns_hkLocalArray_CacheInfo_dtor

// @f4 0x1418ee9c0
namespace ns_hkLocalBuffer_CacheInfo_dtor {
// Thread-local heap state used by the scrap-allocation fast path.
struct ScrapHeapTls {
    uint64_t unk00;
    uint64_t unk08;
    int capacity;          // 0x10: largest scrap block this heap can serve
    int unk14;
    char* cacheEnd;        // 0x18: end of the last cached allocation
    uint64_t unk20;
    char* currentBlock;    // 0x28: block currently owned by this heap
};

// A scrap request: the buffer to place and its element count.
struct ScrapRequest {
    char* data;            // 0x00
    int count;             // 0x08
};

extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t dwTlsIndex);
extern "C" void hkLifoAllocator_slowBlockFree(void* tls, char* data, int aligned);

void hkLocalBuffer_CacheInfo_dtor(ScrapRequest* request)
{
    int count = request->count;
    char* data = request->data;
    uint32_t tlsIndex = hkMemoryRouter_s_memoryRouter;

    // Round the 24-byte-per-element request up to a 128-byte block.
    int rounded = ((count + count + count) * 8 + 127) & ~127;

    ScrapHeapTls* tls = (ScrapHeapTls*)TlsGetValue(tlsIndex);
    int aligned = (rounded + 15) & ~15;

    // Reuse the cached block when it still ends exactly at this buffer and
    // the buffer is not already the heap's current block; otherwise grow.
    if (rounded > tls->capacity ||
        data + aligned != tls->cacheEnd ||
        tls->currentBlock == data)
    {
        hkLifoAllocator_slowBlockFree(tls, data, aligned);
    }
    else
    {
        tls->cacheEnd = data;
    }
}
}   // namespace ns_hkLocalBuffer_CacheInfo_dtor

// @f4 0x1418eeb00
namespace ns_hkArrayBase_CacheInfo_clearAndDeallocate {
// src: PC_PDB_2019 0x1418eeb00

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
}   // namespace ns_hkArrayBase_CacheInfo_clearAndDeallocate

// @f4 0x1418eeb70
namespace ns_hkArray_CacheInfo_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400653a0 (twin 0x1418eeb70)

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
}   // namespace ns_hkArray_CacheInfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1418eec40
namespace ns_hkBlockStreamBase_Range_setEndPointExclusive {
struct Data_1418eec40 {
    uint8_t unk00[0x10];
    int32_t value10;
};

void hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Data_1418eec40* data);
void hkBlockStreamBase_Range_setEndPoint(void* object, Data_1418eec40* data);

void hkBlockStreamBase_Range_setEndPointExclusive(void* object, Data_1418eec40* data)
{
    if (data->value10 != 0) {
        data->value10 = 0xfe0;
        hkBlockStreamBase_Writer_allocateAndAccessNewBlock(data);
    }
    return hkBlockStreamBase_Range_setEndPoint(object, data);
}
}   // namespace ns_hkBlockStreamBase_Range_setEndPointExclusive

// @f4 0x1418eec80
namespace ns_hkBlockStreamBase_Range_setStartPointExclusive {
struct Data_1418eec40;

struct Source {
    void* unk00;
    void* unk08;
    uint32_t unk10;
    uint32_t unk14;
};

struct Result {
    void* unk00;
    uint16_t unk08;
    uint16_t unk0a;
    int32_t unk0c;
};
void hkBlockStreamBase_Writer_allocateAndAccessNewBlock(Data_1418eec40*);

void hkBlockStreamBase_Range_setStartPointExclusive(Result* result, Source* source)
{
    if (source->unk10 != 0)
    {
        source->unk10 = 0xfe0;
        hkBlockStreamBase_Writer_allocateAndAccessNewBlock((Data_1418eec40*)source);
    }

    int32_t offset = *(int32_t*)((uint8_t*)*(void**)source + 8);
    offset += source->unk14;

    result->unk00 = source->unk08;
    result->unk08 = (uint16_t)source->unk10;
    result->unk0a = (uint16_t)source->unk14;
    result->unk0c = -offset;
}
}   // namespace ns_hkBlockStreamBase_Range_setStartPointExclusive
