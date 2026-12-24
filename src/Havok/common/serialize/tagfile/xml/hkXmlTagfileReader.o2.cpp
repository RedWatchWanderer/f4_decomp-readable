// Functions of Havok/common/serialize/tagfile/xml/hkXmlTagfileReader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>
#include <intrin.h>
#include <xmmintrin.h>
#include <cstdint>

// @f4 0x1417f0000
namespace ns_hkXmlStreamParser_dtor {
// Havok memory allocator interface.  src: Havok SDK (vtable order)
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// hkContainerHeapAllocator::s_alloc
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// src: Havok SDK
struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

// src: Havok SDK (hkArray layout and flags)
template <class T, class Allocator = hkContainerHeapAllocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray()
    {
        m_size = 0;
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;              // 00
    int m_size;              // 08
    int m_capacityAndFlags;  // 0C
};

// src: Havok SDK
class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

// src: Havok SDK
class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject() {}

    unsigned short m_memSizeAndFlags;  // 08
    short          m_referenceCount;   // 0A
};

class hkStreamReader;

// src: PC_PDB_2019 (hkParserBuffer::~hkParserBuffer is virtual)
class hkParserBuffer : public hkReferencedObject
{
public:
    virtual ~hkParserBuffer() throw();

    hkArray<char>   m_buffer;       // 10
    hkStreamReader* m_reader;       // 20
    int             m_pos;          // 28
    int             m_lexemeStart;  // 2C
    int             m_row;          // 30
    int             m_col;          // 34
    int             m_lexemeRow;    // 38
    int             m_lexemeCol;    // 3C
    int             m_bufferSize;   // 40
};

// src: Havok SDK
class hkXmlLexAnalyzer : public hkReferencedObject
{
public:
    hkParserBuffer m_buffer;  // 10
};

// src: Havok SDK
struct hkStringMapOperations
{
};

// src: PC_PDB_2019 (callee name)
template <class Operations, class Allocator>
class hkCachedHashMap
{
public:
    ~hkCachedHashMap() throw();

    void* m_elem;     // 00
    int   m_numElems; // 08
    int   m_hashMod;  // 0C
    bool  m_ownsElems; // 10
};

// src: Havok SDK
template <class V, class Allocator = hkContainerHeapAllocator>
class hkStringMap
{
public:
    hkCachedHashMap<hkStringMapOperations, Allocator> m_map;
};

// src: PC_PDB_2019 (layout)
class __declspec(novtable) hkXmlStreamParser : public hkReferencedObject
{
public:
    struct SubString
    {
        int m_start;
        int m_end;
    };

    enum Token
    {
        TOKEN_ERROR
    };

    virtual ~hkXmlStreamParser() throw();

    hkStringMap<int, hkContainerHeapAllocator>               m_attribMap;   // 10
    hkArray<const char*, hkContainerHeapAllocator>           m_keys;        // 28
    hkArray<char, hkContainerHeapAllocator>                  m_keyStorage;  // 38
    hkXmlLexAnalyzer                                         m_lex;         // 48
    hkArray<SubString, hkContainerHeapAllocator>             m_lexemes;     // A0
    Token                                                    m_token;       // B0
};

// src: PC_PDB_2019 0x1417f0000
hkXmlStreamParser::~hkXmlStreamParser() throw()
{
}
}   // namespace ns_hkXmlStreamParser_dtor

// @f4 0x1417f0100
namespace ns_ReferenceInfo_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void ReferenceInfo_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace ns_ReferenceInfo_operator_new

// @f4 0x1417f0130
namespace ns_ReferenceInfo_operator_delete {
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void ReferenceInfo_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_ReferenceInfo_operator_delete

// @f4 0x1417f0190
namespace ns_hkDataObject_operator_assign {
struct RefCounted
{
    virtual void unk00(int flags) = 0;

    uint16_t weakCount;
    uint32_t strongCount;
};

struct Handle
{
    RefCounted* ptr;
};

void hkDataObject_operator_assign(Handle* dest, Handle* source)
{
    RefCounted* incoming = source->ptr;
    if (incoming != 0)
    {
        ++incoming->weakCount;
        ++incoming->strongCount;
    }

    RefCounted* previous = dest->ptr;
    if (previous != 0)
    {
        previous->weakCount += (uint16_t)0xffff;
        if (--previous->strongCount == 0)
            previous->unk00(1);
    }

    dest->ptr = source->ptr;
}
}   // namespace ns_hkDataObject_operator_assign

// @f4 0x1417f0200
namespace ns_hkSubString_operator_ne {
// src: PC_PDB_2019 0x1417f0200
// hkSubString::operator!=

class hkBool
{
public:
    hkBool()
        : m_bool(0)
    {
    }

    hkBool(bool value)
        : m_bool(value ? 1 : 0)
    {
    }

    operator bool() const
    {
        return m_bool != 0;
    }

private:
    char m_bool;    // 0x00
};

class hkSubString
{
public:
    hkBool operator==(const char* rhs) const;
    hkBool operator!=(const char* rhs) const;

private:
    const char* m_start;    // 0x00
    const char* m_end;      // 0x08
};

hkBool hkSubString::operator!=(const char* rhs) const
{
    return !(*this == rhs);
}
}   // namespace ns_hkSubString_operator_ne

// @f4 0x1417f0230
namespace ns_hkDataObject_operator_index_hkXmlTagfileReader {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*);
};


void* hkDataObject_operator_index_hkXmlTagfileReader(Object* apArg1, void* apArg2)
{
    apArg1->m0->vf3(apArg2);
    return apArg2;
}
}   // namespace ns_hkDataObject_operator_index_hkXmlTagfileReader

// @f4 0x1417f0250
namespace ns_ReferenceInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void ReferenceInfo_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

void* target(void* self, uint32_t flags) {
    ReferenceInfo_dtor(self);
    if ((flags & 1) && self) {
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, 0x28);
    }
    return self;
}
}   // namespace ns_ReferenceInfo_scalar_deleting_dtor

// @f4 0x1417f02a0
namespace ns_hkArrayBase_hkXmlStreamParser_SubString_clearAndDeallocate {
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

void hkArrayBase_hkXmlStreamParser_SubString_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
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
}   // namespace ns_hkArrayBase_hkXmlStreamParser_SubString_clearAndDeallocate

// @f4 0x1417f0300
namespace ns_hkArrayBase_hkDataObject_clearAndDeallocate_hkXmlTagfileReader {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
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
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    // src: PC_PDB_2019 0x1417f0300
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

typedef unsigned short hkUint16;
typedef int hkInt32;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }

    void removeExternalReference() const
    {
        m_externalCount--;
        removeReference();
    }

    mutable hkUint16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataObject
{
public:
    ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    hkDataObjectImpl* m_impl;
};

template void hkArrayBase<hkDataObject>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkDataObject_clearAndDeallocate_hkXmlTagfileReader

// @f4 0x1417f03a0
namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_expandOne {
// src: PC_PDB_2019 0x1417f03a0
class hkMemoryAllocator
{
public:
	virtual void Unknown00();
};

class hkArrayUtil
{
public:
	static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);
};

namespace hkDataClass
{
	namespace Cinfo
	{
		struct Member
		{
			char m_pad[24];
		};
	}
}

template <typename T>
class hkArrayBase
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	T& _expandOne(hkMemoryAllocator& alloc);
};

// src: PC_PDB_2019 0x1417f03a0
template <typename T>
T& hkArrayBase<T>::_expandOne(hkMemoryAllocator& alloc)
{
	if (m_size == (m_capacityAndFlags & 0x3FFFFFFF))
		hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
	T& ref = m_data[m_size];
	++m_size;
	return ref;
}

template class hkArrayBase<hkDataClass::Cinfo::Member>;
}   // namespace ns_hkArrayBase_hkDataClass_Cinfo_Member_expandOne

// @f4 0x1417f03f0
namespace ns_Reader_parseObjectReference_hkDataArray_Value {
void Reader_parseObjectReferenceImpl_hkDataArray_Value(void*, void*);

void* Reader_parseObjectReference_hkDataArray_Value(void* apArg1, void* apArg2)
{
    Reader_parseObjectReferenceImpl_hkDataArray_Value(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Reader_parseObjectReference_hkDataArray_Value

// @f4 0x1417f0410
namespace ns_Reader_parseObjectReference_hkDataObject_Value {
void Reader_parseObjectReferenceImpl_hkDataObject_Value(void*, void*);

void* Reader_parseObjectReference_hkDataObject_Value(void* apArg1, void* apArg2)
{
    Reader_parseObjectReferenceImpl_hkDataObject_Value(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_Reader_parseObjectReference_hkDataObject_Value

// @f4 0x1417f0430
namespace ns_hkArrayBase_hkDataObject_pushBack {
struct QwordArray;

struct RefCounted {
    uint64_t unk00;
    uint16_t refCount16;
    uint32_t refCount32;
};

struct PtrArray {
    RefCounted** items;
    int32_t size;
    uint32_t capacityBits;
};
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void hkArrayBase_hkDataObject_pushBack(PtrArray* array, void* lock, RefCounted** source)
{
    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(lock, (QwordArray*)array, 8);

    RefCounted** slot = &array->items[array->size];
    if (slot != 0)
    {
        RefCounted* value = *source;
        *slot = value;
        if (value != 0)
        {
            ++value->refCount16;
            ++value->refCount32;
        }
    }
    ++array->size;
}
}   // namespace ns_hkArrayBase_hkDataObject_pushBack

// @f4 0x1417f04a0
namespace ns_ReferenceInfo_assign {
struct RefCounted {
    virtual void unk00(int flags) = 0;
    uint16_t refCount16;
    uint16_t unk0a;
    long refCount;
};

struct Object {
    void* obj;
    uint32_t unk08;
    uint32_t unk0c;
};

struct Entry2 {
    void* obj;
    uint64_t unk08;
};

struct Owner {
    RefCounted* shared;
    Object* entries;
    int32_t entryCount;
    uint32_t unk14;
    Entry2* entries2;
    int32_t entry2Count;
};

void ReferenceInfo_assign(Owner* owner)
{
    int i = 0;
    for (; i < owner->entryCount; i++) {
        RefCounted* shared = owner->shared;
        if (shared) {
            ++shared->refCount16;
            ++shared->refCount;
        }
        Object* entry = &owner->entries[i];
        void* obj = entry->obj;
        void** vtable = *(void***)obj;
        ((void(__fastcall*)(void*, uint32_t, RefCounted*))vtable[0xb0 / 8])(obj, entry->unk08, shared);
        if (shared) {
            --shared->refCount16;
            if (--shared->refCount == 0)
                shared->unk00(1);
        }
    }

    for (int j = 0; j < owner->entry2Count; j++) {
        Entry2* entry = &owner->entries2[j];
        void* obj = entry->obj;
        void** vtable = *(void***)obj;
        ((void(__fastcall*)(void*, uint64_t, RefCounted*))vtable[0xb8 / 8])(obj, entry->unk08, owner->shared);
    }
}
}   // namespace ns_ReferenceInfo_assign

// @f4 0x1417f0590
namespace ns_hkArrayBase_hkDataObject_clear {
typedef uint16_t hkUint16;
typedef uint32_t hkUint32;

class hkBaseObject
{
public:
    virtual ~hkBaseObject() {}
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;

    hkUint16 getMemorySizeAndFlags() const { return static_cast<hkUint16>(m_memSizeAndRefCount >> 16); }

    // The low 16 bits are the reference count; objects without a memory size are not counted.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline void removeReference() const
    {
        if (getMemorySizeAndFlags() != 0)
        {
            hkUint32 oldValue;
            hkUint32 newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = (((oldValue - 1) ^ oldValue) & 0xffff) ^ oldValue;
            } while (_InterlockedCompareExchange(reinterpret_cast<long*>(&m_memSizeAndRefCount),
                                                 static_cast<long>(newValue), static_cast<long>(oldValue)) != static_cast<long>(oldValue));
            if ((newValue & 0xffff) == 0)
            {
                deleteThisReferencedObject();
            }
        }
    }

    mutable hkUint32 m_memSizeAndRefCount;
};

template<typename T>
class hkRefPtr
{
public:
    __forceinline ~hkRefPtr()
    {
        if (m_pntr)
        {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

namespace hkArrayUtil
{
    // (Havok declares this HK_FORCE_INLINE.)
    template<typename T>
    __forceinline void destruct(T* t, int n)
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
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Destroys the elements.
    // src: PC_PDB_2019 0x1417f0590
    void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    // Destroys the elements and frees the buffer (unless it is not owned).
    void _clearAndDeallocate(hkMemoryAllocator& alloc)
    {
        clear();
        if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        {
            alloc.bufFree(m_data, getCapacity() * static_cast<int>(sizeof(T)));
        }
        m_data = 0;
        m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkVector4f
{
public:
    __m128 m_quad;
};

struct hkBool
{
    char m_bool;
};

class hkbEventPayload : public hkReferencedObject
{
};

class hkbEventBase
{
public:
    int                       m_id;
    hkRefPtr<hkbEventPayload> m_payload;
};

class hkbEventProperty : public hkbEventBase
{
};

typedef unsigned short hkUint16;
typedef int hkInt32;

class hkDataRefCounted
{
public:
    virtual ~hkDataRefCounted() {}

    void removeReference() const
    {
        if (--m_count == 0)
        {
            delete this;
        }
    }

    void removeExternalReference() const
    {
        m_externalCount--;
        removeReference();
    }

    mutable hkUint16 m_externalCount;
    mutable hkInt32 m_count;
};

class hkDataObjectImpl : public hkDataRefCounted
{
};

class hkDataObject
{
public:
    ~hkDataObject()
    {
        if (m_impl)
        {
            m_impl->removeExternalReference();
        }
    }

    hkDataObjectImpl* m_impl;
};

template void hkArrayBase<hkDataObject>::clear();
}   // namespace ns_hkArrayBase_hkDataObject_clear

// @f4 0x1417f06c0
namespace ns_hkArray_char_hkContainerHeapAllocator_clearAndDeallocate_hkXmlTagfileReader {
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
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void clearAndDeallocate();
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

// src: PC_PDB_2019 0x1417f06c0
template <>
void hkArray<const char*, hkContainerHeapAllocator>::clearAndDeallocate() {
    this->m_size = 0;
    releaseMemory();
}
}   // namespace ns_hkArray_char_hkContainerHeapAllocator_clearAndDeallocate_hkXmlTagfileReader

// @f4 0x1417f0720
namespace ns_hkArray_clearAndDeallocate_hkXmlTagfileReader {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f0720)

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
}   // namespace ns_hkArray_clearAndDeallocate_hkXmlTagfileReader

// @f4 0x1417f0780
namespace ns_hkArray_hkDataObject_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x1417f0780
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

class DataObject
{
public:
	virtual void DeleteThis(int aFlags);

	unsigned short m_refCount;
	unsigned short m_refPad;
	int m_uiCount;
};

class RefPtr
{
public:
	DataObject* m_p;

	~RefPtr()
	{
		DataObject* p = m_p;
		if (p != 0)
		{
			--p->m_refCount;
			if (--p->m_uiCount == 0)
				p->DeleteThis(1);
		}
	}
};

template <typename T, typename A>
class hkArrayOut
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArrayOut();
};

// src: PC_PDB_2019 0x1417f0780
template <typename T, typename A>
hkArrayOut<T, A>::~hkArrayOut()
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
template hkArrayOut<RefPtr, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_hkDataObject_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x1417f0820
namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_expandOne {
class hkTypeManager
{
public:
    class Type;
};

class hkDataClass
{
public:
    struct Cinfo
    {
        struct Member
        {
            const char* name;
            hkTypeManager::Type* type;
            const void* valuePtr;
        };
    };
};

class hkMemoryAllocator;
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator {};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& allocator, void* array, int elementSize);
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
    Element& expandOne();
};

// src: PC_PDB_2019 0x1417f0820
template <>
hkDataClass::Cinfo::Member& hkArray<hkDataClass::Cinfo::Member, hkContainerHeapAllocator>::expandOne()
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff))
        hkArrayUtil::_reserveMore(hkContainerHeapAllocator_s_alloc, this, sizeof(hkDataClass::Cinfo::Member));
    return m_data[m_size++];
}
}   // namespace ns_hkArray_hkDataClass_Cinfo_Member_hkContainerHeapAllocator_expandOne

// @f4 0x1417f08f0
namespace ns_hkStorageStringMap_int_hkContainerHeapAllocator_insert {
extern char hkContainerHeapAllocator_s_alloc;

void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(void* context);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void* context, bool* flag, void* value);
void* hkString_strDup_char_hkMemoryAllocator(void* source, uint8_t* data);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(void* context, void* value, int64_t index);
void* hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(void* context, void* value);
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(void* context, void* value, int64_t index);

void* hkStorageStringMap_int_hkContainerHeapAllocator_insert(void* context, void* source, int index)
{
    bool flag;
    void* ctx = context;
    void* src = source;
    void* result;
    void* value = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_findKey(ctx);
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(ctx, &flag, value);
    if (!flag)
    {
        result = hkString_strDup_char_hkMemoryAllocator(src, reinterpret_cast<uint8_t*>(&hkContainerHeapAllocator_s_alloc));
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_insert(ctx, result, index);
    }
    else
    {
        result = hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_getKey(ctx, value);
        hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_setValue(ctx, value, index);
    }
    return result;
}
}   // namespace ns_hkStorageStringMap_int_hkContainerHeapAllocator_insert

// @f4 0x1417f09a0
namespace ns_hkStringMap_ReferenceInfo_hkContainerHeapAllocator_isValid {
void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(void*, void*);

void* hkStringMap_ReferenceInfo_hkContainerHeapAllocator_isValid(void* apArg1, void* apArg2)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_isValid(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hkStringMap_ReferenceInfo_hkContainerHeapAllocator_isValid

// @f4 0x1417f09d0
namespace ns_hkArray_hkDataObject_hkContainerHeapAllocator_pushBack {
struct QwordArray;

struct RefCounted {
    uint64_t unk00;
    uint16_t refCount16;
    uint32_t refCount32;
};

struct RefArray {
    RefCounted** items;
    int32_t size;
    uint32_t sizeAndFlags;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void hkArray_hkDataObject_hkContainerHeapAllocator_pushBack(RefArray* array, RefCounted** source)
{
    if (array->size == (int32_t)(array->sizeAndFlags & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 8);

    RefCounted** slot = &array->items[array->size];
    if (slot != 0)
    {
        RefCounted* object = *source;
        *slot = object;
        if (object != 0)
        {
            ++object->refCount16;
            ++object->refCount32;
        }
    }
    ++array->size;
}
}   // namespace ns_hkArray_hkDataObject_hkContainerHeapAllocator_pushBack

// @f4 0x1417f0a40
namespace ns_ReferenceInfo_remember_hkDataArray_Value {
struct QwordArray;

struct PairEntry
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairArray
{
    PairEntry* data;
    int32_t size;
    uint32_t capacityBits;
};

struct PairArrayOwner
{
    uint32_t unk00;
    uint32_t unk04;
    PairArray array;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void ReferenceInfo_remember_hkDataArray_Value(PairArrayOwner* owner, const PairEntry* entry)
{
    PairArray* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 0x10);

    PairEntry* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_ReferenceInfo_remember_hkDataArray_Value

// @f4 0x1417f0aa0
namespace ns_ReferenceInfo_remember_hkDataObject_Value {
struct QwordArray;

struct PairEntry
{
    uint64_t unk00;
    uint64_t unk08;
};

struct PairArray
{
    PairEntry* data;
    int32_t size;
    uint32_t capacityBits;
};

struct PairArrayOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    PairArray array;
};

extern char hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserveMore(void*,QwordArray*,uint32_t);

void ReferenceInfo_remember_hkDataObject_Value(PairArrayOwner* owner, const PairEntry* entry)
{
    PairArray* array = &owner->array;

    if (array->size == (int32_t)(array->capacityBits & 0x3fffffff))
        hkArrayUtil_reserveMore(&hkContainerHeapAllocator_s_alloc, (QwordArray*)array, 0x10);

    PairEntry* slot = array->data + array->size;
    if (slot != 0)
        *slot = *entry;

    array->size++;
}
}   // namespace ns_ReferenceInfo_remember_hkDataObject_Value

// @f4 0x1417f0b40
namespace ns_hkArray_float_hkContainerHeapAllocator_setSize_hkXmlTagfileReader {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1417f0b40 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem {
    uint8_t unk00[4];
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

// src: PC_PDB_2019 0x1417f0b40
template <>
void hkArray<Elem, Alloc_1417f0b40>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1417f0b40::get(), this, newCap, static_cast<int>(sizeof(Elem)));
    }
    m_size = n;
}
}   // namespace ns_hkArray_float_hkContainerHeapAllocator_setSize_hkXmlTagfileReader
