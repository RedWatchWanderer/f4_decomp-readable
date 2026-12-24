// Functions of Havok/common/serialize/classes/reflections/hkRootLevelContainerReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>

// @f4 0x14174c720
namespace ns_hkRootLevelContainer_dtor {
// src: PC_PDB_2019 0x14174c720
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

	~hkStringPtr() throw();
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
	hkStringPtr m_a;
	hkStringPtr m_b;
	RefHolder m_ref;
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x14174c720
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
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkRootLevelContainer_dtor

// @f4 0x14174c860
namespace ns_hkRootLevelContainer_scalar_deleting_dtor {
// hkRootLevelContainer holds a heap array of named variants. // src: PDB 1.10.155
class hkRootLevelContainer
{
public:
    class NamedVariant
    {
    public:
        hkStringPtr m_name;      // src: PDB 1.10.155
        hkStringPtr m_className; // src: PDB 1.10.155
        hkRefVariant m_variant;  // src: PDB 1.10.155
    };

    hkArray<NamedVariant, hkContainerHeapAllocator> m_namedVariants; // src: PDB 1.10.155
};

void* hkRootLevelContainer_scalar_deleting_dtor(hkRootLevelContainer* object, unsigned int flags)
{
    object->m_namedVariants.clearAndDeallocate();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(object, sizeof(hkRootLevelContainer));
    }
    return object;
}
}   // namespace ns_hkRootLevelContainer_scalar_deleting_dtor
