// Functions of Havok/behavior/behavior/modifier/attribute/hkbAttributeModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141ecc030
namespace ns_hkbAttributeModifier_dtor {
struct hkContainerHeapAllocator
{
    virtual void firstSlot();
    virtual void secondSlot();
    virtual void thirdSlot();
    virtual void fourthSlot();
    virtual void bufFree(void* apData, int aByteCount);
};

extern hkContainerHeapAllocator hkContainerHeapAllocator_s_alloc;

inline hkContainerHeapAllocator& GetAllocator() { return hkContainerHeapAllocator_s_alloc; }

struct Object
{
    char pad00[0x58];
    void* m_data;               // 0x58
    int m_size;                 // 0x60
    int m_capacityAndFlags;     // 0x64
};

void hkbNode_dtor(Object* self);

void hkbAttributeModifier_dtor(Object* self)
{
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0)
        GetAllocator().bufFree(self->m_data, 8 * (self->m_capacityAndFlags & 0x3fffffff));
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
    hkbNode_dtor(self);
}
}   // namespace ns_hkbAttributeModifier_dtor

// @f4 0x141ecc090
namespace ns_hkbAttributeModifier_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkbAttributeModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbAttributeModifier_operator_new

// @f4 0x141ecc0c0
namespace ns_hkbAttributeModifier_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkbAttributeModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbAttributeModifier_operator_delete

// @f4 0x141ecc110
namespace ns_hkArray_operator_assign_hkbAttributeModifier {
struct hkResult
{
    hkResult() throw() {}
    int m_enum;
};

class hkMemoryAllocator;

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};

struct hkbAttributeModifier
{
    struct Assignment
    {
        int m_attributeIndex;
        float m_attributeValue;
    };
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

template <typename T>
class hkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }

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

    T* m_data;              // 0x00
    int m_size;             // 0x08
    int m_capacityAndFlags; // 0x0c
};

struct hkContainerHeapAllocator {};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray& operator=(const hkArray& a);
};

// src: PC_PDB_2019 0x141ecc110
template <>
hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>&
hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>::operator=(const hkArray& a)
{
    typedef hkbAttributeModifier::Assignment T;
    const int n = a.m_size;
    const int common = n > this->m_size ? this->m_size : n;
    this->_reserve(hkContainerHeapAllocator_s_alloc, n);
    const T* src = a.m_data;
    T* dst = this->m_data;
    for (int i = 0; i < common; ++i)
        dst[i] = src[i];
    const T* srcTail = a.m_data + common;
    T* tail = this->m_data + common;
    const int rest = n - common;
    for (int i = 0; i < rest; ++i) {
        T* p = &tail[i];
        if (p)
            *p = srcTail[i];
    }
    this->m_size = n;
    return *this;
}
}   // namespace ns_hkArray_operator_assign_hkbAttributeModifier

// @f4 0x141ecc2a0
namespace ns_hkArrayBase_hkbAttributeModifier_Assignment_clearAndDeallocate {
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

void hkArrayBase_hkbAttributeModifier_Assignment_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hkbAttributeModifier_Assignment_clearAndDeallocate

// @f4 0x141ecc300
namespace ns_hkArrayBase_hkbAttributeModifier_Assignment_reserve {
struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot* slot, void* key, HashTable* table, int capacity, int mode);

HashSlot* hkArrayBase_hkbAttributeModifier_Assignment_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbAttributeModifier_Assignment_reserve

// @f4 0x141ecc360
namespace ns_hkArray_clearAndDeallocate_hkbAttributeModifier {
// The heap every array's block comes from: an object with a virtual free entry.
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object hkContainerHeapAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_clearAndDeallocate_hkbAttributeModifier(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_clearAndDeallocate_hkbAttributeModifier

// @f4 0x141ecc3f0
namespace ns_hkArrayBase_hkbAttributeModifier_Assignment_copyFromArray {
class hkMemoryAllocator;
struct hkResult { hkResult() {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int elemSize);
};
class hkbAttributeModifier {
public:
    struct Assignment {
        int m_attributeIndex;
        float m_attributeValue;
    };
};
template <typename T>
class hkArrayBase {
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    int getSize() const { return m_size; }
    void reserve(hkMemoryAllocator& alloc, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            const int cap2 = 2 * cap;
            const int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }
    hkArrayBase& copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase& a);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
namespace hkArrayUtilT {
template <typename T>
inline void copy(T* dst, const T* src, int n) {
    for (int i = 0; i < n; ++i)
        dst[i] = src[i];
}
template <typename T>
inline void constructWithArray(T* dst, int n, const T* src) {
    for (int i = 0; i < n; ++i)
        new (dst + i) T(src[i]);
}
}

// src: PC_PDB_2019 0x141ecc3f0
template <>
hkArrayBase<hkbAttributeModifier::Assignment>& hkArrayBase<hkbAttributeModifier::Assignment>::copyFromArray(hkMemoryAllocator& alloc, const hkArrayBase<hkbAttributeModifier::Assignment>& a) {
    const int newSize = a.getSize();
    const int copiedSize = newSize > m_size ? m_size : newSize;
    reserve(alloc, newSize);
    hkArrayUtilT::copy(m_data, a.m_data, copiedSize);
    hkArrayUtilT::constructWithArray(m_data + copiedSize, newSize - copiedSize, a.m_data + copiedSize);
    m_size = newSize;
    return *this;
}
}   // namespace ns_hkArrayBase_hkbAttributeModifier_Assignment_copyFromArray
