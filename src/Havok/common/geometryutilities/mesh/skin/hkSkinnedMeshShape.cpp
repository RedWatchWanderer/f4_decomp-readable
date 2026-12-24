// Functions of Havok/common/geometryutilities/mesh/skin/hkSkinnedMeshShape in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <cstdint>
#include <new>
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>

// @f4 0x141f59050
namespace ns_hkArrayBase_hkMeshShape_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hkMeshShape_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hkMeshShape_clearAndDeallocate

// @f4 0x141f590b0
namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_clearAndDeallocate {
// _clearAndDeallocate: empties an array of 16-byte entries that each hold a reference-counted object pointer, releasing each
// reference from the last entry to the first, and gives the buffer back to the given allocator unless the array does
// not own it.
// Written after the Havok 2014.1.0 SDK headers (hkArrayBase, hkArrayUtil, hkRefPtr, hkReferencedObject,
// hkMemoryAllocator), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until
// include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkBaseObject.h
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;

class hkReferencedObject : public hkBaseObject
{
public:
    virtual const hkClass* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }

    void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            long* addr = reinterpret_cast<long*>(const_cast<uint32_t*>(&m_memSizeAndRefCount));
            uint32_t oldVal, newVal;
            do
            {
                oldVal = *addr;
                newVal = (oldVal & 0xFFFF0000) | (((oldVal & 0xFFFF) - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(addr, newVal, oldVal) != (long)oldVal);

            if ((newVal & 0xFFFF) == 0)
                deleteThisReferencedObject();
        }
    }

    uint32_t m_memSizeAndRefCount;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkRefPtr.h and .inl
template <class TYPE>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    TYPE* m_pntr;
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            static_cast<T*>(t)[i].~T();
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = (int)0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void _clearAndDeallocate(hkMemoryAllocator& alloc);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T>
void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
    {
        int numBytes = getCapacity() * sizeof(T);
        alloc.bufFree(m_data, numBytes);
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

struct Entry
{
    hkRefPtr<hkReferencedObject> object;
    uint8_t unknown008[0x8];
};

template void hkArrayBase<Entry>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_clearAndDeallocate

// @f4 0x141f59180
namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSet_clearAndDeallocate {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141f59180)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArrayBase {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void _clearAndDeallocate(hkMemoryAllocator& a) {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            a.bufFree(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArrayBase<Elem>;
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSet_clearAndDeallocate

// @f4 0x141f591e0
namespace ns_hkArrayBase_hkSkinnedMeshShape_Part_clearAndDeallocate {
// src: PC_PDB_2019 0x141f591e0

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
        alloc->blockFree(self->m_data, static_cast<int32_t>((self->m_capacityAndFlags & 0x3FFFFFFFu) * 48u));
    }
    self->m_data = nullptr;
    self->m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_Part_clearAndDeallocate

// @f4 0x141f59290
namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSet_expandOne {
struct IntArray_141f59770;

struct IntArray_141f59290
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};
void hkArrayUtil_reserveMore(void*,IntArray_141f59770*,uint32_t);

int32_t* hkArrayBase_hkSkinnedMeshShape_BoneSet_expandOne(IntArray_141f59290* array, void* lock)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (IntArray_141f59770*)array, 4);

    return array->data + array->size++;
}
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSet_expandOne

// @f4 0x141f59350
namespace ns_hkArrayBase_hkMeshShape_reserve {
struct HashSlot_141f544f0;
struct HashTable_141f544f0;

struct HashSlot_141f59350
{
    uint32_t value;
};

struct HashTable_141f59350
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_141f544f0*,void*,HashTable_141f544f0*,int,int);

HashSlot_141f59350* hkArrayBase_hkMeshShape_reserve(HashTable_141f59350* table, HashSlot_141f59350* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141f544f0*)slot, key, (HashTable_141f544f0*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkMeshShape_reserve

// @f4 0x141f593a0
namespace ns_hkArrayBase_hkMeshShape_setSize {
// src: PC_PDB_2019 0x141f593a0


class hkMeshShape;

class hkMemoryAllocator
{
public:
	virtual ~hkMemoryAllocator();
};

struct hkResult
{
	enum Result
	{
		RESULT_OK = 0,
		RESULT_FAILURE = 1
	};

	hkResult(Result r = RESULT_OK) : m_result(r) {}
	hkResult(const hkResult& other) : m_result(other.m_result) {}

	Result m_result;
};

class hkArrayUtil
{
public:
	static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int n, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
	void _setSize(hkMemoryAllocator& alloc, int n);

	int getAllocatedSize() const { return m_capacityAndFlags & 0x3fffffff; }

private:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

template <>
void hkArrayBase<hkMeshShape const*>::_setSize(hkMemoryAllocator& alloc, int n)
{
	const int capacity = getAllocatedSize();
	if (capacity < n)
	{
		int newCapacity = n;
		if (newCapacity < capacity * 2)
			newCapacity = capacity * 2;
		hkArrayUtil::_reserve(alloc, this, newCapacity, sizeof(hkMeshShape const*));
	}
	m_size = n;
}
}   // namespace ns_hkArrayBase_hkMeshShape_setSize

// @f4 0x141f59400
namespace ns_hkSkinnedMeshShape_addBoneSection {
// Empty stub: returns immediately without touching any state.
void hkSkinnedMeshShape_addBoneSection() {
}
}   // namespace ns_hkSkinnedMeshShape_addBoneSection

// @f4 0x141f59410
namespace ns_hkSkinnedMeshShape_addBoneSet {
uint16_t& hkSkinnedMeshShape_addBoneSet(void* location, uint16_t& value)
{
    value = 0xffff;
    return value;
}
}   // namespace ns_hkSkinnedMeshShape_addBoneSet

// @f4 0x141f59420
namespace ns_hkSkinnedMeshShape_addPart {
// Empty stub: returns immediately without touching any state.
void hkSkinnedMeshShape_addPart() {
}
}   // namespace ns_hkSkinnedMeshShape_addPart

// @f4 0x141f59430
namespace ns_hkArrayBase_hkSkinnedMeshShape_Part_begin {
struct Obj
{
    void* f;
    void* hkArrayBase_hkSkinnedMeshShape_Part_begin();
};

void* Obj::hkArrayBase_hkSkinnedMeshShape_Part_begin()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_Part_begin

// @f4 0x141f59440
namespace ns_hkArrayBase_hkMeshShape_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_hkMeshShape_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_hkMeshShape_clear

// @f4 0x141f59450
namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_clear {
// src: PC_PDB_2019 0x141f59450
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

namespace hkSkinnedMeshShape
{
	struct BoneSection
	{
		hkReferencedObject* m_ptr;
		char m_pad[8];

		~BoneSection()
		{
			if (m_ptr != 0)
				m_ptr->removeReference();
			m_ptr = 0;
		}
	};
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clear();
};

// src: PC_PDB_2019 0x141f59450
template <typename T>
void hkArrayBase<T>::clear()
{
	T* pData = m_data;
	for (int i = m_size - 1; i >= 0; --i)
		pData[i].~T();
	m_size = 0;
}

template class hkArrayBase<hkSkinnedMeshShape::BoneSection>;
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_clear

// @f4 0x141f59520
namespace ns_hkArray_hkMeshShape_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x141f59520)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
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
}   // namespace ns_hkArray_hkMeshShape_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141f59580
namespace ns_hkArray_clearAndDeallocate_hkSkinnedMeshShape {
// src: PC_PDB_2019 0x141f59580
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

struct Elem
{
	hkReferencedObject* m_ref;
	char m_tail[8];

	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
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

// src: PC_PDB_2019 0x141f59580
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
}   // namespace ns_hkArray_clearAndDeallocate_hkSkinnedMeshShape

// @f4 0x141f59650
namespace ns_hkArray_clearAndDeallocate_hkSkinnedMeshShape_2 {
// src: PC_PDB_2019 0x140060630 (twin 0x141f59650)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint32_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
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
}   // namespace ns_hkArray_clearAndDeallocate_hkSkinnedMeshShape_2

// @f4 0x141f596b0
namespace ns_hkArray_clearAndDeallocate_hkSkinnedMeshShape_3 {
// src: PC_PDB_2019 0x1400653a0 (twin 0x141f596b0)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[6];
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
}   // namespace ns_hkArray_clearAndDeallocate_hkSkinnedMeshShape_3

// @f4 0x141f59770
namespace ns_hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHeapAllocator_expandOne {
struct IntArray_141f59770
{
    int32_t* data;
    int32_t size;
    uint32_t flags;
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lockBase, IntArray_141f59770* array, uint32_t allocatorTag);

int32_t* hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHeapAllocator_expandOne(IntArray_141f59770* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 4);

    int64_t index = (int64_t)(int32_t)array->size;
    int32_t* slot = array->data + index;
    array->size = (int32_t)array->size + 1;
    return slot;
}
}   // namespace ns_hkArray_hkSkinnedMeshShape_BoneSet_hkContainerHeapAllocator_expandOne

// @f4 0x141f59800
namespace ns_hkSkinnedMeshShape_getName {
// BGSActionData virtual slot 2: returns zero.
class BGSActionData {
public:
    virtual int hkSkinnedMeshShape_getName();
};

int BGSActionData::hkSkinnedMeshShape_getName() {
    return 0;
}
}   // namespace ns_hkSkinnedMeshShape_getName

// @f4 0x141f59810
namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_getSize {
struct Obj
{
    char pad[8];
    int f;
    int hkArrayBase_hkSkinnedMeshShape_BoneSection_getSize();
};

int Obj::hkArrayBase_hkSkinnedMeshShape_BoneSection_getSize()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSection_getSize

// @f4 0x141f59820
namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSet_getSize {
struct Obj
{
    char pad[8];
    int f;
    int hkArrayBase_hkSkinnedMeshShape_BoneSet_getSize();
};

int Obj::hkArrayBase_hkSkinnedMeshShape_BoneSet_getSize()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_BoneSet_getSize

// @f4 0x141f59830
namespace ns_hkArrayBase_hkSkinnedMeshShape_Part_getSize {
struct Obj
{
    char pad[8];
    int f;
    int hkArrayBase_hkSkinnedMeshShape_Part_getSize();
};

int Obj::hkArrayBase_hkSkinnedMeshShape_Part_getSize()
{
    return f;
}
}   // namespace ns_hkArrayBase_hkSkinnedMeshShape_Part_getSize

// @f4 0x141f59840
namespace ns_hkHandle_invalid {
struct Object;

struct Object
{
    unsigned short m0; // +0x0
};


Object* hkHandle_invalid(Object* apArg1)
{
    apArg1->m0 = 0xffff;
    return apArg1;
}
}   // namespace ns_hkHandle_invalid

// @f4 0x141f59850
namespace ns_hkSkinnedMeshShape_Part_less {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    unsigned short m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned short m10; // +0x10
};


bool hkSkinnedMeshShape_Part_less(Object2* apArg1, Object* apArg2)
{
    return (apArg1->m10 < apArg2->m10);
}
}   // namespace ns_hkSkinnedMeshShape_Part_less

// @f4 0x141f59860
namespace ns_hkArray_hkSkinnedMeshShape_Part_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
};

class hkSkinnedMeshShape
{
public:
    __declspec(align(16)) struct Part
    {
        uint8_t m_data[0x30];
    };
};

template <class Element>
class hkArrayBase
{
protected:
    Element* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class Element, class Allocator>
class hkArray : public hkArrayBase<Element>
{
public:
    void pushBack(const Element& e);
};

// src: PC_PDB_2019 0x141f59860
template <>
void hkArray<hkSkinnedMeshShape::Part, hkContainerHeapAllocator>::pushBack(const hkSkinnedMeshShape::Part& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
    {
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkSkinnedMeshShape::Part));
    }
    new (m_data + m_size) hkSkinnedMeshShape::Part(e);
    ++m_size;
}
}   // namespace ns_hkArray_hkSkinnedMeshShape_Part_hkContainerHeapAllocator_pushBack

// @f4 0x141f598d0
namespace ns_hkSkinnedMeshShape_setName {
// Empty stub: returns immediately without touching any state.
void hkSkinnedMeshShape_setName() {
}
}   // namespace ns_hkSkinnedMeshShape_setName

// @f4 0x141f598e0
namespace ns_hkArray_hkMeshShape_hkContainerHeapAllocator_setSize {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141f598e0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x141f598e0
template <>
void hkArray<Elem, Alloc_141f598e0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141f598e0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_hkMeshShape_hkContainerHeapAllocator_setSize

// @f4 0x141f59940
namespace ns_hkSkinnedMeshShape_sortParts {
// Empty stub: returns immediately without touching any state.
void hkSkinnedMeshShape_sortParts() {
}
}   // namespace ns_hkSkinnedMeshShape_sortParts

// @f4 0x141f59950
namespace ns_hkRefPtr_hkMeshShape_val_hkSkinnedMeshShape {
struct Obj
{
    __int64 f;
    __int64 hkRefPtr_hkMeshShape_val_hkSkinnedMeshShape();
};

__int64 Obj::hkRefPtr_hkMeshShape_val_hkSkinnedMeshShape()
{
    return f;
}
}   // namespace ns_hkRefPtr_hkMeshShape_val_hkSkinnedMeshShape

// @f4 0x141f59960
namespace ns_hkHandle_value_hkSkinnedMeshShape {
struct Obj
{
    unsigned short f;
    unsigned short hkHandle_value_hkSkinnedMeshShape();
};

unsigned short Obj::hkHandle_value_hkSkinnedMeshShape()
{
    return f;
}
}   // namespace ns_hkHandle_value_hkSkinnedMeshShape
