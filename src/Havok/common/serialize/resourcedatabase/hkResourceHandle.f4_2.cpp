// Functions of Havok/common/serialize/resourcedatabase/hkResourceHandle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x141ef90c0
namespace ns_hkContainerResourceMap_ctor {
// src: PC_PDB_2019 0x141ef90c0
extern "C" void* hkContainerTempAllocator_s_alloc[];
extern "C" void* hkContainerHeapAllocator_s_alloc[];

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
    virtual void* bufAlloc(int& reqNumBytesInOut) = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct hkStringMapOperations {};
struct hkContainerHeapAllocator {};

template <typename K, typename V>
class hkCachedHashMap {
public:
    unsigned long long m_fields[3];
    hkCachedHashMap(K ops);
    void insert(unsigned long long key, unsigned long long val);
};

struct hkStringBuf;

class hkResourceHandle {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual void v3() {}
    virtual void v4() {}
    virtual const char* getName(hkStringBuf& buf) const = 0;
};

template <typename T, typename Alloc = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags((int)0x80000000) {}
    __forceinline ~hkArray() {
        m_size = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3fffffff) * (int)sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = (int)0x80000000;
    }
};

struct hkStringBuf {
    char* m_string;
    int m_length;
    int m_capacityAndFlags;
    char m_storage[128];

    hkStringBuf() {
        m_capacityAndFlags = (int)0x80000080;
        m_string = m_storage;
        m_length = 1;
        m_storage[0] = 0;
    }
    __forceinline ~hkStringBuf() {
        m_length = 0;
        if (m_capacityAndFlags >= 0) {
            ((hkMemoryAllocator*)hkContainerTempAllocator_s_alloc)->bufFree(
                m_string, m_capacityAndFlags & 0x3fffffff);
        }
    }
};

class hkResourceContainer {
public:
    void findAllResourceRecursively(hkArray<hkResourceHandle*, hkContainerHeapAllocator>& out);
};

class hkContainerResourceMap {
public:
    hkCachedHashMap<hkStringMapOperations, hkContainerHeapAllocator> m_map;

    hkContainerResourceMap(hkResourceContainer* container);
    virtual ~hkContainerResourceMap() {}
};

hkContainerResourceMap::hkContainerResourceMap(hkResourceContainer* container)
    : m_map(hkStringMapOperations()) {
    hkArray<hkResourceHandle*> handles;
    container->findAllResourceRecursively(handles);
    for (int i = 0; i < handles.m_size; ++i) {
        hkResourceHandle* h = handles.m_data[i];
        hkStringBuf buf;
        const char* name = h->getName(buf);
        m_map.insert((unsigned long long)name, (unsigned long long)h);
    }
}
}   // namespace ns_hkContainerResourceMap_ctor

// @f4 0x141ef9410
namespace ns_hkArrayUtil_destruct_hkMemoryResourceHandle_ExternalLink {
// src: PC_PDB_2019 0x0x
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

class hkSignal
{
public:
	void* m_pThis;

	void destroy();
};

struct hkStringMapOperations
{
};

template <typename OPS, typename ALLOC>
class hkCachedHashMap
{
public:
	~hkCachedHashMap();

	char m_pad[24];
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

// src: PC_PDB_2019 0x0x
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

struct Elem
{
	hkStringPtr m_a;
	hkStringPtr m_b;

	~Elem() {}
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkMemoryResourceHandle_ExternalLink

// @f4 0x141ef99b0
namespace ns_hkArray_dtor_hkResourceHandle {
// src: PC_PDB_2019 0x141ef99b0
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

namespace hkMemoryResourceHandle
{
	struct ExternalLink
	{
	public:
		hkStringPtr m_name;
		hkStringPtr m_value;

		~ExternalLink() {}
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
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141ef99b0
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

// src: PC_PDB_2019 0x141ef99b0
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template hkArray<hkMemoryResourceHandle::ExternalLink, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_dtor_hkResourceHandle

// @f4 0x141efa4b0
namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_clearAndDeallocate {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);           // 0x20
};

class hkStringPtr
{
public:
    ~hkStringPtr();
    const char* m_stringAndFlag;
};

struct hkMemoryResourceHandle
{
    struct ExternalLink
    {
        hkStringPtr m_memberName;
        hkStringPtr m_externalId;
    };
};

template <class T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;                  // 0x00
    int m_size;                 // 0x08
    int m_capacityAndFlags;     // 0x0C
};

// src: PC_PDB_2019 0x141efa4b0
template <>
void hkArrayBase<hkMemoryResourceHandle::ExternalLink>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    hkMemoryResourceHandle::ExternalLink* data = m_data;
    for (int i = m_size - 1; i >= 0; --i)
        data[i].~ExternalLink();
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkMemoryResourceHandle::ExternalLink));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_clearAndDeallocate

// @f4 0x141efa9d0
namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_clear {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
    template<typename T>
    inline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }
}

template<typename T>
class hkArrayBase
{
public:
    // src: PC_PDB_2019 0x141efa9d0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

namespace hkMemoryResourceHandle { struct ExternalLink
{
    hkStringPtr m_string00;
    hkStringPtr m_string08;
};
}

template void hkArrayBase<hkMemoryResourceHandle::ExternalLink>::clear();
}   // namespace ns_hkArrayBase_hkMemoryResourceHandle_ExternalLink_clear

// @f4 0x141efac00
namespace ns_hkArray_clearAndDeallocate_hkResourceHandle {
// src: PC_PDB_2019 0x141efac00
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

namespace hkMemoryResourceHandle
{
	struct ExternalLink
	{
	public:
		hkStringPtr m_name;
		hkStringPtr m_value;

		~ExternalLink() {}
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
	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x141efac00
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

// src: PC_PDB_2019 0x141efac00
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template void hkArray<hkMemoryResourceHandle::ExternalLink, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkResourceHandle
