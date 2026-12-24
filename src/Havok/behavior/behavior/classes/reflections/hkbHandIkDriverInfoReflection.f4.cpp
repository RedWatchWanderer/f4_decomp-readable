// Functions of Havok/behavior/behavior/classes/reflections/hkbHandIkDriverInfoReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>

// @f4 0x1419b59f0
namespace ns_hkbHandIkDriverInfo_dtor {
class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
	virtual void* blockAlloc(int numBytes);
	virtual void blockFree(void* p, int numBytes);
	virtual void* bufAlloc(int& reqNumBytesInOut);
	virtual void bufFree(void* p, int numBytes);
};

// The heap allocator behind hkContainerHeapAllocator (no symbol yet).
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc_global;

struct hkContainerHeapAllocator
{
	struct Allocator
	{
		static hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc_global; }
	};
};

class hkStringPtr
{
public:
	~hkStringPtr();

	const char* m_stringAndFlag;
};

namespace hkArrayUtil
{
	template <typename T>
	__forceinline void destruct(T* t, int numElements)
	{
		for (int i = numElements - 1; i >= 0; --i)
		{
			t[i].~T();
		}
	}
}

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
	enum
	{
		CAPACITY_MASK = 0x3fffffff,
		DONT_DEALLOCATE_FLAG = 0x80000000
	};

	__forceinline ~hkArray()
	{
		clear();
		releaseMemory();
	}

	__forceinline int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

	__forceinline void clear()
	{
		hkArrayUtil::destruct<T>(m_data, m_size);
		m_size = 0;
	}

	__forceinline void releaseMemory()
	{
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
		{
			Allocator::Allocator::get(&m_data).bufFree(m_data, getCapacity() * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	}

	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

class hkBaseObject
{
public:
	virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
	virtual ~hkReferencedObject() {}

	unsigned short m_memSizeAndFlags;
	short m_referenceCount;
};

struct hkbHandIkDriverInfoHand
{
	unsigned char pad00[0x58];
	hkStringPtr m_localFrameName;
};

class __declspec(novtable) hkbHandIkDriverInfo : public hkReferencedObject
{
public:
	virtual ~hkbHandIkDriverInfo();

	hkArray<hkbHandIkDriverInfoHand> m_hands;
};

// src: PC_PDB_2019 0x1419b59f0
hkbHandIkDriverInfo::~hkbHandIkDriverInfo()
{
}
}   // namespace ns_hkbHandIkDriverInfo_dtor
