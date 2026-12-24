// Functions of Havok/behavior/behavior/modifier/evaluateexpression/hkbEvaluateExpressionModifier in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x141ed2130
namespace ns_hkbExpressionData_ctor_hkbExpressionData {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

void hkStringPtr_ctor_hkStringPtr(void*, void*);

void* hkbExpressionData_ctor_hkbExpressionData(Object2* apArg1, Object* apArg2)
{
    hkStringPtr_ctor_hkStringPtr(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    apArg1->m11 = apArg2->m11;
    apArg1->m12 = apArg2->m12;
    return apArg1;
}
}   // namespace ns_hkbExpressionData_ctor_hkbExpressionData

// @f4 0x141ed21b0
namespace ns_hkRefPtr_hkbExpressionDataArray_dtor {
struct hkReferencedObject {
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
};

struct hkRefPtr {
    hkReferencedObject* m_pntr;
    ~hkRefPtr();
};

hkRefPtr::~hkRefPtr() {
    hkReferencedObject* ptr = m_pntr;
    if (ptr && ptr->m_memSizeAndFlags != 0) {
        long oldVal;
        long newVal;
        do {
            oldVal = ptr->m_memSizeAndRefCount;
            newVal = oldVal ^ ((oldVal ^ (oldVal - 1)) & 0xFFFF);
        } while (_InterlockedCompareExchange(&ptr->m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ptr->deleteObj();
        }
    }
    m_pntr = nullptr;
}
}   // namespace ns_hkRefPtr_hkbExpressionDataArray_dtor

// @f4 0x141ed2210
namespace ns_hkbEvaluateExpressionModifier_dtor {
class hkbNode : public hkReferencedObject
{
public:
    virtual ~hkbNode();

    hkUint64 unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
};

class hkbModifier : public hkbNode
{
};

class hkbExpressionDataArray : public hkReferencedObject
{
};

class hkbCompiledExpressionSet : public hkReferencedObject
{
};

class hkbEvaluateExpressionModifier : public hkbModifier
{
public:
    struct InternalExpressionData
    {
        hkInt8 m_assignmentVariableIndex;
        hkInt8 m_assignmentEventIndex;
    };

    void hkbEvaluateExpressionModifier_dtor();

    hkRefPtr<hkbExpressionDataArray> m_expressions;
    hkRefPtr<hkbCompiledExpressionSet> m_compiledExpressionSet;
    hkArray<hkbEvaluateExpressionModifier::InternalExpressionData, hkContainerHeapAllocator> m_internalExpressionsData;
};

// src: PC_PDB_2019 0x141ed2210 (virtual hkbEvaluateExpressionModifier::~hkbEvaluateExpressionModifier, as its teardown)
void hkbEvaluateExpressionModifier::hkbEvaluateExpressionModifier_dtor()
{
    m_internalExpressionsData.clearAndDeallocate();
    m_compiledExpressionSet.~hkRefPtr<hkbCompiledExpressionSet>();
    m_expressions.~hkRefPtr<hkbExpressionDataArray>();
    this->hkbNode::~hkbNode();
}
}   // namespace ns_hkbEvaluateExpressionModifier_dtor

// @f4 0x141ed22f0
namespace ns_hkbEvaluateExpressionModifier_operator_new {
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

void hkbEvaluateExpressionModifier_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbEvaluateExpressionModifier_operator_new

// @f4 0x141ed2320
namespace ns_hkbExpressionDataArray_operator_new {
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

void hkbExpressionDataArray_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbExpressionDataArray_operator_new

// @f4 0x141ed2350
namespace ns_hkbEvaluateExpressionModifier_operator_delete {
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

void hkbEvaluateExpressionModifier_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbEvaluateExpressionModifier_operator_delete

// @f4 0x141ed2530
namespace ns_hkbExpressionData_operator_assign {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

struct Object2
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    int mc; // +0xc
    unsigned char m10; // +0x10
    unsigned char m11; // +0x11
    unsigned char m12; // +0x12
};

void hkStringPtr_operator_assign_hkStringPtr(void*, void*);

void* hkbExpressionData_operator_assign(Object2* apArg1, Object* apArg2)
{
    hkStringPtr_operator_assign_hkStringPtr(apArg1, apArg2);
    apArg1->m8 = apArg2->m8;
    apArg1->mc = apArg2->mc;
    apArg1->m10 = apArg2->m10;
    apArg1->m11 = apArg2->m11;
    apArg1->m12 = apArg2->m12;
    return apArg1;
}
}   // namespace ns_hkbExpressionData_operator_assign

// @f4 0x141ed25e0
namespace ns_hkbEvaluateExpressionModifier_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkbEvaluateExpressionModifier_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hkbEvaluateExpressionModifier_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x78 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hkbEvaluateExpressionModifier_scalar_deleting_dtor

// @f4 0x141ed2640
namespace ns_hkArrayBase_hkbEvaluateExpressionModifier_InternalExpressionData_reserve {
struct HashSlot_141ed2640
{
    uint32_t value;
};

struct HashTable_141ed2640
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

void hkArrayUtil_reserve(HashSlot_141ed2640* slot, void* key, HashTable_141ed2640* table, int capacity, int mode);

HashSlot_141ed2640* hkArrayBase_hkbEvaluateExpressionModifier_InternalExpressionData_reserve(HashTable_141ed2640* table, HashSlot_141ed2640* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 2);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbEvaluateExpressionModifier_InternalExpressionData_reserve

// @f4 0x141ed2690
namespace ns_hkArrayBase_hkbExpressionData_reserve {
struct HashSlot_141ed2640;
struct HashTable_141ed2640;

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
void hkArrayUtil_reserve(HashSlot_141ed2640*,void*,HashTable_141ed2640*,int,int);

HashSlot* hkArrayBase_hkbExpressionData_reserve(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_141ed2640*)slot, key, (HashTable_141ed2640*)table, capacity, 0x18);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_hkbExpressionData_reserve

// @f4 0x141ed26e0
namespace ns_hkArrayBase_hkbEvaluateExpressionModifier_InternalExpressionData_setSize {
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
    void _setSize(hkMemoryAllocator& alloc, int n);
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkbEvaluateExpressionModifier { public: struct InternalExpressionData { uint8_t a, b; }; };
typedef hkbEvaluateExpressionModifier::InternalExpressionData IED;

// src: PC_PDB_2019 0x141ed26e0
template <>
void hkArrayBase<IED>::_setSize(hkMemoryAllocator& alloc, int n) {
    const int cap = getCapacity();
    if (cap < n) {
        int cc = (n < 2 * cap) ? 2 * cap : n;
        hkArrayUtil::_reserve(alloc, this, cc, sizeof(IED));
    }
    m_size = n;
}
}   // namespace ns_hkArrayBase_hkbEvaluateExpressionModifier_InternalExpressionData_setSize

// @f4 0x141ed2740
namespace ns_hkArrayBase_hkbExpressionData_copy {
// Copies n expression entries from one Havok array buffer to another, element by element.

// src: PC_PDB_2019 (class name)
class hkStringPtr {
public:
    // src: PC_PDB_2019 0x1414b0210
    hkStringPtr& operator=(const hkStringPtr& other);

    const char* m_stringAndFlag;
};

// src: PC_PDB_2019 (class name); field names: Havok SDK
struct hkbExpressionData {
    hkStringPtr m_expression;
    int32_t m_assignmentVariableIndex;
    int32_t m_assignmentEventIndex;
    int8_t m_eventMode;
    bool m_raisedEvent;
    bool m_wasTrueInPreviousFrame;
};

// src: PC_PDB_2019 (class name)
template <typename T>
class hkArrayBase {
public:
    static void copy(T* dst, const T* src, int n);
};

// src: PC_PDB_2019 0x141ed2740
template <typename T>
void hkArrayBase<T>::copy(T* dst, const T* src, int n)
{
    for (int i = 0; i < n; ++i) {
        dst[i] = src[i];
    }
}

template class hkArrayBase<hkbExpressionData>;
}   // namespace ns_hkArrayBase_hkbExpressionData_copy

// @f4 0x141ed2960
namespace ns_hkRefPtr_hkbExpressionDataArray_setAndDontIncrementRefCount {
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

// src: PC_PDB_2019 0x141ed2960
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkbExpressionDataArray_setAndDontIncrementRefCount

// @f4 0x141ed29d0
namespace ns_hkArray_setSize_hkbEvaluateExpressionModifier {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_141ed29d0 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[2];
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

// src: PC_PDB_2019 0x141ed29d0
template <>
void hkArray<Elem, Alloc_141ed29d0>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_141ed29d0::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_setSize_hkbEvaluateExpressionModifier
