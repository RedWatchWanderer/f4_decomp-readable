// Functions of Havok/behavior/behavior/modifier/attribute/hkbAttributeModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x141ecbe30
namespace ns_hkbAttributeModifier_cloneNode {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkbAttributeModifier_ctor(uint64_t, uint64_t);

void hkbAttributeModifier_cloneNode(uint64_t argument1)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x68));
  if (value1 == 0) {
    return;
  }
  hkbAttributeModifier_ctor((uint64_t)(value1), (uint64_t)(argument1));
  return;
}
}   // namespace ns_hkbAttributeModifier_cloneNode

// @f4 0x141ecbe80
namespace ns_hkbAttributeModifier_isValid {
struct IndexList {
    uint8_t unk00[0x58];
    int64_t* indices;
    int32_t count;
};

void hkStringPtr_operator_assign_char(void* context, const char* message);

bool hkbAttributeModifier_isValid(IndexList* list, void* unused, void* context)
{
    int64_t count = list->count;
    int64_t i = 0;
    if (count > 0) {
        int64_t* index = list->indices;
        do {
            if (*(int32_t*)index == -1) {
                hkStringPtr_operator_assign_char(context, "One of the assignment index is unspecified.");
                return false;
            }
            ++i;
            index = index + 1;
        } while (i < count);
    }
    return true;
}
}   // namespace ns_hkbAttributeModifier_isValid

// @f4 0x141ecbed0
namespace ns_hkbAttributeModifier_modify {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x198];
    void* m198; // +0x198
};

void hkbAttributeModifierUtils_modifyInternal(void*, void*);

void hkbAttributeModifier_modify(void* apArg1, Object* apArg2)
{
    hkbAttributeModifierUtils_modifyInternal(apArg1, apArg2->m10->m198);
}
}   // namespace ns_hkbAttributeModifier_modify

// @f4 0x141ecbef0
namespace ns_hkbAttributeModifier_ctor_hkFinishLoadedObjectFlag {
// src: PC_PDB_2019 0x141ecbef0

class hkFinishLoadedObjectFlag
{
public:
    int m_finishing;
};

class hkArrayBase
{
public:
    void* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkbNode
{
public:
    hkbNode(hkFinishLoadedObjectFlag flag);
    virtual ~hkbNode();

    void* m_unk08;
    void* m_unk10;
    void* m_unk18[4];
    void* m_name;
    unsigned char m_unk40[3];
    unsigned char m_nodeType;
};

class hkbModifier : public hkbNode
{
public:
    hkbModifier(hkFinishLoadedObjectFlag flag) : hkbNode(flag) {}

    unsigned char m_unk44[0x14];
};

class hkbAttributeModifier : public hkbModifier
{
public:
    hkbAttributeModifier(hkFinishLoadedObjectFlag flag);

    hkArrayBase m_assignments;
};

hkbAttributeModifier::hkbAttributeModifier(hkFinishLoadedObjectFlag flag)
    : hkbModifier(flag)
{
    if (flag.m_finishing)
        m_nodeType = 0x41;
}
}   // namespace ns_hkbAttributeModifier_ctor_hkFinishLoadedObjectFlag

// @f4 0x141ecbfc0
namespace ns_hkArray_hkbAttributeModifier_Assignment_hkContainerHeapAllocator_dtor {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // hkContainerHeapAllocator::s_alloc
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    void clear() { m_size = 0; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    hkResult reserve(int n) {
        const int cap = this->getCapacity();
        if (cap < n) {
            int cc = (n < 2 * cap) ? 2 * cap : n;
            return hkArrayUtil::_reserve(Allocator::get(), this, cc, sizeof(T));
        }
        return hkResult(0);
    }
    ~hkArray();
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkbAttributeModifier { public: struct Assignment { int m_attributeIndex; float m_attributeValue; }; };

// src: PC_PDB_2019 0x141ecbfc0
template <>
hkArray<hkbAttributeModifier::Assignment, hkContainerHeapAllocator>::~hkArray() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_hkbAttributeModifier_Assignment_hkContainerHeapAllocator_dtor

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
