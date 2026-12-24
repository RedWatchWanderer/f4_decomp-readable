// Functions of Umbra/Array in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <stddef.h>
#include <string.h>
namespace Umbra { class OutOfMemoryException {}; }

// @f4 0x1428f2000
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_pushBack {
namespace Umbra
{
// src: RTTI
class OutOfMemoryException {};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t bytes, const char* info);
    virtual void deallocate(void* memory);
};

class RuntimeTomeGenerator
{
public:
    struct PortalCoordinatePair
    {
        int x;
        int y;
    };

    struct PortalBounds
    {
        PortalBounds& operator=(const PortalBounds& other)
        {
            minCoord = other.minCoord;
            maxCoord = other.maxCoord;
            return *this;
        }

        PortalCoordinatePair minCoord;
        PortalCoordinatePair maxCoord;
    };

    struct ExternalPortal
    {
        ExternalPortal()
        {
            bounds.minCoord.x = 0x7fffffff;
            bounds.minCoord.y = 0x7fffffff;
            bounds.maxCoord.x = -0x7fffffff;
            bounds.maxCoord.y = -0x7fffffff;
        }

        int uiUnknown00;
        int uiUnknown04;
        PortalBounds bounds;
        int uiUnknown18;
    };
};

template <class T>
class Array
{
public:
    bool pushBack(const T& item);

private:
    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};
}

void Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_copyElements(Umbra::RuntimeTomeGenerator::ExternalPortal* destination,
                   const Umbra::RuntimeTomeGenerator::ExternalPortal* source, int count);

// src: reasoned (Umbra::Array<T>::pushBack, appending an ExternalPortal element)
template <>
bool Umbra::Array<Umbra::RuntimeTomeGenerator::ExternalPortal>::pushBack(
    const Umbra::RuntimeTomeGenerator::ExternalPortal& item)
{
    typedef Umbra::RuntimeTomeGenerator::ExternalPortal Portal;
    const int newSize = m_size + 1;
    const int oldSize = m_size;
    if (newSize > m_capacity)
    {
        const int doubled = newSize * 2;
        int minimum = 16;
        const int& capacity = minimum >= doubled ? minimum : doubled;
        const int newCapacity = capacity;
        const size_t headerSize = 16;
        char* block = static_cast<char*>(m_allocator->allocate(
            newCapacity * sizeof(Portal) + headerSize, 0));
        if (!block)
            throw Umbra::OutOfMemoryException();

        *reinterpret_cast<int*>(block) = newCapacity;
        Portal* replacement = reinterpret_cast<Portal*>(block + headerSize);
        for (int i = 0; i < newCapacity; ++i)
            new (replacement + i) Portal;

        m_capacity = newCapacity;
        if (replacement)
        {
            if (m_data)
            {
                if (m_size)
                {
                    const int& count = m_size <= newSize ? m_size : newSize;
                    Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_copyElements(replacement, m_data, count);
                }
                if (m_data)
                    m_allocator->deallocate(reinterpret_cast<char*>(m_data) - headerSize);
            }
            m_data = replacement;
        }
    }

    m_size = newSize;
    m_data[oldSize] = item;
    return true;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_pushBack

// @f4 0x1428f2170
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_pushBack {
struct ValueRecord48_1428f2170
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct RecordArray_1428f2170
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    int32_t count;
};

bool Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_update(RecordArray_1428f2170* array, int32_t newCount, uint8_t flag, int32_t extra, uint8_t init);

bool Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_pushBack(RecordArray_1428f2170* array, const ValueRecord48_1428f2170* value)
{
    int32_t index = array->count;
    Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_update(array, index + 1, 1, 0, 0);
    ValueRecord48_1428f2170* slot = (ValueRecord48_1428f2170*)((char*)0 + 0);
    slot = reinterpret_cast<ValueRecord48_1428f2170*>(array->unk08) + index;
    slot->unk00 = value->unk00;
    slot->unk08 = value->unk08;
    slot->unk10 = value->unk10;
    slot->unk18 = value->unk18;
    slot->unk20 = value->unk20;
    slot->unk28 = value->unk28;
    return true;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_pushBack

// @f4 0x1428f21f0
namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_pushBack {
// Appends one element to an Umbra array of heap blocks, growing it (doubled, at least 16) when full;
// throws when out of memory.

namespace Umbra
{
class RuntimeStructBuilder
{
public:
    struct HeapBlock
    {
        void* memory;
        int size;
        int used;
        void* next;
    };
};

void Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_copyElements(RuntimeStructBuilder::HeapBlock* destination, const RuntimeStructBuilder::HeapBlock* source, int count);

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool pushBack(const T& element);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_copyElements(data, m_data, min2(m_size, newSize));
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f21f0
template <class T> bool Array<T>::pushBack(const T& element)
{
    int index = m_size;
    update(m_size + 1, true, false, false);
    m_data[index] = element;
    return true;
}

template bool Array<RuntimeStructBuilder::HeapBlock>::pushBack(const RuntimeStructBuilder::HeapBlock& element);
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_pushBack

// @f4 0x1428f2310
namespace ns_Umbra_Array_pushBack {
// Appends one element to an Umbra array of k-d tree splits, growing it (doubled, at least 16) when full;
// throws when out of memory.

namespace Umbra
{
class Allocator;

template <class A> class RuntimeSpatialSubdivision
{
public:
    struct KDSplit
    {
        int axis;
        float position;
    };
    struct Node
    {
        unsigned int left;
        unsigned int right;
    };
};

class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool pushBack(const T& element);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f2310
template <class T> bool Array<T>::pushBack(const T& element)
{
    int index = m_size;
    update(m_size + 1, true, false, false);
    m_data[index] = element;
    return true;
}

template bool Array<RuntimeSpatialSubdivision<Allocator>::KDSplit>::pushBack(const RuntimeSpatialSubdivision<Allocator>::KDSplit& element);
}
}   // namespace ns_Umbra_Array_pushBack

// @f4 0x1428f2430
namespace ns_Umbra_Array_Umbra_Portal_pushBack {
namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t bytes, const char* info);
    virtual void deallocate(void* allocation);
};

class Portal
{
public:
    Portal()
        : m_unk00(0)
        , m_unk04(0)
        , m_unk08(0)
        , m_unk0C(0)
    {
    }

    uint32_t m_unk00;
    uint32_t m_unk04;
    uint32_t m_unk08;
    uint32_t m_unk0C;
};

template <class T>
inline const T& min(const T& a, const T& b)
{
    return a <= b ? a : b;
}

template <class T>
inline const T& max(const T& a, const T& b)
{
    return a <= b ? b : a;
}

class Base
{
protected:
    template <class T>
    T* newArray(void* mem, int count)
    {
        const size_t headerSize = 16;
        *reinterpret_cast<int*>(mem) = count;
        T* ptr = reinterpret_cast<T*>(reinterpret_cast<char*>(mem) + headerSize);
        // Q14: Guarding the signed count in a ptrdiff_t local before the != 0 countdown loop keeps
        // the signed jle entry check and dec/jne back-edge while matching the rbx/rdi/rbp/r12 assignment.
        ptrdiff_t remaining = count;
        if (remaining > 0)
        {
            for (T* slot = ptr; remaining != 0; --remaining, ++slot)
                new (slot) T;
        }
        return ptr;
    }

    template <class T>
    void deleteArray(T* ptr)
    {
        const size_t headerSize = 16;
        if (ptr)
            m_allocator->deallocate(reinterpret_cast<char*>(ptr) - headerSize);
    }

    Allocator* m_allocator;
};
}

void Umbra_Array_Umbra_Portal_copyElements(Umbra::Portal* destination, const Umbra::Portal* source, int count);

namespace Umbra
{
template <class T>
class Array : public Base
{
public:
    bool pushBack(const T& elem);

private:
    bool update(int newSize, bool copy, bool shrink, bool exact)
    {
        if (newSize == 0 && shrink)
        {
            deleteArray(m_data);
            m_data = 0;
            m_capacity = 0;
            m_size = 0;
            return true;
        }
        if (newSize > m_capacity || (shrink && newSize < m_capacity))
        {
            int newCap;
            if (exact)
            {
                newCap = newSize;
            }
            else
            {
                int dblCap = newSize * 2;
                int minCap = 16;
                newCap = max(dblCap, minCap);
            }
            const size_t headerSize = 16;
            void* mem = m_allocator->allocate(newCap * sizeof(T) + headerSize, 0);
            if (!mem)
                throw OutOfMemoryException();
            T* newData = newArray<T>(mem, newCap);
            m_capacity = newCap;
            if (newData)
            {
                if (m_data)
                {
                    if (copy && m_size)
                        Umbra_Array_Umbra_Portal_copyElements(newData, m_data, min(m_size, newSize));
                    deleteArray(m_data);
                }
                m_data = newData;
            }
        }
        m_size = newSize;
        return true;
    }

    T* m_data;
    int m_capacity;
    int m_size;
};

// src: reasoned (alphabetical sibling of Umbra::Array<Portal>::reset/resize/update at 0x1428f3530/0x1428f39f0/0x1428f5eb0)
template <>
bool Array<Portal>::pushBack(const Portal& elem)
{
    int oldSize = m_size;
    if (update(m_size + 1, true, false, false))
    {
        m_data[oldSize] = elem;
        return true;
    }
    return false;
}
}
}   // namespace ns_Umbra_Array_Umbra_Portal_pushBack

// @f4 0x1428f2ba0
namespace ns_Umbra_Array_int_release {
struct BlockAllocator {
    virtual bool Allocate(uint32_t, uint32_t) = 0;
    virtual bool Reallocate(uint32_t, uint32_t, uint32_t, uint32_t, uint32_t) = 0;
    virtual void Deallocate(void* block) = 0;
};
struct BlockHolder {
    BlockAllocator* allocator;
    void* block;
    uint64_t field10;
    void Umbra_Array_int_release();
};
void BlockHolder::Umbra_Array_int_release() {
    if (block) allocator->Deallocate((char*)block - 0x10);
    memset(&block, 0, sizeof(void*) + sizeof(uint64_t));
}
}   // namespace ns_Umbra_Array_int_release

// @f4 0x1428f2bd0
namespace ns_Umbra_Array_unsigned_int_release {
// The managed block carries a 0x10-byte header before the data pointer handed out to callers.
struct IReleaseFunctor {
    virtual void allocate() = 0;
    virtual void reallocate() = 0;
    virtual void release(char* block) = 0;   // vtable slot +0x10
};

struct OwnedBlock {
    IReleaseFunctor* functor;   // +0x00
    char* data;                 // +0x08
    void* tail;                 // +0x10
};

// Umbra_Array_unsigned_int_release: release the owned block if present, then clear both bookkeeping fields.
void Umbra_Array_unsigned_int_release(OwnedBlock* self)
{
    if (self->data) {
        self->functor->release(self->data - 0x10);
    }
    memset(static_cast<char*>(static_cast<void*>(self)) + 8, 0, 16);
}
}   // namespace ns_Umbra_Array_unsigned_int_release

// @f4 0x1428f2c00
namespace ns_Umbra_Array_int_release_2 {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c00(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_int_release_2

// @f4 0x1428f2c30
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_release {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c30(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_EmptyTile_release

// @f4 0x1428f2c60
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_release {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c60(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_ExternalPortal_release

// @f4 0x1428f2c90
namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_release {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2c90(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeTomeGenerator_GeneratorTile_release

// @f4 0x1428f2cc0
namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_release {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2cc0(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeStructBuilder_HeapBlock_release

// @f4 0x1428f2cf0
namespace ns_Umbra_Array_release {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2cf0(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_release

// @f4 0x1428f2d20
namespace ns_Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_release {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2d20(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_RuntimeSpatialSubdivision_Umbra_Allocator_Node_release

// @f4 0x1428f2d50
namespace ns_Umbra_Array_Umbra_DataPtr_release {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2d50(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_DataPtr_release

// @f4 0x1428f2d80
namespace ns_Umbra_Array_Umbra_Portal_release {
class BufferAllocator
{
public:
    virtual ~BufferAllocator();
    virtual void* Allocate(unsigned __int64 size);
    virtual void Free(void* block);
};

// A buffer whose block starts with a 0x10-byte header in front of the data pointer.
struct AllocatorBuffer
{
    BufferAllocator* allocator;
    char* data;
    unsigned __int64 size;
};

// src: reasoned name (frees the buffer block through its allocator and clears it)
void* AllocatorBuffer_Release_1428f2d80(AllocatorBuffer* buffer)
{
    if (buffer->data)
        buffer->allocator->Free(buffer->data - 0x10);
    buffer->data = 0;
    buffer->size = 0;
    return 0;
}
}   // namespace ns_Umbra_Array_Umbra_Portal_release

// @f4 0x1428f2f40
namespace ns_Umbra_Array_int_reset {
// Resets an Umbra array of integers to a new size without keeping its contents (reallocated to exactly that
// size when it does not fit); throws when out of memory.

namespace Umbra
{
class OutOfMemoryException
{
};

class Allocator
{
public:
    virtual ~Allocator();
    virtual void* allocate(size_t size, const char* info);
    virtual void deallocate(void* memory);
};

template <class T> class Array
{
public:
    bool reset(int newSize);

private:
    bool update(int newSize, bool keepContents, bool allowShrink, bool exact);

    template <class V> static const V& max2(const V& a, const V& b)
    {
        return a >= b ? a : b;
    }

    template <class V> static const V& min2(const V& a, const V& b)
    {
        return a <= b ? a : b;
    }

    Allocator* m_allocator;
    T* m_data;
    int m_capacity;
    int m_size;
};

template <class T> bool Array<T>::update(int newSize, bool keepContents, bool allowShrink, bool exact)
{
    if (newSize == 0 && allowShrink)
    {
        if (m_data)
            m_allocator->deallocate((char*)m_data - 16);
        m_data = 0;
        m_capacity = 0;
        m_size = 0;
        return true;
    }
    if (newSize > m_capacity || (allowShrink && newSize < m_capacity))
    {
        int capacity = exact ? newSize : max2(16, newSize * 2);
        void* memory = m_allocator->allocate(capacity * sizeof(T) + 16, 0);
        if (!memory)
            throw OutOfMemoryException();
        T* data = (T*)((char*)memory + 16);
        *(int*)memory = capacity;
        m_capacity = capacity;
        if (data)
        {
            if (m_data)
            {
                if (keepContents && m_size)
                {
                    int count = min2(m_size, newSize);
                    T* source = m_data;
                    for (int i = 0; i < count; i++)
                        data[i] = source[i];
                }
                if (m_data)
                    m_allocator->deallocate((char*)m_data - 16);
            }
            m_data = data;
        }
    }
    m_size = newSize;
    return true;
}

// src: PDB 1.10.155 0x1428f2f40
template <class T> bool Array<T>::reset(int newSize)
{
    return update(newSize, false, false, true);
}

template bool Array<int>::reset(int newSize);
}
}   // namespace ns_Umbra_Array_int_reset

// @f4 0x1428f2fd0
namespace ns_Umbra_Array_unsigned_int_reset {
class Allocator {
public:
    virtual void Unk00();
    virtual void* Allocate(size_t size, uint32_t flags);
    virtual void Free(void* memory);
};

struct CountedHeader {
    int32_t count;
    int32_t unk04;
    uint64_t unk08;
};

struct IntBuffer {
    bool Umbra_Array_unsigned_int_reset(int32_t count);

    Allocator* allocator;
    int32_t* data;
    int32_t capacity;
    int32_t size;
};

namespace Umbra {
class OutOfMemoryException {
};
}

// Grows the buffer to hold count values and sets the size.
bool IntBuffer::Umbra_Array_unsigned_int_reset(int32_t count) {
    if (count > capacity) {
        CountedHeader* header = static_cast<CountedHeader*>(allocator->Allocate(count * sizeof(int32_t) + sizeof(CountedHeader), 0));
        if (!header) {
            throw Umbra::OutOfMemoryException();
        }
        header->count = count;
        capacity = count;
        int32_t* values = reinterpret_cast<int32_t*>(header + 1);
        if (values) {
            if (data) {
                allocator->Free(reinterpret_cast<CountedHeader*>(data) - 1);
            }
            data = values;
        }
    }
    size = count;
    return true;
}
}   // namespace ns_Umbra_Array_unsigned_int_reset
