// Functions of Havok/behavior/behavior/classes/reflections/hkbEventsFromRangeModifierReflection in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <intrin.h>
#include <xmmintrin.h>
#include <stdint.h>
#include "hkPlanarPrelude.h"

// @f4 0x141de29d0
namespace ns_finishLoadedObjecthkbEventRangeData {
// Empty stub: returns immediately without touching any state.
void finishLoadedObjecthkbEventRangeData() {
}
}   // namespace ns_finishLoadedObjecthkbEventRangeData

// @f4 0x141de29e0
namespace ns_cleanupLoadedObjecthkbEventRangeData {
// src: PC_PDB_2019 0x141de29e0

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger {
    uint8_t unk00[0x10];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace ns_cleanupLoadedObjecthkbEventRangeData

// @f4 0x141de2a50
namespace ns_finishLoadedObjecthkbEventRangeDataArray {
// Same code as 0x1417b9d40 (matched). Original name unknown.

extern uint8_t hkbEventRangeDataArray_vftable;

void finishLoadedObjecthkbEventRangeDataArray(void* p)
{
    if (p != nullptr)
    {
        *(void**)p = &hkbEventRangeDataArray_vftable;
    }
}
}   // namespace ns_finishLoadedObjecthkbEventRangeDataArray

// @f4 0x141de2a70
namespace ns_cleanupLoadedObjecthkbEventRangeDataArray {
// Same code as 0x14174c600 (matched). Original name unknown.

struct Object;

struct Object
{
    virtual void vf0(int);
};

void cleanupLoadedObjecthkbEventRangeDataArray(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEventRangeDataArray

// @f4 0x141de2a80
namespace ns_getVtablehkbEventRangeDataArray {
extern unsigned char hkbEventRangeDataArray_vftable[];

void* getVtablehkbEventRangeDataArray()
{
    return hkbEventRangeDataArray_vftable;
}
}   // namespace ns_getVtablehkbEventRangeDataArray

// @f4 0x141de2a90
namespace ns_finishLoadedObjecthkbEventsFromRangeModifier {
void hkbEventsFromRangeModifier_ctor_hkFinishLoadedObjectFlag(void* object);

void finishLoadedObjecthkbEventsFromRangeModifier(void* object)
{
    if (object != 0)
        hkbEventsFromRangeModifier_ctor_hkFinishLoadedObjectFlag(object);
}
}   // namespace ns_finishLoadedObjecthkbEventsFromRangeModifier

// @f4 0x141de2ab0
namespace ns_cleanupLoadedObjecthkbEventsFromRangeModifier {
struct Object;

struct Object
{
    virtual void vf0(int);
};


void cleanupLoadedObjecthkbEventsFromRangeModifier(Object* apArg1)
{
    apArg1->vf0(0);
}
}   // namespace ns_cleanupLoadedObjecthkbEventsFromRangeModifier

// @f4 0x141de2ac0
namespace ns_getVtablehkbEventsFromRangeModifier {
// src: REASONED 0x141de2ac0

class hkFinishLoadedObjectFlag
{
public:
    hkFinishLoadedObjectFlag(bool finishing) : m_finishing(finishing) {}

    bool m_finishing;
};

class hkbEventsFromRangeModifier
{
public:
    hkbEventsFromRangeModifier(hkFinishLoadedObjectFlag flag);

    void* m_name;
    unsigned char m_reserved[120];
};

void* getDefaulthkbEventsFromRangeModifierName()
{
    hkbEventsFromRangeModifier data(hkFinishLoadedObjectFlag(false));
    return data.m_name;
}
}   // namespace ns_getVtablehkbEventsFromRangeModifier

// @f4 0x141de2ae0
namespace ns_hkArrayUtil_destruct_hkbEventRangeData {
// src: PC_PDB_2019 0x141de2ae0
class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct hkbEventRangeData
{
public:
	char m_pad0[0x10];
	hkReferencedObject* m_pData;
	char m_pad1[8];

	~hkbEventRangeData()
	{
		if (m_pData != 0)
			m_pData->removeReference();
		m_pData = 0;
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x141de2ae0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<hkbEventRangeData>(hkbEventRangeData* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkbEventRangeData

// @f4 0x141de2bc0
namespace ns_hkArray_hkbEventRangeData_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x141de2bc0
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

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem
{
	char m_head[16];
	hkReferencedObject* m_ref;
	char m_tail[8];

	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141de2bc0
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbEventRangeData_hkContainerHeapAllocator_dtor

// @f4 0x141de2ca0
namespace ns_hkbEventRangeData_dtor {
// src: PC_PDB_2019 0x141de2ca0

struct hkRefObj {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void destroy();
    union {
        struct {
            uint16_t refCount;
            uint16_t memSizeAndFlags;
        };
        long combined;
    };

    void removeReference() {
        if (memSizeAndFlags != 0) {
            for (;;) {
                long oldVal = combined;
                long newVal = (oldVal & 0xFFFF0000) | ((oldVal - 1) & 0xFFFF);
                if (_InterlockedCompareExchange(&combined, newVal, oldVal) == oldVal) {
                    if (static_cast<uint16_t>(newVal) == 0) {
                        destroy();
                    }
                    break;
                }
            }
        }
    }
};

struct hkbClipTrigger {
    uint8_t unk00[0x10];
    hkRefObj* m_pntr;
};

void target(hkbClipTrigger* self) {
    if (self->m_pntr) {
        self->m_pntr->removeReference();
    }
    self->m_pntr = nullptr;
}
}   // namespace ns_hkbEventRangeData_dtor

// @f4 0x141de2e20
namespace ns_hkbEventRangeData_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkbEventRangeData_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkbEventRangeData_operator_delete

// @f4 0x141de2e60
namespace ns_hkbEventRangeDataArray_operator_delete {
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

void hkbEventRangeDataArray_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbEventRangeDataArray_operator_delete

// @f4 0x141de2eb0
namespace ns_hkbEventRangeData_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

struct hkMemoryRouter {
    uint8_t pad[0x58];
    hkMemoryAllocator* m_heap;
};

struct hkReferencedObject {
    virtual ~hkReferencedObject() {}
    virtual void vfn1() {}
    virtual void vfn2() {}
    virtual void deleteThisAndControls() = 0;

    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;

    void removeReference() const {
        if (m_referenceCount != 0) {
            long prev;
            long next;
            do {
                prev = *reinterpret_cast<const long*>(&m_memSizeAndFlags);
                next = (prev & 0xFFFF0000) | ((prev - 1) & 0xFFFF);
            } while (_InterlockedCompareExchange(
                         reinterpret_cast<long*>(const_cast<uint16_t*>(&m_memSizeAndFlags)),
                         next,
                         prev) != prev);
            if ((next & 0xFFFF) == 0) {
                const_cast<hkReferencedObject*>(this)->deleteThisAndControls();
            }
        }
    }
};

struct hkbEventProperty {
    int32_t m_id;
    hkReferencedObject* m_payload;

    ~hkbEventProperty() {
        if (m_payload) {
            m_payload->removeReference();
        }
        m_payload = nullptr;
    }
};

struct hkbEventRangeData {
    float m_upperBound;
    hkbEventProperty m_event;
    int8_t m_eventMode;

    static void operator delete(void* p) {
        if (p) {
            hkMemoryRouter* pRouter = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
            pRouter->m_heap->blockFree(p, sizeof(hkbEventRangeData));
        }
    }
};

void* hkbEventRangeData_scalar_deleting_dtor(hkbEventRangeData* pThis, unsigned int flags) {
    pThis->~hkbEventRangeData();
    if (flags & 1) {
        hkbEventRangeData::operator delete(pThis);
    }
    return pThis;
}
}   // namespace ns_hkbEventRangeData_scalar_deleting_dtor

// @f4 0x141de2f50
namespace ns_hkbEventRangeDataArray_scalar_deleting_dtor {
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
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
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

extern void hkbEventRangeDataArray_dtor(hkReferencedObject* self);

void* hkbEventRangeDataArray_scalar_deleting_dtor(hkReferencedObject* self, unsigned int flags)
{
    hkbEventRangeDataArray_dtor(self);
    if (flags & 1)
    {
        hkReferencedObject::operator delete(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkbEventRangeDataArray_scalar_deleting_dtor

// @f4 0x141de2fb0
namespace ns_hkArrayBase_hkbEventRangeData_clearAndDeallocate {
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
    // src: PC_PDB_2019 0x141de2fb0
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

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

struct hkbEventRangeData
{
    enum EventRangeMode
    {
        EVENT_MODE_SEND_ON_ENTER_RANGE = 0,
        EVENT_MODE_SEND_WHEN_IN_RANGE = 1
    };

    float                                   m_upperBound;
    hkbEventProperty                        m_event;
    hkEnum<EventRangeMode, signed char>     m_eventMode;
};

template void hkArrayBase<hkbEventRangeData>::_clearAndDeallocate(hkMemoryAllocator& alloc);
}   // namespace ns_hkArrayBase_hkbEventRangeData_clearAndDeallocate

// @f4 0x141de3090
namespace ns_hkArrayBase_hkbEventRangeData_clear {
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
    // src: PC_PDB_2019 0x141de3090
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

template<typename ENUM, typename STORAGE>
class hkEnum
{
public:
    STORAGE m_storage;
};

struct hkbEventRangeData
{
    enum EventRangeMode
    {
        EVENT_MODE_SEND_ON_ENTER_RANGE = 0,
        EVENT_MODE_SEND_WHEN_IN_RANGE = 1
    };

    float                                   m_upperBound;
    hkbEventProperty                        m_event;
    hkEnum<EventRangeMode, signed char>     m_eventMode;
};

template void hkArrayBase<hkbEventRangeData>::clear();
}   // namespace ns_hkArrayBase_hkbEventRangeData_clear

// @f4 0x141de3140
namespace ns_hkArray_hkbEventRangeData_hkContainerHeapAllocator_clearAndDeallocate {
// src: PC_PDB_2019 0x141de3140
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

class hkReferencedObject
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void DeleteThis() const;

	union
	{
		mutable volatile long m_memSizeAndRefCount;
		struct
		{
			unsigned short m_refCount;
			unsigned short m_memSize;
		};
	};

	void removeReference() const
	{
		if (m_memSize == 0)
			return;
		for (;;)
		{
			long old = m_memSizeAndRefCount;
			long value = (long)((((unsigned int)old - 1) ^ (unsigned int)old) & 0xFFFF) ^ old;
			if (_InterlockedCompareExchange(&m_memSizeAndRefCount, value, old) == old)
			{
				if ((unsigned short)value == 0)
					DeleteThis();
				break;
			}
		}
	}
};

struct Elem
{
	char m_head[16];
	hkReferencedObject* m_ref;
	char m_tail[8];

	~Elem()
	{
		if (m_ref != 0)
			m_ref->removeReference();
		m_ref = 0;
	}
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray();
};

// src: PC_PDB_2019 0x141de3140
template <typename T, typename A>
hkArray<T, A>::~hkArray()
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
template hkArray<Elem, hkContainerHeapAllocator>::~hkArray();
}   // namespace ns_hkArray_hkbEventRangeData_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x142afbd40
namespace ns_init_hkbEventRangeDataArrayClass {
extern unsigned char hkbEventRangeDataArrayClass_Members[];
extern unsigned char hkReferencedObjectClass_2[];
extern unsigned char hkbEventRangeDataArrayClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventRangeDataArrayClass()
{
    hkClass_ctor(hkbEventRangeDataArrayClass, "hkbEventRangeDataArray", hkReferencedObjectClass_2, 32, 0, 0, 0, 0, hkbEventRangeDataArrayClass_Members, 1, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEventRangeDataArrayClass

// @f4 0x142afbdb0
namespace ns_init_hkbEventRangeDataArrayTypeInfo {
void finishLoadedObjecthkbEventRangeDataArray(void* object);
void cleanupLoadedObjecthkbEventRangeDataArray(void* object);
void* getVtablehkbEventRangeDataArray();

struct TypeInfo
{
    const char* name;                     // 0x00
    const char* scopedName;               // 0x08
    void (*finishLoaded)(void* object);   // 0x10
    void (*cleanupLoaded)(void* object);  // 0x18
    void* classInfo;                      // 0x20
    uint64_t size;                        // 0x28
};

extern TypeInfo hkbEventRangeDataArrayTypeInfo;

// Registers the Havok type info for hkbEventRangeDataArray (src: STRING "hkbEventRangeDataArray").
void init_hkbEventRangeDataArrayTypeInfo()
{
    void* classInfo = getVtablehkbEventRangeDataArray();
    hkbEventRangeDataArrayTypeInfo.name = "hkbEventRangeDataArray";
    hkbEventRangeDataArrayTypeInfo.scopedName = "!hkbEventRangeDataArray";
    hkbEventRangeDataArrayTypeInfo.finishLoaded = finishLoadedObjecthkbEventRangeDataArray;
    hkbEventRangeDataArrayTypeInfo.cleanupLoaded = cleanupLoadedObjecthkbEventRangeDataArray;
    hkbEventRangeDataArrayTypeInfo.classInfo = classInfo;
    hkbEventRangeDataArrayTypeInfo.size = 0x20;
}
}   // namespace ns_init_hkbEventRangeDataArrayTypeInfo

// @f4 0x142afbe10
namespace ns_init_hkbEventRangeDataClass {
extern unsigned char hkbEventRangeDataEnums[];
extern unsigned char hkbEventRangeData_Default[];
extern unsigned char hkbEventRangeDataClass_Members[];
extern unsigned char hkbEventRangeDataClass[];

void hkClass_ctor(void*, const char*, int, uint32_t, int64_t, int, void*, uint32_t, void*, uint32_t, void*, int64_t, int, int);

void init_hkbEventRangeDataClass()
{
    hkClass_ctor(hkbEventRangeDataClass, "hkbEventRangeData", 0, 32, 0, 0, hkbEventRangeDataEnums, 1, hkbEventRangeDataClass_Members, 3, hkbEventRangeData_Default, 0, 0, 0);
}
}   // namespace ns_init_hkbEventRangeDataClass

// @f4 0x142afbe80
namespace ns_init_hkbEventRangeDataClass_Members {
extern uint64_t hkbEventRangeDataEventRangeModeEnum;
extern uint64_t hkbEventRangeDataClass_Members_2_m_enum;

void init_hkbEventRangeDataClass_Members()
{
    hkbEventRangeDataClass_Members_2_m_enum = hkbEventRangeDataEventRangeModeEnum;
}
}   // namespace ns_init_hkbEventRangeDataClass_Members

// @f4 0x142afbe90
namespace ns_init_hkbEventsFromRangeModifierClass {
extern unsigned char hkbEventsFromRangeModifier_Members[];
extern unsigned char hkbModifierClass[];
extern unsigned char hkbEventsFromRangeModifierClass[];

void hkClass_ctor(void*, const char*, void*, uint32_t, int64_t, int, int64_t, int, void*, uint32_t, int64_t, int64_t, int, int);

void init_hkbEventsFromRangeModifierClass()
{
    hkClass_ctor(hkbEventsFromRangeModifierClass, "hkbEventsFromRangeModifier", hkbModifierClass, 120, 0, 0, 0, 0, hkbEventsFromRangeModifier_Members, 4, 0, 0, 0, 0);
}
}   // namespace ns_init_hkbEventsFromRangeModifierClass

// @f4 0x142afbf00
namespace ns_init_hkbEventsFromRangeModifierTypeInfo {
extern const char* hkbEventsFromRangeModifierTypeInfo;
extern const char* hkbEventsFromRangeModifierTypeInfo_m_scopedName;
extern void* hkbEventsFromRangeModifierTypeInfo_m_finishLoadedObjectFunction;
extern void* hkbEventsFromRangeModifierTypeInfo_m_cleanupLoadedObjectFunction;
extern void* hkbEventsFromRangeModifierTypeInfo_m_vtable;
extern unsigned __int64 hkbEventsFromRangeModifierTypeInfo_m_size;
void* getVtablehkbEventsFromRangeModifier();
void finishLoadedObjecthkbEventsFromRangeModifier(void* apObject);
void cleanupLoadedObjecthkbEventsFromRangeModifier(void* apObject);

void init_hkbEventsFromRangeModifierTypeInfo()
{
	void* pType = getVtablehkbEventsFromRangeModifier();
	hkbEventsFromRangeModifierTypeInfo = "hkbEventsFromRangeModifier";
	hkbEventsFromRangeModifierTypeInfo_m_scopedName = "!hkbEventsFromRangeModifier";
	hkbEventsFromRangeModifierTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkbEventsFromRangeModifier;
	hkbEventsFromRangeModifierTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkbEventsFromRangeModifier;
	hkbEventsFromRangeModifierTypeInfo_m_vtable = pType;
	hkbEventsFromRangeModifierTypeInfo_m_size = 0x78;
}
}   // namespace ns_init_hkbEventsFromRangeModifierTypeInfo
