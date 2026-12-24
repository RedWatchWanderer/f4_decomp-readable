// Functions of Havok/animation/animation/animation/splinecompressed/hkaSplineCompressedAnimationCtor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141eca260
namespace ns_hkArray_float_hkContainerHeapAllocator_ctor_int {
class Object_141ecc360;

// The heap every buffer's block comes from.
class Allocator;

extern Object_141ecc360 hkContainerHeapAllocator_s_alloc;

// The heap's interface as this function uses it: a virtual buffer request that
// takes the wanted byte count and writes back the byte count it handed out.
class BufferHeap {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void* unk18(int& byteCount);
};

// A block of 32-bit items with its item count and its capacity, whose top bit
// says the block is not the array's to free.
struct ItemArray {
    enum { kNotOwned = 0x80000000 };

    // Requests room for count items; count comes back as the room really given.
    static uint32_t* Allocate(BufferHeap& heap, int& count)
    {
        int byteCount = count * static_cast<int>(sizeof(uint32_t));
        uint32_t* block = static_cast<uint32_t*>(heap.unk18(byteCount));
        count = byteCount / static_cast<int>(sizeof(uint32_t));
        return block;
    }

    uint32_t* data;
    int size;
    int capacityAndFlags;
};

// Builds an array of count items in a block from the heap and returns it.
ItemArray* hkArray_float_hkContainerHeapAllocator_ctor(ItemArray* array, int count)
{
    array->data = 0;
    array->size = 0;
    array->capacityAndFlags = static_cast<int>(ItemArray::kNotOwned);
    int size = count;
    uint32_t* block = count != 0
        ? ItemArray::Allocate(*reinterpret_cast<BufferHeap*>(reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc)), count)
        : 0;
    array->size = size;
    array->data = block;
    array->capacityAndFlags = count != 0 ? count : static_cast<int>(ItemArray::kNotOwned);
    return array;
}
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_ctor_int

// @f4 0x141eca370
namespace ns_hkArray_dtor_hkaSplineCompressedAnimationCtor {
// src: PC_PDB_2019 0x141eca370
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

struct Elem
{
	char m_pad[28];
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

// src: PC_PDB_2019 0x141eca370
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_dtor_hkaSplineCompressedAnimationCtor

// @f4 0x141eca3e0
namespace ns_hkaSplineCompressedAnimation_PerTrackCompressionParams_dtor {
class Object_141ecc360;

class MemoryAllocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Block {
    void* data;
    uint32_t size;
    uint32_t capacity;
};

struct TripleArray {
    Block blocks[3];
};

extern Object_141ecc360 hkContainerHeapAllocator_s_alloc;

static inline MemoryAllocator* Allocator()
{
    return reinterpret_cast<MemoryAllocator*>(reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
}

static inline void ClearBlock(Block* block, uint32_t itemSize)
{
    uint32_t capacity = block->capacity;
    block->size = 0;
    if ((int)capacity >= 0)
        Allocator()->unk20(block->data, (capacity & 0x3fffffff) * itemSize);
    block->data = 0;
    block->capacity = 0x80000000;
}

void hkaSplineCompressedAnimation_PerTrackCompressionParams_dtor(TripleArray* array)
{
    ClearBlock(&array->blocks[2], 4);
    ClearBlock(&array->blocks[1], 4);
    ClearBlock(&array->blocks[0], 28);
}
}   // namespace ns_hkaSplineCompressedAnimation_PerTrackCompressionParams_dtor

// @f4 0x141eca4c0
namespace ns_hkArrayBase_clearAndDeallocate_hkaSplineCompressedAnimationCtor {
// Havok's array base: storage, size and capacity with a "do not deallocate" flag; the allocator is passed
// to every operation that allocates or frees.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);

    template <class T>
    void _bufFree(T* p, int numElements) { bufFree(p, numElements * int(sizeof(T))); }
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

template <class T>
class hkArrayBase
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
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
__forceinline void hkArrayBase<T>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<T>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkaSplineCompressedAnimation
{
public:
    struct TrackCompressionParams
    {
    public:
        int unk00;
        int unk04;
        int unk08;
        int unk0C;
        int unk10;
        int unk14;
        int unk18;
    };
};

// src: PC_PDB_2019 0x141eca4c0
template <>
void hkArrayBase<hkaSplineCompressedAnimation::TrackCompressionParams>::_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        alloc._bufFree<hkaSplineCompressedAnimation::TrackCompressionParams>(m_data, getCapacity());
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_clearAndDeallocate_hkaSplineCompressedAnimationCtor

// @f4 0x141eca520
namespace ns_hkArrayBase_hkaSplineCompressedAnimation_TrackCompressionParams_pushBack {
struct Object
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct EntryArray_141eca520
{
    Object* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, EntryArray_141eca520* array, int itemSize);

void hkArrayBase_hkaSplineCompressedAnimation_TrackCompressionParams_pushBack(EntryArray_141eca520* array, void* lock, const Object* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x1c);

    Object* slot = &array->data[array->size];
    if (slot != 0)
        *slot = *entry;

    ++array->size;
}
}   // namespace ns_hkArrayBase_hkaSplineCompressedAnimation_TrackCompressionParams_pushBack

// @f4 0x141eca610
namespace ns_hkArray_clearAndDeallocate_hkaSplineCompressedAnimationCtor {
// src: PC_PDB_2019 0x141eca610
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

struct Elem
{
	char m_pad[28];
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

// src: PC_PDB_2019 0x141eca610
template <typename T, typename A>
void hkArray<T, A>::clearAndDeallocate()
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

template void hkArray<Elem, hkContainerHeapAllocator>::clearAndDeallocate();
}   // namespace ns_hkArray_clearAndDeallocate_hkaSplineCompressedAnimationCtor

// @f4 0x141eca680
namespace ns_hkArray_pushBack_hkaSplineCompressedAnimation_TrackCompressionParams {
struct EntryArray_141eca520;
class Object_141ecc360;

struct Object_141eca680
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct EntryArray_141eca680
{
    Object_141eca680* data;
    int32_t size;
    uint32_t capacityBits;
};

extern Object_141ecc360 hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,EntryArray_141eca520*,int);

void hkArray_pushBack_hkaSplineCompressedAnimation_TrackCompressionParams(EntryArray_141eca680* array, const Object_141eca680* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (EntryArray_141eca520*)array, 0x1c);

    Object_141eca680* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_hkArray_pushBack_hkaSplineCompressedAnimation_TrackCompressionParams
