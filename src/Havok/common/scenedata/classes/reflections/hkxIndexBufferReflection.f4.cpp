// Functions of Havok/common/scenedata/classes/reflections/hkxIndexBufferReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141a977b0
namespace ns_hkxIndexBuffer_dtor {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void bufFree(void* p, int numBytes);  // 20
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

template <class T, class Allocator = hkContainerHeapAllocator> class hkArray
{
public:
	enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };
	~hkArray()
	{
		m_size = 0;
		if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
			Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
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

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
	uint32_t m_memSizeAndRefCount;  // 08
};

class __declspec(novtable) hkxIndexBuffer : public hkReferencedObject
{
public:
	virtual ~hkxIndexBuffer();

	uint64_t unk10;                    // 10
	hkArray<uint16_t> m_indices16;     // 18
	hkArray<uint32_t> m_indices32;     // 28
};

// src: PC_PDB_2019 0x141a977b0
hkxIndexBuffer::~hkxIndexBuffer()
{
}
}   // namespace ns_hkxIndexBuffer_dtor
