// Functions of Havok/behavior/utilities/generator/customtest/hkbCustomTestGenerator in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x141f49910
namespace ns_hkbCustomTestGeneratorHiddenTypes_ctor_hkbCustomTestGeneratorHiddenTypes {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void hkbReferencePoseGenerator_ctor_hkbReferencePoseGenerator(ConstructedObject* object);

extern const char hkbCustomTestGeneratorHiddenTypes_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* hkbCustomTestGeneratorHiddenTypes_ctor_hkbCustomTestGeneratorHiddenTypes(ConstructedObject* object)
{
    hkbReferencePoseGenerator_ctor_hkbReferencePoseGenerator(object);
    object->vtable = &hkbCustomTestGeneratorHiddenTypes_vftable;
    return object;
}
}   // namespace ns_hkbCustomTestGeneratorHiddenTypes_ctor_hkbCustomTestGeneratorHiddenTypes

// @f4 0x141f49940
namespace ns_hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbCustomTestGeneratorHiddenTypes_vftable[];
void hkbReferencePoseGenerator_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkbReferencePoseGenerator_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hkbCustomTestGeneratorHiddenTypes_vftable;
    return apArg1;
}
}   // namespace ns_hkbCustomTestGeneratorHiddenTypes_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f49970
namespace ns_hkbCustomTestGeneratorSimpleTypes_ctor_hkbCustomTestGeneratorSimpleTypes {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xa0];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    void* mb0; // +0xb0
    unsigned char mb8; // +0xb8
};

struct Object2
{
    uint8_t pad0[0xa8];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x7];
    void* mb0; // +0xb0
    unsigned char mb8; // +0xb8
};

extern unsigned char hkbCustomTestGeneratorSimpleTypes_vftable[];
void hkStringPtr_ctor_void(void*);
void hkStringPtr_operator_assign_hkStringPtr(void*, void*);
void hkString_memCpy(void*, void*, int);
void hkbCustomTestGeneratorHiddenTypes_ctor_hkbCustomTestGeneratorHiddenTypes(void*, void*);

void* hkbCustomTestGeneratorSimpleTypes_ctor_hkbCustomTestGeneratorSimpleTypes(Object* apArg1, Object2* apArg2)
{
    hkbCustomTestGeneratorHiddenTypes_ctor_hkbCustomTestGeneratorHiddenTypes(apArg1, apArg2);
    apArg1->m0 = hkbCustomTestGeneratorSimpleTypes_vftable;
    hkStringPtr_ctor_void(&apArg1->mb8);
    hkString_memCpy(&apArg1->ma8, &apArg2->ma8, 0x55);
    apArg1->mb0 = apArg2->mb0;
    hkStringPtr_operator_assign_hkStringPtr(&apArg1->mb8, &apArg2->mb8);
    return apArg1;
}
}   // namespace ns_hkbCustomTestGeneratorSimpleTypes_ctor_hkbCustomTestGeneratorSimpleTypes

// @f4 0x141f49a40
namespace ns_hkbCustomTestGeneratorComplexTypes_ctor_hkbCustomTestGeneratorComplexTypes {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0xf8];
    void* m100; // +0x100
    unsigned char m108; // +0x108
};

struct Object2
{
    uint8_t pad0[0x100];
    void* m100; // +0x100
    unsigned char m108; // +0x108
};


extern unsigned char hkbCustomTestGeneratorComplexTypes_vftable[];
void hkString_memCpy(void*, void*, int);
void hkbCustomTestGeneratorSimpleTypes_ctor_hkbCustomTestGeneratorSimpleTypes(void*, void*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

void* hkbCustomTestGeneratorComplexTypes_ctor_hkbCustomTestGeneratorComplexTypes(Object* apArg1, Object2* apArg2)
{
    hkbCustomTestGeneratorSimpleTypes_ctor_hkbCustomTestGeneratorSimpleTypes(apArg1, apArg2);
    apArg1->m0 = hkbCustomTestGeneratorComplexTypes_vftable;
    if (apArg2->m100 != 0)
    {
        HkAddReference(apArg2->m100);
    }
    apArg1->m100 = apArg2->m100;
    hkString_memCpy(&apArg1->m108, &apArg2->m108, 0x69);
    return apArg1;
}
}   // namespace ns_hkbCustomTestGeneratorComplexTypes_ctor_hkbCustomTestGeneratorComplexTypes

// @f4 0x141f49ae0
namespace ns_hkbCustomTestGeneratorComplexTypes_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbCustomTestGeneratorComplexTypes_vftable[];
void hkbCustomTestGeneratorSimpleTypes_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbCustomTestGeneratorComplexTypes_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkbCustomTestGeneratorSimpleTypes_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hkbCustomTestGeneratorComplexTypes_vftable;
    return apArg1;
}
}   // namespace ns_hkbCustomTestGeneratorComplexTypes_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f4adc0
namespace ns_hkbCustomTestGeneratorNestedTypesBase_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkbCustomTestGeneratorNestedTypesBase_vftable[];
void hkbCustomTestGeneratorComplexTypes_ctor_hkFinishLoadedObjectFlag(void*);

void* hkbCustomTestGeneratorNestedTypesBase_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    hkbCustomTestGeneratorComplexTypes_ctor_hkFinishLoadedObjectFlag(apArg1);
    apArg1->m0 = hkbCustomTestGeneratorNestedTypesBase_vftable;
    return apArg1;
}
}   // namespace ns_hkbCustomTestGeneratorNestedTypesBase_ctor_hkFinishLoadedObjectFlag

// @f4 0x141f4c030
namespace ns_hkArray_hkbCustomIdSelector_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141f4c030)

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
}   // namespace ns_hkArray_hkbCustomIdSelector_hkContainerHeapAllocator_dtor

// @f4 0x141f4c090
namespace ns_hkArray_dtor_hkbCustomTestGenerator {
// src: PC_PDB_2019 0x141f4c090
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
	virtual ~Elem();

	char m_pad[696];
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

// src: PC_PDB_2019 0x141f4c090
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
template hkArrayOut<Elem, hkContainerHeapAllocator>::~hkArrayOut();
}   // namespace ns_hkArray_dtor_hkbCustomTestGenerator

// @f4 0x141f4c140
namespace ns_hkArray_hkRefPtr_hkbCustomIdSelector_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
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

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbCustomIdSelector : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f4c140
template <>
hkArray<hkRefPtr<hkbCustomIdSelector>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkbCustomIdSelector_hkContainerHeapAllocator_dtor

// @f4 0x141f4c210
namespace ns_hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllocator_dtor {
// Havok array of reference-counted pointers: releases every element, newest first, then frees the
// buffer unless the array does not own it.

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

// The container heap allocator's shared instance.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject() const;

    void removeReference() const
    {
        if ((m_memSizeAndRefCount >> 16) & 0xffff)
        {
            long expected;
            long desired;
            do
            {
                expected = m_memSizeAndRefCount;
                desired = (expected & ~0xffff) | ((expected - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, desired, expected) != expected);
            if ((desired & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    mutable long m_memSizeAndRefCount;
};

template <class T>
class hkRefPtr
{
public:
    ~hkRefPtr()
    {
        if (m_pntr)
            m_pntr->removeReference();
        m_pntr = 0;
    }

    T* m_pntr;
};

// A reference to any referenced object (it also keeps its class, not used here).
class hkRefVariant : public hkRefPtr<hkReferencedObject>
{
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

template <class T, class Allocator>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3fffffff,
        DONT_DEALLOCATE_FLAG = 0x80000000
    };

    ~hkArray();

    __forceinline void clear()
    {
        hkArrayUtil::destruct(m_data, m_size);
        m_size = 0;
    }

    void clearAndDeallocate();

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

template <class T, class Allocator>
__forceinline void hkArray<T, Allocator>::clearAndDeallocate()
{
    clear();
    if ((m_capacityAndFlags & DONT_DEALLOCATE_FLAG) == 0)
        Allocator::get().bufFree(m_data, (m_capacityAndFlags & CAPACITY_MASK) * sizeof(T));
    m_data = 0;
    m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
}

class hkbModifier : public hkReferencedObject
{
};

// src: PC_PDB_2019 0x141f4c210
template <>
hkArray<hkRefPtr<hkbModifier>, hkContainerHeapAllocator>::~hkArray()
{
    clearAndDeallocate();
}
}   // namespace ns_hkArray_hkRefPtr_hkbModifier_hkContainerHeapAllocator_dtor

// @f4 0x141f4c320
namespace ns_hkbCustomTestGenerator_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x5c8];
    unsigned char m5c8; // +0x5c8
    uint8_t pad5c9[0xf];
    unsigned char m5d8; // +0x5d8
    uint8_t pad5d9[0xf];
    unsigned char m5e8; // +0x5e8
    uint8_t pad5e9[0xf];
    unsigned char m5f8; // +0x5f8
    uint8_t pad5f9[0x57];
    unsigned char m650; // +0x650
    uint8_t pad651[0xf];
    unsigned char m660; // +0x660
};

void hkStringPtr_dtor(void*);
void hkbCustomTestGeneratorBoneTypes_dtor(void*);

void hkbCustomTestGenerator_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m660);
    hkStringPtr_dtor(&apArg1->m650);
    hkStringPtr_dtor(&apArg1->m5f8);
    hkStringPtr_dtor(&apArg1->m5e8);
    hkStringPtr_dtor(&apArg1->m5d8);
    hkStringPtr_dtor(&apArg1->m5c8);
    hkbCustomTestGeneratorBoneTypes_dtor(apArg1);
}
}   // namespace ns_hkbCustomTestGenerator_dtor

// @f4 0x141f4c380
namespace ns_hkbCustomTestGeneratorAnnotatedTypes_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x5c8];
    unsigned char m5c8; // +0x5c8
    uint8_t pad5c9[0xf];
    unsigned char m5d8; // +0x5d8
    uint8_t pad5d9[0xf];
    unsigned char m5e8; // +0x5e8
    uint8_t pad5e9[0xf];
    unsigned char m5f8; // +0x5f8
    uint8_t pad5f9[0x57];
    unsigned char m650; // +0x650
    uint8_t pad651[0xf];
    unsigned char m660; // +0x660
};

void hkStringPtr_dtor(void*);
void hkbCustomTestGeneratorBoneTypes_dtor(void*);

void hkbCustomTestGeneratorAnnotatedTypes_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->m660);
    hkStringPtr_dtor(&apArg1->m650);
    hkStringPtr_dtor(&apArg1->m5f8);
    hkStringPtr_dtor(&apArg1->m5e8);
    hkStringPtr_dtor(&apArg1->m5d8);
    hkStringPtr_dtor(&apArg1->m5c8);
    hkbCustomTestGeneratorBoneTypes_dtor(apArg1);
}
}   // namespace ns_hkbCustomTestGeneratorAnnotatedTypes_dtor

// @f4 0x141f4c3e0
namespace ns_hkbCustomTestGeneratorBoneTypes_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x5a8];
    void* m5a8; // +0x5a8
    void* m5b0; // +0x5b0
};


void hkbCustomTestGeneratorNestedTypes_dtor(Object*);

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkbCustomTestGeneratorBoneTypes_dtor(Object* apArg1)
{
    if (apArg1->m5b0 != 0)
    {
        HkRemoveReference(apArg1->m5b0);
    }
    (&apArg1->m5b0)[0] = 0;
    if (apArg1->m5a8 != 0)
    {
        HkRemoveReference(apArg1->m5a8);
    }
    apArg1->m5a8 = 0;
    hkbCustomTestGeneratorNestedTypes_dtor(apArg1);
}
}   // namespace ns_hkbCustomTestGeneratorBoneTypes_dtor

// @f4 0x141f4ccf0
namespace ns_hkbCustomTestGeneratorSimpleTypes_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0xb8];
    unsigned char mb8; // +0xb8
};

void hkStringPtr_dtor(void*);
void hkbGenerator_dtor(void*);

void hkbCustomTestGeneratorSimpleTypes_dtor(Object* apArg1)
{
    hkStringPtr_dtor(&apArg1->mb8);
    hkbGenerator_dtor(apArg1);
}
}   // namespace ns_hkbCustomTestGeneratorSimpleTypes_dtor

// @f4 0x141f4cd20
namespace ns_hkbCustomTestGenerator_operator_new {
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

void hkbCustomTestGenerator_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkbCustomTestGenerator_operator_new

// @f4 0x141f4cd70
namespace ns_hkbCustomTestGenerator_operator_delete {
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

void hkbCustomTestGenerator_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbCustomTestGenerator_operator_delete

// @f4 0x141f4cdc0
namespace ns_hkbCustomTestGeneratorAnnotatedTypes_operator_delete {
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

void hkbCustomTestGeneratorAnnotatedTypes_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbCustomTestGeneratorAnnotatedTypes_operator_delete

// @f4 0x141f4ce10
namespace ns_hkbCustomTestGeneratorBoneTypes_operator_delete {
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

void hkbCustomTestGeneratorBoneTypes_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbCustomTestGeneratorBoneTypes_operator_delete

// @f4 0x141f4ce60
namespace ns_hkbCustomTestGeneratorComplexTypes_operator_delete {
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

void hkbCustomTestGeneratorComplexTypes_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbCustomTestGeneratorComplexTypes_operator_delete

// @f4 0x141f4ceb0
namespace ns_hkbCustomTestGeneratorHiddenTypes_operator_delete {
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

void hkbCustomTestGeneratorHiddenTypes_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbCustomTestGeneratorHiddenTypes_operator_delete

// @f4 0x141f4cf00
namespace ns_hkbCustomTestGeneratorNestedTypes_operator_delete {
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

void hkbCustomTestGeneratorNestedTypes_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbCustomTestGeneratorNestedTypes_operator_delete

// @f4 0x141f4cf50
namespace ns_hkbCustomTestGeneratorNestedTypesBase_operator_delete {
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

void hkbCustomTestGeneratorNestedTypesBase_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbCustomTestGeneratorNestedTypesBase_operator_delete

// @f4 0x141f4cfa0
namespace ns_hkbCustomTestGeneratorSimpleTypes_operator_delete {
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

void hkbCustomTestGeneratorSimpleTypes_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkbCustomTestGeneratorSimpleTypes_operator_delete

// @f4 0x141f4cff0
namespace ns_hkArray_signed_char_hkContainerHeapAllocator_operator_assign {
// src: placeholder name hkArray_signed_char_hkContainerHeapAllocator_operator_assign (the real member is an hkArray<char> assignment; shape from local disassembly)
struct hkMemoryAllocatorStub {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void *bufAlloc(int &numBytesInOut);
    virtual void bufFree(void *p, int numBytes);
};
struct hkContainerHeapAllocatorStub : hkMemoryAllocatorStub { };
extern hkContainerHeapAllocatorStub hkContainerHeapAllocator_s_alloc;
struct hkArrayStub {
    char *data; int size; int capacityAndFlags;
    hkArrayStub &hkArray_signed_char_hkContainerHeapAllocator_operator_assign(const hkArrayStub &other);
};
hkArrayStub &hkArrayStub::hkArray_signed_char_hkContainerHeapAllocator_operator_assign(const hkArrayStub &other)
{
    if ((capacityAndFlags & 0x3fffffff) < other.size) {
        if (capacityAndFlags >= 0)
            static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufFree(data, capacityAndFlags & 0x3fffffff);
        int bytes = other.size;
        data = (char *)static_cast<hkMemoryAllocatorStub &>(hkContainerHeapAllocator_s_alloc).bufAlloc(bytes);
        capacityAndFlags = bytes;
    }
    int n = other.size;
    size = n;
    char *dst = data;
    const char *src = other.data;
    for (int i = 0; i < n; i++)
        dst[i] = src[i];
    return *this;
}
}   // namespace ns_hkArray_signed_char_hkContainerHeapAllocator_operator_assign

// @f4 0x141f4ef30
namespace ns_hkbCustomTestGeneratorSimpleTypes_operator_assign {
extern void hkStringPtr_operator_assign_hkStringPtr(uint64_t, uint64_t);
extern void hkbGenerator_operator_assign(void);

int64_t hkbCustomTestGeneratorSimpleTypes_operator_assign(int64_t argument1,int64_t argument2)
{
  hkbGenerator_operator_assign();
  *(uint64_t *)(argument1 + 0x88) = *(uint64_t *)(argument2 + 0x88);
  *(uint8_t *)(argument1 + 0x90) = *(uint8_t *)(argument2 + 0x90);
  *(uint8_t *)(argument1 + 0x91) = *(uint8_t *)(argument2 + 0x91);
  *(uint8_t *)(argument1 + 0x92) = *(uint8_t *)(argument2 + 0x92);
  *(uint64_t *)(argument1 + 0x98) = *(uint64_t *)(argument2 + 0x98);
  *(uint64_t *)(argument1 + 0xa0) = *(uint64_t *)(argument2 + 0xa0);
  *(uint8_t *)(argument1 + 0xa8) = *(uint8_t *)(argument2 + 0xa8);
  *(uint8_t *)(argument1 + 0xa9) = *(uint8_t *)(argument2 + 0xa9);
  *(uint8_t *)(argument1 + 0xaa) = *(uint8_t *)(argument2 + 0xaa);
  *(uint64_t *)(argument1 + 0xb0) = *(uint64_t *)(argument2 + 0xb0);
  hkStringPtr_operator_assign_hkStringPtr((uint64_t)(argument1 + 0xb8), (uint64_t)(argument2 + 0xb8));
  *(uint8_t *)(argument1 + 0xc0) = *(uint8_t *)(argument2 + 0xc0);
  *(uint16_t *)(argument1 + 0xc2) = *(uint16_t *)(argument2 + 0xc2);
  *(uint32_t *)(argument1 + 0xc4) = *(uint32_t *)(argument2 + 0xc4);
  *(uint8_t *)(argument1 + 200) = *(uint8_t *)(argument2 + 200);
  *(uint16_t *)(argument1 + 0xca) = *(uint16_t *)(argument2 + 0xca);
  *(uint32_t *)(argument1 + 0xcc) = *(uint32_t *)(argument2 + 0xcc);
  *(uint32_t *)(argument1 + 0xd0) = *(uint32_t *)(argument2 + 0xd0);
  *(uint8_t *)(argument1 + 0xd4) = *(uint8_t *)(argument2 + 0xd4);
  *(uint16_t *)(argument1 + 0xd6) = *(uint16_t *)(argument2 + 0xd6);
  *(uint32_t *)(argument1 + 0xd8) = *(uint32_t *)(argument2 + 0xd8);
  *(uint8_t *)(argument1 + 0xdc) = *(uint8_t *)(argument2 + 0xdc);
  *(uint16_t *)(argument1 + 0xde) = *(uint16_t *)(argument2 + 0xde);
  *(uint32_t *)(argument1 + 0xe0) = *(uint32_t *)(argument2 + 0xe0);
  *(uint32_t *)(argument1 + 0xe4) = *(uint32_t *)(argument2 + 0xe4);
  *(uint8_t *)(argument1 + 0xe8) = *(uint8_t *)(argument2 + 0xe8);
  *(uint16_t *)(argument1 + 0xea) = *(uint16_t *)(argument2 + 0xea);
  *(uint32_t *)(argument1 + 0xec) = *(uint32_t *)(argument2 + 0xec);
  *(uint8_t *)(argument1 + 0xf0) = *(uint8_t *)(argument2 + 0xf0);
  *(uint16_t *)(argument1 + 0xf2) = *(uint16_t *)(argument2 + 0xf2);
  *(uint32_t *)(argument1 + 0xf4) = *(uint32_t *)(argument2 + 0xf4);
  *(uint32_t *)(argument1 + 0xf8) = *(uint32_t *)(argument2 + 0xf8);
  *(uint8_t *)(argument1 + 0xfc) = *(uint8_t *)(argument2 + 0xfc);
  return argument1;
}
}   // namespace ns_hkbCustomTestGeneratorSimpleTypes_operator_assign
