// Functions of Havok/common/geometryutilities/mesh/multiplevertexbuffer/hkMultipleVertexBuffer in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <windows.h>

// @f4 0x141f60060
namespace ns_hkMultipleVertexBuffer_unlockVertexBuffers {
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern void* imp_TlsGetValue;

class hkMeshVertexBuffer
{
public:
    unsigned char pad00[0x140];
    hkMeshVertexBuffer* m_lockedElements;
    int m_numVertices;
};

class hkMemoryMeshVertexBuffer
{
public:
    virtual ~hkMemoryMeshVertexBuffer();
};

class hkMultipleVertexBufferLockedElement
{
public:
    hkMeshVertexBuffer* m_buffer;
    hkMemoryMeshVertexBuffer* m_lockedBuffer;
    bool m_isLocked;
};

class hkMultipleVertexBuffer : public hkMeshVertexBuffer
{
protected:
    void _unlockVertexBuffers();
};

// src: PC_PDB_2019 0x141f60060
void hkMultipleVertexBuffer::_unlockVertexBuffers()
{
    __int64 count = m_numVertices;
    if (count > 0)
    {
        int index = 0;
        do
        {
            hkMultipleVertexBufferLockedElement* element = (hkMultipleVertexBufferLockedElement*)((unsigned char*)m_lockedElements + index * 0x18);
            if (element->m_isLocked)
            {
                hkMeshVertexBuffer* buffer = element->m_buffer;
                hkMemoryMeshVertexBuffer* locked = element->m_lockedBuffer;
                void** vtable = *(void***)buffer;
                ((void (__fastcall*)(hkMeshVertexBuffer*, hkMemoryMeshVertexBuffer*))vtable[14])(buffer, locked);
                element->m_isLocked = false;
            }
            hkMemoryMeshVertexBuffer* lockedBuffer = element->m_lockedBuffer;
            if (lockedBuffer)
            {
                void* tls = ((void* (__fastcall*)(unsigned long))imp_TlsGetValue)(hkMemoryRouter_s_memoryRouter);
                void** allocator = *(void***)((unsigned char*)tls + 0x58);
                void** vtable = *(void***)allocator;
                ((void (__fastcall*)(void*, hkMemoryMeshVertexBuffer*, unsigned int))vtable[2])(allocator, lockedBuffer, 0x310);
                element->m_lockedBuffer = 0;
            }
            index++;
            count--;
        } while (count != 0);
    }
}
}   // namespace ns_hkMultipleVertexBuffer_unlockVertexBuffers

// @f4 0x141f606a0
namespace ns_hkArrayUtil_constructWithArray_hkMultipleVertexBuffer_VertexBufferInfo {
typedef signed char hkBool;

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();

    void addReference() const
    {
        if (m_memSizeAndFlags != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                const unsigned long value = static_cast<unsigned long>(oldValue);
                newValue = static_cast<long>((value & 0xffff0000UL) | ((value + 1) & 0xffffUL));
            } while (_InterlockedCompareExchange(
                         &m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

private:
    union
    {
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        mutable volatile long m_memSizeAndRefCount;
    };
};

template <class T>
class hkRefPtr
{
public:
    hkRefPtr(const hkRefPtr& other)
    {
        if (other.m_pntr)
            other.m_pntr->addReference();
        m_pntr = other.m_pntr;
    }

private:
    T* m_pntr;
};

class hkMeshVertexBuffer : public hkReferencedObject
{
public:
    struct LockedVertices;
};

namespace hkMultipleVertexBuffer
{
struct VertexBufferInfo
{
    hkRefPtr<hkMeshVertexBuffer> m_vertexBuffer;
    hkMeshVertexBuffer::LockedVertices* m_lockedVertices;
    hkBool m_isLocked;
};
}

namespace hkTrait
{
template <int Value>
struct TraitBool {};
}

class hkArrayUtil
{
public:
    template <class T>
    static void constructWithArray(T* t, int n, const T* tcopy, hkTrait::TraitBool<0>);
};

// src: PC_PDB_2019 0x141f606a0
template <>
void hkArrayUtil::constructWithArray<hkMultipleVertexBuffer::VertexBufferInfo>(
    hkMultipleVertexBuffer::VertexBufferInfo* t, int n,
    const hkMultipleVertexBuffer::VertexBufferInfo* tcopy, hkTrait::TraitBool<0>)
{
    for (int i = 0; i < n; ++i)
        new (t + i) hkMultipleVertexBuffer::VertexBufferInfo(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkMultipleVertexBuffer_VertexBufferInfo

// @f4 0x141f60730
namespace ns_hkArrayUtil_destruct_hkMultipleVertexBuffer_VertexBufferInfo {
// src: PC_PDB_2019 0x141f60730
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

class hkMemoryAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141f60730
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

class RefHolder
{
public:
	hkReferencedObject* m_p;

	~RefHolder()
	{
		if (m_p != 0)
			m_p->removeReference();
		m_p = 0;
	}
};

struct Elem
{
	RefHolder m_ref;
	char m_pad[0x10];
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkMultipleVertexBuffer_VertexBufferInfo

// @f4 0x141f607d0
namespace ns_hkAlgorithm_quickSortRecursive_hkMultipleVertexBuffer {
// src: PDB 1.10.155

#pragma pack(push, 1)
struct LockedElem { uint8_t b[7]; };
#pragma pack(pop)

template <class T>
static __forceinline void hkSwapB(T& a, T& b) {
    __declspec(align(16)) T t = b;
    b = a;
    a = t;
}

void quickSortRecursive(
    LockedElem* pArr,
    int d,
    int h,
    bool (*cmpLess)(const LockedElem&, const LockedElem&))
{
    int i, j;
    __declspec(align(16)) LockedElem str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                LockedElem& a = pArr[i];
                LockedElem& b = pArr[j];
                __declspec(align(16)) LockedElem t = a;
                a = b;
                b = t;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace ns_hkAlgorithm_quickSortRecursive_hkMultipleVertexBuffer

// @f4 0x141f60b90
namespace ns_hkArray_hkMultipleVertexBuffer_ElementInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141f60b90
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

namespace hkMultipleVertexBuffer
{
	class ElementInfo;
}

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

// src: PC_PDB_2019 0x141f60b90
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

// src: PC_PDB_2019 0x141f60b90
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

template hkArray<hkMultipleVertexBuffer::ElementInfo, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkMultipleVertexBuffer_ElementInfo_hkContainerHeapAllocator_dtor

// @f4 0x141f60bf0
namespace ns_hkArray_dtor_hkMultipleVertexBuffer {
// src: PC_PDB_2019 0x141f60bf0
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

class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};

namespace hkMultipleVertexBuffer
{
	struct LockedElement
	{
	public:
		char m_pad[7];
	};
}

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141f60bf0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
{
	m_size = 0;
	if (m_capacityAndFlags >= 0)
	{
		hkContainerHeapAllocator& alloc = hkContainerHeapAllocator_s_alloc;
		alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<hkMultipleVertexBuffer::LockedElement, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_dtor_hkMultipleVertexBuffer

// @f4 0x141f60c50
namespace ns_hkArray_dtor_hkMultipleVertexBuffer_2 {
// src: PC_PDB_2019 0x141f60c50
class Referenced
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

class hknpConstraintCinfo
{
public:
	Referenced* m_pntr;
	char m_pad[16];

	~hknpConstraintCinfo()
	{
		if (m_pntr != 0)
			m_pntr->removeReference();
		m_pntr = 0;
	}
};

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

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
	void hkArray_dtor_hkMultipleVertexBuffer();
};

template <typename T, typename A>
hkArray<T, A>::~hkArray()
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

template <typename T, typename A>
void hkArray<T, A>::hkArray_dtor_hkMultipleVertexBuffer()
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

template void hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::hkArray_dtor_hkMultipleVertexBuffer();
}   // namespace ns_hkArray_dtor_hkMultipleVertexBuffer_2

// @f4 0x141f60d50
namespace ns_hkRefPtr_hkMemoryMeshVertexBuffer_dtor {
struct hkReferencedObject {
    virtual ~hkReferencedObject();
    virtual void calcContentStatistics();
    virtual void getClassType();
    virtual void deleteObj();
    union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkMemoryMeshVertexBuffer_dtor

// @f4 0x141f60f70
namespace ns_hkMeshVertexBuffer_LockedVertices_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkMeshVertexBuffer_LockedVertices_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x310));
  return;
}
}   // namespace ns_hkMeshVertexBuffer_LockedVertices_operator_new

// @f4 0x141f60fa0
namespace ns_hkMultipleVertexBuffer_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkMultipleVertexBuffer_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkMultipleVertexBuffer_operator_new

// @f4 0x141f60fd0
namespace ns_hkMeshVertexBuffer_LockedVertices_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct WorkItem
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* item, uint32_t size);
};

struct ThreadData
{
    uint8_t unk00[0x58];
    WorkItem* dispatcher;
};

void hkMeshVertexBuffer_LockedVertices_operator_delete(WorkItem* item)
{
    if (item == 0)
        return;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    WorkItem* dispatcher = data->dispatcher;
    dispatcher->unk10(item, 0x310);
}
}   // namespace ns_hkMeshVertexBuffer_LockedVertices_operator_delete
