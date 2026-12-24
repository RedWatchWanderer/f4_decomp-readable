// Functions of bshavok/BSClothUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stddef.h>
#include <windows.h>

// @f4 0x141db4500
namespace ns_hclTransformSet_notifyEndAccess {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};

Arg1* hclTransformSet_notifyEndAccess(void*, Arg1* apArg1)
{
	apArg1->u0 = 0;
	return apArg1;
}
}   // namespace ns_hclTransformSet_notifyEndAccess

// @f4 0x141db4510
namespace ns_hclBuffer_notifyInactive {
struct Arg1;

struct Arg1
{
	unsigned int u0;
};

Arg1* hclBuffer_notifyInactive(void*, Arg1* apArg1)
{
	apArg1->u0 = 0;
	return apArg1;
}
}   // namespace ns_hclBuffer_notifyInactive

// @f4 0x141db4520
namespace ns_hclInstantiationUtil_postInstantiate {
class hclInstantiationUtil;

// src: RTTI (slot 9 of hclInstantiationUtil's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclInstantiationUtil_postInstantiate(hclInstantiationUtil* object)
{
}
}   // namespace ns_hclInstantiationUtil_postInstantiate

// @f4 0x141db4530
namespace ns_hclInstantiationUtil_preInstantiate {
class hclInstantiationUtil;

// src: RTTI (slot 8 of hclInstantiationUtil's vtable, shared with 1 other vtables); the function's name is not known. It does nothing (an empty virtual function).
void hclInstantiationUtil_preInstantiate(hclInstantiationUtil* object)
{
}
}   // namespace ns_hclInstantiationUtil_preInstantiate

// @f4 0x141db4540
namespace ns_hkArray_unsigned_short_hkContainerTempAllocator_pushBack {
extern char hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserveMore(void* allocator, void* array, int elemSize);

static inline void ConstructWithCopy(uint16_t* p, int n, const uint16_t& t) { for (int i = 0; i < n; ++i) p[i] = t; }
struct Array
{
    uint16_t* data;             // 0x00
    int size;                   // 0x08
    uint32_t capacityAndFlags;  // 0x0c

    void hkArray_unsigned_short_hkContainerTempAllocator_pushBack(const uint16_t* value);
};

void Array::hkArray_unsigned_short_hkContainerTempAllocator_pushBack(const uint16_t* value)
{
    if (size == (int)(capacityAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerTempAllocator_s_alloc, this, 2);
    ConstructWithCopy(data + size, 1, *value);
    ++size;
}
}   // namespace ns_hkArray_unsigned_short_hkContainerTempAllocator_pushBack

// @f4 0x141db45a0
namespace ns_hkArray_unsigned_short_hkContainerTempAllocator_reserve {
uint64_t hkArrayUtil_reserve(uint64_t, uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char hkContainerTempAllocator_s_alloc[];

uint64_t hkArray_unsigned_short_hkContainerTempAllocator_reserve(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    if (!(static_cast<int32_t>((value1 & 0x3fffffff)) >= static_cast<int32_t>(static_cast<uint32_t>(arg3)))) {
        hkArrayUtil_reserve(arg2, reinterpret_cast<uintptr_t>(hkContainerTempAllocator_s_alloc), arg1, (static_cast<int32_t>(static_cast<uint32_t>(arg3)) < static_cast<int32_t>(((value1 & 0x3fffffff) + (value1 & 0x3fffffff)))) ? ((value1 & 0x3fffffff) + (value1 & 0x3fffffff)) : static_cast<uint32_t>(arg3), 2);
        return arg2;
    }
    *reinterpret_cast<uint32_t*>(arg2) = 0;
    return arg2;
}
}   // namespace ns_hkArray_unsigned_short_hkContainerTempAllocator_reserve

// @f4 0x141db4600
namespace ns_hkArray_setSize_BSClothUtils {
struct hkMemoryAllocator;

// Heap allocator shared by Havok containers.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkResult
{
	hkResult() {}

	int m_enum;
};

// hkArrayUtil::_reserve: grows an array's block to the requested capacity.
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

// Array with the capacity's top two bits used as flags (a negative capacity means the block is not owned).
template <class T>
struct hkArrayBase
{
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(0x80000000) {}

	int getCapacity() const
	{
		return m_capacityAndFlags & 0x3fffffff;
	}
};

struct hkContainerHeapAllocator
{
};

template <class T, class Allocator>
struct hkArray : public hkArrayBase<T>
{
	void setSize(int size);
};

// Bit set stored in an array of 32-bit words.
struct hkBitField
{
	hkBitField() : m_numBits(0) {}

	hkArray<unsigned int, hkContainerHeapAllocator> m_words;
	int m_numBits;
};

struct hclTransformSetUsage
{
	// Which transforms are read, read before being written, and written.
	struct TransformTracker
	{
		hkBitField m_read;
		hkBitField m_readBeforeWrite;
		hkBitField m_written;
	};
};

// Default-constructs n trackers in place.
inline void constructTrackers(hclTransformSetUsage::TransformTracker* t, int n)
{
	for (int i = 0; i < n; ++i)
	{
		new (t + i) hclTransformSetUsage::TransformTracker();
	}
}

// hclTransformSetUsage::TransformTracker::~TransformTracker
void hclTransformSetUsage_TransformTracker_dtor(hclTransformSetUsage::TransformTracker* tracker);

// Resizes the array, destroying the trackers past the new size and default-constructing new ones.
// src: PC_PDB_2019 0x141db4600
template <>
void hkArray<hclTransformSetUsage::TransformTracker, hkContainerHeapAllocator>::setSize(int size)
{
	const int cap = getCapacity();
	if (cap < size)
	{
		int cap2 = 2 * cap;
		int newCap = (size < cap2) ? cap2 : size;
		hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCap, sizeof(hclTransformSetUsage::TransformTracker));
	}

	hclTransformSetUsage::TransformTracker* tail = m_data + size;
	for (int i = m_size - size - 1; i >= 0; --i)
	{
		hclTransformSetUsage_TransformTracker_dtor(tail + i);
	}

	constructTrackers(m_data + m_size, size - m_size);
	m_size = size;
}
}   // namespace ns_hkArray_setSize_BSClothUtils

// @f4 0x141db4710
namespace ns_hkArray_hkMatrix4f_hkContainerHeapAllocator_setSize_int_hkMatrix4f {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


class hkVector4f
{
public:
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }

    __m128 m_quad;
};

class hkMatrix4f
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
    hkVector4f m_col3;
};

struct hkContainerHeapAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerHeapAllocator::s_alloc
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)
{
    return hkContainerHeapAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141db4710
    void setSize(int n, const T& fill)
    {
        this->_setSize(Allocator::get(this), n, fill);
    }
};

template void hkArray<hkMatrix4f, hkContainerHeapAllocator>::setSize(int n, hkMatrix4f const& fill);
}   // namespace ns_hkArray_hkMatrix4f_hkContainerHeapAllocator_setSize_int_hkMatrix4f

// @f4 0x141db47c0
namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_setSize_int_hkQsTransformf {
// src: PC_PDB_2019 0x141db47c0 (types)
class hkVector4f
{
public:
    hkVector4f& operator=(const hkVector4f& v) { m_quad = v.m_quad; return *this; }

    __m128 m_quad;
};

class hkQuaternionf
{
public:

    hkVector4f m_vec;
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;   // 00
    hkQuaternionf m_rotation;   // 10
    hkVector4f m_scale;         // 20
};

struct hkResult
{
    hkResult() {}
    int m_enum;
};

class hkMemoryAllocator;

// The container heap allocator instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};

template <class T>
class hkArrayBase
{
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    void setSize(int size, const T& fill);
};

// src: PC_PDB_2019 0x141db47c0
template <>
void hkArray<hkQsTransformf, hkContainerHeapAllocator>::setSize(int size, const hkQsTransformf& fill)
{
    int capacity = m_capacityAndFlags & 0x3FFFFFFF;
    if (capacity < size)
    {
        int doubled = capacity * 2;
        int newCapacity = size < doubled ? doubled : size;
        hkArrayUtil::_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(hkQsTransformf));
    }
    int count = size - m_size;
    hkQsTransformf* dst = m_data + m_size;
    for (int i = 0; i < count; ++i)
        dst[i] = fill;
    m_size = size;
}
}   // namespace ns_hkArray_hkQsTransformf_hkContainerHeapAllocator_setSize_int_hkQsTransformf

// @f4 0x141db4870
namespace ns_BSClothUtils_BSTriShapeBuffer_setupTempBuffer {
struct Arg3;
struct Arg1;

struct Arg3
{
	unsigned __int64 u0;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned int u8;
	unsigned char uc;
	char pad0d[0x3];
	unsigned int u10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);

void BSClothUtils_BSTriShapeBuffer_setupTempBuffer(void*, Arg1* apArg1, unsigned int auiArg2, Arg3* apArg3)
{
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r1 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate((unsigned __int64)((unsigned int)auiArg2) << 4, 0x10, true);
	apArg3->u0 = r1;
	apArg1->u10 = 1;
	apArg1->uc = 0x10;
	apArg1->u8 = (unsigned int)auiArg2;
	apArg1->u0 = 0;
}
}   // namespace ns_BSClothUtils_BSTriShapeBuffer_setupTempBuffer
