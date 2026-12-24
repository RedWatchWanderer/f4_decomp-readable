// Functions of Havok/common/serialize/util/hkSerializeUtil in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <windows.h>

// @f4 0x141504050
namespace ns_hkArrayBase_unsigned_short_append {
struct ArrayAllocator;

struct WordArray
{
    uint16_t* entries;
    int32_t size;
    int32_t capacityAndFlags;
};

struct ReserveResult
{
    int32_t code;
};

void hkArrayUtil_reserve(ReserveResult* result, ArrayAllocator* allocator,
                   WordArray* array, int32_t capacity, int32_t elementSize);

inline void ReserveWords(WordArray* array, ArrayAllocator* allocator, int32_t size)
{
    const int32_t capacity = array->capacityAndFlags & 0x3fffffff;
    if (capacity < size)
    {
        const int32_t grownCapacity = capacity * 2;
        ReserveResult result;
        hkArrayUtil_reserve(&result, allocator, array,
                      size < grownCapacity ? grownCapacity : size, sizeof(uint16_t));
    }
}

void hkArrayBase_unsigned_short_append(WordArray* array, ArrayAllocator* allocator,
                   const uint16_t* source, int32_t count)
{
    const int32_t size = array->size + count;
    if (size > (array->capacityAndFlags & 0x3fffffff))
    {
        ReserveWords(array, allocator, size);
    }

    uint16_t* destination = array->entries + array->size;
    for (int32_t index = 0; index < count; ++index)
    {
        destination[index] = source[index];
    }
    array->size = size;
}
}   // namespace ns_hkArrayBase_unsigned_short_append

// @f4 0x1415040f0
namespace ns_hkArrayBase_hkDataClassImpl_clearAndDeallocate {
// Havok's allocator interface.  src: RTTI (hkMemoryAllocator)
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// An hkArray of 8-byte elements (pointers).  src: Havok SDK (hkArrayBase layout and flags)
class hkPointerArray {
public:
    enum {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    void clearAndDeallocate(hkMemoryAllocator& alloc);

    void** m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: Havok SDK (hkArrayBase::_clearAndDeallocate)
void hkPointerArray::clearAndDeallocate(hkMemoryAllocator& alloc)
{
    m_size = 0;
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0) {
        alloc.bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(void*));
    }
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkArrayBase_hkDataClassImpl_clearAndDeallocate

// @f4 0x141504150
namespace ns_hkArrayBase_char_expandBy {
// src: Havok (hkArrayBase<T>::_expandBy for a 1-byte element): grows the array by n elements (reserving
// max(new size, twice the capacity) through hkArrayUtil::_reserve when needed) and returns the first new element.

class hkMemoryAllocator;

// src: Havok (hkResult)
class hkResult
{
public:
    hkResult() {}
    hkResult(int value) : m_enum(value) {}

    int m_enum;
};

struct Element
{
    char data[0x1];
};

// src: Havok (hkArrayBase<T>)
template <class T>
class hkArrayBase141504150
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    T* _expandBy(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
T* hkArrayBase141504150<T>::_expandBy(hkMemoryAllocator& alloc, int n)
{
    int oldSize = m_size;
    int newSize = oldSize + n;
    if (getCapacity() < newSize) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (newSize < capacity2) ? capacity2 : newSize;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    m_size += n;
    return m_data + oldSize;
}

template class hkArrayBase141504150<Element>;
}   // namespace ns_hkArrayBase_char_expandBy

// @f4 0x1415041c0
namespace ns_hkArrayBase_unsigned_short_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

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

    // src: PC_PDB_2019 0x1415041c0
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<unsigned short>::_pushBack(hkMemoryAllocator& alloc, unsigned short const& t);
}   // namespace ns_hkArrayBase_unsigned_short_pushBack

// @f4 0x141504210
namespace ns_hkArrayBase_char_reserveExactly {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);
struct hkArray8 { void* m_data; int32_t m_size; int32_t m_capacityAndFlags; };
int32_t* hkArrayBase_char_reserveExactly(hkArray8* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        hkArrayUtil_reserve(res, alloc, self, numElem, 1);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_char_reserveExactly

// @f4 0x141504260
namespace ns_ForwardingPackfileListerer_addDataObjectCallback {
// src: PC_PDB_2019 0x141504260

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}
    void addExternalReference() const
    {
        ++m_externalCount;
        ++m_count;
    }

    mutable unsigned short m_externalCount; // 08
    mutable short m_memSize;                // 0a
    mutable int m_count;                    // 0c
};

struct hkDataObject_Handle
{
    void* p0;
    void* p1;
};

class hkDataClassImpl : public hkDataRefCounted
{
public:
    virtual void f1();                  // 08
    virtual const char* getName() const; // 10
};

class hkDataClass
{
public:
    hkDataClass(const hkDataClassImpl* impl) : m_impl(impl) {}
    const char* getName() const { return m_impl->getName(); }
    const hkDataClassImpl* m_impl;
};

class hkDataObjectImpl : public hkDataRefCounted
{
public:
    virtual hkDataObject_Handle getHandle() const = 0; // 08
    virtual const hkDataClassImpl* getClass() const = 0; // 10
};

class hkDataObject
{
public:
    hkDataObject() : m_impl(0) {}
    hkDataObject(hkDataObjectImpl* impl) : m_impl(impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }
    hkDataObject(const hkDataObject& other) : m_impl(other.m_impl)
    {
        if (m_impl)
            m_impl->addExternalReference();
    }

    bool isNull() const { return m_impl == 0; }

    hkDataClass getClass() const { return hkDataClass(m_impl->getClass()); }

    hkDataObject_Handle getHandle() const
    {
        hkDataObject_Handle h = { 0, 0 };
        return m_impl ? m_impl->getHandle() : h;
    }

    hkDataObjectImpl* m_impl;
};

class hkDataWorldNative
{
public:
    hkDataObjectImpl* wrapObject(void* object, const hkClass& klass) const;
};

class hkClassNameRegistry : public hkReferencedObject
{
public:
    virtual void f4();                                                  // 20
    virtual const hkClass* getClassByName(const char* name) const = 0;  // 28
};

class hkPackfileWriter
{
public:
    class AddObjectListener : public hkReferencedObject
    {
    public:
        virtual void addObjectCallback(void*& objectOut, const hkClass*& klassOut) = 0; // 20
    };
};

class hkTagfileWriter
{
public:
    class AddDataObjectListener : public hkReferencedObject
    {
    public:
        virtual hkDataObject addDataObjectCallback(const hkDataObject& object) = 0; // 20
    };
};

namespace
{
    class ForwardingPackfileListerer : public hkTagfileWriter::AddDataObjectListener
    {
    public:
        virtual hkDataObject addDataObjectCallback(const hkDataObject& object);

        hkPackfileWriter::AddObjectListener* m_listener; // 10
        hkDataWorldNative* m_world;                      // 18
        const hkClassNameRegistry* m_classNameRegistry;  // 20
    };

    hkDataObject ForwardingPackfileListerer::addDataObjectCallback(const hkDataObject& object)
    {
        if (m_listener && !object.isNull())
        {
            const hkDataClassImpl* classPtr = object.getClass().m_impl;
            const char* name = classPtr->getName();
            const hkClass* objPtr = m_classNameRegistry->getClassByName(name);

            hkDataObject_Handle handle = object.getHandle();
            const hkClass* klass = handle.p1 ? (const hkClass*)handle.p1 : objPtr;

            void* objectOut = handle.p0;
            const hkClass* klassOut = klass;
            m_listener->addObjectCallback(objectOut, klassOut);

            if (objectOut != handle.p0 || klassOut != klass)
            {
                if (objectOut)
                    return hkDataObject(m_world->wrapObject(objectOut, *klassOut));
                return hkDataObject();
            }
        }

        return object;
    }
}
}   // namespace ns_ForwardingPackfileListerer_addDataObjectCallback

// @f4 0x1415043f0
namespace ns_hkContentPredicate_applyPredicate {
// src: reasoned; a 16-byte value of four floats
struct Vector4 {
    float x;
    float y;
    float z;
    float w;
};

// src: reasoned layout: a callback stored at +0x10
struct Callback {
    void* unk00;                                       // 00
    void* unk08;                                       // 08
    void* (*function)(const __m128* value);            // 10
};

// src: reasoned; calls the stored callback with a local copy of the value. Name unknown.
void* hkContentPredicate_applyPredicate(const Callback* callback, const Vector4* value)
{
    __m128 copy = _mm_loadu_ps(&value->x);
    return callback->function(&copy);
}
}   // namespace ns_hkContentPredicate_applyPredicate

// @f4 0x141504420
namespace ns_hkTypeInfoRegistry_cleanupLoadedObject {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkTypeInfo_cleanupLoadedObject(void*, void*);
void* hkCachedHashMap_getWithDefault_hkStringMap(void*, void*, int);

void* hkTypeInfoRegistry_cleanupLoadedObject(Object* apArg1, void* apArg2, void* apArg3)
{
    void* result = hkCachedHashMap_getWithDefault_hkStringMap(&apArg1->m10, apArg3, 0);
    if (result != 0)
    {
        hkTypeInfo_cleanupLoadedObject(result, apArg2);
    }
    return result;
}
}   // namespace ns_hkTypeInfoRegistry_cleanupLoadedObject

// @f4 0x141504470
namespace ns_hkArray_hkDataClassImpl_hkContainerTempAllocator_clearAndDeallocate {
// The heap every array's block comes from: an object with a virtual free entry.
class Object {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Object hkContainerTempAllocator_s_alloc;

// An array of pointers: its block, the number in use, and the capacity with its flag bits.
struct PointerArray {
    void** data;
    uint32_t size;
    int32_t capacityAndFlags;
};

// Empties the array, frees its block when the array owns it, and marks it as owning nothing.
void hkArray_hkDataClassImpl_hkContainerTempAllocator_clearAndDeallocate(PointerArray* array)
{
    int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(capacityAndFlags & 0x3fffffff) * sizeof(void*);
        Object* allocator = &hkContainerTempAllocator_s_alloc;
        allocator->unk20(array->data, bytes);
    }
    array->data = 0;
    array->capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArray_hkDataClassImpl_hkContainerTempAllocator_clearAndDeallocate

// @f4 0x1415044d0
namespace ns_hkArray_char_hkContainerTempAllocator_expandBy {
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

    // Appends n uninitialized elements and returns the first (POD). (Havok declares this HK_FORCE_INLINE.)
    __forceinline T* _expandBy(hkMemoryAllocator& alloc, int n)
    {
        int oldsize = m_size;
        _reserve(alloc, oldsize + n);
        m_size += n;
        return m_data + oldsize;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};


struct hkContainerTempAllocator
{
    struct Allocator : public hkMemoryAllocator
    {
    };

    static hkMemoryAllocator& get(const void*);
};

// hkContainerTempAllocator::s_alloc
extern hkContainerTempAllocator::Allocator hkContainerTempAllocator_s_alloc;

inline hkMemoryAllocator& hkContainerTempAllocator::get(const void*)
{
    return hkContainerTempAllocator_s_alloc;
}

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x1415044d0
    T* expandBy(int n)
    {
        return this->_expandBy(Allocator::get(this), n);
    }
};

template char* hkArray<char, hkContainerTempAllocator>::expandBy(int n);
}   // namespace ns_hkArray_char_hkContainerTempAllocator_expandBy

// @f4 0x141504620
namespace ns_hkTypeInfoRegistry_finishLoadedObject {
void* hkCachedHashMap_getWithDefault_hkStringMap(void* context, void* allocator, void* unused);
void hkTypeInfo_finishLoadedObject(void* object, void* key, uint32_t value);

struct FactoryContext
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t value;
};

void* hkTypeInfoRegistry_finishLoadedObject(FactoryContext* context, void* key, void* allocator)
{
    void* object = hkCachedHashMap_getWithDefault_hkStringMap((uint8_t*)context + 0x10, allocator, 0);
    if (object != nullptr)
    {
        hkTypeInfo_finishLoadedObject(object, key, context->value);
        return object;
    }
    return nullptr;
}
}   // namespace ns_hkTypeInfoRegistry_finishLoadedObject

// @f4 0x1415046b0
namespace ns_hkDataObject_getClass {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct Object3
{
    void* m0; // +0x0
};


void* hkDataObject_getClass(Object* apArg1, Object3* apArg2)
{
    apArg2->m0 = apArg1->m0->vf2(apArg2);
    return apArg2;
}
}   // namespace ns_hkDataObject_getClass

// @f4 0x1415046e0
namespace ns_hkDataObject_getHandle {
struct hkDataObject_Handle {
    void* p0;
    void* p1;
};

class hkDataObjectImpl {
public:
    virtual void dummy0();
    virtual hkDataObject_Handle getHandle() const;
};

class hkDataObject {
public:
    // src: PC_PDB_2019 0x1415046e0
    hkDataObject_Handle getHandle() const;
    hkDataObjectImpl* m_impl;
};

hkDataObject_Handle hkDataObject::getHandle() const
{
    hkDataObject_Handle h = { 0, 0 };
    return m_impl ? m_impl->getHandle() : h;
}
}   // namespace ns_hkDataObject_getHandle

// @f4 0x141504810
namespace ns_hkTypeInfoRegistry_getTypeInfo {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void hkCachedHashMap_getWithDefault_hkStringMap(void*, void*, int);

void hkTypeInfoRegistry_getTypeInfo(Object* apArg1, void* apArg2)
{
    hkCachedHashMap_getWithDefault_hkStringMap(&apArg1->m10, apArg2, 0);
}
}   // namespace ns_hkTypeInfoRegistry_getTypeInfo

// @f4 0x141504820
namespace ns_hkTypeInfo_getTypeName {
__int64 hkTypeInfo_getTypeName(const __int64* value)
{
    return *value;
}
}   // namespace ns_hkTypeInfo_getTypeName

// @f4 0x141504830
namespace ns_hkStringMap_hkTypeInfo_hkContainerHeapAllocator_getValue {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();

void hkStringMap_hkTypeInfo_hkContainerHeapAllocator_getValue(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue();
    return;
}
}   // namespace ns_hkStringMap_hkTypeInfo_hkContainerHeapAllocator_getValue

// @f4 0x141504840
namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_getWithDefault {
void hkMapBase_getWithDefault_u_int64_u_int64(void* a, void* b, int64_t value);

// Forwards with the value widened.
void hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_getWithDefault(void* a, void* b, int32_t value)
{
    hkMapBase_getWithDefault_u_int64_u_int64(a, b, value);
}
}   // namespace ns_hkPointerMap_unsigned_int64_int_hkContainerHeapAllocator_getWithDefault

// @f4 0x141504850
namespace ns_hkStringMap_hkTypeInfo_hkContainerHeapAllocator_getWithDefault {
void hkCachedHashMap_getWithDefault_hkStringMap();

void hkStringMap_hkTypeInfo_hkContainerHeapAllocator_getWithDefault(void)
{
    hkCachedHashMap_getWithDefault_hkStringMap();
    return;
}
}   // namespace ns_hkStringMap_hkTypeInfo_hkContainerHeapAllocator_getWithDefault

// @f4 0x141504860
namespace ns_hkArrayBase_unsigned_short_indexOf {
// hkArray<hkUint16>.
struct UInt16Array {
    uint16_t* data;  // 00
    int32_t size;    // 08
    int32_t capacity;// 0C

    int32_t hkArrayBase_unsigned_short_indexOf(const uint16_t& value, int32_t start, int32_t end) const;
};

// hkArray::indexOf: the first index in [start, end) holding `value` (end < 0 means the whole array), or -1.
int32_t UInt16Array::hkArrayBase_unsigned_short_indexOf(const uint16_t& value, int32_t start, int32_t end) const
{
    if (end < 0)
    {
        end = size;
    }
    for (int32_t i = start; i < end; ++i)
    {
        if (data[i] == value)
        {
            return i;
        }
    }
    return -1;
}
}   // namespace ns_hkArrayBase_unsigned_short_indexOf

// @f4 0x1415048a0
namespace ns_hkStringMap_hkTypeInfo_hkContainerHeapAllocator_insert {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert();

void hkStringMap_hkTypeInfo_hkContainerHeapAllocator_insert(void)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert();
    return;
}
}   // namespace ns_hkStringMap_hkTypeInfo_hkContainerHeapAllocator_insert

// @f4 0x1415048b0
namespace ns_hkDataObject_isNull {
class NiObject {
public:
    bool hkDataObject_isNull();

    void* vtable;
};

bool NiObject::hkDataObject_isNull()
{
    return vtable == 0;
}
}   // namespace ns_hkDataObject_isNull

// @f4 0x1415048c0
namespace ns_PeekStreamReader_isOk {
// A bool returned through a hidden result slot.
struct BoolResult {
    BoolResult() {}
    BoolResult(bool value) : value(value) {}
    bool value;
};

class InnerStream {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BoolResult HasData();
};

// Reads ahead from an inner stream.  src: RTTI
class PeekStreamReader {
public:
    BoolResult isOk();

    void* vtable;
    uint64_t unk08;
    InnerStream* inner;
    uint64_t unk18;
    uint64_t unk20;
    int32_t position;
};

// True while a position is set and the inner stream still has data.
BoolResult PeekStreamReader::isOk() {
    if (position >= 0 && inner->HasData().value) {
        return BoolResult(true);
    }
    return BoolResult(false);
}
}   // namespace ns_PeekStreamReader_isOk

// @f4 0x141504900
namespace ns_PeekStreamReader_isSeekTellSupported {
// src: reasoned; a stub that reports no value.
int PeekStreamReader_isSeekTellSupported()
{
    return 0;
}
}   // namespace ns_PeekStreamReader_isSeekTellSupported

// @f4 0x141504910
namespace ns_hkStringMap_hkTypeInfo_hkContainerHeapAllocator_isValid {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_hkTypeInfo_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_hkTypeInfo_hkContainerHeapAllocator_isValid

// @f4 0x141504930
namespace ns_hkTypeInfoRegistry_merge {
extern uint64_t hkCachedHashMap_getIterator_hkStringMap(uint64_t);
extern uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(uint64_t, uint64_t);
extern uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext(uint64_t, uint64_t);
extern uint64_t hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue(uint64_t, uint64_t);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(uint64_t, uint64_t, uint64_t);
extern void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(uint64_t, uint64_t, uint64_t);

void hkTypeInfoRegistry_merge(int64_t argument1,int64_t argument2)
{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  char buffer10 [8];

  argument2 = argument2 + 0x10;
  value1 = hkCachedHashMap_getIterator_hkStringMap((uint64_t)(argument2));
  hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid((uint64_t)(argument2), (uint64_t)(buffer10), (uint64_t)(value1));
  while (buffer10[0] != '\0') {
    value2 = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getValue((uint64_t)(argument2), (uint64_t)(value1));
    value3 = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey((uint64_t)(argument2), (uint64_t)(value1));
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((uint64_t)(argument1 + 0x10), (uint64_t)(value3), (uint64_t)(value2));
    value1 = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getNext((uint64_t)(argument2), (uint64_t)(value1));
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid((uint64_t)(argument2), (uint64_t)(buffer10), (uint64_t)(value1));
  }
  return;
}
}   // namespace ns_hkTypeInfoRegistry_merge

// @f4 0x1415049e0
namespace ns_PeekStreamReader_peek {
extern "C" void PeekStreamReader_expandPeekBuffer(void* self, uint32_t count);
extern "C" void hkString_memCpy(const void* src, void* dst, uint32_t size);

struct Cls {
    uint8_t unk00[0x18];
    void* unk18;
    uint32_t unk20;
    uint8_t unk24[4];
    int32_t unk28;
};

extern "C" uint32_t PeekStreamReader_peek(Cls* self, const void* src, uint32_t count)
{
    int32_t r8d = self->unk28 + count;
    if (r8d >= static_cast<int32_t>(self->unk20)) {
        PeekStreamReader_expandPeekBuffer(self, count);
    }
    int32_t rax = self->unk28;
    int32_t ecx = static_cast<int32_t>(self->unk20) - rax;
    if (ecx < static_cast<int32_t>(count)) {
        count = ecx;
    }
    if (count != 0) {
        void* dst = static_cast<uint8_t*>(self->unk18) + rax;
        hkString_memCpy(src, dst, count);
    }
    return count;
}
}   // namespace ns_PeekStreamReader_peek

// @f4 0x141504a50
namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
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


template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    // src: PC_PDB_2019 0x141504a50
    void pushBack(const T& e)
    {
        this->_pushBack(Allocator::get(this), e);
    }
};

template void hkArray<unsigned short, hkContainerHeapAllocator>::pushBack(unsigned short const& e);
}   // namespace ns_hkArray_unsigned_short_hkContainerHeapAllocator_pushBack

// @f4 0x141504ad0
namespace ns_PeekStreamReader_read {
// `anonymous namespace'::PeekStreamReader, virtual function slot 5 (src: RTTI).
// The function reads a byte count through the vtable and accumulates it in a member.
namespace {

class PeekStreamReader {
public:
    virtual int slot0() = 0;
    virtual int slot1() = 0;
    virtual int slot2() = 0;
    virtual int slot3() = 0;
    virtual int slot4() = 0;
    virtual int peek();
    virtual int slot6() = 0;
    virtual int readCount() = 0;   // vtable offset 0x38

    char reserved[0x20];
    int accumulated;
};

int PeekStreamReader::peek() {
    int n = readCount();
    accumulated += n;
    return n;
}

}   // namespace
}   // namespace ns_PeekStreamReader_read

// @f4 0x141504af0
namespace ns_hkTypeInfoRegistry_registerTypeInfo {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* self, void* value, void* ptr);

void hkTypeInfoRegistry_registerTypeInfo(void* self, void** arg)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert((char*)self + 0x10, *arg, arg);
}
}   // namespace ns_hkTypeInfoRegistry_registerTypeInfo

// @f4 0x141504b00
namespace ns_hkDataRefCounted_removeExternalReference {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class hkDataRefCounted
{
public:
    virtual void unknown000(int flags) const;
    mutable uint16_t externalReferences;
    mutable uint32_t referenceCount;
};

void hkDataRefCounted_removeExternalReference(const hkDataRefCounted* object)
{
    object->externalReferences += 0xffff;
    if (--object->referenceCount == 0)
        object->unknown000(1);
}
}   // namespace ns_hkDataRefCounted_removeExternalReference

// @f4 0x141504b20
namespace ns_hkDataRefCounted_removeReference {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct hkDataRefCounted
{
    virtual void unknown000(int flags) const;
    uint8_t unknown008[0x4];
    mutable uint32_t refCount;
};

void hkDataRefCounted_removeReference(const hkDataRefCounted* object)
{
    if (--object->refCount == 0)
        object->unknown000(1);
}
}   // namespace ns_hkDataRefCounted_removeReference

// @f4 0x141504b40
namespace ns_hkArray_char_hkContainerTempAllocator_reserveExactly {
// The static member hkContainerTempAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x141504b40 (struct hkResult hkArray<char,struct hkContainerTempAllocator>::reserveExactly(int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n)
    {
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
    }

    return HK_SUCCESS;
}

extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;

struct hkContainerTempAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    hkResult reserveExactly(int size);
};

template <typename T, typename Allocator>
hkResult hkArray<T, Allocator>::reserveExactly(int size)
{
    return hkArrayBase<T>::_reserveExactly(AllocatorType().get(this), size);
}

template hkResult hkArray<char, hkContainerTempAllocator>::reserveExactly(int size);
}   // namespace ns_hkArray_char_hkContainerTempAllocator_reserveExactly

// @f4 0x141504ba0
namespace ns_hkRefPtr_hkResource_setAndDontIncrementRefCount {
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

// src: PC_PDB_2019 0x141504ba0
template <>
void hkRefPtr<Obj>::setAndDontIncrementRefCount(Obj* e) {
    if (m_pntr && m_pntr != e) {
        m_pntr->removeReference();
    }
    m_pntr = e;
}
}   // namespace ns_hkRefPtr_hkResource_setAndDontIncrementRefCount

// @f4 0x141504cd0
namespace ns_ForwardingPackfileListerer_wrapObject {
struct CountedObject
{
    uint64_t unk00;
    uint16_t shortCount;
    uint32_t intCount;
};

struct SourceObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* context;
};

void* hkDataWorldNative_wrapObject(void* context, void* key, void* arg, void* allocator);

CountedObject** ForwardingPackfileListerer_wrapObject(SourceObject* source, CountedObject** out, void* key, void* arg)
{
    if (key != 0)
    {
        CountedObject* result = (CountedObject*)hkDataWorldNative_wrapObject(*(void**)((char*)source + 0x18), key, arg, arg);
        *out = result;
        if (result != 0)
        {
            ++result->shortCount;
            ++result->intCount;
        }
    }
    else
    {
        *out = 0;
    }
    return out;
}
}   // namespace ns_ForwardingPackfileListerer_wrapObject
