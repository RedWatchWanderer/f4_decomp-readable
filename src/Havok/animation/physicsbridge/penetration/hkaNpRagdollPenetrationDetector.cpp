// Functions of Havok/animation/physicsbridge/penetration/hkaNpRagdollPenetrationDetector in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <cstdint>
#include <new>
#include <emmintrin.h>

// @f4 0x141e19e00
namespace ns_hkaNpRagdollPenetrationDetector_Setup_ctor {
struct TwoPointers {
    void* first;
    void* second;
};

TwoPointers* hkaNpRagdollPenetrationDetector_Setup_ctor(TwoPointers* ptr)
{
    ptr->first = nullptr;
    ptr->second = nullptr;
    return ptr;
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_Setup_ctor

// @f4 0x141e19e20
namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_ctor {
// Initialises the record: the 32-bit header to 0x10000 and the two vectors at +0x10 and +0x20 to zero; returns it.
char* hkaNpRagdollPenetrationDetector_BonePenetration_ctor(char* record)
{
    __m128 zero = _mm_setzero_ps();
    *reinterpret_cast<uint32_t*>(record) = 0x10000;
    *reinterpret_cast<__m128*>(record + 0x10) = zero;
    *reinterpret_cast<__m128*>(record + 0x20) = zero;
    return record;
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_ctor

// @f4 0x141e19e40
namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_dtor {
// Does nothing (an empty override or callback).
void hkaNpRagdollPenetrationDetector_BonePenetration_dtor()
{
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_BonePenetration_dtor

// @f4 0x141e1a200
namespace ns_hkaNpRagdollPenetrationDetector_resetBoneStates {
struct IntArrayOwner
{
    char unk00[0x28];
    int* items;
    int count;
    uint32_t unk34;
    uint8_t flag;
};

void hkaNpRagdollPenetrationDetector_resetBoneStates(IntArrayOwner* owner)
{
    int index = 0;
    if (owner->count > 0) {
        do {
            owner->items[index] = 1;
            ++index;
        } while (index < owner->count);
    }
    owner->flag = 0;
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_resetBoneStates

// @f4 0x141e1a240
namespace ns_hkArrayUtil_constructWithCopy_BonePenetration {
struct Rotation {
    __m128 column0;
    __m128 column1;
    __m128 column2;
};

// Copies the rotation into `count` consecutive slots (placement copies; null slots are skipped).
void hkArrayUtil_constructWithCopy_BonePenetration(Rotation* slot, int count, const Rotation* value)
{
    int64_t left = count;
    if (count > 0) {
        do {
            if (slot) {
                *slot = *value;
            }
            ++slot;
        } while (--left);
    }
}
}   // namespace ns_hkArrayUtil_constructWithCopy_BonePenetration

// @f4 0x141e1a270
namespace ns_hkArrayUtil_constructWithCopy_BonePenetrationStatus {
// Copies one source value into a run of destination slots.  src: reasoned name
void hkArrayUtil_constructWithCopy_BonePenetrationStatus(uint32_t* puiDst, int32_t iCount, const uint32_t* puiSrc)
{
    int64_t iLeft = iCount;
    if (iLeft > 0)
    {
        do
        {
            if (puiDst != NULL)
                *puiDst = *puiSrc;
            ++puiDst;
        } while (--iLeft != 0);
    }
}
}   // namespace ns_hkArrayUtil_constructWithCopy_BonePenetrationStatus

// @f4 0x141e1a290
namespace ns_hkArrayUtil_destruct_hkaNpRagdollPenetrationDetector {
// Does nothing (an empty override or callback).
void hkArrayUtil_destruct_hkaNpRagdollPenetrationDetector()
{
}
}   // namespace ns_hkArrayUtil_destruct_hkaNpRagdollPenetrationDetector

// @f4 0x141e1a2a0
namespace ns_hkAddByteOffsetConst_hkaNpRagdollPenetrationDetector_BonePenetration {
void* hkAddByteOffsetConst_hkaNpRagdollPenetrationDetector_BonePenetration(void* self, long long off)
{
    return (char*)self + off;
}
}   // namespace ns_hkAddByteOffsetConst_hkaNpRagdollPenetrationDetector_BonePenetration

// @f4 0x141e1a2b0
namespace ns_hkAddByteOffsetConst {
void* hkAddByteOffsetConst_hkaNpRagdollPenetrationDetector_BonePenetrationStatus(void* self, long long off)
{
    return (char*)self + off;
}
}   // namespace ns_hkAddByteOffsetConst

// @f4 0x141e1a2c0
namespace ns_hkArray_ctor_hkaNpRagdollPenetrationDetector {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArray_ctor_hkaNpRagdollPenetrationDetector(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace ns_hkArray_ctor_hkaNpRagdollPenetrationDetector

// @f4 0x141e1a2e0
namespace ns_hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetrationStatus_ctor {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    int32_t unk08;
    uint32_t unk0c;
};

extern "C" TargetStruct* hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetrationStatus_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk04 = 0;
    self->unk08 = 0;
    self->unk0c = static_cast<int32_t>(0x80000000);

    return self;
}
}   // namespace ns_hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetrationStatus_ctor

// @f4 0x141e1a300
namespace ns_hkArray_dtor_BonePenetrationStatus {
// The heap every buffer's block comes from: an object with a virtual free entry.
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;

// A block of values with the count of them and the flags that count carries.
struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

// Frees the buffer's block and marks the buffer empty.
void hkArray_dtor_hkaNpRagdollPenetrationDetector(ValueBuffer* buffer)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_dtor_BonePenetrationStatus

// @f4 0x141e1a370
namespace ns_hkaNpRagdollPenetrationDetector_dtor {
class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

extern Allocator hkContainerHeapAllocator_s_alloc;
extern const void* const hkBaseObject_vftable[];

struct BaseObjectWithBuffer {
    const void* const* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* data;
    uint32_t unk30;
    int32_t count;
};

void hkaNpRagdollPenetrationDetector_dtor(BaseObjectWithBuffer* object)
{
    int32_t count = object->count;
    object->unk30 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->Deallocate(object->data, bytes);
    }
    object->vtable = hkBaseObject_vftable;
    object->data = 0;
    object->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_dtor

// @f4 0x141e1a3d0
namespace ns_hkaNpRagdollPenetrationDetector_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(hkUlong)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkBool
{
public:
    hkBool() {}
    hkBool(bool b) { m_bool = static_cast<char>(b); }
    char m_bool;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];         // hkLifoAllocator
    Allocator* m_temp;          // +0x50
    Allocator* m_heap;          // +0x58
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    hkUint32 m_refObjLocalStore;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
    virtual void __first_virtual_table_function__() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hkaNpRagdollPenetrationDetector_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_operator_delete

// @f4 0x141e1a430
namespace ns_hkaNpRagdollPenetrationDetector_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;   // memory router TLS slot

// src: RTTI (vtable ??_7hkBaseObject@@6B@)
class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class LocalHkMemoryAllocator
{
public:
    virtual void Unknown00();
    virtual void Unknown08();
    virtual void BlockFree(void* memory, int bytes);   // 0x10
};

struct hkMemoryRouter
{
    char pad00[0x58];
    LocalHkMemoryAllocator* heap;   // 0x58
};

class hkReferencedObject : public hkBaseObject
{
public:
    static void operator delete(void* memory, size_t bytes)
    {
        hkReferencedObject* object = static_cast<hkReferencedObject*>(memory);
        int size = object->memSizeAndFlags == 0xffff ? (int)bytes : object->memSizeAndFlags;
        static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->heap->BlockFree(memory, size);
    }

    uint16_t referenceCount;    // 0x08
    uint16_t memSizeAndFlags;   // 0x0A
};

template <typename T>
class hkArray
{
public:
    ~hkArray() throw()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(m_data, (m_capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class __declspec(novtable) hkaNpRagdollPenetrationDetector : public hkReferencedObject
{
public:
    virtual ~hkaNpRagdollPenetrationDetector() throw() {}
    void* hkaNpRagdollPenetrationDetector_scalar_deleting_dtor(uint32_t flags);

    char m_setup[0x10];             // 0x10
    int m_numBones;                 // 0x20
    hkArray<int> m_boneStates;      // 0x28
    bool m_ragdollIsOut;            // 0x38
};

// src: PC_PDB_2019 0x141e1a430
void* hkaNpRagdollPenetrationDetector::hkaNpRagdollPenetrationDetector_scalar_deleting_dtor(uint32_t flags)
{
    this->hkaNpRagdollPenetrationDetector::~hkaNpRagdollPenetrationDetector();
    if (flags & 1)
        operator delete(this, sizeof(hkaNpRagdollPenetrationDetector));
    return this;
}
}   // namespace ns_hkaNpRagdollPenetrationDetector_scalar_deleting_dtor

// @f4 0x141e1a4d0
namespace ns_hkArrayBase_clearAndDeallocate_BonePenetrationStatus {
// src: PC_PDB_2019 0x14005f6c0 (twin 0x141e1a4d0)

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
}   // namespace ns_hkArrayBase_clearAndDeallocate_BonePenetrationStatus

// @f4 0x141e1a530
namespace ns_hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetration_pushBack {
struct Object
{
    __m128 unk00;
    __m128 unk10;
    __m128 unk20;
};

struct EntryArray
{
    Object* data;
    int32_t size;
    uint32_t capacityBits;
};

void hkArrayUtil_reserveMore(void* lock, void* owner, int size);

void hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetration_pushBack(EntryArray* array, void* lock, const Object* entry)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, array, 0x30);

    Object* slot = array->data + array->size;
    if (slot != 0)
    {
        slot->unk00 = entry->unk00;
        slot->unk10 = entry->unk10;
        slot->unk20 = entry->unk20;
    }

    array->size++;
}
}   // namespace ns_hkArrayBase_hkaNpRagdollPenetrationDetector_BonePenetration_pushBack

// @f4 0x141e1a5a0
namespace ns_hkArrayBase_reserve_hkaNpRagdollPenetrationDetector {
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

HashSlot* hkArrayBase_reserve_hkaNpRagdollPenetrationDetector(HashTable* table, HashSlot* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve(slot, key, table, capacity, 4);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace ns_hkArrayBase_reserve_hkaNpRagdollPenetrationDetector

// @f4 0x141e1a5f0
namespace ns_hkArrayBase_setSize_hkaNpRagdollPenetrationDetector {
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

    // Copy-constructs n elements from tcopy (the non-POD path).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T(tcopy);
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
    // src: PC_PDB_2019 0x141e1a5f0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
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

class hkaNpRagdollPenetrationDetector
{
public:
    enum BonePenetrationStatus
    {
        HK_NOP = 0
    };
};

template void hkArrayBase<hkaNpRagdollPenetrationDetector::BonePenetrationStatus>::_setSize(hkMemoryAllocator& alloc, int n, hkaNpRagdollPenetrationDetector::BonePenetrationStatus const& fill);
}   // namespace ns_hkArrayBase_setSize_hkaNpRagdollPenetrationDetector

// @f4 0x141e1a690
namespace ns_hkArray_clearAndDeallocate_BonePenetrationStatus {
// src: PC_PDB_2019 0x140060630 (twin 0x141e1a690)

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
}   // namespace ns_hkArray_clearAndDeallocate_BonePenetrationStatus

// @f4 0x141e1a710
namespace ns_hkArray_pushBack_hkaNpRagdollPenetrationDetector {
class hkMemoryAllocator;
extern char hkContainerHeapAllocator_s_alloc[];   // hkContainerHeapAllocator::s_alloc
struct hkArrayUtil {
    static void _reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);
};
struct hkContainerHeapAllocator {
    static hkMemoryAllocator& get() { return *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc); }
};
class hkVector4f {
public:
    __m128 m_quad;
};
class hkaNpRagdollPenetrationDetector {
public:
    struct BonePenetration {
        int16_t m_boneBeginIndex;
        int16_t m_boneEndIndex;
        hkVector4f m_penetrationPoint;    // 10
        hkVector4f m_penetrationNormal;   // 20
    };
};
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void pushBack(const T& e);
};

typedef hkaNpRagdollPenetrationDetector::BonePenetration BonePenetration;

// src: PC_PDB_2019 0x141e1a710
template <>
void hkArray<BonePenetration, hkContainerHeapAllocator>::pushBack(const BonePenetration& e) {
    if (m_size == getCapacity())
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator::get(), this, sizeof(BonePenetration));
    new (m_data + m_size) BonePenetration(e);
    m_size++;
}
}   // namespace ns_hkArray_pushBack_hkaNpRagdollPenetrationDetector

// @f4 0x141e1a780
namespace ns_hkArray_setSize_hkaNpRagdollPenetrationDetector {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

struct hkResult
{
    int m_value;
};

extern hkResult hkArrayUtil_reserve(hkResult* result, hkMemoryAllocator& alloc, void* array, int minCapacity, int elementSize);

class hkaNpRagdollPenetrationDetector
{
public:
    enum BonePenetrationStatus
    {
        BONE_PENETRATION_STATUS_NONE
    };
};

template <class T, class A>
class hkArray
{
public:
    void setSize(int size, const T& fill);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x141e1a780
template <>
void hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator>::setSize(int size, const hkaNpRagdollPenetrationDetector::BonePenetrationStatus& fill)
{
    int capacity = m_capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        int doubled = capacity + capacity;
        hkResult result;
        hkArrayUtil_reserve(&result, hkContainerHeapAllocator_s_alloc, this, size < doubled ? doubled : size, 4);
    }
    int count = size - m_size;
    __int64 remaining = count;
    hkaNpRagdollPenetrationDetector::BonePenetrationStatus* dst = m_data + m_size;
    if (count > 0)
    {
        do
        {
            if (dst)
                *dst = fill;
            ++dst;
            --remaining;
        } while (remaining);
    }
    m_size = size;
}
}   // namespace ns_hkArray_setSize_hkaNpRagdollPenetrationDetector
