// Functions of Havok/physics/physics/classes/reflections/hknpMaterialPaletteReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "shared/hkbEventBase.h"
#include "shared/hkbEventProperty.h"
#include "hknpCollisionTypes.h"
#include "types/hkbEventPayload.h"

// @f4 0x141e06730  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hknpMaterialDescriptor {
// src: PC_PDB_2019 0x141e06730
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

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void getClassType();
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

// src: PC_PDB_2019 0x141e06730
template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~T();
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
	hkStringPtr m_str;
	RefHolder m_ref;
	char m_tail[8];
};

template void hkArrayUtil::destruct<Elem>(Elem* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hknpMaterialDescriptor

// @f4 0x141e06800  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hknpMaterialDescriptor_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141e06800
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void blockAlloc();
	virtual void blockFree();
	virtual void bufAlloc();
	virtual void bufFree(void* p, int numBytes);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;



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
	hkStringPtr m_str;
	RefHolder m_ref;
	char m_tail[8];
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

// src: PC_PDB_2019 0x141e06800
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
		alloc.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
	}
	m_data = 0;
	m_capacityAndFlags = 0x80000000;
}
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hknpMaterialDescriptor_hkContainerHeapAllocator_dtor

// @f4 0x141e06a90  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpMaterialDescriptor_clearAndDeallocate {
class hkStringPtr
{
public:
    ~hkStringPtr();

    const char* m_stringAndFlag;
};
class hknpRefMaterial : public hkReferencedObject
{
};
struct hknpMaterialDescriptor
{
    hkStringPtr               m_name;
    hkRefPtr<hknpRefMaterial> m_material;
    hknpMaterialId            m_materialId;
};
}   // namespace ns_hkArrayBase_hknpMaterialDescriptor_clearAndDeallocate
template void hkArrayBase<ns_hkArrayBase_hknpMaterialDescriptor_clearAndDeallocate::hknpMaterialDescriptor>::_clearAndDeallocate(hkMemoryAllocator&);

// @f4 0x141e06b80  Havok/common/base/container/array/hkarray.inl:90
namespace ns_hkArrayBase_hknpMaterialDescriptor_clear {
class hknpRefMaterial : public hkReferencedObject
{
};
struct hknpMaterialDescriptor
{
    hkStringPtr               m_name;
    hkRefPtr<hknpRefMaterial> m_material;
    hknpMaterialId            m_materialId;
};
}   // namespace ns_hkArrayBase_hknpMaterialDescriptor_clear
template void hkArrayBase<ns_hkArrayBase_hknpMaterialDescriptor_clear::hknpMaterialDescriptor>::clear();

// @f4 0x141e06c50  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_hknpMaterialDescriptor {
class hkStringPtr
{
public:
	void* m_ptr;

	~hkStringPtr();
};
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void getClassType();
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
struct hknpMaterialDescriptor
{
	hkStringPtr m_str;
	RefHolder m_ref;
	char m_tail[8];
};
}   // namespace ns_hkArray_clearAndDeallocate_hknpMaterialDescriptor
// src: PC_PDB_2019 0x141e06c50
template void hkArray<ns_hkArray_clearAndDeallocate_hknpMaterialDescriptor::hknpMaterialDescriptor, hkContainerHeapAllocator>::clearAndDeallocate();
