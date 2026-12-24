// Functions of shared/havok/CellHfCollision in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>
#include <new>
#include "BSTArray.h"
#include <windows.h>

// @f4 0x140060020
namespace ns_hkArrayBase_hknpConstraintCinfo_clear {
// src: PC_PDB_2019 0x140060020

class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void Pad1();
    virtual void Pad2();
    virtual void deleteThis() const;

    mutable uint16_t m_referenceCount;
    uint16_t m_memSizeAndFlags;

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long oldVal;
            long newVal;
            do {
                oldVal = *reinterpret_cast<const long*>(&m_referenceCount);
                newVal = (oldVal & ~0xFFFF) | ((oldVal - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint16_t*>(&m_referenceCount)), newVal, oldVal) != oldVal);
            if ((newVal & 0xFFFF) == 0) {
                deleteThis();
            }
        }
    }
};

template <class T>
class hkRefPtr {
public:
    ~hkRefPtr() {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hknpConstraintCinfo {
public:
    hkRefPtr<hkReferencedObject> m_constraintData;
    uint64_t m_unk08;
    uint64_t m_unk10;
};

template <class T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clear();
};

template <>
void hkArrayBase<hknpConstraintCinfo>::clear() {
    hknpConstraintCinfo* p = m_data;
    for (int i = m_size - 1; i >= 0; --i) {
        p[i].~hknpConstraintCinfo();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hknpConstraintCinfo_clear

// @f4 0x1400600d0
namespace ns_hkArrayBase_hknpMaterial_clear {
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
    // src: PC_PDB_2019 0x1400600d0
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hknpMaterial
{
public:
    hkStringPtr m_name;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};


template void hkArrayBase<hknpMaterial>::clear();
}   // namespace ns_hkArrayBase_hknpMaterial_clear

// @f4 0x140060140
namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060140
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

// src: PC_PDB_2019 0x140060140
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

// src: PC_PDB_2019 0x140060140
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

template void hkArray<unsigned short, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1400601a0
namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_clearAndDeallocate {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Object_1400601a0 {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Object_1400601a0 hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_unsigned_int_hkContainerHeapAllocator_clearAndDeallocate(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Object_1400601a0* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_unsigned_int_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140060200
namespace ns_hkArray_clearAndDeallocate_CellHfCollision {
// src: PC_PDB_2019 0x140060200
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

	~hkArray()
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
};

namespace hknpMinMaxQuadTree
{
	struct MinMaxLevel
	{
		hkArray<int, hkContainerHeapAllocator> m_nodes;
		char m_pad[8];
	};
}

template <typename T, typename A>
class hkArray2
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x140060200
template <typename T, typename A>
void hkArray2<T, A>::clearAndDeallocate()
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

template void hkArray2<hknpMinMaxQuadTree::MinMaxLevel, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_CellHfCollision

// @f4 0x1400603a0
namespace ns_hkArray_hknpMotionCinfo_hkContainerHeapAllocator_clearAndDeallocate {
// addr: 0x1400603a0
// src: reasoned name

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

struct Buffer {
    void* data;
    uint32_t field08;
    int32_t count;
};


void hkArray_hknpMotionCinfo_hkContainerHeapAllocator_clearAndDeallocate(Buffer* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 0x70;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hknpMotionCinfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140060400
namespace ns_hkArray_clearAndDeallocate_CellHfCollision_2 {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
};

namespace hkArrayUtil
{
// Destroys n elements, last first.
template <class T>
__forceinline void destruct(T* ptr, int numElements)
{
    for (int i = numElements - 1; i >= 0; --i)
        ptr[i].~T();
}
}

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

// src: PC_PDB_2019 0x140060400
template <>
void hkArray<hkRefPtr<const hkReferencedObject>, hkContainerHeapAllocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        hkContainerHeapAllocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(hkRefPtr<const hkReferencedObject>));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArray_clearAndDeallocate_CellHfCollision_2

// @f4 0x1400604d0
namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400604d0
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
	void clearAndDeallocate();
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

template void hkArray<hknpConstraintCinfo, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hknpConstraintCinfo_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1400605a0
namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1400605a0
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

struct Elem
{
	hkStringPtr m_str;
	char m_pad[0x48];

	~Elem() {}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	void clearAndDeallocate();
};

// src: PC_PDB_2019 0x1400605a0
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
template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140060630
namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x140060630 (twin 0x140060630)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f[8];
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
}   // namespace ns_hkArray_hknpMotionProperties_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x140060870
namespace ns_hknpBSHeightFieldShape_getQuadInfoAt {
namespace
{
	// Only the members this function uses. Field names are guesses.
	class hknpBSHeightFieldShape
	{
	public:
		virtual void getQuadInfoAt(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut) const;

		uint64_t uiUnknown08;   // meaning unknown
		uint64_t uiUnknown10;   // meaning unknown
		uint64_t uiUnknown18;   // meaning unknown
		uint64_t uiUnknown20;   // meaning unknown
		uint64_t uiUnknown28;   // meaning unknown
		uint64_t uiUnknown30;   // meaning unknown
		uint64_t uiUnknown38;   // meaning unknown
		uint64_t uiUnknown40;   // meaning unknown
		uint64_t uiUnknown48;   // meaning unknown
		uint64_t uiUnknown50;   // meaning unknown
		uint64_t uiUnknown58;   // meaning unknown
		uint64_t uiUnknown60;   // meaning unknown
		uint64_t uiUnknown68;   // meaning unknown
		uint64_t uiUnknown70;   // meaning unknown
		uint64_t uiUnknown78;   // meaning unknown
		uint64_t uiUnknown80;   // meaning unknown
		uint64_t uiUnknown88;   // meaning unknown
		uint64_t uiUnknown90;   // meaning unknown
		uint64_t uiUnknown98;   // meaning unknown
		uint64_t uiUnknownA0;   // meaning unknown
		uint64_t uiUnknownA8;   // meaning unknown
		uint64_t uiUnknownB0;   // meaning unknown
		uint64_t uiUnknownB8;   // meaning unknown
		uint64_t uiUnknownC0;   // meaning unknown
		uint64_t uiUnknownC8;   // meaning unknown
		uint64_t uiUnknownD0;   // meaning unknown
		uint64_t uiUnknownD8;   // meaning unknown
		uint64_t uiUnknownE0;   // meaning unknown
		uint64_t uiUnknownE8;   // meaning unknown
		float* pHeights;              // 0xF0, row-major height samples (guess)
		unsigned short* pShapeTags;   // 0xF8, per-sample shape tags, may be null (guess)
		int iMaxZ;                    // 0x100, highest z index (guess)
		float fBaseHeight;            // 0x104 (guess)
		int iWidth;                   // 0x108, samples per row (guess)

		float GetClampedHeight(int x, int z) const
		{
			int clampedX = hkMath::clamp(x, 0, iWidth - 1);
			int clampedZ = hkMath::clamp(z, 0, iMaxZ);
			return fBaseHeight + pHeights[clampedX + (iMaxZ - clampedZ) * iWidth];
		}
	};

	// src: PC_PDB_2019 0x140060870
	void hknpBSHeightFieldShape::getQuadInfoAt(int x, int z, hkVector4f* heightOut, unsigned short* shapeTagOut, unsigned int* triangleFlipOut) const
	{
		heightOut->set(GetClampedHeight(x, z), GetClampedHeight(x + 1, z), GetClampedHeight(x, z + 1), GetClampedHeight(x + 1, z + 1));
		if (pShapeTags)
		{
			int tagX = hkMath::clamp(x, 0, iWidth - 1);
			int tagZ = hkMath::clamp(z, 0, iMaxZ);
			*shapeTagOut = pShapeTags[tagX + (iMaxZ - tagZ) * iWidth];
		}
		*triangleFlipOut = 0;
	}
}
}   // namespace ns_hknpBSHeightFieldShape_getQuadInfoAt

// @f4 0x140060ac0
namespace ns_hknpHeightFieldShape_getType {
// hknpHeightFieldShape::getType  // src: PC_PDB_2019 0x140060ac0

struct hknpShapeType
{
	enum Enum
	{
		SHAPE_TYPE_HEIGHTFIELD = 9
	};
};

struct hknpHeightFieldShape
{
	virtual hknpShapeType::Enum getType() const;
};

hknpShapeType::Enum hknpHeightFieldShape::getType() const
{
	return hknpShapeType::SHAPE_TYPE_HEIGHTFIELD;
}
}   // namespace ns_hknpHeightFieldShape_getType

// @f4 0x140060ad0
namespace ns_hkAabb_includeAabb {
// src: PDB 1.10.155 (names and layouts of this function and its classes)


struct hkAabb
{
    __m128 m_min;
    __m128 m_max;

    void includeAabb(const hkAabb& aabb);
};

void hkAabb::includeAabb(const hkAabb& aabb)
{
    m_min = _mm_min_ps(m_min, aabb.m_min);
    m_max = _mm_max_ps(m_max, aabb.m_max);
}
}   // namespace ns_hkAabb_includeAabb

// @f4 0x140060af0
namespace ns_hkHandle_unsigned_int_2147483647_hknpMotionIdBaseDiscriminant_invalid {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkHandle_unsigned_int_2_hknpMotionIdBaseDiscriminant_invalid(Object* apArg1)
{
    apArg1->m0 = 0x7fffffff;
    return apArg1;
}
}   // namespace ns_hkHandle_unsigned_int_2147483647_hknpMotionIdBaseDiscriminant_invalid

// @f4 0x140060b60
namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_pushBack {
// hkArray<hkRefPtr<hkReferencedObject const>, hkContainerHeapAllocator>::pushBack
// src: PDB 1.10.155 0x140060b60

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void addReference() const;

    mutable int16_t m_referenceCount;   // +0x08
    uint16_t m_memSizeAndFlags;         // +0x0a
};

inline void hkReferencedObject::addReference() const
{
    if (m_memSizeAndFlags == 0)
        return;

    uint32_t oldValue;
    uint32_t newValue;
    do
    {
        oldValue = *reinterpret_cast<const uint32_t*>(&m_referenceCount);
        newValue = (oldValue & 0xffff0000) | ((oldValue + 1) & 0xffff);
    }
    while (static_cast<uint32_t>(_InterlockedCompareExchange(
               reinterpret_cast<long*>(&m_referenceCount),
               static_cast<long>(newValue),
               static_cast<long>(oldValue))) != oldValue);
}

template <class T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}
    hkRefPtr(const hkRefPtr& rhs)
    {
        if (rhs.m_pntr)
            rhs.m_pntr->addReference();
        m_pntr = rhs.m_pntr;
    }

    T* m_pntr;
};

class hkMemoryAllocator;

class hkContainerHeapAllocator
{
};

struct hkArrayUtil
{
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int sizeElem);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <class T, class Allocator>
class hkArray
{
public:
    void pushBack(const T& value);

    T* m_data;                 // +0x00
    int m_size;                // +0x08
    int m_capacityAndFlags;    // +0x0c
};

typedef hkArray<hkRefPtr<const hkReferencedObject>, hkContainerHeapAllocator> hkRefPtrArray;

template <>
void hkRefPtrArray::pushBack(const hkRefPtr<const hkReferencedObject>& value)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkRefPtr<const hkReferencedObject>));

    hkRefPtr<const hkReferencedObject>* slot = &m_data[m_size];
    if (slot)
        new (slot) hkRefPtr<const hkReferencedObject>(value);

    ++m_size;
}
}   // namespace ns_hkArray_hkRefPtr_hkReferencedObject_hkContainerHeapAllocator_pushBack

// @f4 0x140060bf0
namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_pushBack {
class Object_1400601a0;

struct Object_140060bf0
{
    uint8_t data[0x50];
};

struct EntryArray
{
    Object_140060bf0* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Object_1400601a0 hkContainerHeapAllocator_s_alloc;

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);
void hknpMaterial_ctor_hknpMaterial(Object_140060bf0* dest, const Object_140060bf0* src);

void hkArray_hknpMaterial_hkContainerHeapAllocator_pushBack(EntryArray* array, const Object_140060bf0* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, array, 0x50);

    Object_140060bf0* slot = array->data + array->size;
    if (slot != 0)
        hknpMaterial_ctor_hknpMaterial(slot, entry);

    array->size++;
}
}   // namespace ns_hkArray_hknpMaterial_hkContainerHeapAllocator_pushBack

// @f4 0x140060c70
namespace ns_hkRefPtr_hkObjectResource_setAndDontIncrementRefCount {
class hkReferencedObject {
public:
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

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x140060c70
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkObjectResource_setAndDontIncrementRefCount

// @f4 0x140060ce0
namespace ns_hkRefPtr_hknpShape_setAndDontIncrementRefCount_CellHfCollision {
class hkReferencedObject {
public:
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

    void removeReference() const {
        if (m_memSizeAndFlags != 0) {
            long* word = const_cast<long*>(&m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if (static_cast<uint16_t>(newVal) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteObj();
            }
        }
    }
};

struct Obj : public hkReferencedObject {};

template <typename T>
class hkRefPtr {
public:
    T* m_pntr;
    void setAndDontIncrementRefCount(T* e);
};

// src: PC_PDB_2019 0x140060ce0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hknpShape_setAndDontIncrementRefCount_CellHfCollision

// @f4 0x140060d70
namespace ns_hknpShape_setProperty {
struct TlsBlock {
    uint8_t unk00[0x58];
    void* unk58;
};

struct TlsAllocator {
    virtual void* unk00();
    virtual void* unk08(uint32_t size);
};

extern DWORD hkMemoryRouter_s_memoryRouter;

void* hkRefCountedProperties_ctor_void(void* object);
void hkRefCountedProperties_addPropertyInternal(void* object, uint16_t index, void* value, int unused);

void hknpShape_setProperty(void* self, uint16_t index, void* value)
{
    if (*(void**)((uint8_t*)self + 0x20) == 0)
    {
        TlsBlock* tls = (TlsBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        TlsAllocator* allocator = (TlsAllocator*)tls->unk58;
        void* object = allocator->unk08(0x10);
        if (object)
            object = hkRefCountedProperties_ctor_void(object);
        *(void**)((uint8_t*)self + 0x20) = object;
    }
    hkRefCountedProperties_addPropertyInternal(*(void**)((uint8_t*)self + 0x20), index, value, 0);
}
}   // namespace ns_hknpShape_setProperty
