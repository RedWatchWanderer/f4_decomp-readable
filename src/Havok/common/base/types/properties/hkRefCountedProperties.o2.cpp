// Functions of Havok/common/base/types/properties/hkRefCountedProperties in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <xmmintrin.h>

// @f4 0x1414d8040
namespace ns_hkArrayBase_hkRefCountedProperties_Entry_reserve {
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hkRefCountedProperties_Entry_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x10);
        return res;
    }
    *res = 0;
    return res;
}
}   // namespace ns_hkArrayBase_hkRefCountedProperties_Entry_reserve

// @f4 0x1414d80c0
namespace ns_hkArrayBase_hkRefCountedProperties_Entry_clear {
// The base of Havok's reference-counted objects.  src: modding community (Buffout 4 PDB)
class hkReferencedObject {
public:
    // Slot order: src: reasoned (deleteThisReferencedObject is slot 3)
    virtual ~hkReferencedObject();
    virtual void* getClassType();
    virtual void* __first_virtual_table_function__();
    virtual void deleteThisReferencedObject();

    // Drops one reference (the count is the low 16 bits; objects with no size are static and never counted).
    // src: reasoned
    void removeReference()
    {
        if (m_memSize != 0) {
            long oldValue;
            long newValue;
            do {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xFFFF);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((newValue & 0xFFFF) == 0) {
                deleteThisReferencedObject();
            }
        }
    }

    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSize;
        };
    };
};


// A counted reference to a Havok object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkRefPtr {
public:
    ~hkRefPtr()
    {
        if (m_pntr) {
            m_pntr->removeReference();
        }
        m_pntr = 0;
    }

    T* m_pntr;
};


// class key unknown (no RTTI)
class hkRefCountedProperties {
public:
    // class key unknown (no RTTI)
    struct Entry {
    public:
        hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
        uint8_t pad08[0x8];  // src: reasoned (the loop step)
    };
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = count - 1; i >= 0; i--) {
            elements[i].~T();
        }
    }
};

// Havok's heap allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (bufFree is slot 4)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& numBytes);
    virtual void bufFree(void* buffer, int numBytes);
};

// The storage of Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF, DONT_DEALLOCATE_FLAG = 0x80000000 };

    void clear();
    void _clearAndDeallocate(hkMemoryAllocator& allocator);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Destroys every item; keeps the block.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayBase<hkRefCountedProperties::Entry>::clear()
{
    hkRefCountedProperties::Entry* elements = m_data;
    for (int i = m_size - 1; i >= 0; i--) {
        elements[i].~Entry();
    }
    m_size = 0;
}
}   // namespace ns_hkArrayBase_hkRefCountedProperties_Entry_clear

// @f4 0x1414d8170
namespace ns_hkArray_clearAndDeallocate_hkRefCountedProperties {
// One allocator object in .data (hkContainerHeapAllocator::s_alloc); its
// vtable's fifth entry frees a block.  // src: PDB 1.10.155
struct AllocatorVTable {
	void (*unknown00)();
	void (*unknown08)();
	void (*unknown10)();
	void (*unknown18)();
	void (*bufFree)(void* allocator, void* block, uint32_t byteCount);
};

struct HeapAllocator {
	AllocatorVTable* vtable;
};

extern HeapAllocator hkContainerHeapAllocator_s_alloc; // hkContainerHeapAllocator::s_alloc // src: PDB 1.10.155

// Polymorphic root of the Havok object hierarchy. // src: PDB 1.10.155
struct hkBaseObject {
	virtual ~hkBaseObject() {}
	virtual void __first_virtual_table_function__() {}
};

// Reference-counted Havok base object. m_memSizeAndRefCount packs the
// allocation size in its high word and the reference count in its low word;
// a zero size disables reference counting. // src: PDB 1.10.155
struct hkReferencedObject : hkBaseObject {
	virtual const void* GetClassType() const { return nullptr; }
	virtual void DeleteThisReferencedObject() const {}
	union {
		volatile long m_memSizeAndRefCount;
		struct {
			uint16_t m_refCount;
			uint16_t m_memSize;
		};
	};
};

// Owned pointer that takes part in the reference count. // src: PDB 1.10.155
template <typename T>
struct hkRefPtr {
	T* m_pntr;
};

// One property slot: a referenced object plus its key and flags. // src: PDB 1.10.155
struct hkRefCountedProperties {
	struct Entry {
		hkRefPtr<hkReferencedObject> m_object; // 0x00
		uint16_t m_key;                        // 0x08
		uint16_t m_flags;                      // 0x0a
	};
};

// Havok growable array. m_capacityAndFlags stores the element capacity in its
// low 30 bits; a negative value means inplace storage that must not be freed.
// // src: PDB 1.10.155
template <typename T>
struct hkArrayBase {
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// Allocator that hands the request to the heap. // src: PDB 1.10.155
struct hkContainerHeapAllocator {
};

template <typename T, typename A>
struct hkArray : hkArrayBase<T> {
	void clearAndDeallocate();
};

// Empties the array in reverse order, releasing each entry's object, then
// returns the entry storage to the heap. // src: PDB 1.10.155
// (hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::clearAndDeallocate)
void __fastcall hkArray_clearAndDeallocate_hkRefCountedProperties(hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>* arArray)
{
	int last = arArray->m_size - 1;
	__int64 index = last;
	if (last >= 0)
	{
		hkRefCountedProperties::Entry* entry = &arArray->m_data[index];
		do
		{
			hkReferencedObject* object = entry->m_object.m_pntr;
			if (object != nullptr && object->m_memSize != 0)
			{
				long previous;
				long updated;
				do
				{
					previous = object->m_memSizeAndRefCount;
					updated = previous ^ (((previous - 1) ^ previous) & 0xffff);
				} while (_InterlockedCompareExchange(&object->m_memSizeAndRefCount, updated, previous) != previous);
				if ((uint16_t)updated == 0)
				{
					object->DeleteThisReferencedObject();
				}
			}
			entry->m_object.m_pntr = nullptr;
			--entry;
			--index;
		} while (index >= 0);
	}

	int capacity = arArray->m_capacityAndFlags;
	arArray->m_size = 0;
	if (capacity >= 0)
	{
		hkContainerHeapAllocator_s_alloc.vtable->bufFree(&hkContainerHeapAllocator_s_alloc, arArray->m_data, 16 * (capacity & 0x3fffffff));
	}
	arArray->m_data = nullptr;
	arArray->m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_hkRefCountedProperties

// @f4 0x1414d8240
namespace ns_hkArray_hkRefCountedProperties_Entry_hkContainerHeapAllocator_expandOne {
typedef unsigned short hkUint16;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    // Default-constructs n elements (the non-POD path).
    template<typename T>
    static void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // Appends one default-constructed element and returns it.
    // (Havok declares this HK_FORCE_INLINE.)
    __forceinline T& _expandOne(hkMemoryAllocator& alloc)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::construct(m_data + m_size, 1);
        return m_data[m_size++];
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkReferencedObject;

template<typename T>
class hkRefPtr
{
public:
    hkRefPtr() : m_pntr(0) {}

    T* m_pntr;
};

class hkRefCountedProperties
{
public:
    enum
    {
        INVALID_PROPERTY_KEY = 0xffff
    };

    struct Entry
    {
        Entry() : m_key(INVALID_PROPERTY_KEY), m_flags(0) {}

        hkRefPtr<hkReferencedObject> m_object;
        hkUint16                     m_key;
        hkUint16                     m_flags;
    };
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
    // src: PC_PDB_2019 0x1414d8240
    T& expandOne()
    {
        return this->_expandOne(Allocator::get(this));
    }
};

template hkRefCountedProperties::Entry& hkArray<hkRefCountedProperties::Entry, hkContainerHeapAllocator>::expandOne();
}   // namespace ns_hkArray_hkRefCountedProperties_Entry_hkContainerHeapAllocator_expandOne

// @f4 0x1414d82d0
namespace ns_hkArrayBase_hkRefCountedProperties_Entry_removeAt {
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
    hkRefPtr() : m_pntr(0) {}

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

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // (Havok declares these HK_FORCE_INLINE.)
    template<typename T>
    static __forceinline void destruct(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
        {
            t[i].~T();
        }
    }

    template<typename T>
    static __forceinline void construct(T* t, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            new (t + i) T();
        }
    }
};

namespace hkMemUtil
{
    // Copies one SIZE-byte object as 64-bit words.
    template<int SIZE, int ALIGN>
    inline void memCpyOneAligned(void* dst, const void* src)
    {
        for (int i = 0; i < SIZE; i += 8)
        {
            *reinterpret_cast<unsigned __int64*>(static_cast<char*>(dst) + i) = *reinterpret_cast<const unsigned __int64*>(static_cast<const char*>(src) + i);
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

    // Destroys element index and moves the last element into its place.
    // src: PC_PDB_2019 0x1414d82d0
    void removeAt(int index)
    {
        hkArrayUtil::destruct(m_data + index, 1);
        m_size--;
        if (m_size != index)
        {
            hkMemUtil::memCpyOneAligned<sizeof(T), 8>(m_data + index, m_data + m_size);
        }
    }

    void _setSize(hkMemoryAllocator& alloc, int n)
    {
        _reserve(alloc, n);
        hkArrayUtil::destruct(m_data + n, m_size - n);
        hkArrayUtil::construct(m_data + m_size, n - m_size);
        m_size = n;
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

class hkRefCountedProperties
{
public:
    struct Entry
    {
        hkRefPtr<hkReferencedObject> m_object;
        unsigned short               m_key;
        unsigned short               m_flags;
    };
};

template void hkArrayBase<hkRefCountedProperties::Entry>::removeAt(int index);
}   // namespace ns_hkArrayBase_hkRefCountedProperties_Entry_removeAt

// @f4 0x1414d8390
namespace ns_hkRefPtr_hkReferencedObject_setAndDontIncrementRefCount {
// Replaces the held object pointer without adding a reference to the new one; the old object loses a reference
// (the low 16 bits of its count word) and deletes itself when that reaches zero.

struct CountedObject
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void DeleteThis();

	uint16_t refCount;  // 08
	uint16_t unk0A;     // 0A
};

struct CountedObjectPtr
{
	void hkRefPtr_hkReferencedObject_setAndDontIncrementRefCount(CountedObject* a_object);

	CountedObject* object;  // 00
};

void CountedObjectPtr::hkRefPtr_hkReferencedObject_setAndDontIncrementRefCount(CountedObject* a_object)
{
	CountedObject* old = object;
	if (old && old != a_object && old->unk0A != 0) {
		long* countWord = (long*)&old->refCount;
		uint32_t expected;
		uint32_t desired;
		do {
			expected = *countWord;
			desired = (expected & 0xFFFF0000) | ((expected - 1) & 0xFFFF);
		} while ((uint32_t)_InterlockedCompareExchange(countWord, desired, expected) != expected);
		if ((uint16_t)desired == 0)
			old->DeleteThis();
	}
	object = a_object;
}
}   // namespace ns_hkRefPtr_hkReferencedObject_setAndDontIncrementRefCount
